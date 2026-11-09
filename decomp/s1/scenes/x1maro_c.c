/* X1MARO_C.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605EFD0 ((s32 (*)())FN(0x0605EFD0))
#define f_0605FDE8 ((s32 (*)())FN(0x0605FDE8))
#define f_0605FE60 ((s32 (*)())FN(0x0605FE60))
void f_0605E07C(void);
int f_0605E0E8(void);
void f_0605E12C(void);
undefined4 f_0605E1EC(void);
void f_0605E244(int param_1,int param_2);

ORIG(0x0605E07C) void f_0605E07C(void)
{
  (*(volatile u32 *)0x06023B04) = 0x96a;
  x022_say(0x41,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x41,0);
  x022_wait(10);
  x022_say(0x41,0x80);
  x022_wait(10);
  x022_actor_turn_to(0x41,-0x4000);
  return;
}

ORIG(0x0605E0E8) int f_0605E0E8(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0605EFD0(0x3d,0xa02);
  (*(code *)0x2431250)(0x158,0x6088000);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E12C) void f_0605E12C(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(1);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  f_0605FDE8(0x2c,0x6060474);
  f_0605FDE8(0x2d,0x6060450);
  s1st_sound_cmd(0x234);
  f_0605FE60(0x2c);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x6a00000,0x5200000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E1EC) undefined4 f_0605E1EC(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x52f);
  if (iVar1 == 1) {
    x022_set_talk(0x6060594);
  }
  return 0;
}

ORIG(0x0605E244) void f_0605E244(int param_1,int param_2)
{
  if ((*(volatile u32 *)0x06060604) != 0) {
    x003_window_close_se((*(volatile u32 *)0x06060604));
    (*(volatile u32 *)0x06060604) = 0;
  }
  (*(volatile u32 *)0x06060604) = x003_window_open_se(param_1,param_2,0x54,0x1c,0);
  x003_print_msg(0x974,(*(volatile u32 *)0x06060604),0,-1);
  x003_print_msg(0x975,(*(volatile u32 *)0x06060604),0x48,0xf);
  x003_print_number(*(int *)((*(volatile u32 *)0x0602A054) + 0xc),6,(*(volatile u32 *)0x06060604),8,0xf);
  return;
}

