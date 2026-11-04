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

