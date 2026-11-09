/* X1S_RM01.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605F634 ((s32 (*)())FN(0x0605F634))
#define f_0605F6AC ((s32 (*)())FN(0x0605F6AC))
#define f_0605F764 ((s32 (*)())FN(0x0605F764))
void f_0605E200(void);
undefined4 f_0605E808(void);
void f_0605FD24(uint param_1,short param_2,short param_3);
void f_06060010(int param_1);

ORIG(0x0605E200) void f_0605E200(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x202);
  if (iVar1 == 0) {
    x002_cutscene_begin();
    iVar1 = x022_actor_get(0);
    if ((ushort)(*(short *)(iVar1 + 8) + 0xd000U) < 0x2001) {
      *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
      f_0605F634(0x1fb,0x6060c34);
      f_0605F6AC(0x1fb);
      f_0605F764(0x1fb,0x10000000,0x10000000);
      x002_flag_set(0x202);
    }
    if ((ushort)(*(short *)(iVar1 + 8) + 0x5000U) < 0x2001) {
      *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
      f_0605F634(0x1fb,0x6060c04);
      f_0605F6AC(0x1fb);
      f_0605F764(0x1fb,0x10000000,0x10000000);
      x002_flag_set(0x202);
    }
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E808) undefined4 f_0605E808(void)
{
  int iVar1;
  
  x002_flag_clear(0x201);
  x002_flag_clear(0x202);
  x002_flag_clear(0x203);
  x002_flag_clear(0x204);
  x002_flag_clear(0x205);
  x002_flag_clear(0x206);
  x002_flag_clear(0x207);
  x002_flag_clear(0x208);
  x002_flag_clear(0x209);
  if (1 < (ushort)(*(short *)((*(volatile u32 *)0x0602A054) + 0x12) - 1U)) {
    x022_actor_set_pos(0x3d,0x10000000,0x10000000);
    x022_actor_set_pos(0x3e,0x10000000,0x10000000);
  }
  iVar1 = x002_flag_test(0x434);
  if (iVar1 != 0) {
    x022_actor_set_pos(0x3e,0x10000000,0x10000000);
  }
  iVar1 = x002_flag_test(0x382);
  if (iVar1 != 0) {
    x022_actor_set_pos(0x3d,0x10000000,0x10000000);
  }
  return 0;
}

ORIG(0x0605FD24) void f_0605FD24(uint param_1,short param_2,short param_3)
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
    x003_msg_window(0x9e6,0xa0,0x90,1);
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
    x003_msg_window((int)param_3 + 0x9e5,0xa0,0x90,1);
  }
  return;
}

ORIG(0x06060010) void f_06060010(int param_1)
{
  uint uVar1;
  int iVar2;
  
  if (param_1 == -1) {
    uVar1 = s1st_rand16();
    param_1 = *(int *)(uVar1 * 4 +
                       ((int)uVar1 / 3 + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0)) *
                       -0xc + 0x6060c94) + 0x9e5;
  }
  (*(volatile u32 *)0x06023B04) = param_1;
  x022_say(-1,0x80);
  iVar2 = x002_flag_clear(0x141);
  return;
}

