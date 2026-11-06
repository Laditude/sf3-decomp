/* X1BTL26.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605F6B0 ((s32 (*)())0x0605F6B0)
#define f_0605F728 ((s32 (*)())0x0605F728)
undefined4 f_0605E144(int param_1);
undefined1 f_0605E174(int param_1);
undefined4 f_0605E1A4(int param_1);
void f_0605E8B8(void);

ORIG(0x0605E144) undefined4 f_0605E144(int param_1)
{
  int iVar1;
  
  iVar1 = s1st_rand_n(0x10);
  *(short *)(param_1 + 0x68) = (short)iVar1;
  iVar1 = s1st_rand_n(8);
  *(short *)(param_1 + 0x6a) = (short)(iVar1 << 10);
  return 0;
}

ORIG(0x0605E174) undefined1 f_0605E174(int param_1)
{
  short *psVar1;
  
  psVar1 = (short *)(param_1 + 0x68);
  if (-1 < *psVar1) {
    *(short *)(param_1 + 8) = *(short *)(param_1 + 0x6a) + (*(short *)(param_1 + 8) - 0x1000U);
    *psVar1 = *psVar1 + -1;
    return 1;
  }
  return 0;
}

ORIG(0x0605E1A4) undefined4 f_0605E1A4(int param_1)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x799);
  if (iVar1 != 0) {
    *(dword *)(param_1 + 0xc) = 0x40000000;
  }
  return 1;
}

ORIG(0x0605E8B8) void f_0605E8B8(void)
{
  x002_cutscene_begin();
  f_0605F6B0(0x54,0x6060674);
  f_0605F6B0(0x55,0x60606a4);
  f_0605F728(0x55);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
  x002_cutscene_end();
  return;
}

