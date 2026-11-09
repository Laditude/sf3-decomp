/* X1YAKATA.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605F2FC ((s32 (*)())FN(0x0605F2FC))
#define f_0605F374 ((s32 (*)())FN(0x0605F374))
#define f_0605F42C ((s32 (*)())FN(0x0605F42C))
#define f_06060200 ((s32 (*)())FN(0x06060200))
void f_0605E088(void);
void f_0605E144(void);
void f_0605E200(void);
void f_0605E2A8(void);
void f_0605E308(void);
int f_0605E3DC(void);
undefined4 f_0605E408(void);

ORIG(0x0605E088) void f_0605E088(void)
{
  x002_prefetch_exit(1);
  x002_cutscene_begin();
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  f_0605F2FC(0x8d,0x6060dc4);
  f_0605F2FC(0x8e,0x6060df4);
  f_0605F374(0x8e);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x300000,0x1800000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x002_cutscene_end();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  return;
}

ORIG(0x0605E144) void f_0605E144(void)
{
  x002_prefetch_exit(2);
  x002_cutscene_begin();
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
  f_0605F2FC(0x8f,0x6060dc4);
  f_0605F2FC(0x90,0x6060df4);
  f_0605F374(0x90);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x1400000,0x100000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x002_cutscene_end();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
  return;
}

ORIG(0x0605E200) void f_0605E200(void)
{
  x002_prefetch_exit(3);
  x002_cutscene_begin();
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  f_0605F2FC(0x91,0x6060df4);
  f_0605F374(0x91);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x2100000,0x2380000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x002_cutscene_end();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 3;
  return;
}

ORIG(0x0605E2A8) void f_0605E2A8(void)
{
  x002_cutscene_begin();
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  f_0605F2FC(0x62,0x6060dc4);
  f_0605F2FC(99,0x6060df4);
  f_0605F374(99);
  x002_flag_set(0x201);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E308) void f_0605E308(void)
{
  x002_prefetch_exit(5);
  x002_cutscene_begin();
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  f_0605F2FC(0x8a,0x6060df4);
  f_0605F374(0x8a);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x700000,0x2380000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x002_cutscene_end();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 5;
  return;
}

ORIG(0x0605E3DC) int f_0605E3DC(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_06060200(0x993);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E408) undefined4 f_0605E408(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x38c);
  if (iVar1 != 0) {
    f_0605F42C(0x62,0x10000000,0x10000000);
    f_0605F42C(99,0x10000000,0x10000000);
    x002_flag_set(0x201);
  }
  return 0;
}

