/* X1SWRM51.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605E94C ((s32 (*)())FN(0x0605E94C))
#define f_0605EBE8 ((s32 (*)())FN(0x0605EBE8))
#define f_06060ED8 ((s32 (*)())FN(0x06060ED8))
int f_0605E0C0(void);
undefined4 f_0605EA1C(void);

ORIG(0x0605E0C0) int f_0605E0C0(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  f_06060ED8(1,0x32,0xb8a);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605EA1C) undefined4 f_0605EA1C(void)
{
  x002_cutscene_begin();
  s1st_debug_print(0x605ea00,0,0x14);
  f_0605E94C();
  f_0605EBE8(1);
  x002_cutscene_end();
  return 0;
}

