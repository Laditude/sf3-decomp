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

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
undefined4 f_0605E06C(void);
void f_0605E950(void);

ORIG(0x0605E06C) undefined4 f_0605E06C(void)
{
  short sVar1;
  int iVar2;
  code *pcVar3;
  
  x002_cutscene_begin();
  sVar1 = *(short *)((*(volatile u32 *)0x0602A054) + 0x12);
  if (sVar1 == 1) {
    pcVar3 = (code *)0x605e950;
  }
  else if (sVar1 == 4) {
    iVar2 = x002_flag_test(0xc60);
    if (iVar2 != 0) goto LAB_0605e0ae;
    x002_flag_set(0xc60);
    pcVar3 = (code *)0x605e230;
  }
  else {
    if (sVar1 != 5) goto LAB_0605e0ae;
    pcVar3 = (code *)0x605e6c0;
  }
  (*pcVar3)();
LAB_0605e0ae:
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E950) void f_0605E950(void)
{
  dword dVar1;
  dword dVar2;
  int in_r7;
  int unaff_r12;
  int in_pr;
  
  dVar2 = 0x20000;
  x012_unit_path_to_partial(7,0x40000,0x20000,in_r7,in_pr,unaff_r12);
  dVar1 = 0x60620f4;
  x012_path_dirs(7,0x60620f4,dVar2,in_r7,in_pr,unaff_r12);
  x012_ai_return_home(7,dVar1,dVar2,in_r7,in_pr);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x012_path_dirs(7,0x60620c0,dVar2,in_r7,in_pr,unaff_r12);
  x012_e36(7,2);
  dVar2 = 0x4c00000;
  dVar1 = 0x4a00000;
  x012_AI(7,0x4a00000,0x4c00000,in_r7,in_pr);
  x012_ai_return_home(7,dVar1,dVar2,in_r7,in_pr);
  x012_unit_slot_flags(7);
  x012_e36(7,2);
  x012_AI(7,0x5700000,0x4f00000,in_r7,in_pr);
  x012_unit_slot_flags(7);
  x012_e36(7,1);
  x012_e36(7,2);
  x012_AI(7,0x5d00000,0x5500000,in_r7,in_pr);
  x012_unit_slot_flags(7);
  x012_e36(7,1);
  x012_e36(7,2);
  x012_AI(7,0x5f00000,0x5b00000,in_r7,in_pr);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 3;
  return;
}

