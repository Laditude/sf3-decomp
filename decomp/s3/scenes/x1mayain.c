/* X1MAYAIN.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605FF54 ((s32 (*)())0x0605FF54)
#define f_06060178 ((s32 (*)())0x06060178)
undefined4 f_0605E06C(void);
undefined4 f_0605E084(void);
undefined4 f_0605E09C(void);
undefined4 f_0605E0CC(void);
undefined4 f_0605E0E4(void);
undefined4 f_0605E114(void);
void f_0605E158(void);
void f_0605E2E0(void);
void f_0605E348(void);
undefined4 f_0605E558(void);
void f_0605E604(void);

ORIG(0x0605E06C) undefined4 f_0605E06C(void)
{
  undefined4 uVar1;
  
  uVar1 = f_06060178(0x98d);
  return uVar1;
}

ORIG(0x0605E084) undefined4 f_0605E084(void)
{
  undefined4 uVar1;
  
  uVar1 = f_06060178(0x98e);
  return uVar1;
}

ORIG(0x0605E09C) undefined4 f_0605E09C(void)
{
  undefined4 uVar1;
  
  uVar1 = f_06060178(0x98f);
  return uVar1;
}

ORIG(0x0605E0CC) undefined4 f_0605E0CC(void)
{
  undefined4 uVar1;
  
  uVar1 = f_06060178(0x98a);
  return uVar1;
}

ORIG(0x0605E0E4) undefined4 f_0605E0E4(void)
{
  undefined4 uVar1;
  
  uVar1 = f_06060178(0x98b);
  return uVar1;
}

ORIG(0x0605E114) undefined4 f_0605E114(void)
{
  undefined4 uVar1;
  
  uVar1 = f_0605FF54(1,0x44c,0xf94);
  return uVar1;
}

ORIG(0x0605E158) void f_0605E158(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x022_camera_yaw_to(0xffa60000,0x2d);
  x022_wait(0x2d);
  (*(volatile u32 *)0x06023B04) = 0x976;
  x022_actors_face_each_other(0x4a,7);
  x022_wait(5);
  x022_say(0x4a,0x80);
  x022_actor_set_speed(7,0x20000,0x10000);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0xb00000,0x6800000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  x022_actor_turn_to(7,0x4000);
  x022_wait(10);
  x022_actor_turn_to(0x4a,0x4000);
  x022_wait(10);
  x022_actor_boing(0x4a,3);
  x022_wait(10);
  x022_actor_set_anim(0x4a,4);
  x022_actor_wait_anim(0x4a);
  x022_actor_set_anim(0x4a,3);
  s1st_sound_cmd(0x222);
  iVar1 = x022_actor_get(0x51);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  iVar1 = x022_actor_get(0x51);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
  iVar1 = x022_actor_get(0x51);
  *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
  x022_actor_set_anim(0x51,0);
  x022_wait(6);
  x022_actor_set_anim(0x51,1);
  x022_wait(9);
  iVar1 = x022_actor_get(0x51);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  x022_wait(10);
  x022_actor_set_anim(0x4a,3);
  x022_actor_boing(0x4a,3);
  x022_wait(10);
  x002_flag_set(0xc90);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E2E0) void f_0605E2E0(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x977;
  x022_actor_turn_toward(7,0x4a);
  x022_wait(5);
  x022_say(0x4a,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E348) void f_0605E348(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0xc90);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x979;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x97a;
  }
  x022_actor_turn_toward(7,0x4c);
  x022_wait(5);
  x022_say(0x4c,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E558) undefined4 f_0605E558(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0xc90);
  if (iVar1 == 1) {
    x022_actor_set_anim(0x4a,3);
  }
  iVar1 = x022_actor_get(0x51);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x022_actor_get(0x51);
  *(undefined1 *)(iVar1 + 0x5d) = 0;
  iVar1 = x022_actor_get(0x51);
  *(dword *)(iVar1 + 0x10) = *(int *)(iVar1 + 0x10) - 0x140000;
  iVar1 = x022_actor_get(0x51);
  *(dword *)(iVar1 + 0x40) = 0x80000000;
  f_0605E604();
  if ((ushort)(*(short *)((*(volatile u32 *)0x0602A054) + 0x12) - 1U) < 2) {
    iVar1 = x022_actor_get(0x48);
    *(undefined1 *)(iVar1 + 0x61) = 4;
  }
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E604) void f_0605E604(void)
{
  if (1 < (ushort)(*(short *)((*(volatile u32 *)0x0602A054) + 0x12) - 1U)) {
    x022_actor_set_pos(0x48,0x10000000,0x10000000);
    x022_actor_set_pos(0x49,0x10000000,0x10000000);
    x022_actor_set_pos(0x4a,0x10000000,0x10000000);
    x022_actor_set_pos(0x4b,0x10000000,0x10000000);
    x022_actor_set_pos(0x4c,0x10000000,0x10000000);
    x022_actor_set_pos(0x4d,0x10000000,0x10000000);
    x022_actor_set_pos(0x4e,0x10000000,0x10000000);
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 3) {
    x022_actor_set_pos(0x4f,0x10000000,0x10000000);
    x022_actor_set_pos(0x50,0x10000000,0x10000000);
  }
  if ((*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 4) && (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 9)) {
    x022_actor_set_pos(0x45,0x10000000,0x10000000);
    x022_actor_set_pos(0x46,0x10000000,0x10000000);
    x022_actor_set_pos(0x47,0x10000000,0x10000000);
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 5) {
    x022_actor_set_pos(0x3d,0x10000000,0x10000000);
    x022_actor_set_pos(0x3e,0x10000000,0x10000000);
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 6) {
    x022_actor_set_pos(0x3f,0x10000000,0x10000000);
    x022_actor_set_pos(0x40,0x10000000,0x10000000);
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 8) {
    x022_actor_set_pos(0x41,0x10000000,0x10000000);
    x022_actor_set_pos(0x42,0x10000000,0x10000000);
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 7) {
    x022_actor_set_pos(0x43,0x10000000,0x10000000);
    x022_actor_set_pos(0x44,0x10000000,0x10000000);
  }
  return;
}

