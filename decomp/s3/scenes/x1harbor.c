/* X1HARBOR.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
undefined4 f_0605E06C(void);
void f_0605E0C4(void);
void f_0605E5F8(void);

ORIG(0x0605E06C) undefined4 f_0605E06C(void)
{
  int iVar1;
  
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 4) {
    iVar1 = x002_flag_test(0xc20);
    if (iVar1 == 0) {
      f_0605E0C4();
      x002_flag_set(0xc20);
    }
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 5) {
    f_0605E5F8();
  }
  return 0;
}

ORIG(0x0605E0C4) void f_0605E0C4(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_load_char_sprites(0x6061854,0x254000);
  s1st_load_wait();
  x022_cutscene_start(0x6061794);
  iVar1 = x022_camera_obj();
  *(undefined1 *)(iVar1 + 0x5d) = 0;
  iVar1 = x022_actor_get(0x20);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x022_actor_get(0x28);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x022_actor_get(0x1f);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x022_actor_get(0x3d);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x022_actor_get(0x3f);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x022_actor_get(0x40);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  (*(volatile u32 *)0x06023B04) = 0x966;
  x022_camera_rotate(0,0x500000,0x78,0);
  x022_actor_set_speed(7,0x20000,0x10000);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x2d00000,0x3500000);
  x022_wait(10);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  x022_say(0x3e,0x80);
  iVar1 = x022_actor_get(0x3e);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  x022_actor_boing(7,2);
  x022_wait(0x14);
  iVar1 = x022_actor_get(0x20);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  iVar1 = x022_actor_get(0x28);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  iVar1 = x022_actor_get(0x1f);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  iVar1 = x022_actor_get(0x3d);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  x022_actor_set_speed(0x20,0x40000,0x20000);
  x022_actor_set_speed(0x28,0x40000,0x20000);
  x022_actor_set_speed(0x1f,0x40000,0x20000);
  x022_actor_set_speed(0x3d,0x40000,0x20000);
  x022_actor_walk_to(0x20,0x2900000,0x3600000);
  x022_actor_walk_to(0x28,0x2900000,0x3400000);
  x022_actor_walk_to(0x1f,0x2b00000,0x3700000);
  x022_actor_walk_to(0x3d,0x2b00000,0x3300000);
  x022_wait(10);
  x022_actor_run_script_arg(0x20,0x4000,0x6061e70);
  x022_actor_run_script_arg(0x28,0x4000,0x6061e70);
  x022_actor_run_script_arg(0x1f,0x4000,0x6061e70);
  x022_actor_run_script_arg(0x3d,0x4000,0x6061e70);
  x022_wait(0x1e);
  x022_actor_run_script_tgt(0x3d,0x1001f,0x6061e5c);
  x022_actor_run_script_tgt(0x1f,0x1003d,0x6061e5c);
  x022_wait(0x1e);
  x022_actor_run_script_arg(0x3d,0x4000,0x6061e70);
  x022_actor_run_script_arg(0x1f,0x4000,0x6061e70);
  x022_wait(10);
  x022_camera_rotate(0,0xffb50000,0x32,0);
  x022_camera_move(0x3900000,0xff600000,0x3300000,1);
  x022_camera_wait();
  x022_wait(0x14);
  s1st_sound_cmd(0x22d);
  iVar1 = x022_actor_get(0x3e);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  x022_actor_run_script(0x3e,0x6062308);
  x022_wait(7);
  s1st_sound_cmd(0x22d);
  iVar1 = x022_actor_get(0x3f);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  x022_actor_run_script(0x3f,0x6062308);
  x022_wait(5);
  s1st_sound_cmd(0x22d);
  iVar1 = x022_actor_get(0x40);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  x022_actor_run_script(0x40,0x6062308);
  x022_wait(10);
  x022_say(0x20,0x80);
  x022_wait(10);
  x022_actor_boing(0x3e,2);
  x022_actor_wait_script(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_set_anim(0x3f,4);
  x022_actor_wait_anim(0x3f);
  x022_say(0x3f,0x80);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  x022_say(0x40,0x80);
  x022_actor_run_script_tgt(0x3f,0x1003e,0x6061e5c);
  x022_actor_run_script_tgt(0x40,0x1003e,0x6061e5c);
  x022_wait(10);
  x022_actor_boing(0x3e,2);
  x022_actor_wait_script(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_boing(0x3f,2);
  x022_actor_wait_script(0x3f);
  x022_say(0x3f,0x80);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  x022_say(0x40,0x80);
  x022_say(0x28,0x80);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_run_script_tgt(0x3e,0x10007,0x6061e5c);
  x022_actor_run_script_tgt(0x3f,0x10007,0x6061e5c);
  x022_actor_run_script_tgt(0x40,0x10007,0x6061e5c);
  x022_wait(10);
  x022_camera_rotate(0,0x780000,0x3c,0);
  x022_camera_move(0x2c00000,0xffc00000,0x3100000,1);
  x022_camera_wait();
  x022_actor_run_script_tgt(0x1f,0x10007,0x6061e5c);
  x022_actor_run_script_tgt(7,0x1001f,0x6061e5c);
  x022_wait(10);
  x022_actor_boing(0x1f,2);
  x022_actor_wait_script(0x1f);
  x022_say(0x1f,0x80);
  x022_wait(10);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_wait(10);
  x022_actor_run_script_tgt(0x3d,0x10007,0x6061e5c);
  x022_actor_run_script_tgt(7,0x1003d,0x6061e5c);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_actor_wait_script(0x3d);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_wait(10);
  x022_actor_run_script_arg(0x3d,0x4000,0x6061e70);
  x022_actor_run_script_arg(7,0x4000,0x6061e70);
  x022_wait(0x14);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 4;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E5F8) void f_0605E5F8(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_load_char_sprites(0x60618f4,0x254000);
  s1st_load_wait();
  x022_cutscene_start(0x6061864);
  (*(volatile u32 *)0x06023B04) = 0x972;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  iVar1 = x022_camera_obj();
  *(undefined1 *)(iVar1 + 0x5d) = 0;
  x022_wait(10);
  x022_actor_boing(0x3e,2);
  x022_actor_wait_script(0x3e);
  x022_say_face(0x3e,0x80,0xdd);
  x022_actor_boing(0x28,2);
  x022_actor_wait_script(0x28);
  x022_say(0x28,0x80);
  x022_actor_boing(0x3e,2);
  x022_actor_wait_script(0x3e);
  x022_say_face(0x3e,0x80,0xdd);
  x022_actor_turn_toward(7,0x1f);
  x022_actor_turn_toward(0x1f,7);
  x022_actor_turn_toward(0x20,0x28);
  x022_actor_turn_toward(0x28,0x20);
  x022_wait(0x14);
  x022_actor_boing(0x3e,2);
  x022_actor_wait_script(0x3e);
  x022_say_face(0x3e,0x80,0xdd);
  x022_actor_turn_toward(7,0x3e);
  x022_actor_turn_toward(0x1f,0x3e);
  x022_actor_turn_toward(0x28,0x3e);
  x022_actor_turn_toward(0x20,0x3e);
  x022_actor_boing(0x3e,2);
  x022_actor_wait_script(0x3e);
  x022_say_face(0x3e,0x80,0xdd);
  x022_actor_boing(0x3e,2);
  x022_wait(10);
  x022_actor_vanish_fx(0x3e);
  x022_camera_rotate(0,0x5a0000,0x3c,0);
  x022_camera_wait();
  x022_wait(0x3c);
  x022_actor_boing(0x20,2);
  x022_actor_wait_script(0x20);
  x022_say(0x20,0x80);
  x022_actor_boing(0x3d,2);
  x022_actor_wait_script(0x3d);
  x022_actor_turn_toward(0x3d,7);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_wait(10);
  x022_actor_boing(0x1f,2);
  x022_actor_wait_script(0x1f);
  x022_actor_turn_toward(0x1f,7);
  x022_wait(10);
  x022_say(0x1f,0x80);
  x022_actor_turn_toward(0x1f,0x3d);
  x022_actor_turn_toward(0x3d,0x1f);
  x022_actor_set_anim(0x1f,3);
  x022_actor_set_anim(0x3d,3);
  x022_wait(0x1e);
  x022_actor_walk_to(0x20,0x4200000,0x2900000);
  x022_actor_walk_to(0x3d,0x4200000,0x2900000);
  x022_actor_walk_to(0x1f,0x4200000,0x2900000);
  x022_actor_walk_to(0x28,0x4200000,0x2900000);
  x022_actor_wait_move(0x20);
  x022_actor_wait_move(0x3d);
  x022_actor_wait_move(0x1f);
  x022_actor_wait_move(0x28);
  x022_actor_set_pos(0x20,0x10000000,0x10000000);
  x022_actor_set_pos(0x3d,0x10000000,0x10000000);
  x022_actor_set_pos(0x1f,0x10000000,0x10000000);
  x022_actor_set_pos(0x28,0x10000000,0x10000000);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_flag_clear(0x12f);
  x002_cutscene_end();
  return;
}

