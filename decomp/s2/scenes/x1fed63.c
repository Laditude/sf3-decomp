/* X1FED63.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605EBE0(void);

ORIG(0x0605EBE0) void f_0605EBE0(void)
{
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = *(short *)((*(volatile u32 *)0x060613A4) + 8) + 0x800;
  return;
}

