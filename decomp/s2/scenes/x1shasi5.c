/* X1SHASI5.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
undefined4 f_0605E088(void);

ORIG(0x0605E088) undefined4 f_0605E088(void)
{
  x002_cutscene_begin();
  s1st_debug_print(0x605e06c,0,0x14);
  x002_cutscene_end();
  return 0;
}

