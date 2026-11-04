/* X1BUBBLE.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_06060490 ((s32 (*)())0x06060490)
#define f_06060528 ((s32 (*)())0x06060528)
#define f_060605A0 ((s32 (*)())0x060605A0)
#define f_060621B4 ((s32 (*)())0x060621B4)
#define f_06062334 ((s32 (*)())0x06062334)
#define f_06062558 ((s32 (*)())0x06062558)
void f_0605E06C(void);
void f_0605E218(void);
void f_0605E3C4(void);
void f_0605E42C(void);
void f_0605E494(void);
void f_0605E51C(void);
void f_0605E55C(void);
void f_0605E9CC(void);
void f_0605EA7C(void);
void f_0605EAD0(void);
void f_0605EBCC(void);

ORIG(0x0605E06C) void f_0605E06C(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3d,7);
  (*(volatile u32 *)0x06023B04) = 0x966;
  x022_say(0x3d,0x80);
  iVar1 = x022_ask_yes_no(7,0);
  if (iVar1 == 1) {
    x022_say(0x3d,0x80);
  }
  else {
    x002_flag_set(0xc3d);
    (*(volatile u32 *)0x06023B04) = 0x968;
    x022_actor_boing(0x3d,2);
    x022_wait(10);
    x022_actor_turn_toward(0x3d,0x3e);
    x022_wait(10);
    x022_say(0x3d,0x80);
    x022_wait(10);
    x022_actor_turn_toward(0x3e,0x3d);
    x022_wait(10);
    x022_actor_boing(0x3e,2);
    x022_wait(10);
    x022_say(0x3e,0x80);
    x022_wait(10);
    x022_actor_set_anim(7,2);
    x022_actor_walk_to(7,0x2000000,0x900000);
    x022_actor_wait_move(7);
    x022_actor_set_anim(7,1);
    x022_actor_turn_to(7,0);
    x022_wait(10);
    x022_actor_boing(0x3d,1);
    x022_actor_boing(0x3e,1);
    x022_wait(10);
    x022_actor_turn_to(0x3d,-0x8000);
    x022_actor_turn_to(0x3e,-0x8000);
    x022_wait(10);
    iVar1 = x022_actor_get(0x3d);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
    x022_actor_walk_to(0x3d,0x1d00000,0xb00000);
    iVar1 = x022_actor_get(0x3e);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
    x022_actor_set_anim(0x3e,2);
    x022_actor_walk_to(0x3e,0x2300000,0xb00000);
    x022_actor_wait_move(0x3e);
    x022_actor_set_anim(0x3e,1);
    x022_wait(1);
    iVar1 = x022_actor_get(0x3e);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605E218) void f_0605E218(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3e,7);
  (*(volatile u32 *)0x06023B04) = 0x966;
  x022_say(0x3e,0x80);
  iVar1 = x022_ask_yes_no(7,0);
  if (iVar1 == 1) {
    x022_say(0x3e,0x80);
  }
  else {
    x002_flag_set(0xc3d);
    (*(volatile u32 *)0x06023B04) = 0x968;
    x022_actor_boing(0x3d,2);
    x022_wait(10);
    x022_actor_turn_toward(0x3d,0x3e);
    x022_wait(10);
    x022_say(0x3d,0x80);
    x022_wait(10);
    x022_actor_turn_toward(0x3e,0x3d);
    x022_wait(10);
    x022_actor_boing(0x3e,2);
    x022_wait(10);
    x022_say(0x3e,0x80);
    x022_wait(10);
    x022_actor_set_anim(7,2);
    x022_actor_walk_to(7,0x2000000,0x900000);
    x022_actor_wait_move(7);
    x022_actor_set_anim(7,1);
    x022_actor_turn_to(7,0);
    x022_wait(10);
    x022_actor_boing(0x3d,1);
    x022_actor_boing(0x3e,1);
    x022_wait(10);
    x022_actor_turn_to(0x3d,-0x8000);
    x022_actor_turn_to(0x3e,-0x8000);
    x022_wait(10);
    iVar1 = x022_actor_get(0x3d);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
    x022_actor_walk_to(0x3d,0x1d00000,0xb00000);
    iVar1 = x022_actor_get(0x3e);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
    x022_actor_set_anim(0x3e,2);
    x022_actor_walk_to(0x3e,0x2300000,0xb00000);
    x022_actor_wait_move(0x3e);
    x022_actor_set_anim(0x3e,1);
    x022_wait(1);
    iVar1 = x022_actor_get(0x3e);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605E3C4) void f_0605E3C4(void)
{
  x002_flag_set(0x137);
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x990;
  x022_actors_face_each_other(0x41,7);
  x022_wait(5);
  x022_say(0x41,0x80);
  x002_flag_set(0xc30);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E42C) void f_0605E42C(void)
{
  x002_flag_set(0x137);
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x993;
  x022_actors_face_each_other(0x43,7);
  x022_wait(5);
  x022_say(0x43,0x80);
  x002_flag_set(0xc30);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E494) void f_0605E494(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  f_06062558(0x995);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E51C) void f_0605E51C(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  f_060621B4(1,0xffffffff);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E55C) void f_0605E55C(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  f_06062334(2,800,0xf91);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E9CC) void f_0605E9CC(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0xc3d);
  if (iVar1 != 0) {
    iVar1 = x002_flag_test(0x201);
    if (iVar1 == 0) {
      x002_flag_set(0x138);
      x002_flag_set(0x137);
      x002_cutscene_begin();
      f_06060528(0x212,0x606269c);
      f_06060528(0x213,0x60626c0);
      f_060605A0(0x212);
      iVar1 = f_06060490(0x212);
      *(undefined1 *)(iVar1 + 0x5c) = 0;
      iVar1 = f_06060490(0x213);
      *(undefined1 *)(iVar1 + 0x5c) = 0;
      x002_flag_set(0x201);
      x002_cutscene_end();
    }
  }
  return;
}

ORIG(0x0605EA7C) void f_0605EA7C(void)
{
  int iVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  int iVar4;
  
  iVar4 = 0;
  puVar3 = (undefined4 *)0x6063bb0;
  do {
    puVar2 = (undefined4 *)(iVar4 * 4 + 0x60628c0);
    iVar1 = f_06060490(*puVar2);
    *puVar3 = *(undefined4 *)(iVar1 + 0xc);
    iVar1 = f_06060490(*puVar2);
    puVar3[1] = *(undefined4 *)(iVar1 + 0x10);
    iVar1 = f_06060490(*puVar2);
    iVar4 = iVar4 + 1;
    puVar3[2] = *(undefined4 *)(iVar1 + 0x14);
    puVar3 = puVar3 + 3;
  } while (iVar4 < 2);
  return;
}

ORIG(0x0605EAD0) void f_0605EAD0(void)
{
  int iVar1;
  undefined4 *puVar2;
  int iVar3;
  int iVar4;
  
  iVar4 = 0;
  iVar3 = 0;
  do {
    puVar2 = (undefined4 *)(iVar3 * 4 + 0x60628c0);
    iVar1 = f_06060490(*puVar2);
    *(undefined4 *)(iVar1 + 0xc) = *(undefined4 *)(iVar4 + 0x6063bb0);
    iVar1 = f_06060490(*puVar2);
    *(undefined4 *)(iVar1 + 0x10) = *(undefined4 *)(&(*(volatile u8 *)0x06063BB4) + iVar4);
    iVar1 = f_06060490(*puVar2);
    *(undefined4 *)(iVar1 + 0x14) = *(undefined4 *)(&(*(volatile u8 *)0x06063BB8) + iVar4);
    iVar1 = f_06060490(*puVar2);
    *(dword *)(iVar1 + 0x1c) = 0x10000;
    iVar1 = f_06060490(*puVar2);
    *(undefined1 *)(iVar1 + 0x5c) = 3;
    iVar4 = iVar4 + 0xc;
    x002_flag_clear(*(int *)(iVar3 * 4 + 0x60628c8));
    iVar3 = iVar3 + 1;
  } while (iVar3 < 2);
  return;
}

ORIG(0x0605EBCC) void f_0605EBCC(void)
{
  int iVar1;
  undefined4 uVar2;
  
  (*(volatile u32 *)0x06023B04) = 0x971;
  x022_camera_yaw_to(0x70000000,0x50);
  x022_wait(0x5a);
  x022_camera_set_speed(0x60000,0x30000);
  x022_camera_follow(0x33,1);
  iVar1 = (*(volatile u32 *)0x0603CA80);
  *(word *)((*(volatile u32 *)0x0603CA80) + 0x14) = 0x888;
  *(word *)(iVar1 + 2) = 0x9000;
  x022_actor_set_speed(7,0x60000,0x30000);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x3300000,0x1500000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  x022_actor_turn_toward(7,0x33);
  x022_camera_wait();
  x022_wait(10);
  x022_actor_boing(0x33,3);
  x022_wait(0x14);
  x022_say(0x33,0x80);
  x022_wait(10);
  x022_camera_move(0x3300000,-1,0x1700000,1);
  x022_camera_wait();
  iVar1 = x022_actor_get(7);
  uVar2 = *(undefined4 *)(iVar1 + 0x14);
  iVar1 = x022_actor_get(7);
  x022_actor_set_pos(0x45,(int)(short)((uint)*(undefined4 *)(iVar1 + 0xc) >> 0x10) << 0x10,
                     (int)(short)((uint)uVar2 >> 0x10) << 0x10);
  iVar1 = x022_actor_get(7);
  uVar2 = *(undefined4 *)(iVar1 + 0x14);
  iVar1 = x022_actor_get(7);
  x022_actor_set_pos(0x1f,(int)(short)((uint)*(undefined4 *)(iVar1 + 0xc) >> 0x10) << 0x10,
                     (int)(short)((uint)uVar2 >> 0x10) << 0x10);
  x022_actor_walk_to(0x45,0x3500000,0x1500000);
  x022_actor_walk_to(0x1f,0x3100000,0x1500000);
  x022_actor_wait_move(0x1f);
  x022_actor_turn_to(0x45,0);
  x022_actor_turn_toward(7,0x1f);
  x022_actor_turn_toward(0x1f,7);
  x022_wait(10);
  x022_actor_turn_to(7,0);
  x022_actor_turn_to(0x1f,0);
  x022_wait(10);
  x022_say(7,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x33,4);
  x022_actor_wait_anim(0x33);
  x022_wait(10);
  x022_say(0x33,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x1f,4);
  x022_actor_wait_anim(0x1f);
  x022_wait(10);
  x022_say(0x1f,0x80);
  x022_wait(10);
  x022_actor_boing(0x44,2);
  x022_wait(10);
  x022_say(0x44,0x80);
  x022_wait(10);
  x022_actor_boing(0x33,2);
  x022_wait(10);
  x022_actor_turn_toward(0x33,0x44);
  x022_wait(10);
  x022_say(0x33,0x80);
  x022_wait(10);
  x022_actor_turn_toward(7,0x1f);
  x022_actor_turn_toward(0x1f,7);
  x022_wait(10);
  x022_actor_turn_to(7,0);
  x022_actor_turn_to(0x1f,0);
  x022_wait(10);
  x022_actor_balloon(7,8);
  x022_actor_balloon(0x1f,8);
  x022_wait(0x14);
  x022_actor_boing(0x45,2);
  x022_wait(10);
  x022_say(0x45,0x80);
  x022_wait(10);
  x022_actor_boing(0x44,2);
  x022_wait(10);
  x022_actor_boing(0x33,2);
  x022_wait(10);
  x022_actor_turn_to(0x33,-0x8000);
  x022_wait(10);
  x022_say(0x33,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x33,3);
  x022_actor_wait_anim(0x33);
  x022_wait(10);
  x022_say(0x33,0x80);
  x022_wait(10);
  x022_actor_turn_to(0x33,0);
  x022_wait(10);
  x022_actor_set_anim(0x33,4);
  x022_actor_wait_anim(0x33);
  x022_wait(10);
  x022_say(0x33,0x80);
  x022_wait(10);
  x022_actor_boing(0x44,2);
  x022_wait(10);
  x022_say(0x44,0x80);
  x022_wait(10);
  x022_actor_boing(7,2);
  x022_actor_boing(0x1f,2);
  x022_wait(10);
  x022_actor_boing(0x33,2);
  x022_wait(10);
  x022_actor_set_anim(0x33,4);
  x022_actor_wait_anim(0x33);
  x022_wait(10);
  x022_say(0x33,0x80);
  x022_wait(10);
  x022_actor_turn_toward(7,0x1f);
  x022_actor_turn_toward(0x1f,7);
  x022_wait(10);
  x022_actor_turn_to(0x33,-0x8000);
  x022_wait(10);
  x022_say(0x33,0x80);
  x022_wait(10);
  x022_actor_turn_to(7,0);
  x022_actor_turn_to(0x1f,0);
  x022_actor_boing(0x45,2);
  x022_wait(10);
  x022_say(0x45,0x80);
  x022_wait(10);
  x022_actor_boing(0x44,2);
  x022_wait(10);
  x022_say(0x44,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x45,0x1f);
  x022_wait(10);
  x022_say(0x45,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x1f,0x45);
  x022_wait(10);
  x022_actor_set_anim(0x1f,3);
  x022_actor_wait_anim(0x1f);
  x022_wait(10);
  x022_say(0x1f,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x1f,7);
  x022_wait(10);
  x022_say_keep(0x1f,0x80);
  x022_wait(10);
  iVar1 = x022_ask_yes_no(7,0);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x983;
    x022_actor_set_anim(0x1f,3);
    x022_actor_wait_anim(0x1f);
    x022_wait(10);
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x984;
  }
  x022_say(0x1f,0x80);
  (*(volatile u32 *)0x06023B04) = 0x985;
  x022_actor_boing(0x45,2);
  x022_wait(10);
  x022_actor_set_anim(0x45,4);
  x022_actor_wait_anim(0x45);
  x022_wait(10);
  x022_say(0x45,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x1f,3);
  x022_actor_wait_anim(0x1f);
  x022_wait(10);
  x022_actor_set_anim(0x45,3);
  x022_actor_wait_anim(0x45);
  x022_wait(10);
  x022_say(0x45,0x80);
  x022_wait(10);
  x022_actor_turn_toward(7,0x1f);
  x022_actor_turn_toward(0x1f,7);
  x022_wait(10);
  x022_actor_set_anim(0x1f,3);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_wait(10);
  x022_actor_turn_toward(0x33,0x44);
  x022_actor_turn_toward(0x44,0x33);
  x022_wait(10);
  x022_actor_turn_toward(0x33,7);
  x022_wait(10);
  x022_actor_boing(0x33,2);
  x022_wait(10);
  x022_say(0x33,0x80);
  x022_wait(10);
  x022_actor_boing(7,2);
  x022_actor_boing(0x1f,2);
  x022_actor_boing(0x45,2);
  x022_wait(10);
  x022_actor_turn_to(7,0x33);
  x022_actor_turn_to(0x1f,0x33);
  x022_actor_turn_to(0x45,0x33);
  x022_wait(10);
  x022_actor_balloon(0x33,10);
  x022_wait(0x14);
  x022_say(0x33,0x80);
  x022_wait(10);
  x022_actor_turn_toward(7,0x1f);
  x022_actor_turn_toward(0x1f,7);
  x022_wait(10);
  x022_actor_turn_to(7,0x33);
  x022_actor_turn_to(0x1f,0x33);
  x022_wait(10);
  x022_actor_set_anim(0x1f,3);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_wait(10);
  x022_join_force(0x33,1);
  x022_wait(10);
  x022_actor_boing(0x44,2);
  x022_say(0x44,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x33,0x44);
  x022_wait(10);
  x022_say(0x33,0x80);
  x022_wait(10);
  x022_actor_boing(0x44,2);
  x022_wait(10);
  x022_actor_balloon(0x44,8);
  x022_wait(0x1e);
  x022_actor_turn_to(0x33,-0x8000);
  x022_actor_set_anim(0x33,3);
  x022_actor_set_anim(0x45,3);
  x022_actor_set_anim(0x1f,3);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_wait(10);
  iVar1 = x022_actor_get(7);
  uVar2 = *(undefined4 *)(iVar1 + 0x14);
  iVar1 = x022_actor_get(7);
  x022_actor_walk_to(0x45,(int)(short)((uint)*(undefined4 *)(iVar1 + 0xc) >> 0x10) << 0x10,
                     (int)(short)((uint)uVar2 >> 0x10) << 0x10);
  iVar1 = x022_actor_get(7);
  uVar2 = *(undefined4 *)(iVar1 + 0x14);
  iVar1 = x022_actor_get(7);
  x022_actor_walk_to(0x1f,(int)(short)((uint)*(undefined4 *)(iVar1 + 0xc) >> 0x10) << 0x10,
                     (int)(short)((uint)uVar2 >> 0x10) << 0x10);
  x022_actor_wait_move(0x1f);
  x022_actor_set_pos(0x1f,0x10000000,0x10000000);
  x022_actor_set_pos(0x45,0x10000000,0x10000000);
  x022_actor_set_speed(0x33,0x40000,0x20000);
  iVar1 = x022_actor_get(7);
  uVar2 = *(undefined4 *)(iVar1 + 0x14);
  iVar1 = x022_actor_get(7);
  x022_actor_walk_to(0x33,(int)(short)((uint)*(undefined4 *)(iVar1 + 0xc) >> 0x10) << 0x10,
                     ((short)((uint)uVar2 >> 0x10) + 0x30) * 0x10000);
  x022_actor_wait_move(0x33);
  x022_actor_turn_toward(0x33,0x44);
  x022_wait(0x14);
  x022_actor_set_anim(0x33,3);
  x022_actor_wait_anim(0x33);
  x022_wait(0x14);
  x022_wait(10);
  iVar1 = x022_actor_get(7);
  uVar2 = *(undefined4 *)(iVar1 + 0x14);
  iVar1 = x022_actor_get(7);
  x022_actor_walk_to(0x33,(int)(short)((uint)*(undefined4 *)(iVar1 + 0xc) >> 0x10) << 0x10,
                     (int)(short)((uint)uVar2 >> 0x10) << 0x10);
  x022_actor_wait_move(0x33);
  x022_actor_set_pos(0x33,0x10000000,0x10000000);
  x002_flag_set(0xc3c);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605F6F4 ((s32 (*)())0x0605F6F4)
void f_0605E5A4(void);

ORIG(0x0605E5A4) void f_0605E5A4(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  s1st_sound_cmd(0x20c);
  (*(volatile u32 *)0x06023AF4) = 0xf;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xf);
  s1st_fade_wait();
  s1st_task_remove(0x605f69c);
  f_0605F6F4(4);
  x022_actor_set_pos(7,0x2f00000,0x2800000);
  x022_actor_turn_to(7,0x4000);
  f_0605EAD0();
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_follow(7,0);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0xb000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605E6AC(void);

ORIG(0x0605E6AC) void f_0605E6AC(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  s1st_sound_cmd(0x20c);
  (*(volatile u32 *)0x06023AF4) = 0xf;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xf);
  s1st_fade_wait();
  s1st_task_remove(0x605f69c);
  f_0605F6F4(1);
  x022_actor_set_pos(7,0x2f00000,0x4400000);
  x022_actor_turn_to(7,0x4000);
  f_0605EAD0();
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_follow(7,0);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0xb000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605E7B4(void);

ORIG(0x0605E7B4) void f_0605E7B4(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  s1st_sound_cmd(0x20c);
  (*(volatile u32 *)0x06023AF4) = 0xf;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xf);
  s1st_fade_wait();
  s1st_task_remove(0x605f69c);
  f_0605F6F4(5);
  x022_actor_set_pos(7,0x1b00000,0x400000);
  x022_actor_turn_to(7,0x4000);
  f_0605EAD0();
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_follow(7,0);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0xb000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605E8BC(void);

ORIG(0x0605E8BC) void f_0605E8BC(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  s1st_sound_cmd(0x20c);
  (*(volatile u32 *)0x06023AF4) = 0xf;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xf);
  s1st_fade_wait();
  s1st_task_remove(0x605f69c);
  f_0605F6F4(1);
  x022_actor_set_pos(7,0x1100000,0x4400000);
  x022_actor_turn_to(7,-0x4000);
  x022_wait(6);
  f_0605EAD0();
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_follow(7,0);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x5000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_0CE84 ((s32 (*)())0x0600CE84)
#define f_0605F4D4 ((s32 (*)())0x0605F4D4)
void f_0605F32C(undefined1 param_1);

ORIG(0x0605F32C) void f_0605F32C(undefined1 param_1)
{
  u32 pipe_frame[10];   /* the stack locals at Ghidra's offsets */
  short sVar1;
  undefined1 *puVar2;
  char cVar3;
  char *pcVar4;
  undefined4 uVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  uint uVar9;
  
  iVar7 = 0;
  puVar2 = (undefined1 *)0x6063b14;
  do {
    *puVar2 = 0;
    iVar7 = iVar7 + 1;
    puVar2 = puVar2 + 1;
  } while (iVar7 < 0x10);
  switch(param_1) {
  case 1:
  case 2:
  case 3:
    (*(volatile u8 *)0x06063B18) = 1;
    (*(volatile u8 *)0x06063B19) = 1;
    (*(volatile u8 *)0x06063B1A) = 1;
    (*(volatile u8 *)0x06063B1B) = 1;
    uVar5 = 1;
    break;
  case 4:
    (*(volatile u8 *)0x06063B1C) = 1;
    (*(volatile u8 *)0x06063B1D) = 1;
    (*(volatile u8 *)0x06063B1E) = 1;
    (*(volatile u8 *)0x06063B1F) = 1;
    uVar5 = 4;
    break;
  case 5:
    (*(volatile u8 *)0x06063B20) = 1;
    (*(volatile u8 *)0x06063B21) = 1;
    (*(volatile u8 *)0x06063B22) = 1;
    (*(volatile u8 *)0x06063B23) = 1;
    uVar5 = 5;
    break;
  default:
    goto switchD_0605f35c_default;
  }
  f_0605F4D4(uVar5);
switchD_0605f35c_default:
  (*(volatile u16 *)0x06063B10) = 4;
  (*(volatile u16 *)0x06063B0C) = 4;
  (*(volatile u16 *)0x06063B12) = -1;
  (*(volatile u16 *)0x06063B0E) = -1;
  iVar7 = 0;
  do {
    iVar6 = 0;
    do {
      iVar8 = iVar7 * 4 + iVar6;
      uVar9 = iVar8 + 0xcU & 0xf;
      if (*(char *)(iVar8 + 0x6063b14) == '\0') {
        cVar3 = -4;
      }
      else {
        if (iVar6 < (*(volatile u16 *)0x06063B0C)) {
          (*(volatile u16 *)0x06063B0C) = (short)iVar6;
        }
        if ((short)(*(volatile u16 *)0x06063B0E) < iVar6) {
          (*(volatile u16 *)0x06063B0E) = (short)iVar6;
        }
        if (iVar7 < (*(volatile u16 *)0x06063B10)) {
          (*(volatile u16 *)0x06063B10) = (short)iVar7;
        }
        if ((short)(*(volatile u16 *)0x06063B12) < iVar7) {
          (*(volatile u16 *)0x06063B12) = (short)iVar7;
        }
        cVar3 = (char)uVar9 * '\x04' + -0x40;
      }
      iVar6 = iVar6 + 1;
      ((char *)((u8 *)pipe_frame + 0x0))[uVar9] = cVar3;
    } while (iVar6 < 4);
    iVar7 = iVar7 + 1;
    iVar6 = 0;
  } while (iVar7 < 4);
  pcVar4 = (char *)0x6063b14;
  do {
    *pcVar4 = ((char *)((u8 *)pipe_frame + 0x0))[iVar6];
    iVar6 = iVar6 + 1;
    pcVar4 = pcVar4 + 1;
  } while (iVar6 < 0x10);
  if ((*(volatile u16 *)0x06063B0C) == 4) {
    (*(volatile u16 *)0x06063B10) = 0;
    (*(volatile u16 *)0x06063B0C) = 0;
    (*(volatile u16 *)0x06063B12) = 0x800;
    (*(volatile u16 *)0x06063B0E) = 0x800;
  }
  else {
    (*(volatile u16 *)0x06063B0C) = (*(volatile u16 *)0x06063B0C) * 0x200;
    (*(volatile u16 *)0x06063B0E) = ((*(volatile u16 *)0x06063B0E) + 1) * 0x200;
    sVar1 = 3 - (*(volatile u16 *)0x06063B12);
    (*(volatile u16 *)0x06063B12) = (4 - (*(volatile u16 *)0x06063B10)) * 0x200;
    (*(volatile u16 *)0x06063B10) = sVar1 * 0x200;
    s1st_0CE84(0x6063b14);
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#undef f_0605F4D4
void f_0605F4D4(char param_1);

ORIG(0x0605F4D4) void f_0605F4D4(char param_1)
{
  int iVar1;
  undefined1 uVar2;
  int iVar3;
  
  iVar3 = (int)param_1;
  x002_cutscene_begin();
  if (((iVar3 - 1U & 0xff) < 2) || (iVar3 == 3)) {
    iVar1 = x022_actor_get(0x3f);
    uVar2 = 1;
  }
  else {
    iVar1 = x022_actor_get(0x3f);
    uVar2 = 0;
  }
  *(undefined1 *)(iVar1 + 0x5c) = uVar2;
  iVar1 = x022_actor_get(0x41);
  *(undefined1 *)(iVar1 + 0x5c) = uVar2;
  iVar1 = x022_actor_get(0x42);
  *(undefined1 *)(iVar1 + 0x5c) = uVar2;
  iVar1 = x022_actor_get(0x43);
  *(undefined1 *)(iVar1 + 0x5c) = uVar2;
  if (iVar3 == 4) {
    iVar1 = x022_actor_get(0x40);
  }
  else {
    iVar1 = x022_actor_get(0x40);
  }
  *(u8 *)(iVar1 + 0x5c) = (iVar3 == 4);
  if (iVar3 == 5) {
    iVar3 = x022_actor_get(0x3d);
    *(undefined1 *)(iVar3 + 0x5c) = 1;
    iVar3 = x022_actor_get(0x3e);
    *(undefined1 *)(iVar3 + 0x5c) = 1;
    iVar3 = x022_actor_get(0x44);
    *(undefined1 *)(iVar3 + 0x5c) = 1;
    iVar3 = x002_flag_test(0xc3d);
    if (iVar3 == 0) {
      x022_actor_set_pos(0x3d,0x1f00000,0xb00000);
      x022_actor_set_pos(0x3e,0x2100000,0xb00000);
    }
    iVar3 = x002_flag_test(0xc3c);
    if (iVar3 == 0) {
      iVar3 = x002_flag_test(0x280);
      if (iVar3 == 0) {
        x022_load_char_sprites(0x60628b8,0x26ee0c);
        s1st_load_wait();
        x022_actors_add(0x6062858);
        x002_flag_set(0x280);
        x022_actor_set_pos(0x45,0x10000000,0x10000000);
        x022_actor_set_pos(0x1f,0x10000000,0x10000000);
        goto LAB_0605f644;
      }
    }
    iVar3 = x002_flag_test(0x280);
    if (iVar3 != 1) goto LAB_0605f644;
    iVar3 = x022_actor_get(0x45);
    uVar2 = 1;
  }
  else {
    iVar3 = x022_actor_get(0x3d);
    uVar2 = 0;
    *(undefined1 *)(iVar3 + 0x5c) = 0;
    iVar3 = x022_actor_get(0x3e);
    *(undefined1 *)(iVar3 + 0x5c) = 0;
    iVar3 = x022_actor_get(0x44);
    *(undefined1 *)(iVar3 + 0x5c) = 0;
    iVar3 = x002_flag_test(0x280);
    if (iVar3 != 1) goto LAB_0605f644;
    iVar3 = x022_actor_get(0x45);
  }
  *(undefined1 *)(iVar3 + 0x5c) = uVar2;
  iVar3 = x022_actor_get(0x33);
  *(undefined1 *)(iVar3 + 0x5c) = uVar2;
  iVar3 = x022_actor_get(0x1f);
  *(undefined1 *)(iVar3 + 0x5c) = uVar2;
LAB_0605f644:
  x002_cutscene_end();
  __asm__ volatile ("");
  return;
}

