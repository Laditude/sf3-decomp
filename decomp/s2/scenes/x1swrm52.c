/* X1SWRM52.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0605FBFC ((s32 (*)())FN(0x0605FBFC))
void f_0605E06C(void);
void f_0605E108(void);
void f_0605E190(void);
undefined4 f_0605E268(void);
undefined4 f_0605E280(void);
undefined4 f_0605E528(void);
int f_0605E5D0(void);
void f_0605E720(void);
void f_06060BB4(int param_1,dword param_2);
void f_06060C6C(uint param_1,short param_2,short param_3);
void f_06060E58(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, dword param_5);
int f_06060F58(int param_1);

ORIG(0x0605E06C) void f_0605E06C(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x4e,0x14);
  iVar1 = x002_flag_test(0x8d2);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x977;
    x022_say(0x4e,0x80);
    iVar1 = x022_ask_yes_no(0x14,0);
    if (iVar1 != 0) {
      (*(volatile u32 *)0x06023B04) = 0x979;
    }
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9af;
  }
  x022_say(0x4e,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E108) void f_0605E108(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3d,0x14);
  (*(volatile u32 *)0x06023B04) = 0x97e;
  x022_say(0x3d,0x80);
  iVar1 = x022_ask_yes_no(0x14,0);
  if (iVar1 != 0) {
    (*(volatile u32 *)0x06023B04) = 0x980;
  }
  x022_say(0x3d,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E190) void f_0605E190(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x4f,0x14);
  iVar1 = x002_flag_test(0x8d5);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x995;
    x022_say(0x4f,0x80);
    x022_wait(10);
    x022_say(0x4f,0x80);
    iVar1 = x022_ask_yes_no(0x14,0);
    if ((iVar1 == 0) && (iVar1 = x022_give_item_force(((s32)(iVar1 == 0)),0), iVar1 != -1)) {
      x002_flag_set(0x8d5);
    }
    else {
      (*(volatile u32 *)0x06023B04) = 0x998;
    }
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x997;
  }
  x022_say(0x4f,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E268) undefined4 f_0605E268(void)
{
  undefined4 uVar1;
  
  uVar1 = f_06060F58(0x9b1);
  return uVar1;
}

ORIG(0x0605E280) undefined4 f_0605E280(void)
{
  undefined4 uVar1;
  
  uVar1 = f_06060F58(0x9b0);
  return uVar1;
}

ORIG(0x0605E528) undefined4 f_0605E528(void)
{
  int iVar1;
  code *pcVar2;
  dword a0;
  
  x002_cutscene_begin();
  s1st_debug_print(0x605e50c,0,0x14);
  iVar1 = x002_flag_test(0x8d4);
  if (iVar1 == 1) {
    iVar1 = x002_flag_test(0x3be);
    if (iVar1 == 0) {
      x022_cutscene_start(0x6061314);
      a0 = 0x6061968;
    }
    else {
      x022_cutscene_start(0x606153c);
      a0 = 0x6061bb4;
    }
    x022_set_talk(a0);
  }
  iVar1 = x002_flag_test(0x3be);
  if (iVar1 == 0) {
    pcVar2 = (code *)FN(0x0605E5D0);
  }
  else {
    pcVar2 = (code *)FN(0x0605E720);
  }
  (*pcVar2)();
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E5D0) int f_0605E5D0(void)
{
  int iVar1;
  int pipe_r0;
  
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 0) {
    iVar1 = 0;
  }
  else {
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 1) {
      x022_actor_set_pos(0x47,0x10000000,0x10000000);
      x022_actor_set_pos(0x48,0x10000000,0x10000000);
      x022_actor_set_pos(0x49,0x10000000,0x10000000);
    }
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 2) {
      x022_actor_set_pos(0x4a,0x10000000,0x10000000);
      x022_actor_set_pos(0x4b,0x10000000,0x10000000);
      x022_actor_set_pos(0x4c,0x10000000,0x10000000);
    }
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 3) {
      x022_actor_set_pos(0x4d,0x10000000,0x10000000);
      x022_actor_set_pos(0x4e,0x10000000,0x10000000);
    }
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 4) {
      x022_actor_set_pos(0x4f,0x10000000,0x10000000);
      x022_actor_set_pos(0x50,0x10000000,0x10000000);
    }
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 5) {
      x022_actor_set_pos(0x51,0x10000000,0x10000000);
      x022_actor_set_pos(0x52,0x10000000,0x10000000);
    }
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 6) {
      x022_actor_set_pos(0x45,0x10000000,0x10000000);
      x022_actor_set_pos(0x46,0x10000000,0x10000000);
    }
    if (1 < (ushort)(*(short *)((*(volatile u32 *)0x0602A054) + 0x12) - 7U)) {
      x022_actor_set_pos(0x3d,0x10000000,0x10000000);
      x022_actor_set_pos(0x3e,0x10000000,0x10000000);
      x022_actor_set_pos(0x3f,0x10000000,0x10000000);
    }
    iVar1 = (int)*(short *)((*(volatile u32 *)0x0602A054) + 0x12);
    if (iVar1 != 9) {
      x022_actor_set_pos(0x40,0x10000000,0x10000000);
      x022_actor_set_pos(0x41,0x10000000,0x10000000);
      x022_actor_set_pos(0x42,0x10000000,0x10000000);
      x022_actor_set_pos(0x43,0x10000000,0x10000000);
      pipe_r0 = ((s32 (*)())x022_actor_set_pos)(0x44,0x10000000,0x10000000);
      iVar1 = pipe_r0;
    }
  }
  return iVar1;
}

ORIG(0x0605E720) void f_0605E720(void)
{
  int iVar1;
  int pipe_r0;
  
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 0) {
    iVar1 = 0;
  }
  else {
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 1) {
      x022_actor_set_pos(0x44,0x10000000,0x10000000);
      x022_actor_set_pos(0x45,0x10000000,0x10000000);
      x022_actor_set_pos(0x46,0x10000000,0x10000000);
    }
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 2) {
      x022_actor_set_pos(0x47,0x10000000,0x10000000);
      x022_actor_set_pos(0x48,0x10000000,0x10000000);
      x022_actor_set_pos(0x49,0x10000000,0x10000000);
    }
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 3) {
      x022_actor_set_pos(0x4a,0x10000000,0x10000000);
      x022_actor_set_pos(0x4b,0x10000000,0x10000000);
    }
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 4) {
      x022_actor_set_pos(0x4c,0x10000000,0x10000000);
      x022_actor_set_pos(0x4d,0x10000000,0x10000000);
    }
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 5) {
      x022_actor_set_pos(0x4e,0x10000000,0x10000000);
      x022_actor_set_pos(0x4f,0x10000000,0x10000000);
    }
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 6) {
      x022_actor_set_pos(0x42,0x10000000,0x10000000);
      x022_actor_set_pos(0x43,0x10000000,0x10000000);
    }
    if (1 < (ushort)(*(short *)((*(volatile u32 *)0x0602A054) + 0x12) - 7U)) {
      x022_actor_set_pos(0x3d,0x10000000,0x10000000);
      x022_actor_set_pos(0x3e,0x10000000,0x10000000);
      x022_actor_set_pos(0x3f,0x10000000,0x10000000);
    }
    iVar1 = (int)*(short *)((*(volatile u32 *)0x0602A054) + 0x12);
    if (iVar1 != 9) {
      x022_actor_set_pos(0x40,0x10000000,0x10000000);
      pipe_r0 = ((s32 (*)())x022_actor_set_pos)(0x41,0x10000000,0x10000000);
      iVar1 = pipe_r0;
    }
  }
  return;
}

ORIG(0x06060BB4) void f_06060BB4(int param_1,dword param_2)
{
  uint uVar1;
  int iVar2;
  
  if (param_2 == 0xffffffff) {
    uVar1 = s1st_rand16();
    iVar2 = uVar1 + ((int)uVar1 / 0xc + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0)) *
                    -0xc;
    if (iVar2 < 10) {
      param_2 = iVar2 + 0x9b7;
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

ORIG(0x06060C6C) void f_06060C6C(uint param_1,short param_2,short param_3)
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
    x003_msg_window(0x9b6,0xa0,0x90,1);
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
    x003_msg_window((int)param_3 + 0x9b5,0xa0,0x90,1);
  }
  return;
}

ORIG(0x06060E58) void f_06060E58(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, dword param_5)
{
  uint uVar1;
  int iVar2;
  
  if (param_5 == 0xffffffff) {
    uVar1 = s1st_rand16();
    iVar2 = uVar1 + ((int)uVar1 / 0xb + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0)) *
                    -0xb;
    if (iVar2 < 10) {
      param_5 = iVar2 + 0x9b7;
    }
    else {
      param_5 = 0x908;
    }
  }
  (*(volatile u32 *)0x06061E00) = 0;
  s1st_task_add(FN(0x0605FC78),0x100);
  (*(volatile u32 *)0x06062C2C) = param_2;
  (*(volatile u32 *)0x06062C30) = param_3;
  (*(volatile u32 *)0x06062C34) = param_4;
  f_0605FBFC(0x6062c2c);
  s1st_sound_cmd(0x207);
  x022_wait(0xc);
  (*(volatile u32 *)0x06023B04) = param_5;
  x022_say(-1,0x80);
  (*(volatile u32 *)0x06062C30) = param_4;
  (*(volatile u32 *)0x06062C34) = param_3;
  f_0605FBFC(0x6062c2c);
  x002_flag_clear(0x141);
  x022_wait(3);
  s1st_sound_cmd(0x216);
  s1st_task_remove(FN(0x0605FC78));
  return;
}

ORIG(0x06060F58) int f_06060F58(int param_1)
{
  uint uVar1;
  int iVar2;
  
  if (param_1 == -1) {
    uVar1 = s1st_rand16();
    param_1 = *(int *)(uVar1 * 4 +
                       ((int)uVar1 / 3 + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0)) *
                       -0xc + 0x6062c40) + 0x9b5;
  }
  (*(volatile u32 *)0x06023B04) = param_1;
  x022_say(-1,0x80);
  iVar2 = x002_flag_clear(0x141);
  return iVar2;
}

