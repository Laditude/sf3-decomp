/* X1TROCCO.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605EF18 ((s32 (*)())FN(0x0605EF18))
undefined4 f_0605E06C(void);

ORIG(0x0605E06C) undefined4 f_0605E06C(void)
{
  int iVar1;
  int *piVar2;
  int a0;
  int iVar3;
  
  iVar3 = 0;
  x002_cutscene_begin();
  do {
    a0 = iVar3 + 0x3d;
    iVar1 = x022_actor_get(a0);
    *(dword *)(iVar1 + 0x1c) = 0xcccc;
    iVar1 = x022_actor_get(a0);
    *(dword *)(iVar1 + 0x20) = 0xcccc;
    iVar1 = x022_actor_get(a0);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
    iVar1 = x022_actor_get(a0);
    *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
    piVar2 = (int *)(iVar3 * 4 + 0x6061adc);
    x022_actor_run_script(a0,*piVar2);
    f_0605EF18((int)*(short *)(iVar3 * 2 + 0x6061b00),*piVar2);
    iVar3 = iVar3 + 1;
  } while (iVar3 < 9);
  x002_cutscene_end();
  return 0;
}

