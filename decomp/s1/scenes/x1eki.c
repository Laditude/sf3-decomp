/* X1EKI.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_06060240 ((s32 (*)())FN(0x06060240))
void f_0605E088(void);
int f_0605E0F4(void);
int f_0605E120(void);
undefined4 f_0605E1D0(void);
void f_0605E1E4(void);
void f_0605E2B4(void);
void f_0605EC48(void);

ORIG(0x0605E088) void f_0605E088(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x41c);
  if ((iVar1 == 0) && (iVar1 = x002_flag_test(0x41b), iVar1 != 0)) {
    f_0605E2B4();
    x002_flag_set(0x41c);
    x002_flag_set(0x41a);
  }
  else {
    iVar1 = x002_flag_test(0x41c);
    if (iVar1 != 0) {
      f_0605EC48();
    }
  }
  return;
}

ORIG(0x0605E0F4) int f_0605E0F4(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_06060240(0x9b1);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E120) int f_0605E120(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_06060240(0x9b2);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E1D0) undefined4 f_0605E1D0(void)
{
  x022_actor_set_anim(0x3e,2);
  return 0;
}

ORIG(0x0605E1E4) void f_0605E1E4(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x41c);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x98b;
    x022_actors_face_each_other(0x47,0);
    x022_say(0x47,0x80);
    iVar1 = x002_flag_test(0x41a);
    if (iVar1 == 0) {
      x022_actor_set_anim(0x47,2);
      x022_actor_walk_to(0x47,0x4100000,0xb00000);
      x022_actor_wait_move(0x47);
      x022_actor_set_anim(0x47,1);
      x002_flag_set(0x41a);
    }
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9ac;
    x022_actors_face_each_other(0x47,0);
    x022_say(0x47,0x80);
  }
  x022_actor_turn_to(0x47,-0x8000);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E2B4) void f_0605E2B4(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_load_char_sprites(0x6060b70,0x280000);
  (*(volatile u32 *)0x06023B04) = 0x99d;
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xf000;
  x022_actor_turn_to(0x47,-0x4000);
  x022_actor_turn_to(0,-0x5000);
  s1st_sound_cmd(0xf0);
  x022_say(0x47,0x80);
  x022_actor_run_script(0x40,0x6060724);
  x022_wait(0x1e);
  x022_actor_set_anim(0x47,2);
  x022_actor_walk_to(0x47,0x4700000,0x500000);
  x022_wait(0xf);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x3f00000,0xb00000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x002_flag_set(0x10d);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x4700000,0xb00000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x022_actor_turn_to(0,-0x5000);
  s1st_load_wait();
  s1st_sound_cmd(0x1c);
  x022_actors_add(0x6060a08);
  x022_actor_set_pos(2,0x4700000,0xb00000);
  x022_actor_set_anim(2,2);
  x022_actor_walk_to(2,0x4900000,0xb00000);
  x022_actor_wait_move(2);
  x022_actor_set_anim(2,1);
  x022_actor_turn_to(2,-0x5000);
  x022_actor_wait_move(0x47);
  x022_actor_set_anim(0x47,0);
  x022_actor_turn_to(0x47,-0x4000);
  x022_actor_set_speed(0x49,0x40000,0x40000);
  x022_actor_set_speed(0x4a,0x40000,0x40000);
  x022_actor_set_speed(0x4b,0x40000,0x40000);
  x022_actor_set_speed(0x4c,0x40000,0x40000);
  x022_actor_set_speed(0x4d,0x40000,0x40000);
  x022_actor_set_speed(0x4e,0x40000,0x40000);
  x022_actor_set_speed(0x4f,0x40000,0x40000);
  x022_actor_set_speed(0x50,0x40000,0x40000);
  x022_actor_set_speed(0x51,0x40000,0x40000);
  x022_actor_set_speed(0x52,0x40000,0x40000);
  x022_actor_set_anim(0x49,2);
  x022_actor_set_anim(0x4a,2);
  x022_actor_set_anim(0x4b,2);
  x022_actor_set_anim(0x4c,2);
  x022_actor_set_anim(0x4d,2);
  x022_actor_set_anim(0x4e,2);
  x022_actor_set_anim(0x4f,2);
  x022_actor_set_anim(0x50,2);
  x022_actor_set_anim(0x51,2);
  x022_actor_set_anim(0x52,2);
  x022_actor_set_pos(0x49,0x3000000,0x700000);
  x022_actor_set_pos(0x4a,0x3000000,0x500000);
  x022_camera_follow(0x49,1);
  x022_actor_run_script(0x49,0x6060420);
  x022_actor_run_script(0x4a,0x6060420);
  x022_wait(0x1e);
  x022_actor_set_pos(0x4b,0x3000000,0x700000);
  x022_actor_set_pos(0x4c,0x3000000,0x500000);
  x022_actor_run_script(0x4b,0x6060420);
  x022_actor_run_script(0x4c,0x6060420);
  x022_wait(0x1e);
  x022_actor_set_pos(0x4d,0x3000000,0x700000);
  x022_actor_set_pos(0x4e,0x3000000,0x500000);
  x022_actor_run_script(0x4d,0x6060420);
  x022_actor_run_script(0x4e,0x6060420);
  x022_wait(0x1e);
  x022_actor_set_pos(0x4f,0x3000000,0x700000);
  x022_actor_set_pos(0x50,0x3000000,0x500000);
  x022_actor_run_script(0x4f,0x6060420);
  x022_actor_run_script(0x50,0x6060420);
  x022_wait(0x1e);
  x022_actor_set_pos(0x51,0x3000000,0x700000);
  x022_actor_set_pos(0x52,0x3000000,0x500000);
  x022_actor_run_script(0x51,0x6060420);
  x022_actor_run_script(0x52,0x6060420);
  x022_wait(0x96);
  x022_actor_run_script(0x49,0x6060448);
  x022_actor_run_script(0x4a,0x6060448);
  x022_actor_run_script(0x4b,0x6060448);
  x022_actor_run_script(0x4c,0x6060448);
  x022_actor_run_script(0x4d,0x6060448);
  x022_actor_run_script(0x4e,0x6060448);
  x022_actor_run_script(0x4f,0x6060448);
  x022_actor_run_script(0x50,0x6060448);
  x022_actor_run_script(0x51,0x6060448);
  x022_actor_run_script(0x52,0x6060448);
  x022_say(0x48,0x80);
  x022_actor_run_script(0x40,0x6060744);
  x022_actor_wait_script(0x40);
  x022_actor_stop(0x49);
  x022_actor_stop(0x4a);
  x022_actor_stop(0x4b);
  x022_actor_stop(0x4c);
  x022_actor_stop(0x4d);
  x022_actor_stop(0x4e);
  x022_actor_stop(0x4f);
  x022_actor_stop(0x50);
  x022_actor_stop(0x51);
  x022_actor_stop(0x52);
  x022_actor_set_anim(0x49,0);
  x022_actor_set_anim(0x4a,0);
  x022_actor_set_anim(0x4b,0);
  x022_actor_set_anim(0x4c,0);
  x022_actor_set_anim(0x4d,0);
  x022_actor_set_anim(0x4e,0);
  x022_actor_set_anim(0x4f,0);
  x022_actor_set_anim(0x50,0);
  x022_actor_set_anim(0x51,0);
  x022_actor_set_anim(0x52,0);
  x022_wait(0x3c);
  x022_actor_set_pos(0x48,0x3100000,0x700000);
  x022_camera_follow(0x48,1);
  x022_actor_set_anim(0x48,2);
  x022_actor_walk_to(0x48,0x3500000,0x700000);
  x022_actor_wait_move(0x48);
  x022_actor_set_anim(0x48,1);
  x022_actor_set_anim(0x48,2);
  x022_actor_walk_to(0x48,0x3500000,0xa00000);
  x022_actor_wait_move(0x48);
  x022_actor_set_anim(0x48,1);
  x022_actor_set_anim(0x48,2);
  x022_actor_walk_to(0x48,0x3e00000,0xa00000);
  x022_actor_wait_move(0x48);
  x022_actor_set_anim(0x48,1);
  x022_actor_turn_to(0x48,-0x8000);
  x022_wait(0x1e);
  x022_say(0x48,0x80);
  x022_actor_run_script_arg(0x49,0,0x6060d14);
  x022_actor_run_script_arg(0x4a,0,0x6060d14);
  x022_actor_run_script_arg(0x4b,0,0x6060d14);
  x022_actor_run_script_arg(0x4c,0,0x6060d14);
  x022_actor_run_script_arg(0x4d,0,0x6060d14);
  x022_actor_run_script_arg(0x4e,0,0x6060d14);
  x022_actor_run_script_arg(0x4f,0,0x6060d14);
  x022_actor_run_script_arg(0x50,0,0x6060d14);
  x022_actor_run_script_arg(0x51,0,0x6060d14);
  x022_actor_run_script_arg(0x52,0,0x6060d14);
  s1st_sound_cmd(0x22a);
  x022_wait(0x1e);
  x022_actor_stop(0x49);
  x022_actor_stop(0x4a);
  x022_actor_stop(0x4b);
  x022_actor_stop(0x4c);
  x022_actor_stop(0x4d);
  x022_actor_stop(0x4e);
  x022_actor_stop(0x4f);
  x022_actor_stop(0x50);
  x022_actor_stop(0x51);
  x022_actor_stop(0x52);
  x022_wait(0xf);
  x022_actor_set_anim(0x48,3);
  x022_actor_wait_anim(0x48);
  x022_wait(0xf);
  x022_say(0x3d,0x80);
  x022_actor_turn_to(0x48,0);
  x022_actor_set_pos(0x3d,0x3d00000,0x1b00000);
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x3d00000,0xd00000);
  x022_wait(0x1e);
  x022_actor_set_speed(0x3e,0x60000,0x30000);
  x022_actor_set_pos(0x3e,0x3f00000,0x1b00000);
  x022_actor_set_anim(0x3e,2);
  x022_actor_walk_to(0x3e,0x3f00000,0xd00000);
  x022_actor_wait_move(0x3e);
  x022_actor_set_anim(0x3e,1);
  x022_actor_set_anim(0x3e,0);
  x022_wait(0x1e);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_wait(0x1e);
  x022_actor_boing(0x4f,2);
  x022_wait(0x1e);
  x022_actor_set_anim(0x4f,2);
  x022_actor_walk_to(0x4f,0x3c00000,0x900000);
  x022_actor_wait_move(0x4f);
  x022_actor_set_anim(0x4f,1);
  x022_actor_set_anim(0x4f,0);
  x022_actor_turn_toward(0x48,0x4f);
  x022_actor_turn_toward(0x3d,0x4f);
  x022_actor_turn_toward(0x3e,0x4f);
  x022_say(0x4f,0x80);
  iVar1 = x022_actor_get(0x4f);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
  x022_actor_set_anim(0x4f,2);
  x022_actor_walk_to(0x4f,0x3c00000,0x700000);
  x022_actor_wait_move(0x4f);
  x022_actor_set_anim(0x4f,1);
  x022_wait(1);
  iVar1 = x022_actor_get(0x4f);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
  x022_actor_set_anim(0x4f,0);
  x022_actor_turn_to(0x4f,0);
  x022_actors_face_each_other(0x3d,0x48);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actors_face_each_other(0x3e,0x48);
  x022_actor_boing(0x3e,2);
  x022_say(0x3e,0x80);
  x022_actor_turn_toward(0x48,0x3d);
  x022_actor_set_anim(0x48,4);
  x022_actor_wait_anim(0x48);
  x022_say(0x48,0x80);
  x022_actor_boing(0x3d,2);
  x022_actor_turn_toward(0x3e,0x3d);
  x022_wait(0x1e);
  x022_actor_turn_toward(0x3d,0x3e);
  x022_wait(0x1e);
  x022_actor_turn_toward(0x3d,0x48);
  x022_say(0x3d,0x80);
  x022_actor_turn_toward(0x3e,0x48);
  x022_wait(0x1e);
  x022_actor_set_anim(0x48,3);
  x022_actor_wait_anim(0x48);
  x022_wait(0x1e);
  x022_actors_face_each_other(0x3d,0x3e);
  x022_say(0x3d,0x80);
  x022_actor_boing(0x3e,2);
  x022_actor_turn_toward(0x3e,0x48);
  x022_wait(0xf);
  x022_actor_turn_toward(0x3e,0x3d);
  x022_wait(0xf);
  x022_actor_turn_toward(0x3e,0x48);
  x022_wait(0xf);
  x022_actor_turn_toward(0x3e,0x3d);
  x022_actor_boing(0x3e,2);
  x022_say(0x3e,0x80);
  x022_actor_turn_toward(0x3d,0x48);
  x022_say(0x3d,0x80);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_actor_set_anim(0x48,3);
  x022_actor_wait_anim(0x48);
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x3d00000,0x7f00000);
  x022_wait(0x1e);
  x022_actors_face_each_other(0x3e,0x48);
  x022_wait(0x1e);
  x022_actor_boing(0x3e,2);
  x022_actor_turn_toward(0x3e,0x3d);
  x022_say(0x3e,0x80);
  x022_actor_boing(0x3e,2);
  x022_actor_set_anim(0x3e,2);
  x022_actor_walk_to(0x3e,0x3d00000,0x7f00000);
  x022_wait(0x3c);
  x022_actor_turn_to(0x48,-0x8000);
  x022_say(0x48,0x80);
  x022_actor_run_script(0x49,0x60604dc);
  x022_actor_run_script(0x51,0x6060534);
  x022_wait(10);
  x022_actor_run_script(0x4a,0x60604dc);
  x022_actor_run_script(0x52,0x6060534);
  x022_wait(0x1e);
  x022_actor_run_script(0x4b,0x606058c);
  x022_actor_run_script(0x4f,0x60605e4);
  x022_wait(10);
  x022_actor_run_script(0x4c,0x606058c);
  x022_actor_run_script(0x50,0x60605e4);
  x022_wait(0x1e);
  x022_actor_run_script(0x4d,0x606063c);
  x022_actor_run_script(0x4e,0x60606b0);
  x022_wait(0x3c);
  x022_actor_set_anim(0x48,2);
  x022_actor_walk_to(0x48,0x3e00000,0x7f00000);
  s1st_sound_cmd(0xf0);
  x022_camera_follow(0,1);
  x022_wait(0x1e);
  x002_play_scene_music();
  x022_actors_face_each_other(0,0x47);
  x022_actor_turn_toward(2,0x47);
  x022_say(0x47,0x80);
  x022_actors_face_each_other(0,2);
  x022_say(2,0x80);
  x022_actor_set_anim(2,2);
  x022_actor_walk_to(2,0x4700000,0xb00000);
  x022_actor_wait_move(2);
  x022_actor_set_anim(2,1);
  x022_actor_set_pos(2,0x10000000,0x10000000);
  x002_cutscene_end();
  return;
}

ORIG(0x0605EC48) void f_0605EC48(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_load_char_sprites(0x6060b70,0x280000);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xf000;
  x022_wait(4);
  iVar1 = x002_flag_test(0x41d);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9ad;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9ae;
  }
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x3e00000,0x800000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  s1st_load_wait();
  x022_actors_add(0x6060a08);
  x022_actor_set_pos(2,0x3e00000,0x800000);
  x022_actor_set_anim(2,2);
  x022_actor_walk_to(2,0x3e00000,0xb00000);
  x022_actor_wait_move(2);
  x022_actor_set_anim(2,1);
  x022_actors_face_each_other(0,2);
  x022_say(2,0x80);
  x022_actor_set_anim(2,2);
  x022_actor_walk_to(2,0x3e00000,0x800000);
  x022_actor_wait_move(2);
  x022_actor_set_anim(2,1);
  x022_actor_set_pos(2,0x10000000,0x10000000);
  x002_cutscene_end();
  return;
}

