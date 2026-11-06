/* X1BTL213.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_06060984 ((s32 (*)())0x06060984)
undefined4 f_0605E204(void);
undefined4 f_0605E224(void);
undefined4 f_060607A0(short param_1);
bool f_060607E0(short param_1);
undefined4 f_060608D0(void);
undefined1 f_060608F4(undefined2 *param_1,int param_2,int param_3);

ORIG(0x0605E204) undefined4 f_0605E204(void)
{
  x002_force_nibble_set(0x1c,0);
  x002_force_party_resize(0xc);
  return 0;
}

ORIG(0x0605E224) undefined4 f_0605E224(void)
{
  x002_force_nibble_set(0x1c,0);
  x002_force_party_resize(0xc);
  return 0;
}

ORIG(0x060607A0) undefined4 f_060607A0(short param_1)
{
  int iVar1;
  
  if ((param_1 == 0x8b) && (iVar1 = x002_get_unit_record(7), *(byte *)(iVar1 + 0x98) < 0x80)) {
    x012_unit_set_ai_mode(0x8b,1);
  }
  return 0;
}

ORIG(0x060607E0) bool f_060607E0(short param_1)
{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = (int)param_1;
  switch(iVar1) {
  case 0x82:
  case 0x92:
  case 0x93:
    iVar1 = x002_get_unit_record(iVar1);
    if (*(byte *)(iVar1 + 0x98) < 0x80) {
      return false;
    }
    uVar2 = 4;
    break;
  default:
    return false;
  case 0x8e:
  case 0x8f:
    iVar1 = x002_get_unit_record(iVar1);
    if (*(byte *)(iVar1 + 0x98) < 0x80) {
      return false;
    }
    uVar2 = 3;
    break;
  case 0x90:
  case 0x91:
    iVar1 = x002_get_unit_record(iVar1);
    if (*(byte *)(iVar1 + 0x98) < 0x80) {
      return false;
    }
    uVar2 = 5;
  }
  iVar1 = f_06060984(uVar2,0x1f);
  return iVar1 == 1;
}

ORIG(0x060608D0) undefined4 f_060608D0(void)
{
  x002_flag_set(0x139);
  return 1;
}

ORIG(0x060608F4) undefined1 f_060608F4(undefined2 *param_1,int param_2,int param_3)
{
  int iVar1;
  undefined1 uVar2;
  
  iVar1 = x002_get_unit_record(7);
  uVar2 = 0;
  if (0x7f < *(byte *)(iVar1 + 0x98)) {
    iVar1 = x002_flag_test(0x210);
    if (((iVar1 == 0) && (iVar1 = x002_flag_test(0x211), iVar1 == 0)) &&
       (iVar1 = x002_flag_test(0x216), iVar1 == 0)) {
      return 0;
    }
    iVar1 = x012_unit_place(0x1f,param_2,param_3,1);
    uVar2 = 0;
    if ((short)iVar1 == 1) {
      *param_1 = 0x1f;
      param_1[1] = 0xffff;
      uVar2 = 1;
    }
  }
  return uVar2;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
undefined4 f_0605E24C(undefined4 param_1,undefined4 param_2,int param_3,int param_4);

ORIG(0x0605E24C) undefined4 f_0605E24C(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  dword dVar2;
  
  iVar1 = x002_flag_test(0x280);
  dVar2 = 0x9a0;
  if (iVar1 != 0) {
    dVar2 = 0x9a1;
  }
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = dVar2;
  x012_e19(0x3c,0x80);
  x002_cutscene_end();
  return 0;
}

