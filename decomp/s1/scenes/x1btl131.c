/* X1BTL131.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605F104 ((s32 (*)())FN(0x0605F104))
undefined4 f_0605E2DC(void);
bool f_0605E320(void);

ORIG(0x0605E2DC) undefined4 f_0605E2DC(void)
{
  f_0605F104(0x28,0x605f388);
  f_0605F104(0x5a,0x605f388);
  return 0;
}

ORIG(0x0605E320) bool f_0605E320(void)
{
  int iVar1;
  int a0;
  
  a0 = 0x80;
  do {
    iVar1 = x002_get_unit_record(a0);
    *(char *)(iVar1 + 0x13) = *(char *)(iVar1 + 0x13) + '\b';
    x002_unit_recalc(a0);
    a0 = (int)(short)((short)a0 + 1);
  } while (0x86 >= a0);
  return 0x86 < a0;
}

