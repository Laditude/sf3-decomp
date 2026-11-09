/* X1YAKA2.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605F554 ((s32 (*)())FN(0x0605F554))
int f_0605E07C(void);

ORIG(0x0605E07C) int f_0605E07C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0605F554(0x994);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

