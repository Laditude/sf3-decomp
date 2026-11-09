/* X1BALCHR.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605FEE0 ((s32 (*)())FN(0x0605FEE0))
#define f_0605FF58 ((s32 (*)())FN(0x0605FF58))
void f_0605E0B0(void);
int f_0605E174(void);
int f_0605E1E4(void);
int f_0605E248(void);
int f_0605E2AC(void);

ORIG(0x0605E0B0) void f_0605E0B0(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(1);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  s1st_sound_cmd(0x234);
  f_0605FEE0(0x2c,0x606056c);
  f_0605FEE0(0x2d,0x6060548);
  f_0605FF58(0x2c);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x6a00000,0x5200000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E174) int f_0605E174(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x408);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x966;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x96a;
  }
  x022_actor_turn_toward(0x3d,0);
  x022_say(0x3d,0x80);
  x022_actor_turn_to(0x3d,0x4000);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E1E4) int f_0605E1E4(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x408);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x967;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x96b;
  }
  x022_actor_turn_toward(0x3e,0);
  x022_say(0x3e,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E248) int f_0605E248(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x408);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x968;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x96c;
  }
  x022_actor_turn_toward(0x3f,0);
  x022_say(0x3f,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E2AC) int f_0605E2AC(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x408);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x969;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x96d;
  }
  x022_actor_turn_toward(0x40,0);
  x022_say(0x40,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

