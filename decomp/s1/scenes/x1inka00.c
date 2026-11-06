/* X1INKA00.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_06061DB0 ((s32 (*)())0x06061DB0)
int f_0605E098(void);
int f_0605E680(void);
int f_0605F2B0(void);
int f_0605F6CC(void);
void f_0605FB58(void);
int f_0605FBD4(void);
int f_0605FC0C(void);
undefined4 f_0605FC44(void);

ORIG(0x0605E098) int f_0605E098(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x39b);
  if (iVar1 == 0) {
    x002_prefetch_exit(1);
    iVar1 = x002_flag_test(0x52c);
    if (iVar1 == 0) {
      x002_cutscene_begin();
      *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x6000;
      x022_camera_follow(0,1);
      x022_actor_set_anim(0,2);
      x022_actor_walk_to(0,0x5500000,0x3b00000);
      x022_actor_wait_move(0);
      x022_actor_set_anim(0,1);
      x022_actor_turn_to(0,-0x4000);
      iVar1 = x022_actor_get(0);
      if (iVar1 != 0) {
        x022_actor_set_pos(1,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
      }
      x022_actor_set_anim(1,2);
      x022_actor_walk_to(1,0x5700000,0x3d00000);
      x022_actor_wait_move(1);
      x022_actor_set_anim(1,1);
      x022_actor_turn_toward(1,0);
      iVar1 = x022_actor_get(0);
      if (iVar1 != 0) {
        x022_actor_set_pos(0x12,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
      }
      x022_actor_set_anim(0x12,2);
      x022_actor_walk_to(0x12,0x5700000,0x3700000);
      x022_actor_wait_move(0x12);
      x022_actor_set_anim(0x12,1);
      x022_actor_turn_toward(0x12,0);
      iVar1 = x022_actor_get(0);
      if (iVar1 != 0) {
        x022_actor_set_pos(0x3d,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
      }
      x022_actor_set_anim(0x3d,2);
      x022_actor_walk_to(0x3d,0x5500000,0x3900000);
      x022_actor_wait_move(0x3d);
      x022_actor_set_anim(0x3d,1);
      x022_actor_turn_toward(0x3d,0);
      x022_actor_set_pos(0x3e,0x3900000,0x3900000);
      x022_actor_set_pos(0x3f,0x3900000,0x3700000);
      x022_wait(0x14);
      x022_actor_boing(1,1);
      x022_wait(10);
      (*(volatile u32 *)0x06023B04) = 0x966;
      x022_say(1,0x80);
      x022_wait(0x14);
      s1st_sound_cmd(0xf0);
      x022_say(0x3e,0x80);
      x022_wait(10);
      s1st_sound_cmd(0x11);
      x022_actor_balloon(0,0);
      x022_actor_balloon(1,0);
      x022_actor_balloon(0x12,0);
      x022_actor_balloon(0x3d,0);
      x022_actor_boing(0,1);
      x022_actor_boing(1,1);
      x022_actor_boing(0x12,1);
      x022_actor_boing(0x3d,1);
      x022_wait(10);
      x022_actor_turn_to(1,-0x4000);
      x022_actor_turn_to(0x12,-0x4000);
      x022_actor_turn_to(0x3d,-0x4000);
      x022_wait(0x1e);
      x022_camera_set_speed(0x3c0000,0x1e0000);
      *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xa000;
      x022_camera_follow(0x3e,1);
      x022_camera_wait();
      x022_wait(0x1e);
      x022_say(0,0x80);
      x022_wait(0x14);
      x022_actor_turn_toward(0x3e,0x3f);
      x022_wait(10);
      x022_actor_set_anim(0x3e,3);
      x022_actor_wait_anim(0x3e);
      x022_wait(10);
      x022_actor_turn_to(0x3e,0x4000);
      x022_wait(10);
      x022_say(0x3e,0x80);
      x022_wait(10);
      x022_actor_boing(0x3e,1);
      x022_wait(10);
      x022_say(0x3e,0x80);
      x022_wait(10);
      x022_actor_boing(0x3f,1);
      x022_wait(10);
      x022_say(0x3f,0x80);
      x022_wait(0x14);
      x022_actor_set_anim(0x3e,4);
      x022_actor_wait_anim(0x3e);
      x022_wait(10);
      x022_say(0x3e,0x80);
      x022_wait(10);
      x022_say(0x12,0x80);
      x022_wait(0x14);
      x022_actor_set_anim(0x3e,3);
      x022_actor_wait_anim(0x3e);
      x022_wait(10);
      x022_say(0x3e,0x80);
      x022_wait(0xf);
      x022_say(1,0x80);
      x022_wait(10);
      x022_actor_set_anim(0x3e,4);
      x022_actor_wait_anim(0x3e);
      x022_wait(10);
      x022_say(0x3e,0x80);
      x022_wait(10);
      x022_say(0x3d,0x80);
      x022_wait(10);
      x022_actor_set_anim(0x3e,3);
      x022_actor_wait_anim(0x3e);
      x022_wait(0x14);
      x022_say(0x3e,0x80);
      x022_wait(10);
      x022_say(0,0x80);
      x022_wait(10);
      x022_actor_set_anim(0x3e,4);
      x022_actor_wait_anim(0x3e);
      x022_wait(10);
      x022_actor_set_anim(0x3e,6);
      x022_actor_wait_anim(0x3e);
      s1st_sound_cmd(0x21d);
      x022_set_color_base(200,0,0);
      s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
      s1st_fade_wait();
      x022_set_color_base(0,0,0);
      s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
      s1st_fade_wait();
      x022_say(0x3e,0x80);
      x022_wait(0x14);
      x022_actor_turn_toward(0x3e,0x3f);
      x022_wait(0x14);
      x022_actor_turn_toward(0x3f,0x3e);
      x022_wait(10);
      x022_say(0x3e,0x80);
      x022_wait(0x14);
      s1st_sound_cmd(0x214);
      x022_actor_run_script(0x3e,0x6061dfc);
      x022_actor_wait_script(0x3e);
      x022_wait(10);
      *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xb000;
      x022_camera_move(0x2100000,-1,0x3100000,1);
      x022_camera_wait();
      s1st_sound_cmd(0x22d);
      x022_actor_set_pos(0x3e,0x2100000,0x3100000);
      x022_actor_run_script(0x3e,0x6061e50);
      x022_actor_wait_script(0x3e);
      x022_wait(0x14);
      x022_actor_turn_to(0x3e,0x4000);
      x022_wait(10);
      *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x6000;
      x022_camera_follow(0,1);
      x022_camera_wait();
      x022_wait(0x1e);
      x022_actors_face_each_other(0,0x3d);
      x022_actors_face_each_other(1,0x12);
      x022_wait(0x14);
      x022_say(0x12,0x80);
      x022_wait(10);
      x022_actor_set_anim(1,4);
      x022_actor_wait_anim(1);
      x022_wait(10);
      x022_actor_boing(0x3d,1);
      x022_wait(10);
      x022_say(0x3d,0x80);
      x022_wait(10);
      x022_actor_turn_to(0x3d,-0x4000);
      x022_wait(0x14);
      x022_say(0x3d,0x80);
      x022_wait(10);
      x022_actor_turn_to(0,-0x4000);
      x022_actor_turn_to(1,-0x4000);
      x022_actor_turn_to(0x12,-0x4000);
      x022_wait(0xf);
      x022_actor_set_anim(0,3);
      x022_actor_set_anim(1,3);
      x022_actor_set_anim(0x12,3);
      x022_actor_wait_anim(0x12);
      x002_flag_set(0x52c);
      iVar1 = x002_cutscene_end();
      *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
    }
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  }
  return iVar1;
}

ORIG(0x0605E680) int f_0605E680(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x52e);
  if (iVar1 == 0) {
    x002_cutscene_begin();
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
    x022_wait(0x1e);
    x022_actor_set_pos(0x40,0x6500000,0x2b00000);
    x022_actor_set_pos(0x41,0x6300000,0x2d00000);
    (*(volatile u32 *)0x06023B04) = 0x991;
    x022_say(0x40,0x80);
    x022_wait(10);
    x022_actor_balloon(0,0);
    x022_actor_run_script(0,0x6062900);
    x022_actor_wait_script(0);
    x022_actor_run_script(0,0x6062900);
    x022_actor_set_anim(0x40,2);
    x022_actor_walk_to(0x40,0x6500000,0x2400000);
    x022_actor_set_anim(0x41,2);
    x022_actor_walk_to(0x41,0x6300000,0x2600000);
    x022_actor_wait_move(0x41);
    x022_actor_set_anim(0x41,1);
    x022_actor_set_anim(0x40,2);
    x022_actor_turn_to(0x40,-0x4000);
    x022_actor_turn_to(0x41,-0x4000);
    iVar1 = x022_actor_get(0);
    if (iVar1 != 0) {
      x022_actor_set_pos(1,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
    }
    iVar1 = x022_actor_get(0);
    if (iVar1 != 0) {
      x022_actor_set_pos(0x3d,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
    }
    iVar1 = x022_actor_get(0);
    if (iVar1 != 0) {
      x022_actor_set_pos(0x12,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
    }
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x5d00000,0x2500000);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    x022_actor_set_anim(1,2);
    x022_actor_walk_to(1,0x5b00000,0x2700000);
    x022_actor_set_anim(0x3d,2);
    x022_actor_walk_to(0x3d,0x5b00000,0x2300000);
    x022_actor_set_anim(0x12,2);
    x022_actor_walk_to(0x12,0x5b00000,0x2100000);
    x022_actor_wait_move(0x12);
    x022_actor_set_anim(0x12,1);
    x022_actor_set_anim(1,1);
    x022_actor_set_anim(0x3d,1);
    x022_actor_turn_to(0,0x4000);
    x022_actor_turn_to(1,0x4000);
    x022_actor_turn_to(0x3d,0x4000);
    x022_actor_turn_to(0x12,0x4000);
    x022_wait(0x14);
    x022_actor_set_anim(0x40,3);
    x022_actor_set_anim(0x41,3);
    x022_actor_wait_anim(0x41);
    x022_wait(10);
    x022_say(0x41,0x80);
    x022_wait(10);
    x022_actors_face_each_other(0x40,0x41);
    x022_wait(0x14);
    x022_actor_turn_to(0x40,-0x4000);
    x022_actor_turn_to(0x41,-0x4000);
    x022_wait(10);
    x022_actor_boing(0x40,1);
    x022_wait(10);
    x022_say(0x40,0x80);
    x022_wait(10);
    x022_actor_boing(0,1);
    x022_wait(10);
    x022_say(0,0x80);
    x022_wait(10);
    x022_actor_boing(0x41,1);
    x022_wait(10);
    x022_actor_set_anim(0x41,4);
    x022_actor_wait_anim(0x41);
    x022_wait(10);
    x022_say(0x41,0x80);
    x022_wait(10);
    x022_actor_boing(1,1);
    x022_wait(10);
    x022_say(1,0x80);
    x022_wait(10);
    x022_actors_face_each_other(0x40,0x41);
    x022_wait(0x14);
    x022_actor_turn_to(0x40,-0x4000);
    x022_actor_turn_to(0x41,-0x4000);
    x022_wait(10);
    x022_say(0x40,0x80);
    x022_wait(10);
    x022_actor_set_anim(0x3d,4);
    x022_actor_wait_anim(0x3d);
    x022_wait(10);
    x022_say(0x3d,0x80);
    x022_wait(10);
    x022_actor_turn_toward(0x12,0x3d);
    x022_wait(10);
    x022_say(0x12,0x80);
    x022_wait(10);
    x022_actor_turn_toward(0x3d,0x12);
    x022_wait(10);
    x022_actor_set_anim(0x3d,3);
    x022_actor_wait_anim(0x3d);
    x022_wait(10);
    x022_say(0x3d,0x80);
    x022_wait(10);
    x022_actors_face_each_other(0,1);
    x022_wait(0x14);
    x022_actor_turn_toward(0,0x3d);
    x022_actor_turn_toward(1,0x3d);
    x022_wait(10);
    x022_actor_turn_toward(0x3d,0);
    x022_wait(10);
    x022_actor_set_anim(0x3d,3);
    x022_actor_wait_anim(0x3d);
    x022_wait(10);
    x022_say(0x3d,0x80);
    x022_wait(10);
    x022_actor_turn_to(0x3d,0x4000);
    x022_wait(10);
    x022_actor_set_anim(0x3d,3);
    x022_actor_wait_anim(0x3d);
    x022_wait(10);
    x022_say(0x3d,0x80);
    x022_wait(10);
    x022_actors_face_each_other(0x40,0x41);
    x022_wait(0x14);
    x022_actor_turn_to(0x40,-0x4000);
    x022_actor_turn_to(0x41,-0x4000);
    x022_wait(10);
    x022_actor_set_anim(0x40,3);
    x022_actor_set_anim(0x41,3);
    x022_actor_wait_anim(0x41);
    x022_wait(10);
    x022_say(0x41,0x80);
    x022_wait(10);
    x022_actor_set_anim(0x3d,3);
    x022_actor_wait_anim(0x3d);
    x022_wait(10);
    x022_actor_turn_toward(0x3d,0);
    x022_wait(10);
    x022_say(0x3d,0x80);
    x022_wait(10);
    x022_actor_set_anim(0,3);
    x022_actor_set_anim(1,3);
    x022_actor_set_anim(0x12,3);
    x022_actor_wait_anim(0x12);
    x022_actor_set_anim(1,2);
    x022_actor_set_anim(0x3d,2);
    x022_actor_set_anim(0x12,2);
    iVar1 = x022_actor_get(0);
    if (iVar1 != 0) {
      x022_actor_walk_to(1,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
    }
    iVar1 = x022_actor_get(0);
    if (iVar1 != 0) {
      x022_actor_walk_to(0x3d,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
    }
    iVar1 = x022_actor_get(0);
    if (iVar1 != 0) {
      x022_actor_walk_to(0x12,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
    }
    x022_actor_wait_move(0x12);
    x022_actor_set_pos(1,0x10000000,0x10000000);
    x022_actor_set_pos(0x3d,0x10000000,0x10000000);
    x022_actor_set_pos(0x12,0x10000000,0x10000000);
    x002_cutscene_end();
    iVar1 = x002_flag_set(0x52e);
  }
  return iVar1;
}

ORIG(0x0605F2B0) int f_0605F2B0(void)
{
  u32 pipe_frame[34];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  
  iVar1 = x002_flag_test(0x560);
  if (iVar1 == 0) {
    iVar1 = 0;
  }
  else {
    f_06061DB0(((undefined1 *)((u8 *)pipe_frame + 0x0)),0x605f250,8);
    x002_cutscene_begin();
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x6000;
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x1300000,0x3100000);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    iVar1 = x022_actor_get(0);
    if (iVar1 != 0) {
      x022_actor_set_pos(0x13,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
    }
    iVar1 = x022_actor_get(0);
    if (iVar1 != 0) {
      x022_actor_set_pos(0x3d,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
    }
    x022_actor_set_anim(0x3d,2);
    x022_actor_walk_to(0x3d,0x1100000,0x3100000);
    x022_actor_wait_move(0x3d);
    x022_actor_set_anim(0x3d,1);
    x022_actor_set_anim(0x13,2);
    x022_actor_walk_to(0x13,0x1200000,0x3700000);
    x022_actor_wait_move(0x13);
    x022_actor_set_anim(0x13,1);
    x022_actor_turn_to(0,0);
    x022_actor_turn_to(0x3d,0);
    x022_actor_turn_to(0x13,-0x8000);
    x022_wait(0x1e);
    x022_actor_set_anim(0x13,3);
    x022_actor_wait_anim(0x13);
    x022_wait(10);
    (*(volatile u32 *)0x06023B04) = 0x9b6;
    x022_say(0x13,0x80);
    x022_wait(10);
    x022_actor_set_anim(0x3d,3);
    x022_actor_wait_anim(0x3d);
    x022_wait(10);
    x022_say(0x3d,0x80);
    x022_wait(10);
    x022_actor_set_anim(0x13,3);
    x022_actor_wait_anim(0x13);
    x022_wait(10);
    x022_say(0x13,0x80);
    x022_wait(10);
    iVar1 = x002_flag_test(0x51e);
    if (iVar1 == 0) {
      x022_actor_boing(0x13,1);
      x022_wait(10);
      x022_say(0x13,0x80);
      x022_wait(10);
      x022_actor_set_anim(0x13,2);
      x022_actor_walk_to(0x13,0x1100000,0x3300000);
      x022_actor_wait_move(0x13);
      x022_actor_set_anim(0x13,1);
      x022_actor_turn_to(0x13,-0x8000);
      x022_wait(10);
      s1st_sound_cmd(0x108);
      x022_say(-1,0x80);
      x022_wait(10);
      x022_actor_set_anim(0x13,2);
      x022_actor_walk_to(0x13,0x1200000,0x3700000);
      x022_actor_wait_move(0x13);
      x022_actor_set_anim(0x13,1);
      x022_actor_turn_to(0x13,-0x8000);
      x022_wait(10);
      x022_actor_set_anim(0x13,3);
      x022_actor_wait_anim(0x13);
      x022_wait(10);
      x022_say(0x13,0x80);
      x022_wait(10);
      x022_actor_set_anim(0,3);
      x022_actor_set_anim(0x3d,3);
      x022_actor_wait_anim(0x3d);
      x022_wait(10);
      x022_actor_set_anim(0x13,3);
      x022_actor_wait_anim(0x13);
      x022_wait(10);
      x002_flag_set(0x51e);
    }
    x022_actor_turn_to(0x13,0);
    x022_wait(0x14);
    x022_actor_run_script(0x13,(int)((undefined1 *)((u8 *)pipe_frame + 0x0)));
    x022_actor_wait_script(0x13);
    x022_actor_set_pos(0x13,0x10000000,0x10000000);
    x022_wait(10);
    x022_actor_set_anim(0x3d,3);
    x022_actor_wait_anim(0x3d);
    x022_wait(10);
    (*(volatile u32 *)0x06023B04) = 0x9bc;
    x022_say(0x3d,0x80);
    x022_wait(10);
    x022_actor_set_anim(0,3);
    x022_actor_wait_anim(0);
    x022_wait(10);
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x1300000,0x2d00000);
    x022_actor_set_anim(0x3d,2);
    x022_actor_walk_to(0x3d,0x1100000,0x2d00000);
    x022_actor_wait_move(0x3d);
    x022_actor_set_anim(0x3d,1);
    x022_actor_set_anim(0,1);
    x022_actor_turn_to(0,-0x8000);
    x022_wait(10);
    x022_actor_set_anim(0x3d,2);
    iVar1 = x022_actor_get(0);
    if (iVar1 != 0) {
      x022_actor_walk_to(0x3d,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
    }
    x022_actor_wait_move(0x3d);
    x022_actor_set_pos(0x3d,0x10000000,0x10000000);
    iVar1 = x002_cutscene_end();
  }
  return iVar1;
}

ORIG(0x0605F6CC) int f_0605F6CC(void)
{
  u32 pipe_frame[51];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  
  iVar1 = x002_flag_test(0x560);
  if (iVar1 == 0) {
    iVar1 = 0;
  }
  else {
    f_06061DB0(((undefined1 *)((u8 *)pipe_frame + 0x0)),0x605f628,0x17);
    x002_cutscene_begin();
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x1300000,0x2f00000);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    x022_actor_turn_to(0,-0x4000);
    x022_wait(0x14);
    iVar1 = x022_actor_get(0);
    if (iVar1 != 0) {
      x022_actor_set_pos(0x3d,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
    }
    x022_actor_set_anim(0x3d,2);
    x022_actor_walk_to(0x3d,0x1100000,0x2f00000);
    x022_actor_wait_move(0x3d);
    x022_actor_set_anim(0x3d,1);
    x022_actors_face_each_other(0x3d,0);
    x022_wait(10);
    (*(volatile u32 *)0x06023B04) = 0x9bd;
    x022_say_keep(0x3d,0x80);
    x022_wait(10);
    iVar1 = x022_ask_yes_no(0,0);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x9bf;
      x022_say(0x3d,0x80);
      x022_wait(0x14);
      s1st_sound_cmd(0x266);
      x022_wait(0x1e);
      x022_actor_run_script(0x13,(int)((undefined1 *)((u8 *)pipe_frame + 0x0)));
      x022_actor_wait_script(0x13);
      x022_actor_set_anim(0x13,1);
      x022_wait(10);
      (*(volatile u32 *)0x06023B04) = 0x9c0;
      x022_say(0x13,0x80);
      x022_wait(10);
      x022_actor_turn_toward(0,0x13);
      x022_wait(10);
      x022_actor_set_anim(0,3);
      x022_actor_wait_anim(0);
      x022_wait(10);
      x022_actor_set_anim(0x3d,2);
      iVar1 = x022_actor_get(0);
      if (iVar1 != 0) {
        x022_actor_walk_to(0x3d,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
      }
      x022_actor_wait_move(0x3d);
      x022_actor_set_pos(0x3d,0x10000000,0x10000000);
      x022_actor_set_anim(0x13,2);
      iVar1 = x022_actor_get(0);
      if (iVar1 != 0) {
        x022_actor_walk_to(0x13,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
      }
      x022_actor_wait_move(0x13);
      x022_actor_set_pos(0x13,0x10000000,0x10000000);
      *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xa000;
      x022_actor_set_anim(0,2);
      x022_actor_walk_to(0,0x1300000,0x3100000);
      x022_actor_wait_move(0);
      x022_actor_set_anim(0,1);
      x022_actor_set_anim(0,2);
      x022_actor_walk_to(0,0x2100000,0x3100000);
      x022_actor_wait_move(0);
      x022_actor_set_anim(0,1);
    }
    else {
      (*(volatile u32 *)0x06023B04) = 0x9be;
      x022_say(0x3d,0x80);
      x022_wait(10);
      x022_actor_set_anim(0,2);
      x022_actor_walk_to(0,0x1300000,0x2d00000);
      x022_actor_set_anim(0x3d,2);
      x022_actor_walk_to(0x3d,0x1100000,0x2d00000);
      x022_actor_wait_move(0x3d);
      x022_actor_set_anim(0x3d,1);
      x022_actor_set_anim(0,1);
      x022_actor_turn_to(0,-0x8000);
      x022_wait(10);
      x022_actor_set_anim(0x3d,2);
      iVar1 = x022_actor_get(0);
      if (iVar1 != 0) {
        x022_actor_walk_to(0x3d,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
      }
      x022_actor_wait_move(0x3d);
      x022_actor_set_pos(0x3d,0x10000000,0x10000000);
    }
    iVar1 = x002_cutscene_end();
  }
  return iVar1;
}

ORIG(0x0605FB58) void f_0605FB58(void)
{
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x9c6;
  x022_say(-1,0x80);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xf000;
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x4e00000,0x5d80000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x002_cutscene_end();
  return;
}

ORIG(0x0605FBD4) int f_0605FBD4(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x9c7;
  x022_say(-1,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605FC0C) int f_0605FC0C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x9c1;
  x022_say(-1,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605FC44) undefined4 f_0605FC44(void)
{
  int iVar1;
  
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 8) {
    x002_cutscene_begin();
    x022_actor_set_pos(0,0x2500000,0x3700000);
    x022_actor_set_pos(1,0x2700000,0x3600000);
    x022_actor_set_pos(0x12,0x2100000,0x3100000);
    x022_actor_set_pos(0x3d,0x2300000,0x3600000);
    x022_actor_set_pos(0x3e,0x2500000,0x3100000);
    iVar1 = x002_flag_test(0x52d);
    if (iVar1 == 0) {
      x022_actor_set_pos(0x3f,0x3900000,0x3700000);
    }
    x022_actor_set_anim(0,1);
    x022_actor_set_anim(1,1);
    x022_actor_set_anim(0x12,1);
    x022_actor_set_anim(0x3d,1);
    x022_actor_set_anim(0x3e,7);
    iVar1 = x002_flag_test(0x52d);
    if (iVar1 == 0) {
      x022_actor_set_anim(0x3f,5);
    }
    x022_actor_turn_to(0,-0x8000);
    x022_actor_turn_to(1,-0x8000);
    x022_actor_turn_to(0x12,0x4000);
    x022_actor_turn_to(0x3d,-0x8000);
    x022_actor_turn_to(0x3e,0);
    iVar1 = x002_flag_test(0x52d);
    if (iVar1 == 0) {
      x022_actor_turn_to(0x3f,-0x6000);
    }
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xa000;
    x022_camera_move(0x2500000,-1,0x3300000,0);
    s1st_sound_cmd(0xf0);
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    s1st_sound_cmd(0x2a);
    x022_actor_boing(0x3e,2);
    x022_wait(10);
    (*(volatile u32 *)0x06023B04) = 0x979;
    x022_say(0x3e,0x80);
    x022_wait(10);
    x022_actor_boing(0,1);
    x022_wait(10);
    x022_say(0,0x80);
    x022_wait(0x14);
    x022_say(0x3e,0x80);
    x022_wait(10);
    x022_actor_turn_toward(0x3d,0x12);
    x022_wait(10);
    x022_actor_set_anim(0x3d,3);
    x022_actor_wait_anim(0x3d);
    x022_wait(0xf);
    x022_actor_turn_toward(0x12,0x3d);
    x022_wait(10);
    x022_actor_set_anim(0x12,3);
    x022_actor_wait_anim(0x12);
    x022_wait(10);
    x022_say(0x12,0x80);
    x022_wait(10);
    x022_actor_set_anim(0x12,2);
    x022_actor_walk_to(0x12,0x2300000,0x3100000);
    x022_actor_wait_move(0x12);
    x022_actor_set_anim(0x12,1);
    s1st_sound_cmd(0x21d);
    x022_set_color_base(0xff,0,0);
    (*(volatile u32 *)0x06023AF4) = 3;
    s1st_fade_in((*(volatile u32 *)0x06023AF0),3);
    s1st_fade_wait();
    x022_set_color_base(0,0,0);
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    x022_say(0x12,0x80);
    s1st_sound_cmd(0x24b);
    x022_actor_run_script_tgt(0,0x10012,0x6062640);
    x022_actor_run_script_tgt(1,0x10012,0x6062640);
    x022_actor_run_script_tgt(0x3d,0x10012,0x6062640);
    x022_actor_set_speed(0x12,0x80000,0x40000);
    x022_actor_hop(0x12,3);
    x022_actor_walk_to(0x12,0x1b00000,0x3100000);
    x022_actor_wait_move(0x12);
    s1st_sound_cmd(0x210);
    x022_actor_set_anim(0x12,5);
    x022_wait(0x2d);
    x022_actor_set_anim(0x3e,8);
    x022_actor_wait_anim(0x3e);
    x022_wait(10);
    x022_say(0x3e,0x80);
    x022_wait(10);
    x022_actor_run_script(0,0x6062510);
    x022_actor_run_script(1,0x6062510);
    x022_actor_run_script(0x3d,0x6062510);
    x022_actor_turn_to(0,-0x8000);
    x022_actor_turn_to(1,-0x8000);
    x022_actor_turn_to(0x3d,-0x8000);
    x022_wait(0x1e);
    x022_actor_set_anim(0x3e,9);
    x022_actor_wait_anim(0x3e);
    x022_wait(0x1e);
    x022_actor_run_script(0x3e,0x6061f0c);
    x022_actor_wait_script(0x3e);
    x022_actor_set_anim(0x3e,1);
    x022_wait(10);
    x022_actor_boing(1,1);
    x022_wait(10);
    x022_say(1,0x80);
    x022_wait(10);
    x022_actor_set_anim(0x3e,4);
    x022_actor_wait_anim(0x3e);
    x022_wait(10);
    x022_say(0x3e,0x80);
    x022_wait(10);
    x022_actor_run_script(0x3e,0x60620d8);
    x022_actor_wait_script(0x3e);
    x022_actor_set_anim(0x3e,1);
    x022_wait(0x14);
    x022_actor_turn_to(0x3e,0);
    x022_wait(0xf);
    x022_actor_boing(0x3e,1);
    x022_wait(10);
    x022_say(0x3e,0x80);
    x022_wait(10);
    x022_actor_boing(0,1);
    x022_wait(10);
    x022_say(0,0x80);
    x022_wait(10);
    x022_actor_boing(0x3e,2);
    x022_wait(10);
    x022_say(0x3e,0x80);
    x022_wait(10);
    x022_say(0x3d,0x80);
    x022_wait(10);
    x022_actor_boing(0x3e,3);
    iVar1 = x022_actor_get(0x3e);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
    iVar1 = x022_actor_get(0x3e);
    *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
    x022_actor_run_script(0x3e,0x60621f0);
    x022_actor_wait_script(0x3e);
    x022_say(0x3e,0x80);
    x022_wait(10);
    x022_actor_set_anim(0x3e,6);
    x022_actor_wait_anim(0x3e);
    x022_wait(10);
    x022_actor_run_script(0x3e,0x6062220);
    x022_wait(10);
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x2500000,0x3300000);
    x022_actor_set_speed(1,0xc0000,0x60000);
    x022_actor_set_anim(1,2);
    x022_actor_walk_to(1,0x2700000,0x2d00000);
    x022_wait(0x14);
    x022_actor_set_anim(0,1);
    x022_actor_set_anim(1,1);
    x022_wait(0x3c);
    x022_actor_boing(0,1);
    x022_wait(10);
    x022_actor_turn_toward(0,1);
    x022_wait(10);
    x022_say(0,0x80);
    x022_wait(0x14);
    x022_actor_set_anim(1,4);
    x022_actor_wait_anim(1);
    x022_wait(10);
    x022_actor_turn_toward(1,0);
    x022_wait(0x14);
    x022_say(1,0x80);
    x022_wait(0x3c);
    x022_actor_boing(0x12,1);
    x022_wait(0x1e);
    x022_actor_boing(0x12,2);
    x022_wait(0x14);
    x022_actor_set_speed(0x12,0x20000,0x10000);
    x022_actor_set_anim(0x12,1);
    x022_wait(0x1e);
    x022_actor_boing(0x12,2);
    x022_wait(0x1e);
    x022_actor_set_anim(0x12,2);
    x022_actor_walk_to(0x12,0x2100000,0x3100000);
    x022_actor_wait_move(0x12);
    x022_actor_set_anim(0x12,1);
    x022_actor_turn_to(0x12,-0x8000);
    x022_wait(0x1e);
    x022_actor_boing(0x12,1);
    x022_wait(0x1e);
    x022_say(0x12,0x80);
    x022_wait(0x1e);
    x022_actor_set_anim(0x3d,4);
    x022_actor_wait_anim(0x3d);
    x022_wait(0x1e);
    x022_say(0x3d,0x80);
    x022_wait(0x1e);
    x022_actor_turn_toward(0x3d,0);
    x022_wait(10);
    x022_say(0x3d,0x80);
    x022_wait(10);
    iVar1 = x002_flag_test(0x52d);
    if (iVar1 == 0) {
      s1st_sound_cmd(0xf);
      (*(volatile u32 *)0x06023B04) = 0x98b;
      x022_say(0x3f,0x80);
      x022_wait(0xf);
      x022_actor_turn_toward(0,0x3f);
      x022_actor_turn_toward(1,0x3f);
      x022_actor_turn_toward(0x3d,0x3f);
      x022_actor_turn_toward(0x12,0x3f);
      x022_wait(10);
      x022_camera_set_speed(0x3c0000,0x1e0000);
      *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x2000;
      x022_camera_follow(0x3f,1);
      x022_camera_wait();
      x022_wait(0x1e);
      x022_actor_boing(0x3f,1);
      x022_wait(10);
      x022_actor_set_anim(0x3f,9);
      x022_actor_wait_anim(0x3f);
      x022_wait(10);
      x022_actor_boing(0x3f,1);
      x022_wait(10);
      x022_say(0x3f,0x80);
      x022_wait(10);
      x022_actor_boing(0x3f,1);
      x022_wait(10);
      x022_say(0x3f,0x80);
      x022_wait(10);
      x022_say(0x3f,0x80);
      x022_wait(10);
      *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xe000;
      x022_camera_follow(0,1);
      x022_camera_wait();
      x022_wait(0x1e);
    }
    s1st_sound_cmd(0xf0);
    x022_actor_turn_toward(1,0);
    x022_actor_turn_toward(0x12,0);
    x022_actor_turn_toward(0x3d,0);
    x022_wait(10);
    x022_actor_set_anim(0,3);
    x022_actor_set_anim(1,3);
    x022_actor_set_anim(0x12,3);
    x022_actor_set_anim(0x3d,3);
    x022_actor_wait_anim(0x3d);
    x022_actor_set_speed(0x12,0x80000,0x30000);
    x022_actor_set_anim(1,2);
    x022_actor_set_anim(0x12,2);
    x022_actor_set_anim(0x3d,2);
    iVar1 = x022_actor_get(0);
    if (iVar1 != 0) {
      x022_actor_walk_to(1,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
    }
    iVar1 = x022_actor_get(0);
    if (iVar1 != 0) {
      x022_actor_walk_to(0x3d,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
    }
    iVar1 = x022_actor_get(0);
    if (iVar1 != 0) {
      x022_actor_walk_to(0x12,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
    }
    x022_actor_wait_move(0x12);
    x022_actor_set_pos(1,0x10000000,0x10000000);
    x022_actor_set_pos(0x12,0x10000000,0x10000000);
    x022_actor_set_pos(0x3d,0x10000000,0x10000000);
    x002_flag_clear(0x12f);
    x002_play_scene_music();
    x022_wait(1);
    x002_cutscene_end();
  }
  iVar1 = x002_flag_test(0x52e);
  if (iVar1 != 0) {
    x022_actor_set_pos(0x40,0x6500000,0x2400000);
    x022_actor_set_pos(0x41,0x6300000,0x2600000);
    x022_actor_turn_to(0x40,-0x4000);
    x022_actor_turn_to(0x41,-0x4000);
  }
  return 0;
}

