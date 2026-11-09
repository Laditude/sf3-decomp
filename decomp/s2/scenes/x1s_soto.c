/* X1S_SOTO.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605EAD0 ((s32 (*)())FN(0x0605EAD0))
#define f_0605EB50 ((s32 (*)())FN(0x0605EB50))
#define f_0605FBB0 ((s32 (*)())FN(0x0605FBB0))
#define f_0605FE48 ((s32 (*)())FN(0x0605FE48))
void f_0605E06C(void);
void f_0605E07C(void);
void f_0605E08C(void);
void f_0605E09C(void);
undefined4 f_0605E0AC(void);
void f_0605E0D4(void);

ORIG(0x0605E06C) void f_0605E06C(void)
{
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  return;
}

ORIG(0x0605E07C) void f_0605E07C(void)
{
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
  return;
}

ORIG(0x0605E08C) void f_0605E08C(void)
{
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 3;
  return;
}

ORIG(0x0605E09C) void f_0605E09C(void)
{
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 4;
  return;
}

ORIG(0x0605E0AC) undefined4 f_0605E0AC(void)
{
  (*(volatile u8 *)0x060B8D1F) = 0x11;
  (*(volatile u8 *)0x060B8CCF) = 0x12;
  (*(volatile u8 *)0x060B8CEF) = 0x13;
  (*(volatile u8 *)0x060B87DF) = 0x14;
  return 0;
}

ORIG(0x0605E0D4) void f_0605E0D4(void)
{
  undefined4 uVar1;
  
  (*(char *volatile *)0x06062BD8) = (char *)*(*(u32 *volatile *)0x00290000);
  if ((((int)*(*(char *volatile *)0x06062BD8) & 2U) == 0) || (((int)*(*(char *volatile *)0x06062BD8) & 0x80U) != 0)) {
    (*(volatile u32 *)0x06062BD4) = 0x29210c;
    (*(volatile u16 *)0x06062BD0) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)0x06062BD4) = 0x60a000c;
    (*(volatile u16 *)0x06062BD0) = (*(volatile s16 *)0x060A0008);
  }
  f_0605EAD0();
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x04') {
    f_0605EB50(0x6060aac);
  }
  else {
    f_0605EB50(0x6060a98);
    f_0605FBB0();
  }
  uVar1 = f_0605FE48();
  return;
}

