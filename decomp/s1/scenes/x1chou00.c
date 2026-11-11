/* X1CHOU00.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605F320 ((s32 (*)())FN(0x0605F320))
#define f_0605F3FC ((s32 (*)())FN(0x0605F3FC))
void f_0605E090(void);

ORIG(0x0605E090) void f_0605E090(void)
{
  x002_cutscene_begin();
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(0x1e);
  x002_flag_set(0x280);
  x022_wait(1);
  f_0605F320(0x605fbe4);
  f_0605F3FC(0x605fc6e);
  x022_wait(0x1e);
  x002_cutscene_end();
  return;
}

