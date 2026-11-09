/* X12BALCH.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605EF18 ((s32 (*)())FN(0x0605EF18))
#define f_0605FEF4 ((s32 (*)())FN(0x0605FEF4))
#define f_0605FF6C ((s32 (*)())FN(0x0605FF6C))
int f_0605E074(void);
void f_0605E0A0(void);

ORIG(0x0605E074) int f_0605E074(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0605EF18(0x3d,0xa32);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E0A0) void f_0605E0A0(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(1);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  s1st_sound_cmd(0x234);
  f_0605FEF4(0x2c,0x60605b8);
  f_0605FEF4(0x2d,0x6060594);
  f_0605FF6C(0x2c);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x6a00000,0x5200000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  x002_cutscene_end();
  return;
}

