/* X1ASPI_H.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605E820 ((s32 (*)())0x0605E820)
#define f_0605EBE8 ((s32 (*)())0x0605EBE8)
void f_0605E080(void);
void f_0605E134(word param_1,int param_2,int param_3);

ORIG(0x0605E080) void f_0605E080(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actors_face_each_other(1,0);
  iVar1 = f_0605EBE8(1,0xa08);
  if (iVar1 == 0) {
    x022_actors_face_each_other(1,0);
    (*(volatile u32 *)0x06023B04) = 0x9cc;
    x022_say(1,0x80);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605E134) void f_0605E134(word param_1,int param_2,int param_3)
{
  if (param_1 == 0xe1) {
    f_0605E820();
    x002_remove_item(param_2,param_3);
    x002_flag_set(0x46f);
  }
  return;
}

