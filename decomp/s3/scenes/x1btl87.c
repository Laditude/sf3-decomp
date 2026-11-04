/* X1BTL87.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
undefined4 f_0605E06C(void);

ORIG(0x0605E06C) undefined4 f_0605E06C(void)
{
  (*(volatile u8 *)0x060B851B) = 0x11;
  (*(volatile u8 *)0x060B855B) = 0x11;
  (*(volatile u8 *)0x060B8BA3) = 0x12;
  (*(volatile u8 *)0x060B8BA4) = 0x12;
  (*(volatile u8 *)0x060B8BA5) = 0x12;
  (*(volatile u8 *)0x060B8BE5) = 0x12;
  (*(volatile u8 *)0x060B8C25) = 0x12;
  return 0;
}

