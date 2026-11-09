/* X1BAKA2.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0605FE18 ((s32 (*)())FN(0x0605FE18))
#define f_0605FE90 ((s32 (*)())FN(0x0605FE90))
void f_0605E090(void);
void f_0605E108(void);
int f_0605E1BC(void);
undefined4 f_0605E1FC(void);

ORIG(0x0605E090) void f_0605E090(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x44,0);
  (*(volatile u32 *)0x06023B04) = 0x98b;
  x022_say_keep(0x44,0x80);
  iVar1 = x022_ask_yes_no(0,0);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x98c;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x98d;
  }
  x022_say(0x44,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E108) void f_0605E108(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(6);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xe000;
  s1st_sound_cmd(0x234);
  f_0605FE18(0x37,0x6061104);
  f_0605FE90(0x37);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x1000000,0x6800000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 6;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E1BC) int f_0605E1BC(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x002_flag_clear(0x464);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E1FC) undefined4 f_0605E1FC(void)
{
  x002_flag_set(0x464);
  return 0;
}

