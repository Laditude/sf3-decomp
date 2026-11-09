/* X12BAL_5.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605F59C ((s32 (*)())FN(0x0605F59C))
int f_0605E0A4(void);

ORIG(0x0605E0A4) int f_0605E0A4(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0605F59C(1,0x10,0x29,0x2b,10,0x7a4);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

