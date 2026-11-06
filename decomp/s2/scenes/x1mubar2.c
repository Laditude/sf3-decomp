/* X1MUBAR2.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
undefined4 f_0605E06C(void);

ORIG(0x0605E06C) undefined4 f_0605E06C(void)
{
  int iVar1;
  
  iVar1 = x022_actor_get(0x3f);
  *(byte *)(iVar1 + 0x61) = *(byte *)(iVar1 + 0x61) | 4;
  return 0;
}

