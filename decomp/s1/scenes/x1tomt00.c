/* X1TOMT00.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605E08C(void);

ORIG(0x0605E08C) void f_0605E08C(void)
{
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x988;
  x022_say(1,0x80);
  x022_wait(10);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x3f00000,0x3f00000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x022_wait(10);
  x002_cutscene_end();
  return;
}

