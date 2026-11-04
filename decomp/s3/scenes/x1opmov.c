/* X1OPMOV.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
undefined4 f_0605E078(undefined2 *param_1,short param_2,short param_3,uint param_4,uint param_5,int param_6, ushort param_7);

ORIG(0x0605E078) undefined4 f_0605E078(undefined2 *param_1,short param_2,short param_3,uint param_4,uint param_5,int param_6, ushort param_7)
{
  short sVar1;
  uint uVar2;
  short sVar3;
  short sVar4;
  short sVar5;
  
  *param_1 = 2;
  param_1[1] = 0;
  param_1[2] = param_7 | 0xa8;
  param_1[3] = 0;
  if (param_6 < 0) {
    param_6 = param_6 + 7;
  }
  param_1[4] = (short)(param_6 >> 3);
  uVar2 = param_4;
  if ((int)param_4 < 0) {
    uVar2 = param_4 + 7;
  }
  param_1[5] = (ushort)(((int)uVar2 >> 3) << 8) | (ushort)param_5;
  sVar3 = (short)((int)(param_4 + ((param_4 & 0x80000000) != 0)) >> 1);
  sVar4 = param_2 - sVar3;
  param_1[6] = sVar4;
  sVar1 = (short)((int)(param_5 + ((param_5 & 0x80000000) != 0)) >> 1);
  sVar5 = param_3 - sVar1;
  param_1[7] = sVar5;
  sVar3 = sVar3 + param_2 + -1;
  param_1[8] = sVar3;
  param_1[9] = sVar5;
  param_1[10] = sVar3;
  sVar3 = param_3 + sVar1 + -1;
  param_1[0xb] = sVar3;
  param_1[0xc] = sVar4;
  param_1[0xd] = sVar3;
  param_1[0xe] = 0;
  param_1[0xf] = 0;
  return 0;
}

