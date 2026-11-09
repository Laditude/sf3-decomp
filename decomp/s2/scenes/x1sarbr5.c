/* X1SARBR5.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0605F3E4 ((s32 (*)())FN(0x0605F3E4))
void f_0605E06C(void);
void f_0605E0EC(void);
undefined4 f_0605E1B0(void);
void f_0606039C(int param_1,dword param_2);
void f_06060454(uint param_1,short param_2,short param_3);
void f_06060640(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, dword param_5);
int f_06060740(int param_1);

ORIG(0x0605E06C) void f_0605E06C(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x47,0x14);
  iVar1 = x002_flag_test(0x412);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x970;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x972;
    x002_flag_set(0x879);
  }
  x022_say(0x47,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E0EC) void f_0605E0EC(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x47,0x14);
  iVar1 = x002_flag_test(0x412);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x97d;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x97e;
    x022_say(0x47,0x80);
    iVar1 = x022_ask_yes_no(0x14,0);
    if (iVar1 != 0) {
      (*(volatile u32 *)0x06023B04) = 0x980;
      x002_flag_set(0x878);
    }
  }
  x022_say(0x47,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E1B0) undefined4 f_0605E1B0(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  s1st_debug_print(0x605e194,0,0x14);
  iVar1 = x002_flag_test(0x412);
  if ((iVar1 == 1) && (iVar1 = x002_flag_test(0x3be), iVar1 == 0)) {
    x022_actor_set_pos(0x48,0x10000000,0x10000000);
  }
  iVar1 = x002_flag_test(0x3be);
  if (iVar1 == 1) {
    x022_cutscene_start(0x60609ac);
  }
  iVar1 = x022_actor_get(0x3f);
  *(byte *)(iVar1 + 0x61) = *(byte *)(iVar1 + 0x61) | 4;
  x002_cutscene_end();
  return 0;
}

ORIG(0x0606039C) void f_0606039C(int param_1,dword param_2)
{
  uint uVar1;
  int iVar2;
  
  if (param_2 == 0xffffffff) {
    uVar1 = s1st_rand16();
    iVar2 = uVar1 + ((int)uVar1 / 0xc + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0)) *
                    -0xc;
    if (iVar2 < 10) {
      param_2 = iVar2 + 0x983;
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

ORIG(0x06060454) void f_06060454(uint param_1,short param_2,short param_3)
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
    x003_msg_window(0x982,0xa0,0x90,1);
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
    x003_msg_window((int)param_3 + 0x981,0xa0,0x90,1);
  }
  return;
}

ORIG(0x06060640) void f_06060640(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, dword param_5)
{
  uint uVar1;
  int iVar2;
  
  if (param_5 == 0xffffffff) {
    uVar1 = s1st_rand16();
    iVar2 = uVar1 + ((int)uVar1 / 0xb + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0)) *
                    -0xb;
    if (iVar2 < 10) {
      param_5 = iVar2 + 0x983;
    }
    else {
      param_5 = 0x908;
    }
  }
  (*(volatile u32 *)0x06060C2C) = 0;
  s1st_task_add(FN(0x0605F460),0x100);
  (*(volatile u32 *)0x06061A58) = param_2;
  (*(volatile u32 *)0x06061A5C) = param_3;
  (*(volatile u32 *)0x06061A60) = param_4;
  f_0605F3E4(0x6061a58);
  s1st_sound_cmd(0x207);
  x022_wait(0xc);
  (*(volatile u32 *)0x06023B04) = param_5;
  x022_say(-1,0x80);
  (*(volatile u32 *)0x06061A5C) = param_4;
  (*(volatile u32 *)0x06061A60) = param_3;
  f_0605F3E4(0x6061a58);
  x002_flag_clear(0x141);
  x022_wait(3);
  s1st_sound_cmd(0x216);
  s1st_task_remove(FN(0x0605F460));
  return;
}

ORIG(0x06060740) int f_06060740(int param_1)
{
  uint uVar1;
  int iVar2;
  
  if (param_1 == -1) {
    uVar1 = s1st_rand16();
    param_1 = *(int *)(uVar1 * 4 +
                       ((int)uVar1 / 3 + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0)) *
                       -0xc + 0x6061a6c) + 0x981;
  }
  (*(volatile u32 *)0x06023B04) = param_1;
  x022_say(-1,0x80);
  iVar2 = x002_flag_clear(0x141);
  return iVar2;
}

