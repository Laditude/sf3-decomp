/* X1HNSN00.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_0A274 ((s32 (*)())0x0600A274)
#define s1st_15620 ((s32 (*)())0x06015620)
#define s1st_15650 ((s32 (*)())0x06015650)
#define s1st_1568A ((s32 (*)())0x0601568A)
#define s1st_A234 ((s32 (*)())0x0600A234)
#define s1st_sin ((s32 (*)())0x06005804)
#define x006_light_set_vector ((s32 (*)())0x06043E44)
#define f_0605F974 ((s32 (*)())0x0605F974)
void f_0605E0CC(void);
void f_0605E2D0(void);
void f_0605E328(void);
void f_0605F6FC(void);

ORIG(0x0605E0CC) void f_0605E0CC(void)
{
  (*(volatile s16 *)0x0605FE04) = (*(volatile s16 *)0x0605FE04) + 1;
  x006_light_set_vector
            ((int)*(short *)((*(volatile u32 *)0x06060AF0) + 0x48) << 0x10,
             (int)*(short *)((*(volatile u32 *)0x06060AF0) + 0x46) << 0x10,(*(volatile s32 *)0x0605FE0C));
  (*(volatile s32 *)0x0605FE08) = (*(volatile s32 *)0x0605FE08) + 0x2666;
  (*(volatile s32 *)0x0605FE0C) = (*(volatile s32 *)0x0605FE0C) + 0x6666;
  if ((int)0x75300000 < (*(volatile s32 *)0x0605FE08)) {
    (*(volatile s32 *)0x0605FE08) = 0;
  }
  if ((int)0x75300000 < (*(volatile s32 *)0x0605FE0C)) {
    (*(volatile s32 *)0x0605FE0C) = 0;
  }
  f_0605F974(0xcccc);
  return;
}

ORIG(0x0605E2D0) void f_0605E2D0(void)
{
  undefined4 *puVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  int iVar4;
  
  s1st_A234(0,(*(volatile s32 *)0x0605FE38));
  (*(volatile s32 *)0x0605FE38) = (*(volatile s32 *)0x0605FE38) - 0x60000;
  if (0 < (*(volatile s32 *)0x0605FE38)) {
    (*(volatile s32 *)0x0605FE38) = 0;
  }
  iVar4 = 0;
  puVar1 = (undefined4 *)0x605fef0;
  puVar3 = (undefined4 *)&(*(volatile u32 *)0x0605FEF8);
  puVar2 = (undefined4 *)&(*(volatile u32 *)0x0605FEF4);
  do {
    *puVar1 = 0;
    *puVar2 = 0;
    *puVar3 = 0;
    puVar3 = puVar3 + 3;
    puVar2 = puVar2 + 3;
    iVar4 = iVar4 + 1;
    puVar1 = puVar1 + 3;
  } while (iVar4 < 0x100);
  return;
}

ORIG(0x0605E328) void f_0605E328(void)
{
  uint uVar1;
  undefined4 pipe_r0;
  uint uVar2;
  ushort *puVar3;
  
  puVar3 = (ushort *)0x25f00400;
  uVar2 = 0;
  do {
    if ((int)uVar2 < 0x84) {
      (*(volatile s16 *)0x0605FE44) = 0x1e - ((short)((ulonglong)((longlong)(int)uVar2 * 0x2aaaaaab) >> 0x20) +
                            (ushort)((uVar2 & 0x80000000) != 0));
    }
    else {
      (*(volatile s16 *)0x0605FE44) = 8;
    }
    uVar2 = uVar2 + 1;
    uVar1 = (int)(*(volatile s16 *)0x0605FE44) & 0x1f;
    *puVar3 = (ushort)(uVar1 << 10) | (ushort)(uVar1 << 5) | (ushort)uVar1 | 0x8000;
    puVar3 = puVar3 + 1;
  } while ((int)uVar2 < 0x100);
  pipe_r0 = ((s32 (*)())s1st_dma_copy)(0x25e59000,0x605fef0,0xc00);
  return;
}

ORIG(0x0605F6FC) void f_0605F6FC(void)
{
  int iVar1;
  int iVar2;
  int a1;
  
  s1st_15620();
  s1st_1568A(0);
  s1st_slLookAt(0x6023ae0,0x6023ad0,(int)(*(volatile s16 *)0x06023A1C));
  iVar1 = s1st_sin((int)(*(volatile s16 *)0x0605FE4A));
  iVar1 = s1st_slMulFX(iVar1,0x18000);
  iVar2 = s1st_sin((int)(*(volatile s16 *)0x0605FE48));
  iVar2 = s1st_slMulFX(iVar2,0x19999);
  s1st_slTranslate(0,iVar2,iVar1);
  s1st_0A274(0x6060c40);
  s1st_1568A(0);
  s1st_slLookAt(0x6023ae0,0x6023ad0,(int)(*(volatile s16 *)0x06023A1C));
  iVar1 = s1st_sin((s16)((int)(short)((*(volatile s16 *)0x0605FE4A) + 0x8000)));
  iVar1 = s1st_slMulFX(iVar1,0x18000);
  iVar2 = s1st_sin((s16)((int)(short)((*(volatile s16 *)0x0605FE48) + 0x8000)));
  iVar2 = s1st_slMulFX(iVar2,0x19999);
  s1st_slTranslate(0,iVar2,iVar1);
  s1st_0A274(0x6060c70);
  s1st_1568A(0);
  s1st_slLookAt(0x6023ae0,0x6023ad0,(int)(*(volatile s16 *)0x06023A1C));
  iVar1 = x002_flag_test(0x2a0);
  if (iVar1 == 0) {
    iVar1 = s1st_sin((int)(*(volatile s16 *)0x0605FE4A));
    iVar2 = s1st_slMulFX(iVar1,0x18000);
    iVar1 = s1st_sin((int)(*(volatile s16 *)0x0605FE48));
    a1 = s1st_slMulFX(iVar1,0x19999);
    iVar1 = 0;
  }
  else {
    iVar1 = s1st_sin((int)(*(volatile s16 *)0x0605FE4A));
    iVar2 = s1st_slMulFX(iVar1,0x18000);
    iVar1 = s1st_sin((int)(*(volatile s16 *)0x0605FE48));
    a1 = s1st_slMulFX(iVar1,0x19999);
    iVar1 = (*(volatile u32 *)0x0605FE4C);
  }
  s1st_slTranslate(iVar1,a1,iVar2);
  s1st_0A274(0x6060ca0);
  s1st_15650();
  (*(volatile s16 *)0x0605FE48) = (*(volatile s16 *)0x0605FE48) + 0x2d8;
  (*(volatile s16 *)0x0605FE4A) = (*(volatile s16 *)0x0605FE4A) + 0x2d8;
  return;
}

