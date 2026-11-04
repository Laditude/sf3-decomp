/* X1FIELD.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605E070(int param_1);

ORIG(0x0605E070) void f_0605E070(int param_1)
{
  uint uVar1;
  
  uVar1 = s1st_rand16();
  *(short *)(param_1 + 10) =
       *(short *)(param_1 + 10) +
       (short)((int)uVar1 / 0x2d) + (short)((int)uVar1 >> 0x1f) +
       (ushort)((uVar1 & 0x80000000) != 0);
  (*(volatile u16 *)0x06061BC8) = (*(volatile u16 *)0x06061BC8) + 0x2d8;
  return;
}

