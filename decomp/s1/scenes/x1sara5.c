/* X1SARA5.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605FE00 ((s32 (*)())FN(0x0605FE00))
#define f_0605FE78 ((s32 (*)())FN(0x0605FE78))
void f_0605EAE4(void);
void f_0605EB88(void);
int f_0605ED04(void);
int f_0605F050(void);
int f_0605F0B0(void);
undefined4 f_0605F128(void);

ORIG(0x0605EAE4) void f_0605EAE4(void)
{
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3d,0);
  x022_actor_run_script(0x3d,0x6060be0);
  x022_actor_wait_script(0x3d);
  (*(volatile u32 *)0x06023B04) = 0x974;
  x022_say(0x3d,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x3d,2);
  x022_wait(0x14);
  (*(volatile u32 *)0x06023B04) = 0x975;
  x022_say(0x3d,0x80);
  x022_actor_run_script(0x3d,0x6060474);
  x002_cutscene_end();
  return;
}

ORIG(0x0605EB88) void f_0605EB88(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x434);
  if (iVar1 == 0) {
    x002_prefetch_exit(2);
    x002_cutscene_begin();
    *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
    f_0605FE00(0x341,0x606138c);
    f_0605FE00(0x340,0x60613bc);
    f_0605FE78(0x340);
    x022_actor_set_speed(0,0x20000,0x10000);
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x2400000,0x6500000);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    x002_cutscene_end();
    x002_flag_set(0x300);
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
  }
  else {
    x002_cutscene_begin();
    (*(volatile u32 *)0x06023B04) = 0x98c;
    x022_say(1,0x80);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605ED04) int f_0605ED04(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x98d;
  x022_say(-1,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605F050) int f_0605F050(void)
{
  int iVar1;
  int a0;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x434);
  a0 = 1;
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x98d;
    a0 = -1;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x98c;
  }
  x022_say(a0,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605F0B0) int f_0605F0B0(void)
{
  int iVar1;
  int a0;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x434);
  a0 = 1;
  if (iVar1 == 0) {
    s1st_sound_cmd(0x236);
    x022_wait(10);
    (*(volatile u32 *)0x06023B04) = 0x973;
    a0 = -1;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x98c;
  }
  x022_say(a0,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605F128) undefined4 f_0605F128(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x434);
  if (iVar1 != 0) {
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 1) {
      x022_actor_set_pos(0x44,0x2600000,0x6360000);
    }
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 4) {
      x022_actor_set_pos(0x44,0x3400000,0x5900000);
    }
    x022_actor_run_script_tgt(0x44,0,0x6060cf8);
    x022_actor_set_speed(0x44,0x80000,0x30000);
  }
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x022_actor_balloon ((s32 (*)())0x06070474)
int f_0605E084(void);

ORIG(0x0605E084) int f_0605E084(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x433);
  if (iVar1 == 0) {
    x002_cutscene_begin();
    s1st_sound_cmd(0xf0);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x1000;
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x2800000,0x3780000);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    x022_actor_turn_to(0,0x2000);
    x022_portrait_preload(3);
    x022_portrait_preload(0x3e);
    x022_portrait_preload(1);
    x022_actor_set_pos(0x3e,0x3700000,0x3a00000);
    x022_actor_set_pos(0x40,0x3b00000,0x3b00000);
    x022_actor_set_pos(0x41,0x3b00000,0x3900000);
    x022_actor_set_pos(0x3f,0x3d00000,0x3a00000);
    x022_actor_set_pos(0x42,0x3f00000,0x3b00000);
    x022_actor_set_pos(0x43,0x3f00000,0x3900000);
    x022_camera_follow(0x3e,1);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
    s1st_sound_cmd(0x18);
    x022_actor_set_anim(0x3e,2);
    x022_actor_walk_to(0x3e,0x2d00000,0x3a00000);
    x022_actor_set_anim(0x40,2);
    x022_actor_walk_to(0x40,0x3100000,0x3b00000);
    x022_actor_set_anim(0x41,2);
    x022_actor_walk_to(0x41,0x3100000,0x3900000);
    x022_actor_set_anim(0x3f,2);
    x022_actor_walk_to(0x3f,0x3300000,0x3a00000);
    x022_actor_set_anim(0x42,2);
    x022_actor_walk_to(0x42,0x3500000,0x3b00000);
    x022_actor_set_anim(0x43,2);
    x022_actor_walk_to(0x43,0x3500000,0x3900000);
    x022_actor_wait_move(0x43);
    x022_actor_set_anim(0x43,1);
    x022_actor_set_anim(0x3e,1);
    x022_actor_set_anim(0x40,1);
    x022_actor_set_anim(0x41,1);
    x022_actor_set_anim(0x3f,1);
    x022_actor_set_anim(0x42,1);
    x022_actor_set_anim(0x43,1);
    x022_actor_turn_toward(0x3e,0);
    x022_actor_turn_toward(0x40,0);
    x022_actor_turn_toward(0x41,0);
    x022_actor_turn_toward(0x3f,0);
    x022_actor_turn_toward(0x42,0);
    x022_actor_turn_toward(0x43,0);
    x022_camera_follow(0,1);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x2000;
    iVar1 = x022_actor_get(0);
    if (iVar1 != 0) {
      x022_actor_set_pos(1,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
    }
    x022_actor_set_anim(1,2);
    x022_actor_walk_to(1,0x2900000,0x3580000);
    iVar1 = x022_actor_get(0);
    if (iVar1 != 0) {
      x022_actor_set_pos(2,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
    }
    x022_actor_set_anim(2,2);
    x022_actor_walk_to(2,0x2600000,0x3580000);
    iVar1 = x022_actor_get(0);
    if (iVar1 != 0) {
      x022_actor_set_pos(3,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
    }
    x022_actor_set_anim(3,2);
    x022_actor_walk_to(3,0x2800000,0x3480000);
    x022_actor_wait_move(3);
    x022_actor_set_anim(3,1);
    x022_actor_set_anim(0,1);
    x022_actor_set_anim(1,1);
    x022_actor_set_anim(2,1);
    x022_actor_set_anim(3,1);
    x022_actor_turn_toward(0,0x3e);
    x022_actor_turn_toward(1,0x3e);
    x022_actor_turn_toward(2,0x3e);
    x022_actor_turn_toward(3,0x3e);
    x022_wait(0x14);
    x022_actor_boing(3,1);
    x022_wait(0xf);
    (*(volatile u32 *)0x06023B04) = 0x976;
    x022_say(3,0x80);
    x022_wait(0xf);
    x022_actor_boing(0x3e,1);
    x022_wait(0xf);
    (*(volatile u32 *)0x06023B04) = 0x977;
    x022_say(1,0x80);
    x022_wait(0xf);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
    x022_camera_follow(0x3f,1);
    x022_camera_wait();
    x022_wait(0x1e);
    x022_actor_boing(0x3f,1);
    x022_wait(10);
    (*(volatile u32 *)0x06023B04) = 0x978;
    x022_say(0x3f,0x80);
    x022_wait(10);
    x022_actor_set_anim(0x3f,4);
    x022_actor_wait_anim(0x3f);
    (*(volatile u32 *)0x06023B04) = 0x979;
    x022_say(0x3f,0x80);
    x022_wait(10);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x2000;
    x022_camera_follow(1,1);
    x022_camera_wait();
    x022_wait(0x1e);
    x022_actor_boing(1,1);
    x022_wait(10);
    x022_actor_set_anim(1,2);
    x022_actor_walk_to(1,0x2a00000,0x3680000);
    x022_actor_wait_move(1);
    x022_actor_set_anim(1,1);
    x022_actor_set_anim(1,1);
    x022_actor_turn_toward(1,0x3e);
    (*(volatile u32 *)0x06023B04) = 0x97a;
    x022_say(1,0x80);
    x022_wait(10);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x3000;
    x022_wait(10);
    x022_actor_turn_toward(0x3e,0x3f);
    x022_wait(10);
    x022_actor_turn_toward(0x3e,1);
    (*(volatile u32 *)0x06023B04) = 0x97b;
    x022_say(0x3e,0x80);
    x022_wait(10);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
    x022_camera_follow(0x3f,1);
    x022_camera_wait();
    x022_wait(0x1e);
    x022_actor_boing(0x3f,2);
    x022_wait(5);
    x022_actor_set_anim(0x3f,4);
    x022_actor_wait_anim(0x3f);
    (*(volatile u32 *)0x06023B04) = 0x97c;
    x022_say(0x3f,0x80);
    x022_portrait_preload(0);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x2000;
    x022_camera_follow(0,1);
    x022_camera_wait();
    x022_wait(0x1e);
    x022_actors_face_each_other(0,1);
    x022_wait(0xf);
    x022_actor_turn_toward(0,0x3e);
    x022_actor_turn_toward(1,0x3e);
    x022_wait(5);
    x022_actor_set_anim(0,4);
    x022_actor_wait_anim(0);
    (*(volatile u32 *)0x06023B04) = 0x97d;
    x022_say(0,0x80);
    x022_wait(0x14);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x3000;
    x022_camera_move(0x2d00000,-1,0x3a00000,1);
    x022_camera_wait();
    x022_wait(0x1e);
    x022_actor_set_anim(0x3e,4);
    x022_actor_wait_anim(0x3e);
    x022_wait(5);
    (*(volatile u32 *)0x06023B04) = 0x97e;
    x022_say(0x3e,0x80);
    x022_wait(10);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x6000;
    x022_wait(0x1e);
    x022_actor_turn_toward(0x3e,0x3f);
    x022_wait(0xf);
    x022_actor_set_anim(0x3e,3);
    x022_actor_wait_anim(0x3e);
    x022_wait(0xf);
    x022_actor_set_anim(0x40,3);
    x022_actor_set_anim(0x41,3);
    x022_actor_set_anim(0x42,3);
    x022_actor_set_anim(0x43,3);
    x022_actor_wait_anim(0x43);
    x022_wait(10);
    x022_actor_turn_to(0x3e,0);
    x022_wait(0xf);
    x022_actor_set_anim(0x3e,2);
    x022_actor_walk_to(0x3e,0x2d00000,0x3e00000);
    x022_actor_wait_move(0x3e);
    x022_actor_set_anim(0x3e,1);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x9000;
    x022_actor_balloon(1,0);
    x022_wait(0xf);
    (*(volatile u32 *)0x06023B04) = 0x97f;
    x022_say(1,0x80);
    x022_wait(0xf);
    x022_actor_set_anim(0x3e,1);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x9000;
    x022_camera_follow(1,1);
    x022_camera_wait();
    x022_wait(0x1e);
    x022_actor_turn_toward(0x3e,1);
    x022_wait(10);
    (*(volatile u32 *)0x06023B04) = 0x980;
    x022_say(1,0x80);
    x022_wait(0x1e);
    x022_actor_boing(0x3e,1);
    x022_wait(0xf);
    (*(volatile u32 *)0x06023B04) = 0x981;
    x022_say(0x3e,0x80);
    x022_wait(10);
    x022_actor_boing(0x3e,1);
    x022_wait(10);
    x022_actor_turn_toward(0x3e,0x3f);
    x022_wait(0x14);
    x022_actor_turn_toward(0x3e,1);
    x022_wait(5);
    x022_actor_set_anim(0x3e,2);
    x022_actor_walk_to(0x3e,0x2a80000,0x3900000);
    x022_actor_wait_move(0x3e);
    x022_actor_set_anim(0x3e,1);
    x022_actor_set_anim(0x3e,1);
    x022_actor_turn_toward(0x3e,1);
    x022_wait(5);
    x022_actor_set_anim(0x3e,3);
    x022_actor_wait_anim(0x3e);
    (*(volatile u32 *)0x06023B04) = 0x982;
    x022_say(0x3e,0x80);
    x022_wait(10);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
    x022_camera_follow(0x3f,1);
    x022_camera_wait();
    x022_wait(0x32);
    x022_actor_boing(0x3f,1);
    x022_wait(0x1e);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x9000;
    x022_camera_follow(0,1);
    x022_camera_wait();
    x022_wait(0x1e);
    x022_actors_face_each_other(0,1);
    x022_wait(0xf);
    (*(volatile u32 *)0x06023B04) = 0x983;
    x022_say(0x3e,0x80);
    x022_wait(5);
    x022_actor_boing(1,1);
    x022_actor_boing(0,1);
    x022_wait(10);
    x022_actor_turn_toward(1,0x3e);
    x022_actor_turn_toward(0,0x3e);
    x022_wait(10);
    x022_actor_set_anim(1,4);
    x022_actor_wait_anim(1);
    x022_wait(5);
    x022_actor_boing(0x3e,1);
    x022_actor_set_anim(0x3e,4);
    x022_actor_wait_anim(0x3e);
    (*(volatile u32 *)0x06023B04) = 0x984;
    x022_say(0x3e,0x80);
    x022_actor_turn_to(0x3e,0x2000);
    x022_wait(0xf);
    x022_actor_set_anim(0x3e,3);
    x022_actor_wait_anim(0x3e);
    x022_actor_set_anim(0x3e,2);
    x022_actor_walk_to(0x3e,0x2d00000,0x3b80000);
    x022_actor_wait_move(0x3e);
    x022_actor_set_anim(0x3e,1);
    x022_actor_set_anim(0x3e,2);
    x022_actor_walk_to(0x3e,0x2d00000,0x4f00000);
    x022_wait(10);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
    x022_camera_follow(0x3f,1);
    x022_camera_wait();
    x022_wait(0x1e);
    x022_actor_boing(0x3f,1);
    x022_wait(0x1e);
    x022_actor_set_anim(0x3f,4);
    x022_actor_wait_anim(0x3f);
    (*(volatile u32 *)0x06023B04) = 0x985;
    x022_say(0x3f,0x80);
    x022_wait(5);
    x022_actor_set_anim(0x40,3);
    x022_actor_set_anim(0x41,3);
    x022_actor_set_anim(0x42,3);
    x022_actor_set_anim(0x43,3);
    x022_actor_wait_anim(0x43);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
    x022_actor_run_script(0x40,0x606069c);
    x022_actor_run_script(0x41,0x60606f4);
    x022_actor_run_script(0x3f,0x6060740);
    x022_actor_run_script(0x42,0x6060794);
    x022_actor_run_script(0x43,0x60607f0);
    x022_wait(0x1e);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xa000;
    x022_camera_follow(0,1);
    x022_camera_wait();
    x022_wait(0x1e);
    x022_actors_face_each_other(0,1);
    x022_wait(10);
    x022_actor_set_anim(0,4);
    x022_actor_set_anim(1,4);
    x022_actor_wait_anim(1);
    x022_wait(10);
    x022_actor_boing(2,1);
    x022_wait(10);
    x022_say(2,0x80);
    x022_wait(10);
    x022_actor_set_anim(3,4);
    x022_actor_wait_anim(3);
    x022_wait(10);
    x022_say(3,0x80);
    x022_wait(10);
    x022_actor_turn_toward(0,2);
    x022_actor_turn_toward(1,3);
    x022_wait(0x14);
    x022_actor_set_anim(0,3);
    x022_actor_set_anim(1,3);
    x022_actor_wait_anim(1);
    x022_actor_set_pos(0x3e,0x10000000,0x10000000);
    x022_actor_set_pos(0x3f,0x10000000,0x10000000);
    x022_actor_set_pos(0x40,0x10000000,0x10000000);
    x022_actor_set_pos(0x41,0x10000000,0x10000000);
    x022_actor_set_pos(0x42,0x10000000,0x10000000);
    x022_actor_set_pos(0x43,0x10000000,0x10000000);
    x022_wait(0x14);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x2000;
    x022_wait(0xf);
    x022_actor_walk_to(1,0x2700000,0x3780000);
    x022_actor_wait_move(1);
    x022_actor_set_pos(1,0x10000000,0x10000000);
    x022_actor_walk_to(2,0x2700000,0x3780000);
    x022_actor_wait_move(2);
    x022_actor_set_pos(2,0x10000000,0x10000000);
    x022_actor_walk_to(3,0x2700000,0x3780000);
    x022_actor_wait_move(3);
    x022_actor_set_pos(3,0x10000000,0x10000000);
    s1st_sound_cmd(0xf0);
    x022_wait(0x2d);
    x002_play_scene_music();
    x002_cutscene_end();
    iVar1 = x002_flag_set(0x433);
  }
  return iVar1;
}

