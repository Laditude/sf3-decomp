/* X1BTL211.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_memcpy ((s32 (*)())0x06020F08)
#define x007_unit_vanish ((s32 (*)())0x060545C0)
#define FUN_06070474 ((s32 (*)())0x06070474)
#define FUN_06070480 ((s32 (*)())0x06070480)
#define f_0605E77C ((s32 (*)())0x0605E77C)
#define f_0605E7D8 ((s32 (*)())0x0605E7D8)
#define f_06060408 ((s32 (*)())0x06060408)
undefined4 f_0605E1EC(void);
undefined4 f_0605E21C(int param_1);
undefined4 f_0605E284(void);
undefined4 f_0605E2C0(int param_1);
undefined4 f_0605E388(void);
undefined4 f_0605E3B8(void);
undefined4 f_0605E3F0(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
undefined4 f_0605E4A0(void);
undefined4 f_0605E59C(int param_1);
void f_0605E5D4(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
undefined4 f_060600C0(short param_1);
undefined4 f_06060110(void);
undefined4 f_0606018C(void);
undefined4 f_060602D0(int param_1);
undefined4 f_06060488(short param_1,int param_2,int param_3,short param_4);

ORIG(0x0605E1EC) undefined4 f_0605E1EC(void)
{
  int iVar1;
  
  x002_force_nibble_set(0x74,2);
  iVar1 = x002_get_unit_record(0x1d);
  *(undefined2 *)(iVar1 + 0x82) = *(undefined2 *)(iVar1 + 0x10);
  return 0;
}

ORIG(0x0605E21C) undefined4 f_0605E21C(int param_1)
{
  int iVar1;
  
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x04') {
    iVar1 = x002_get_unit_record(param_1);
    iVar1 = s1st_slAtan((0x2e - (uint)*(byte *)(iVar1 + 0x7e)) * 0x20,
                        (0x10 - (uint)*(byte *)(iVar1 + 0x7c)) * 0x20);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = (short)iVar1 + 0x800;
  }
  return 0;
}

ORIG(0x0605E284) undefined4 f_0605E284(void)
{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = x002_get_unit_record(0x80);
  uVar2 = 0;
  if (*(short *)(iVar1 + 0x82) < 1) {
    iVar1 = x002_get_unit_record(0x80);
    uVar2 = 1;
    if (*(char *)(iVar1 + 0x99) == '\0') {
      uVar2 = 0;
    }
  }
  return uVar2;
}

ORIG(0x0605E2C0) undefined4 f_0605E2C0(int param_1)
{
  int iVar1;
  undefined1 uVar2;
  
  f_0605E77C();
  iVar1 = f_0605E7D8(param_1);
  if (iVar1 != 0) {
    uVar2 = 4;
    if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x04') {
      uVar2 = *(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x102);
    }
    iVar1 = x012_unit_move_to_group(param_1,(int)uVar2,iVar1);
    x007_unit_vanish(param_1);
    if (iVar1 == 1) {
      iVar1 = x002_flag_test(0x22d);
      if (iVar1 == 0) {
        x002_flag_set(0x22d);
      }
    }
    else {
      iVar1 = x002_get_unit_record(param_1);
      *(undefined2 *)(iVar1 + 0x82) = 0;
      *(undefined1 *)(iVar1 + 0x99) = 0;
    }
  }
  return 0;
}

ORIG(0x0605E388) undefined4 f_0605E388(void)
{
  x002_flag_clear(0x848);
  x002_flag_clear(0x849);
  x002_force_nibble_set(0x74,3);
  return 0;
}

ORIG(0x0605E3B8) undefined4 f_0605E3B8(void)
{
  x002_flag_clear(0x848);
  x002_flag_clear(0x849);
  x002_force_nibble_set(0x74,3);
  return 0;
}

ORIG(0x0605E3F0) undefined4 f_0605E3F0(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x310);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9a7;
    iVar1 = 0x815;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9a8;
    iVar1 = 0x3c;
  }
  x012_e19(iVar1,0x80,param_3,param_4);
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E4A0) undefined4 f_0605E4A0(void)
{
  u32 pipe_frame[23];   /* the stack locals at Ghidra's offsets */
  short sVar1;
  undefined2 *puVar2;
  short *psVar3;
  undefined2 *puVar4;
  int iVar5;
  int iVar6;
  short *psVar7;
  
  puVar2 = ((undefined2 *)((u8 *)pipe_frame + 0x0));
  puVar4 = ((undefined2 *)((u8 *)pipe_frame + 0x0));
  s1st_memcpy((int)((undefined2 *)((u8 *)pipe_frame + 0x0)),0x605e458,0x24);
  s1st_memcpy((int)((undefined1 *)((u8 *)pipe_frame + 0x24)),0x605e47c,0x24);
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x02') {
    iVar5 = 0;
    do {
      iVar5 = iVar5 + 1;
      *(undefined1 *)((short)puVar2[2] * 0x80 + (short)puVar2[1] * 2 + 0x60b6001) = 0xd;
      *(byte *)((int)(short)puVar2[1] + (short)puVar2[2] * 0x40 + 0x60b8000) = (byte)*puVar2 | 0x60;
      puVar2 = puVar2 + 3;
    } while (iVar5 < 6);
  }
  iVar5 = 0;
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x04') {
    psVar7 = ((short *)((u8 *)pipe_frame + 0x26)) + 1;
    iVar6 = 0;
    do {
      psVar3 = (short *)((int)((short *)((u8 *)pipe_frame + 0x26)) + iVar6);
      iVar6 = iVar6 + 6;
      iVar5 = iVar5 + 1;
      *(undefined1 *)(*psVar7 * 0x80 + *psVar3 * 2 + 0x60b6001) = 0xd;
      sVar1 = *psVar7;
      puVar2 = (undefined2 *)((int)puVar4 + 0x24);
      puVar4 = (undefined2 *)((int)puVar4 + 6);
      psVar7 = psVar7 + 3;
      *(byte *)(sVar1 * 0x40 + (int)*psVar3 + 0x60b8000) = (byte)*puVar2 | 0x60;
    } while (iVar5 < 6);
  }
  return 0;
}

ORIG(0x0605E59C) undefined4 f_0605E59C(int param_1)
{
  int iVar1;
  undefined4 uVar2;
  
  if (param_1 == 1) {
    iVar1 = x002_flag_test(0x310);
    uVar2 = 1;
    if (iVar1 == 0) {
      ((s32 (*)())f_0605E5D4)();
      uVar2 = 1;
    }
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}

ORIG(0x0605E5D4) void f_0605E5D4(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  uint uVar1;
  dword a2;
  int iVar2;
  int a1;
  undefined2 *puVar3;
  int iVar4;
  int unaff_r11;
  int in_pr;
  
  iVar4 = 0;
  x002_cutscene_begin();
  iVar2 = 0x16;
  puVar3 = (undefined2 *)0x6060c9c;
  do {
    uVar1 = x002_force_nibble_get(iVar2 << 2);
    if ((uVar1 & 7) != 0) {
      *puVar3 = (short)iVar2;
      puVar3 = puVar3 + 0xc;
      iVar4 = iVar4 + 1;
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0x1d);
  iVar2 = 0x30;
  *(undefined2 *)(iVar4 * 0x18 + 0x6060c9c) = 0xffff;
  x012_cell_taken(0x960000,0x30,param_3,param_4);
  x012_cost_fill(0x30,iVar2,param_3,param_4,in_pr,unaff_r11);
  x012_battle_tables_mask();
  (*(volatile u32 *)0x06023B04) = 0x990;
  a1 = 0x80;
  x012_e19(0x3c,0x80,param_3,param_4);
  iVar4 = 0x14;
  iVar2 = a1;
  x012_e19(0x14,0x80,param_3,param_4);
  iVar2 = x012_occ_build(iVar4,iVar2);
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x012_cell_taken(0xffdc0000,0x40,param_3,param_4);
  a2 = 0x71c0000;
  iVar4 = 1;
  x012_ai_return_home_ex(0x3000000,0xffa00000,0x71c0000,1,in_pr,unaff_r11);
  x012_occ_clear();
  iVar2 = 1;
  x012_unit_has_held_triggers(0x17);
  x012_ai_return_home(0x17,iVar2,a2,iVar4,in_pr);
  x012_e19(0x17,0x80,a2,iVar4);
  iVar2 = 0x16;
  do {
    uVar1 = x002_force_nibble_get(iVar2 << 2);
    if ((uVar1 & 7) != 0) {
      a1 = -0x8000;
      x012_unit_slot_param(iVar2);
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0x1d);
  x012_cost_fill(0x10,a1,a2,iVar4,in_pr,unaff_r11);
  iVar2 = 2;
  x012_unit_has_held_triggers(0x16);
  x012_ai_return_home(0x16,iVar2,a2,iVar4,in_pr);
  iVar2 = 8;
  FUN_06070474(0x16, 0x8);
  x012_cost_fill(0x1e,iVar2,a2,iVar4,in_pr,unaff_r11);
  x012_e19(0x16,0x80,a2,iVar4);
  iVar2 = 0x16;
  do {
    uVar1 = x002_force_nibble_get(iVar2 << 2);
    if ((uVar1 & 7) != 0) {
      FUN_06070480(iVar2);
      iVar4 = x002_get_unit_record(iVar2);
      *(undefined1 *)(iVar4 + 0x99) = 1;
      *(undefined1 *)(iVar4 + 0x98) = 4;
      *(word *)(iVar4 + 0x80) = 0x8000;
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0x1d);
  x002_cutscene_end();
  x002_flag_set(0x310);
  return;
}

ORIG(0x060600C0) undefined4 f_060600C0(short param_1)
{
  int iVar1;
  
  if ((param_1 == 0x8f) &&
     (iVar1 = x002_get_unit_record(0x8f), *(short *)(iVar1 + 0x82) != *(short *)(iVar1 + 0x10))) {
    x012_unit_set_ai_mode(0x8f,1);
  }
  return 0;
}

ORIG(0x06060110) undefined4 f_06060110(void)
{
  int iVar1;
  
  x002_flag_clear(0x139);
  x002_flag_clear(0x13a);
  x002_flag_clear(0x135);
  iVar1 = x002_get_unit_record(0x15);
  if (*(short *)(iVar1 + 0x82) < 1) {
    *(short *)(iVar1 + 0x82) = *(short *)(iVar1 + 0x10);
  }
  iVar1 = x002_get_unit_record(0x16);
  if (*(short *)(iVar1 + 0x82) < 1) {
    *(short *)(iVar1 + 0x82) = *(short *)(iVar1 + 0x10);
  }
  iVar1 = x002_get_unit_record(0x17);
  if (*(short *)(iVar1 + 0x82) < 1) {
    *(short *)(iVar1 + 0x82) = *(short *)(iVar1 + 0x10);
  }
  return 1;
}

ORIG(0x0606018C) undefined4 f_0606018C(void)
{
  u32 pipe_frame[47];   /* the stack locals at Ghidra's offsets */
  short sVar1;
  short sVar3;
  int iVar2;
  int iVar4;
  undefined1 uVar5;
  int iVar6;
  
  sVar3 = (*(code *)0x2431230)(1,((short *)((u8 *)pipe_frame + 0x0)));
  iVar6 = 0;
  iVar4 = *(int *)((*(u8 *volatile *)0x0606307C) + 4);
  if (0 < sVar3) {
    do {
      iVar2 = x002_get_unit_record((int)((short *)((u8 *)pipe_frame + 0x0))[iVar6]);
      sVar1 = ((short *)((u8 *)pipe_frame + 0x0))[iVar6];
      if (sVar1 == 0x15) {
        *(char *)(iVar2 + 0x7c) = (char)*(undefined2 *)(iVar4 + 0x40);
        *(char *)(iVar2 + 0x7e) = (char)*(undefined2 *)(iVar4 + 0x42);
        *(ushort *)(iVar2 + 0x80) = (*(byte *)(iVar4 + 0x4e) >> 5) * 0x2000;
        uVar5 = 2;
LAB_06060286:
        *(undefined1 *)(iVar2 + 0x98) = uVar5;
      }
      else {
        if (sVar1 < 0x16) {
          if (sVar1 != 0x14) goto LAB_06060284;
          *(char *)(iVar2 + 0x7c) = (char)*(undefined2 *)(iVar4 + 0xc);
          *(char *)(iVar2 + 0x7e) = (char)*(undefined2 *)(iVar4 + 0xe);
          *(ushort *)(iVar2 + 0x80) = (*(byte *)(iVar4 + 0x1a) >> 5) * 0x2000;
          uVar5 = 2;
          goto LAB_06060286;
        }
        if (sVar1 != 0x1d) {
LAB_06060284:
          uVar5 = 0;
          goto LAB_06060286;
        }
        *(char *)(iVar2 + 0x7c) = (char)*(undefined2 *)(iVar4 + 0x74);
        *(char *)(iVar2 + 0x7e) = (char)*(undefined2 *)(iVar4 + 0x76);
        *(undefined1 *)(iVar2 + 0x98) = 2;
        *(ushort *)(iVar2 + 0x80) = (*(byte *)(iVar4 + 0x82) >> 5) * 0x2000;
      }
      iVar6 = (int)(short)((short)iVar6 + 1);
    } while (iVar6 < sVar3);
  }
  return 1;
}

ORIG(0x060602D0) undefined4 f_060602D0(int param_1)
{
  u32 pipe_frame[47];   /* the stack locals at Ghidra's offsets */
  short sVar1;
  int iVar2;
  undefined4 uVar3;
  short sVar5;
  int iVar4;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  
  iVar2 = x002_flag_test(0x310);
  uVar3 = 0;
  if ((iVar2 == 0) && (uVar3 = 0, *(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x04')) {
    sVar5 = f_06060408(0);
    if ((sVar5 == 0) && (iVar2 = x002_flag_test(0x210), iVar2 == 0)) {
      return 0;
    }
    sVar5 = (*(code *)0x2431230)(1,((short *)((u8 *)pipe_frame + 0x0)));
    iVar8 = 0;
    iVar9 = 0;
    iVar7 = 0;
    iVar2 = *(int *)((*(u8 *volatile *)0x0606307C) + 4);
    if (0 < sVar5) {
      do {
        sVar1 = ((short *)((u8 *)pipe_frame + 0x0))[iVar7];
        if (((1 < (ushort)(sVar1 - 0x14U)) && (sVar1 != 0x1d)) &&
           (iVar4 = x002_get_unit_record((s16)((int)sVar1)), 0 < *(short *)(iVar4 + 0x82))) {
          iVar6 = iVar9 * 0x34 + iVar2 + 10;
          *(char *)(iVar4 + 0x7c) = (char)*(undefined2 *)(iVar6 + 2);
          *(char *)(iVar4 + 0x7e) = (char)*(undefined2 *)(iVar6 + 4);
          *(ushort *)(iVar4 + 0x80) = (ushort)(*(byte *)(iVar6 + 0x10) >> 5) << 0xd;
          *(short *)(param_1 + iVar8 * 2) = ((short *)((u8 *)pipe_frame + 0x0))[iVar7];
          iVar9 = (int)(short)((short)iVar9 + 1);
          iVar8 = (int)(short)((short)iVar8 + 1);
        }
        iVar7 = (int)(short)((short)iVar7 + 1);
      } while (iVar7 < sVar5);
    }
    *(undefined2 *)(param_1 + iVar8 * 2) = 0xffff;
    uVar3 = 1;
  }
  return uVar3;
}

ORIG(0x06060488) undefined4 f_06060488(short param_1,int param_2,int param_3,short param_4)
{
  short sVar1;
  uint uVar2;
  int iVar3;
  short *psVar4;
  
  uVar2 = x012_unit_slot_flags((s16)((int)param_1));
  if ((((uVar2 & 0x800) != 0) && (iVar3 = x002_flag_test(0x211), iVar3 == 0)) && (0 < param_4)) {
    iVar3 = 0;
    do {
      sVar1 = *(short *)(param_2 + iVar3 * 2);
      if ((1 < (ushort)(sVar1 - 0x14U)) && (sVar1 != 0x1d)) {
        psVar4 = (short *)(iVar3 * 2 + param_3);
        *psVar4 = *psVar4 + 10;
      }
      iVar3 = (int)(short)((short)iVar3 + 1);
    } while (iVar3 < param_4);
  }
  return 0;
}

