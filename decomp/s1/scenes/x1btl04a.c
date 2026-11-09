/* X1BTL04A.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
undefined4 f_0605E080(undefined4 param_1,int param_2,int param_3,int param_4);

ORIG(0x0605E080) undefined4 f_0605E080(undefined4 param_1,int param_2,int param_3,int param_4)
{
  dword a0;
  
  x002_cutscene_begin();
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 2) {
    x012_battle_tables_mask(0x605F890);
    a0 = 0x605f950;
  }
  else {
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 8) goto LAB_0605e0b2;
    a0 = 0x605f914;
  }
  x012_unit_place(a0,param_2,param_3,param_4);
LAB_0605e0b2:
  x002_cutscene_end();
  return 0;
}

