/* X1STRI.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605F698 ((s32 (*)())FN(0x0605F698))
#define f_0605F710 ((s32 (*)())FN(0x0605F710))
void f_0605E0AC(void);
void f_0605E12C(void);
void f_0605E1C0(void);
void f_0605E278(void);
void f_0605E330(void);
void f_0605E3E8(void);
void f_0605E4A0(void);
void f_0605E558(void);
void f_0605E610(void);
undefined4 f_0605E6C8(void);
void f_0605E728(void);
void f_0605E89C(void);

ORIG(0x0605E0AC) void f_0605E0AC(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x280);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x96e;
    x022_say(0x43,0x80);
    x002_flag_set(0x280);
  }
  (*(volatile u32 *)0x06023B04) = 0x96f;
  x022_actor_turn_toward(0x43,0);
  x022_say(0x43,0x80);
  x022_actor_turn_to(0x43,0);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E12C) void f_0605E12C(void)
{
  x002_cutscene_begin();
  s1st_sound_cmd(0x236);
  (*(volatile u32 *)0x06023B04) = 0x978;
  x022_say(-1,0x80);
  while ((*(volatile u16 *)0x060214AC) != 0) {
    x022_wait(1);
  }
  (*(volatile u16 *)0x060214AC) = 0;
  while ((*(volatile u16 *)0x060214AC) == 0) {
    x022_wait(1);
  }
  x003_windows_close_all();
  x002_cutscene_end();
  return;
}

ORIG(0x0605E1C0) void f_0605E1C0(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(3);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  s1st_sound_cmd(0x234);
  f_0605F698(0xc5,0x6060a78);
  f_0605F710(0xc5);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x2e00000,0x6700000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 3;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E278) void f_0605E278(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(4);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  s1st_sound_cmd(0x234);
  f_0605F698(200,0x6060a78);
  f_0605F710(200);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x3700000,0x5d00000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 4;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E330) void f_0605E330(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(5);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  s1st_sound_cmd(0x234);
  f_0605F698(0xc6,0x6060a78);
  f_0605F710(0xc6);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x3600000,0x3b00000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 5;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E3E8) void f_0605E3E8(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(6);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xa000;
  s1st_sound_cmd(0x234);
  f_0605F698(0xbf,0x6060a78);
  f_0605F710(0xbf);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x2480000,0x4480000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 6;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E4A0) void f_0605E4A0(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(7);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  s1st_sound_cmd(0x234);
  f_0605F698(0xbe,0x6060a78);
  f_0605F710(0xbe);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x1e00000,0x4f00000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 7;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E558) void f_0605E558(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(8);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  s1st_sound_cmd(0x234);
  f_0605F698(0xc4,0x6060a78);
  f_0605F710(0xc4);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x2000000,0x6300000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 8;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E610) void f_0605E610(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(9);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  s1st_sound_cmd(0x234);
  f_0605F698(199,0x6060a78);
  f_0605F710(199);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x3400000,0x4e00000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 9;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E6C8) undefined4 f_0605E6C8(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x46f);
  if ((iVar1 == 0) || (iVar1 = x002_flag_test(0x46d), iVar1 != 0)) {
    x022_actor_set_pos(0xe,0x10000000,0x10000000);
  }
  iVar1 = x002_flag_test(0x46c);
  if (iVar1 == 0) {
    f_0605E728();
    x002_flag_set(0x46c);
  }
  return 0;
}

ORIG(0x0605E728) void f_0605E728(void)
{
  undefined2 *puVar1;
  
  x002_cutscene_begin();
  x022_load_char_sprites(0x60601a4,0x278000);
  (*(volatile u32 *)0x06023B04) = 0x966;
  x022_actor_set_pos(0,0x2700000,0x6b00000);
  x022_camera_follow(0,0);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x9100;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  s1st_load_wait();
  x022_actors_add(0x606000c);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(0xf);
  x022_actor_set_anim(1,4);
  x022_actor_wait_anim(1);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x1000;
  x022_say(1,0x80);
  x022_actor_boing(1,2);
  x022_actor_turn_toward(1,0);
  x022_say(1,0x80);
  x022_actor_turn_toward(0,1);
  x022_actor_set_anim(0,3);
  x022_actor_wait_anim(0);
  x022_wait(0xf);
  x022_actor_set_anim(1,2);
  x022_actor_walk_to(1,0x2700000,0x6b00000);
  x022_actor_wait_move(1);
  x022_actor_set_anim(1,1);
  x022_actor_set_pos(1,0x10000000,0x10000000);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E89C) void f_0605E89C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  s1st_sound_cmd(0x1a);
  iVar1 = x022_camera_obj();
  *(undefined1 *)(iVar1 + 0x5d) = 0;
  x022_camera_move(0x4100000,0,0x6b00000,1);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xe000;
  (*(volatile u32 *)0x06023B04) = 0x973;
  x022_wait(4);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x4100000,0x6900000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x022_wait(2);
  x022_actors_face_each_other(0,0xe);
  x022_actor_run_script(0x47,0x605fd8c);
  x022_say(0xe,0x80);
  x022_say(-1,0x80);
  x022_actor_boing(0xe,2);
  x022_wait(0xf);
  x022_actor_run_script(0x47,0x605fd8c);
  x022_say(0xe,0x80);
  x022_say(-1,0x80);
  (*(code *)0x27180e0)(0xe,1);
  x002_flag_set(0x46d);
  x022_wait(0xf);
  x022_actor_run_script(0xe,0x605fcd0);
  x022_actor_run_script(0x47,0x605fda8);
  x022_camera_set_speed(0x10000,0x10000);
  x022_camera_move(0x4100000,0xffa00000,0x6b00000,1);
  x022_wait(0x60);
  x022_wait(0xf);
  x022_actor_run_script(0xe,0x605fd64);
  x022_camera_set_speed(0x60000,0x60000);
  x022_camera_move(0x4100000,0,0x6b00000,1);
  x022_wait(0x10);
  s1st_sound_cmd(0x20f);
  x022_actor_boing(0xe,2);
  x022_actor_run_script(0x47,0x605fd8c);
  x022_say(0xe,0x80);
  x022_actor_walk_to(0xe,0x4100000,0x6900000);
  x022_actor_wait_move(0xe);
  x022_actor_set_pos(0xe,0x10000000,0x10000000);
  s1st_sound_cmd(0xf);
  x002_cutscene_end();
  return;
}

