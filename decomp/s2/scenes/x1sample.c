/* X1SAMPLE.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605E08C(void);

ORIG(0x0605E08C) void f_0605E08C(void)
{
  (*(volatile u32 *)0x060214C8) = FN1ST(0x06011684);
  return;
}

