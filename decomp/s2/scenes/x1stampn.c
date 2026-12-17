/* X1STAMPN.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x022_actor_balloon ((s32 (*)())0x06070474)
void f_0605E678(void);
void f_0605EC60(void);
void f_0605ED18(void);
void f_0605EDE0(void);

ORIG(0x0605E678) void f_0605E678(void)
{
  u32 pipe_frame[14];   /* the stack locals at Ghidra's offsets */
  word *pwVar1;
  word *pwVar2;
  int iVar3;
  word *pwVar4;
  
  (*(undefined2 *)((u8 *)pipe_frame + 0x0)) = 0x15;
  (*(undefined2 *)((u8 *)pipe_frame + 0x2)) = 1;
  (*(undefined2 *)((u8 *)pipe_frame + 0x4)) = 0x16;
  (*(undefined2 *)((u8 *)pipe_frame + 0x6)) = 1;
  (*(undefined2 *)((u8 *)pipe_frame + 0x8)) = 0x17;
  (*(undefined2 *)((u8 *)pipe_frame + 0xA)) = 1;
  (*(undefined2 *)((u8 *)pipe_frame + 0xC)) = 0xffff;
  x002_cutscene_begin();
  x022_load_char_sprites((int)&(*(undefined2 *)((u8 *)pipe_frame + 0x0)),0x248800);
  s1st_load_wait();
  x022_cutscene_start(0x6062878);
  x022_camera_move(0x3100000,-1,0x6b00000,0);
  pwVar2 = (*(u16 *volatile *)0x0603CA80);
  pwVar4 = (*(u16 *volatile *)0x0603CA80) + 1;
  *pwVar4 = 0;
  pwVar1 = (*(u16 *volatile *)0x0603CA20);
  (*(u16 *volatile *)0x0603CA20)[1] = 0;
  *pwVar4 = 0xf334;
  *pwVar2 = 0xe928;
  *pwVar1 = 0xe928;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  iVar3 = x022_camera_obj();
  *(undefined1 *)(iVar3 + 0x5d) = 0;
  iVar3 = x022_actor_get(0x3e);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  iVar3 = x022_actor_get(0x3f);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  iVar3 = x022_actor_get(0x40);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  iVar3 = x022_actor_get(0x41);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  iVar3 = x022_actor_get(0x42);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  iVar3 = x022_actor_get(0x43);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  iVar3 = x022_actor_get(0x44);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(0x1e);
  (*(volatile u32 *)0x06023B04) = 0x966;
  x022_actor_boing(0x14,1);
  x022_wait(0x18);
  x022_say(0x14,0x80);
  x022_actor_set_anim(0x15,2);
  x022_actor_walk_to(0x15,0x3300000,0x6d00000);
  x022_actor_wait_move(0x15);
  x022_actor_set_anim(0x15,1);
  x022_wait(0x18);
  x022_actor_boing(0x15,1);
  x022_wait(0x20);
  x022_actor_turn_to(0x15,0);
  x022_say(0x15,0x80);
  x022_actor_set_anim(0x17,2);
  x022_actor_walk_to(0x17,0x3500000,0x6f00000);
  x022_wait(0x3c);
  x022_actor_set_anim(0x16,2);
  x022_actor_walk_to(0x16,0x3100000,0x6f00000);
  x022_actor_wait_move(0x17);
  x022_actor_set_anim(0x17,1);
  x022_actor_wait_move(0x16);
  x022_actor_set_anim(0x16,1);
  x022_actor_set_anim(0x17,4);
  x022_actor_wait_anim(0x17);
  x022_say(0x17,0x80);
  x022_actor_set_anim(0x15,3);
  x022_actor_wait_anim(0x15);
  x022_say(0x15,0x80);
  x022_actors_face_each_other(0x14,0x15);
  x022_wait(0x10);
  x022_actor_set_anim(0x15,4);
  x022_actor_set_anim(0x14,4);
  x022_actor_wait_anim(0x14);
  x022_actor_set_speed(0x3d,0x20000,0x10000);
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x2f00000,0x6d00000);
  x022_actor_set_anim(0x16,3);
  x022_actor_wait_anim(0x16);
  x022_say(0x16,0x80);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d,1);
  x022_actor_turn_toward(0x14,0x3d);
  x022_actor_turn_toward(0x15,0x3d);
  x022_wait(0x10);
  x022_actor_boing(0x3d,1);
  x022_say(0x3d,0x80);
  x022_actors_face_each_other(0x14,0x15);
  x022_wait(0x20);
  x022_actor_turn_toward(0x14,0x3d);
  x022_actor_turn_toward(0x15,0x3d);
  x022_say(0x14,0x80);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_turn_to(0x14,-0x8000);
  x022_actor_turn_to(0x15,-0x8000);
  x022_wait(0x18);
  x022_camera_set_speed(0x40000,0x10000);
  x022_camera_move(0x3100000,0xffa00000,0x4300000,1);
  x022_camera_rotate(0xc0000,0xff4c0000,0xac,0);
  x022_camera_wait();
  x022_camera_wait_rotate();
  x022_wait(0x18);
  x022_camera_move(0x3100000,0,0x6b00000,1);
  x022_camera_rotate(0xfff80000,0xff4c0000,0xa0,0);
  x022_camera_wait();
  x022_wait(0x18);
  x022_actor_boing(0x14,1);
  x022_actor_boing(0x15,1);
  x022_wait(0x20);
  x022_actor_turn_toward(0x14,0x3d);
  x022_actor_turn_toward(0x15,0x3d);
  x022_say(0x15,0x80);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actors_face_each_other(0x16,0x17);
  x022_actor_balloon(0x16,8);
  x022_actor_balloon(0x17,8);
  x022_wait(0x1e);
  x022_actor_boing(0x16,1);
  x022_wait(0x10);
  x022_actor_turn_toward(0x16,0x3d);
  x022_actor_balloon(0x16,9);
  s1st_sound_cmd(0x22e);
  x022_actor_hop(0x16,1);
  x022_say(0x16,0x80);
  x022_actor_turn_toward(0x17,0x3d);
  x022_actor_set_anim(0x17,4);
  x022_actor_wait_anim(0x17);
  x022_say(0x17,0x80);
  x022_actor_set_anim(0x15,3);
  x022_actor_wait_anim(0x15);
  x022_say(0x15,0x80);
  x022_actor_set_anim(0x3d,3);
  x022_actor_set_anim(0x15,3);
  x022_actor_set_anim(0x17,3);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_wait(0x10);
  x022_actor_turn_toward(0x16,0x14);
  x022_actor_set_anim(0x16,4);
  x022_actor_wait_anim(0x16);
  x022_wait(0x20);
  x022_actor_turn_toward(0x14,0x16);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_wait(0x20);
  x022_actor_boing(0x16,2);
  x022_wait(0x20);
  x022_actor_set_anim(0x16,3);
  x022_actor_wait_anim(0x16);
  x022_wait(0x10);
  x022_actor_set_speed(0x3d,0x40000,0x20000);
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x3100000,0x6b00000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d,1);
  x022_actor_set_pos(0x3d,0x10000000,0x10000000);
  x022_actor_set_anim(0x15,2);
  x022_actor_walk_to(0x15,0x3100000,0x6b00000);
  x022_actor_wait_move(0x15);
  x022_actor_set_anim(0x15,1);
  x022_actor_set_pos(0x15,0x10000000,0x10000000);
  x022_actor_set_anim(0x17,2);
  x022_actor_walk_to(0x17,0x3100000,0x6b00000);
  x022_actor_wait_move(0x17);
  x022_actor_set_anim(0x17,1);
  x022_actor_set_pos(0x17,0x10000000,0x10000000);
  x022_actor_set_speed(0x16,0x30000,0x10000);
  x022_actor_set_anim(0x16,2);
  x022_actor_walk_to(0x16,0x3100000,0x6b00000);
  x022_actor_wait_move(0x16);
  x022_actor_set_anim(0x16,1);
  x022_actor_set_pos(0x16,0x10000000,0x10000000);
  iVar3 = x022_actor_get(0x3e);
  *(undefined1 *)(iVar3 + 0x5c) = 1;
  iVar3 = x022_actor_get(0x43);
  *(undefined1 *)(iVar3 + 0x5c) = 1;
  x002_cutscene_end();
  x002_flag_set(0x870);
  return;
}

ORIG(0x0605EC60) void f_0605EC60(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_set_anim(0x14,1);
  iVar1 = x002_flag_test(0x873);
  if (iVar1 == 0) {
    iVar1 = 0x15;
    (*(volatile u32 *)0x06023B04) = 0x974;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x99c;
    iVar1 = 0x3c;
  }
  x022_say(iVar1,0x80);
  iVar1 = x022_actor_get(0x14);
  iVar1 = *(int *)(iVar1 + 0xc);
  x022_actor_set_anim(0x14,2);
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0xffff;
  }
  x022_actor_walk_to(0x14,(int)(short)((uint)iVar1 >> 0x10) << 0x10,0x6d00000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x002_cutscene_end();
  return;
}

ORIG(0x0605ED18) void f_0605ED18(void)
{
  x002_cutscene_begin();
  x022_camera_move(0x3100000,-1,0x5b00000,1);
  x022_camera_yaw_to(0xff6a0000,0x38);
  x022_wait(0x10);
  x022_actor_set_anim(0x14,1);
  x022_actor_turn_toward(0x14,0x43);
  x022_camera_wait();
  x022_camera_wait_rotate();
  s1st_sound_cmd(0x22d);
  x022_actor_run_script(0x43,0x6063520);
  x022_wait(0x28);
  (*(volatile u32 *)0x06023B04) = 0x975;
  x022_say(0x17,0x80);
  x002_cutscene_end();
  x002_flag_set(0x872);
  return;
}

ORIG(0x0605EDE0) void f_0605EDE0(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_wait(1);
  x022_camera_yaw_to(0xa40000,0x38);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x3100000,0x5500000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x022_actor_turn_to(0x14,-0x8000);
  x022_wait(0x20);
  x022_actor_set_anim(0x44,0);
  (*(volatile u32 *)0x06023B04) = 0x976;
  x022_say(0x44,0x80);
  x022_actor_boing(0x14,1);
  x022_wait(0x20);
  x022_actor_set_pos(0x17,0x3100000,0x5500000);
  x022_actor_set_anim(0x17,2);
  x022_actor_walk_to(0x17,0x3400000,0x5900000);
  x022_actor_wait_move(0x17);
  x022_actor_set_anim(0x17,1);
  x022_actor_turn_to(0x17,-0x8000);
  x022_actor_set_speed(0x16,0x40000,0x20000);
  x022_actor_set_pos(0x16,0x3100000,0x5500000);
  x022_actor_set_anim(0x16,2);
  x022_actor_walk_to(0x16,0x3200000,0x5900000);
  x022_actor_wait_move(0x16);
  x022_actor_set_anim(0x16,1);
  x022_actor_turn_to(0x16,-0x8000);
  x022_actor_set_pos(0x15,0x3100000,0x5500000);
  x022_actor_set_anim(0x15,2);
  x022_actor_walk_to(0x15,0x3300000,0x5700000);
  x022_actor_wait_move(0x15);
  x022_actor_set_anim(0x15,1);
  x022_actor_turn_to(0x15,-0x8000);
  x022_actor_set_pos(0x3d,0x3100000,0x5500000);
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x2f00000,0x5700000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d,1);
  x022_actor_turn_to(0x3d,-0x8000);
  x022_actor_boing(0x16,1);
  x022_wait(0x18);
  x022_say(0x16,0x80);
  iVar1 = (*(volatile u32 *)0x0603CA80);
  *(undefined4 *)((*(volatile u32 *)0x0603CA80) + 0x10) = 0x40;
  *(dword *)(iVar1 + 4) = 0xfe400000;
  x022_wait(0x18);
  x022_say(0x44,0x80);
  x022_actors_face_each_other(0x16,0x17);
  x022_wait(0x18);
  x022_actors_face_each_other(0x14,0x15);
  x022_wait(0x18);
  x022_actor_set_anim(0x16,3);
  x022_actor_set_anim(0x17,3);
  x022_actor_set_anim(0x15,3);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_wait(0x10);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x3100000,0x5300000);
  x022_actor_set_anim(0x17,2);
  x022_actor_walk_to(0x17,0x3400000,0x5700000);
  x022_actor_set_anim(0x16,2);
  x022_actor_walk_to(0x16,0x3200000,0x5700000);
  x022_actor_set_anim(0x15,2);
  x022_actor_walk_to(0x15,0x3300000,0x5500000);
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x2f00000,0x5500000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d,1);
  x022_actor_set_anim(0x14,1);
  x022_actor_set_anim(0x17,1);
  x022_actor_set_anim(0x16,1);
  x022_actor_set_anim(0x15,1);
  s1st_sound_cmd(0x22d);
  x022_actor_sprite_mode(0x3f,1);
  iVar1 = x022_actor_get(0x3f);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  x022_actor_run_script(0x3f,0x6063578);
  x022_wait(8);
  s1st_sound_cmd(0x22d);
  x022_actor_sprite_mode(0x40,1);
  iVar1 = x022_actor_get(0x40);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  x022_actor_run_script(0x40,0x6063578);
  x022_wait(8);
  s1st_sound_cmd(0x22d);
  x022_actor_sprite_mode(0x41,1);
  iVar1 = x022_actor_get(0x41);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  x022_actor_run_script(0x41,0x6063578);
  x022_wait(8);
  s1st_sound_cmd(0x22d);
  x022_actor_sprite_mode(0x42,1);
  iVar1 = x022_actor_get(0x42);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  x022_actor_run_script(0x42,0x6063578);
  x022_wait(0x10);
  x022_actor_sprite_mode(0x3f,0);
  x022_actor_sprite_mode(0x40,0);
  x022_actor_sprite_mode(0x41,0);
  x022_actor_sprite_mode(0x42,0);
  x022_actor_boing(0x14,1);
  x022_wait(0x18);
  x022_say(0x14,0x80);
  s1st_sound_cmd(0x11);
  iVar1 = x022_actor_get(0x3e);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x022_actor_get(0x44);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  x022_actor_set_anim(0x44,2);
  x022_wait(4);
  x022_actor_set_anim(0x3f,2);
  x022_actor_walk_to(0x3f,0x3300000,0x4e00000);
  x022_actor_set_anim(0x40,2);
  x022_actor_walk_to(0x40,0x2f00000,0x4e00000);
  x022_wait(0x19);
  x022_actor_turn_toward(0x3f,0x3e);
  x022_actor_turn_toward(0x40,0x3e);
  x022_wait(0x18);
  iVar1 = x022_actor_get(0x44);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x022_actor_get(0x3e);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  x022_actor_turn_to(0x3f,0);
  x022_actor_turn_to(0x40,0);
  iVar1 = x022_actor_get(0x3f);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
  x022_actor_set_anim(0x3f,2);
  x022_actor_walk_to(0x3f,0x3300000,0x4d00000);
  x022_actor_wait_move(0x3f);
  x022_actor_set_anim(0x3f,1);
  x022_wait(1);
  iVar1 = x022_actor_get(0x3f);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
  iVar1 = x022_actor_get(0x40);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
  x022_actor_set_anim(0x40,2);
  x022_actor_walk_to(0x40,0x2f00000,0x4d00000);
  x022_actor_wait_move(0x40);
  x022_actor_set_anim(0x40,1);
  x022_wait(1);
  iVar1 = x022_actor_get(0x40);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
  x022_actor_turn_to(0x3e,-0x4000);
  x022_wait(8);
  x022_actor_turn_to(0x3e,0);
  x022_wait(0x10);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_boing(0x14,1);
  x022_actor_boing(0x3d,1);
  x022_actor_boing(0x15,1);
  x022_actor_boing(0x16,1);
  x022_actor_boing(0x17,1);
  x022_wait(0x30);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_boing(0x3f,1);
  x022_wait(0x18);
  x022_say(0x3f,0x80);
  x022_actor_boing(0x15,1);
  x022_wait(0x18);
  x022_actor_set_anim(0x15,2);
  x022_actor_walk_to(0x15,0x3300000,0x5300000);
  x022_actor_wait_move(0x15);
  x022_actor_set_anim(0x15,1);
  x022_actor_balloon(0x3f,0);
  x022_actor_boing(0x3f,1);
  x022_wait(0x10);
  x022_actor_set_anim(0x3f,2);
  x022_actor_walk_to(0x3f,0x3300000,0x4e00000);
  x022_actor_turn_to(0x44,0);
  iVar1 = x022_actor_get(0x3e);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x022_actor_get(0x44);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  x022_actor_set_anim(0x44,2);
  x022_wait(0x28);
  iVar1 = x022_actor_get(0x3f);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
  x022_actor_set_anim(0x3f,2);
  x022_actor_walk_to(0x3f,0x3300000,0x4d00000);
  x022_actor_wait_move(0x3f);
  x022_actor_set_anim(0x3f,1);
  x022_wait(1);
  iVar1 = x022_actor_get(0x3f);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
  x022_wait(0xd);
  iVar1 = x022_actor_get(0x44);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x022_actor_get(0x3e);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  x022_actor_set_anim(0x3e,4);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_set_anim(0x15,4);
  x022_actor_wait_anim(0x15);
  x022_say(0x15,0x80);
  x022_actors_face_each_other(0x3f,0x40);
  x022_actors_face_each_other(0x41,0x42);
  x022_actor_turn_toward(0x3f,0x3e);
  x022_actor_turn_toward(0x40,0x3e);
  x022_actor_turn_toward(0x41,0x3e);
  x022_actor_turn_toward(0x42,0x3e);
  x022_actor_boing(0x3f,1);
  x022_actor_boing(0x40,1);
  x022_actor_boing(0x41,1);
  x022_actor_boing(0x42,1);
  x022_wait(0x20);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_actors_face_each_other(0x15,0x14);
  x022_actors_face_each_other(0x16,0x14);
  x022_wait(0x20);
  x022_actor_turn_to(0x14,-0x8000);
  x022_actor_turn_toward(0x15,0x3e);
  x022_actor_turn_toward(0x16,0x3e);
  x022_actor_turn_toward(0x17,0x3e);
  x022_actor_set_anim(0x17,3);
  x022_actor_wait_anim(0x17);
  x022_say(0x17,0x80);
  x022_actor_set_anim(0x3e,4);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_actors_face_each_other(0x16,0x17);
  x022_wait(0x20);
  x022_actor_turn_toward(0x16,0x3e);
  x022_actor_turn_toward(0x17,0x3e);
  x022_actor_boing(0x16,1);
  x022_wait(0x18);
  x022_say(0x16,0x80);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_boing(0x3d,1);
  x022_wait(0x18);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_set_anim(0x3e,4);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_boing(0x14,1);
  x022_wait(0x18);
  x022_say(0x14,0x80);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_boing(0x15,1);
  x022_wait(0x18);
  x022_say(0x15,0x80);
  x022_actor_boing(0x3e,1);
  x022_wait(0x18);
  x022_say(0x3e,0x80);
  x022_actors_face_each_other(0x14,0x3d);
  x022_wait(0x20);
  x022_actor_turn_to(0x14,-0x8000);
  x022_actor_turn_toward(0x3d,0x3e);
  x022_actor_set_anim(0x14,4);
  x022_actor_wait_anim(0x14);
  x022_wait(0x10);
  x022_actors_face_each_other(0x3f,0x40);
  x022_actors_face_each_other(0x41,0x42);
  x022_wait(0x20);
  x022_actor_turn_to(0x3f,0);
  x022_actor_turn_to(0x40,0);
  x022_actor_turn_to(0x41,0);
  x022_actor_turn_to(0x42,0);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_turn_toward(0x3e,0x3f);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_actor_turn_toward(0x3e,0x40);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_actor_turn_toward(0x3e,0x14);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_actor_boing(0x3d,1);
  x022_wait(0x18);
  x022_say(0x3d,0x80);
  x022_actor_boing(0x3e,1);
  x022_wait(0x18);
  x022_say(0x3e,0x80);
  x022_actor_sprite_mode(0x3e,1);
  x022_wait(0x10);
  s1st_sound_cmd(0x22d);
  x022_actor_run_script(0x3e,0x6063520);
  x022_actor_run_script(0x44,0x6063520);
  x022_actor_sprite_mode(0x3f,1);
  x022_wait(0x10);
  s1st_sound_cmd(0x22d);
  x022_actor_run_script(0x3f,0x6063520);
  x022_actor_sprite_mode(0x40,1);
  x022_wait(0x10);
  s1st_sound_cmd(0x22d);
  x022_actor_run_script(0x40,0x6063520);
  x022_actor_sprite_mode(0x41,1);
  x022_wait(0x10);
  s1st_sound_cmd(0x22d);
  x022_actor_run_script(0x41,0x6063520);
  x022_actor_sprite_mode(0x42,1);
  x022_wait(0x10);
  s1st_sound_cmd(0x22d);
  x022_actor_run_script(0x42,0x6063520);
  s1st_sound_cmd(0xf0);
  x022_wait(0x40);
  x002_play_scene_music();
  x022_actor_boing(0x17,1);
  x022_actor_wait_script(0x17);
  x022_actor_turn_toward(0x17,0x16);
  x022_say(0x17,0x80);
  x022_actor_set_anim(0x16,4);
  x022_actor_wait_anim(0x16);
  x022_say(0x16,0x80);
  x022_actor_boing(0x3d,1);
  x022_wait(0x18);
  x022_say(0x3d,0x80);
  x022_actors_face_each_other(0x14,0x15);
  x022_wait(0x20);
  x022_actor_turn_toward(0x14,0x3d);
  x022_actor_turn_toward(0x15,0x3d);
  x022_wait(0x10);
  x022_actor_turn_toward(0x3d,0x14);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_boing(0x14,1);
  x022_wait(0x18);
  x022_say(0x14,0x80);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_set_anim(0x15,4);
  x022_actor_wait_anim(0x15);
  x022_say(0x15,0x80);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actors_face_each_other(0x16,0x17);
  x022_wait(0x18);
  x022_actor_boing(0x16,1);
  x022_actor_boing(0x17,1);
  x022_wait(0x18);
  x022_say(0x17,0x80);
  x022_actor_set_anim(0x16,3);
  x022_actor_wait_anim(0x16);
  x022_say(0x16,0x80);
  x022_actor_boing(0x15,1);
  x022_wait(0x18);
  x022_say(0x15,0x80);
  x022_actors_face_each_other(0x14,0x3d);
  x022_wait(0x18);
  x022_say(0x14,0x80);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_boing(0x15,1);
  x022_wait(0x18);
  x022_actor_turn_toward(0x15,0x14);
  x022_say(0x15,0x80);
  x022_actors_face_each_other(0x16,0x17);
  x022_actors_face_each_other(0x15,0x14);
  x022_actor_set_anim(0x16,3);
  x022_actor_set_anim(0x17,3);
  x022_actor_set_anim(0x15,3);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_wait(0x10);
  x022_actor_turn_toward(0x3d,0x14);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_set_anim(0x15,2);
  x022_actor_walk_to(0x15,0x3100000,0x5300000);
  x022_actor_wait_move(0x15);
  x022_actor_set_anim(0x15,1);
  x022_actor_set_pos(0x15,0x10000000,0x10000000);
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x3100000,0x5300000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d,1);
  x022_actor_set_pos(0x3d,0x10000000,0x10000000);
  x022_actor_set_anim(0x16,2);
  x022_actor_walk_to(0x16,0x3100000,0x5300000);
  x022_actor_wait_move(0x16);
  x022_actor_set_anim(0x16,1);
  x022_actor_set_pos(0x16,0x10000000,0x10000000);
  x022_actor_set_anim(0x17,2);
  x022_actor_walk_to(0x17,0x3100000,0x5300000);
  x022_actor_wait_move(0x17);
  x022_actor_set_anim(0x17,1);
  x022_actor_set_pos(0x17,0x10000000,0x10000000);
  x002_cutscene_end();
  x002_flag_set(0x873);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605E224(void);

ORIG(0x0605E224) void f_0605E224(void)
{
  int iVar1;
  int iVar2;
  dword a1;
  dword a2;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  iVar1 = s1st_rand_n(6);
  (*(volatile u32 *)0x06023B04) = (int)(short)iVar1 + 0x9ad;
  iVar1 = x022_actor_get(0x14);
  x022_actor_set_pos(0x16,(int)(short)((uint)*(undefined4 *)(iVar1 + 0xc) >> 0x10) << 0x10,
                     (int)(short)((uint)*(undefined4 *)(iVar1 + 0x14) >> 0x10) << 0x10);
  s1st_debug_print(0x605e214,0,10);
  s1st_debug_print_dec(*(*(u32 *volatile *)0x0602A06C),0,0xb);
  s1st_debug_print(0x605e21c,0,0xc);
  s1st_debug_print_dec((*(u32 *volatile *)0x0602A06C)[6],0,0xd);
  if (*(*(u32 *volatile *)0x0602A06C) == 3) {
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
    x022_wait(10);
    iVar2 = x022_actor_get(0x16);
    *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
    x022_actor_set_anim(0x16,2);
    x022_actor_walk_to(0x16,0x3960000,0x4ef0000);
    x022_actor_wait_move(0x16);
    x022_actor_set_anim(0x16,1);
    x022_wait(1);
    iVar2 = x022_actor_get(0x16);
  }
  else if (*(*(u32 *volatile *)0x0602A06C) == 4) {
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x5000;
    x022_wait(10);
    iVar2 = x022_actor_get(0x16);
    *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
    x022_actor_set_anim(0x16,2);
    x022_actor_walk_to(0x16,0x3b50000,0x34e0000);
    x022_actor_wait_move(0x16);
    x022_actor_set_anim(0x16,1);
    x022_wait(1);
    iVar2 = x022_actor_get(0x16);
  }
  else {
    if ((*(u32 *volatile *)0x0602A06C)[6] == 0x32) {
      *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x9000;
      x022_wait(10);
      iVar2 = x022_actor_get(0x16);
      *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
      x022_actor_set_anim(0x16,2);
      a2 = 0x4050000;
      a1 = 0x3430000;
    }
    else {
      if ((*(u32 *volatile *)0x0602A06C)[6] != 0x31) goto LAB_0605e432;
      *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xd000;
      x022_wait(10);
      iVar2 = x022_actor_get(0x16);
      *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
      x022_actor_set_anim(0x16,2);
      a2 = 0x40e0000;
      a1 = 0x2b10000;
    }
    x022_actor_walk_to(0x16,a1,a2);
    x022_actor_wait_move(0x16);
    x022_actor_set_anim(0x16,1);
    x022_wait(1);
    iVar2 = x022_actor_get(0x16);
  }
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
LAB_0605e432:
  x022_actor_turn_toward(0x16,0x14);
  x022_wait(10);
  x022_actor_turn_toward(0x14,0x16);
  x022_wait(10);
  x022_actor_boing(0x16,3);
  x022_wait(10);
  x022_say(0x16,0x80);
  x022_wait(10);
  iVar2 = x022_actor_get(0x16);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x16,2);
  x022_actor_walk_to(0x16,(int)(short)((uint)*(undefined4 *)(iVar1 + 0xc) >> 0x10) << 0x10,
                     (int)(short)((uint)*(undefined4 *)(iVar1 + 0x14) >> 0x10) << 0x10);
  x022_actor_wait_move(0x16);
  x022_actor_set_anim(0x16,1);
  x022_wait(1);
  iVar1 = x022_actor_get(0x16);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
  x022_actor_set_pos(0x16,0x10000000,0x10000000);
  x002_cutscene_end();
  return;
}


/* tasks drawing one of the file's VDP1 command lists, each with its own list (the title card's stile and "End"
 * mark: lib_town3.c's sc_card_task adds them), so the scene's own code rather than a library block */

ORIG(0x0606165C) void sc_card_stile_draw(void)
{
    s1st_05544(0x06063CA0, MEM32(0x06023A18) + 0xA0000);
}

ORIG(0x06061684) void sc_card_end_draw(void)
{
    s1st_05544(0x06063CC0, MEM32(0x06023A18) + 0xA0000);
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-10: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_E590 ((s32 (*)())FN1ST(0x0600E590))
#define x006_light_get ((s32 (*)())0x06043E5C)
#define x006_light_tint ((s32 (*)())0x06043E2C)
#define f_0605E06C ((s32 (*)())FN(0x0605E06C))
#define f_0605FA40 ((s32 (*)())FN(0x0605FA40))
#define f_0606107C ((s32 (*)())FN(0x0606107C))
#define f_060616E0 ((s32 (*)())FN(0x060616E0))
undefined4 f_0605E508(void);

ORIG(0x0605E508) undefined4 f_0605E508(void)
{
  /* funcdiff: --stub 0605E06C=0,0605FA40=0,0606107C=0,060616E0=0,0605E678=0,0602A330=0,0602A33C=0,06070030=0,06070060=0,060701A4=0 --nargs 0605E06C=1,0605FA40=3,0606107C=3,060616E0=2,0605E678=0,0602A330=0,0602A33C=0,06070030=2,06070060=1,060701A4=3 */  /* scene setup that ends in a cutscene or a child task: the in-file children are stubbed (their own C is tested on its own), so the engine calls and the arguments of each are compared */
  u32 pipe_frame[8];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  code *pcVar2;
  
  iVar1 = x006_light_get();
  (*(volatile u16 *)0x060FFDA0) = 0x2024;
  f_0605E06C(0);
  s1st_E590(0x42);
  s1st_set_sys_byte(-7,0);
  s1st_set_sys_byte(5,0xf);
  x003_cursor_colour(0);
  f_0605FA40(0xfffffffd,0xfffffffd,0);
  x006_light_tint(-6,-6,-3);
  x002_flag_set(0x111);
  s1st_wait_frames(1);
  x002_flag_clear(0x111);
  *(word *)(iVar1 + 0x20) = 0xbbac;
  *(word *)(iVar1 + 0x22) = 0x32f;
  f_0606107C(0x400e,0x10000000,0x10000000);
  f_0606107C(0x400c,0x10000000,0x10000000);
  f_0606107C(0x400d,0x10000000,0x10000000);
  f_0606107C(0x400e,0x10000000,0x10000000);
  (*(volatile u8 *)0x060B881C) = 0;
  (*(volatile u8 *)0x060B8813) = 0;
  iVar1 = x002_flag_test(0x870);
  if (iVar1 == 0) {
    /* (17 Dec 2026, sycl2) the Synchronology (the owner's SYC8 "A)": the games' own start cards after its chapter 4 are left
     * out too, until its order has chapters after 4): no S2 "Chapter 3" card here (scene 105, after the Synchronology's
     * "Chapter 4 End") */
    if (!bank_sync_on()) f_060616E0(3,0);
    pcVar2 = (code *)FN(0x0605E678);
  }
  else {
    x002_cutscene_begin();
    (*(undefined2 *)((u8 *)pipe_frame + 0x0)) = 0x16;
    (*(undefined2 *)((u8 *)pipe_frame + 0x2)) = 1;
    (*(undefined2 *)((u8 *)pipe_frame + 0x4)) = 0xffff;
    x022_load_char_sprites((int)&(*(undefined2 *)((u8 *)pipe_frame + 0x0)),0x248800);
    x022_cutscene_start(0x6062848);
    x022_actor_set_pos(0x16,0x10000000,0x10000000);
    pcVar2 = (code *)0x602a33c;
  }
  (*pcVar2)();
  return 0;
}

