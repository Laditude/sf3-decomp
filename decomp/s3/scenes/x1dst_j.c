/* X1DST_J.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_load_flush ((s32 (*)())0x06011F7C)
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0605EEF4 ((s32 (*)())0x0605EEF4)
void f_0605E08C(void);
void f_0605E168(void);
void f_0605E214(void);
void f_0605E3B8(void);
int f_0605EDD4(int param_1,int param_2);
void f_0605F7A4(int param_1,int param_2);

ORIG(0x0605E08C) void f_0605E08C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  s1st_file_load(0x300,0);
  s1st_file_load(0x1da,0);
  (*(volatile u32 *)0x06023B04) = 0x9c5;
  x022_say(-1,0x80);
  while ((*(volatile u16 *)0x060214AC) != 0) {
    s1st_wait_frames(1);
  }
  iVar1 = (*(code *)0x606809c)(0);
  x003_windows_close_all();
  if (iVar1 == 0) {
    s1st_file_load(0x300,0x200000);
    s1st_file_load(0x1da,0x6078000);
    s1st_load_wait();
    x033_new_game();
    x002_scene_load_files(0x5d);
    s1st_load_wait();
  }
  else {
    s1st_load_flush();
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605E168) void f_0605E168(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x2d,7);
  (*(volatile u32 *)0x06023B04) = 0x9c7;
  iVar1 = f_0605EEF4(3);
  x003_msg_arg_set(iVar1,5);
  x022_say_keep(0x2d,0x80);
  x022_say_keep(0x2d,0x80);
  iVar1 = x022_ask_yes_no(7,0);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9a7;
    x022_say_keep(0x2d,0x80);
  }
  else {
    x022_say_keep(0x2d,0x80);
    x022_say_keep(0x2d,0x80);
    x022_say_keep(0x2d,0x80);
    x022_say(0x2d,0x80);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605E214) void f_0605E214(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3d,7);
  iVar1 = x002_flag_test(0x82f);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9c6;
    x022_say(0x3d,0x80);
    x002_flag_set(0x82f);
  }
  iVar1 = f_0605EDD4(0x3d,0x9b2);
  if (iVar1 == 0) {
    iVar1 = x002_flag_test(0x3d4);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x999;
    }
    else {
      (*(volatile u32 *)0x06023B04) = 0x9a0;
    }
    x022_say(0x3d,0x80);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605E3B8) void f_0605E3B8(void)
{
  uint uVar1;
  
  x022_load_char_sprites(0x6062c00,0x25d000);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x6000;
  x022_actor_set_pos(7,0x4b00000,0x2b00000);
  x022_actor_turn_to(7,0);
  (*(volatile u32 *)0x06023B04) = 0x966;
  s1st_load_wait();
  x022_actors_add(0x6062c18);
  x022_camera_move(0x4b00000,-1,0x3100000,1);
  x022_camera_wait();
  uVar1 = x002_force_nibble_get(0xa8);
  if ((uVar1 & 7) == 0) {
    x022_actor_set_pos(0x2a,0x10000000,0x10000000);
  }
  uVar1 = x002_force_nibble_get(0xac);
  if ((uVar1 & 7) == 0) {
    x022_actor_set_pos(0x2b,0x10000000,0x10000000);
  }
  x022_portrait_preload(0x20);
  x022_portrait_preload(0x3d);
  x022_portrait_preload(0x28);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_say(0x28,0x80);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_set_anim(0x28,4);
  x022_say(0x28,0x80);
  x022_actor_wait_anim_id(0x28,4);
  x022_actor_set_anim(0x3d,3);
  x022_say(0x3d,0x80);
  x022_actor_wait_anim_id(0x3d,3);
  x022_actor_set_anim(0x1f,4);
  x022_say(0x1f,0x80);
  x022_actor_wait_anim_id(0x1f,4);
  x022_actor_set_anim(0x20,4);
  x022_say(0x20,0x80);
  x022_actor_wait_anim_id(0x20,4);
  x022_say(0x20,0x80);
  x022_actor_set_anim(0x3d,4);
  x022_say(0x3d,0x80);
  x022_actor_wait_anim_id(0x3d,4);
  x022_actor_set_anim(0x28,4);
  x022_say(0x28,0x80);
  x022_actor_wait_anim_id(0x28,4);
  x022_actor_balloon(0x3d,8);
  x022_wait(10);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_wait(0x14);
  x022_actor_balloon(0x20,0);
  x022_wait(10);
  x022_actor_turn_toward(0x20,0x3d);
  x022_actor_set_anim(0x20,3);
  x022_say(0x20,0x80);
  x022_actor_wait_anim_id(0x20,3);
  x022_actor_hop(0x3d,1);
  x022_actor_boing(0x3d,2);
  x022_say(0x3d,0x80);
  x022_actor_wait_script(0x3d);
  x022_actor_turn_toward(0x3d,0x20);
  x022_say(0x3d,0x80);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xe000;
  x022_wait(10);
  x022_wait(0x14);
  x022_actor_boing(0x20,1);
  x022_say(0x20,0x80);
  x022_actor_wait_script(0x20);
  x022_actors_face_each_other(7,0x1f);
  x022_wait(0x14);
  x022_actor_turn_toward(7,0x20);
  x022_actor_turn_toward(0x1f,0x20);
  x022_actor_balloon(0x3d,7);
  x022_actor_set_anim(0x20,4);
  x022_actor_wait_anim(0x20);
  x022_say(0x20,0x80);
  x022_actor_set_anim(0x20,3);
  x022_actor_wait_anim(0x20);
  x022_say(0x20,0x80);
  x022_actor_turn_toward(0x20,0x1f);
  x022_wait(0x14);
  x022_actor_turn_toward(0x20,0x3d);
  x022_say(0x20,0x80);
  x022_actor_boing(0x20,2);
  x022_say(0x20,0x80);
  x022_actor_wait_script(0x20);
  x022_actor_boing(0x3d,1);
  x022_say(0x3d,0x80);
  x022_actor_wait_script(0x3d);
  x022_actor_set_anim(0x20,3);
  x022_say(0x20,0x80);
  x022_actor_wait_anim_id(0x20,3);
  x022_actor_turn_toward(0x28,0x20);
  x022_actor_boing(0x28,1);
  x022_say(0x28,0x80);
  x022_actor_wait_script(0x28);
  x022_actor_turn_toward(0x20,0x28);
  x022_actor_set_anim(0x20,4);
  x022_actor_wait_anim(0x20);
  x022_say(0x20,0x80);
  x022_wait(10);
  x022_actors_face_each_other(0x3d,0x28);
  x022_wait(0x18);
  x022_actor_turn_toward(0x3d,0x20);
  x022_actor_set_anim(0x3d,3);
  x022_say(0x3d,0x80);
  x022_actor_wait_anim_id(0x3d,3);
  x022_actor_turn_toward(0x20,0x1f);
  x022_actor_turn_toward(0x3d,0x1f);
  x022_say(0x3d,0x80);
  x022_actor_turn_toward(0x1f,0x3d);
  x022_actor_set_anim(0x3d,4);
  x022_say(0x3d,0x80);
  x022_actor_wait_anim_id(0x3d,4);
  x022_actor_boing(0x3d,1);
  x022_say(0x3d,0x80);
  x022_actor_wait_script(0x3d);
  x022_actor_set_anim(0x3d,3);
  x022_say(0x3d,0x80);
  x022_actor_wait_anim_id(0x3d,3);
  x022_say(-1,0x80);
  s1st_sound_cmd(0x107);
  s1st_jingle_wait();
  s1st_wait_frames(2);
  x003_windows_close_all();
  x022_actor_boing(0x28,1);
  x022_actor_wait_script(0x28);
  x022_actor_turn_toward(0x28,0x3d);
  x022_say(0x28,0x80);
  x022_actor_turn_toward(0x28,0x1f);
  x022_actor_set_anim(0x28,3);
  x022_say(0x28,0x80);
  x022_actor_wait_anim_id(0x28,3);
  x022_join_force(0x28,1);
  x022_wait(0x14);
  x022_actor_set_pos(0x3e,0x4d00000,0x3f00000);
  x022_say(0x3e,0x80);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x3000;
  x022_camera_wait();
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_actor_turn_toward(0x3d,0x3e);
  x022_say(0x3d,0x80);
  x022_actor_set_anim(0x3e,2);
  x022_actor_walk_to(0x3e,0x4d00000,0x3500000);
  x022_actor_wait_move(0x3e);
  x022_actor_set_anim(0x3e,1);
  x022_actor_turn_toward(0x3d,0x3e);
  x022_actor_turn_toward(0x20,0x3e);
  x022_actor_turn_toward(0x1f,0x3e);
  x022_actor_turn_toward(0x28,0x3e);
  x022_actor_turn_toward(0x2c,0x3e);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_actor_set_anim(0x3d,4);
  x022_say(0x3d,0x80);
  x022_actor_wait_anim_id(0x3d,4);
  x022_actor_set_anim(0x3e,3);
  x022_say(0x3e,0x80);
  x022_actor_wait_anim_id(0x3e,3);
  x022_actor_set_anim(0x3e,4);
  x022_say(0x3e,0x80);
  x022_actor_wait_anim_id(0x3e,4);
  x022_actor_set_anim(0x3d,4);
  x022_say(0x3d,0x80);
  x022_actor_wait_anim_id(0x3d,4);
  x022_actor_boing(0x3e,1);
  x022_actor_wait_script(0x3e);
  x022_actor_set_anim(0x3e,3);
  x022_say(0x3e,0x80);
  x022_actor_wait_anim_id(0x3e,3);
  x022_actors_face_each_other(7,0x1f);
  x022_wait(0x14);
  x022_actor_turn_toward(7,0x3e);
  x022_actor_turn_toward(0x1f,0x3e);
  x022_actor_boing(0x20,1);
  x022_say(0x20,0x80);
  x022_actor_wait_script(0x20);
  x022_actor_set_anim(0x3e,3);
  x022_say(0x3e,0x80);
  x022_actor_wait_anim_id(0x3e,3);
  x022_actor_boing(0x28,2);
  x022_say(0x28,0x80);
  x022_actor_wait_script(0x28);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_actor_turn_toward(0x3d,0x3e);
  x022_say(0x3d,0x80);
  x022_wait(0x14);
  x022_actor_set_anim(0x3e,4);
  x022_say(0x3e,0x80);
  x022_actor_wait_anim_id(0x3e,4);
  x022_actors_face_each_other(0x3d,0x20);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3d,0x3e);
  x022_actor_turn_toward(0x20,0x3e);
  x022_actor_set_anim(0x1f,4);
  x022_say(0x1f,0x80);
  x022_actor_wait_anim_id(0x1f,4);
  x022_actor_boing(0x3e,1);
  x022_say(0x3e,0x80);
  x022_actor_wait_script(0x3e);
  x022_actors_face_each_other(0x1f,7);
  x022_actors_face_each_other(0x2c,0x28);
  x022_actors_face_each_other(0x3d,0x20);
  x022_wait(0x10);
  x022_actor_set_anim(0x3e,3);
  x022_say(0x3e,0x80);
  x022_actor_wait_anim_id(0x3e,3);
  x022_actor_balloon(7,7);
  x022_actor_boing(7,1);
  x022_actor_wait_script(7);
  x022_actor_turn_toward(0x1f,0x3e);
  x022_actor_turn_toward(7,0x3e);
  x022_actor_set_anim(0x3e,3);
  x022_say(0x3e,0x80);
  x022_actor_wait_anim_id(0x3e,3);
  x022_actor_turn_toward(0x20,0x3e);
  x022_actor_turn_toward(0x3d,0x3e);
  x022_actor_turn_toward(0x28,0x3e);
  x022_actor_turn_toward(0x2a,0x3e);
  x022_wait(0x10);
  x022_actor_boing(0x20,1);
  x022_say(0x20,0x80);
  x022_actor_wait_script(0x20);
  x022_actor_boing(0x3e,1);
  x022_actor_wait_script(0x3e);
  x022_actor_turn_toward(0x3e,0x20);
  x022_actor_set_anim(0x3e,3);
  x022_say(0x3e,0x80);
  x022_actor_wait_anim_id(0x3e,3);
  x022_wait(10);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_actor_set_anim(0x3e,2);
  x022_actor_walk_to(0x3e,0x4d00000,0x3900000);
  x022_actor_balloon(0x3d,0);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_actor_wait_move(0x3e);
  x022_actor_set_anim(0x3e,1);
  x022_say(0x3d,0x80);
  x022_actor_turn_toward(0x3e,0x3d);
  x022_say(0x3e,0x80);
  x022_actor_set_anim(7,3);
  x022_actor_set_anim(0x1f,3);
  x022_actor_set_anim(0x20,3);
  x022_actor_set_anim(0x28,3);
  x022_actor_boing(0x2c,1);
  x022_actor_boing(0x2a,1);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_wait(10);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_actor_set_anim(0x3e,2);
  x022_actor_walk_to(0x3e,0x4d00000,0x4100000);
  x022_actor_wait_move(0x3e);
  x022_actor_set_anim(0x3e,1);
  x022_actor_set_pos(0x3e,0x10000000,0x10000000);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_actor_turn_toward(0x3d,7);
  x022_say(0x3d,0x80);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_actor_turn_to(0x3d,-0x4000);
  x022_actor_turn_to(0x28,0x4000);
  x022_actor_turn_to(0x2a,0x2000);
  x022_actor_turn_to(0x20,-0x8000);
  x022_actor_turn_to(0x2c,-0x6000);
  return;
}

ORIG(0x0605EDD4) int f_0605EDD4(int param_1,int param_2)
{
  int iVar1;
  
  x022_portrait_open(param_1,0x2c,0x34,0x80);
  s1st_file_load_wait(0x1db,0x6078000);
  iVar1 = 0x5a;
  x003_msg_window(param_2,0x5a,0x14,0x81);
  s1st_load_wait();
  do {
    iVar1 = x033_set_class(0,iVar1);
    x003_windows_close_all();
    switch(iVar1) {
    case 1:
      x033_apply_pending_exp(param_2 + 1);
      break;
    case 2:
      x033_level_to(param_2 + 7,0x9a9);
      break;
    case 3:
      x002_force_party_resize(0xc);
      iVar1 = x002_force_list(2,0);
      if (iVar1 == 0) {
        x003_msg_window(param_2 + 0x12,0x5a,0x14,0x81);
      }
      else {
        x022_portrait_close(param_1);
        x033_new_game();
        x022_portrait_open(param_1,0x2c,0x34,0x80);
      }
      break;
    case -1:
    case 0:
      x022_portrait_close(param_1);
      return iVar1;
    }
    iVar1 = 0x5a;
    x003_msg_window(param_2,0x5a,0x14,0x81);
  } while( true );
}

ORIG(0x0605F7A4) void f_0605F7A4(int param_1,int param_2)
{
  bool bVar1;
  int iVar2;
  
  iVar2 = x002_flag_test(0x103);
  if ((iVar2 != 0) && (bVar1 = param_2 < 5, param_2 = 1, bVar1)) {
    param_2 = 0;
  }
  (*(volatile u32 *)0x06023B04) = param_2 + 0x9ce;
  x022_say(param_1,0x80);
  return;
}

