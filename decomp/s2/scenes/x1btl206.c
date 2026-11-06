/* X1BTL206.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x007_unit_obj_free ((s32 (*)())0x060545D8)
#define FUN_06070480 ((s32 (*)())0x06070480)
#define f_06060790 ((s32 (*)())0x06060790)
#define f_06062554 ((s32 (*)())0x06062554)
undefined4 f_0605E24C(void);
undefined4 f_0605E7FC(int param_1);
undefined4 f_0605E848(void);
void f_0605E904(void);
void f_0605F084(void);
undefined4 f_0605FA28(undefined1 param_1,int param_2,int param_3);
void f_0605FB30(int param_1,undefined4 param_2,undefined4 param_3,int param_4);
bool f_060619CC(short param_1);
bool f_06061ADC(short param_1);

ORIG(0x0605E24C) undefined4 f_0605E24C(void)
{
  x002_flag_clear(0x815);
  x002_flag_clear(0x816);
  x002_flag_clear(0x817);
  x002_flag_clear(0x818);
  x002_flag_clear(0x819);
  return 0;
}

ORIG(0x0605E7FC) undefined4 f_0605E7FC(int param_1)
{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = x002_flag_test(0x81b);
  uVar2 = 1;
  if (iVar1 == 0) {
    iVar1 = x002_get_unit_record(0x14);
    if (*(short *)(iVar1 + 0x82) < 1) {
      uVar2 = 2;
    }
    else {
      (*(volatile u32 *)0x06065988) = x002_get_unit_record(param_1);
      uVar2 = 0;
    }
  }
  return uVar2;
}

ORIG(0x0605E848) undefined4 f_0605E848(void)
{
  x002_flag_set(0x11a);
  return 0;
}

ORIG(0x0605E904) void f_0605E904(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x2fe);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06065978) = 0;
    (*(volatile u32 *)0x06065974) = 0;
  }
  else {
    (*(volatile u32 *)0x06065978) = 0;
    (*(volatile u32 *)0x06065974) = 0xc00000;
    f_06062554(0x22,6,0x22,0,0xe,4);
    f_06062554(0x22,0x3a,0x22,6,0xe,4);
  }
  (*(volatile u16 *)0x06065A50) = 0;
  (*(volatile u16 *)0x060659B8) = 0;
  (*(volatile u16 *)0x06065970) = 0;
  iVar1 = x002_flag_test(0x815);
  if (iVar1 != 0) {
    f_06060790(0);
  }
  iVar1 = x002_flag_test(0x816);
  if (iVar1 != 0) {
    f_06060790(1);
  }
  iVar1 = x002_flag_test(0x817);
  if (iVar1 != 0) {
    f_06060790(2);
  }
  iVar1 = x002_flag_test(0x818);
  if (iVar1 != 0) {
    f_06060790(3);
  }
  iVar1 = x002_flag_test(0x819);
  if (iVar1 != 0) {
    f_06060790(4);
  }
  return;
}

ORIG(0x0605F084) void f_0605F084(void)
{
  int iVar1;
  uint uVar2;
  int iVar3;
  
  iVar1 = s1st_rand_n(100);
  if (iVar1 < 0x50) {
    uVar2 = s1st_rand16();
    iVar3 = (*(volatile u32 *)0x060659F0) +
            uVar2 + ((int)uVar2 / 0x60 + ((int)uVar2 >> 0x1f) + (uint)((uVar2 & 0x80000000) != 0)) *
                    -0x60 + -0x30;
    uVar2 = s1st_rand16();
    iVar1 = (*(volatile u32 *)0x060659F4) +
            uVar2 + ((int)uVar2 / 0x18 + ((int)uVar2 >> 0x1f) + (uint)((uVar2 & 0x80000000) != 0)) *
                    -0x18 + -0xc;
    uVar2 = s1st_rand16();
    iVar1 = x005_obj_create(0x1186,((*(volatile u32 *)0x06065980) +
                                   uVar2 + ((int)uVar2 / 0x60 + ((int)uVar2 >> 0x1f) +
                                           (uint)((uVar2 & 0x80000000) != 0)) * -0x60 + -0x30) *
                                   0x10000,iVar1 * -0x10000,iVar3 * 0x10000);
    if (iVar1 != 0) {
      x005_obj_set_anim(iVar1,1);
      x005_obj_set_script(iVar1,0x606382c);
      *(undefined1 *)(iVar1 + 0x5d) = 0;
      *(undefined1 *)(iVar1 + 0x61) = 0;
      *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
      *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
      iVar1 = s1st_rand_n(100);
      if (iVar1 < 0x32) {
        s1st_sound_cmd(0x223);
      }
    }
  }
  return;
}

ORIG(0x0605FA28) undefined4 f_0605FA28(undefined1 param_1,int param_2,int param_3)
{
  bool bVar1;
  
  switch(param_1) {
  case 0:
    if (((param_2 - 0x21U < 2) || (param_2 == 0x19)) && (param_3 == 0x2a)) {
      return 1;
    }
    if (param_2 != 0x22) {
      return 0;
    }
    bVar1 = param_3 == 0x2b;
    break;
  case 1:
    if (((param_2 - 0x22U < 2) || (param_2 == 0x24)) && (param_3 == 0x2d)) {
      return 1;
    }
    if (param_2 != 0x23) {
      return 0;
    }
    bVar1 = param_3 == 0x2e;
    break;
  case 2:
    if (((param_2 - 0x2cU < 2) || (param_2 == 0x2e)) && (param_3 == 0x2e)) {
      return 1;
    }
    if ((param_2 == 0x2d) && (param_3 == 0x2d)) {
      return 1;
    }
    if (param_2 != 0x2d) {
      return 0;
    }
    bVar1 = param_3 == 0x2f;
    break;
  case 3:
    if (((param_2 - 0x28U < 2) || (param_2 == 0x2a)) && (param_3 == 0x27)) {
      return 1;
    }
    if ((param_2 == 0x29) && (param_3 == 0x26)) {
      return 1;
    }
    if (param_2 != 0x29) {
      return 0;
    }
    bVar1 = param_3 == 0x28;
    break;
  case 4:
    if (((param_2 - 0x20U < 2) || (param_2 == 0x22)) && (param_3 == 0x23)) {
      return 1;
    }
    if ((param_2 == 0x21) && (param_3 == 0x24)) {
      return 1;
    }
  default:
    goto switchD_0605fa3e_default;
  }
  if (bVar1) {
    return 1;
  }
switchD_0605fa3e_default:
  return 0;
}

ORIG(0x0605FB30) void f_0605FB30(int param_1,undefined4 param_2,undefined4 param_3,int param_4)
{
  int iVar1;
  int in_pr;
  
  x012_ai_strategy_item(param_1,0x10000000,0x10000000,param_4,in_pr);
  FUN_06070480(param_1);
  x007_unit_obj_free(param_1);
  iVar1 = x002_get_unit_record(param_1);
  *(undefined1 *)(iVar1 + 0x99) = 0;
  iVar1 = x002_get_unit_record(param_1);
  *(undefined1 *)(iVar1 + 0x98) = 0;
  return;
}

ORIG(0x060619CC) bool f_060619CC(short param_1)
{
  int iVar1;
  
  switch((int)param_1) {
  case 0x80:
  case 0x81:
    iVar1 = 0x2fe;
    break;
  default:
    goto LAB_06061a66;
  case 0x85:
    iVar1 = x002_flag_test(0x212);
    if ((iVar1 == 0) && (iVar1 = f_06061ADC(0x8d), iVar1 == 0)) {
      iVar1 = f_06061ADC(0x8e);
      goto LAB_06061a58;
    }
    goto LAB_06061a5c;
  case 0x86:
    iVar1 = 0x816;
    break;
  case 0x8d:
  case 0x8e:
    iVar1 = 0x818;
    break;
  case 0x8f:
  case 0x90:
    iVar1 = x002_flag_test(0x2fe);
LAB_06061a58:
    if (iVar1 == 0) {
      return false;
    }
LAB_06061a5c:
    x012_unit_set_ai_mode((s16)((int)param_1),1);
LAB_06061a66:
    return false;
  }
  iVar1 = x002_flag_test(iVar1);
  return iVar1 == 0;
}

ORIG(0x06061ADC) bool f_06061ADC(short param_1)
{
  int iVar1;
  
  iVar1 = x002_get_unit_record((s16)((int)param_1));
  return *(short *)(iVar1 + 0x82) != *(short *)(iVar1 + 0x10);
}

