/* X1BTL339.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
undefined4 f_06060B10(void);

ORIG(0x06060B10) undefined4 f_06060B10(void)
{
  short sVar1;
  int iVar2;
  int iVar3;
  
  sVar1 = 0;
  do {
    iVar2 = sVar1 + 0x80;
    iVar3 = x002_get_unit_record(iVar2);
    *(char *)(iVar3 + 5) = -1;
    if (*(u8 *)(iVar3 + 0x99) == 1) {
      *(short *)(iVar3 + 0x4a) = 0;
      *(short *)(iVar3 + 0x4c) = 0;
      *(char *)(iVar3 + 0x13) = *(char *)(iVar3 + 0x13) + 0x13;
      x002_unit_recalc(iVar2);
    }
    sVar1 = sVar1 + 1;
  } while (sVar1 < 0x3c);
  return 1;
}

