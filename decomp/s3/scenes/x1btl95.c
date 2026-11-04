/* X1BTL95.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605E0E0(int *param_1,undefined4 *param_2,undefined4 param_3,int param_4);
void f_0605E1BC(undefined4 *param_1,int param_2);

ORIG(0x0605E0E0) void f_0605E0E0(int *param_1,undefined4 *param_2,undefined4 param_3,int param_4)
{
  undefined *puVar1;
  undefined *puVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 *puVar5;
  int iVar6;
  
  puVar2 = ((u32)0x06070150);
  puVar1 = ((u32)0x0607015C);
  iVar6 = 0;
  puVar5 = param_2;
  if (0 < param_4) {
    do {
      (*(code *)puVar1)(*puVar5,((s32)0x00060000),((s32)0x00030000));
      iVar3 = (*(code *)puVar2)(7);
      if (iVar3 != 0) {
        (*(code *)((u32)0x060701A4))
                  (*puVar5,*(undefined4 *)(iVar3 + 0xc),*(undefined4 *)(iVar3 + 0x14));
      }
      iVar3 = (*(code *)puVar2)(*puVar5);
      *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) & 0xfe;
      (*(code *)((u32)0x0607018C))(*puVar5,*param_1 << 0x10,param_1[1] << 0x10);
      iVar6 = iVar6 + 1;
      param_1 = param_1 + 2;
      puVar5 = puVar5 + 1;
    } while (iVar6 < param_4);
  }
  (*(code *)((u32)0x06070000))(2);
  puVar2 = ((u32)0x060701B0);
  puVar1 = ((u32)0x06070198);
  iVar6 = 0;
  if (0 < param_4) {
    do {
      (*(code *)puVar1)(*param_2);
      iVar3 = (*(code *)((u32)0x06070150))(*param_2);
      *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) | 1;
      (*(code *)puVar2)(*param_2,1);
      (*(code *)((u32)0x06070000))(1);
      uVar4 = *param_2;
      param_2 = param_2 + 1;
      (*(code *)((u32)0x06070210))(uVar4,0);
      iVar6 = iVar6 + 1;
    } while (iVar6 < param_4);
  }
  return;
}

ORIG(0x0605E1BC) void f_0605E1BC(undefined4 *param_1,int param_2)
{
  undefined *puVar1;
  int iVar2;
  undefined4 *puVar3;
  int iVar4;
  
  iVar2 = (*(code *)((u32)0x06070150))(7);
  puVar1 = ((u32)0x060621D8);
  *(undefined4 *)(((u32)0x060621D8) + 4) = *(undefined4 *)(iVar2 + 0xc);
  iVar4 = 0;
  *(undefined4 *)(puVar1 + 8) = *(undefined4 *)(iVar2 + 0x10);
  *(undefined4 *)(puVar1 + 0xc) = *(undefined4 *)(iVar2 + 0x14);
  puVar1 = ((u32)0x06070168);
  puVar3 = param_1;
  if (0 < param_2) {
    do {
      (*(code *)puVar1)(*puVar3,((u32)0x060621D8));
      iVar4 = iVar4 + 1;
      puVar3 = puVar3 + 1;
    } while (iVar4 < param_2);
  }
  (*(code *)((u32)0x06070180))(param_1[iVar4 + -1]);
  (*(code *)((u32)0x06070000))(2);
  return;
}

