/* X1BTL54.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605F02C ((s32 (*)())FN(0x0605F02C))
undefined4 f_0605E06C(void);

ORIG(0x0605E06C) undefined4 f_0605E06C(void)
{
  int iVar1;
  undefined1 uVar2;
  
  iVar1 = x002_flag_test(0x22d);
  if (iVar1 == 0) {
    iVar1 = x002_flag_test(0x882);
    if (iVar1 == 0) {
      iVar1 = f_0605F02C(0x91);
      *(undefined1 *)(iVar1 + 0x5c) = 3;
      iVar1 = f_0605F02C(0x94);
      *(undefined1 *)(iVar1 + 0x5c) = 0;
      iVar1 = f_0605F02C(0x92);
      *(undefined1 *)(iVar1 + 0x5c) = 0;
      iVar1 = f_0605F02C(0x93);
      *(undefined1 *)(iVar1 + 0x5c) = 0;
      return 0;
    }
    (*(volatile u8 *)0x060B8519) = 0x3b;
    iVar1 = f_0605F02C(0x91);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = f_0605F02C(0x94);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = f_0605F02C(0x92);
    uVar2 = 3;
  }
  else {
    uVar2 = 0;
    iVar1 = f_0605F02C(0x91);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = f_0605F02C(0x94);
    *(undefined1 *)(iVar1 + 0x5c) = 3;
    iVar1 = f_0605F02C(0x92);
  }
  *(undefined1 *)(iVar1 + 0x5c) = uVar2;
  iVar1 = f_0605F02C(0x93);
  *(undefined1 *)(iVar1 + 0x5c) = uVar2;
  return 0;
}

