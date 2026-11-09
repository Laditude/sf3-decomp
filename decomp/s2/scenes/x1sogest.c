/* X1SOGEST.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605EF90 ((s32 (*)())FN(0x0605EF90))
#define f_0605F008 ((s32 (*)())FN(0x0605F008))
void f_0605E06C(void);
undefined4 f_0605E12C(void);

ORIG(0x0605E06C) void f_0605E06C(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x002_prefetch_exit(1);
  f_0605EF90(0x10,0x6061128);
  f_0605EF90(0xe,0x60610c8);
  f_0605F008(0x10);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x2b00000,0x5b00000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E12C) undefined4 f_0605E12C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x8d6);
  if (iVar1 == 0) {
    x002_flag_set(0x8d6);
  }
  iVar1 = x002_flag_test(0x3bd);
  if (iVar1 == 1) {
    x022_actor_set_pos(0x43,0x10000000,0x10000000);
  }
  x002_cutscene_end();
  return 0;
}

