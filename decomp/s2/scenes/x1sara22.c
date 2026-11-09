/* X1SARA22.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0605FAB4 ((s32 (*)())FN(0x0605FAB4))
#define f_0605FB2C ((s32 (*)())FN(0x0605FB2C))
void f_0605E1C0(void);
void f_0605E288(void);
void f_0605E34C(void);
void f_0605E410(void);
void f_0605E4D4(void);
void f_0605E598(void);
void f_0605E65C(void);
void f_0605E724(void);
void f_0605E7DC(void);
void f_0605E894(void);
void f_0605E9B8(void);
void f_0605EAE4(void);

ORIG(0x0605E1C0) void f_0605E1C0(void)
{
  x002_prefetch_exit(1);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x2000;
  f_0605FAB4(0x25d,0x6062278);
  f_0605FAB4(0x25c,0x6062218);
  f_0605FB2C(0x25c);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x5c00000,0x5200000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x002_cutscene_end();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  return;
}

ORIG(0x0605E288) void f_0605E288(void)
{
  x002_prefetch_exit(2);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  f_0605FAB4(0x1b1,0x6062218);
  f_0605FB2C(0x1b1);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x3500000,0x4cc0000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x002_cutscene_end();
  x002_flag_set(0x302);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
  return;
}

ORIG(0x0605E34C) void f_0605E34C(void)
{
  x002_prefetch_exit(3);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xe000;
  f_0605FAB4(0x2c9,0x6062218);
  f_0605FB2C(0x2c9);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x2860000,0x3fa0000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x002_cutscene_end();
  x002_flag_set(0x303);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 3;
  return;
}

ORIG(0x0605E410) void f_0605E410(void)
{
  x002_prefetch_exit(4);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  f_0605FAB4(0xec,0x6062218);
  f_0605FB2C(0xec);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x2500000,0x2700000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x002_cutscene_end();
  x002_flag_set(0x307);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 4;
  return;
}

ORIG(0x0605E4D4) void f_0605E4D4(void)
{
  x002_prefetch_exit(5);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x2000;
  f_0605FAB4(0x2ca,0x6062218);
  f_0605FB2C(0x2ca);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x5d80000,0x2780000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x002_cutscene_end();
  x002_flag_set(0x30a);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 5;
  return;
}

ORIG(0x0605E598) void f_0605E598(void)
{
  x002_prefetch_exit(6);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  f_0605FAB4(0x120,0x6062218);
  f_0605FB2C(0x120);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x2400000,0x2f00000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x002_cutscene_end();
  x002_flag_set(0x30e);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 6;
  return;
}

ORIG(0x0605E65C) void f_0605E65C(void)
{
  x002_prefetch_exit(7);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xe000;
  f_0605FAB4(0x25b,0x6062278);
  f_0605FAB4(0x25a,0x6062218);
  f_0605FB2C(0x25a);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x2400000,0x5200000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x002_cutscene_end();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 7;
  return;
}

ORIG(0x0605E724) void f_0605E724(void)
{
  x002_prefetch_exit(8);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  f_0605FAB4(0x489,0x6062218);
  f_0605FB2C(0x489);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x4a00000,0x4e80000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x002_cutscene_end();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 8;
  return;
}

ORIG(0x0605E7DC) void f_0605E7DC(void)
{
  x002_prefetch_exit(9);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  f_0605FAB4(0x1a3,0x6062218);
  f_0605FB2C(0x1a3);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x5a80000,0x3f00000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x002_cutscene_end();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 9;
  return;
}

ORIG(0x0605E894) void f_0605E894(void)
{
  x002_flag_set(0x137);
  x002_cutscene_begin();
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
  f_0605FAB4(0x1a5,0x6062218);
  f_0605FB2C(0x1a5);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x5f00000,0x4100000);
  x022_wait(10);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x1000;
  x022_wait(0xf);
  f_0605FAB4(0x1a5,0x6062278);
  f_0605FAB4(0x1a4,0x6062218);
  f_0605FB2C(0x1a4);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x5f00000,0x3d00000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x022_actor_turn_to(0x14,0);
  x022_wait(5);
  f_0605FAB4(0x1a4,0x6062278);
  f_0605FB2C(0x1a4);
  x022_actor_turn_to(0x14,-0x8000);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E9B8) void f_0605E9B8(void)
{
  x002_flag_set(0x137);
  x002_cutscene_begin();
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  f_0605FAB4(0x1a4,0x6062218);
  f_0605FB2C(0x1a4);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x5f00000,0x3f00000);
  x022_wait(10);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x9000;
  x022_wait(0xf);
  f_0605FAB4(0x1a4,0x6062278);
  f_0605FAB4(0x1a5,0x6062218);
  f_0605FB2C(0x1a5);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x5f00000,0x4300000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x022_actor_turn_to(0x14,-0x8000);
  x022_wait(5);
  f_0605FAB4(0x1a5,0x6062278);
  f_0605FB2C(0x1a5);
  x022_actor_turn_to(0x14,0);
  x002_cutscene_end();
  return;
}

ORIG(0x0605EAE4) void f_0605EAE4(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x45,0x14);
  (*(volatile u32 *)0x06023B04) = 0x976;
  x022_say(0x45,0x80);
  iVar1 = x022_ask_yes_no(0x14,0);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x977;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x978;
  }
  x022_say(0x45,0x80);
  x002_cutscene_end();
  return;
}

