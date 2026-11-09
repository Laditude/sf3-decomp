/* X1BTL133.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605F12C ((s32 (*)())FN(0x0605F12C))
undefined4 f_0605E27C(void);
undefined4 f_0605E328(void);

ORIG(0x0605E27C) undefined4 f_0605E27C(void)
{
  int iVar1;
  int a0;
  
  a0 = 0x684;
  iVar1 = x002_flag_test(0x684);
  if (iVar1 != 0) {
    a0 = 0x685;
    iVar1 = x002_flag_test(0x685);
    if (iVar1 != 0) {
      a0 = 0x686;
      iVar1 = x002_flag_test(0x686);
      if (iVar1 != 0) {
        a0 = 0x687;
        iVar1 = x002_flag_test(0x687);
        if (iVar1 != 0) {
          return 0;
        }
      }
    }
  }
  x002_flag_set(a0);
  return 0;
}

ORIG(0x0605E328) undefined4 f_0605E328(void)
{
  int a0;
  int iVar1;
  
  a0 = x005_obj_create(0,0x1700000,0,0x2900000);
  if (a0 != 0) {
    *(undefined1 *)(a0 + 0x5c) = 4;
    *(undefined2 *)(a0 + 8) = 0;
    iVar1 = x002_flag_test(0x51d);
    if (iVar1 != 0) {
      *(word *)(a0 + 6) = 0x2800;
    }
    x005_obj_stop(a0);
  }
  f_0605F12C(0xc,0x605f3b0);
  (*(volatile u8 *)0x060B850B) = 0;
  return 0;
}

