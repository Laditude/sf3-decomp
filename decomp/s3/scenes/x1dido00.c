/* X1DIDO00.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605EE94 ((s32 (*)())FN(0x0605EE94))
#define f_0605F61C ((s32 (*)())FN(0x0605F61C))
#define f_0605FCC0 ((s32 (*)())FN(0x0605FCC0))
undefined4 f_0605E06C(void);

ORIG(0x0605E06C) undefined4 f_0605E06C(void)
{
  int iVar1;
  int iVar2;
  short *psVar3;
  int iVar4;
  
  iVar1 = x002_flag_test(0x3d5);
  if (iVar1 != 0) {
    iVar1 = f_0605EE94(0xbc);
    *(undefined4 *)(iVar1 + 0x10) = 0;
    iVar1 = f_0605EE94(0xbb);
    *(undefined4 *)(iVar1 + 0x10) = 0;
    iVar4 = 0;
    iVar1 = 0;
    do {
      do {
        iVar2 = iVar1 * 2 + iVar4 * 4;
        psVar3 = (short *)(iVar2 * 2 + 0x6061f3e);
        f_0605F61C(0xc,5,(int)(short)(&(*(volatile u8 *)0x06061F3C))[iVar2],(int)*psVar3,1,1);
        f_0605FCC0(0xc,5,(int)(short)(&(*(volatile u8 *)0x06061F3C))[iVar2],(int)*psVar3,1,1);
        iVar1 = iVar1 + 1;
      } while (iVar1 < 2);
      iVar1 = iVar4 + 0x280;
      iVar4 = iVar4 + 1;
      x002_flag_set(iVar1);
      iVar1 = 0;
    } while (iVar4 < 4);
  }
  return 0;
}

