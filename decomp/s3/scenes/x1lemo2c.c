/* X1LEMO2C.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605F280(void);

ORIG(0x0605F280) void f_0605F280(void)
{
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actors_face_each_other(0x3d,7);
  x022_wait(5);
  (*(volatile u32 *)0x06023B04) = 0x988;
  x022_say(0x3d,0x80);
  x002_cutscene_end();
  return;
}

