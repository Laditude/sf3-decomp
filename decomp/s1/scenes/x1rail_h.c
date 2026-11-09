/* X1RAIL_H.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605EC24 ((s32 (*)())FN(0x0605EC24))
#define f_0605ED6C ((s32 (*)())FN(0x0605ED6C))
void f_0605E08C(void);
int f_0605E11C(void);
int f_0605E180(void);
int f_0605E1E4(void);
int f_0605E248(void);
int f_0605E2AC(void);
int f_0605E310(void);
undefined4 f_0605E374(void);
void f_0605E48C(void);
void f_0605E5E4(void);
void f_0605E908(void);

ORIG(0x0605E08C) void f_0605E08C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3d,0);
  iVar1 = f_0605ED6C(0x3d,0x9f6);
  if (iVar1 == 0) {
    iVar1 = x002_flag_test(0x386);
    if (iVar1 == 0) {
      iVar1 = x002_flag_test(0x41c);
      if (iVar1 == 0) {
        (*(volatile u32 *)0x06023B04) = 0x982;
      }
      else {
        (*(volatile u32 *)0x06023B04) = 0x992;
      }
    }
    else {
      (*(volatile u32 *)0x06023B04) = 0x996;
    }
    x022_say(0x3d,0x80);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605E11C) int f_0605E11C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x41c);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x982;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x992;
  }
  x022_actor_turn_toward(0x3d,0);
  x022_say(0x3d,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E180) int f_0605E180(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x41c);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x980;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x98f;
  }
  x022_actor_turn_toward(1,0);
  x022_say(1,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E1E4) int f_0605E1E4(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x41c);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x982;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x98e;
  }
  x022_actor_turn_toward(2,0);
  x022_say(2,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E248) int f_0605E248(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x41c);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x97f;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x990;
  }
  x022_actor_turn_toward(3,0);
  x022_say(3,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E2AC) int f_0605E2AC(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x41c);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x983;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x993;
  }
  x022_actor_turn_toward(4,0);
  x022_say(4,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E310) int f_0605E310(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x41c);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x981;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x991;
  }
  x022_actor_turn_toward(5,0);
  x022_say(5,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E374) undefined4 f_0605E374(void)
{
  int iVar1;
  code *pcVar2;
  int a0;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x386);
  if (iVar1 != 0) {
    f_0605EC24(0x605fdf4);
    (*(volatile u32 *)0x06023AA4) = 0x605fdf4;
    goto LAB_0605e426;
  }
  iVar1 = x002_flag_test(0x41c);
  if (iVar1 == 0) {
    f_0605EC24(0x605fdf4);
    (*(volatile u32 *)0x06023AA4) = 0x605fdf4;
    a0 = 0x418;
    iVar1 = x002_flag_test(0x418);
    if (iVar1 != 0) {
      x022_actor_set_pos(2,0x10000000,0x10000000);
      goto LAB_0605e426;
    }
    iVar1 = x002_flag_test(0x419);
    if (iVar1 == 0) {
      f_0605E48C();
      goto LAB_0605e426;
    }
    pcVar2 = (code *)FN(0x0605E5E4);
  }
  else {
    f_0605EC24(0x605fdf4);
    (*(volatile u32 *)0x06023AA4) = 0x605fdf4;
    x022_actor_set_pos(2,0x4f00000,0x3700000);
    x022_actor_turn_to(2,-0x8000);
    x022_actor_set_pos(3,0x4900000,0x2b00000);
    x022_actor_turn_to(3,0x1000);
    a0 = 0x41d;
    iVar1 = x002_flag_test(0x41d);
    if (iVar1 != 0) goto LAB_0605e426;
    pcVar2 = (code *)FN(0x0605E908);
  }
  (*pcVar2)();
  x002_flag_set(a0);
LAB_0605e426:
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E48C) void f_0605E48C(void)
{
  undefined2 *puVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x971;
  x022_camera_follow(3,0);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0xd000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  x022_wait(1);
  x002_flag_set(0x10d);
  x022_actor_set_pos(3,0x4c00000,0x3b00000);
  x022_actor_set_pos(0,0x4d00000,0x2b00000);
  x022_actor_turn_toward(0,3);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  x022_actor_set_speed(3,0x20000,0x10000);
  x022_actor_set_anim(3,2);
  x022_actor_walk_to(3,0x4c00000,0x3900000);
  x022_actor_wait_move(3);
  x022_actor_set_anim(3,1);
  x022_wait(0x1e);
  x022_say(1,0x80);
  x022_actor_boing(3,2);
  x022_say(3,0x80);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E5E4) void f_0605E5E4(void)
{
  word *pwVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x973;
  x022_camera_follow(3,0);
  pwVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0xb000;
  *(*(u16 *volatile *)0x0603CA20) = *pwVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  x022_wait(1);
  x002_flag_set(0x10d);
  x022_actor_set_pos(3,0x4c00000,0x3900000);
  x022_actor_set_pos(0,0x4d00000,0x2b00000);
  x022_actor_turn_toward(0,3);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_actor_set_anim(3,2);
  x022_actor_walk_to(3,0x4c00000,0x3400000);
  x022_actor_wait_move(3);
  x022_actor_set_anim(3,1);
  x022_camera_follow(2,1);
  x022_wait(0x1e);
  x022_say(1,0x80);
  x022_actor_boing(3,2);
  x022_wait(0x1e);
  x022_actor_boing(2,2);
  x022_say(2,0x80);
  x022_actor_boing(3,2);
  x022_say(3,0x80);
  x022_actor_boing(3,2);
  x022_say(0x3d,0x80);
  x022_actor_boing(0,2);
  x022_say(0,0x80);
  x022_say(3,0x80);
  x022_actor_boing(2,2);
  x022_say(2,0x80);
  x022_actor_turn_toward(5,0);
  x022_wait(0x1e);
  x022_say(5,0x80);
  x022_actor_boing(1,2);
  x022_say(1,0x80);
  x022_actor_set_anim(0,3);
  x022_actor_boing(1,2);
  x022_actor_boing(2,2);
  x022_actor_boing(3,2);
  x022_actor_boing(4,2);
  x022_actor_boing(5,2);
  x022_actor_boing(0x3d,2);
  x022_wait(0x2d);
  x022_actors_face_each_other(0,0x3d);
  x022_say(0x3d,0x80);
  x022_actors_face_each_other(0,1);
  x022_wait(0x1e);
  x022_actor_boing(1,2);
  x022_wait(0x1e);
  x022_actor_set_anim(0,3);
  x022_actor_wait_anim(0);
  x022_wait(0x1e);
  x022_actor_boing(2,2);
  x022_actor_turn_toward(2,0);
  x022_say(2,0x80);
  x022_actor_turn_toward(0,0x3d);
  x022_wait(0x1e);
  x022_actor_turn_toward(2,0x3d);
  x022_wait(0x2d);
  x022_actor_boing(0x3d,2);
  x022_say(0x3d,0x80);
  s1st_sound_cmd(0x22e);
  x022_actor_hop(2,2);
  x022_wait(0x1e);
  x022_actors_face_each_other(0,2);
  x022_wait(0x1e);
  x022_actor_set_anim(0,3);
  x022_actor_boing(2,2);
  x022_wait(0x1e);
  x022_actor_set_anim(2,2);
  x022_actor_walk_to(2,0x4900000,0x2900000);
  x022_actor_wait_move(2);
  x022_actor_set_anim(2,1);
  x022_actor_set_anim(2,2);
  x022_actor_walk_to(2,0x4d00000,0x2900000);
  x022_actor_wait_move(2);
  x022_actor_set_anim(2,1);
  x022_actor_set_anim(2,2);
  x022_actor_walk_to(2,0x4d00000,0x2b00000);
  x022_actor_wait_move(2);
  x022_actor_set_anim(2,1);
  x022_actor_set_pos(2,0x10000000,0x10000000);
  x002_flag_clear(0x10d);
  pwVar1 = (*(s16 *volatile *)0x0603CA80);
  *(*(s16 *volatile *)0x0603CA80) = 0xec00;
  *(dword *)(pwVar1 + 2) = 0xfe000000;
  x022_camera_move(0x4d00000,0xffff0000,0x2b00000,0);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E908) void f_0605E908(void)
{
  word *pwVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x984;
  x022_camera_follow(0,0);
  pwVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0xb000;
  *(*(u16 *volatile *)0x0603CA20) = *pwVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  x022_wait(1);
  x002_flag_set(0x10d);
  x022_actor_set_pos(2,0x10000000,0x10000000);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x4b00000,0x3700000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x022_actor_turn_to(0,-0x8000);
  x022_actor_set_pos(2,0x4b00000,0x3700000);
  x022_actor_set_anim(2,2);
  x022_actor_walk_to(2,0x4d00000,0x3700000);
  x022_actor_wait_move(2);
  x022_actor_set_anim(2,1);
  x022_actor_turn_to(2,-0x8000);
  x022_camera_follow(3,1);
  x022_wait(0x1e);
  x022_actor_boing(1,2);
  x022_wait(0x1e);
  x022_actors_face_each_other(0,2);
  x022_wait(0x1e);
  x022_actor_turn_to(0,-0x8000);
  x022_actor_turn_to(2,-0x8000);
  x022_wait(0x1e);
  x022_actor_boing(0,1);
  x022_actor_boing(2,1);
  x022_wait(0x1e);
  x022_actors_face_each_other(1,3);
  x022_wait(0x1e);
  x022_actor_turn_toward(1,0);
  x022_actor_turn_toward(3,0);
  x022_say(1,0x80);
  x022_actor_set_anim(0,4);
  x022_actor_wait_anim(0);
  x022_wait(0x1e);
  x022_actors_face_each_other(0,2);
  x022_actor_boing(2,2);
  x022_wait(0x1e);
  x022_actor_turn_toward(2,1);
  x022_say(2,0x80);
  x022_actors_face_each_other(1,0x3d);
  x022_say(0x3d,0x80);
  x022_actor_boing(1,2);
  x022_say(1,0x80);
  x022_actor_boing(3,2);
  x022_wait(0x1e);
  x022_actor_turn_toward(3,0x3d);
  x022_say(3,0x80);
  x022_actor_boing(1,2);
  x022_actor_turn_toward(1,3);
  x022_actor_turn_toward(0x3d,3);
  x022_wait(0x1e);
  x022_actor_boing(3,2);
  x022_say(3,0x80);
  x022_actor_boing(1,2);
  x022_actor_turn_toward(1,0x3d);
  x022_say(1,0x80);
  x022_actor_boing(0x3d,2);
  x022_say(0x3d,0x80);
  x022_actors_face_each_other(0,1);
  x022_wait(0x1e);
  x022_actor_turn_toward(0,0x3d);
  x022_actor_turn_toward(1,0x3d);
  x022_say(0,0x80);
  x022_actor_turn_toward(0x3d,0);
  x022_wait(0x1e);
  x022_actor_boing(0x3d,2);
  x022_say(0x3d,0x80);
  x022_actor_set_anim(0,3);
  x022_actor_boing(1,2);
  x022_actor_boing(2,2);
  x022_actor_boing(3,2);
  x022_actor_boing(4,2);
  x022_actor_boing(5,2);
  x022_actor_boing(0x3d,2);
  x022_wait(0x2d);
  x022_actor_turn_toward(2,0);
  x022_wait(0x1e);
  x022_actor_boing(2,2);
  x022_say(2,0x80);
  x002_flag_clear(0x10d);
  pwVar1 = (*(s16 *volatile *)0x0603CA80);
  *(*(s16 *volatile *)0x0603CA80) = 0xec00;
  *(dword *)(pwVar1 + 2) = 0xfe000000;
  x022_camera_move(0x4b00000,0xffff0000,0x3700000,0);
  x022_wait(1);
  x002_cutscene_end();
  return;
}

