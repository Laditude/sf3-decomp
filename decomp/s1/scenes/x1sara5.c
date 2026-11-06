/* X1SARA5.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605FE00 ((s32 (*)())0x0605FE00)
#define f_0605FE78 ((s32 (*)())0x0605FE78)
void f_0605EAE4(void);
void f_0605EB88(void);
int f_0605ED04(void);
int f_0605F050(void);
int f_0605F0B0(void);
undefined4 f_0605F128(void);

ORIG(0x0605EAE4) void f_0605EAE4(void)
{
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3d,0);
  x022_actor_run_script(0x3d,0x6060be0);
  x022_actor_wait_script(0x3d);
  (*(volatile u32 *)0x06023B04) = 0x974;
  x022_say(0x3d,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x3d,2);
  x022_wait(0x14);
  (*(volatile u32 *)0x06023B04) = 0x975;
  x022_say(0x3d,0x80);
  x022_actor_run_script(0x3d,0x6060474);
  x002_cutscene_end();
  return;
}

ORIG(0x0605EB88) void f_0605EB88(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x434);
  if (iVar1 == 0) {
    x002_prefetch_exit(2);
    x002_cutscene_begin();
    *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
    f_0605FE00(0x341,0x606138c);
    f_0605FE00(0x340,0x60613bc);
    f_0605FE78(0x340);
    x022_actor_set_speed(0,0x20000,0x10000);
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x2400000,0x6500000);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    x002_cutscene_end();
    x002_flag_set(0x300);
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
  }
  else {
    x002_cutscene_begin();
    (*(volatile u32 *)0x06023B04) = 0x98c;
    x022_say(1,0x80);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605ED04) int f_0605ED04(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x98d;
  x022_say(-1,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605F050) int f_0605F050(void)
{
  int iVar1;
  int a0;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x434);
  a0 = 1;
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x98d;
    a0 = -1;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x98c;
  }
  x022_say(a0,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605F0B0) int f_0605F0B0(void)
{
  int iVar1;
  int a0;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x434);
  a0 = 1;
  if (iVar1 == 0) {
    s1st_sound_cmd(0x236);
    x022_wait(10);
    (*(volatile u32 *)0x06023B04) = 0x973;
    a0 = -1;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x98c;
  }
  x022_say(a0,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605F128) undefined4 f_0605F128(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x434);
  if (iVar1 != 0) {
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 1) {
      x022_actor_set_pos(0x44,0x2600000,0x6360000);
    }
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 4) {
      x022_actor_set_pos(0x44,0x3400000,0x5900000);
    }
    x022_actor_run_script_tgt(0x44,0,0x6060cf8);
    x022_actor_set_speed(0x44,0x80000,0x30000);
  }
  return 0;
}

