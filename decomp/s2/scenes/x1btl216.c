/* X1BTL216.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605FC60 ((s32 (*)())0x0605FC60)
#define f_06061628 ((s32 (*)())0x06061628)
#define f_06061764 ((s32 (*)())0x06061764)
#define f_06061804 ((s32 (*)())0x06061804)
undefined4 f_0605E1FC(undefined4 param_1,undefined4 param_2,int param_3,int param_4,int param_5);
undefined4 f_0605E554(void);
undefined4 f_0605E594(void);
undefined4 f_0605E604(void);
undefined4 f_0605E67C(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
undefined4 f_0605E774(void);
undefined4 f_0605E7B4(int param_1,int param_2,int param_3,int param_4);
void f_0605EBBC(int param_1,undefined4 param_2,int param_3,int param_4);
undefined1 f_06060EE8(short param_1,undefined4 param_2,undefined4 param_3,undefined2 *param_4, undefined2 *param_5);
undefined4 f_060610A0(short param_1);
undefined4 f_06061108(short param_1,short param_2,short param_3);
undefined4 f_06061178(void);
undefined4 f_06061250(short param_1,int param_2,int param_3,short param_4);

ORIG(0x0605E1FC) undefined4 f_0605E1FC(undefined4 param_1,undefined4 param_2,int param_3,int param_4,int param_5)
{
  int iVar1;
  uint a1;
  int unaff_r8;
  int unaff_r9;
  int unaff_r10;
  int unaff_r11;
  int unaff_r12;
  int in_pr;
  
  iVar1 = x002_get_unit_record(0x92);
  if (*(short *)(iVar1 + 0x82) < 1) {
    iVar1 = x002_get_unit_record(0x92);
    if (*(char *)(iVar1 + 0x99) != '\0') {
      iVar1 = x002_flag_test(0x8b0);
      if (iVar1 == 0) {
        x002_cutscene_begin();
        (*(volatile u32 *)0x06023B04) = 0x990;
        x012_e19(0x92,0x80,param_3,param_4);
        iVar1 = x002_get_unit_record(0x92);
        s1st_debug_print_dec((u8)((uint)*(byte *)(iVar1 + 0x7c)),0x14,0x14);
        iVar1 = x002_get_unit_record(0x92);
        param_3 = 0x15;
        s1st_debug_print_dec((u8)((uint)*(byte *)(iVar1 + 0x7e)),0x14,0x15);
        iVar1 = x002_get_unit_record(0x92);
        x002_flagbyte_set(0x8b0,(u8)((uint)*(byte *)(iVar1 + 0x7c)));
        iVar1 = x002_get_unit_record(0x92);
        a1 = (uint)*(byte *)(iVar1 + 0x7e);
        x002_flagbyte_set(0x8b8,(u8)(a1));
        x012_ai_move_and_act
                  (0x92,a1,param_3,param_4,in_pr,unaff_r12,unaff_r11,unaff_r10,unaff_r9,unaff_r8,
                   param_5);
        iVar1 = x002_get_unit_record(0x92);
        *(undefined1 *)(iVar1 + 0x99) = 0;
        x002_cutscene_end();
      }
    }
  }
  iVar1 = x002_get_unit_record(0x96);
  if (*(short *)(iVar1 + 0x82) < 1) {
    iVar1 = x002_get_unit_record(0x96);
    if (*(char *)(iVar1 + 0x99) != '\0') {
      iVar1 = x002_flag_test(0x88a);
      if (iVar1 == 0) {
        x002_cutscene_begin();
        x002_flag_set(0x88a);
        (*(volatile u32 *)0x06023B04) = 0x991;
        iVar1 = 0x80;
        x012_e19(0x96,0x80,param_3,param_4);
        x012_ai_move_and_act
                  (0x96,iVar1,param_3,param_4,in_pr,unaff_r12,unaff_r11,unaff_r10,unaff_r9,unaff_r8,
                   param_5);
        iVar1 = x002_get_unit_record(0x96);
        *(undefined1 *)(iVar1 + 0x99) = 0;
        x002_cutscene_end();
      }
    }
  }
  iVar1 = x002_get_unit_record(0x94);
  if (*(short *)(iVar1 + 0x82) < 1) {
    iVar1 = x002_get_unit_record(0x94);
    if (*(char *)(iVar1 + 0x99) != '\0') {
      iVar1 = x002_flag_test(0x88b);
      if (iVar1 == 0) {
        x002_cutscene_begin();
        x002_flag_set(0x88b);
        (*(volatile u32 *)0x06023B04) = 0x992;
        iVar1 = 0x80;
        x012_e19(0x94,0x80,param_3,param_4);
        x012_ai_move_and_act
                  (0x94,iVar1,param_3,param_4,in_pr,unaff_r12,unaff_r11,unaff_r10,unaff_r9,unaff_r8,
                   param_5);
        iVar1 = x002_get_unit_record(0x94);
        *(undefined1 *)(iVar1 + 0x99) = 0;
        x002_cutscene_end();
      }
    }
  }
  iVar1 = x002_get_unit_record(0x93);
  if ((*(short *)(iVar1 + 0x82) < 1) &&
     (iVar1 = x002_get_unit_record(0x93), *(char *)(iVar1 + 0x99) != '\0')) {
    iVar1 = x002_flag_test(0x88c);
    if (iVar1 == 0) {
      x002_cutscene_begin();
      x002_flag_set(0x88c);
      iVar1 = x002_flag_test(0x88d);
      if (iVar1 == 0) {
        (*(volatile u32 *)0x06023B04) = 0x993;
      }
      else {
        (*(volatile u32 *)0x06023B04) = 0x995;
      }
      iVar1 = 0x80;
      x012_e19(0x93,0x80,param_3,param_4);
      x012_ai_move_and_act
                (0x93,iVar1,param_3,param_4,in_pr,unaff_r12,unaff_r11,unaff_r10,unaff_r9,unaff_r8,
                 param_5);
      iVar1 = x002_get_unit_record(0x93);
      *(undefined1 *)(iVar1 + 0x99) = 0;
      x002_cutscene_end();
    }
  }
  iVar1 = x002_get_unit_record(0x95);
  if ((*(short *)(iVar1 + 0x82) < 1) &&
     (iVar1 = x002_get_unit_record(0x95), *(char *)(iVar1 + 0x99) != '\0')) {
    iVar1 = x002_flag_test(0x88d);
    if (iVar1 == 0) {
      x002_cutscene_begin();
      x002_flag_set(0x88d);
      iVar1 = x002_flag_test(0x88c);
      if (iVar1 == 0) {
        (*(volatile u32 *)0x06023B04) = 0x994;
      }
      else {
        (*(volatile u32 *)0x06023B04) = 0x996;
      }
      iVar1 = 0x80;
      x012_e19(0x95,0x80,param_3,param_4);
      x012_ai_move_and_act
                (0x95,iVar1,param_3,param_4,in_pr,unaff_r12,unaff_r11,unaff_r10,unaff_r9,unaff_r8,
                 param_5);
      iVar1 = x002_get_unit_record(0x95);
      *(undefined1 *)(iVar1 + 0x99) = 0;
      x002_cutscene_end();
    }
  }
  iVar1 = x002_get_unit_record(0x21);
  if (*(short *)(iVar1 + 0x82) < 1) {
    iVar1 = x002_get_unit_record(0x21);
    if (*(char *)(iVar1 + 0x99) != '\0') {
      iVar1 = x002_flag_test(0x88e);
      if (iVar1 == 0) {
        x002_cutscene_begin();
        x002_flag_set(0x88e);
        (*(volatile u32 *)0x06023B04) = 0x997;
        iVar1 = 0x80;
        x012_e19(0x21,0x80,param_3,param_4);
        x012_ai_move_and_act
                  (0x21,iVar1,param_3,param_4,in_pr,unaff_r12,unaff_r11,unaff_r10,unaff_r9,unaff_r8,
                   param_5);
        iVar1 = x002_get_unit_record(0x21);
        *(undefined1 *)(iVar1 + 0x99) = 0;
        x002_cutscene_end();
      }
    }
  }
  return 0;
}

ORIG(0x0605E554) undefined4 f_0605E554(void)
{
  int iVar1;
  
  f_06061804();
  iVar1 = x002_flag_test(0x889);
  if ((iVar1 == 0) && (iVar1 = x002_flag_test(0x88e), iVar1 == 0)) {
    ((s32 (*)())f_0605EBBC)(0x14,0x21);
  }
  return 0;
}

ORIG(0x0605E594) undefined4 f_0605E594(void)
{
  f_06061804();
  x002_force_nibble_set(0x84,0);
  x002_flag_clear(0x88a);
  x002_flag_clear(0x88b);
  x002_flag_clear(0x88c);
  x002_flag_clear(0x88d);
  x002_flag_clear(0x88e);
  x002_flag_clear(0x889);
  x002_flagbyte_set(0x8b0,0);
  x002_flagbyte_set(0x8b8,0);
  return 0;
}

ORIG(0x0605E604) undefined4 f_0605E604(void)
{
  f_06061804();
  x002_force_nibble_set(0x84,0);
  x002_flag_clear(0x88a);
  x002_flag_clear(0x88b);
  x002_flag_clear(0x88c);
  x002_flag_clear(0x88d);
  x002_flag_clear(0x88e);
  x002_flag_clear(0x889);
  x002_flagbyte_set(0x8b0,0);
  x002_flagbyte_set(0x8b8,0);
  return 0;
}

ORIG(0x0605E67C) undefined4 f_0605E67C(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  char cVar3;
  dword dVar2;
  
  iVar1 = x002_flagbyte_get(0x8b0);
  cVar3 = iVar1 != 0;
  iVar1 = x002_flag_test(0x88a);
  if (iVar1 != 0) {
    cVar3 = cVar3 + '\x01';
  }
  iVar1 = x002_flag_test(0x88b);
  if (iVar1 != 0) {
    cVar3 = cVar3 + '\x01';
  }
  iVar1 = x002_flag_test(0x88c);
  if (iVar1 != 0) {
    cVar3 = cVar3 + '\x01';
  }
  iVar1 = x002_flag_test(0x88d);
  if (iVar1 != 0) {
    cVar3 = cVar3 + '\x01';
  }
  iVar1 = x002_flag_test(0x88e);
  if (iVar1 != 0) {
    cVar3 = cVar3 + '\x01';
  }
  iVar1 = x002_get_unit_record(0x20);
  if (*(short *)(iVar1 + 0x82) < 1) {
    dVar2 = 0x9a4;
  }
  else {
    iVar1 = x002_flag_test(0x888);
    if (iVar1 == 0) {
      dVar2 = 0x9a2;
      if (3 < *(byte *)((*(volatile u32 *)0x0602A054) + 0x11f)) {
        dVar2 = 0x9a3;
      }
    }
    else {
      dVar2 = 0x9a5;
      if (cVar3 != '\0') {
        dVar2 = 0x9a6;
      }
    }
  }
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = dVar2;
  x012_e19(0x3c,0x80,param_3,param_4);
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E774) undefined4 f_0605E774(void)
{
  int iVar1;
  
  iVar1 = f_0605FC60(0x68);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = f_0605FC60(0x6a);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = f_0605FC60(0x6b);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = f_0605FC60(0x69);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  return 0;
}

ORIG(0x0605E7B4) undefined4 f_0605E7B4(int param_1,int param_2,int param_3,int param_4)
{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  dword dVar8;
  dword dVar9;
  int a3;
  int iVar10;
  int in_stack_ffffffd4;
  int in_stack_ffffffd8;
  
  if (param_1 == 1) {
    x002_cutscene_begin();
    iVar5 = x012_unit_path_to((*(volatile u32 *)0x06061CF0),param_2,param_3,param_4,in_stack_ffffffd4,
                              in_stack_ffffffd8);
    *(dword *)(iVar5 + 0x1c) = *(int *)(iVar5 + 0x1c) - 0x9999;
    iVar5 = x012_unit_path_to((*(volatile u32 *)0x06061CF0),param_2,param_3,param_4,in_stack_ffffffd4,
                              in_stack_ffffffd8);
    *(dword *)(iVar5 + 0x20) = *(int *)(iVar5 + 0x20) - 0x9999;
    iVar5 = x012_unit_path_to((*(volatile u8 *)0x06061CF4),param_2,param_3,param_4,in_stack_ffffffd4,
                              in_stack_ffffffd8);
    *(dword *)(iVar5 + 0x1c) = *(int *)(iVar5 + 0x1c) - 0x9999;
    iVar5 = x012_unit_path_to((*(volatile u8 *)0x06061CF4),param_2,param_3,param_4,in_stack_ffffffd4,
                              in_stack_ffffffd8);
    *(dword *)(iVar5 + 0x20) = *(int *)(iVar5 + 0x20) - 0x9999;
    iVar5 = x002_get_unit_record((*(volatile u32 *)0x06061CF0));
    uVar6 = (uint)*(byte *)(iVar5 + 0x7c);
    iVar5 = x002_get_unit_record((*(volatile u8 *)0x06061CF4));
    uVar7 = (uint)*(byte *)(iVar5 + 0x7c);
    iVar5 = x002_get_unit_record((*(volatile u32 *)0x06061CF0));
    bVar1 = *(byte *)(iVar5 + 0x7e);
    iVar5 = x002_get_unit_record((*(volatile u8 *)0x06061CF4));
    bVar2 = *(byte *)(iVar5 + 0x7e);
    x012_ai_strategy_item((*(volatile u32 *)0x06061CF0),0x5900000,0x6300000,param_4,uVar6);
    dVar9 = 0x5f00000;
    iVar5 = 1;
    x012_ai_return_home_ex(0x5900000,-1,0x5f00000,1,uVar6,uVar7);
    *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
    x012_occ_clear();
    dVar8 = 0x6061bb0;
    x012_path_dirs((*(volatile u32 *)0x06061CF0),0x6061bb0,dVar9,iVar5,uVar6,uVar7);
    x012_ai_return_home((*(volatile u32 *)0x06061CF0),dVar8,dVar9,iVar5,uVar6);
    x012_e36((*(volatile u32 *)0x06061CF0),2);
    x012_AI((*(volatile u32 *)0x06061CF0),(uVar6 * 0x20 + 0x10) * 0x10000,((uint)bVar1 * 0x20 + 0x10) * 0x10000,
            iVar5,uVar6);
    x012_unit_slot_flags((*(volatile u32 *)0x06061CF0));
    x003_msg_arg_set((*(volatile u32 *)0x06061CF0),1);
    iVar5 = 0x90;
    iVar10 = 1;
    x003_msg_window(0x97c,0xa0,0x90,1);
    dVar8 = 0x6061bb0;
    x012_path_dirs((*(volatile u8 *)0x06061CF4),0x6061bb0,iVar5,iVar10,uVar6,uVar7);
    x012_ai_return_home((*(volatile u8 *)0x06061CF4),dVar8,iVar5,iVar10,uVar6);
    x012_e36((*(volatile u8 *)0x06061CF4),2);
    x012_AI((*(volatile u8 *)0x06061CF4),(uVar7 * 0x20 + 0x10) * 0x10000,((uint)bVar2 * 0x20 + 0x10) * 0x10000,
            iVar10,uVar6);
    x012_unit_slot_flags((*(volatile u8 *)0x06061CF4));
    x003_msg_arg_set((*(volatile u8 *)0x06061CF4),1);
    x003_msg_window(0x97c,0xa0,0x90,1);
  }
  else {
    if (param_1 != 2) {
      return 0;
    }
    x002_cutscene_begin();
    iVar5 = x012_unit_path_to((*(volatile u8 *)0x06061CF8),param_2,param_3,param_4,in_stack_ffffffd4,
                              in_stack_ffffffd8);
    *(dword *)(iVar5 + 0x1c) = *(int *)(iVar5 + 0x1c) - 0x9999;
    iVar5 = x012_unit_path_to((*(volatile u8 *)0x06061CF8),param_2,param_3,param_4,in_stack_ffffffd4,
                              in_stack_ffffffd8);
    *(dword *)(iVar5 + 0x20) = *(int *)(iVar5 + 0x20) - 0x9999;
    iVar5 = x012_unit_path_to((*(volatile u8 *)0x06061CFC),param_2,param_3,param_4,in_stack_ffffffd4,
                              in_stack_ffffffd8);
    *(dword *)(iVar5 + 0x1c) = *(int *)(iVar5 + 0x1c) - 0x9999;
    iVar5 = x012_unit_path_to((*(volatile u8 *)0x06061CFC),param_2,param_3,param_4,in_stack_ffffffd4,
                              in_stack_ffffffd8);
    *(dword *)(iVar5 + 0x20) = *(int *)(iVar5 + 0x20) - 0x9999;
    iVar5 = x012_unit_path_to((*(volatile u8 *)0x06061D00),param_2,param_3,param_4,in_stack_ffffffd4,
                              in_stack_ffffffd8);
    *(dword *)(iVar5 + 0x1c) = *(int *)(iVar5 + 0x1c) - 0x9999;
    iVar5 = x012_unit_path_to((*(volatile u8 *)0x06061D00),param_2,param_3,param_4,in_stack_ffffffd4,
                              in_stack_ffffffd8);
    *(dword *)(iVar5 + 0x20) = *(int *)(iVar5 + 0x20) - 0x9999;
    iVar5 = x002_get_unit_record((*(volatile u8 *)0x06061CF8));
    uVar6 = (uint)*(byte *)(iVar5 + 0x7c);
    iVar5 = x002_get_unit_record((*(volatile u8 *)0x06061CFC));
    uVar7 = (uint)*(byte *)(iVar5 + 0x7c);
    iVar5 = x002_get_unit_record((*(volatile u8 *)0x06061D00));
    bVar1 = *(byte *)(iVar5 + 0x7c);
    iVar5 = x002_get_unit_record((*(volatile u8 *)0x06061CF8));
    bVar2 = *(byte *)(iVar5 + 0x7e);
    iVar5 = x002_get_unit_record((*(volatile u8 *)0x06061CFC));
    bVar3 = *(byte *)(iVar5 + 0x7e);
    iVar5 = x002_get_unit_record((*(volatile u8 *)0x06061D00));
    bVar4 = *(byte *)(iVar5 + 0x7e);
    x012_ai_strategy_item((*(volatile u8 *)0x06061CF8),0x5900000,0x6300000,param_4,uVar6);
    dVar9 = 0x5f00000;
    iVar5 = 1;
    x012_ai_return_home_ex(0x5900000,-1,0x5f00000,1,uVar6,uVar7);
    *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
    x012_occ_clear();
    dVar8 = 0x6061bb0;
    x012_path_dirs((*(volatile u8 *)0x06061CF8),0x6061bb0,dVar9,iVar5,uVar6,uVar7);
    x012_ai_return_home((*(volatile u8 *)0x06061CF8),dVar8,dVar9,iVar5,uVar6);
    x012_e36((*(volatile u8 *)0x06061CF8),2);
    x012_AI((*(volatile u8 *)0x06061CF8),(uVar6 * 0x20 + 0x10) * 0x10000,((uint)bVar2 * 0x20 + 0x10) * 0x10000,iVar5
            ,uVar6);
    x012_unit_slot_flags((*(volatile u8 *)0x06061CF8));
    x003_msg_arg_set((*(volatile u8 *)0x06061CF8),1);
    iVar10 = 0x90;
    a3 = 1;
    iVar5 = iVar10;
    x003_msg_window(0x97c,0xa0,0x90,1);
    dVar8 = 0x6061bb0;
    x012_path_dirs((*(volatile u8 *)0x06061CFC),0x6061bb0,iVar5,a3,uVar6,uVar7);
    x012_ai_return_home((*(volatile u8 *)0x06061CFC),dVar8,iVar5,a3,uVar6);
    x012_e36((*(volatile u8 *)0x06061CFC),2);
    x012_AI((*(volatile u8 *)0x06061CFC),(uVar7 * 0x20 + 0x10) * 0x10000,((uint)bVar3 * 0x20 + 0x10) * 0x10000,a3,
            uVar6);
    x012_unit_slot_flags((*(volatile u8 *)0x06061CFC));
    x003_msg_arg_set((*(volatile u8 *)0x06061CFC),1);
    iVar5 = 1;
    x003_msg_window(0x97c,0xa0,0x90,1);
    dVar8 = 0x6061bb0;
    x012_path_dirs((*(volatile u8 *)0x06061D00),0x6061bb0,iVar10,iVar5,uVar6,uVar7);
    x012_ai_return_home((*(volatile u8 *)0x06061D00),dVar8,iVar10,iVar5,uVar6);
    x012_e36((*(volatile u8 *)0x06061D00),2);
    x012_AI((*(volatile u8 *)0x06061D00),((uint)bVar1 * 0x20 + 0x10) * 0x10000,((uint)bVar4 * 0x20 + 0x10) * 0x10000
            ,iVar5,uVar6);
    x012_unit_slot_flags((*(volatile u8 *)0x06061D00));
    x003_msg_arg_set((*(volatile u8 *)0x06061D00),1);
    x003_msg_window(0x97c,0xa0,0x90,1);
  }
  x002_cutscene_end();
  return 1;
}

ORIG(0x0605EBBC) void f_0605EBBC(int param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  int a1;
  int a2;
  int a4;
  undefined2 in_stack_ffffffde;
  int a5;
  
  a4 = 0x210001;
  a5 = ((u32)((u32)(u16)(0xffff) << 16) | (u32)(u16)(in_stack_ffffffde));
  iVar1 = x002_flag_test(0x889);
  if (iVar1 == 0) {
    x002_flag_set(0x889);
    x002_cutscene_begin();
    (*(volatile u32 *)0x06023B04) = 0x998;
    iVar1 = 1;
    x012_unit_has_held_triggers(0x21, 0x1);
    x012_ai_return_home(0x21,iVar1,param_3,param_4,a4);
    x012_unit_set_trigger_mask(0x21,param_1);
    x012_e19(0x21,0x80,param_3,param_4);
    x012_e19(0x1d,0x80,param_3,param_4);
    iVar1 = 1;
    x012_unit_has_held_triggers(0x21, 0x1);
    x012_ai_return_home(0x21,iVar1,param_3,param_4,a4);
    x012_unit_set_trigger_mask(0x21,0x1d);
    x012_e19(0x21,0x80,param_3,param_4);
    x012_e19(0x1d,0x80,param_3,param_4);
    iVar1 = 1;
    x012_unit_has_held_triggers(0x21, 0x1);
    x012_ai_return_home(0x21,iVar1,param_3,param_4,a4);
    x012_e19(0x21,0x80,param_3,param_4);
    a2 = 0xb4;
    iVar1 = a2;
    x012_round_begin(0x3d,0x80,0xb4);
    a1 = 2;
    x012_unit_has_held_triggers(0x21, 0x2);
    x012_ai_return_home(0x21,a1,iVar1,param_4,a4);
    x012_e19(0x21,0x80,iVar1,param_4);
    x012_round_begin(0x3d,0x80,0xb4);
    iVar1 = 1;
    x012_unit_has_held_triggers(0x21, 0x1);
    x012_ai_return_home(0x21,iVar1,a2,param_4,a4);
    iVar1 = 0x14;
    x012_unit_set_trigger_mask(0x21,0x14);
    x012_cost_fill(10,iVar1,a2,param_4,a4,a5);
    x012_e19(0x21,0x80,a2,param_4);
    x012_map_terrain(0x21,0x101,a2);
    x002_force_nibble_set(0x84,(u8)((uint)*(byte *)((*(volatile u32 *)0x0602A054) + 0x102)));
    iVar1 = 2;
    x012_unit_has_held_triggers(0x21, 0x2);
    x012_ai_return_home(0x21,iVar1,a2,param_4,a4);
    x012_e19(0x21,0x80,a2,param_4);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x06060EE8) undefined1 f_06060EE8(short param_1,undefined4 param_2,undefined4 param_3,undefined2 *param_4, undefined2 *param_5)
{
  bool bVar1;
  short sVar4;
  int iVar2;
  int iVar3;
  int iVar5;
  int iVar6;
  
  iVar6 = (int)param_1;
  if (iVar6 < 0x82) {
    if (iVar6 < 0x80) {
      if (iVar6 != 0x20) {
        return 0;
      }
      iVar6 = x002_flag_test(0x888);
      if (iVar6 == 0) {
        x002_flag_set(0x13b);
        iVar6 = x002_get_unit_record(0x21);
        sVar4 = f_06061628(0,(u8)(*(undefined1 *)(iVar6 + 0x7c)),(u8)(*(undefined1 *)(iVar6 + 0x7e)));
        iVar5 = 3;
        if (sVar4 == 1) {
          iVar6 = 0x20;
        }
        else {
          iVar6 = x002_get_unit_record(0x20);
          iVar5 = 0;
          if ((*(uint *)(iVar6 + 0x74) & 0xfffffff0) == 3) {
            return 0;
          }
          iVar6 = 0x20;
        }
      }
      else {
        iVar5 = 1;
        iVar6 = 0x20;
      }
    }
    else {
      bVar1 = false;
      iVar5 = 0x8c;
      do {
        iVar2 = x002_get_unit_record(iVar5);
        if (*(byte *)(iVar2 + 0x98) < 0x80) {
          bVar1 = true;
          break;
        }
        iVar5 = (int)(short)((short)iVar5 + 1);
      } while (iVar5 < 0x91);
      iVar5 = 0;
      iVar2 = 0x83;
      do {
        iVar3 = x002_get_unit_record(iVar2);
        if (*(short *)(iVar3 + 0x82) < 1) {
          iVar5 = 1;
          break;
        }
        iVar2 = (int)(short)((short)iVar2 + 1);
      } while (iVar2 < 0x88);
      if (!bVar1) {
        return 0;
      }
      if (iVar5 == 0) {
        return 0;
      }
    }
    x012_unit_set_ai_mode(iVar6,iVar5);
  }
  else {
    if (0x8b < iVar6) {
      return 0;
    }
    if (iVar6 < 0x8a) {
      return 0;
    }
    if (2 < *(byte *)((*(volatile u32 *)0x0602A054) + 0x11f)) {
      return 0;
    }
    iVar6 = x002_get_unit_record(iVar6);
    if (*(char *)(iVar6 + 0xaf) != '!') {
      if (*(short *)(iVar6 + 0x82) == *(short *)(iVar6 + 0x10)) {
        *param_4 = 99;
        param_4[3] = 0;
        param_4[4] = 0xffff;
        *param_5 = 0xffff;
        param_5[1] = 0xffff;
        return 1;
      }
      return 0;
    }
  }
  return 0;
}

ORIG(0x060610A0) undefined4 f_060610A0(short param_1)
{
  word wVar1;
  int iVar2;
  
  iVar2 = x002_get_unit_record((s16)((int)param_1));
  if (0x7f < *(byte *)(iVar2 + 0x98)) {
    switch((int)param_1) {
    case 0x8c:
    case 0x8d:
      wVar1 = 0x213;
      break;
    case 0x8e:
    case 0x8f:
    case 0x90:
      wVar1 = 0x214;
      break;
    default:
      goto LAB_060610f0;
    }
    iVar2 = x002_flag_test((int)(short)wVar1);
    if (iVar2 != 0) {
      return 1;
    }
  }
LAB_060610f0:
  return 0;
}

ORIG(0x06061108) undefined4 f_06061108(short param_1,short param_2,short param_3)
{
  undefined4 uVar1;
  short sVar2;
  
  if (param_1 < (short)0x91) {
    uVar1 = 1;
    if ((short)0x8b < param_1) {
      sVar2 = f_06061628(5,(s16)((int)param_2),(int)param_3);
      uVar1 = 1;
      if (sVar2 == 0) {
        uVar1 = 0;
      }
    }
  }
  else {
    uVar1 = 1;
  }
  return uVar1;
}

ORIG(0x06061178) undefined4 f_06061178(void)
{
  int iVar1;
  int iVar2;
  
  iVar1 = x002_get_unit_record(0x92);
  *(undefined1 *)(iVar1 + 0x96) = 0;
  iVar1 = x002_get_unit_record(0x93);
  *(undefined1 *)(iVar1 + 0x96) = 0;
  iVar1 = x002_get_unit_record(0x94);
  *(undefined1 *)(iVar1 + 0x96) = 0;
  iVar1 = x002_get_unit_record(0x95);
  *(undefined1 *)(iVar1 + 0x96) = 0;
  iVar1 = x002_get_unit_record(0x96);
  *(undefined1 *)(iVar1 + 0x96) = 0;
  iVar1 = x002_get_unit_record(0x21);
  *(undefined1 *)(iVar1 + 0x96) = 0;
  f_06061764();
  iVar1 = x002_get_unit_record(0x20);
  iVar2 = x002_flag_test(0x888);
  if (iVar2 == 0) {
    *(undefined1 *)(iVar1 + 0x7c) = 0x1b;
    *(undefined1 *)(iVar1 + 0x7e) = 0x15;
    *(undefined1 *)(iVar1 + 0x7d) = 0;
    *(word *)(iVar1 + 0x80) = 0x4000;
  }
  else {
    *(undefined1 *)(iVar1 + 0x7c) = 0x15;
    *(undefined1 *)(iVar1 + 0x7e) = 0x1b;
    *(undefined1 *)(iVar1 + 0x7d) = 0;
    *(undefined2 *)(iVar1 + 0x80) = 0;
  }
  *(undefined1 *)(iVar1 + 0x47) = 0;
  return 1;
}

ORIG(0x06061250) undefined4 f_06061250(short param_1,int param_2,int param_3,short param_4)
{
  uint uVar1;
  int iVar2;
  short sVar3;
  short *psVar4;
  int iVar5;
  
  uVar1 = x012_unit_slot_flags((s16)((int)param_1));
  if (((uVar1 & 0x2000) != 0) && (iVar5 = 0, 0 < param_4)) {
    do {
      psVar4 = (short *)(iVar5 * 2 + param_2);
      iVar2 = x002_get_unit_record((int)*psVar4);
      if (*(char *)(iVar2 + 0x97) == '\a') {
        iVar2 = x002_get_unit_record((int)*psVar4);
        switch(*(undefined1 *)(iVar2 + 0x78)) {
        case 0x49:
          psVar4 = (short *)(iVar5 * 2 + param_3);
          sVar3 = *psVar4 + 0xf;
          break;
        case 0x4a:
          psVar4 = (short *)(iVar5 * 2 + param_3);
          sVar3 = *psVar4 + 7;
          break;
        case 0x4b:
          psVar4 = (short *)(iVar5 * 2 + param_3);
          sVar3 = *psVar4 + 0xb;
          break;
        case 0x4c:
          psVar4 = (short *)(iVar5 * 2 + param_3);
          sVar3 = *psVar4 + 0xd;
          break;
        case 0x4d:
          psVar4 = (short *)(iVar5 * 2 + param_3);
          sVar3 = *psVar4 + 9;
          break;
        default:
          goto switchD_060612ae_default;
        }
LAB_0606130a:
        *psVar4 = sVar3;
      }
      else if (*psVar4 == 0x21) {
        psVar4 = (short *)(iVar5 * 2 + param_3);
        sVar3 = *psVar4 + 5;
        goto LAB_0606130a;
      }
switchD_060612ae_default:
      iVar5 = (int)(short)((short)iVar5 + 1);
    } while (iVar5 < param_4);
  }
  return 0;
}

