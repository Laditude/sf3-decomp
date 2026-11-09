/* X1GDI4.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605F44C ((s32 (*)())FN(0x0605F44C))
#define f_0605F4C4 ((s32 (*)())FN(0x0605F4C4))
#define f_06060D40 ((s32 (*)())FN(0x06060D40))
void f_0605E084(word param_1);
void f_0605E128(void);
void f_0605E268(void);
void f_0605E3B0(void);
int f_0605E500(void);
int f_0605E564(void);
undefined4 f_0605E5C0(void);
undefined4 f_0605E61C(void);
void f_0605E684(void);

ORIG(0x0605E084) void f_0605E084(word param_1)
{
  int iVar1;
  
  if (param_1 == 0xdf) {
    iVar1 = x002_flag_test(0x45e);
    if (iVar1 == 0) {
      x002_cutscene_begin();
      iVar1 = s1st_rand_n(3);
      (*(volatile u32 *)0x06023B04) = (int)(short)iVar1 + 0x98b;
      s1st_sound_cmd(0x243);
      x022_say(-1,0x80);
      x022_actor_run_script_tgt(0x43,0,0x6061600);
      x002_flag_set(0x45e);
      x002_cutscene_end();
    }
  }
  return;
}

ORIG(0x0605E128) void f_0605E128(void)
{
  int iVar1;
  undefined4 uVar2;
  undefined1 uVar3;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x459);
  uVar3 = iVar1 == 0;
  if (!(bool)uVar3) {
    uVar3 = 2;
  }
  x002_prefetch_exit((int)uVar3);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  x022_camera_wait();
  f_0605F44C(0x11b,0x6061024);
  f_0605F4C4(0x11b);
  s1st_sound_cmd(0x23e);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x4900000,0x3900000);
  s1st_debug_print(0x605e114,0,10);
  iVar1 = x002_flag_test(0x459);
  s1st_debug_print_dec(iVar1,0,0xb);
  iVar1 = x002_flag_test(0x458);
  if ((iVar1 == 1) && (iVar1 = x002_flag_test(0x389), iVar1 == 0)) {
    x002_flag_set(0x101);
    uVar2 = 2;
  }
  else {
    x002_flag_set(0x101);
    x002_flag_set(0x11a);
    uVar2 = 1;
  }
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = uVar2;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E268) void f_0605E268(void)
{
  x002_cutscene_begin();
  s1st_debug_print(0x605e25c,0,10);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  x022_camera_wait();
  f_0605F44C(0x11a,0x6060f8c);
  f_0605F4C4(0x11a);
  s1st_sound_cmd(0x23e);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x1700000,0x3900000);
  x022_wait(10);
  f_0605F44C(0x153,0x6060f68);
  s1st_sound_cmd(0x234);
  f_0605F4C4(0x153);
  f_0605F44C(0x11a,0x6061024);
  f_0605F4C4(0x11a);
  s1st_sound_cmd(0x23e);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x12e0000,0x3900000);
  x022_wait(0x24);
  f_0605F44C(0x153,0x6060f44);
  s1st_sound_cmd(0x234);
  f_0605F4C4(0x153);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
  x022_camera_wait();
  x022_wait(0x28);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E3B0) void f_0605E3B0(void)
{
  x002_cutscene_begin();
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  x022_camera_wait();
  f_0605F44C(0x153,0x6060f44);
  s1st_sound_cmd(0x234);
  f_0605F4C4(0x153);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x1600000,0x3900000);
  f_0605F44C(0x153,0x6060f68);
  s1st_sound_cmd(0x234);
  f_0605F4C4(0x153);
  f_0605F44C(0x11a,0x6060f8c);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x1600000,0x3900000);
  f_0605F4C4(0x11a);
  s1st_sound_cmd(0x23e);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x1980000,0x3900000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  f_0605F44C(0x11a,0x6061024);
  f_0605F4C4(0x11a);
  s1st_sound_cmd(0x23e);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  x022_camera_wait();
  x022_wait(0x24);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E500) int f_0605E500(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = s1st_rand_n(3);
  (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x06023B04) + 0x98b;
  s1st_sound_cmd(0x243);
  x022_say(-1,0x80);
  x022_actor_run_script_tgt(0x43,0,0x6061600);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E564) int f_0605E564(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = s1st_rand_n(3);
  (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x06023B04) + 0x98b;
  s1st_sound_cmd(0x243);
  x022_say(-1,0x80);
  x022_wait(5);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E5C0) undefined4 f_0605E5C0(void)
{
  undefined4 uVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3d,0);
  f_06060D40(0x3d,0xa21);
  x022_actor_turn_to(0x3d,0);
  x002_cutscene_end();
  uVar1 = (*(code *)0x2431250)(0x158,0x6088000);
  return uVar1;
}

ORIG(0x0605E61C) undefined4 f_0605E61C(void)
{
  x002_cutscene_begin();
  s1st_sound_cmd(0);
  s1st_sound_cmd(0x22b);
  f_0605E684();
  x022_actor_set_anim(0x3e,2);
  x022_actor_set_anim(0x40,2);
  x022_actor_set_anim(0x42,2);
  x022_actor_set_anim(0x44,2);
  x022_actor_set_anim(0x45,2);
  x022_actor_set_anim(0x46,2);
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E684) void f_0605E684(void)
{
  int iVar1;
  int pipe_r0;
  
  iVar1 = x002_flag_test(0x45e);
  if (iVar1 == 1) {
    iVar1 = x022_actor_get(0);
    if (iVar1 != 0) {
      x022_actor_set_pos(0x43,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
    }
    x022_actor_run_script_tgt(0x43,0,0x6061600);
    pipe_r0 = ((s32 (*)())x022_actor_set_speed)(0x43,0x80000,0x40000);
    iVar1 = pipe_r0;
  }
  return;
}

