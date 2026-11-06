/* X1BTL02.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605E154 ((s32 (*)())0x0605E154)
undefined4 f_0605E100(void);

ORIG(0x0605E100) undefined4 f_0605E100(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x409);
  if ((iVar1 == 1) && (iVar1 = x002_flag_test(0x40a), iVar1 == 0)) {
    f_0605E154();
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 1) {
    x012_battle_tables_mask();
  }
  return 0;
}

