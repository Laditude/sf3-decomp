/* X1BTL210.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605E680 ((s32 (*)())0x0605E680)
undefined4 f_0605E1F4(void);
undefined4 f_0605E2F4(void);
undefined4 f_0605E384(void);
undefined4 f_0605E3A8(void);
undefined4 f_0605E3CC(void);
undefined4 f_060606D8(short param_1);
undefined4 f_06060788(undefined2 param_1,short param_2,short param_3);

ORIG(0x0605E1F4) undefined4 f_0605E1F4(void)
{
  int iVar1;
  
  if (((*(volatile s8 *)0x060610EC) == -1) && (iVar1 = x002_flag_test(0x855), iVar1 != 0)) {
    (*(volatile s8 *)0x060610EC) = *(char *)((*(volatile u32 *)0x0602A054) + 0x11f);
  }
  iVar1 = x002_flag_test(0x213);
  if ((iVar1 == 0) || (iVar1 = x002_flag_test(0x855), iVar1 != 0)) {
    iVar1 = x002_flag_test(0x217);
    if (iVar1 == 0) {
      return 0;
    }
    iVar1 = x002_flag_test(0x856);
    if (iVar1 != 0) {
      return 0;
    }
    if ((int)(*(volatile s8 *)0x060610EC) == (uint)*(byte *)((*(volatile u32 *)0x0602A054) + 0x11f)) {
      return 0;
    }
    iVar1 = x002_get_unit_record(0x80);
    *(undefined1 *)(iVar1 + 0x9a) = 0;
    x002_flag_set(0x10b);
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 999;
  }
  else {
    x002_flag_set(0x854);
    iVar1 = x002_get_unit_record(0x80);
    *(undefined1 *)(iVar1 + 0x9a) = 0xb;
    x002_flag_set(0x10b);
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 999;
  }
  iVar1 = (*(volatile u32 *)0x0602A054);
  *(undefined2 *)((*(volatile u32 *)0x0602A054) + 0x10) = 0x66;
  *(undefined2 *)(iVar1 + 0x12) = 1;
  return 0x3d;
}

ORIG(0x0605E2F4) undefined4 f_0605E2F4(void)
{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  
  iVar1 = x002_get_unit_record(0x80);
  f_0605E680();
  iVar2 = x002_flag_test(0x856);
  uVar3 = 0;
  if ((iVar2 == 0) && (uVar3 = 0, *(short *)(iVar1 + 0x82) == 1)) {
    iVar1 = x002_get_unit_record(0x80);
    *(undefined1 *)(iVar1 + 0x9a) = 0;
    x002_flag_set(0x10b);
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 999;
    iVar1 = (*(volatile u32 *)0x0602A054);
    uVar3 = 0x3d;
    *(undefined2 *)((*(volatile u32 *)0x0602A054) + 0x10) = 0x66;
    *(undefined2 *)(iVar1 + 0x12) = 1;
  }
  return uVar3;
}

ORIG(0x0605E384) undefined4 f_0605E384(void)
{
  x002_flag_set(0x855);
  x002_flag_set(0x856);
  return 0;
}

ORIG(0x0605E3A8) undefined4 f_0605E3A8(void)
{
  x002_flag_clear(0x855);
  x002_flag_clear(0x856);
  return 0;
}

ORIG(0x0605E3CC) undefined4 f_0605E3CC(void)
{
  x002_flag_clear(0x855);
  x002_flag_clear(0x856);
  return 0;
}

ORIG(0x060606D8) undefined4 f_060606D8(short param_1)
{
  bool bVar1;
  undefined4 uVar2;
  int iVar3;
  
  iVar3 = (int)param_1;
  switch(iVar3) {
  case 0x88:
  case 0x89:
    iVar3 = x002_get_unit_record(iVar3);
    if (*(byte *)(iVar3 + 0x98) < 0x80) {
      return 0;
    }
    iVar3 = x002_flag_test(0x215);
    bVar1 = iVar3 == 0;
    break;
  default:
    goto switchD_060606f6_caseD_8a;
  case 0x93:
  case 0x94:
    iVar3 = x002_get_unit_record(iVar3);
    if (*(byte *)(iVar3 + 0x98) < 0x80) {
      return 0;
    }
    iVar3 = x002_get_unit_record(0x91);
    if (0 < *(short *)(iVar3 + 0x82)) {
      return 0;
    }
    iVar3 = x002_get_unit_record(0x92);
    bVar1 = 0 < *(short *)(iVar3 + 0x82);
  }
  uVar2 = 5;
  if (bVar1) {
switchD_060606f6_caseD_8a:
    uVar2 = 0;
  }
  return uVar2;
}

ORIG(0x06060788) undefined4 f_06060788(undefined2 param_1,short param_2,short param_3)
{
  bool bVar1;
  int iVar2;
  
  iVar2 = (int)param_3;
  switch(param_1) {
  case 0x88:
    if ((param_2 == 0x16) && (iVar2 == 0x13)) {
      return 0;
    }
    if ((param_2 == 0x16) && (iVar2 == 0x12)) {
      return 0;
    }
    if ((param_2 == 0x18) && (iVar2 == 0x13)) {
      return 0;
    }
    if ((param_2 == 0x18) && (iVar2 == 0x12)) {
      return 0;
    }
    if (param_2 != 0x15) {
      return 1;
    }
    bVar1 = 4 < (iVar2 - 0x14U & 0xffff);
    break;
  case 0x89:
    if ((param_2 == 0x18) && (iVar2 == 0xf)) {
      return 0;
    }
    if ((param_2 == 0x18) && (iVar2 == 0x10)) {
      return 0;
    }
    if ((param_2 == 0x16) && (iVar2 == 0xf)) {
      return 0;
    }
    if ((param_2 == 0x16) && (iVar2 == 0x10)) {
      return 0;
    }
    if (param_2 != 0x15) {
      return 1;
    }
    bVar1 = 0xe < iVar2;
    break;
  default:
    goto switchD_060607a6_caseD_8a;
  case 0x93:
    if ((param_2 == 6) && (iVar2 == 9)) {
      return 0;
    }
    if ((param_2 == 7) && (iVar2 == 9)) {
      return 0;
    }
    if ((param_2 == 6) && (iVar2 == 0xb)) {
      return 0;
    }
    if ((param_2 == 7) && (iVar2 == 0xb)) {
      return 0;
    }
    if ((iVar2 == 8) && (param_2 < 6)) {
      return 0;
    }
    if (iVar2 != 0xc) {
      return 1;
    }
    bVar1 = 5 < param_2;
    break;
  case 0x94:
    if ((param_2 == 5) && (iVar2 == 0xe)) {
      return 0;
    }
    if ((param_2 == 6) && (iVar2 == 0xe)) {
      return 0;
    }
    if ((param_2 == 5) && (iVar2 == 0x10)) {
      return 0;
    }
    if ((param_2 == 6) && (iVar2 == 0x10)) {
      return 0;
    }
    if ((iVar2 == 0xd) && (param_2 < 6)) {
      return 0;
    }
    if (iVar2 != 0x11) {
      return 1;
    }
    bVar1 = 5 < param_2;
  }
  if (!bVar1) {
    return 0;
  }
switchD_060607a6_caseD_8a:
  return 1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
undefined4 f_0605E3F8(undefined4 param_1,undefined4 param_2,int param_3,int param_4);

ORIG(0x0605E3F8) undefined4 f_0605E3F8(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  dword dVar2;
  
  iVar1 = x002_flag_test(0x855);
  dVar2 = 0x9ab;
  if (iVar1 != 0) {
    dVar2 = 0x9ac;
  }
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = dVar2;
  x012_e19(0x3c,0x80);
  x002_cutscene_end();
  return 0;
}

