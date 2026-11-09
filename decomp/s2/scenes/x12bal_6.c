/* X12BAL_6.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605E138 ((s32 (*)())FN(0x0605E138))
#define f_0605F74C ((s32 (*)())FN(0x0605F74C))
int f_0605E0A4(void);
undefined4 f_0605E0DC(void);

ORIG(0x0605E0A4) int f_0605E0A4(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0605F74C(1,7,0x29,0x2b,5,0x7a5);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E0DC) undefined4 f_0605E0DC(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x1000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  iVar2 = x002_flag_test(0x406);
  if (iVar2 == 0) {
    f_0605E138();
    x002_flag_set(0x406);
  }
  return 0;
}

