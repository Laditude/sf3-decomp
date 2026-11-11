/* X1LECHA2.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_fade_white ((s32 (*)())FN1ST(0x06014284))
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_060601D8 ((s32 (*)())FN(0x060601D8))
#define f_060615A0 ((s32 (*)())FN(0x060615A0))
#define f_06061638 ((s32 (*)())FN(0x06061638))
#define f_060616B0 ((s32 (*)())FN(0x060616B0))
void f_0605F2D8(void);
void f_0605F3D0(void);
void f_0605F458(void);
void f_0605F524(void);
void f_0605F5A8(void);
undefined4 f_0605F630(void);
void f_0605F714(void);
void f_06060510(void);
void f_060607CC(void);

ORIG(0x0605F2D8) void f_0605F2D8(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(1);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
  f_06061638(0x13d,0x60644dc);
  f_06061638(0x13e,0x606447c);
  f_060616B0(0x13e);
  iVar1 = f_060615A0(0x13e);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = f_060615A0(0x13d);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  x022_wait(10);
  x022_actor_set_speed(7,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x4000000,0x2500000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  x002_cutscene_end();
  return;
}

ORIG(0x0605F3D0) void f_0605F3D0(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x985;
  x022_actors_face_each_other(0x43,7);
  x022_wait(10);
  x022_say_keep(0x43,0x80);
  iVar1 = x022_ask_yes_no(7,0);
  if (iVar1 == 0) {
    f_060601D8();
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 3;
  }
  else {
    x022_say(0x43,0x80);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605F458) void f_0605F458(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x983;
  x022_actors_face_each_other(0x41,7);
  x022_wait(10);
  x022_say(0x41,0x80);
  iVar1 = x022_ask_yes_no(7,0);
  if (iVar1 == 0) {
    f_06060510();
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 3;
  }
  else {
    x022_say(0x41,0x80);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605F524) void f_0605F524(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x983;
  x022_actors_face_each_other(0x41,7);
  x022_wait(10);
  x022_say(0x41,0x80);
  iVar1 = x022_ask_yes_no(7,0);
  if (iVar1 == 0) {
    f_06060510();
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 3;
  }
  else {
    x022_say(0x41,0x80);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605F5A8) void f_0605F5A8(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x985;
  x022_actors_face_each_other(0x43,7);
  x022_wait(10);
  x022_say_keep(0x43,0x80);
  iVar1 = x022_ask_yes_no(7,0);
  if (iVar1 == 0) {
    f_060601D8();
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 3;
  }
  else {
    x022_say(0x43,0x80);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605F630) undefined4 f_0605F630(void)
{
  int iVar1;
  
  x002_flag_clear(0x12f);
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0xcac);
  if (iVar1 == 0) {
    x022_actor_set_pos(0x41,0x10000000,0x10000000);
  }
  else {
    x022_actor_set_pos(0x43,0x10000000,0x10000000);
    x022_actor_set_pos(0x41,0x3e00000,0x4f00000);
    x022_actor_turn_to(0x41,-0x8000);
  }
  iVar1 = x002_flag_test(0xcab);
  if (iVar1 == 0) {
    x022_load_char_sprites(0x60636c4,0x23e000);
    s1st_load_wait();
    x022_actors_add(0x60635ec);
    f_0605F714();
    x002_flag_set(0xcab);
    f_060607CC();
  }
  (*(volatile u32 *)0x06064820) = 7;
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605F714) void f_0605F714(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  (*(volatile u32 *)0x06023B04) = 0x966;
  iVar2 = f_060615A0(0x13e);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = f_060615A0(0x13d);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_move(0x4000000,0,0x2f00000,0);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  x022_camera_rotate(0x60000,0,1,0);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  iVar2 = x022_actor_get(7);
  x022_camera_set_speed(0x30000,0x18000);
  x022_camera_rotate(0xfff30000,0,0x6e,0);
  x022_camera_move((int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,
                   (int)(short)((uint)*(undefined4 *)(iVar2 + 0x10) >> 0x10) << 0x10,
                   ((short)((uint)*(undefined4 *)(iVar2 + 0x14) >> 0x10) + 0x30) * 0x10000,1);
  x022_camera_wait();
  x022_wait(0x1e);
  iVar2 = f_060615A0(0x13e);
  *(undefined1 *)(iVar2 + 0x5c) = 3;
  iVar2 = f_060615A0(0x13d);
  *(undefined1 *)(iVar2 + 0x5c) = 3;
  x022_actor_boing(0x44,2);
  x022_wait(10);
  x022_say(0x44,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x3d,2);
  x022_wait(0x14);
  x022_say(0x3d,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x45,2);
  x022_wait(0x14);
  x022_say(0x45,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x46,2);
  x022_wait(0x14);
  x022_say(0x46,0x80);
  x022_wait(0x14);
  x022_actor_balloon(0x3d,7);
  x022_wait(0x28);
  x022_actor_boing(0x46,2);
  x022_wait(0x14);
  x022_say(0x46,0x80);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3d,0x46);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_wait(0x14);
  x022_say(0x3d,0x80);
  x022_wait(0x14);
  x022_actor_turn_to(0x3d,-0x8000);
  x022_actor_boing(0x1f,2);
  x022_wait(0x14);
  x022_actor_turn_toward(0x1f,7);
  x022_wait(0x14);
  x022_say(0x1f,0x80);
  x022_wait(0x14);
  x022_actor_turn_toward(7,0x1f);
  x022_wait(0x14);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_wait(0x14);
  x022_actor_turn_toward(0,7);
  x022_actor_turn_toward(1,7);
  x022_actor_turn_toward(0x45,7);
  x022_actor_turn_toward(0x44,7);
  x022_actor_turn_toward(0x14,7);
  x022_actor_turn_toward(0x15,7);
  x022_actor_turn_toward(0x46,7);
  x022_wait(0x1e);
  x022_actor_boing(0,3);
  x022_wait(10);
  x022_say(0,0x80);
  x022_wait(0x14);
  x022_actor_boing(1,2);
  x022_wait(0x14);
  x022_actor_turn_toward(1,0);
  x022_wait(0x14);
  x022_say(1,0x80);
  x022_wait(0x14);
  x022_actor_turn_toward(0,1);
  x022_wait(10);
  x022_actor_boing(0,2);
  x022_wait(0x14);
  x022_actor_boing(1,2);
  x022_wait(10);
  x022_say(1,0x80);
  x022_wait(0x14);
  iVar2 = x002_flag_test(0xcac);
  if (iVar2 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x970;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x971;
  }
  x022_actor_boing(0,2);
  x022_wait(0x14);
  x022_actor_turn_toward(0x15,7);
  x022_wait(0x14);
  x022_say(0x15,0x80);
  x022_wait(0x14);
  (*(volatile u32 *)0x06023B04) = 0x972;
  x022_actor_boing(0x14,2);
  x022_wait(0x14);
  x022_actor_set_anim(0x14,4);
  x022_actor_wait_anim(0x14);
  x022_wait(0x14);
  x022_say_keep(0x14,0x80);
  x022_wait(0x14);
  x022_actors_face_each_other(0x14,0);
  x022_wait(0x14);
  x022_actor_set_anim(0,3);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_wait(10);
  x022_actor_turn_toward(0,7);
  x022_actor_turn_toward(0x14,7);
  x022_wait(10);
  x022_actor_turn_toward(7,0);
  x022_wait(10);
  x022_actor_turn_toward(7,0x14);
  x022_wait(10);
  x022_actor_turn_to(7,0);
  x022_wait(10);
  iVar2 = x022_ask_yes_no(7,0);
  if (iVar2 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x973;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x974;
  }
  x022_say(0x14,0x80);
  x022_wait(0x14);
  (*(volatile u32 *)0x06023B04) = 0x975;
  x022_actor_set_anim(0,3);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_wait(0x14);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_wait(0x14);
  x022_actor_boing(0x44,2);
  x022_wait(10);
  x022_actor_turn_toward(7,0x44);
  x022_actor_turn_toward(0x44,7);
  x022_wait(0x14);
  x022_say(0x44,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x44,2);
  x022_wait(0x14);
  x022_say(0x44,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x44,2);
  x022_wait(0x14);
  x022_say(0x44,0x80);
  x022_wait(0x14);
  x022_actor_turn_to(0x44,-0x4000);
  x022_wait(0x14);
  x022_actor_turn_to(0x44,0);
  x022_wait(0x14);
  x022_actor_turn_to(0x44,0x4000);
  x022_wait(0x14);
  x022_actor_turn_toward(0x44,7);
  x022_wait(0x14);
  x022_say(0x44,0x80);
  x022_wait(0x14);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_wait(0x14);
  x022_actor_boing(0,2);
  x022_actor_boing(1,2);
  x022_actor_boing(0x45,2);
  x022_actor_boing(0x1f,2);
  x022_actor_boing(0x44,2);
  x022_actor_boing(0x14,2);
  x022_actor_boing(0x15,2);
  x022_actor_boing(0x46,2);
  x022_wait(0x14);
  x022_actor_turn_toward(0x44,0x14);
  x022_wait(0x14);
  x022_actor_boing(0x44,2);
  x022_wait(10);
  x022_actor_turn_toward(0x44,0);
  x022_wait(0x14);
  x022_actor_boing(0x44,2);
  x022_wait(10);
  x022_say(0x44,0x80);
  x022_wait(0x14);
  x022_actor_turn_to(7,0);
  x022_actor_boing(0,2);
  x022_actor_boing(1,2);
  x022_actor_boing(0x45,2);
  x022_actor_boing(0x1f,2);
  x022_actor_boing(0x14,2);
  x022_actor_boing(0x15,2);
  x022_actor_boing(0x46,2);
  x022_wait(0x14);
  iVar2 = x022_actor_get(0);
  x022_actor_turn_toward(1,0);
  x022_actor_turn_toward(0x45,0);
  x022_wait(10);
  x022_actor_walk_to(1,(int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,
                     (int)(short)((uint)*(undefined4 *)(iVar2 + 0x14) >> 0x10) << 0x10);
  x022_actor_walk_to(0x45,(int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,
                     (int)(short)((uint)*(undefined4 *)(iVar2 + 0x14) >> 0x10) << 0x10);
  x022_actor_wait_move(0x45);
  x022_actor_set_pos(1,0x10000000,0x10000000);
  x022_actor_set_pos(0x45,0x10000000,0x10000000);
  iVar2 = x022_actor_get(0x14);
  x022_actor_turn_toward(0x15,0x14);
  x022_actor_turn_toward(0x46,0x14);
  x022_wait(10);
  x022_actor_walk_to(0x15,(int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,
                     (int)(short)((uint)*(undefined4 *)(iVar2 + 0x14) >> 0x10) << 0x10);
  x022_actor_walk_to(0x46,(int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,
                     (int)(short)((uint)*(undefined4 *)(iVar2 + 0x14) >> 0x10) << 0x10);
  x022_actor_wait_move(0x46);
  x022_actor_set_pos(0x15,0x10000000,0x10000000);
  x022_actor_set_pos(0x46,0x10000000,0x10000000);
  iVar2 = x022_actor_get(0x1f);
  x022_actor_walk_to(0x44,(int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,
                     (int)(short)((uint)*(undefined4 *)(iVar2 + 0x14) >> 0x10) << 0x10);
  x022_actor_wait_move(0x44);
  x022_actor_set_pos(0x44,0x10000000,0x10000000);
  x022_actor_set_speed(0x1f,0x20000,0x10000);
  x022_actor_set_speed(0,0x30000,0x10000);
  x022_actor_set_speed(0x14,0x30000,0x10000);
  x022_actor_set_anim(0x1f,2);
  x022_actor_walk_to(0x1f,0x4000000,0x3b00000);
  x022_actor_wait_move(0x1f);
  x022_actor_set_anim(0x1f,1);
  x022_actor_turn_to(0x1f,0);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x3e00000,0x3900000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x4200000,0x3900000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x022_actor_set_anim(0,1);
  x022_actor_turn_to(0,0);
  x022_actor_turn_to(0x14,0);
  x022_wait(0x1e);
  x022_actor_set_anim(0,3);
  x022_actor_set_anim(0x14,3);
  x022_actor_set_anim(7,3);
  x022_actor_set_anim(0x1f,3);
  x022_actor_wait_anim(0x1f);
  x022_wait(0x14);
  x022_actor_boing(0x3d,2);
  x022_wait(0x14);
  x022_say(0x3d,0x80);
  x022_wait(0x14);
  x022_actor_turn_to(0x1f,-0x8000);
  x022_actor_turn_toward(0,0x1f);
  x022_actor_turn_toward(0x14,0x1f);
  x022_wait(0x14);
  x022_actor_set_anim(0,3);
  x022_actor_set_anim(0x14,3);
  x022_actor_set_anim(0x1f,3);
  x022_actor_wait_anim(0x1f);
  x022_wait(0x14);
  x022_actor_set_anim(0x1f,2);
  x022_actor_walk_to(0x1f,0x4000000,0x3300000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x3f00000,0x2700000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x4100000,0x2700000);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[10] = 0xe38;
  puVar1[1] = 0x8000;
  x022_camera_move(0x4000000,0,0x3500000,1);
  x022_actor_set_anim(0x1f,2);
  x022_actor_walk_to(0x1f,0x4000000,0x3300000);
  x022_actor_wait_move(0x1f);
  x022_actor_set_anim(0x1f,1);
  x022_wait(0x3c);
  x022_actor_set_anim(0,1);
  x022_actor_set_anim(0x14,1);
  x022_actor_turn_to(0,0);
  x022_actor_turn_to(0x14,0);
  x022_wait(0x14);
  x022_actor_turn_toward(0x1f,7);
  x022_wait(0x14);
  x022_say(0x1f,0x80);
  x022_wait(0x14);
  x022_actor_boing(7,3);
  x022_wait(10);
  x022_actor_turn_toward(7,0x1f);
  x022_wait(0x14);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_wait(0x14);
  x022_actor_set_anim(0x1f,3);
  x022_actor_wait_anim(0x1f);
  x022_wait(0x14);
  x022_actor_set_anim(0x1f,2);
  x022_actor_walk_to(0x1f,0x4000000,0x2900000);
  x022_actor_wait_move(0x1f);
  x022_actor_set_anim(0x1f,1);
  x022_wait(10);
  x022_actor_set_anim(0,3);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_wait(10);
  x022_actor_set_anim(0x1f,3);
  x022_actor_wait_anim(0x1f);
  x022_wait(10);
  x022_actor_turn_to(0,-0x8000);
  x022_actor_turn_to(0x14,-0x8000);
  x022_actor_turn_to(0x1f,-0x8000);
  x022_wait(10);
  f_06061638(0x13d,0x60644dc);
  f_06061638(0x13e,0x606447c);
  f_060616B0(0x13e);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x3f00000,0x2100000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x4100000,0x2100000);
  x022_actor_set_anim(0x1f,2);
  x022_actor_walk_to(0x1f,0x4000000,0x2300000);
  x022_actor_wait_move(0x1f);
  x022_actor_set_anim(0x1f,1);
  x022_actor_set_pos(0,0x10000000,0x10000000);
  x022_actor_set_pos(0x14,0x10000000,0x10000000);
  x022_actor_set_pos(0x1f,0x10000000,0x10000000);
  f_06061638(0x13d,0x606447c);
  f_06061638(0x13e,0x60644dc);
  f_060616B0(0x13e);
  x022_wait(0x14);
  iVar2 = x022_actor_get(7);
  x022_camera_move((int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,
                   (int)(short)((uint)*(undefined4 *)(iVar2 + 0x10) >> 0x10) << 0x10,
                   (int)(short)((uint)*(undefined4 *)(iVar2 + 0x14) >> 0x10) << 0x10,1);
  x022_camera_rotate(0,0xb40000,0xb4,0);
  x022_wait(200);
  x022_actor_boing(0x3d,2);
  x022_wait(0x14);
  x022_say(0x3d,0x80);
  x022_wait(0x14);
  x022_actor_turn_toward(7,0x3d);
  x022_wait(10);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_wait(0x14);
  x022_actor_boing(0x3d,2);
  x022_wait(0x14);
  x022_say(0x3d,0x80);
  return;
}

ORIG(0x06060510) void f_06060510(void)
{
  int iVar1;
  
  (*(volatile u32 *)0x06023B04) = 0x990;
  x022_actor_set_speed(7,0x20000,0x10000);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x4000000,0x4f00000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  x022_actor_turn_toward(0x41,7);
  iVar1 = x022_camera_obj();
  *(undefined1 *)(iVar1 + 0x5d) = 0;
  x022_camera_set_speed(0x20000,0x10000);
  iVar1 = x022_actor_get(7);
  x022_camera_move((int)(short)((uint)*(undefined4 *)(iVar1 + 0xc) >> 0x10) << 0x10,
                   (int)(short)((uint)*(undefined4 *)(iVar1 + 0x10) >> 0x10) << 0x10,
                   ((short)((uint)*(undefined4 *)(iVar1 + 0x14) >> 0x10) + -0x30) * 0x10000,1);
  x022_camera_yaw_to(0,0x28);
  x022_wait(0x3c);
  x022_camera_rotate(0xa0000,0,100,0);
  x022_wait(0x50);
  x022_actor_turn_toward(7,0x3d);
  x022_actor_turn_toward(0x3d,7);
  x022_wait(0x14);
  x022_say(0x3d,0x80);
  x022_wait(0x14);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_wait(0x14);
  x022_actor_boing(0x3d,2);
  x022_wait(0x14);
  x022_say(0x3d,0x80);
  x022_wait(0x14);
  x022_actor_boing(7,2);
  x022_wait(0x14);
  x022_actor_boing(0x3d,2);
  x022_wait(0x14);
  x022_say(0x3d,0x80);
  x022_wait(0x14);
  x022_actor_balloon(7,7);
  x022_wait(0x28);
  x022_actor_boing(0x3d,2);
  x022_wait(0x14);
  x022_say(0x3d,0x80);
  x022_wait(0x14);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_wait(0x14);
  x022_actor_boing(0x3d,1);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(0x14);
  x022_actor_boing(7,3);
  x022_wait(0x14);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_wait(0x14);
  x022_actor_boing(0x3d,2);
  x022_wait(0x14);
  x022_say(0x3d,0x80);
  x022_wait(0x14);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_wait(0x14);
  x022_actor_boing(0x41,2);
  x022_wait(0x14);
  x022_say(0x41,0x80);
  x022_wait(0x14);
  s1st_sound_cmd(0xf0);
  x022_wait(0x14);
  s1st_sound_cmd(0x47);
  x022_actor_turn_toward(7,0x41);
  x022_wait(0x14);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_wait(0x14);
  x022_actor_turn_to(7,0);
  x022_wait(0x14);
  f_06061638(0x151,0x6063704);
  f_06061638(0x150,0x60636dc);
  f_060616B0(0x150);
  x022_wait(0x14);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x4100000,0x5b00000);
  x022_wait(0x50);
  x002_flag_set(0x100);
  (*(volatile u32 *)0x06023AF4) = 0x78;
  s1st_fade_white((*(volatile u32 *)0x06023AF0),0x78);
  s1st_fade_wait();
  return;
}

ORIG(0x060607CC) void f_060607CC(void)
{
  u32 pipe_frame[38];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  short *psVar3;
  int iVar4;
  
  iVar1 = x002_force_list(0,(int)((short *)((u8 *)pipe_frame + 0x0)));
  iVar4 = 0;
  if (0 < iVar1) {
    do {
      psVar3 = ((short *)((u8 *)pipe_frame + 0x0)) + iVar4;
      if ((*psVar3 != 7) &&
         ((iVar2 = x002_force_nibble_get((int)*psVar3 << 2), iVar2 == 3 ||
          (iVar2 = x002_force_nibble_get((int)*psVar3 << 2), iVar2 == 0xb)))) {
        x002_force_nibble_set((int)*psVar3 << 2,0xb);
      }
      iVar4 = (int)(short)((short)iVar4 + 1);
    } while (iVar4 < iVar1);
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605F028 ((s32 (*)())FN(0x0605F028))
int f_0605F280(void);
int f_0605F4DC(void);

ORIG(0x0605F280) int f_0605F280(void)
{
  int iVar1;
  
  x002_flag_clear(0x15f);
  x002_cutscene_begin();
  x022_actors_face_each_other((*(volatile u32 *)0x06064820),0x42);
  x022_wait(5);
  f_0605F028(0x42,0x9aa);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605F4DC) int f_0605F4DC(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x9a0;
  x022_say(-1,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#undef f_060601D8
void f_060601D8(void);

ORIG(0x060601D8) void f_060601D8(void)
{
  int iVar1;
  
  (*(volatile u32 *)0x06023B04) = 0x997;
  x022_actor_set_speed(7,0x20000,0x10000);
  x022_actor_set_speed(0x43,0x20000,0x10000);
  x022_actor_set_anim(0x43,2);
  x022_actor_walk_to(0x43,0x3f00000,0x4f00000);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x4100000,0x4f00000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  x022_actor_set_anim(0x43,1);
  iVar1 = x022_camera_obj();
  *(undefined1 *)(iVar1 + 0x5d) = 0;
  x022_camera_set_speed(0x20000,0x10000);
  iVar1 = x022_actor_get(7);
  x022_camera_move((int)(short)((uint)*(undefined4 *)(iVar1 + 0xc) >> 0x10) << 0x10,
                   (int)(short)((uint)*(undefined4 *)(iVar1 + 0x10) >> 0x10) << 0x10,
                   ((short)((uint)*(undefined4 *)(iVar1 + 0x14) >> 0x10) + -0x30) * 0x10000,1);
  x022_camera_yaw_to(0,0x28);
  x022_wait(0x3c);
  x022_camera_rotate(0xa0000,0,100,0);
  x022_wait(0x50);
  x022_actor_turn_to(7,-0x8000);
  x022_actor_turn_to(0x43,-0x8000);
  x022_wait(10);
  x022_actor_turn_toward(0x3d,7);
  x022_wait(0x14);
  x022_say(0x3d,0x80);
  x022_wait(0x14);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_wait(0x14);
  x022_actor_boing(0x3d,2);
  x022_wait(0x14);
  x022_say(0x3d,0x80);
  x022_wait(0x14);
  x022_actor_boing(7,2);
  x022_wait(0x14);
  x022_actor_boing(0x3d,2);
  x022_wait(0x14);
  x022_say(0x3d,0x80);
  x022_wait(0x14);
  x022_actor_balloon(7,7);
  x022_wait(0x28);
  x022_actor_boing(0x3d,2);
  x022_wait(0x14);
  x022_say(0x3d,0x80);
  x022_wait(0x14);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_wait(0x14);
  x022_actor_boing(0x3d,1);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x3d,2);
  x022_wait(0x14);
  x022_say(0x3d,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x43,2);
  x022_wait(0x14);
  x022_actor_turn_toward(0x43,0x3d);
  x022_wait(0x14);
  x022_say(0x43,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x3d,2);
  x022_wait(0x14);
  x022_say(0x3d,0x80);
  x022_wait(0x14);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_wait(0x14);
  x022_actor_boing(0x43,2);
  x022_wait(0x14);
  x022_actor_turn_toward(7,0x43);
  x022_actor_turn_toward(0x43,7);
  x022_wait(0x14);
  x022_say(0x43,0x80);
  x022_wait(0x14);
  s1st_sound_cmd(0xf0);
  x022_wait(0x14);
  s1st_sound_cmd(0x47);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_wait(0x14);
  x022_actor_turn_to(7,0);
  x022_actor_turn_to(0x43,0);
  x022_wait(0x14);
  f_06061638(0x151,0x6063704);
  f_06061638(0x150,0x60636dc);
  f_060616B0(0x150);
  x022_wait(0x14);
  x022_actor_set_anim(0x43,2);
  x022_actor_walk_to(0x43,0x3f00000,0x5b00000);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x4100000,0x5b00000);
  x022_wait(0x50);
  x002_flag_set(0x100);
  (*(volatile u32 *)0x06023AF4) = 0x78;
  s1st_fade_white((*(volatile u32 *)0x06023AF0),0x78);
  s1st_fade_wait();
  return;
}

