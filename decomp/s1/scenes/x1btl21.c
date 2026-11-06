/* X1BTL21.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
undefined4 f_0605E080(void);

ORIG(0x0605E080) undefined4 f_0605E080(void)
{
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 1) {
    x012_battle_tables_mask();
  }
  return 0;
}

