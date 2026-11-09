/* X1FUTT_C.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605F1FC ((s32 (*)())FN(0x0605F1FC))
#define f_06060198 ((s32 (*)())FN(0x06060198))
#define f_06060210 ((s32 (*)())FN(0x06060210))
int f_0605E06C(void);
void f_0605E0B4(void);
undefined4 f_0605E1E4(void);

ORIG(0x0605E06C) int f_0605E06C(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3d,7);
  f_0605F1FC(0x3d,0x980);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E0B4) void f_0605E0B4(void)
{
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x002_prefetch_exit(1);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  f_06060198(0x2d,0x6062d60);
  f_06060198(0x2c,0x6062dc0);
  f_06060210(0x2c);
  x022_actor_set_speed(7,0x20000,0x10000);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x6a80000,0x51c0000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E1E4) undefined4 f_0605E1E4(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0xc1a);
  if (iVar1 == 0) {
    x022_actor_set_pos(0x3e,0x10000000,0x10000000);
    x022_actor_set_pos(0x3f,0x10000000,0x10000000);
    x022_actor_set_pos(0x40,0x10000000,0x10000000);
  }
  x002_cutscene_end();
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
int f_0605E174(void);

ORIG(0x0605E174) int f_0605E174(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3d,7);
  iVar1 = x002_flag_test(0xc1a);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x966;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x967;
  }
  x022_say(0x3d,0x80);
  x022_actor_turn_to(0x3d,0x4000);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

