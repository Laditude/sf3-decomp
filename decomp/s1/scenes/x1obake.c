/* X1OBAKE.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
undefined4 f_0605E4B4(void);

ORIG(0x0605E4B4) undefined4 f_0605E4B4(void)
{
  int iVar1;
  
  x022_set_color_base(0,0,0);
  iVar1 = x002_flag_test(0x444);
  if (iVar1 != 0) {
    x022_actor_set_pos(0x3d,0x10000000,0x10000000);
  }
  iVar1 = x002_flag_test(0x445);
  if (iVar1 != 0) {
    x022_actor_set_pos(0x3e,0x10000000,0x10000000);
  }
  return 0;
}

