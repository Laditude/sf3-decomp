/* X1YAKA3.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x005_camera_shake ((s32 (*)())0x0603CAB0)
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0605F264 ((s32 (*)())FN(0x0605F264))
#define f_0605F2DC ((s32 (*)())FN(0x0605F2DC))
void f_0605E07C(void);
void f_0605E558(void);
undefined4 f_0605E608(void);

ORIG(0x0605E07C) void f_0605E07C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x42f);
  if (iVar1 == 0) {
    iVar1 = x022_actor_get(0);
    if (*(short *)(iVar1 + 8) < 0) {
      iVar1 = x022_actor_get(0);
      if (0x1fff < -(int)*(short *)(iVar1 + 8)) goto LAB_0605e4d2;
    }
    else {
      iVar1 = x022_actor_get(0);
      if ((short)0x1fff < *(short *)(iVar1 + 8)) goto LAB_0605e4d2;
    }
    s1st_sound_cmd(0);
    (*(volatile u32 *)0x06023B04) = 0x987;
    x022_say(-1,0x80);
    x022_wait(0x14);
    x022_actor_turn_to(0,0x4000);
    x022_wait(0x14);
    x022_actor_turn_to(0,-0x6000);
    x022_wait(0x28);
    x022_actor_turn_to(0,0x6000);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x5000;
    x022_wait(0x1e);
    s1st_sound_cmd(0x1e);
    x022_actor_set_pos(0x3d,0xf00000,0x500000);
    x022_actor_hop(0x3d,2);
    s1st_sound_cmd(0x22e);
    x022_actor_walk_to(0x3d,0x1100000,0x700000);
    x022_actor_wait_move(0x3d);
    x022_actor_turn_toward(0x3d,0);
    x022_wait(0x1e);
    x022_say(0x3d,0x80);
    x022_wait(0x1e);
    x022_actor_set_anim(0x3d,2);
    x022_actor_walk_to(0x3d,0xea0000,0x720000);
    x022_actor_wait_move(0x3d);
    x022_actor_set_anim(0x3d,1);
    x022_actor_turn_toward(0x3d,0);
    x022_wait(0x14);
    x022_say_keep(0x3d,0x80);
    iVar1 = x022_ask_yes_no(0,0);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x98a;
    }
    else {
      (*(volatile u32 *)0x06023B04) = 0x98b;
    }
    x022_say(0x3d,0x80);
    x022_wait(10);
    x022_actor_set_anim(0x3d,2);
    x022_actor_walk_to(0x3d,0xa10000,0x730000);
    x022_actor_wait_move(0x3d);
    x022_actor_set_anim(0x3d,1);
    x022_wait(0x1e);
    x022_actor_set_anim(0x3d,2);
    x022_actor_walk_to(0x3d,0xce0000,0x720000);
    x022_actor_wait_move(0x3d);
    x022_actor_set_anim(0x3d,1);
    x022_wait(0x1e);
    x022_actor_boing(0x3d,1);
    x022_wait(10);
    x022_actor_turn_toward(0x3d,0);
    x022_wait(10);
    (*(volatile u32 *)0x06023B04) = 0x98c;
    x022_say(0x3d,0x80);
    x022_wait(0x1e);
    x022_actor_boing(0x3d,1);
    x022_wait(10);
    x022_actor_set_anim(0x3d,3);
    x022_actor_wait_anim(0x3d);
    x022_wait(10);
    x022_say(0x3d,0x80);
    s1st_sound_cmd(0x22e);
    x022_actor_hop(0x3d,2);
    x022_wait(0xf);
    x022_say(0x3d,0x80);
    x022_wait(0xf);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x1000;
    x022_actor_run_script_tgt(0,0x1003d,0x605ff78);
    x022_actor_run_script(0x3d,0x605fcd8);
    x022_actor_wait_script(0x3d);
    x022_actor_run_script(0,0x605fe48);
    x022_actor_set_anim(0,1);
    s1st_sound_cmd(0x22f);
    x022_actor_hop(0x3d,3);
    x022_actor_walk_to(0x3d,0xa50000,0xe70000);
    x022_actor_wait_move(0x3d);
    iVar1 = x022_actor_get(0x3b);
    if (iVar1 != 0) {
      x022_actor_set_pos(0xf,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
    }
    x022_actor_set_pos(0x3b,0x10000000,0x10000000);
    x022_actor_set_pos(0x3d,0x10000000,0x10000000);
    x022_wait(0x1e);
    s1st_sound_cmd(0x22e);
    x022_wait(2);
    s1st_sound_cmd(0x22e);
    x022_wait(4);
    s1st_sound_cmd(0x22e);
    x022_wait(8);
    s1st_sound_cmd(0x22e);
    x022_wait(4);
    s1st_sound_cmd(0x22e);
    x022_wait(3);
    s1st_sound_cmd(0x22e);
    x022_wait(5);
    s1st_sound_cmd(0x22e);
    x022_wait(0xf);
    s1st_sound_cmd(0x209);
    x022_wait(0xf);
    s1st_sound_cmd(0x209);
    x022_wait(10);
    x022_actor_turn_toward(0xf,0);
    x022_wait(0x14);
    x022_say(0xf,0x80);
    x022_wait(0x1e);
    x022_say(0xf,0x80);
    x022_wait(0x14);
    x022_actor_set_speed(0xf,0xc0000,0x60000);
    x022_actor_set_anim(0xf,2);
    x022_actor_walk_to(0xf,0xa00000,0x1c0000);
    s1st_sound_cmd(0x209);
    x022_wait(5);
    s1st_sound_cmd(0x209);
    x022_wait(5);
    s1st_sound_cmd(0x209);
    x022_wait(5);
    s1st_sound_cmd(0x209);
    s1st_sound_cmd(0x222);
    x022_actor_set_pos(0xf,0x10000000,0x10000000);
    x022_wait(5);
    s1st_sound_cmd(0x209);
    x022_wait(5);
    s1st_sound_cmd(0x230);
    x022_wait(10);
    s1st_sound_cmd(0);
    x005_camera_shake(0xa0000,1);
    s1st_sound_cmd(0x223);
    x022_wait(5);
    s1st_sound_cmd(0x223);
    x022_wait(10);
    x005_camera_shake(0,0);
    x002_flag_set(0x42f);
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x991;
    x022_say(-1,0x80);
  }
LAB_0605e4d2:
  x002_cutscene_end();
  return;
}

ORIG(0x0605E558) void f_0605E558(void)
{
  x002_prefetch_exit(1);
  x002_cutscene_begin();
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
  f_0605F264(0x3d,0x60605f8);
  f_0605F264(0x3e,0x6060628);
  f_0605F2DC(0x3e);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0xa00000,0x280000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x002_cutscene_end();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  return;
}

ORIG(0x0605E608) undefined4 f_0605E608(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x42f);
  if (iVar1 != 0) {
    x022_actor_set_pos(0x3d,0x10000000,0x10000000);
    x022_actor_set_pos(0xf,0x10000000,0x10000000);
    x022_actor_set_pos(0x3b,0x10000000,0x10000000);
  }
  return 0;
}

