/* X1BTL96.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605F990 ((s32 (*)())0x0605F990)
#define f_0605FB58 ((s32 (*)())0x0605FB58)
int f_0605E06C(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
undefined4 f_0605E0C4(void);

ORIG(0x0605E06C) int f_0605E06C(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0xc63);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0xa2b;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0xa2c;
  }
  x012_e19(-1,0x80,param_3,param_4);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E0C4) undefined4 f_0605E0C4(void)
{
  int iVar1;
  code *pcVar2;
  undefined4 uVar3;
  
  x002_cutscene_begin();
  (*(volatile u8 *)0x060B8C53) = 0x11;
  (*(volatile u8 *)0x060B83DE) = 0x12;
  (*(volatile u8 *)0x060B83DF) = 0x12;
  (*(volatile u8 *)0x060B83E0) = 0x12;
  (*(volatile u8 *)0x060B83E1) = 0x12;
  (*(volatile u8 *)0x060B83E2) = 0x12;
  (*(volatile u8 *)0x060B83E3) = 0x12;
  f_0605FB58(0xfffffffe,0x10000000,0x10000000);
  iVar1 = x002_flag_test(0xc62);
  if ((iVar1 != 0) && (iVar1 = x002_flag_test(0xc63), iVar1 != 0)) {
    (*(volatile u8 *)0x060B7141) = 0;
    (*(volatile u8 *)0x060B71C1) = 0;
    (*(volatile u8 *)0x060B7241) = 0;
    (*(volatile u8 *)0x060B713F) = 0;
    (*(volatile u8 *)0x060B723F) = 0;
    (*(volatile u8 *)0x060B713D) = 0;
    (*(volatile u8 *)0x060B71BD) = 0;
    (*(volatile u8 *)0x060B723D) = 0;
    (*(volatile u8 *)0x060B88A0) = 0x3a;
    (*(volatile u8 *)0x060B88E0) = 0x3a;
    (*(volatile u8 *)0x060B8920) = 0x3a;
    (*(volatile u8 *)0x060B889F) = 0x3a;
    (*(volatile u8 *)0x060B891F) = 0x3a;
    (*(volatile u8 *)0x060B889E) = 0x3a;
    (*(volatile u8 *)0x060B88DE) = 0x3a;
    (*(volatile u8 *)0x060B891E) = 0x3a;
  }
  iVar1 = x002_flag_test(0xc63);
  if (iVar1 == 0) {
    iVar1 = x002_flag_test(0xc62);
    if (iVar1 == 0) {
      iVar1 = f_0605F990(0x3b);
      *(undefined1 *)(iVar1 + 0x5c) = 0;
      uVar3 = 0x39;
    }
    else {
      iVar1 = f_0605F990(0x3b);
      *(undefined1 *)(iVar1 + 0x5c) = 0;
      uVar3 = 0x3a;
    }
  }
  else {
    iVar1 = f_0605F990(0x39);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    uVar3 = 0x3a;
  }
  iVar1 = f_0605F990(uVar3);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 4) {
    iVar1 = x002_flag_test(0xc61);
    if (iVar1 != 0) goto LAB_0605e1d6;
    x002_flag_set(0xc61);
    pcVar2 = (code *)0x605e3b0;
  }
  else {
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 5) goto LAB_0605e1d6;
    pcVar2 = (code *)0x605e6cc;
  }
  (*pcVar2)();
LAB_0605e1d6:
  x002_cutscene_end();
  return 0;
}

