/* X1BAL_2.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605F2F0 ((s32 (*)())FN(0x0605F2F0))
#define f_0605F368 ((s32 (*)())FN(0x0605F368))
#define f_0605FBCC ((s32 (*)())FN(0x0605FBCC))
void f_0605E080(void);
int f_0605E0E8(void);
undefined4 f_0605E148(void);
void f_0605E1C8(void);
void f_0605E470(void);
void f_0605E54C(void);
void f_0605E63C(void);

ORIG(0x0605E080) void f_0605E080(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x404);
  if (iVar1 == 0) {
    iVar1 = x002_flag_test(0x280);
    if (iVar1 == 0) {
      f_0605E54C();
      x002_flag_set(0x280);
    }
  }
  else {
    f_0605E63C();
  }
  return;
}

ORIG(0x0605E0E8) int f_0605E0E8(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0605FBCC(1,0xb,8,0x26,0xffffffff);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E148) undefined4 f_0605E148(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x404);
  if (iVar1 != 0) {
    x022_actor_set_pos(0x3d,0x4f00000,0x4100000);
    x022_actor_turn_to(0x3d,-0x4000);
    x002_flag_set(0x281);
  }
  iVar1 = x002_flag_test(0x403);
  if ((iVar1 != 0) && (iVar1 = x002_flag_test(0x404), iVar1 == 0)) {
    f_0605E1C8();
    x002_flag_set(0x404);
    x002_flag_set(0x281);
  }
  return 0;
}

ORIG(0x0605E1C8) void f_0605E1C8(void)
{
  x002_cutscene_begin();
  x022_load_char_sprites(0x605ff24,0x278000);
  s1st_load_wait();
  x022_actors_add(0x605fe58);
  x022_portrait_preload(5);
  x022_portrait_preload(0x3e);
  x022_portrait_preload(0x3d);
  x022_camera_follow(0x40,0);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x3000;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  (*(volatile u32 *)0x06023B04) = 0x9a9;
  x022_actor_set_pos(1,0x4100000,0x3800000);
  x022_actor_set_anim(1,2);
  x022_actor_walk_to(1,0x4100000,0x3a00000);
  x022_actor_wait_move(1);
  x022_actor_set_anim(1,1);
  x022_actor_turn_toward(1,0x3d);
  x022_actor_set_pos(0x3f,0x4100000,0x3800000);
  x022_actor_set_anim(0x3f,2);
  x022_actor_walk_to(0x3f,0x4100000,0x3600000);
  x022_actor_wait_move(0x3f);
  x022_actor_set_anim(0x3f,1);
  x022_actor_turn_toward(0x3f,0x3d);
  x022_actor_set_pos(5,0x4100000,0x3800000);
  x022_actor_set_anim(5,2);
  x022_actor_walk_to(5,0x4500000,0x3b00000);
  x022_actor_wait_move(5);
  x022_actor_set_anim(5,1);
  x022_actor_turn_toward(5,0x3d);
  x022_say(0x3e,0x80);
  x022_actor_set_anim(5,3);
  x022_actor_wait_anim(5);
  x022_say(5,0x80);
  x022_portrait_preload(0x3f);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3e,0x3d);
  x022_say(0x3e,0x80);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3d,0x3e);
  x022_say(0x3d,0x80);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3d,5);
  x022_say(0x3d,0x80);
  x022_say(0x3d,0x80);
  x022_wait(0x14);
  x022_actor_set_anim(0x3f,3);
  x022_actor_wait_anim(0x3f);
  x022_say(0x3f,0x80);
  x022_wait(0x14);
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x4f00000,0x4100000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d,1);
  x022_actor_turn_toward(0x3d,5);
  x022_say(0x3d,0x80);
  x022_actor_set_anim(1,2);
  x022_actor_walk_to(1,0x4100000,0x3800000);
  x022_actor_wait_move(1);
  x022_actor_set_anim(1,1);
  x022_actor_set_pos(1,0x10000000,0x10000000);
  x022_actor_set_anim(0x3f,2);
  x022_actor_walk_to(0x3f,0x4100000,0x3800000);
  x022_actor_wait_move(0x3f);
  x022_actor_set_anim(0x3f,1);
  x022_actor_set_pos(0x3f,0x10000000,0x10000000);
  x022_actor_set_anim(5,2);
  x022_actor_walk_to(5,0x4100000,0x3800000);
  x022_actor_wait_move(5);
  x022_actor_set_anim(5,1);
  x022_actor_set_pos(5,0x10000000,0x10000000);
  x022_camera_follow(0,1);
  x022_actor_set_pos(0x40,0x10000000,0x10000000);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E470) void f_0605E470(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x404);
  if (iVar1 == 0) {
    iVar1 = x002_flag_test(0x280);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x989;
    }
    else {
      (*(volatile u32 *)0x06023B04) = 0x98c;
    }
    x022_actor_turn_toward(0x3d,0);
    x022_say(0x3d,0x80);
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9b0;
    x022_say(0x3d,0x80);
    iVar1 = x002_flag_test(0x281);
    if (iVar1 == 0) {
      x022_actor_set_anim(0x3d,2);
      x022_actor_walk_to(0x3d,0x4f00000,0x4100000);
      x022_actor_wait_move(0x3d);
      x022_actor_set_anim(0x3d,1);
      x022_actor_turn_toward(0x3d,0);
      x002_flag_set(0x281);
    }
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605E54C) void f_0605E54C(void)
{
  x002_cutscene_begin();
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x1000;
  (*(volatile u32 *)0x06023B04) = 0x98a;
  x022_actor_set_speed(0x3d,0xa0000,0x50000);
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x4600000,0x3e00000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d,1);
  x022_actors_face_each_other(0,0x3d);
  x022_say(0x3d,0x80);
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x4c00000,0x4100000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d,1);
  x022_actor_set_pos(0,0x4f00000,0x4100000);
  x022_say(0x3d,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E63C) void f_0605E63C(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(2);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x1000;
  s1st_sound_cmd(0x234);
  f_0605F2F0(0x12,0x605fd64);
  f_0605F368(0x12);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x4d00000,0x4200000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
  x002_cutscene_end();
  return;
}

