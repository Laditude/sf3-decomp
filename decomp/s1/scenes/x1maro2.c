/* X1MARO2.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_0CE84 ((s32 (*)())FN1ST(0x0600CE84))
#define f_0605EF64 ((s32 (*)())FN(0x0605EF64))
#define f_0605FBE0 ((s32 (*)())FN(0x0605FBE0))
#define f_0605FC58 ((s32 (*)())FN(0x0605FC58))
#define f_06060250 ((s32 (*)())FN(0x06060250))
#define f_060604E0 ((s32 (*)())FN(0x060604E0))
int f_0605E0BC(void);
int f_0605E0EC(void);
int f_0605E118(void);
undefined4 f_0605E144(void);
void f_0605E210(void);
void f_0605E31C(void);
void f_0605E3CC(void);
void f_0605E438(void);
void f_0605EFD0(void);
undefined4 f_0605F030(void);

ORIG(0x0605E0BC) int f_0605E0BC(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_06060250(2,3000,0x7ae);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E0EC) int f_0605E0EC(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_060604E0(0x9f7);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E118) int f_0605E118(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_060604E0(0x9f7);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E144) undefined4 f_0605E144(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x022_actor_get(0x43);
  *(byte *)(iVar1 + 0x61) = *(byte *)(iVar1 + 0x61) | 4;
  iVar1 = x002_flag_test(0x52f);
  if ((iVar1 == 1) && (iVar1 = x002_flag_test(0x560), iVar1 == 0)) {
    x022_cutscene_start(0x60606b4);
    x022_set_talk(0x606096c);
    x022_actor_set_pos(1,0x10000000,0x10000000);
    x022_actor_set_pos(0x40,0x10000000,0x10000000);
    x022_actor_set_pos(0x12,0x10000000,0x10000000);
  }
  else {
    iVar1 = x002_flag_test(0x52f);
    if ((iVar1 == 1) && (iVar1 = x002_flag_test(0x560), iVar1 == 1)) {
      x022_cutscene_start(0x60607d4);
      x022_set_talk(0x6060a20);
    }
  }
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E210) void f_0605E210(void)
{
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 0) {
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 1) {
      x022_actor_set_pos(0x3d,0x10000000,0x10000000);
      x022_actor_set_pos(0x3e,0x10000000,0x10000000);
    }
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 2) {
      x022_actor_set_pos(0x3f,0x10000000,0x10000000);
      x022_actor_set_pos(0x40,0x10000000,0x10000000);
    }
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 3) {
      x022_actor_set_pos(0x41,0x10000000,0x10000000);
      x022_actor_set_pos(0x42,0x10000000,0x10000000);
    }
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 4) {
      x022_actor_set_pos(0x43,0x10000000,0x10000000);
      x022_actor_set_pos(0x44,0x10000000,0x10000000);
    }
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 5) {
      x022_actor_set_pos(0x45,0x10000000,0x10000000);
    }
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 6) {
      x022_actor_set_pos(0x46,0x10000000,0x10000000);
    }
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 7) {
      x022_actor_set_pos(0x47,0x10000000,0x10000000);
      x022_actor_set_pos(0x48,0x10000000,0x10000000);
      x022_actor_set_pos(0x49,0x10000000,0x10000000);
      x022_actor_set_pos(0x4a,0x10000000,0x10000000);
      x022_actor_set_pos(0x4b,0x10000000,0x10000000);
      x022_actor_set_pos(0x4c,0x10000000,0x10000000);
      x022_actor_set_pos(0x4d,0x10000000,0x10000000);
    }
  }
  return;
}

ORIG(0x0605E31C) void f_0605E31C(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x201);
  if (iVar1 == 0) {
    x002_cutscene_begin();
    f_0605FBE0(0x94,0x6060530);
    f_0605FBE0(0x95,0x606050c);
    s1st_sound_cmd(0x234);
    f_0605FC58(0x94);
    f_0605FC58(0x95);
    x002_flag_set(0x201);
    iVar1 = x002_flag_test(0x52f);
    if (iVar1 == 1) {
      iVar1 = x002_flag_test(0x560);
      if (iVar1 == 0) {
        f_0605E438();
        x002_flag_set(0x560);
      }
    }
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E3CC) void f_0605E3CC(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x203);
  if (iVar1 == 0) {
    x002_cutscene_begin();
    f_0605FBE0(0x93,0x6060530);
    s1st_sound_cmd(0x234);
    f_0605FC58(0x93);
    x002_flag_set(0x203);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E438) void f_0605E438(void)
{
  (*(volatile u32 *)0x06023B04) = 0x9c1;
  x022_camera_move(0x3070000,-1,0x69a0000,1);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x7000;
  x022_camera_wait();
  x022_actor_set_speed(0,0x60000,0x30000);
  x022_actor_set_speed(1,0x60000,0x30000);
  x022_actor_set_speed(0x40,0x60000,0x30000);
  x022_actor_set_speed(0x13,0x60000,0x30000);
  x022_actor_set_speed(0x12,0x60000,0x30000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x3010000,0x6bc0000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x022_actor_set_pos(1,0x3010000,0x6bc0000);
  x022_actor_set_pos(0x40,0x3010000,0x6bc0000);
  x022_actor_set_pos(0x12,0x3010000,0x6bc0000);
  x022_actor_walk_to(1,0x2e70000,0x6a20000);
  x022_actor_set_anim(0x40,2);
  x022_actor_walk_to(0x40,0x3180000,0x6a00000);
  x022_actor_set_anim(0x12,2);
  x022_actor_walk_to(0x12,0x3380000,0x6a00000);
  x022_actor_wait_move(0x12);
  x022_actor_set_anim(0x12,1);
  x022_actor_turn_to(0,0);
  x022_actor_turn_to(1,0);
  x022_actor_turn_to(0x40,0);
  x022_actor_turn_to(0x12,0);
  x022_wait(10);
  x022_actor_boing(0,1);
  x022_actor_boing(1,1);
  x022_actor_boing(0x40,1);
  x022_actor_boing(0x12,1);
  x022_wait(10);
  x022_actor_boing(0x3d,1);
  x022_actor_boing(0x13,1);
  x022_wait(10);
  x022_actor_boing(0x3e,2);
  x022_wait(10);
  x022_actor_turn_toward(0x3e,0);
  x022_wait(10);
  x022_say(0x3e,0x80);
  x022_wait(10);
  x022_say(1,0x80);
  x022_wait(10);
  x022_actor_boing(0x3e,2);
  x022_wait(10);
  x022_actor_turn_toward(0x3e,1);
  x022_wait(10);
  x022_say(0x3e,0x80);
  x022_wait(10);
  x022_actor_set_anim(0,3);
  x022_actor_wait_anim(0);
  x022_say(0,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x3e,0);
  x022_wait(10);
  x022_actor_boing(0x3e,1);
  x022_wait(10);
  x022_say(0x3e,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x3e,0x3d);
  x022_actor_turn_toward(0x3d,0x3e);
  x022_wait(10);
  x022_actor_turn_to(0x3e,-0x8000);
  x022_actor_turn_to(0x3d,-0x8000);
  x022_wait(10);
  x022_say(0x3e,0x80);
  x022_wait(10);
  x022_actor_run_script(0x3e,0x6060b54);
  x022_actor_turn_toward(0,1);
  x022_actor_turn_toward(1,0);
  x022_actor_turn_toward(0x40,0x12);
  x022_actor_turn_toward(0x12,0x40);
  x022_wait(0x14);
  x022_actor_boing(10,1);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_turn_to(0,0);
  x022_actor_turn_to(1,0);
  x022_actor_turn_to(0x40,0);
  x022_actor_turn_to(0x12,0);
  x022_wait(10);
  x022_actor_boing(0x3d,1);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x3e,0x3d);
  x022_actor_turn_toward(0x3d,0x3e);
  x022_wait(10);
  x022_actor_boing(0x3e,1);
  x022_wait(10);
  x022_actor_boing(0x3e,1);
  x022_wait(10);
  x022_actor_boing(0x3d,1);
  x022_wait(10);
  x022_actor_turn_to(0x3e,-0x8000);
  x022_actor_turn_to(0x3d,-0x8000);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_boing(0,1);
  x022_actor_boing(1,1);
  x022_actor_boing(0x40,1);
  x022_wait(10);
  x022_actor_boing(0x12,1);
  x022_wait(10);
  x022_say(0x40,0x80);
  x022_wait(10);
  x022_actor_boing(0,2);
  x022_actor_boing(1,2);
  x022_actor_boing(0x12,2);
  x022_wait(10);
  x022_actor_turn_toward(0,0x40);
  x022_actor_turn_toward(1,0x40);
  x022_actor_turn_toward(0x12,0x40);
  x022_wait(10);
  x022_actor_boing(0x40,1);
  x022_wait(10);
  x022_say(0x40,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x3d,0x40);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_boing(0x3d,1);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_boing(0x3d,1);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0,1);
  x022_actor_turn_toward(1,0);
  x022_actor_turn_toward(0x3e,0x13);
  x022_actor_turn_toward(0x13,0x3e);
  x022_wait(10);
  x022_actor_boing(0x3f,3);
  x022_wait(10);
  x022_actor_turn_toward(0x3f,0x3d);
  x022_wait(10);
  x022_say(0x3f,0x80);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_actor_turn_toward(0,0x3d);
  x022_actor_turn_toward(1,0x3d);
  x022_actor_turn_toward(0x40,0x3d);
  x022_actor_turn_toward(0x12,0x3d);
  x022_actor_turn_toward(0x3e,0x3d);
  x022_actor_turn_toward(0x13,0x3d);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_boing(0x3e,1);
  x022_wait(10);
  x022_actor_turn_toward(0x3e,0x3d);
  x022_wait(10);
  x022_actor_boing(0x40,1);
  x022_wait(10);
  x022_say(0x40,0x80);
  x022_wait(10);
  x022_actor_boing(0,2);
  x022_actor_boing(1,2);
  x022_actor_boing(0x12,2);
  x022_actor_boing(0x3d,2);
  x022_actor_boing(0x3e,2);
  x022_actor_boing(0x13,2);
  x022_actor_boing(0x3f,2);
  x022_wait(10);
  x022_actor_boing(0x40,1);
  x022_wait(10);
  x022_say(0x40,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0,1);
  x022_actor_turn_toward(1,0);
  x022_wait(10);
  x022_actor_turn_toward(0x3e,0x3d);
  x022_actor_turn_toward(0x3d,0x3e);
  x022_wait(10);
  x022_actor_turn_toward(0,0x40);
  x022_actor_turn_toward(1,0x40);
  x022_actor_turn_toward(0x3e,0x40);
  x022_actor_turn_toward(0x3d,0x40);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  x022_say(0x40,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x12,0x40);
  x022_actor_turn_toward(0x13,0x40);
  x022_actor_turn_toward(0x3f,0x40);
  x022_wait(10);
  x022_actor_boing(0,2);
  x022_actor_boing(1,2);
  x022_actor_boing(0x12,2);
  x022_actor_boing(0x13,2);
  x022_actor_boing(0x3e,2);
  x022_actor_boing(0x3d,2);
  x022_actor_boing(0x3f,2);
  x022_wait(10);
  x022_actor_boing(1,1);
  x022_wait(10);
  x022_say(1,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x40,1);
  x022_wait(10);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  x022_actor_boing(0,1);
  x022_wait(10);
  x022_say(0,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x40,0);
  x022_wait(10);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  x022_say(0x40,0x80);
  x022_wait(10);
  x022_actor_boing(0,1);
  x022_actor_boing(1,1);
  x022_wait(10);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  x022_say(0x40,0x80);
  x022_wait(10);
  x022_actor_boing(0x13,1);
  x022_wait(10);
  x022_actor_turn_toward(0x13,0x3d);
  x022_wait(10);
  x022_say(0x13,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x3d,0x13);
  x022_wait(10);
  x022_actor_boing(0x3d,1);
  x022_wait(10);
  x022_actor_turn_toward(0x3d,0x40);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  x022_say(0x40,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0,1);
  x022_actor_turn_toward(1,0);
  x022_actor_turn_toward(0x3e,0x3d);
  x022_actor_turn_toward(0x3d,0x3e);
  x022_actor_turn_toward(0x12,0x13);
  x022_actor_turn_toward(0x13,0x12);
  x022_wait(10);
  x022_actor_turn_toward(0,0x40);
  x022_actor_turn_toward(1,0x40);
  x022_actor_turn_toward(0x3e,0x40);
  x022_actor_turn_toward(0x3d,0x40);
  x022_actor_turn_toward(0x12,0x40);
  x022_actor_turn_toward(0x13,0x40);
  x022_wait(10);
  x022_actor_boing(1,1);
  x022_wait(10);
  x022_say(1,0x80);
  x022_wait(10);
  x022_actor_boing(0x12,2);
  x022_wait(10);
  x022_say(0x12,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  x022_actor_boing(0,2);
  x022_wait(10);
  x022_say(0,0x80);
  x022_wait(10);
  x022_actor_boing(1,2);
  x022_actor_boing(0x12,2);
  x022_actor_boing(0x13,2);
  x022_actor_boing(0x3e,2);
  x022_actor_boing(0x3d,2);
  x022_actor_boing(0x3f,2);
  x022_wait(10);
  x022_actor_boing(0x3e,1);
  x022_wait(10);
  x022_say(0x3e,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  x022_say(0x40,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0,1);
  x022_actor_turn_toward(1,0);
  x022_actor_turn_toward(0x3e,0x3d);
  x022_actor_turn_toward(0x3d,0x3e);
  x022_actor_turn_toward(0x12,0x13);
  x022_actor_turn_toward(0x13,0x12);
  x022_wait(10);
  x022_actor_turn_toward(0,0x40);
  x022_actor_turn_toward(1,0x40);
  x022_actor_turn_toward(0x3e,0x40);
  x022_actor_turn_toward(0x3d,0x40);
  x022_actor_turn_toward(0x12,0x40);
  x022_actor_turn_toward(0x13,0x40);
  x022_wait(10);
  x022_actor_boing(0x3d,1);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  x022_say(0x40,0x80);
  x022_wait(10);
  x022_actor_boing(1,1);
  x022_wait(10);
  x022_say(1,0x80);
  x022_wait(10);
  x022_actor_boing(0x12,2);
  x022_wait(10);
  x022_actor_turn_toward(0x12,1);
  x022_wait(10);
  x022_say(0x12,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  x022_say(0x40,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0,1);
  x022_actor_turn_toward(1,0);
  x022_actor_turn_toward(0x3e,0x3d);
  x022_actor_turn_toward(0x3d,0x3e);
  x022_actor_turn_toward(0x12,0x13);
  x022_actor_turn_toward(0x13,0x12);
  x022_wait(10);
  x022_actor_boing(0,1);
  x022_actor_boing(1,1);
  x022_actor_boing(0x3e,1);
  x022_actor_boing(0x3d,1);
  x022_actor_boing(0x12,1);
  x022_actor_boing(0x13,1);
  x022_wait(10);
  x022_actor_turn_toward(0,0x40);
  x022_actor_turn_toward(1,0x40);
  x022_actor_turn_toward(0x3e,0x40);
  x022_actor_turn_toward(0x3d,0x40);
  x022_actor_turn_toward(0x12,0x40);
  x022_actor_turn_toward(0x13,0x40);
  x022_wait(10);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  x022_say(0x13,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x3d,0x13);
  x022_wait(10);
  x022_actor_boing(0x3d,1);
  x022_wait(10);
  x022_actor_turn_toward(0x3d,0);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0,0x3d);
  x022_actor_turn_toward(1,0x3d);
  x022_actor_turn_toward(0x12,0x3d);
  x022_actor_turn_toward(0x40,0x3d);
  x022_wait(10);
  x022_actor_boing(0,1);
  x022_actor_boing(1,1);
  x022_actor_boing(0x12,1);
  x022_actor_boing(0x40,1);
  x022_wait(10);
  x022_actor_boing(0x13,1);
  x022_wait(10);
  x022_say(0x13,0x80);
  x022_wait(10);
  (*(code *)0x27180e0)(0x13,1);
  x002_flag_set(0x561);
  x022_wait(10);
  x022_say(0x13,0x80);
  x022_wait(10);
  x022_actor_walk_to(1,0x3010000,0x6bc0000);
  x022_actor_set_anim(0x40,2);
  x022_actor_walk_to(0x40,0x3010000,0x6bc0000);
  x022_actor_set_anim(0x12,2);
  x022_actor_walk_to(0x12,0x3010000,0x6bc0000);
  x022_actor_walk_to(0x13,0x3010000,0x6bc0000);
  x022_actor_wait_move(1);
  x022_actor_set_anim(0x40,2);
  x022_actor_walk_to(0x40,0x3010000,0x6bc0000);
  x022_actor_wait_move(0x40);
  x022_actor_set_anim(0x40,1);
  x022_actor_set_anim(0x12,2);
  x022_actor_walk_to(0x12,0x3010000,0x6bc0000);
  x022_actor_wait_move(0x12);
  x022_actor_set_anim(0x12,1);
  x022_actor_wait_move(0x13);
  x022_actor_set_pos(1,0x10000000,0x10000000);
  x022_actor_set_pos(0x40,0x10000000,0x10000000);
  x022_actor_set_pos(0x12,0x10000000,0x10000000);
  x022_actor_set_pos(0x13,0x10000000,0x10000000);
  return;
}

ORIG(0x0605EFD0) void f_0605EFD0(void)
{
  int iVar1;
  undefined4 pipe_r0;
  char cVar3;
  undefined1 *puVar2;
  char *pcVar4;
  
  iVar1 = 0;
  pcVar4 = (char *)0x60613a0;
  cVar3 = -0x40;
  do {
    *pcVar4 = cVar3;
    pcVar4 = pcVar4 + 1;
    iVar1 = iVar1 + 1;
    cVar3 = cVar3 + '\x04';
  } while (iVar1 < 0x10);
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 2) {
    iVar1 = 0;
    puVar2 = (undefined1 *)0x60613a0;
    do {
      if (iVar1 != 0xc) {
        *puVar2 = 0xcc;
      }
      iVar1 = iVar1 + 1;
      puVar2 = puVar2 + 1;
    } while (iVar1 < 0x10);
  }
  else {
    (*(volatile u8 *)0x060613AC) = 0xcc;
  }
  pipe_r0 = ((s32 (*)())s1st_0CE84)(0x60613a0);
  return;
}

ORIG(0x0605F030) undefined4 f_0605F030(void)
{
  f_0605EF64();
  s1st_task_add(FN(0x0605FA40),0x100);
  f_0605EFD0();
  return 0;
}

