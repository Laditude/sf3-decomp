/* X1RINCHR.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
void f_0605E5A4(void);
undefined4 f_0605E6FC(void);

ORIG(0x0605E5A4) void f_0605E5A4(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x40,0);
  x022_wait(10);
  (*(volatile u32 *)0x06023B04) = 0x970;
  x022_say_keep(0x40,0x80);
  iVar1 = x022_ask_yes_no(0,0);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x971;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x972;
  }
  x022_say(0x40,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E6FC) undefined4 f_0605E6FC(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x394);
  if (iVar1 != 0) {
    x022_cutscene_start(0x6060ad4);
    x022_set_talk(0x6060c0c);
  }
  x002_cutscene_end();
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605E07C(void);

ORIG(0x0605E07C) void f_0605E07C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3d,0);
  iVar1 = x002_flag_test(0x512);
  if (iVar1 == 0) {
    x022_portrait_preload(0x3d);
    x022_portrait_preload(3);
    x022_portrait_preload(0);
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x5500000,0x5500000);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    x022_actor_turn_toward(0,0x3d);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xe000;
    iVar1 = x022_actor_get(0);
    if (iVar1 != 0) {
      x022_actor_set_pos(1,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
    }
    iVar1 = x022_actor_get(0);
    if (iVar1 != 0) {
      x022_actor_set_pos(3,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
    }
    iVar1 = x022_actor_get(0);
    if (iVar1 != 0) {
      x022_actor_set_pos(2,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
    }
    x022_actor_set_anim(1,2);
    x022_actor_walk_to(1,0x5700000,0x5500000);
    x022_actor_set_anim(2,2);
    x022_actor_walk_to(2,0x5500000,0x5700000);
    x022_actor_set_anim(3,2);
    x022_actor_walk_to(3,0x5700000,0x5700000);
    x022_actor_wait_move(3);
    x022_actor_set_anim(3,1);
    x022_actor_turn_toward(1,0x3d);
    x022_actor_turn_toward(2,0x3d);
    x022_actor_turn_toward(3,0x3d);
    x022_actor_turn_toward(0x3d,0);
    x022_wait(10);
    (*(volatile u32 *)0x06023B04) = 0x979;
    x022_say(0x3d,0x80);
    x022_wait(10);
    x022_actor_boing(2,1);
    x022_wait(0xf);
    x022_say(2,0x80);
    x022_wait(10);
    x022_actor_set_anim(0x3d,3);
    x022_actor_wait_anim(0x3d);
    x022_wait(10);
    x022_say(0x3d,0x80);
    x022_wait(10);
    x022_actor_boing(3,1);
    x022_wait(10);
    x022_say(3,0x80);
    x022_wait(10);
    x022_actor_set_anim(1,4);
    x022_actor_wait_anim(1);
    x022_wait(10);
    x022_say(1,0x80);
    x022_wait(10);
    x022_actor_boing(0x3d,1);
    x022_wait(10);
    x022_actor_set_anim(0x3d,4);
    x022_actor_wait_anim(0x3d);
    x022_wait(10);
    x022_say(0x3d,0x80);
    x022_wait(10);
    x022_actor_boing(0,1);
    x022_wait(10);
    x022_say(0,0x80);
    x022_portrait_preload(1);
    x022_wait(10);
    x022_actor_boing(1,1);
    x022_wait(10);
    x022_actor_set_anim(1,3);
    x022_actor_wait_anim(1);
    x022_wait(10);
    x022_say(1,0x80);
    x022_portrait_preload(0x3d);
    x022_wait(10);
    x022_actor_boing(2,1);
    x022_actor_boing(3,1);
    x022_wait(0xf);
    x022_actors_face_each_other(2,3);
    x022_wait(0x14);
    x022_actor_set_anim(2,3);
    x022_actor_set_anim(3,3);
    x022_actor_wait_anim(3);
    x022_wait(10);
    x022_actor_turn_toward(2,0x3d);
    x022_actor_turn_toward(3,0x3d);
    x022_actor_boing(0x3d,1);
    x022_wait(10);
    x022_actor_set_anim(0x3d,4);
    x022_actor_wait_anim(0x3d);
    x022_wait(10);
    x022_say(0x3d,0x80);
    x022_portrait_preload(2);
    x022_wait(10);
    x022_actor_turn_to(0x3d,0x4000);
    x022_wait(0x14);
    x022_actors_face_each_other(0,1);
    x022_actors_face_each_other(2,3);
    x022_wait(0x1e);
    x022_actor_turn_toward(0,0x3d);
    x022_actor_turn_toward(1,0x3d);
    x022_actor_turn_toward(2,0x3d);
    x022_actor_turn_toward(3,0x3d);
    x022_wait(10);
    x022_actor_boing(2,1);
    x022_wait(10);
    x022_say(2,0x80);
    x022_portrait_preload(3);
    x022_wait(10);
    x022_actor_boing(0x3d,1);
    x022_wait(10);
    x022_actor_set_anim(0x3d,3);
    x022_actor_wait_anim(0x3d);
    x022_wait(10);
    x022_say(0x3d,0x80);
    x022_wait(10);
    x022_actor_boing(3,1);
    x022_wait(10);
    x022_actor_set_anim(3,4);
    x022_actor_wait_anim(3);
    x022_wait(10);
    x022_say(3,0x80);
    x022_portrait_preload(0x3d);
    x022_wait(10);
    x022_actor_boing(0x3d,1);
    x022_wait(10);
    x022_actor_set_anim(0x3d,3);
    x022_actor_wait_anim(0x3d);
    x022_wait(10);
    x022_say(0x3d,0x80);
    x022_portrait_preload(1);
    x022_wait(10);
    x022_actors_face_each_other(0,1);
    x022_actors_face_each_other(2,3);
    x022_wait(0x14);
    x022_actor_turn_toward(0,0x3d);
    x022_actor_turn_toward(1,0x3d);
    x022_actor_turn_toward(2,0x3d);
    x022_actor_turn_toward(3,0x3d);
    x022_wait(10);
    x022_actor_boing(1,1);
    x022_wait(10);
    x022_say(1,0x80);
    x022_portrait_preload(0);
    x022_wait(10);
    x022_actor_turn_toward(0x3d,0);
    x022_wait(10);
    x022_actor_set_anim(0x3d,3);
    x022_actor_wait_anim(0x3d);
    x022_wait(10);
    x022_say(0x3d,0x80);
    x022_wait(10);
    x022_actor_boing(0,1);
    x022_actor_boing(1,1);
    x022_actor_boing(2,1);
    x022_actor_boing(3,1);
    x022_wait(10);
    x022_actor_set_anim(0,4);
    x022_actor_wait_anim(0);
    x022_wait(10);
    x022_say(0,0x80);
    x022_portrait_preload(0);
    x022_wait(10);
    x022_actor_boing(0x3d,1);
    x022_wait(10);
    x022_say(0x3d,0x80);
    x022_wait(10);
    x022_actors_face_each_other(0,1);
    x022_actors_face_each_other(2,3);
    x022_wait(0x14);
    x022_actor_set_anim(0,3);
    x022_actor_set_anim(1,3);
    x022_actor_set_anim(2,3);
    x022_actor_set_anim(3,3);
    x022_actor_wait_anim(3);
    x022_wait(0x14);
    x022_actor_set_anim(1,2);
    x022_actor_walk_to(1,0x5500000,0x5500000);
    x022_actor_set_anim(2,2);
    x022_actor_walk_to(2,0x5500000,0x5500000);
    x022_actor_set_anim(3,2);
    x022_actor_walk_to(3,0x5500000,0x5500000);
    x022_actor_wait_move(3);
    x022_actor_set_anim(3,1);
    x022_actor_set_pos(1,0x10000000,0x10000000);
    x022_actor_set_pos(2,0x10000000,0x10000000);
    x022_actor_set_pos(3,0x10000000,0x10000000);
    x002_flag_set(0x512);
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x989;
    x022_say(0x3d,0x80);
  }
  x022_actor_turn_to(0x3d,0x4000);
  x022_wait(10);
  x002_cutscene_end();
  return;
}

