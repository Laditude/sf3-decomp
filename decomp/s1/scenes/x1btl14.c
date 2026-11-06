/* X1BTL14.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605E44C ((s32 (*)())0x0605E44C)
undefined4 f_0605E3B8(undefined4 param_1,int param_2,int param_3,int param_4);

ORIG(0x0605E3B8) undefined4 f_0605E3B8(undefined4 param_1,int param_2,int param_3,int param_4)
{
  int iVar1;
  
  x002_flag_set(0x284);
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 1) {
    x012_battle_tables_mask();
  }
  iVar1 = x002_flag_test(0x48b);
  if (iVar1 == 1) {
    iVar1 = x002_flag_test(0x495);
    if (iVar1 == 0) {
      x002_cutscene_begin();
      ((s32 (*)())f_0605E44C)();
      x002_flag_set(0x495);
      x002_cutscene_end();
    }
  }
  x012_unit_place(0x60602b0,param_2,param_3,param_4);
  return 0;
}

