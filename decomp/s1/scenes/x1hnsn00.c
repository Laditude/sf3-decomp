/* X1HNSN00.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#include "map_header.h"   /* MAPHDR_S12: the header offsets the original code names, on the converted maps (wtr1) */

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_0A274 ((s32 (*)())FN1ST(0x0600A274))
#define s1st_15620 ((s32 (*)())0x06015620)
#define s1st_15650 ((s32 (*)())0x06015650)
#define s1st_1568A ((s32 (*)())0x0601568A)
#define s1st_A234 ((s32 (*)())0x0600A234)
#define s1st_sin ((s32 (*)())FN1ST(0x06005804))
#define x006_light_set_vector ((s32 (*)())0x06043E44)
#define f_0605F974 ((s32 (*)())FN(0x0605F974))
void f_0605E0CC(void);
void f_0605E2D0(void);
void f_0605E328(void);
void f_0605F6FC(void);

ORIG(0x0605E0CC) void f_0605E0CC(void)
{
  (*(volatile s16 *)0x0605FE04) = (*(volatile s16 *)0x0605FE04) + 1;
  x006_light_set_vector
            ((int)*(short *)((*(volatile u32 *)0x06060AF0) + MAPHDR_S12(0x48)) << 0x10,
             (int)*(short *)((*(volatile u32 *)0x06060AF0) + MAPHDR_S12(0x46)) << 0x10,(*(volatile s32 *)0x0605FE0C));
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

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_09D0C ((s32 (*)())FN1ST(0x06009D0C))
#define s1st_CD5C ((s32 (*)())FN1ST(0x0600CD5C))
#define s1st_D108 ((s32 (*)())FN1ST(0x0600D108))
#define s1st_DEC0 ((s32 (*)())FN1ST(0x0600DEC0))
#define s1st_E580 ((s32 (*)())FN1ST(0x0600E580))
#define s1st_E590 ((s32 (*)())FN1ST(0x0600E590))
#define x003_dim ((s32 (*)())0x060369BC)
#define x006_set_hooks ((s32 (*)())0x06043D24)
#define f_0605ECE4 ((s32 (*)())FN(0x0605ECE4))
#define f_0605ED64 ((s32 (*)())FN(0x0605ED64))
#define f_0605F908 ((s32 (*)())FN(0x0605F908))
void f_0605E074(uint param_1);
void f_0605E148(void);
undefined4 f_0605E3A8(void);

ORIG(0x0605E074) void f_0605E074(uint param_1)
{
  int unaff_gbr = (int)(__builtin_thread_pointer());
  
  *(uint *)(unaff_gbr + 0x168) = param_1 >> 1 | 0x80000000;
  return;
}

ORIG(0x0605E148) void f_0605E148(void)
{
  word wVar1;
  ushort *puVar2;
  int iVar3;
  word *pwVar4;
  
  (*(char *volatile *)0x06060AF0) = (char *)*(*(u32 *volatile *)0x00290000);
  if ((((int)*(*(char *volatile *)0x06060AF0) & 2U) == 0) || (((int)*(*(char *volatile *)0x06060AF0) & 0x80U) != 0)) {
    (*(volatile u32 *)0x0605FEE4) = 0x29210c;
    (*(volatile u16 *)0x0605FEE0) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)0x0605FEE4) = 0x60a000c;
    (*(volatile u16 *)0x0605FEE0) = (*(volatile s16 *)0x060A0008);
  }
  f_0605ECE4();
  f_0605ED64(0x605fdc8);
  f_0605F908(0x106,0xc0000);
  x006_set_hooks(0x605fe10);
  s1st_E580(0);
  s1st_E590(3);
  pwVar4 = (word *)0x25e59c00;
  f_0605E074(0x25e59c00);
  s1st_set_sys_byte(5,0xf);
  s1st_set_sys_byte(1,0x17);
  s1st_set_sys_byte(-7,0xf);
  iVar3 = 0;
  wVar1 = 0x200;
  do {
    *pwVar4 = wVar1;
    pwVar4 = pwVar4 + 1;
    iVar3 = iVar3 + 1;
    wVar1 = wVar1 + 1;
  } while (iVar3 < 0x100);
  (*(volatile s16 *)0x060FFDA0) = (*(volatile s16 *)0x060FFDA0) & 0xc8ff | 0x3024;
  x003_dim();
  s1st_09D0C(1,3);
  s1st_DEC0(1);
  s1st_CD5C(1);
  iVar3 = 0;
  puVar2 = *(ushort **)((*(char *volatile *)0x06060AF0) + 0x40);
  do {
    iVar3 = iVar3 + 1;
    *puVar2 = *puVar2 | 0x8000;
    puVar2 = puVar2 + 1;
  } while (iVar3 < 0x100);
  s1st_dma_copy(0x25f00a00,*(int *)((*(char *volatile *)0x06060AF0) + 0x40),0x200);
  s1st_D108(1,2);
  (*(volatile u16 *)0x06060CD0) = 0x26c;
  (*(volatile u16 *)0x06060C34) = 2000;
  return;
}

ORIG(0x0605E3A8) undefined4 f_0605E3A8(void)
{
  f_0605E148();
  s1st_task_add(FN(0x0605EDD4),0x100);
  s1st_task_add(FN(0x0605E2D0),0x100);
  s1st_task_add(FN(0x0605F9D4),10);
  s1st_task_add(FN(0x0605E328),10);
  return 0;
}

