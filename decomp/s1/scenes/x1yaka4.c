/* X1YAKA4.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605ED70 ((s32 (*)())FN(0x0605ED70))
#define f_0605EDE8 ((s32 (*)())FN(0x0605EDE8))
int f_0605E07C(void);
int f_0605E0D0(void);

ORIG(0x0605E07C) int f_0605E07C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  f_0605ED70(0x3b,0x6060080);
  f_0605EDE8(0x3b);
  x002_flag_set(0x201);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E0D0) int f_0605E0D0(void)
{
  int iVar1;
  
  x002_prefetch_exit(1);
  x002_cutscene_begin();
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
  f_0605ED70(0x44,0x60600b0);
  f_0605EDE8(0x44);
  iVar1 = x002_cutscene_end();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  return iVar1;
}

