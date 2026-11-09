/* X1SETTEI.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605F608 ((s32 (*)())FN(0x0605F608))
undefined4 f_0605E06C(void);

ORIG(0x0605E06C) undefined4 f_0605E06C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x022_actor_get(0);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  f_0605F608(0,0);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  x002_cutscene_end();
  return 0;
}

