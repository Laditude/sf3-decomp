/* X1SARCH5.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605E248 ((s32 (*)())0x0605E248)
#define f_06060244 ((s32 (*)())0x06060244)
#define f_060602BC ((s32 (*)())0x060602BC)
void f_0605E0A8(void);
undefined4 f_0605E174(void);
void f_0605E4E0(int param_1,int param_2);

ORIG(0x0605E0A8) void f_0605E0A8(void)
{
  x002_prefetch_exit(1);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  f_06060244(0x2d,0x6061670);
  f_06060244(0x2c,0x60616d0);
  f_060602BC(0x2c);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x6a80000,0x51c0000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x002_cutscene_end();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  return;
}

ORIG(0x0605E174) undefined4 f_0605E174(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  s1st_debug_print(0x605e158,0,0x14);
  iVar1 = x002_flag_test(0x901);
  if ((iVar1 != 0) && (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 2)) {
    f_0605E248();
  }
  iVar1 = x002_flag_test(0x3be);
  if (iVar1 == 1) {
    x022_actor_set_pos(0x3e,0x10000000,0x10000000);
    x022_actor_set_pos(0x3f,0x10000000,0x10000000);
  }
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E4E0) void f_0605E4E0(int param_1,int param_2)
{
  if ((*(volatile u32 *)0x06060AD8) != 0) {
    x003_window_close_se((*(volatile u32 *)0x06060AD8));
    (*(volatile u32 *)0x06060AD8) = 0;
  }
  (*(volatile u32 *)0x06060AD8) = x003_window_open_se(param_1,param_2,0x54,0x1c,0);
  x003_print_msg(0x9a8,(*(volatile u32 *)0x06060AD8),0,-1);
  x003_print_msg(0x9a9,(*(volatile u32 *)0x06060AD8),0x48,0xf);
  x003_print_number(*(int *)((*(volatile u32 *)0x0602A054) + 0xc),6,(*(volatile u32 *)0x06060AD8),8,0xf);
  return;
}

