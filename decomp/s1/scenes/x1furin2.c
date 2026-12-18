/* X1FURIN2.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_06060810 ((s32 (*)())FN(0x06060810))
void f_0605E098(void);
void f_0605E12C(void);
int f_0605E190(void);
int f_0605E508(void);
void f_0605E7E4(void);
int f_0605E868(void);
undefined4 f_0605EAA4(void);

ORIG(0x0605E098) void f_0605E098(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x514);
  if (iVar1 == 0) {
    x002_cutscene_begin();
    x022_actor_set_anim(0,1);
    s1st_sound_cmd(0x2a);
    (*(volatile u32 *)0x06023B04) = 0x96e;
    x022_say(0x3d,0x80);
    x022_wait(10);
    x022_actor_boing(0,1);
    x022_wait(10);
    s1st_load_wait();
    x002_cutscene_end();
    x002_flag_set(0x514);
  }
  return;
}

ORIG(0x0605E12C) void f_0605E12C(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x515);
  if (iVar1 == 0) {
    x002_cutscene_begin();
    x022_actor_set_anim(0,1);
    (*(volatile u32 *)0x06023B04) = 0x972;
    x022_say(0x3d,0x80);
    x002_cutscene_end();
    x002_flag_set(0x515);
  }
  return;
}

ORIG(0x0605E190) int f_0605E190(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x516);
  if (iVar1 == 0) {
    x002_prefetch_exit(0xd);
    x002_cutscene_begin();
    x022_actor_set_anim(0,1);
    x022_actor_set_anim(0x3d,0);
    x022_portrait_preload(0x3d);
    x022_portrait_preload(0x3e);
    x022_portrait_preload(0);
    x022_actor_set_pos(0x3e,0x4300000,0);
    (*(volatile u32 *)0x06023B04) = 0x973;
    x022_say(0x3d,0x80);
    x022_actor_boing(0,1);
    x022_wait(0x1e);
    x022_actor_turn_to(0,-0x8000);
    x022_wait(10);
    x022_say(0x3e,0x80);
    x022_wait(10);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x1000;
    x022_camera_move(0x4100000,-1,0x3420000,1);
    x022_camera_wait();
    x022_wait(0x1e);
    s1st_sound_cmd(0x22d);
    s1st_sound_cmd(0x11);
    x022_actor_set_pos(0x3e,0x4300000,0x3a20000);
    x022_actor_run_script(0x3e,0x6061b78);
    x022_actor_wait_script(0x3e);
    x022_actor_turn_to(0x3e,-0x8000);
    x022_wait(0xf);
    x022_actor_turn_toward(0,0x3d);
    x022_wait(10);
    x022_actor_boing(0,1);
    x022_wait(0x14);
    x022_say(0,0x80);
    x022_portrait_preload(0x3e);
    x022_wait(10);
    x022_actor_set_anim(0x3e,3);
    x022_actor_wait_anim(0x3e);
    x022_wait(10);
    x022_say(0x3e,0x80);
    x022_wait(10);
    x022_actor_boing(0x3d,2);
    x022_wait(10);
    x022_actor_turn_toward(0x3e,0x3d);
    x022_wait(10);
    x022_actor_set_anim(0x3e,3);
    x022_actor_wait_anim(0x3e);
    x022_wait(10);
    x022_say(0x3e,0x80);
    x022_portrait_preload(1);
    x022_wait(10);
    x022_say(1,0x80);
    x022_portrait_preload(0x3e);
    x022_wait(10);
    x022_actor_turn_to(0x3e,-0x8000);
    x022_wait(10);
    x022_say(0x3e,0x80);
    x022_wait(10);
    x022_actor_set_anim(0x3e,4);
    x022_actor_wait_anim(0x3e);
    x022_wait(10);
    x022_say(0x3e,0x80);
    x022_portrait_preload(0);
    x022_wait(10);
    x022_actor_boing(0,1);
    x022_wait(10);
    x022_say(0,0x80);
    x022_portrait_preload(0x3e);
    x022_wait(10);
    x022_actor_set_anim(0x3e,3);
    x022_actor_wait_anim(0x3e);
    x022_wait(10);
    x022_say(0x3e,0x80);
    x022_portrait_preload(0x3d);
    x022_wait(10);
    x022_actor_set_anim(0x3d,2);
    x022_actor_wait_anim(0x3d);
    x022_wait(10);
    x022_say(0x3d,0x80);
    x022_portrait_preload(3);
    x022_wait(10);
    x022_actor_turn_toward(0x3e,0x3d);
    x022_wait(10);
    s1st_sound_cmd(0x216);
    x022_wait(5);
    x022_actor_set_anim(0x3d,4);
    x022_actor_wait_anim(0x3d);
    x022_wait(0x1e);
    x022_say(3,0x80);
    x022_portrait_preload(0x3e);
    x022_wait(10);
    x022_actor_set_anim(0x3e,4);
    x022_actor_wait_anim(0x3e);
    x022_wait(10);
    x022_say(0x3e,0x80);
    x022_wait(10);
    x022_actor_turn_toward(0x3e,0);
    x022_wait(10);
    x022_say(0x3e,0x80);
    x022_portrait_preload(0);
    x022_wait(10);
    x022_actor_boing(0,1);
    x022_wait(10);
    x022_actor_set_anim(0,3);
    x022_actor_wait_anim(0);
    x022_wait(10);
    x022_say(0,0x80);
    x022_portrait_preload(1);
    x022_wait(10);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xa000;
    x022_camera_follow(1,1);
    x022_camera_wait();
    x022_wait(0x1e);
    x022_actor_boing(1,1);
    x022_wait(10);
    x022_say(1,0x80);
    x022_wait(10);
    x002_flag_set(0x516);
    iVar1 = x002_cutscene_end();
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xd;
  }
  return iVar1;
}

ORIG(0x0605E508) int f_0605E508(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x517);
  if (iVar1 == 0) {
    x002_cutscene_begin();
    x022_actor_set_anim(0,1);
    x022_portrait_preload(0);
    x022_portrait_preload(2);
    x022_portrait_preload(3);
    x022_actor_set_pos(0x3d,0x4100000,0x3a20000);
    x022_actor_set_anim(0x3d,0);
    x022_camera_set_speed(0x3c0000,0x1e0000);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x1000;
    x022_camera_follow(0x3d,1);
    x022_camera_wait();
    x022_wait(0x14);
    (*(volatile u32 *)0x06023B04) = 0x966;
    x022_say(0,0x80);
    x022_wait(10);
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x4100000,0x1900000);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    x022_actor_turn_to(0,0);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
    x022_camera_follow(0,1);
    x022_camera_wait();
    iVar1 = x022_actor_get(0);
    if (iVar1 != 0) {
      x022_actor_set_pos(1,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
    }
    iVar1 = x022_actor_get(0);
    if (iVar1 != 0) {
      x022_actor_set_pos(2,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
    }
    iVar1 = x022_actor_get(0);
    if (iVar1 != 0) {
      x022_actor_set_pos(3,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
    }
    x022_actor_set_anim(1,2);
    x022_actor_walk_to(1,0x4100000,0x1500000);
    x022_actor_set_anim(2,2);
    x022_actor_walk_to(2,0x4700000,0x1900000);
    x022_actor_set_anim(3,2);
    x022_actor_walk_to(3,0x3b00000,0x1900000);
    x022_actor_wait_move(3);
    x022_actor_set_anim(3,1);
    x022_actor_set_anim(1,1);
    x022_actor_set_anim(2,1);
    x022_actor_set_anim(3,1);
    x022_actor_turn_toward(1,0);
    x022_actor_turn_toward(2,0);
    x022_actor_turn_toward(3,0);
    x022_wait(0x14);
    x022_actor_run_script(2,0x60619e4);
    x022_actor_wait_script(2);
    x022_say(2,0x80);
    x022_wait(10);
    x022_actor_turn_toward(3,2);
    x022_wait(10);
    x022_actor_set_anim(3,3);
    x022_actor_wait_anim(3);
    x022_wait(10);
    x022_actor_turn_toward(3,0);
    x022_wait(10);
    x022_say(3,0x80);
    x022_wait(10);
    x022_actor_set_anim(1,4);
    x022_actor_wait_anim(1);
    x022_wait(10);
    x022_say(1,0x80);
    x022_wait(10);
    x002_cutscene_end();
    iVar1 = x002_flag_set(0x517);
  }
  return iVar1;
}

ORIG(0x0605E7E4) void f_0605E7E4(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(2,0);
  x022_wait(10);
  iVar1 = x002_flag_test(0x514);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x96a;
    x022_say(2,0x80);
    x022_say(2,0x80);
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x96f;
    x022_say(2,0x80);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605E868) int f_0605E868(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(3,0);
  x022_wait(10);
  iVar1 = x002_flag_test(0x514);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x96c;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x970;
  }
  x022_say(3,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605EAA4) undefined4 f_0605EAA4(void)
{
  undefined2 *puVar1;
  
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 0xd) {
    x002_cutscene_begin();
    x002_prefetch_exit(0xe);
    x022_portrait_preload(0);
    x022_portrait_preload(2);
    x022_portrait_preload(3);
    x022_cutscene_start(0x6061550);
    x022_actor_set_anim(0x3d,3);
    x022_actor_set_pos(0,0x3ef0000,0x3950000);
    x022_actor_turn_to(0,0x2000);
    puVar1 = (*(s16 *volatile *)0x0603CA80);
    (*(s16 *volatile *)0x0603CA80)[1] = 0x1000;
    *(dword *)(puVar1 + 2) = 0xfeaaaaab;
    *(*(u16 *volatile *)0x0603CA20) = *puVar1;
    (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
    x022_camera_move(0x4100000,-1,0x3900000,0);
    *(dword *)((*(s16 *volatile *)0x0603CA80) + 2) = 0xfeaaaaab;
    s1st_sound_cmd(0xf);
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    x022_wait(0x1e);
    x022_actor_boing(0,1);
    x022_wait(10);
    (*(volatile u32 *)0x06023B04) = 0x983;
    x022_say(0,0x80);
    x022_wait(10);
    x022_actor_boing(1,1);
    x022_actor_boing(2,1);
    x022_actor_boing(3,1);
    x022_wait(10);
    x022_actor_set_anim(2,4);
    x022_actor_wait_anim(2);
    x022_wait(10);
    x022_say(2,0x80);
    x022_wait(10);
    x022_actor_boing(0x3d,1);
    x022_wait(10);
    x022_actors_face_each_other(0,1);
    x022_actors_face_each_other(2,3);
    x022_wait(0x14);
    x022_actor_turn_toward(0,0x3d);
    x022_actor_turn_toward(1,0x3d);
    x022_actor_turn_toward(2,0x3d);
    x022_actor_turn_toward(3,0x3d);
    x022_wait(10);
    x022_say(3,0x80);
    x022_portrait_preload(0x3d);
    x022_wait(10);
    x022_actor_boing(0x3d,2);
    x022_wait(0x14);
    x022_actor_boing(0x3d,3);
    x022_wait(10);
    x022_say(0x3d,0x80);
    x022_portrait_preload(0);
    x022_wait(10);
    x022_actor_turn_toward(0x3d,0x8000);
    x022_wait(10);
    x022_actor_boing(0,1);
    x022_wait(10);
    x022_actor_set_anim(0,3);
    x022_actor_wait_anim(0);
    x022_wait(10);
    x022_say(0,0x80);
    x022_portrait_preload(0x3d);
    x022_wait(10);
    x022_actor_set_anim(0x3d,1);
    x022_actor_wait_anim(0x3d);
    x022_wait(10);
    x022_actor_boing(0x3d,1);
    x022_wait(0x14);
    x022_actor_boing(0x3d,2);
    x022_wait(10);
    x022_say(0x3d,0x80);
    x022_portrait_preload(1);
    x022_wait(10);
    x022_actor_boing(1,1);
    x022_wait(10);
    x022_say(1,0x80);
    x022_portrait_preload(0x3d);
    x022_wait(10);
    x022_actor_boing(0x3d,1);
    x022_wait(10);
    x022_actor_set_anim(0x3d,2);
    x022_actor_wait_anim(0x3d);
    x022_wait(10);
    x022_say(0x3d,0x80);
    x022_portrait_preload(2);
    x022_wait(10);
    x022_actor_boing(0x3d,2);
    x022_wait(10);
    x022_actor_set_anim(2,4);
    x022_actor_wait_anim(2);
    x022_wait(10);
    x022_say(2,0x80);
    x022_portrait_preload(3);
    x022_wait(10);
    x022_actor_boing(0x3d,3);
    x022_wait(0x14);
    x022_actor_boing(0x3d,3);
    x022_wait(0xf);
    x022_actor_boing(0x3d,1);
    x022_wait(10);
    x022_actor_set_anim(3,4);
    x022_actor_wait_anim(3);
    x022_wait(10);
    x022_say(3,0x80);
    x022_portrait_preload(0x3d);
    x022_wait(10);
    x022_actor_boing(0x3d,1);
    x022_wait(10);
    x022_actor_set_anim(0x3d,2);
    x022_actor_wait_anim(0x3d);
    x022_wait(10);
    x022_say(0x3d,0x80);
    x022_portrait_preload(1);
    x022_wait(0x14);
    x022_actor_boing(1,1);
    x022_wait(10);
    x022_actor_set_anim(1,4);
    x022_actor_wait_anim(1);
    x022_actor_set_anim(1,4);
    x022_actor_wait_anim(1);
    x022_wait(10);
    x022_say(1,0x80);
    x022_portrait_preload(0x3d);
    x022_wait(10);
    x022_actor_set_anim(0x3d,1);
    x022_actor_wait_anim(0x3d);
    x022_wait(10);
    x022_say(0x3d,0x80);
    x022_portrait_preload(0x3e);
    x022_wait(0x1e);
    x022_actor_set_anim(0x3d,3);
    s1st_sound_cmd(0xf0);
    x022_wait(0x3c);
    s1st_sound_cmd(0xf1);
    x022_say(0x3e,0x80);
    x022_portrait_preload(2);
    x022_wait(10);
    x022_actor_set_anim(0x3e,2);
    x022_actor_walk_to(0x3e,0x4100000,0x32a0000);
    x022_actor_wait_move(0x3e);
    x022_actor_set_anim(0x3e,1);
    (*(s16 *volatile *)0x0603CA80)[1] = 0x1000;
    x022_camera_move(0x4100000,-1,0x3900000,1);
    puVar1 = (*(s16 *volatile *)0x0603CA80);
    *(undefined4 *)((*(s16 *volatile *)0x0603CA80) + 8) = 0x1e;
    *(dword *)(puVar1 + 2) = 0xfe000000;
    x022_actor_boing(1,1);
    x022_actor_boing(2,1);
    x022_actor_boing(3,1);
    x022_wait(10);
    x022_actor_turn_toward(1,0x3e);
    x022_actor_turn_toward(2,0x3e);
    x022_actor_turn_toward(3,0x3e);
    x022_wait(10);
    x022_wait(0x1e);
    x022_say(2,0x80);
    x022_portrait_preload(3);
    x022_wait(10);
    x022_actor_set_anim(0x3e,4);
    x022_actor_wait_anim(0x3e);
    x022_actor_set_anim(0x3e,4);
    x022_actor_wait_anim(0x3e);
    x022_wait(10);
    x022_say(0x3e,0x80);
    x022_wait(10);
    x022_actor_set_anim(3,4);
    x022_actor_wait_anim(3);
    x022_portrait_preload(0x3e);
    x022_wait(10);
    x022_say(3,0x80);
    x022_wait(10);
    x022_actor_set_anim(0x3e,4);
    x022_actor_wait_anim(0x3e);
    x022_actor_set_anim(0x3e,4);
    x022_actor_wait_anim(0x3e);
    x022_wait(10);
    x022_say(0x3e,0x80);
    x022_portrait_preload(1);
    x022_wait(10);
    x022_actor_set_anim(1,4);
    x022_actor_wait_anim(1);
    x022_wait(10);
    x022_say(1,0x80);
    x022_portrait_preload(0);
    x022_wait(10);
    x022_actor_boing(0,1);
    x022_wait(10);
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x4100000,0x3980000);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    x022_actor_turn_toward(0,0x3d);
    x022_wait(10);
    x022_say(0,0x80);
    x022_portrait_preload(0);
    x022_wait(10);
    x022_actor_boing(1,1);
    x022_actor_boing(2,1);
    x022_actor_boing(3,1);
    x022_actor_boing(0x3e,1);
    x022_set_color_base(-2,-2,-2);
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    x022_wait(10);
    x022_actor_turn_toward(1,0);
    x022_actor_turn_toward(2,0);
    x022_actor_turn_toward(3,0);
    x022_actor_set_anim(0x3e,2);
    x022_actor_walk_to(0x3e,0x3f00000,0x3300000);
    x022_actor_wait_move(0x3e);
    x022_actor_set_anim(0x3e,1);
    x022_actor_turn_toward(0x3e,0x3d);
    x022_set_color_base(-4,-4,-4);
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    x022_wait(10);
    x022_wait(5);
    x022_actor_boing(0,1);
    x022_wait(5);
    x022_set_color_base(-6,-6,-6);
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    x022_wait(10);
    x022_actor_set_anim(0x3e,2);
    x022_actor_walk_to(0x3e,0x3d00000,0x3500000);
    x022_actor_wait_move(0x3e);
    x022_actor_set_anim(0x3e,1);
    x022_actor_turn_toward(0x3e,0x3d);
    x022_set_color_base(-8,-8,-8);
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    x022_wait(10);
    x022_wait(5);
    x022_actor_boing(0,2);
    x022_wait(5);
    x022_set_color_base(-10,-10,-10);
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    x022_wait(10);
    x022_actor_set_anim(0x3e,2);
    x022_actor_walk_to(0x3e,0x3d00000,0x3700000);
    x022_actor_wait_move(0x3e);
    x022_actor_set_anim(0x3e,1);
    x022_actor_turn_toward(0x3e,0x3d);
    x022_set_color_base(-0xc,-0xc,-0xc);
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    x022_wait(10);
    x022_wait(5);
    x022_actor_boing(0,3);
    x022_wait(5);
    x022_set_color_base(-0xe,-0xe,-0xe);
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    x022_wait(10);
    x022_actor_set_anim(1,2);
    x022_actor_walk_to(1,0x3f00000,0x3a20000);
    x022_actor_wait_move(1);
    x022_actor_set_anim(1,1);
    x022_actor_turn_toward(0x3e,0x3d);
    x022_set_color_base(-0x10,-0x10,-0x10);
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    x022_wait(10);
    x022_say(1,0x80);
    x022_portrait_preload(0x3e);
    x022_set_color_base(-0x12,-0x12,-0x12);
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    x022_wait(10);
    x022_wait(5);
    x022_actor_set_anim(0x3e,2);
    x022_actor_walk_to(0x3e,0x3d00000,0x3900000);
    x022_actor_wait_move(0x3e);
    x022_actor_set_anim(0x3e,1);
    x022_actor_turn_toward(0x3e,0x3d);
    x022_wait(5);
    x022_set_color_base(-0x14,-0x14,-0x14);
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    x022_wait(10);
    x022_say(0x3e,0x80);
    x022_portrait_preload(3);
    x022_set_color_base(-0x16,-0x16,-0x16);
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    x022_wait(10);
    x022_actor_boing(3,1);
    x022_set_color_base(-0x18,-0x18,-0x18);
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    x022_wait(10);
    x022_actor_set_anim(3,2);
    x022_actor_walk_to(3,0x4300000,0x3a20000);
    x022_actor_wait_move(3);
    x022_actor_set_anim(3,1);
    x022_set_color_base(-0x1a,-0x1a,-0x1a);
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    x022_wait(10);
    bank_s1_x022_obj_lit(3,1);
    s1st_sound_cmd(0x20f);
    x022_set_color_base(-0x1c,-0x1c,-0x1c);
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    x022_wait(10);
    x022_set_color_base(-0x1e,-0x1e,-0x1e);
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    x022_wait(10);
    x022_set_color_base(-0x20,-0x20,-0x20);
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    x022_wait(10);
    x022_set_color_base(-0x22,-0x22,-0x22);
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    x022_wait(10);
    x022_set_color_base(-0x24,-0x24,-0x24);
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    x022_wait(10);
    x022_set_color_base(-0x26,-0x26,-0x26);
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    x022_wait(10);
    x022_set_color_base(-0x28,-0x28,-0x28);
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    x022_wait(10);
    x022_set_color_base(-0x2a,-0x2a,-0x2a);
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    x022_wait(10);
    x022_set_color_base(-0x2c,-0x2c,-0x2c);
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    x022_wait(10);
    bank_s1_x022_obj_lit(3,0);
    x022_set_color_base(-0x2e,-0x2e,-0x2e);
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    x022_wait(10);
    x022_actor_set_anim(3,4);
    x022_actor_wait_anim(3);
    x022_set_color_base(-0x30,-0x30,-0x30);
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    x022_wait(10);
    x022_say(3,0x80);
    x022_portrait_preload(2);
    x022_set_color_base(-0x32,-0x32,-0x32);
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    x022_wait(10);
    x022_actor_boing(2,1);
    x022_set_color_base(-0x34,-0x34,-0x34);
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    x022_wait(10);
    x022_actor_set_anim(2,4);
    x022_actor_wait_anim(2);
    x022_set_color_base(-0x36,-0x36,-0x36);
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    x022_wait(10);
    x022_set_color_base(-0x38,-0x38,-0x38);
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    x022_wait(10);
    x022_actor_set_anim(2,4);
    x022_actor_wait_anim(2);
    x022_set_color_base(-0x3a,-0x3a,-0x3a);
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    x022_wait(10);
    x022_say(2,0x80);
    (*(volatile u32 *)0x06023AF4) = 0x5a;
    s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0x5a);
    s1st_fade_wait();
    x022_wait(0x1e);
    x002_flag_set(0x113);
    x002_flag_set(0x10f);
    x022_set_color_base(0,0,0);
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    x003_msg_window(0x99b,0xa0,100,0x101);
    x003_msg_window(0x99c,0xa0,100,0x101);
    x003_msg_window(0x99d,0xa0,100,0x101);
    x022_wait(0x1e);
    s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    /* (18 Dec 2026, syc12) the Synchronology (the owner's SYC11 "A)"): no S1 "Chapter 4 End" card or jingle;
     * the summary above shows, and what the card leaves is done (scene.h SYNC_OWN_END_CARD_S1: no fade length store, as S1's card; flag 0x119, the heal and the save offer) */
    if (bank_sync_on()) SYNC_OWN_END_CARD_S1(); else f_06060810(4,1);
    x002_flag_set(0x52a);
    x002_cutscene_end();
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xe;
  }
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
int f_0605E778(void);

ORIG(0x0605E778) int f_0605E778(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(1,0);
  x022_wait(10);
  iVar1 = x002_flag_test(0x514);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x96d;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x971;
  }
  x022_say(1,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}


/* tasks drawing one of the file's VDP1 command lists, each with its own list (the title card's stile and "End"
 * mark: lib_town3.c's sc_card_task adds them), so the scene's own code rather than a library block */

ORIG(0x0606078C) void sc_card_stile_draw(void)
{
    s1st_05544(0x06061ECC, MEM32(0x06023A18) + 0xA0000);
}

ORIG(0x060607B4) void sc_card_end_draw(void)
{
    s1st_05544(0x06061EEC, MEM32(0x06023A18) + 0xA0000);
}
