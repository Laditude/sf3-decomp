/* X1SARCHR.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605FEF8 ((s32 (*)())0x0605FEF8)
#define f_0605FF70 ((s32 (*)())0x0605FF70)
void f_0605E0B4(void);
void f_0605E194(int param_1,int param_2);

ORIG(0x0605E0B4) void f_0605E0B4(void)
{
  x002_prefetch_exit(1);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  f_0605FEF8(0x2d,0x60611e4);
  f_0605FEF8(0x2c,0x6061244);
  f_0605FF70(0x2c);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x6a80000,0x51c0000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x002_cutscene_end();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  return;
}

ORIG(0x0605E194) void f_0605E194(int param_1,int param_2)
{
  if ((*(volatile u32 *)0x0606064C) != 0) {
    x003_window_close_se((*(volatile u32 *)0x0606064C));
    (*(volatile u32 *)0x0606064C) = 0;
  }
  (*(volatile u32 *)0x0606064C) = x003_window_open_se(param_1,param_2,0x54,0x1c,0);
  x003_print_msg(0x9ac,(*(volatile u32 *)0x0606064C),0,-1);
  x003_print_msg(0x9ad,(*(volatile u32 *)0x0606064C),0x48,0xf);
  x003_print_number(*(int *)((*(volatile u32 *)0x0602A054) + 0xc),6,(*(volatile u32 *)0x0606064C),8,0xf);
  return;
}

