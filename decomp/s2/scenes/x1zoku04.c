/* X1ZOKU04.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
undefined4 f_0605E06C(void);
void f_0605E0C4(void);

ORIG(0x0605E06C) undefined4 f_0605E06C(void)
{
  uint uVar1;
  
  x002_flag_set(0x281);
  x002_flag_set(0x282);
  uVar1 = x002_force_nibble_get(0x88);
  if ((uVar1 & 7) == 0) {
    x022_actor_set_anim(0x22,0);
  }
  else {
    x022_actor_set_pos(0x22,0x10000000,0x10000000);
  }
  return 0;
}

ORIG(0x0605E0C4) void f_0605E0C4(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  x022_wait(0x3c);
  x022_actor_set_anim(0x22,6);
  s1st_sound_cmd(0x21d);
  x022_wait(10);
  s1st_sound_cmd(0x27d);
  x022_wait(0x1e);
  x022_actor_set_anim(0x22,1);
  (*(volatile u32 *)0x06023B04) = 0x9c9;
  x022_say(0x22,0x80);
  x022_actor_boing(0x22,2);
  x022_actor_wait_script(0x22);
  x022_say(0x22,0x80);
  x022_wait(0x14);
  x022_actor_turn_to(0x22,-0x5000);
  x022_wait(0x1e);
  x022_actor_turn_to(0x22,0x5000);
  x022_wait(0x28);
  x022_actor_turn_to(0x22,-0x8000);
  x022_wait(0x28);
  x022_say(0x22,0x80);
  x022_join_force(0x22,0x101);
  x022_wait(0x1e);
  x022_actor_set_anim(0x22,2);
  iVar1 = x022_actor_get(0x14);
  if (iVar1 != 0) {
    x022_actor_walk_to(0x22,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
  }
  x022_actor_wait_move(0x22);
  x022_actor_set_pos(0x22,0x10000000,0x10000000);
  x002_flag_set(0x140);
  x002_flag_set(0x81d);
  x002_cutscene_end();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
int f_0605E22C(void);

ORIG(0x0605E22C) int f_0605E22C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  s1st_debug_print(0x605e210,0x13,0x16);
  s1st_debug_print_dec((u8)((int)*(undefined1 *)((*(volatile u32 *)0x0602A054) + 0xfc)),0x13,0x17);
  (*(volatile u32 *)0x06023B04) = 0x9ca;
  x022_say_face(0x22,0x80,0x22);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

