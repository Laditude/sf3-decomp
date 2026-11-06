/* X1BTL129.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605E42C ((s32 (*)())0x0605E42C)
#define f_0605FEEC ((s32 (*)())0x0605FEEC)
#define f_06060018 ((s32 (*)())0x06060018)
undefined4 f_0605E260(void);
undefined4 f_0605E298(void);
undefined4 f_0605E4C8(short param_1,int param_2,int param_3,undefined2 *param_4,undefined2 *param_5);
int f_0605E604(short param_1);
undefined4 f_0605E6E4(word param_1,short param_2,short param_3);

ORIG(0x0605E260) undefined4 f_0605E260(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x280);
  if (iVar1 == 0) {
    ((s32 (*)())f_0605E42C)();
    x002_flag_set(0x280);
  }
  return 0;
}

ORIG(0x0605E298) undefined4 f_0605E298(void)
{
  int iVar1;
  int iVar2;
  
  iVar1 = x012_find_boss();
  iVar2 = f_06060018();
  if (iVar2 != 0) {
    iVar1 = x002_get_unit_record(iVar1);
    *(undefined1 *)(iVar1 + 0x99) = 0;
  }
  return 0;
}

ORIG(0x0605E4C8) undefined4 f_0605E4C8(short param_1,int param_2,int param_3,undefined2 *param_4,undefined2 *param_5)
{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = (int)param_1;
  switch(iVar3) {
  case 0x80:
    iVar2 = 0;
    iVar1 = (*(volatile u32 *)0x0602A054);
    if (0 < *(short *)((*(volatile u32 *)0x0602A054) + 0x2a)) {
      do {
        iVar2 = iVar2 + 1;
        if (*(short *)(iVar1 + 0x2c) == iVar3) {
          return 0;
        }
        iVar1 = iVar1 + 2;
      } while (iVar2 < *(short *)((*(volatile u32 *)0x0602A054) + 0x2a));
    }
    iVar3 = x012_ai_strategy_weapon(iVar3,param_2,param_3,(int)param_4,(int)param_5);
    if ((short)iVar3 == 1) {
      return 1;
    }
    break;
  default:
    return 0;
  case 0x84:
    iVar3 = x002_get_unit_record(iVar3);
    if (*(short *)(iVar3 + 0x82) != *(short *)(iVar3 + 0x10)) {
      return 0;
    }
    if (4 < *(byte *)((*(volatile u32 *)0x0602A054) + 0x11f)) {
      return 0;
    }
    break;
  case 0x86:
  case 0x87:
  case 0x88:
    iVar3 = x002_get_unit_record(iVar3);
    if (1 < *(byte *)((*(volatile u32 *)0x0602A054) + 0x11f)) {
      return 0;
    }
    if (*(short *)(iVar3 + 0x82) != *(short *)(iVar3 + 0x10)) {
      return 0;
    }
    iVar3 = x012_AI(0,0,0,0,0);
    if ((short)iVar3 != 0) {
      return 0;
    }
    iVar3 = x002_flag_test(0x200);
    if (iVar3 != 0) {
      return 0;
    }
  }
  *param_4 = 99;
  param_4[3] = 0;
  param_4[4] = 0xffff;
  *param_5 = 0xffff;
  param_5[1] = 0xffff;
  return 1;
}

ORIG(0x0605E604) int f_0605E604(short param_1)
{
  int iVar1;
  short sVar2;
  
  if (param_1 == 0x85) {
    iVar1 = x002_get_unit_record(0x85);
    if (*(byte *)(iVar1 + 0x98) < 0x80) {
      if (*(short *)(iVar1 + 0x82) < 1) {
        if (2 < (*(byte *)(iVar1 + 0x47) & 3)) {
          return 0;
        }
        if (((uint)*(byte *)((*(volatile u32 *)0x0602A054) + 0x11f) +
             (uint)((ulonglong)(uint)*(byte *)((*(volatile u32 *)0x0602A054) + 0x11f) * (ulonglong)(*(volatile u32 *)0x0605E600) >>
                   0x22) * -5 & 0xff) != 0) {
          return 0;
        }
        sVar2 = 0;
        do {
          iVar1 = s1st_rand_n(0x19);
          if (9 < iVar1) {
            return iVar1;
          }
          sVar2 = sVar2 + 1;
        } while (sVar2 < 0x19);
        return 10;
      }
    }
    else {
      iVar1 = x012_AI(2,0,0,0,0);
      if ((short)iVar1 == 1) {
        sVar2 = 0;
        do {
          iVar1 = s1st_rand_n(0x19);
          if (9 < iVar1) {
            return iVar1;
          }
          sVar2 = sVar2 + 1;
        } while (sVar2 < 0x19);
        return 10;
      }
    }
  }
  return 0;
}

ORIG(0x0605E6E4) undefined4 f_0605E6E4(word param_1,short param_2,short param_3)
{
  short sVar2;
  undefined4 uVar1;
  
  if (param_1 == 0x85) {
    sVar2 = f_0605FEEC(3,(int)param_2,(int)param_3);
    uVar1 = 1;
    if (sVar2 == 1) {
      uVar1 = 0;
    }
  }
  else {
    uVar1 = 1;
  }
  return uVar1;
}

