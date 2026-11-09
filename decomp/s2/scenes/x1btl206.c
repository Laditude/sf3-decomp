/* X1BTL206.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x007_unit_obj_free ((s32 (*)())0x060545D8)
#define FUN_06070480 ((s32 (*)())0x06070480)
#define f_06060790 ((s32 (*)())FN(0x06060790))
#define f_06062554 ((s32 (*)())FN(0x06062554))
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
  
  x012_ai_strategy_item(param_1,0x10000000,0x10000000,param_4);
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

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_09ADC ((s32 (*)())0x06009ADC)
#define s1st_0A274 ((s32 (*)())0x0600A274)
#define s1st_15620 ((s32 (*)())0x06015620)
#define s1st_15650 ((s32 (*)())0x06015650)
#define s1st_1568A ((s32 (*)())0x0601568A)
#define s1st_C91C ((s32 (*)())0x0600C91C)
#define s1st_CC60 ((s32 (*)())0x0600CC60)
#define s1st_cos ((s32 (*)())0x060057E0)
#define x005_camera_shake ((s32 (*)())0x0603CAB0)
#define FUN_060703e4 ((s32 (*)())0x060703E4)
#define f_0605EA90 ((s32 (*)())FN(0x0605EA90))
#define f_0605F1B0 ((s32 (*)())FN(0x0605F1B0))
#define f_0606179C ((s32 (*)())FN(0x0606179C))
#define f_06061834 ((s32 (*)())FN(0x06061834))
#define f_060618AC ((s32 (*)())FN(0x060618AC))
#define f_06061DA0 ((s32 (*)())FN(0x06061DA0))
#define f_06062470 ((s32 (*)())FN(0x06062470))
#undef f_06060790
undefined4 f_0605E29C(void);
undefined4 f_0605E870(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
void f_0605EAF8(void);
void f_0605ED34(void);
void f_0605EF20(int param_1,int param_2);
void f_0605F724(int param_1);
void f_0605FB88(void);
void f_060603B8(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6);
bool f_06060594(int param_1,int param_2,int param_3,int param_4,undefined4 param_5,int param_6, int param_7);
__attribute__((optimize("no-tree-switch-conversion,no-jump-tables"))) void f_06060790(int param_1_in);

ORIG(0x0605E29C) undefined4 f_0605E29C(void)
{
  bool bVar1;
  word *pwVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;

  iVar3 = x002_flag_test(0x2fe);
  if (iVar3 != 0) {
    iVar3 = x002_get_unit_record(0x91);
    *(undefined1 *)(iVar3 + 0xa5) = 1;
  }
  bVar1 = false;
  x002_flag_set(0x2ff);
  iVar3 = 1;
  do {
    iVar4 = x002_get_unit_record(iVar3 + 0x80);
    iVar3 = iVar3 + 1;
    if (0 < *(short *)(iVar4 + 0x82)) {
      bVar1 = true;
      break;
    }
  } while (iVar3 < 0x11);
  if (!bVar1) {
    x002_flag_clear(0x2ff);
  }
  s1st_debug_print(0x605e28c,0x13,0xf);
  iVar3 = x002_flag_test(0x210);
  s1st_debug_print_dec(iVar3,0x13,0x10);
  iVar3 = x002_flag_test(0x211);
  s1st_debug_print_dec(iVar3,0x13,0x11);
  iVar3 = x002_flag_test(0x212);
  s1st_debug_print_dec(iVar3,0x13,0x12);
  iVar3 = x002_flag_test(0x213);
  s1st_debug_print_dec(iVar3,0x13,0x13);
  iVar3 = x002_flag_test(0x214);
  s1st_debug_print_dec(iVar3,0x13,0x14);
  iVar3 = x002_flag_test(0x815);
  if ((iVar3 == 0) && (iVar3 = x002_flag_test(0x210), iVar3 != 0)) {
    ((s32 (*)())f_060603B8)(0x6062ac8,0x6062afc,0x6062b38,0x6062cf4,0x6062bc0,0x6062d34);
    pwVar2 = (*(s16 *volatile *)0x0603CA80);
    *(*(s16 *volatile *)0x0603CA80) = 0xe000;
    pwVar2[1] = 0x94a6;
    *(*(u16 *volatile *)0x0603CA20) = *pwVar2;
    pwVar2 = (*(s16 *volatile *)0x0603CA80);
    (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
    *(dword *)(pwVar2 + 2) = 0xfce00000;
    *(*(u32 *volatile *)0x0603CA2C) = 0xfce00000;
    x012_list_targets_for(0x4520000,0xffe00000,0x5500000,0);
    iVar3 = ((s32 (*)())f_06060594)((s16)0xffffa000,0x6062c48,0x450,0x10,0x550,0,0x815);
    if (iVar3 == 0) goto LAB_0605e454;
LAB_0605e72c:
    iVar3 = x012_region_triggers_round(0x14);
    *(undefined1 *)(iVar3 + 0x5c) = 0;
    iVar3 = x012_ai_strategy_magic();
    iVar4 = *(int *)(iVar3 + 0x14);
    iVar3 = x012_ai_strategy_magic();
    x012_AI(0x14,*(int *)(iVar3 + 0xc),iVar4);
    uVar5 = 2;
  }
  else {
LAB_0605e454:
    iVar3 = x002_flag_test(0x816);
    if ((iVar3 == 0) && (iVar3 = x002_flag_test(0x211), iVar3 != 0)) {
      ((s32 (*)())f_060603B8)(0x6062d74,0x6062da8,0x6062de4,0x6062fa0,0x6062e6c,0x6062fe0);
      pwVar2 = (*(s16 *volatile *)0x0603CA80);
      *(*(s16 *volatile *)0x0603CA80) = 0xe000;
      pwVar2[1] = 0x94a6;
      *(*(u16 *volatile *)0x0603CA20) = *pwVar2;
      pwVar2 = (*(s16 *volatile *)0x0603CA80);
      (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
      *(dword *)(pwVar2 + 2) = 0xfda80000;
      *(*(u32 *volatile *)0x0603CA2C) = 0xfda80000;
      x012_list_targets_for(0x4700000,0x0,0x5b00000,0);
      iVar3 = ((s32 (*)())f_06060594)((s16)0xffffb000,0x6062ef4,0x470,-0x10,0x5b0,1,0x816);
      if (iVar3 != 0) goto LAB_0605e72c;
    }
    iVar3 = x002_flag_test(0x817);
    if ((iVar3 == 0) && (iVar3 = x002_flag_test(0x212), iVar3 != 0)) {
      ((s32 (*)())f_060603B8)(0x6063020,0x6063054,0x6063090,0x606324c,0x6063118,0x606328c);
      pwVar2 = (*(s16 *volatile *)0x0603CA80);
      *(*(s16 *volatile *)0x0603CA80) = 0xe000;
      pwVar2[1] = 0x6ab4;
      *(*(u16 *volatile *)0x0603CA20) = *pwVar2;
      pwVar2 = (*(s16 *volatile *)0x0603CA80);
      (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
      *(dword *)(pwVar2 + 2) = 0xfe0c0000;
      *(*(u32 *volatile *)0x0603CA2C) = 0xfe0c0000;
      x012_list_targets_for(0x5b00000,0xffe00000,0x5d00000,0);
      iVar3 = ((s32 (*)())f_06060594)((s16)0xffff9df4,0x60631a0,0x5b0,0x10,0x5d0,2,0x817);
      if (iVar3 != 0) goto LAB_0605e72c;
    }
    iVar3 = x002_flag_test(0x818);
    if ((iVar3 == 0) && (iVar3 = x002_flag_test(0x213), iVar3 != 0)) {
      ((s32 (*)())f_060603B8)(0x60632cc,0x6063300,0x606333c,0x60634f8,0x60633c4,0x6063538);
      pwVar2 = (*(s16 *volatile *)0x0603CA80);
      *(*(s16 *volatile *)0x0603CA80) = 0xe000;
      pwVar2[1] = 0x7d30;
      *(*(u16 *volatile *)0x0603CA20) = *pwVar2;
      pwVar2 = (*(s16 *volatile *)0x0603CA80);
      (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
      *(dword *)(pwVar2 + 2) = 0xfce00000;
      *(*(u32 *volatile *)0x0603CA2C) = 0xfce00000;
      x012_list_targets_for(0x5300000,0xffe00000,0x4f00000,0);
      iVar3 = ((s32 (*)())f_06060594)((s16)0xffffa944,0x606344c,0x530,0x10,0x4f0,3,0x818);
      if (iVar3 != 0) goto LAB_0605e72c;
    }
    iVar3 = x002_flag_test(0x819);
    if ((iVar3 == 0) && (iVar3 = x002_flag_test(0x214), iVar3 != 0)) {
      ((s32 (*)())f_060603B8)(0x6063578,0x60635ac,0x60635e8,0x60637ac,0x6063670,0x60637ec);
      pwVar2 = (*(s16 *volatile *)0x0603CA80);
      *(*(s16 *volatile *)0x0603CA80) = 0xe000;
      pwVar2[1] = 0x94a6;
      *(*(u16 *volatile *)0x0603CA20) = *pwVar2;
      pwVar2 = (*(s16 *volatile *)0x0603CA80);
      (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
      *(dword *)(pwVar2 + 2) = 0xfce00000;
      *(*(u32 *volatile *)0x0603CA2C) = 0xfce00000;
      x012_list_targets_for(0x4300000,0x0,0x4700000,0);
      iVar3 = ((s32 (*)())f_06060594)((s16)0xffffa000,0x60636f8,0x430,-0x10,0x470,4,0x819);
      if (iVar3 != 0) goto LAB_0605e72c;
    }
    iVar3 = x002_flag_test(0x2fe);
    uVar5 = 0;
    if (iVar3 == 0) {
      iVar3 = x002_flag_test(0x215);
      uVar5 = 0;
      if (iVar3 != 0) {
        ((s32 (*)())f_0605FB88)();
        x002_flag_set(0x2fe);
        ((s32 (*)())f_0605E904)(0);
        uVar5 = 0;
      }
    }
  }
  return uVar5;
}

ORIG(0x0605E870) undefined4 f_0605E870(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  /* funcdiff: --steps 2000000 */  /* cutscene with waits: both versions run to the step limit at different places */
  int iVar1;
  dword dVar2;
  
  int id;

  dVar2 = 0x9f9;
  for (id = 0x210; id < 0x216; id++) {
    iVar1 = x002_flag_test(id);
    if (iVar1 != 0) {
      dVar2 = dVar2 + 1;
      break;
    }
  }
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = dVar2;
  x012_e19(0x3c,0x80);
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605EAF8) void f_0605EAF8(void)
{
  u32 pipe_frame[14];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  char *pcVar3;
  short sVar4;
  dword a0;
  int *piVar5;
  ushort *puVar6;
  int *piVar7;
  int *piVar8;
  short *psVar9;
  
  f_0605ED34();
  (*(int *)((u8 *)pipe_frame + 0x20)) = *(short *)((*(volatile u32 *)0x06065A98) + 0x10) * 0x20000;
  iVar1 = s1st_slAtan((*(volatile u32 *)0x06023AE8) - (*(volatile u32 *)0x06023AD8),(*(volatile u32 *)0x06023AE0) - (*(volatile u32 *)0x06023AD0));
  (*(int *)((u8 *)pipe_frame + 0x1C)) = (int)(short)iVar1;
  iVar1 = 0;
  pcVar3 = ((char *)((u8 *)pipe_frame + 0x14));
  sVar4 = 0;
  do {
    *pcVar3 = (ushort)((sVar4 - (short)(*(int *)((u8 *)pipe_frame + 0x1C))) + 0x4cccU) < 0x9999;
    sVar4 = sVar4 + 0x2000;
    iVar1 = iVar1 + 1;
    pcVar3 = pcVar3 + 1;
  } while (iVar1 < 8);
  s1st_15620();
  s1st_09ADC((int)*(short *)((*(volatile u32 *)0x06065A98) + 0x30));
  piVar5 = (*(volatile u32 *)0x06065A94);
  if ((*(volatile u32 *)0x06065A94) < 0x6000000) {
    piVar5 = (int *)((uint)(*(volatile u32 *)0x06065A94) | 0x20000000);
  }
  iVar1 = (int)(*(volatile s16 *)0x06065A90);
  if (iVar1 != 0) {
    (*(short * *)((u8 *)pipe_frame + 0x24)) = &(*(short *)((u8 *)pipe_frame + 0xE));
    puVar6 = (ushort *)((int)piVar5 + 0x3a);
    (*(undefined2 * *)((u8 *)pipe_frame + 0x28)) = (undefined2 *)((int)piVar5 + 0x2a);
    (*(int * *)((u8 *)pipe_frame + 0x2C)) = piVar5 + 10;
    (*(undefined2 * *)((u8 *)pipe_frame + 0x30)) = (undefined2 *)((int)piVar5 + 0x26);
    psVar9 = (short *)((int)piVar5 + 0x22);
    piVar8 = piVar5 + 9;
    piVar7 = piVar5 + 8;
    do {
      (*(int *)((u8 *)pipe_frame + 0x0)) = (int)*(short *)piVar7 << 0x10;
      (*(int *)((u8 *)pipe_frame + 0x4)) = (int)*psVar9 << 0x10;
      (*(int *)((u8 *)pipe_frame + 0x8)) = (int)*(short *)piVar8 << 0x10;
      if (0 < *piVar5) {
        (*(undefined2 *)((u8 *)pipe_frame + 0xC)) = *(*(undefined2 * *)((u8 *)pipe_frame + 0x30));
        *(*(short * *)((u8 *)pipe_frame + 0x24)) = *(short *)(*(int * *)((u8 *)pipe_frame + 0x2C));
        (*(undefined2 *)((u8 *)pipe_frame + 0x10)) = *(*(undefined2 * *)((u8 *)pipe_frame + 0x28));
        if ((*(int *)((u8 *)pipe_frame + 0x8)) < (int)0xf93c0000) {
          a0 = 0x6065a20;
        }
        else if (((*(int *)((u8 *)pipe_frame + 0x0)) < (int)0xfdb60000) && ((int)0xfc400000 < (*(int *)((u8 *)pipe_frame + 0x8)))) {
          a0 = 0x60659c0;
        }
        else {
          a0 = 0x6065a60;
        }
        s1st_CC60(a0);
        s1st_09ADC((int)*(short *)((*(volatile u32 *)0x06065A98) + 0x30));
        iVar2 = s1st_C91C((int)&(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x20)));
        if (-1 < iVar2) {
          if ((*puVar6 & 8) != 0) {
            *(*(short * *)((u8 *)pipe_frame + 0x24)) = *(*(short * *)((u8 *)pipe_frame + 0x24)) + (short)(*(int *)((u8 *)pipe_frame + 0x1C));
          }
          (*(int *)((u8 *)pipe_frame + 0x34)) = iVar2;
          f_0605EA90(&(*(int *)((u8 *)pipe_frame + 0x0)),piVar5 + 0xb,&(*(undefined2 *)((u8 *)pipe_frame + 0xC)));
          iVar2 = (*(int *)((u8 *)pipe_frame + 0x34));
          iVar2 = (s32)iVar2 >> 23;
          if (7 < iVar2) {
            iVar2 = 7;
          }
          if ((((int)(short)*puVar6 & 0x10U) == 0) || (((char *)((u8 *)pipe_frame + 0x14))[(int)(short)*puVar6 & 7] != '\0')) {
            s1st_slPutPolygon(piVar5[iVar2]);
          }
        }
      }
      iVar1 = iVar1 + -1;
      puVar6 = puVar6 + 0x1e;
      psVar9 = psVar9 + 0x1e;
      piVar8 = piVar8 + 0xf;
      piVar7 = piVar7 + 0xf;
      (*(undefined2 * *)((u8 *)pipe_frame + 0x28)) = (*(undefined2 * *)((u8 *)pipe_frame + 0x28)) + 0x1e;
      piVar5 = piVar5 + 0xf;
      (*(int * *)((u8 *)pipe_frame + 0x2C)) = (*(int * *)((u8 *)pipe_frame + 0x2C)) + 0xf;
      (*(undefined2 * *)((u8 *)pipe_frame + 0x30)) = (*(undefined2 * *)((u8 *)pipe_frame + 0x30)) + 0x1e;
    } while (iVar1 != 0);
  }
  s1st_15650();
  return;
}

static inline __attribute__((always_inline)) s32 asr8_ed34_(s32 v)
{
    register s32 r4 __asm__("r4") = v;
    __asm__ volatile("jsr @%1\n\tnop" : "+r"(r4) : "r"(0x06020DFC) : "pr", "t");
    return r4;
}
ORIG(0x0605ED34) void f_0605ED34(void)
{
  int iVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  int t;
  
  s1st_15620();
  s1st_1568A(0);
  s1st_slLookAt(0x6023ae0,0x6023ad0,(int)(*(volatile s16 *)0x06023A1C));
  iVar1 = s1st_cos((int)(*(volatile s16 *)0x06065970));
  iVar1 = s1st_slMulFX(iVar1,0x19999);
  iVar1 = iVar1 + (*(volatile u32 *)0x06065974);
  iVar2 = s1st_cos((int)(*(volatile s16 *)0x060659B8));
  iVar2 = s1st_slMulFX(iVar2,0x26666);
  iVar3 = s1st_cos((int)(*(volatile s16 *)0x06065A50));
  iVar3 = s1st_slMulFX(iVar3,0x19999);
  s1st_slTranslate(iVar3 + (*(volatile u32 *)0x06065978),iVar2,iVar1);
  s1st_0A274(0x6065a20);
  s1st_1568A(0);
  s1st_slLookAt(0x6023ae0,0x6023ad0,(int)(*(volatile s16 *)0x06023A1C));
  iVar1 = s1st_cos((int)(*(volatile s16 *)0x060659B8));
  iVar1 = s1st_slMulFX(iVar1,0x26666);
  iVar2 = s1st_cos((int)(*(volatile s16 *)0x06065A50));
  iVar2 = s1st_slMulFX(iVar2,0x19999);
  s1st_slTranslate(iVar2,iVar1,0);
  s1st_0A274(0x60659c0);
  s1st_1568A(0);
  s1st_slLookAt(0x6023ae0,0x6023ad0,(int)(*(volatile s16 *)0x06023A1C));
  s1st_0A274(0x6065a60);
  s1st_15650();
  uVar4 = s1st_rand16();
  t = (int)(uVar4 % 6) << 16;
  *(volatile s16 *)0x06065A50 = *(volatile s16 *)0x06065A50 + asr8_ed34_((s32)((((long long)t * (long long)(s32)0xb60b60b7) >> 32) + t)) + ((u32)t >> 31);
  uVar4 = s1st_rand16();
  t = (int)(uVar4 % 6) << 16;
  *(volatile s16 *)0x060659B8 = *(volatile s16 *)0x060659B8 + asr8_ed34_((s32)((((long long)t * (long long)(s32)0xb60b60b7) >> 32) + t)) + ((u32)t >> 31);
  uVar4 = s1st_rand16();
  t = (int)(uVar4 % 6) << 16;
  *(volatile s16 *)0x06065970 = *(volatile s16 *)0x06065970 + asr8_ed34_((s32)((((long long)t * (long long)(s32)0xb60b60b7) >> 32) + t)) + ((u32)t >> 31);
  return;
}

ORIG(0x0605EF20) void f_0605EF20(int param_1,int param_2)
{
  /* funcdiff: --steps 2000000 */  /* cutscene with waits: both versions run to the step limit at different places */
  s16 buf[4];
  int iVar1;
  volatile u32 *fl;
  u32 kf;
  u32 k80;
  u32 k8b4;

  buf[0] = 20;
  buf[1] = 1;
  buf[2] = -1;
  x002_cutscene_begin();
  x012_range_from_cost((int)buf,0x2d0000);
  x012_monster(param_1,param_2);
  x012_cost_fill(10);
  x012_unit_has_held_triggers(0x14, 0x1);
  x012_ai_return_home(0x14);
  (*(volatile u32 *)0x06023B04) = 0x9eb;
  x012_e19(0x14,0x80);
  s1st_load_wait();
  iVar1 = x012_unit_path_to(0x14);
  x005_obj_set_sprite(iVar1,-1);
  x012_list_spell_targets(0x8b4,0x80);
  iVar1 = ((s32 (*)())0x0607045c)(0x14,0);
  if (iVar1 != 0) goto LAB_0605efdc;
LAB_0605efa4:
  fl = (volatile u32 *)0x06023AF0;
  kf = 0x9ef;
  asm volatile("" : "+r"(fl), "+r"(kf));
  fl[5] = kf;
  k80 = 0x80;
  k8b4 = 0x8b4;
  asm volatile("" : "+r"(k80), "+r"(k8b4));
  x012_list_spell_targets(k8b4,k80);
  iVar1 = ((s32 (*)())0x0607045c)(0x14,0);
  if (iVar1 != 0) goto LAB_0605efdc;
  fl[5] = kf + 1;
  x012_e19(k8b4,k80);
  x002_flag_set(0x81b);
  goto LAB_0605f008;
LAB_0605efdc:
  fl = (volatile u32 *)0x06023AF0;
  kf = 0x9ed;
  asm volatile("" : "+r"(fl), "+r"(kf));
  fl[5] = kf;
  k80 = 0x80;
  k8b4 = 0x8b4;
  asm volatile("" : "+r"(k80), "+r"(k8b4));
  x012_list_spell_targets(k8b4,k80);
  iVar1 = ((s32 (*)())0x0607045c)(0x14,0);
  if (iVar1 != 0) goto LAB_0605efa4;
  fl[5] = kf + 1;
  x012_e19(k8b4,k80);
LAB_0605f008:
  ((s32 (*)())0x060545F0)(0x14);
  x002_scene_load_files(99);
  x002_cutscene_end();
  return;
}

ORIG(0x0605F724) void f_0605F724(int param_1)
{
  /* funcdiff: --args 0,0,0,0;1,0,0,0;4,0,0,0;5,0,0,0;7,0,0,0;8,0,0,0;9,0,0,0 */  /* the grid's default values never reach the selectors 8 and 9 (all callers pass 0-4, 8 or 9) */
  s16 buf[12];
  int c;
  int iVar2;
  int iVar8;
  int i;
  int n;
  int *piVar5;
  int *piVar10;

  c = (s8)param_1;
  if (c < 5) {
    (*(volatile u8 *)0x060650A0) = 0;
    piVar5 = (int *)0x6065990;
    piVar10 = (int *)0x60659A4;
    for (i = 0; i < 5; i++) {
      *piVar5 = -1;
      *piVar10 = -1;
      piVar10 = piVar10 + 1;
      piVar5 = piVar5 + 1;
    }
    for (iVar8 = 0x80; iVar8 < 0x91; iVar8++) {
      iVar2 = x002_get_unit_record(iVar8);
      if (0 < *(short *)(iVar2 + 0x82)) {
        if (((s32 (*)())f_0605FA28)(c, *(u8 *)(iVar2 + 0x7c), *(u8 *)(iVar2 + 0x7e)) != 0) {
          *(int *)((uint)(*(volatile u8 *)0x060650A0) * 4 + 0x6065990) = iVar8;
          (*(volatile u8 *)0x060650A0) = (*(volatile u8 *)0x060650A0) + 1;
        }
      }
    }
    n = (s16)((s32 (*)())0x02431230)(1, buf);
    for (i = 0; i < n; i++) {
      iVar8 = buf[i];
      iVar2 = x002_get_unit_record(iVar8);
      if (0 < *(short *)(iVar2 + 0x82)) {
        if (((s32 (*)())f_0605FA28)(c, *(u8 *)(iVar2 + 0x7c), *(u8 *)(iVar2 + 0x7e)) != 0) {
          *(int *)((uint)(*(volatile u8 *)0x060650A0) * 4 + 0x60659a4) = iVar8;
          (*(volatile u8 *)0x060650A0) = (*(volatile u8 *)0x060650A0) + 1;
        }
      }
    }
  }
  if (c == 8) {
    if ((*(volatile u8 *)0x060650A0) != 0) {
      for (i = 0; i < (int)(uint)(*(volatile u8 *)0x060650A0); i++) {
        iVar2 = *(int *)(i * 4 + 0x6065990);
        if (iVar2 != -1) {
          iVar2 = ((s32 (*)())0x0605450C)((s16)iVar2);
          if (iVar2 != 0) {
            iVar2 = *(int *)(iVar2 + 0x58);
            *(word *)(iVar2 + 4) = 0x42a;
            *(word *)(iVar2 + 0x1c) = 0xffff;
          }
        }
        iVar2 = *(int *)(i * 4 + 0x60659a4);
        if (iVar2 != -1) {
          iVar2 = ((s32 (*)())0x0605450C)((s16)iVar2);
          if (iVar2 != 0) {
            iVar2 = *(int *)(iVar2 + 0x58);
            *(word *)(iVar2 + 4) = 0x42a;
            *(word *)(iVar2 + 0x1c) = 0xffff;
          }
        }
      }
    }
  }
  if (c == 9) {
    if ((*(volatile u8 *)0x060650A0) == 0) return;
    piVar5 = (int *)0x6065990;
    piVar10 = (int *)0x60659A4;
    for (i = 0; i < (int)(uint)(*(volatile u8 *)0x060650A0); i++) {
      if (*piVar5 != -1) {
        x012_path_dirs(*piVar5,0x60629e8);
      }
      iVar8 = *piVar10;
      if ((iVar8 != -1) && (iVar8 != 0x14)) {
        x012_path_dirs(iVar8,0x60629e8);
      }
      piVar10 = piVar10 + 1;
      piVar5 = piVar5 + 1;
    }
    x012_cost_fill(0x14);
    piVar5 = (int *)0x6065990;
    piVar10 = (int *)0x60659A4;
    for (i = 0; i < (int)(uint)(*(volatile u8 *)0x060650A0); i++) {
      if (*piVar5 != -1) {
        x012_ai_move_and_act(*piVar5);
        s1st_sound_cmd(0x223);
      }
      iVar8 = *piVar10;
      if ((iVar8 != -1) && (iVar8 != 0x14)) {
        x012_ai_move_and_act(iVar8);
        s1st_sound_cmd(0x223);
      }
      piVar10 = piVar10 + 1;
      piVar5 = piVar5 + 1;
    }
    piVar5 = (int *)0x6065990;
    piVar10 = (int *)0x60659A4;
    for (i = 0; i < (int)(uint)(*(volatile u8 *)0x060650A0); i++) {
      if (*piVar5 != -1) {
        iVar8 = x002_get_unit_record(*piVar5);
        *(undefined2 *)(iVar8 + 0x82) = 0;
      }
      if (*piVar10 != -1) {
        iVar8 = x002_get_unit_record(*piVar10);
        *(undefined2 *)(iVar8 + 0x82) = 0;
      }
      if (*piVar5 != -1) {
        ((s32 (*)())f_0605FB30)(*piVar5);
      }
      iVar8 = *piVar10;
      if ((iVar8 != -1) && (iVar8 != 0x14)) {
        x012_ai_strategy_item(iVar8,0x10000000,0x10000000);
        iVar8 = x002_get_unit_record(*piVar10);
        *(undefined2 *)(iVar8 + 0x82) = 0;
        iVar8 = x002_get_unit_record(*piVar10);
        *(undefined1 *)(iVar8 + 0x99) = 0;
      }
      piVar5 = piVar5 + 1;
      piVar10 = piVar10 + 1;
    }
    x012_cost_fill(0x1e);
    asm volatile("");
  }
}

ORIG(0x0605FB88) void f_0605FB88(void)
{
  /* funcdiff: --steps 2000000 */  /* cutscene with waits: both versions run to the step limit at different places */
  word *pwVar1;
  int iVar2;
  dword dVar3;
  dword dVar4;
  int a3;
  int iVar5;
  dword dVar6;
  int a1;
  
  x002_cutscene_begin();
  iVar2 = x012_occ_build();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  pwVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[10] = 0x3000;
  pwVar1[1] = 0xd82;
  *(dword *)(pwVar1 + 2) = 0xff000000;
  x012_ai_follow_order(0x40000, 0x20000);
  dVar4 = 0x60e0000;
  dVar3 = 0xffa00000;
  a3 = 1;
  x012_ai_return_home_ex(0x4720000, 0xffa00000, 0x60e0000, 1);
  x012_occ_clear();
  *(*(u16 *volatile *)0x0603CA80) = 0xf600;
  x012_cost_fill(0x1e);
  a1 = 0x80;
  x012_unit_set_trigger_mask(0x80, 0x91);
  iVar2 = 2;
  x012_unit_has_held_triggers(0x80, 0x2);
  x012_ai_return_home(0x80);
  (*(volatile u32 *)0x06023B04) = 0x9e1;
  iVar2 = a1;
  x012_e19(0x80, 0x80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x6c10;
  x012_cost_fill(0x3c);
  iVar2 = a1;
  x012_unit_set_trigger_mask(0x91, 0x80);
  x012_cost_fill(10);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x91, 0x1);
  x012_ai_return_home(0x91);
  iVar2 = a1;
  x012_e19(0x91, 0x80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0xd82;
  x012_cost_fill(0x3c);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x80, 0x1);
  x012_ai_return_home(0x80);
  iVar2 = 4;
  x012_e36(0x80, 4);
  x012_unit_set_ai_mode(0x80);
  iVar2 = a1;
  x012_e19(0x80, 0x80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x6c10;
  x012_cost_fill(0x3c);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x91, 0x1);
  x012_ai_return_home(0x91);
  iVar2 = 4;
  x012_e36(0x91, 4);
  x012_unit_set_ai_mode(0x91);
  iVar2 = a1;
  x012_e19(0x91, 0x80);
  x012_cost_fill(0x1e);
  (*(u16 *volatile *)0x0603CA80)[1] = 0xd82;
  x012_cost_fill(0x3c);
  x012_unit_set_trigger_mask(0x80, 0x8f);
  iVar2 = a1;
  x012_unit_set_trigger_mask(0x8f, 0x80);
  x012_cost_fill(10);
  iVar2 = 3;
  x012_e36(0x80, 3);
  x012_unit_set_ai_mode(0x80);
  x012_unit_set_trigger_mask(0x80, 0x90);
  iVar2 = a1;
  x012_unit_set_trigger_mask(0x90, 0x80);
  x012_cost_fill(10);
  iVar2 = 3;
  x012_e36(0x80, 3);
  x012_unit_set_ai_mode(0x80);
  iVar2 = -0x8000;
  x012_unit_slot_param(0x80, -0x8000);
  x012_cost_fill(10);
  x012_unit_path_to_partial(0x80, 0x20000, 0x10000);
  x012_unit_path_to_partial(0x8f, 0x20000, 0x10000);
  x012_unit_path_to_partial(0x90, 0x20000, 0x10000);
  x012_e36(0x80, 2);
  dVar4 = 0x6700000;
  dVar3 = 0x4d00000;
  x012_AI(0x80, 0x4d00000, 0x6700000);
  x012_cost_fill(10);
  x012_e36(0x8f, 2);
  dVar3 = 0x6900000;
  x012_AI(0x8f, 0x4b00000, 0x6900000);
  x012_e36(0x90, 2);
  x012_AI(0x90, 0x4f00000, 0x6900000);
  iVar5 = 0x81;
  iVar2 = 3;
  x012_unit_has_held_triggers(0x81, 0x3);
  x012_ai_return_home(0x81);
  dVar3 = 0x60629c4;
  FUN_060703e4(0x81, 0x10080, 0x60629c4);
  x012_e19(0x81, 0x80);
  x012_path_dirs(0x81, 0x60629c0);
  x012_e36(0x80, 1);
  x012_unit_set_trigger_mask(0x80, 0x81);
  x012_cost_fill(10);
  iVar2 = 3;
  x012_e36(0x80, 3);
  x012_unit_set_ai_mode(0x80);
  x012_unit_slot_param(0x80, -0x8000);
  pwVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[10] = 0x1000;
  pwVar1[1] = 0x6c10;
  x012_unit_path_to_partial(0x8f, 0x30000, 0x10000);
  dVar4 = 0x10000;
  x012_unit_path_to_partial(0x90, 0x30000, 0x10000);
  x012_path_dirs(0x80, 0x6063858);
  x012_path_dirs(0x8f, 0x60638bc);
  dVar3 = 0x6063938;
  x012_path_dirs(0x90, 0x6063938);
  x012_ai_return_home(0x90);
  x012_cost_fill(10);
  x012_path_dirs(0x91, 0x60639b4);
  iVar2 = a1;
  x012_e19(0x91, 0x80);
  x012_cost_fill(0x1e);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x80, 0x1);
  x012_ai_return_home(0x80);
  iVar2 = 3;
  x012_e36(0x80, 3);
  x012_unit_set_ai_mode(0x80);
  dVar3 = 0x60629c4;
  FUN_060703e4(0x80, 0x10091, 0x60629c4);
  x012_path_dirs(0x91, 0x60629c0);
  iVar2 = 0;
  x012_unit_slot_param(0x91, 0x0);
  iVar2 = x012_unit_path_to(0x8f);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x012_e36(0x8f, 2);
  dVar6 = 0x5500000;
  dVar4 = 0x4c00000;
  dVar3 = dVar6;
  x012_AI(0x8f, 0x4c00000, 0x5500000);
  iVar2 = x012_unit_path_to(0x90);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  iVar2 = x012_unit_path_to(0x90);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x012_e36(0x90, 2);
  x012_AI(0x90, 0x4e00000, 0x5500000);
  x012_unit_slot_flags(0x90);
  iVar5 = 1;
  x012_e36(0x90, 1);
  x012_cost_fill(1);
  iVar2 = x012_unit_path_to(0x90);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  x012_cost_fill(0x14);
  iVar2 = x012_unit_path_to(0x8f);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  (*(volatile u32 *)0x06065974) = 0xc00000;
  x012_e36(0x91, 5);
  x012_path_dirs(0x8f, 0x6063a34);
  x012_path_dirs(0x90, 0x6063a34);
  dVar3 = 0x6063a8c;
  x012_path_dirs(0x91, 0x6063a8c);
  x012_ai_return_home(0x91);
  iVar2 = x012_unit_path_to(0x8f);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 2;
  iVar2 = x012_unit_path_to(0x8f);
  *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) | 0x40;
  iVar2 = x012_unit_path_to(0x90);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 2;
  iVar2 = x012_unit_path_to(0x90);
  *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) | 0x40;
  iVar2 = x012_unit_path_to(0x91);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 2;
  iVar2 = x012_unit_path_to(0x91);
  *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) | 0x40;
  x012_unit_slot_param(0x8f, 0x0);
  iVar2 = 0;
  x012_unit_slot_param(0x90, 0x0);
  x012_cost_fill(0x14);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x91, 0x1);
  x012_ai_return_home(0x91);
  iVar2 = a1;
  x012_e19(0x91, 0x80);
  x012_cost_fill(0x1e);
  iVar2 = x012_unit_path_to(0x80);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x012_e36(0x80, 2);
  dVar3 = 0x5d00000;
  x012_AI(0x80, 0x4f00000, 0x5d00000);
  x012_unit_slot_flags(0x80);
  iVar2 = 1;
  x012_e36(0x80, 1);
  x012_cost_fill(1);
  iVar2 = x012_unit_path_to(0x80);
  dVar4 = 0x10000;
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  (*(u16 *volatile *)0x0603CA80)[1] = 0xd82;
  x012_unit_path_to_partial(0x91, 0x30000, 0x10000);
  dVar3 = 0x6063ae4;
  x012_path_dirs(0x8f, 0x6063ae4);
  x012_path_dirs(0x90, 0x6063ae4);
  x012_path_dirs(0x91, 0x6063ae4);
  x012_ai_return_home(0x91);
  iVar2 = 4;
  x012_e36(0x91, 4);
  x012_unit_set_ai_mode(0x91);
  x012_e36(0x91, 5);
  x012_e19(0x91, 0x80);
  dVar3 = 0x6063afc;
  x012_path_dirs(0x8f, 0x6063afc);
  x012_path_dirs(0x90, 0x6063afc);
  x012_path_dirs(0x91, 0x6063afc);
  x012_ai_return_home(0x91);
  x012_cost_fill(0x1e);
  iVar2 = x012_unit_path_to(0x91);
  *(undefined1 *)(iVar2 + 0x5d) = 0x13;
  x012_e36(0x91, 0);
  dVar6 = 0x7c00000;
  dVar4 = 0x4800000;
  dVar3 = dVar6;
  x012_AI(0x91, 0x4800000, 0x7c00000);
  x012_cost_fill(3);
  x012_ai_strategy_item(0x91, 0x10000000, 0x10000000);
  x012_ai_strategy_item(0x3f, 0x4800000, 0x7c00000);
  x012_path_dirs(0x8f, 0x6063b14);
  dVar3 = 0x6063b2c;
  x012_path_dirs(0x90, 0x6063b2c);
  x012_ai_return_home(0x90);
  iVar2 = x012_unit_path_to(0x8f);
  *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) & 0xbf;
  iVar2 = x012_unit_path_to(0x90);
  *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) & 0xbf;
  x012_cost_fill(10);
  dVar3 = 0x6063b44;
  x012_path_dirs(0x8f, 0x6063b44);
  x012_path_dirs(0x90, 0x6063b44);
  x012_ai_return_home(0x90);
  iVar2 = x012_unit_path_to(0x8f);
  *(undefined1 *)(iVar2 + 0x5d) = 0x15;
  iVar2 = x012_unit_path_to(0x8f);
  *(dword *)(iVar2 + 0x50) = 0xffe00000;
  iVar2 = x012_unit_path_to(0x90);
  *(undefined1 *)(iVar2 + 0x5d) = 0x15;
  iVar2 = x012_unit_path_to(0x90);
  *(dword *)(iVar2 + 0x50) = 0xffe00000;
  x012_path_dirs(0x80, 0x60629c0);
  x012_unit_set_trigger_mask(0x80, 0x3f);
  x012_ai_follow_order(0x100000, 0x80000);
  pwVar1 = (*(u16 *volatile *)0x0603CA80);
  iVar2 = 1;
  pwVar1[8] = 0;
  pwVar1[9] = 0x1e;
  pwVar1[10] = 0x3000;
  *(dword *)(pwVar1 + 2) = 0xfe340000;
  x012_ai_strategy_magic(0x3f, 1);
  x012_occ_clear();
  x012_cost_fill(0x1e);
  x012_e19(0x80, 0x80);
  x012_cost_fill(0x14);
  x012_ai_follow_order(0x200000, 0x100000);
  pwVar1 = (*(u16 *volatile *)0x0603CA80);
  iVar2 = 1;
  (*(u16 *volatile *)0x0603CA80)[10] = 0x6000;
  pwVar1[1] = 0x3000;
  *(dword *)(pwVar1 + 2) = 0xfe5c0000;
  x012_ai_strategy_magic(0x80, 1);
  x012_occ_clear();
  x012_cost_fill(0x3c);
  x012_path_dirs(0x80, 0x60629c0);
  iVar2 = -0x6000;
  x012_unit_slot_param(0x80, -0x6000);
  x012_cost_fill(10);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x80, 0x1);
  x012_ai_return_home(0x80);
  iVar2 = 3;
  x012_e36(0x80, 3);
  x012_unit_set_ai_mode(0x80);
  x012_e19(0x80, 0x80);
  x012_ai_strategy_item(0x3f, 0x10000000, 0x10000000);
  x012_ai_strategy_item(0x91, 0x4b00000, 0x7b80000);
  x012_unit_slot_param(0x91, -0x8000);
  FUN_06070480(0x80);
  FUN_06070480(0x91);
  FUN_06070480(0x8f);
  FUN_06070480(0x90);
  x002_cutscene_end();
  asm volatile("");
  return;
}

ORIG(0x060603B8) void f_060603B8(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6)
{
  word *pwVar1;
  int iVar2;
  int iVar3;
  int a1;
  dword a2;
  u32 base;

  x002_cutscene_begin();
  base = (*(volatile u32 *)0x06065988);
  a1 = 0x280000 - ((uint)*(byte *)(base + 0x7c) << 16);
  iVar3 = 0x370000 - ((uint)*(byte *)(base + 0x7e) << 16);
  iVar2 = s1st_slAtan(iVar3,a1);
  iVar3 = x012_occ_build();
  *(undefined1 *)(iVar3 + 0x5d) = 0;
  (*(u16 *volatile *)0x0603CA80)[1] = (word)iVar2;
  iVar2 = x002_flag_test(0x2fe);
  if (iVar2 == 0) {
    a2 = 0x7080000;
  }
  else {
    a2 = 0x7c80000;
  }
  x012_ai_return_home_ex(0x4f00000,0xffd00000,a2,1);
  x012_occ_clear();
  x012_cost_fill(0x14);
  pwVar1 = (*(u16 *volatile *)0x0603CA80);
  *(*(u16 *volatile *)0x0603CA80) = 0xf000;
  pwVar1[1] = 0xf000;
  x012_cost_fill(0x14);
  pwVar1 = (*(u16 *volatile *)0x0603CA80);
  *(dword *)(pwVar1 + 8) = 0x2d;
  *(dword *)(pwVar1 + 2) = 0xfe980000;
  iVar2 = x012_unit_path_to(0x3d);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 2;
  iVar2 = x012_unit_path_to(0x3d);
  *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) | 0x40;
  iVar2 = x012_unit_path_to(0x3e);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 2;
  iVar2 = x012_unit_path_to(0x3e);
  *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) | 0x40;
  x012_cost_fill(0x5a);
  ((s32 (*)())f_06061834)(0xe1, param_1);
  ((s32 (*)())f_060618AC)(0xe1);
  x012_cost_fill(0x1e);
  ((s32 (*)())f_06061834)(0xe1, param_2);
  ((s32 (*)())f_060618AC)(0xe1);
  x012_cost_fill(0x3c);
  iVar2 = x002_flag_test(0x2fe);
  if (iVar2 == 0) {
    x012_path_dirs(0x3d,param_3);
  }
  else {
    x012_path_dirs(0x3d,*(volatile int *)&param_5);
  }
  /* the original has one shared call here, its argument picked by the same test */
  x012_path_dirs(0x3e,(iVar2 == 0) ? param_4 : *(volatile int *)&param_6);
  s1st_sound_cmd(0x26b);
  x005_camera_shake(0x80000,3);
  x012_cost_fill(10);
  x005_camera_shake(0,0x1e);
  x012_cost_fill(0x14);
  x012_path_dirs(0x3d,0x60629c0);
  x012_ai_strategy_item(0x3d,0x10000000,0x10000000);
  x012_ai_strategy_item(0x3e,0x10000000,0x10000000);
  asm volatile("");
  return;
}

ORIG(0x06060594) bool f_06060594(int param_1,int param_2,int param_3,int param_4,undefined4 param_5,int param_6, int param_7)
{
  /* funcdiff: --args 0,0,0,0,0,0,768;1,1,1,1,1,1,768;2,0,0,0,0,2,768;3,0,0,0,0,3,768;4,5,6,7,0,4,768 */  /* the selector (sixth argument) is 0-4 in every call; a junk selector sends 06060790 to its unset record */
  word *pwVar1;
  int iVar3;

  s1st_task_add(FN(0x0605F5E4),0x100);
  s1st_sound_cmd(0x25c);
  pwVar1 = (*(s16 *volatile *)0x0603CA80);
  *(dword *)(pwVar1 + 8) = 0x1e;
  *(dword *)(pwVar1 + 2) = 0;
  x012_cost_fill(0x1e);
  s1st_task_remove(FN(0x0605F5E4));
  iVar3 = f_0606179C(0xe1);
  *(undefined2 *)(iVar3 + 6) = 0;
  iVar3 = f_0606179C(0xe1);
  *(word *)(iVar3 + 8) = 0x8000;
  pwVar1 = (*(s16 *volatile *)0x0603CA80);
  *(*(s16 *volatile *)0x0603CA80) = 0xf000;
  pwVar1[1] = (s16)param_1;
  *(*(u16 *volatile *)0x0603CA20) = *pwVar1;
  pwVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  *(dword *)(pwVar1 + 2) = 0xfe000000;
  *(*(u32 *volatile *)0x0603CA2C) = 0xfe000000;
  x012_path_dirs(0x3d,param_2);
  x012_cost_fill(0xf);
  s1st_sound_cmd(0xfb);
  (*(volatile u32 *)0x06023AF4) = 1;
  x012_unit_clear_status(0xff, 0xff, 0xff);
  s1st_fade_wait();
  s1st_sound_cmd(0x248);
  (*(volatile u32 *)0x06065980) = param_3;
  (*(volatile u32 *)0x060659F4) = param_4;
  (*(volatile u32 *)0x060659F0) = param_5;
  s1st_task_add(FN(0x0605F084),0x100);
  f_0605F1B0();
  ((s32 (*)())f_0605F724)((s8)param_6);
  x002_flag_set(param_7);
  f_06060790((u8)param_6);
  x012_ai_strategy_item(0x3d,0x10000000,0x10000000);
  x012_ai_strategy_item(0x3e,0x10000000,0x10000000);
  ((s32 (*)())f_0605F724)(8);
  (*(volatile u32 *)0x06023AF4) = 0x2d;
  x012_unit_clear_status(0, 0x0, 0x0);
  x005_camera_shake(0xa0000,3);
  x012_cost_fill(10);
  x005_camera_shake(0,0x2d);
  x012_cost_fill(0x1e);
  (*(volatile u8 *)0x06065984) = 0xff;
  s1st_task_remove(FN(0x0605F084));
  x012_cost_fill(0x5a);
  ((s32 (*)())f_0605F724)(9);
  x002_cutscene_end();
  iVar3 = x002_get_unit_record(0x14);
  return *(short *)(iVar3 + 0x82) < 1;
}

ORIG(0x06060790) __attribute__((optimize("no-tree-switch-conversion,no-jump-tables"))) void f_06060790(int param_1_in)
{
  /* funcdiff: --args 0,0,0,0;1,0,0,0;2,0,0,0;3,0,0,0;4,0,0,0 */  /* the selector is 0-4 in every call; the grid's junk selectors leave the record unwritten and pass stack words on */
  u16 f[16];
  u32 p = (u8)param_1_in;

  asm volatile("" : "+r"(p));
  f[0] = 1;
  f[3] = 1;
  f[6] = 1;
  f[9] = 1;
  if (p <= 4) {
    switch (p) {
    case 0:
      f[1] = 0x21; f[2] = 0x15; f[4] = 0x22; f[5] = 0x15;
      f[7] = 0x23; f[8] = 0x15; f[10] = 0x22; f[11] = 0x14;
      f[12] = 0xffff;
      break;
    case 1:
      f[1] = 0x22; f[2] = 0x12; f[4] = 0x23; f[5] = 0x12;
      f[7] = 0x24; f[8] = 0x12; f[10] = 0x23; f[11] = 0x11;
      f[12] = 0xffff;
      break;
    case 2:
      f[1] = 0x2c; f[2] = 0x11; f[4] = 0x2d; f[5] = 0x11;
      f[7] = 0x2e; f[8] = 0x11; f[10] = 0x2d; f[11] = 0x10;
      f[12] = 1; f[13] = 0x2d; f[14] = 0x12;
      f[15] = 0xffff;
      break;
    case 3:
      f[1] = 0x28; f[2] = 0x18; f[4] = 0x29; f[5] = 0x18;
      f[7] = 0x2a; f[8] = 0x18; f[10] = 0x29; f[11] = 0x17;
      f[12] = 1; f[13] = 0x29; f[14] = 0x19;
      f[15] = 0xffff;
      break;
    case 4:
      f[1] = 0x20; f[2] = 0x1c; f[4] = 0x21; f[5] = 0x1c;
      f[7] = 0x22; f[8] = 0x1c; f[10] = 0x21; f[11] = 0x1b;
      f[12] = 0xffff;
      break;
    }
  }
  f[15] = 0xffff;
  f_06062470(f);
  f[0] = 0xff;
  f[3] = 0xff;
  f[6] = 0xff;
  f[9] = 0xff;
  if ((p < 4) && (1 < p)) {
    f[12] = 0xff;
  }
  f[15] = 0xffff;
  f_06061DA0(f);
  asm volatile("");
  return;
}

