/* X1BTL130.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605F0F4 ((s32 (*)())FN(0x0605F0F4))
undefined4 f_0605E2DC(void);
bool f_0605E310(void);

ORIG(0x0605E2DC) undefined4 f_0605E2DC(void)
{
  f_0605F0F4(3,0x605f378);
  return 0;
}

ORIG(0x0605E310) bool f_0605E310(void)
{
  int iVar1;
  int a0;
  
  a0 = 0x80;
  do {
    iVar1 = x002_get_unit_record(a0);
    *(char *)(iVar1 + 0x13) = *(char *)(iVar1 + 0x13) + '\t';
    x002_unit_recalc(a0);
    a0 = (int)(short)((short)a0 + 1);
  } while (0x88 >= a0);
  return 0x88 < a0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
undefined4 f_0605E2A0(undefined4 param_1,undefined4 param_2,int param_3,int param_4);

ORIG(0x0605E2A0) undefined4 f_0605E2A0(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x98f;
  x012_e19(0x3c,0x80);
  x002_cutscene_end();
  return 0;
}

