/* X1A_RM01.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x008_object_clear92 ((s32 (*)())0x06054548)
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0605F624 ((s32 (*)())FN(0x0605F624))
#define f_0605F69C ((s32 (*)())FN(0x0605F69C))
#define f_0605F754 ((s32 (*)())FN(0x0605F754))
#define f_0605FC94 ((s32 (*)())FN(0x0605FC94))
void f_0605E0A0(void);
void f_0605E1E8(void);
void f_0605E264(void);
void f_0605E2E0(void);
int f_0605E358(void);
int f_0605E384(void);
int f_0605E454(void);
undefined4 f_0605E4D8(void);
void f_0605E4F8(void);
int f_0605E60C(void);
int f_0605E66C(void);
void f_0605FBCC(uint param_1,short param_2,short param_3);
void f_0605FEB8(int param_1);

ORIG(0x0605E0A0) void f_0605E0A0(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x97a;
  x022_wait(4);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x1f00000,0x2b00000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x022_wait(2);
  x022_actors_face_each_other(0xd,0);
  x022_say_keep(0xd,0x80);
  iVar1 = x022_ask_yes_no(0,0);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x97c;
    x022_say(0xd,0x80);
    x022_actor_boing(0xd,2);
    x022_say_keep(0xd,0x80);
    iVar1 = x022_ask_yes_no(0,0);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x97f;
      x022_say(0xd,0x80);
      (*(code *)0x27180e0)(0xd,1);
      x002_flag_set(0x46a);
      x022_say(0xd,0x80);
      x022_actor_walk_to(0xd,0x1f00000,0x2b00000);
      x022_actor_wait_move(0xd);
      x022_actor_set_pos(0xd,0x10000000,0x10000000);
    }
    else {
      (*(volatile u32 *)0x06023B04) = 0x97e;
      x022_say(0xd,0x80);
    }
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x97b;
    x022_say(0xd,0x80);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605E1E8) void f_0605E1E8(void)
{
  x002_cutscene_begin();
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  s1st_sound_cmd(0x234);
  f_0605F624(0x2b3,0x6060ba4);
  f_0605F69C(0x2b3);
  f_0605F754(0x2b3,0x10000000,0x10000000);
  x002_flag_set(0x201);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E264) void f_0605E264(void)
{
  x002_cutscene_begin();
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
  s1st_sound_cmd(0x234);
  f_0605F624(0x2b2,0x6060ba4);
  f_0605F69C(0x2b2);
  f_0605F754(0x2b2,0x10000000,0x10000000);
  x002_flag_set(0x202);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E2E0) void f_0605E2E0(void)
{
  x002_cutscene_begin();
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  s1st_sound_cmd(0x234);
  f_0605F624(0x2b4,0x6060b74);
  f_0605F69C(0x2b4);
  f_0605F754(0x2b4,0x10000000,0x10000000);
  x002_flag_set(0x203);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E358) int f_0605E358(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0605FC94(1,5,0x7a8);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E384) int f_0605E384(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0605FC94(2,0x28,0x7a9);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E454) int f_0605E454(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0605FEB8(0x981);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E4D8) undefined4 f_0605E4D8(void)
{
  x022_actor_set_anim(0x4a,2);
  f_0605E4F8();
  return 0;
}

ORIG(0x0605E4F8) void f_0605E4F8(void)
{
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 0) {
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 1) {
      x022_actor_set_pos(0x3d,0x10000000,0x10000000);
      x022_actor_set_pos(0x3e,0x10000000,0x10000000);
    }
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 2) {
      x022_actor_set_pos(0x3f,0x10000000,0x10000000);
      x022_actor_set_pos(0x40,0x10000000,0x10000000);
    }
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 3) {
      x022_actor_set_pos(0x41,0x10000000,0x10000000);
      x022_actor_set_pos(0x42,0x10000000,0x10000000);
    }
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 4) {
      x022_actor_set_pos(0x43,0x10000000,0x10000000);
      x022_actor_set_pos(0x44,0x10000000,0x10000000);
    }
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 5) {
      x022_actor_set_pos(0x45,0x10000000,0x10000000);
      x008_object_clear92(0xe);
    }
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 6) {
      x022_actor_set_pos(0x46,0x10000000,0x10000000);
    }
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 7) {
      x022_actor_set_pos(0x47,0x10000000,0x10000000);
      x022_actor_set_pos(0x48,0x10000000,0x10000000);
      x022_actor_set_pos(0x49,0x10000000,0x10000000);
      x022_actor_set_pos(0x4a,0x10000000,0x10000000);
      x022_actor_set_pos(0x4b,0x10000000,0x10000000);
      x022_actor_set_pos(0x4c,0x10000000,0x10000000);
      x022_actor_set_pos(0x4d,0x10000000,0x10000000);
    }
  }
  return;
}

ORIG(0x0605E60C) int f_0605E60C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actors_face_each_other(0x46,0);
  (*(code *)0x2431250)(0x15d,0x6078000);
  s1st_load_wait();
  x033_set_class(0x46,7, 0x98d, 0x984);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E66C) int f_0605E66C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actors_face_each_other(0x45,0);
  (*(code *)0x2431250)(0x15d,0x6078000);
  s1st_load_wait();
  x033_level_to(0x45,0x6b, 0x9ba, 0x984);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605FBCC) void f_0605FBCC(uint param_1,short param_2,short param_3)
{
  undefined1 uVar1;
  int a0;
  int iVar2;
  int iVar3;
  
  a0 = (int)param_2;
  uVar1 = *(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x100);
  iVar2 = x002_flag_test(a0);
  if (iVar2 == 0) {
    s1st_sound_cmd(0x108);
    x003_msg_arg_set((int)uVar1,1);
    x003_msg_arg_set(param_1 & 0xfff,5);
    x003_msg_window(0xa39,0xa0,0x90,1);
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
    x003_msg_window((int)param_3 + 0xa38,0xa0,0x90,1);
  }
  return;
}

ORIG(0x0605FEB8) void f_0605FEB8(int param_1)
{
  uint uVar1;
  int iVar2;
  
  if (param_1 == -1) {
    uVar1 = s1st_rand16();
    param_1 = *(int *)(uVar1 * 4 +
                       ((int)uVar1 / 3 + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0)) *
                       -0xc + 0x6060c88) + 0xa38;
  }
  (*(volatile u32 *)0x06023B04) = param_1;
  x022_say(-1,0x80);
  iVar2 = x002_flag_clear(0x141);
  return;
}

