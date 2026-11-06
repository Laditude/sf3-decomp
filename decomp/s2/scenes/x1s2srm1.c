/* X1S2SRM1.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_06063030 ((s32 (*)())0x06063030)
int f_0605E0C0(void);

ORIG(0x0605E0C0) int f_0605E0C0(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  f_06063030(1,0x32,0xb89);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

