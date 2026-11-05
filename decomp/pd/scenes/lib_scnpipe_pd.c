/* lib_scnpipe_pd.c: functions two or more of PD's scene files share (the batches' PAIR and LIB lines), drafted from Ghidra's
 * export by tools/decomp/ghidra2c.py and tested by tools/decomp/scene_pipe.py, which appends them here; to be named
 * and read. Each block is written from the file its batch names (pd_<file>_<address>; files are PD's); the in-file addresses it uses
 * are LIBSYMs (pds_<file>_<address>, or the name a lib file already gives the address). Ghidra's types carry a gh_
 * prefix here (ghidra.h's own names would reach every file compiled after this one). */
#include "scene.h"

#pragma GCC diagnostic push
#pragma GCC diagnostic warning "-Wint-conversion"
#pragma GCC diagnostic warning "-Wincompatible-pointer-types"
#ifndef GH_CONCAT44
typedef unsigned char gh_undefined, gh_undefined1, gh_byte;
typedef unsigned short gh_undefined2, gh_word, gh_ushort;
typedef unsigned int gh_undefined4, gh_dword, gh_uint;
typedef unsigned long long gh_undefined8, gh_ulonglong;
typedef long long gh_longlong;
typedef int gh_bool;
typedef s32 gh_code();
#define GH_CONCAT44(hi, lo) (((unsigned long long)(u32)(hi) << 32) | (u32)(lo))
#endif

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTLP01 ---- */
extern void pd_btlp01_0605EBB4(int param_1);
extern void pd_btlp01_0605FFC0(int param_1,int param_2,int param_3,int param_4);
extern int pd_btlp01_0606000C(int param_1,gh_undefined4 param_2,int param_3,int param_4);
extern void pd_btlp01_06060C18(short *param_1);
extern void pd_btlp01_06061680(void);
/* X1BTLP01 0x0605EBB4: LIB, 9 files */
LIBSYM(X1BTLP01, 0x0605EC30) extern u8 pds_btlp01_0605EC30[];
LIBSYM(X1BTLP01, 0x06061754) extern u8 pds_btlp01_06061754[];
LIB(X1BTLP01, 0x0605EBB4) void pd_btlp01_0605EBB4(int param_1)
{
  gh_uint uVar1;
  int iVar2;
  short *psVar3;
  
  psVar3 = (short *)((u32)((u32)&pds_btlp01_06061754));
  iVar2 = 0;
  do {
    iVar2 = iVar2 + 1;
    if (*psVar3 == param_1) break;
    psVar3 = psVar3 + 0xe;
  } while (iVar2 < 0x3c);
  iVar2 = x002_promotion_tier(param_1);
  uVar1 = iVar2 * 8 | 4;
  (*(gh_code *)0x2431280)
            ((int)psVar3[1],0x210000,(gh_uint)*(gh_ushort *)((int)psVar3 + uVar1 + 4) * 0x800,
             (gh_uint)*(gh_ushort *)((int)psVar3 + uVar1 + 6) << 4,((u32)((u32)&pds_btlp01_0605EC30)),0x210000);
  s1st_load_wait();
  return;
}

/* X1BTLP01 0x0605FFC0: LIB, 10 files */
LIB(X1BTLP01, 0x0605FFC0) void pd_btlp01_0605FFC0(int param_1,int param_2,int param_3,int param_4)
{
  gh_bool bVar1;
  int iVar2;
  
  iVar2 = x002_flag_test(0x103);
  if ((iVar2 != 0) && (bVar1 = param_2 < 5, param_2 = 1, bVar1)) {
    param_2 = 0;
  }
  (*(volatile u32 *)0x06023B04) = param_2 + 0xa6b;
  x012_e19(param_1,0x80,param_3,param_4);
  return;
}

/* X1BTLP01 0x0606000C: LIB, 10 files */
LIBSYM(X1BTLP01, 0x0605FD18) extern u8 pds_btlp01_0605FD18[];
LIBSYM(X1BTLP01, 0x0605FD44) extern u8 pds_btlp01_0605FD44[];
LIBSYM(X1BTLP01, 0x0605FD80) extern u8 pds_btlp01_0605FD80[];
LIBSYM(X1BTLP01, 0x0605FE00) extern u8 pds_btlp01_0605FE00[];
LIBSYM(X1BTLP01, 0x0605FF18) extern u8 pds_btlp01_0605FF18[];
LIBSYM(X1BTLP01, 0x0605FF48) extern u8 pds_btlp01_0605FF48[];
LIBSYM(X1BTLP01, 0x0605FF78) extern u8 pds_btlp01_0605FF78[];
LIB(X1BTLP01, 0x0606000C) int pd_btlp01_0606000C(int param_1,gh_undefined4 param_2,int param_3,int param_4)
{
  gh_word wVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  gh_undefined4 uVar5;
  gh_dword dVar6;
  int iVar7;
  int unaff_r11;
  int in_pr;
  
  iVar7 = 0x80;
  do {
    iVar2 = x002_get_unit_record(iVar7);
    if (((*(short *)(iVar2 + 0x82) == 0) && (*(char *)(iVar2 + 0x99) != '\0')) &&
       (((int)*(char *)(iVar2 + 0xf) & 0x80U) != 0)) {
      ((s32 (*)())((u32)&pds_btlp01_0605FF48))(iVar7);
    }
    iVar7 = iVar7 + 1;
  } while (iVar7 < 0xbc);
  iVar7 = ((s32 (*)())((u32)&pds_btlp01_0605FD18))();
  if (((param_1 == iVar7) && (*(*(s16 *volatile *)0x060545E4) == 0)) && (0 < (*(s16 *volatile *)0x060545E4)[3])) {
    iVar7 = (int)(*(s16 *volatile *)0x060545E4)[4];
    if (iVar7 < 0x80) {
      return 0;
    }
    iVar2 = x002_get_unit_record(iVar7);
    if (*(short *)(iVar2 + 0x82) < 1) {
      iVar2 = ((s32 (*)())((u32)&pds_btlp01_0605FD44))(*(gh_undefined1 *)(iVar2 + 0x78));
      if (iVar2 == 0) {
        return 0;
      }
      iVar3 = ((s32 (*)())((u32)&pds_btlp01_0605FE00))();
      iVar4 = ((s32 (*)())((u32)&pds_btlp01_0605FF78))(0);
      if (iVar3 <= iVar4) {
        return 0;
      }
      iVar3 = ((s32 (*)())((u32)&pds_btlp01_0605FF18))(iVar7);
      if (iVar3 != -1) {
        x002_cutscene_begin();
        iVar3 = 0;
        ((s32 (*)())0x06070474)(iVar7, 0x0);
        x012_cost_fill(0xf,iVar3,param_3,param_4,in_pr,unaff_r11);
        x012_ai_strategy_magic(iVar7,1,param_3,param_4,in_pr,unaff_r11);
        iVar3 = param_1;
        x012_unit_set_trigger_mask(iVar7,param_1);
        x012_cost_fill(0xf,iVar3,param_3,param_4,in_pr,unaff_r11);
        uVar5 = ((s32 (*)())((u32)&pds_btlp01_0605FD80))(iVar2);
        ((s32 (*)())pd_btlp01_0605FFC0)(iVar7,uVar5);
        x003_msg_arg_set(iVar7,1);
        (*(volatile u32 *)0x06023B04) = 0xa68;
        x012_e19(-1,0x80,param_3,param_4);
        while ((*(volatile u16 *)0x060214AC) != 0) {
          s1st_wait_frames(1);
        }
        iVar2 = (*(gh_code *)0x606809c)(0);
        x003_windows_close_all();
        if (iVar2 == 0) {
          iVar2 = x012_unit_path_to(param_1,1,param_3,param_4,in_pr,unaff_r11);
          iVar3 = *(int *)(iVar2 + 0x14);
          x012_AI(iVar7,*(int *)(iVar2 + 0xc),iVar3,param_4,in_pr);
          x012_unit_slot_flags(iVar7);
          x012_ai_strategy_magic(param_1,1,iVar3,param_4,in_pr,unaff_r11);
          dVar6 = 0x10000000;
          x012_ai_strategy_item(iVar7,0x10000000,0x10000000,param_4,in_pr);
          x003_msg_arg_set(param_1,1);
          x003_msg_arg_set(iVar7,1);
          (*(volatile u32 *)0x06023B04) = 0xa69;
          x012_e19(-1,0x80,dVar6,param_4);
          wVar1 = 0x107;
        }
        else {
          x012_ai_strategy_magic(param_1,1,param_3,param_4,in_pr,unaff_r11);
          dVar6 = 0x10000000;
          x012_ai_strategy_item(iVar7,0x10000000,0x10000000,param_4,in_pr);
          x003_msg_arg_set(iVar7,1);
          (*(volatile u32 *)0x06023B04) = 0xa6a;
          x012_e19(-1,0x80,dVar6,param_4);
          ((s32 (*)())((u32)&pds_btlp01_0605FF48))(iVar7);
          wVar1 = 0x103;
        }
        s1st_sound_cmd((int)(short)wVar1);
        s1st_jingle_wait();
        s1st_wait_frames(2);
        x003_windows_close_all();
        ((s32 (*)())0x060545D8)(iVar7);
        iVar2 = x002_get_unit_record(iVar7);
        *(gh_undefined1 *)(iVar2 + 0x99) = 0;
        iVar2 = x002_get_unit_record(iVar7);
        *(gh_undefined1 *)(iVar2 + 0x98) = 0;
        x002_cutscene_end();
        return iVar7;
      }
    }
  }
  return 0;
}

/* X1BTLP01 0x06060C18: LIB, 10 files */
LIBSYM(X1BTLP01, 0x060649E8) extern u8 pds_btlp01_060649E8[];
LIB(X1BTLP01, 0x06060C18) void pd_btlp01_06060C18(short *param_1)
{
  short *psVar1;
  short *psVar2;
  int iVar3;
  short *psVar4;
  int iVar5;
  
  iVar5 = 0;
  if ((*(*(s8 *volatile *)((u32)((u32)&pds_btlp01_060649E8))) & 2) != 0) {
    psVar2 = param_1 + 1;
    do {
      if (*param_1 == -1) break;
      iVar3 = 0;
      psVar1 = (short *)(((0x3f - *psVar2) * 0x40 + (int)*param_1) * 8 + 0x2c0000);
      psVar4 = param_1;
      do {
        if (psVar4[2] != -1) {
          *psVar1 = psVar4[2];
        }
        psVar1 = psVar1 + 1;
        iVar3 = iVar3 + 1;
        psVar4 = psVar4 + 1;
      } while (iVar3 < 4);
      psVar2 = psVar2 + 6;
      iVar5 = iVar5 + 1;
      param_1 = param_1 + 6;
    } while (iVar5 < 0x1000);
    ((s32 (*)())0x06043D48)(4);
    ((s32 (*)())0x06043DC0)();
    ((s32 (*)())0x06043DB4)();
  }
  return;
}

/* X1BTLP01 0x06061680: LIB, 10 files */
LIBSYM(X1BTLP01, 0x060614BC) extern u8 pds_btlp01_060614BC[];
LIBSYM(X1BTLP01, 0x0606155C) extern u8 pds_btlp01_0606155C[];
LIBSYM(X1BTLP01, 0x06063494) extern u8 pds_btlp01_06063494[];
LIBSYM(X1BTLP01, 0x060634BC) extern u8 pds_btlp01_060634BC[];
LIBSYM(X1BTLP01, 0x060648B0) extern u8 pds_btlp01_060648B0[];
LIB(X1BTLP01, 0x06061680) void pd_btlp01_06061680(void)
{
  int a0;
  
  a0 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)((u32)((u32)&pds_btlp01_060634BC + 0x30))) = s1st_vdp1_slot_alloc(a0,0x30,0x30,1,0,0x10);
  ((s32 (*)())0x06015174)(0x11,((u32)((u32)&pds_btlp01_06063494)),((u32)((u32)&pds_btlp01_0606155C)),1);
  ((s32 (*)())0x060152A0)(0x22,((u32)((u32)&pds_btlp01_060634BC)),0);
  ((s32 (*)())((u32)&pds_btlp01_060614BC))();
  (*(volatile u32 *)((u32)((u32)&pds_btlp01_060648B0 + 0x4))) = (*(volatile u32 *)((u32)((u32)&pds_btlp01_060634BC + 0x30)));
  (*(volatile u32 *)((u32)((u32)&pds_btlp01_060648B0))) = ((s32 (*)())0x06013BEC)(0x4f);
  (*(volatile u32 *)((u32)((u32)&pds_btlp01_060648B0 + 0x8))) = ((s32 (*)())0x06013BEC)(0x4e);
  (*(volatile u32 *)((u32)((u32)&pds_btlp01_060648B0 + 0x14))) = 1;
  (*(volatile u32 *)((u32)((u32)&pds_btlp01_060648B0 + 0x10))) = 2;
  (*(volatile u32 *)((u32)((u32)&pds_btlp01_060648B0 + 0xC))) = 0x900;
  ((s32 (*)())0x060152A0)(0x33,((u32)((u32)&pds_btlp01_060648B0)),0);
  return;
}

#pragma GCC diagnostic pop   /* scene_pipe.py adds its blocks above this line */
