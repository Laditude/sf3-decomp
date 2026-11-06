/* X1SHIEF5.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
int f_0605E07C(void);
int f_0605E0E0(void);
undefined4 f_0605E144(void);
void f_0605E15C(void);

ORIG(0x0605E07C) int f_0605E07C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x989;
  x022_say(-1,0x80);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x4100000,0x2b00000);
  x022_actor_wait_move(0);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E0E0) int f_0605E0E0(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x989;
  x022_say(-1,0x80);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x4900000,0x1d00000);
  x022_actor_wait_move(0);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E144) undefined4 f_0605E144(void)
{
  (*(volatile u8 *)0x060B8561) = 0x2a;
  (*(volatile u8 *)0x060B83A5) = 0x2b;
  return 0;
}

ORIG(0x0605E15C) void f_0605E15C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x98a;
  x022_say(0x11,0x80);
  x022_say(0x11,0x80);
  x022_actor_set_pos(0x3d,0x3f00000,0x900000);
  iVar1 = 0;
  do {
    x002_flag_set(0x300);
    x022_wait(8 - iVar1);
    x002_flag_clear(0x300);
    x022_wait(8 - iVar1);
    iVar1 = iVar1 + 1;
  } while (iVar1 < 8);
  x002_flag_set(0x300);
  x022_wait(10);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_wait(5);
  x022_say(0x11,0x80);
  x022_wait(10);
  (*(code *)0x27180e0)(0x11,1);
  x022_wait(10);
  x022_say(0x11,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_wait(10);
  x022_actor_set_anim(0x3d,5);
  x022_wait(0x14);
  s1st_sound_cmd(0x24b);
  x022_actor_set_pos(0x3e,0x3f00000,0x900000);
  x022_actor_set_anim(0x3e,1);
  x022_wait(5);
  x022_actor_set_pos(0x3d,0x10000000,0x10000000);
  x022_actor_wait_anim(0x3e);
  x022_actor_set_pos(0x3e,0x10000000,0x10000000);
  x002_flag_set(0x41f);
  x002_cutscene_end();
  return;
}

