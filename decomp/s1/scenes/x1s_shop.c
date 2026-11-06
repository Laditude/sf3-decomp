/* X1S_SHOP.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605E080(void);
void f_0605E108(void);
undefined4 f_0605E230(void);
void f_0605F6C0(uint param_1,short param_2,short param_3);
int f_0605F9AC(int param_1);

ORIG(0x0605E080) void f_0605E080(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3d,0);
  x022_wait(10);
  iVar1 = x002_flag_test(0x382);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x974;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x975;
  }
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_turn_to(0x3d,-0x8000);
  x022_wait(10);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E108) void f_0605E108(void)
{
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3e,0);
  x022_wait(10);
  (*(code *)0x2431250)(0x15d,0x6078000);
  s1st_load_wait();
  x033_level_to(0x3e,0x65, 0x9ad, 0x977);
  x022_actor_turn_to(0x3e,-0x8000);
  x022_wait(10);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E230) undefined4 f_0605E230(void)
{
  int a0;
  
  a0 = 0x3d;
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 1) {
    a0 = 0x3e;
  }
  x022_actor_set_pos(a0,0x10000000,0x10000000);
  return 0;
}

ORIG(0x0605F6C0) void f_0605F6C0(uint param_1,short param_2,short param_3)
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
    x003_msg_window(0xa2c,0xa0,0x90,1);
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
    x003_msg_window((int)param_3 + 0xa2b,0xa0,0x90,1);
  }
  return;
}

ORIG(0x0605F9AC) int f_0605F9AC(int param_1)
{
  uint uVar1;
  int iVar2;
  
  if (param_1 == -1) {
    uVar1 = s1st_rand16();
    param_1 = *(int *)(uVar1 * 4 +
                       ((int)uVar1 / 3 + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0)) *
                       -0xc + 0x6060558) + 0xa2b;
  }
  (*(volatile u32 *)0x06023B04) = param_1;
  x022_say(-1,0x80);
  iVar2 = x002_flag_clear(0x141);
  return iVar2;
}

