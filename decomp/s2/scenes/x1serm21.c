/* X1SERM21.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605F8F4 ((s32 (*)())FN(0x0605F8F4))
#define f_0605F96C ((s32 (*)())FN(0x0605F96C))
#define f_0605FA24 ((s32 (*)())FN(0x0605FA24))
#define f_0605FC80 ((s32 (*)())FN(0x0605FC80))
int f_0605E0C8(void);
void f_0605E1B8(void);
void f_0605E2D8(void);
void f_0605E3C8(void);
void f_0605E4B8(void);
void f_0605E5A8(void);
void f_0605E630(void);
void f_0605E6BC(void);
void f_0605E748(void);
void f_0605E7D4(void);
int f_0605E860(void);
int f_0605E90C(void);
undefined4 f_0605E938(void);
void f_0605FF3C(int param_1,dword param_2);
void f_0605FFF4(uint param_1,short param_2,short param_3);
void f_060601E0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, dword param_5);
void f_060602E0(int param_1);

ORIG(0x0605E0C8) int f_0605E0C8(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3e,0x14);
  x022_wait(3);
  (*(code *)0x2431210)(0x174,0x6078000);
  s1st_load_wait();
  x033_level_to(0x3e,0x65, 0x9ba, 0x984);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E1B8) void f_0605E1B8(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x201);
  if (iVar1 == 0) {
    x002_flag_set(0x137);
    x002_cutscene_begin();
    iVar1 = x022_actor_get(0x14);
    if (0xdffe < (ushort)(*(short *)(iVar1 + 8) + 0xefffU)) {
      *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
      f_0605F8F4(0x1f5,0x6061fec);
      f_0605F8F4(0x1f7,0x6061f8c);
      f_0605F96C(0x1f7);
      f_0605FA24(0x1f5,0x10000000,0x10000000);
      f_0605FA24(0x1f7,0x10000000,0x10000000);
      x002_flag_set(0x201);
    }
    if ((ushort)(*(short *)(iVar1 + 8) + 0x9000U) < 0x2001) {
      *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
      f_0605F8F4(0x1f5,0x6061f8c);
      f_0605F8F4(0x1f7,0x6061fec);
      f_0605F96C(0x1f7);
      f_0605FA24(0x1f5,0x10000000,0x10000000);
      f_0605FA24(0x1f7,0x10000000,0x10000000);
      x002_flag_set(0x201);
    }
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E2D8) void f_0605E2D8(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x202);
  if (iVar1 == 0) {
    x002_flag_set(0x137);
    x002_cutscene_begin();
    iVar1 = x022_actor_get(0x14);
    if ((ushort)(*(short *)(iVar1 + 8) + 0xd000U) < 0x2001) {
      *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
      f_0605F8F4(0x1fb,0x6061fec);
      f_0605F96C(0x1fb);
      f_0605FA24(0x1fb,0x10000000,0x10000000);
      x002_flag_set(0x202);
    }
    if ((ushort)(*(short *)(iVar1 + 8) + 0x5000U) < 0x2001) {
      *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
      f_0605F8F4(0x1fb,0x6061f8c);
      f_0605F96C(0x1fb);
      f_0605FA24(0x1fb,0x10000000,0x10000000);
      x002_flag_set(0x202);
    }
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E3C8) void f_0605E3C8(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x203);
  if (iVar1 == 0) {
    x002_flag_set(0x137);
    x002_cutscene_begin();
    iVar1 = x022_actor_get(0x14);
    if ((ushort)(*(short *)(iVar1 + 8) + 0xd000U) < 0x2001) {
      *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
      f_0605F8F4(0x1f9,0x6061fec);
      f_0605F96C(0x1f9);
      f_0605FA24(0x1f9,0x10000000,0x10000000);
      x002_flag_set(0x203);
    }
    if ((ushort)(*(short *)(iVar1 + 8) + 0x5000U) < 0x2001) {
      *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
      f_0605F8F4(0x1f9,0x6061f8c);
      f_0605F96C(0x1f9);
      f_0605FA24(0x1f9,0x10000000,0x10000000);
      x002_flag_set(0x203);
    }
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E4B8) void f_0605E4B8(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x204);
  if (iVar1 == 0) {
    x002_flag_set(0x137);
    x002_cutscene_begin();
    iVar1 = x022_actor_get(0x14);
    if (0xdffe < (ushort)(*(short *)(iVar1 + 8) + 0xefffU)) {
      *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
      f_0605F8F4(0x1fd,0x6061fec);
      f_0605F96C(0x1fd);
      f_0605FA24(0x1fd,0x10000000,0x10000000);
      x002_flag_set(0x204);
    }
    if ((ushort)(*(short *)(iVar1 + 8) + 0x9000U) < 0x2001) {
      *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
      f_0605F8F4(0x1fd,0x6061f8c);
      f_0605F96C(0x1fd);
      f_0605FA24(0x1fd,0x10000000,0x10000000);
      x002_flag_set(0x204);
    }
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E5A8) void f_0605E5A8(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x205);
  if (iVar1 == 0) {
    x002_flag_set(0x137);
    x002_cutscene_begin();
    *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
    f_0605F8F4(0x1ed,0x6061fec);
    f_0605F96C(0x1ed);
    f_0605FA24(0x1ed,0x10000000,0x10000000);
    x002_flag_set(0x205);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E630) void f_0605E630(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x206);
  if (iVar1 == 0) {
    x002_flag_set(0x137);
    x002_cutscene_begin();
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
    f_0605F8F4(0x1e6,0x6061fec);
    f_0605F96C(0x1e6);
    f_0605FA24(0x1e6,0x10000000,0x10000000);
    x002_flag_set(0x206);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E6BC) void f_0605E6BC(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x207);
  if (iVar1 == 0) {
    x002_flag_set(0x137);
    x002_cutscene_begin();
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
    f_0605F8F4(0x1ef,0x6061fec);
    f_0605F96C(0x1ef);
    f_0605FA24(0x1ef,0x10000000,0x10000000);
    x002_flag_set(0x207);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E748) void f_0605E748(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x208);
  if (iVar1 == 0) {
    x002_flag_set(0x137);
    x002_cutscene_begin();
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
    f_0605F8F4(499,0x6061fec);
    f_0605F96C(499);
    f_0605FA24(499,0x10000000,0x10000000);
    x002_flag_set(0x208);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E7D4) void f_0605E7D4(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x209);
  if (iVar1 == 0) {
    x002_flag_set(0x137);
    x002_cutscene_begin();
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
    f_0605F8F4(0x1f0,0x6061fec);
    f_0605F96C(0x1f0);
    f_0605FA24(0x1f0,0x10000000,0x10000000);
    x002_flag_set(0x209);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E860) int f_0605E860(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0605FF3C(1,0x983);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E90C) int f_0605E90C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_060602E0(0x983);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E938) undefined4 f_0605E938(void)
{
  x002_flag_clear(0x201);
  x002_flag_clear(0x202);
  x002_flag_clear(0x203);
  x002_flag_clear(0x204);
  x002_flag_clear(0x205);
  x002_flag_clear(0x206);
  x002_flag_clear(0x207);
  x002_flag_clear(0x208);
  x002_flag_clear(0x209);
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 4) {
    x022_actor_set_pos(0x3d,0x10000000,0x10000000);
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 5) {
    x022_actor_set_pos(0x3e,0x10000000,0x10000000);
  }
  return 0;
}

ORIG(0x0605FF3C) void f_0605FF3C(int param_1,dword param_2)
{
  uint uVar1;
  int iVar2;
  
  if (param_2 == 0xffffffff) {
    uVar1 = s1st_rand16();
    iVar2 = uVar1 + ((int)uVar1 / 0xc + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0)) *
                    -0xc;
    if (iVar2 < 10) {
      param_2 = iVar2 + 0x9ea;
    }
    else {
      param_2 = 0x908;
    }
  }
  x002_flag_set(param_1 + 0x2c0);
  s1st_sound_cmd(0x24e);
  x022_wait(0xc);
  (*(volatile u32 *)0x06023B04) = param_2;
  x022_say(-1,0x80);
  x002_flag_clear(param_1 + 0x2c0);
  s1st_sound_cmd(0x20e);
  x002_flag_clear(0x141);
  return;
}

ORIG(0x0605FFF4) void f_0605FFF4(uint param_1,short param_2,short param_3)
{
  undefined1 uVar1;
  int a0;
  int iVar2;
  int iVar3;
  
  a0 = (int)param_2;
  uVar1 = *(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x100);
  iVar2 = x002_flag_test((s16)(a0));
  if (iVar2 == 0) {
    s1st_sound_cmd(0x108);
    x003_msg_arg_set((u8)((int)uVar1),1);
    x003_msg_arg_set(param_1 & 0xfff,5);
    x003_msg_window(0x9e9,0xa0,0x90,1);
    iVar2 = (*(volatile u32 *)0x0602A054);
    iVar3 = *(int *)((*(volatile u32 *)0x0602A054) + 0xc) + (param_1 & 0xffff);
    *(int *)((*(volatile u32 *)0x0602A054) + 0xc) = iVar3;
    if (iVar3 < 0) {
      *(undefined4 *)(iVar2 + 0xc) = 0;
    }
    if ((int)999999 < *(int *)((*(volatile u32 *)0x0602A054) + 0xc)) {
      *(dword *)((*(volatile u32 *)0x0602A054) + 0xc) = 999999;
    }
    if (a0 != -1) {
      x002_flag_set(a0);
    }
  }
  else {
    x003_msg_window((int)param_3 + 0x9e8,0xa0,0x90,1);
  }
  return;
}

ORIG(0x060601E0) void f_060601E0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, dword param_5)
{
  uint uVar1;
  int iVar2;
  
  if (param_5 == 0xffffffff) {
    uVar1 = s1st_rand16();
    iVar2 = uVar1 + ((int)uVar1 / 0xb + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0)) *
                    -0xb;
    if (iVar2 < 10) {
      param_5 = iVar2 + 0x9ea;
    }
    else {
      param_5 = 0x908;
    }
  }
  (*(volatile u32 *)0x06061464) = 0;
  s1st_task_add(FN(0x0605FCFC),0x100);
  (*(volatile u32 *)0x06062060) = param_2;
  (*(volatile u32 *)0x06062064) = param_3;
  (*(volatile u32 *)0x06062068) = param_4;
  f_0605FC80(0x6062060);
  s1st_sound_cmd(0x207);
  x022_wait(0xc);
  (*(volatile u32 *)0x06023B04) = param_5;
  x022_say(-1,0x80);
  (*(volatile u32 *)0x06062064) = param_4;
  (*(volatile u32 *)0x06062068) = param_3;
  f_0605FC80(0x6062060);
  x002_flag_clear(0x141);
  x022_wait(3);
  s1st_sound_cmd(0x216);
  s1st_task_remove(FN(0x0605FCFC));
  return;
}

ORIG(0x060602E0) void f_060602E0(int param_1)
{
  uint uVar1;
  int iVar2;
  
  if (param_1 == -1) {
    uVar1 = s1st_rand16();
    param_1 = *(int *)(uVar1 * 4 +
                       ((int)uVar1 / 3 + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0)) *
                       -0xc + 0x6062074) + 0x9e8;
  }
  (*(volatile u32 *)0x06023B04) = param_1;
  x022_say(-1,0x80);
  iVar2 = x002_flag_clear(0x141);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
int f_0605E06C(void);

ORIG(0x0605E06C) int f_0605E06C(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3d,0x14);
  x022_wait(3);
  (*(volatile u32 *)0x06023B04) = 0x966;
  x022_say(0x3d,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

