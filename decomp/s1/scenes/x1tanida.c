/* X1TANIDA.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_nothing ((s32 (*)())0x060111A4)
#define FUN_06014148 ((s32 (*)())0x06014148)
#define FUN_060141b4 ((s32 (*)())0x060141B4)
dword f_0605EA38(void);
dword f_0605EC04(int param_1);
void f_0605EEA0(int param_1);

ORIG(0x0605EA38) dword f_0605EA38(void)
{
  bool bVar1;
  dword dVar2;
  int iVar3;
  dword dVar4;
  
  dVar4 = 0;
  dVar2 = 0x6053500;
  iVar3 = 0;
  do {
    if (*(dword *)(dVar2 + 0x1c) == 0x7fffffff) {
      bVar1 = dVar2 == 0;
      dVar4 = dVar2;
      goto LAB_0605ea5c;
    }
    iVar3 = iVar3 + 1;
    dVar2 = dVar2 + 0x24;
  } while (iVar3 < 0x60);
  bVar1 = true;
LAB_0605ea5c:
  if (bVar1) {
    s1st_nothing();
  }
  return dVar4;
}

ORIG(0x0605EC04) dword f_0605EC04(int param_1)
{
  code *pcVar1;
  dword dVar2;
  int iVar3;
  
  if (param_1 < 0x4000) {
    pcVar1 = (code *)0x605eb40;
    iVar3 = (int)(short)param_1;
  }
  else {
    iVar3 = param_1 + -0x4000;
    pcVar1 = (code *)0x605eb98;
  }
  dVar2 = (*pcVar1)(iVar3);
  if (dVar2 == 0) {
    FUN_06014148(0x605ebe8,10,10);
    FUN_060141b4(param_1,10,0xb);
    dVar2 = 0x605fc90;
  }
  return dVar2;
}

ORIG(0x0605EEA0) void f_0605EEA0(int param_1)
{
  int *piVar1;
  int *piVar2;
  int iVar3;
  int *piVar4;
  int iVar5;
  
  piVar1 = (int *)0x6060bc0;
  iVar5 = (int)(short)((ushort)((uint)(*(volatile s32 *)0x0605F478) >> 0x10) & 0x1ff);
  (*(volatile s32 *)0x0605F478) = (*(volatile s32 *)0x0605F478) + param_1;
  iVar3 = 0;
  piVar4 = (int *)0x6023804;
  piVar2 = (int *)(iVar5 * 4 + 0x60613c0);
  do {
    iVar5 = iVar5 + 1;
    *piVar1 = *piVar4 + *piVar2;
    piVar1 = piVar1 + 1;
    piVar2 = piVar2 + 1;
    if (0x1ff < iVar5) {
      iVar5 = 0;
      piVar2 = (int *)0x60613c0;
    }
    iVar3 = iVar3 + 1;
    piVar4 = piVar4 + 1;
  } while (iVar3 < 0x200);
  return;
}

