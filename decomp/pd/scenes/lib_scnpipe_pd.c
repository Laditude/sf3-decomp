/* lib_scnpipe_pd.c: functions two or more of PD's scene files share (the batches' PAIR and LIB lines), drafted from Ghidra's
 * export by tools/decomp/ghidra2c.py and tested by tools/decomp/scene_pipe.py, which appends them here; to be named
 * and read. Each block is written from the file its batch names (pd_<file>_<address>; files are PD's); the in-file addresses it uses
 * are LIBSYMs (pds_<file>_<address>, or the name a lib file already gives the address). Ghidra's types carry a gh_
 * prefix here (ghidra.h's own names would reach every file compiled after this one). */
#include "scene.h"
#include "wide_spells.h"    /* SPELL_UGET (the PC's 16-bit spells; wfix, 2 Dec 2026) */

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
extern void pd_btlp01_0605EC30(int param_1);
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
  bank_pd_file_load_cb
            ((int)psVar3[1],0x210000,(gh_uint)*(gh_ushort *)((int)psVar3 + uVar1 + 4) * 0x800,
             (gh_uint)*(gh_ushort *)((int)psVar3 + uVar1 + 6) << 4,((u32)((u32)&pd_btlp01_0605EC30)),0x210000);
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
  int wVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  gh_undefined4 uVar5;
  int iVar7;
  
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
        ((s32 (*)())0x06070474)(iVar7, 0x0);
        x012_cost_fill(0xf);
        x012_ai_strategy_magic(iVar7,1);
        x012_unit_set_trigger_mask(iVar7,param_1);
        x012_cost_fill(0xf);
        uVar5 = ((s32 (*)())((u32)&pds_btlp01_0605FD80))(iVar2);
        ((s32 (*)())pd_btlp01_0605FFC0)(iVar7,uVar5);
        x003_msg_arg_set(iVar7,1);
        (*(volatile u32 *)0x06023B04) = 0xa68;
        x012_e19(-1,0x80);
        while ((*(volatile u16 *)0x060214AC) != 0) {
          s1st_wait_frames(1);
        }
        iVar2 = (*(gh_code *)0x606809c)(0);
        x003_windows_close_all();
        if (iVar2 == 0) {
          iVar2 = x012_unit_path_to(param_1,1);
          iVar3 = *(int *)(iVar2 + 0x14);
          x012_AI(iVar7,*(int *)(iVar2 + 0xc),iVar3);
          x012_unit_slot_flags(iVar7);
          x012_ai_strategy_magic(param_1,1);
          x012_ai_strategy_item(iVar7,0x10000000,0x10000000);
          x003_msg_arg_set(param_1,1);
          x003_msg_arg_set(iVar7,1);
          (*(volatile u32 *)0x06023B04) = 0xa69;
          x012_e19(-1,0x80);
          wVar1 = 0x107;
        }
        else {
          x012_ai_strategy_magic(param_1,1);
          x012_ai_strategy_item(iVar7,0x10000000,0x10000000);
          x003_msg_arg_set(iVar7,1);
          (*(volatile u32 *)0x06023B04) = 0xa6a;
          x012_e19(-1,0x80);
          ((s32 (*)())((u32)&pds_btlp01_0605FF48))(iVar7);
          wVar1 = 0x103;
        }
        s1st_sound_cmd(wVar1);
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
  ((s32 (*)())FN1ST(0x06015174))(0x11,((u32)((u32)&pds_btlp01_06063494)),((u32)((u32)&pds_btlp01_0606155C)),1);
  ((s32 (*)())FN1ST(0x060152A0))(0x22,((u32)((u32)&pds_btlp01_060634BC)),0);
  ((s32 (*)())((u32)&pds_btlp01_060614BC))();
  (*(volatile u32 *)((u32)((u32)&pds_btlp01_060648B0 + 0x4))) = (*(volatile u32 *)((u32)((u32)&pds_btlp01_060634BC + 0x30)));
  (*(volatile u32 *)((u32)((u32)&pds_btlp01_060648B0))) = ((s32 (*)())FN1ST(0x06013BEC))(0x4f);
  (*(volatile u32 *)((u32)((u32)&pds_btlp01_060648B0 + 0x8))) = ((s32 (*)())FN1ST(0x06013BEC))(0x4e);
  (*(volatile u32 *)((u32)((u32)&pds_btlp01_060648B0 + 0x14))) = 1;
  (*(volatile u32 *)((u32)((u32)&pds_btlp01_060648B0 + 0x10))) = 2;
  (*(volatile u32 *)((u32)((u32)&pds_btlp01_060648B0 + 0xC))) = 0x900;
  ((s32 (*)())FN1ST(0x060152A0))(0x33,((u32)((u32)&pds_btlp01_060648B0)),0);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTLP02 ---- */
extern int pd_btlp02_06060F94(short param_1,short param_2,int param_3,short param_4);
extern int pd_btlp02_0606105C(short param_1,gh_ushort param_2,int param_3);
extern void pd_btlp02_06061138(short param_1,short param_2,gh_ushort *param_3,gh_ushort *param_4);
extern gh_uint pd_btlp02_06061178(short param_1);
/* X1BTLP02 0x06060F94: LIB, 3 files */
LIB(X1BTLP02, 0x06060F94) int pd_btlp02_06060F94(short param_1,short param_2,int param_3,short param_4)
{
  u32 pipe_frame[12];   /* the stack locals at Ghidra's offsets */
  gh_byte bVar1;
  int iVar2;
  int iVar3;
  short sVar5;
  int iVar4;
  gh_byte *pbVar6;
  gh_uint uVar7;
  int iVar8;
  
  iVar3 = x002_get_unit_record((int)param_1);
  bVar1 = *(gh_byte *)(iVar3 + 0x84);
  sVar5 = pd_btlp02_0606105C((int)param_1,(int)param_2,((gh_byte *)((u8 *)pipe_frame + 0x0)));
  iVar3 = 0;
  iVar8 = 0;
  if (0 < sVar5) {
    do {
      iVar2 = iVar8 * 2;
      iVar4 = x002_spell_data((int)((gh_byte *)((u8 *)pipe_frame + 0x0))[iVar2]);
      uVar7 = (gh_uint)((gh_byte *)((u8 *)pipe_frame + 0x0))[iVar2 + 1];
      if (uVar7 != 0) {
        do {
          if (*(gh_byte *)((uVar7 - 1) * 4 + iVar4 + 6) <= bVar1) {
            pbVar6 = (gh_byte *)(iVar3 * 2 + param_3);
            *pbVar6 = ((gh_byte *)((u8 *)pipe_frame + 0x0))[iVar2];
            pbVar6[1] = (gh_byte)uVar7;
            iVar3 = (int)(short)((short)iVar3 + 1);
            if (param_4 == 1) break;
          }
          uVar7 = (gh_uint)(short)(uVar7 - 1);
        } while (0 < (int)uVar7);
      }
      iVar8 = (int)(short)((short)iVar8 + 1);
    } while (iVar8 < sVar5);
  }
  return iVar3;
}

/* X1BTLP02 0x0606105C: LIB, 2 files */
LIB(X1BTLP02, 0x0606105C) int pd_btlp02_0606105C(short param_1,gh_ushort param_2,int param_3)
{
  int iVar1;
  int iVar2;
  short sVar3;
  char *pcVar4;
  char *pcVar5;
  char *pcVar6;
  
  iVar1 = x002_get_unit_record((int)param_1);
  if (((*(char *)(iVar1 + 0x97) != '\0') || (iVar2 = 0, *(char *)(iVar1 + 0xa1) == '\0')) &&
     ((1 < (gh_ushort)(*(gh_byte *)(iVar1 + 0x44) - 2) || (iVar2 = 0, *(char *)(iVar1 + 0xa1) == '\0'))))
  {
    pcVar5 = (char *)(iVar1 + 0x24);
    sVar3 = 0;
    pcVar6 = (char *)(iVar1 + 0x25);
    iVar2 = 0;
    do {
      if ((*pcVar5 != '\0') && !SPELL_IS_WIDE(pcVar5) &&
         ((((iVar1 = x002_spell_data((int)*pcVar5), *(gh_byte *)(iVar1 + 1) == param_2 ||
            (param_2 == 4)) || ((*pcVar5 == '\x05' && (param_2 == 0)))) &&
          (*(char *)(iVar1 + 3) == '\0')))) {
        pcVar4 = (char *)(iVar2 * 2 + param_3);
        *pcVar4 = *pcVar5;
        pcVar4[1] = *pcVar6;
        iVar2 = (int)(short)((short)iVar2 + 1);
      }
      sVar3 = sVar3 + 1;
      pcVar6 = pcVar6 + 2;
      pcVar5 = pcVar5 + 2;
    } while (sVar3 < 3);
  }
  return iVar2;
}

/* X1BTLP02 0x06061138: LIB, 2 files */
LIB(X1BTLP02, 0x06061138) void pd_btlp02_06061138(short param_1,short param_2,gh_ushort *param_3,gh_ushort *param_4)
{
  int iVar1;
  gh_byte *pbVar2;
  
  iVar1 = x002_spell_data((int)param_1);
  pbVar2 = (gh_byte *)(iVar1 + (param_2 + -1) * 4 + 4);
  *param_3 = (gh_ushort)(*pbVar2 >> 4);
  *param_4 = (short)(char)*pbVar2 & 0xf;
  return;
}

/* X1BTLP02 0x06061178: LIB, 2 files */
LIB(X1BTLP02, 0x06061178) gh_uint pd_btlp02_06061178(short param_1)
{
  int iVar1;
  
  iVar1 = x002_get_unit_record((int)param_1);
  return *(gh_uint *)(iVar1 + 0x74) >> 0x18;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTLP07 ---- */
extern gh_undefined4 pd_btlp07_0605E278(gh_undefined4 param_1);
/* X1BTLP07 0x0605E278: LIB, 2 files */
LIBSYM(X1BTLP07, 0x0605FEA4) extern u8 pds_btlp07_0605FEA4[];
LIB(X1BTLP07, 0x0605E278) gh_undefined4 pd_btlp07_0605E278(gh_undefined4 param_1)
{
  int iVar1;
  
  iVar1 = ((s32 (*)())0x0605450C)(0x80);
  if (iVar1 != 0) {
    iVar1 = ((s32 (*)())0x0605450C)(0x80);
    *(gh_byte *)(iVar1 + 0x62) = *(gh_byte *)(iVar1 + 0x62) | 2;
    iVar1 = ((s32 (*)())0x0605450C)(0x80);
    *(gh_byte *)(iVar1 + 0x5c) = *(gh_byte *)(iVar1 + 0x5c) | 0x40;
  }
  iVar1 = ((s32 (*)())0x0605450C)(0x81);
  if (iVar1 != 0) {
    iVar1 = ((s32 (*)())0x0605450C)(0x81);
    *(gh_byte *)(iVar1 + 0x62) = *(gh_byte *)(iVar1 + 0x62) | 2;
    iVar1 = ((s32 (*)())0x0605450C)(0x81);
    *(gh_byte *)(iVar1 + 0x5c) = *(gh_byte *)(iVar1 + 0x5c) | 0x40;
  }
  iVar1 = ((s32 (*)())0x0605450C)(0x82);
  if (iVar1 != 0) {
    iVar1 = ((s32 (*)())0x0605450C)(0x82);
    *(gh_byte *)(iVar1 + 0x62) = *(gh_byte *)(iVar1 + 0x62) | 2;
    iVar1 = ((s32 (*)())0x0605450C)(0x82);
    *(gh_byte *)(iVar1 + 0x5c) = *(gh_byte *)(iVar1 + 0x5c) | 0x40;
  }
  ((s32 (*)())((u32)&pds_btlp07_0605FEA4))(param_1);
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTLP06 ---- */
extern gh_undefined4 pd_btlp06_0605E278(gh_undefined4 param_1);
extern gh_undefined4 pd_btlp06_06060BA4(int param_1,int param_2,int param_3,int param_4,int param_5);
extern int pd_btlp06_06060E18(short param_1,int param_2,int param_3);
extern int pd_btlp06_06060F28(short param_1,int param_2,int param_3);
/* X1BTLP06 0x0605E278: LIB, 3 files */
LIBSYM(X1BTLP06, 0x0605FD84) extern u8 pds_btlp06_0605FD84[];
LIB(X1BTLP06, 0x0605E278) gh_undefined4 pd_btlp06_0605E278(gh_undefined4 param_1)
{
  int iVar1;
  
  iVar1 = ((s32 (*)())0x0605450C)(0x80);
  if (iVar1 != 0) {
    iVar1 = ((s32 (*)())0x0605450C)(0x80);
    *(gh_byte *)(iVar1 + 0x62) = *(gh_byte *)(iVar1 + 0x62) | 2;
    iVar1 = ((s32 (*)())0x0605450C)(0x80);
    *(gh_byte *)(iVar1 + 0x5c) = *(gh_byte *)(iVar1 + 0x5c) | 0x40;
  }
  ((s32 (*)())((u32)&pds_btlp06_0605FD84))(param_1);
  return 0;
}

/* X1BTLP06 0x06060BA4: LIB, 3 files */
LIBSYM(X1BTLP06, 0x06060C64) extern u8 pds_btlp06_06060C64[];
LIB(X1BTLP06, 0x06060BA4) gh_undefined4 pd_btlp06_06060BA4(int param_1,int param_2,int param_3,int param_4,int param_5)
{
  gh_undefined4 uVar1;

  /* unit 0x80's handler gets all five arguments as they came: r4-r7 untouched and the fifth pushed again
     (6 Nov 2026: the draft called it with none, so its fifth was whatever lay on the stack) */
  if ((short)param_1 == 0x80) {
    uVar1 = ((s32 (*)())((u32)&pds_btlp06_06060C64))((int)(short)param_1,param_2,param_3,param_4,param_5);
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}

/* X1BTLP06 0x06060E18: LIB, 5 files */
LIBSYM(X1BTLP06, 0x06061094) extern u8 pds_btlp06_06061094[];
LIB(X1BTLP06, 0x06060E18) int pd_btlp06_06060E18(short param_1,int param_2,int param_3)
{
  gh_bool bVar1;
  int iVar2;
  int iVar3;
  gh_ushort uVar4;
  gh_ushort uVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  
  x012_occ_clear();
  x012_occ_build((int)param_1,2);
  if (param_3 != 0) {
    x012_range_clear(param_3);
  }
  iVar11 = 0;
  iVar2 = x002_get_unit_record((int)param_1);
  iVar9 = -5;
  bVar1 = 0;
  do {
    iVar6 = iVar9;
    if (!bVar1) {
      iVar6 = -iVar9;
    }
    iVar10 = (int)(short)(5 - (short)iVar6);
    iVar6 = -iVar10;
    while( 1 ) {
      iVar8 = (int)(short)iVar6;
      if (iVar10 < iVar8) break;
      iVar3 = iVar8;
      if (iVar8 < 0) {
        iVar3 = -iVar8;
      }
      iVar7 = iVar9;
      if (iVar9 < 0) {
        iVar7 = -iVar9;
      }
      if (-1 < iVar3 + iVar7) {
        uVar4 = (gh_ushort)*(gh_byte *)(iVar2 + 0x7c) + (short)iVar6;
        uVar5 = (gh_ushort)*(gh_byte *)(iVar2 + 0x7e) + (short)iVar9;
        if ((uVar4 < 0x41) && (uVar5 < 0x41)) {
          if (param_3 != 0) {
            ((s32 (*)())((u32)&pds_btlp06_06061094))(param_3,(int)(short)uVar4,(int)(short)uVar5);
          }
          iVar6 = x012_occ_get((int)(short)uVar4,(int)(short)uVar5);
          if ((gh_word)iVar6 != 0xff) {
            *(gh_word *)(iVar11 * 2 + param_2) = (gh_word)iVar6;
            iVar11 = (int)(short)((short)iVar11 + 1);
          }
        }
      }
      iVar6 = iVar8 + 1;
    }
    iVar9 = (int)(short)((short)iVar9 + 1);
    bVar1 = -1 < iVar9;
  } while (iVar9 < 6);
  *(gh_undefined2 *)(iVar11 * 2 + param_2) = 0xffff;
  return iVar11;
}

/* X1BTLP06 0x06060F28: LIB, 5 files */
LIBSYM(X1BTLP06, 0x06061094) extern u8 pds_btlp06_06061094[];
LIB(X1BTLP06, 0x06060F28) int pd_btlp06_06060F28(short param_1,int param_2,int param_3)
{
  int iVar1;
  short sVar2;
  int iVar3;
  
  x012_occ_clear();
  x012_occ_build((int)param_1,2);
  if (param_3 != 0) {
    x012_range_clear(param_3);
  }
  iVar3 = 0;
  sVar2 = 0;
  do {
    iVar1 = x012_occ_get((int)(short)(sVar2 + 7),0xd);
    if (param_3 != 0) {
      ((s32 (*)())((u32)&pds_btlp06_06061094))(param_3,(int)(short)(sVar2 + 7),0xd);
    }
    if ((gh_word)iVar1 != 0xff) {
      *(gh_word *)(param_2 + iVar3 * 2) = (gh_word)iVar1;
      iVar3 = (int)(short)((short)iVar3 + 1);
    }
    sVar2 = sVar2 + 1;
  } while (sVar2 < 5);
  sVar2 = 0;
  do {
    iVar1 = x012_occ_get((int)(short)(sVar2 + 7),0x11);
    if (param_3 != 0) {
      ((s32 (*)())((u32)&pds_btlp06_06061094))(param_3,(int)(short)(sVar2 + 7),0x11);
    }
    if ((gh_word)iVar1 != 0xff) {
      *(gh_word *)(param_2 + iVar3 * 2) = (gh_word)iVar1;
      iVar3 = (int)(short)((short)iVar3 + 1);
    }
    sVar2 = sVar2 + 1;
  } while (sVar2 < 5);
  sVar2 = 0;
  do {
    iVar1 = x012_occ_get(7,(int)(short)(sVar2 + 0xe));
    if (param_3 != 0) {
      ((s32 (*)())((u32)&pds_btlp06_06061094))(param_3,7,(int)(short)(sVar2 + 0xe));
    }
    if ((gh_word)iVar1 != 0xff) {
      *(gh_word *)(param_2 + iVar3 * 2) = (gh_word)iVar1;
      iVar3 = (int)(short)((short)iVar3 + 1);
    }
    sVar2 = sVar2 + 1;
  } while (sVar2 < 3);
  sVar2 = 0;
  do {
    iVar1 = x012_occ_get(0xb,(int)(short)(sVar2 + 0xe));
    if (param_3 != 0) {
      ((s32 (*)())((u32)&pds_btlp06_06061094))(param_3,0xb,(int)(short)(sVar2 + 0xe));
    }
    if ((gh_word)iVar1 != 0xff) {
      *(gh_word *)(param_2 + iVar3 * 2) = (gh_word)iVar1;
      iVar3 = (int)(short)((short)iVar3 + 1);
    }
    sVar2 = sVar2 + 1;
  } while (sVar2 < 3);
  *(gh_undefined2 *)(param_2 + iVar3 * 2) = 0xffff;
  return iVar3;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1HNSNOP ---- */
extern void pd_hnsnop_0605E08C(void);
extern void pd_hnsnop_0605E0E0(void);
extern void pd_hnsnop_0605E158(void);
/* X1HNSNOP 0x0605E08C: LIB, 3 files */
LIB(X1HNSNOP, 0x0605E08C) void pd_hnsnop_0605E08C(void)
{
  int iVar1;
  
  (*(volatile u32 *)0x060214C8) = FN1ST(0x06011684);
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 5) {
    ((s32 (*)())0x0602A3E4)(1);
    iVar1 = (*(volatile u32 *)0x0602A054);
    *(gh_undefined2 *)((*(volatile u32 *)0x0602A054) + 0x10) = 4;
    *(gh_undefined2 *)(iVar1 + 0x12) = 1;
    *(gh_undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 999;
  }
  return;
}

/* X1HNSNOP 0x0605E0E0: LIB, 2 files */
LIB(X1HNSNOP, 0x0605E0E0) void pd_hnsnop_0605E0E0(void)
{
  (*(volatile u32 *)0x060224A0) = 0;
  return;
}

/* X1HNSNOP 0x0605E158: LIB, 2 files */
LIBSYM(X1HNSNOP, 0x0605E0EC) extern u8 pds_hnsnop_0605E0EC[];
LIBSYM(X1HNSNOP, 0x06060218) extern u8 pds_hnsnop_06060218[];
LIB(X1HNSNOP, 0x0605E158) void pd_hnsnop_0605E158(void)
{
  u32 pipe_frame[10];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  
  ((s32 (*)())FN1ST(0x0600E86C))(((u32)((u32)&pds_hnsnop_0605E0EC)),0);
  iVar2 = 0;
  do {
    if ((*(volatile s8 *)0x06023AD2) != '\0') {
      iVar1 = ((s32 (*)())FN1ST(0x06013C0C))();
      s1st_debug_print_hex(0x25c7d000 - iVar1,0x10,1);
      ((s32 (*)())FN1ST(0x0601B2D0))((int)((gh_undefined1 *)((u8 *)pipe_frame + 0x0)),(int)((gh_undefined1 *)((u8 *)pipe_frame + 0x4)),(int)((int *)((u8 *)pipe_frame + 0x8)));
      s1st_debug_print_dec(((int *)((u8 *)pipe_frame + 0x8))[0],0x18,1);
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 < 10);
  iVar2 = 0;
  do {
    s1st_vdp1_slot_alloc((int)(*(volatile u16 *)((u32)((u32)&pds_hnsnop_06060218))),0x10,0x10,1,0x60b0000,0x10);
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0x100);
  iVar2 = s1st_text_cell_addr(2,10);
  ((s32 (*)())FN1ST(0x0600D2B4))((*(volatile u32 *)0x25FE00C8),iVar2);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1KANSHO ---- */
extern void pd_kansho_0605E210(void);
extern void pd_kansho_0605E290(void);
/* X1KANSHO 0x0605E210: LIB, 3 files */
LIBSYM(X1KANSHO, 0x06060AF8) extern u8 pds_kansho_06060AF8[];
LIBSYM(X1KANSHO, 0x06060AFC) extern u8 pds_kansho_06060AFC[];
LIBSYM(X1KANSHO, 0x06060B00) extern u8 pds_kansho_06060B00[];
LIBSYM(X1KANSHO, 0x06060B04) extern u8 pds_kansho_06060B04[];
LIB(X1KANSHO, 0x0605E210) void pd_kansho_0605E210(void)
{
  (*(volatile s32 *)((u32)((u32)&pds_kansho_06060B00))) = (*(volatile s32 *)((u32)((u32)&pds_kansho_06060B00))) + (*(volatile s32 *)((u32)((u32)&pds_kansho_06060B04))) * -0x10000;
  if ((int)(*(volatile s32 *)((u32)((u32)&pds_kansho_06060B00))) < (int)0xfd5c0001) {
    (*(volatile s32 *)((u32)((u32)&pds_kansho_06060B00))) = 0xff5c0000;
  }
  ((s32 (*)())0x06015676)();
  s1st_slTranslate((*(volatile s32 *)((u32)((u32)&pds_kansho_06060B00))),(*(volatile u32 *)((u32)((u32)&pds_kansho_06060AFC))),(*(volatile u32 *)((u32)((u32)&pds_kansho_06060AF8))));
  ((s32 (*)())0x06009A64)(-0x28);
  ((s32 (*)())FN1ST(0x06009D28))();
  ((s32 (*)())FN1ST(0x06009D50))();
  ((s32 (*)())0x06015650)();
  return;
}

/* X1KANSHO 0x0605E290: LIB, 3 files */
LIBSYM(X1KANSHO, 0x06060B08) extern u8 pds_kansho_06060B08[];
LIBSYM(X1KANSHO, 0x06060B0C) extern u8 pds_kansho_06060B0C[];
LIB(X1KANSHO, 0x0605E290) void pd_kansho_0605E290(void)
{
  ((s32 (*)())0x0600A234)((*(volatile s32 *)((u32)((u32)&pds_kansho_06060B0C))),(*(volatile u32 *)((u32)((u32)&pds_kansho_06060B08))));
  (*(volatile s32 *)((u32)((u32)&pds_kansho_06060B0C))) = (*(volatile s32 *)((u32)((u32)&pds_kansho_06060B0C))) + 0x20000;
  if ((int)0x1ffffff < (*(volatile s32 *)((u32)((u32)&pds_kansho_06060B0C)))) {
    (*(volatile s32 *)((u32)((u32)&pds_kansho_06060B0C))) = 0;
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTLPRE ---- */
extern gh_undefined4 pd_btlpre_0605E2CC(void);
/* X1BTLPRE 0x0605E2CC: LIB, 2 files */
LIB(X1BTLPRE, 0x0605E2CC) gh_undefined4 pd_btlpre_0605E2CC(void)
{
  gh_undefined4 uVar1;
  
  uVar1 = (*(gh_code *)0x6068090)();
  x003_windows_close_all();
  return uVar1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1ILLUST ---- */
extern gh_undefined4 pd_illust_0605F284(void);
extern gh_undefined4 pd_illust_0606018C(int param_1,int *param_2,int param_3,gh_ushort param_4,int param_5);
extern gh_undefined4 pd_illust_06060314(void);
extern gh_undefined4 pd_illust_060603A8(gh_undefined4 param_1,int param_2,gh_uint param_3,gh_undefined4 param_4,gh_undefined4 param_5, gh_undefined4 param_6,int param_7,int param_8);
extern int pd_illust_06060464(int param_1,char param_2);
extern void pd_illust_060606B4(void);
extern void pd_illust_06060720(gh_undefined1 param_1);
extern void pd_illust_060607C8(void);
extern gh_undefined4 pd_illust_060608BC(void);
extern gh_undefined4 pd_illust_060608E8(void);
extern gh_undefined4 pd_illust_060609A0(void);
extern gh_uint pd_illust_06060A8C(gh_uint param_1,char param_2);
/* X1ILLUST 0x0605F284: LIB, 2 files */
LIBSYM(X1ILLUST, 0x06060C0C) extern u8 pds_illust_06060C0C[];
LIB(X1ILLUST, 0x0605F284) gh_undefined4 pd_illust_0605F284(void)
{
  return *(gh_undefined4 *)(((int)*(char *)((*(volatile u32 *)0x0602A054) + 0xf4) & 3U) * 4 + ((u32)((u32)&pds_illust_06060C0C)));
}

/* X1ILLUST 0x0606018C: LIB, 3 files */
LIB(X1ILLUST, 0x0606018C) gh_undefined4 pd_illust_0606018C(int param_1,int *param_2,int param_3,gh_ushort param_4,int param_5)
{
  int iVar1;
  gh_undefined4 uVar2;
  int iVar3;
  
  iVar1 = s1st_vdp1_slot_find_free();
  param_2[1] = iVar1;
  iVar1 = s1st_vdp1_slot_alloc(iVar1,param_2[5],param_2[6],2,param_3,0x40);
  param_2[2] = iVar1;
  iVar1 = x003_element_alloc();
  *param_2 = iVar1;
  if (iVar1 == 0) {
    uVar2 = 0xffffffff;
  }
  else {
    *(short *)(iVar1 + 8) = (short)param_2[3];
    *(short *)(*param_2 + 10) = (short)param_2[4];
    if (param_5 == 0) {
      *(gh_dword *)(*param_2 + 0xc) = 0x10000;
    }
    else {
      *(int *)(*param_2 + 0xc) = param_5;
    }
    iVar3 = *param_2;
    *(gh_undefined2 *)(iVar3 + 0x10) = 2;
    *(gh_word *)(iVar3 + 0x14) = 0xa0;
    *(gh_ushort *)(iVar3 + 0x16) = param_4 | 0x2000;
    iVar1 = param_2[5];
    if (iVar1 < 0) {
      iVar1 = iVar1 + 7;
    }
    *(gh_ushort *)(iVar3 + 0x1a) = (gh_ushort)((iVar1 >> 3) << 8) | (gh_ushort)param_2[6];
    *(short *)(iVar3 + 0x18) = (short)(param_2[2] >> 3);
    *(gh_undefined2 *)(iVar3 + 0x2c) = 0;
    *(gh_ushort *)(iVar3 + 0x2e) = *(gh_ushort *)(iVar3 + 0x2e) | 0x4000;
    ((s32 (*)())0x06036884)(param_1,*param_2,2);
    uVar2 = 0;
  }
  return uVar2;
}

/* X1ILLUST 0x06060314: LIB, 2 files */
LIBSYM(X1ILLUST, 0x060602DC) extern u8 pds_illust_060602DC[];
LIBSYM(X1ILLUST, 0x060602F8) extern u8 pds_illust_060602F8[];
LIBSYM(X1ILLUST, 0x06060C50) extern u8 pds_illust_06060C50[];
LIBSYM(X1ILLUST, 0x06066620) extern u8 pds_illust_06066620[];
LIB(X1ILLUST, 0x06060314) gh_undefined4 pd_illust_06060314(void)
{
  gh_undefined4 uVar1;
  int iVar2;
  gh_undefined4 *puVar3;
  gh_undefined4 *a0;
  int iVar4;
  
  iVar4 = 0;
  a0 = (gh_undefined4 *)0x2d0000;
  bank_pd_file_load_wait(0xaa,0x2d0000);
  puVar3 = (gh_undefined4 *)((u32)((u32)&pds_illust_06066620));
  do {
    uVar1 = *a0;
    a0 = a0 + 1;
    iVar4 = iVar4 + 1;
    *puVar3 = uVar1;
    puVar3 = puVar3 + 1;
  } while (iVar4 < 0x100);
  iVar4 = 0;
  do {
    iVar2 = iVar4 * 4;
    iVar4 = iVar4 + 1;
    *(gh_undefined4 *)(iVar2 + (*(volatile u32 *)((u32)((u32)&pds_illust_06060C50)))) = 0;
  } while (iVar4 < 0x100);
  iVar4 = ((s32 (*)())FN1ST(0x0601700C))((int)a0,0x25f00400,0x200);
  if (iVar4 == 0) {
    s1st_debug_print(((u32)((u32)&pds_illust_060602DC)),0,0x1b);
    s1st_debug_print(((u32)((u32)&pds_illust_060602F8)),0,0x1b);
  }
  return 0;
}

/* X1ILLUST 0x060603A8: LIB, 2 files */
LIBSYM(X1ILLUST, 0x0606027C) extern u8 pds_illust_0606027C[];
LIBSYM(X1ILLUST, 0x06060C50) extern u8 pds_illust_06060C50[];
LIBSYM(X1ILLUST, 0x06066620) extern u8 pds_illust_06066620[];
LIB(X1ILLUST, 0x060603A8) gh_undefined4 pd_illust_060603A8(gh_undefined4 param_1,int param_2,gh_uint param_3,gh_undefined4 param_4,gh_undefined4 param_5, gh_undefined4 param_6,int param_7,int param_8)
{
  gh_undefined4 uVar1;
  int iVar2;
  int iVar3;
  
  if ((-1 < param_7) && (param_7 <= (int)(gh_uint)(-1 < param_7))) {
    if (0xff < param_3) {
      param_3 = 0;
    }
    *(gh_undefined4 *)(param_2 + 0xc) = param_4;
    *(gh_undefined4 *)(param_2 + 0x10) = param_5;
    *(gh_undefined4 *)(param_2 + 0x14) = 0x20;
    *(gh_undefined4 *)(param_2 + 0x18) = 0x20;
    iVar3 = *(int *)(param_3 * 4 + ((u32)((u32)&pds_illust_06066620)));
    if (param_8 == 1) {
      iVar3 = -1;
    }
    if (param_7 == 0) {
      iVar2 = (*(volatile u32 *)((u32)((u32)&pds_illust_06060C50)));
      if (-1 < iVar3) {
        iVar2 = iVar3 + 0x2d0000;
      }
      pd_illust_0606018C(param_1,param_2,iVar2,0x200,param_6);
    }
    if (param_7 == 1) {
      iVar2 = (*(volatile u32 *)((u32)((u32)&pds_illust_06060C50)));
      if (-1 < iVar3) {
        iVar2 = iVar3 + 0x2d0000;
      }
      ((s32 (*)())((u32)&pds_illust_0606027C))(param_2,iVar2,param_6);
    }
    uVar1 = 0;
  }
  else {
    uVar1 = 0xffffffff;
  }
  return uVar1;
}

/* X1ILLUST 0x06060464: LIB, 2 files */
LIBSYM(X1ILLUST, 0x06060458) extern u8 pds_illust_06060458[];
LIBSYM(X1ILLUST, 0x06060C54) extern u8 pds_illust_06060C54[];
LIBSYM(X1ILLUST, 0x06060C58) extern u8 pds_illust_06060C58[];
LIBSYM(X1ILLUST, 0x06060C5C) extern u8 pds_illust_06060C5C[];
LIBSYM(X1ILLUST, 0x06060C60) extern u8 pds_illust_06060C60[];
LIBSYM(X1ILLUST, 0x06060C64) extern u8 pds_illust_06060C64[];
LIBSYM(X1ILLUST, 0x06060C68) extern u8 pds_illust_06060C68[];
LIBSYM(X1ILLUST, 0x06066A20) extern u8 pds_illust_06066A20[];
LIBSYM(X1ILLUST, 0x06067B48) extern u8 pds_illust_06067B48[];
LIBSYM(X1ILLUST, 0x06067B4C) extern u8 pds_illust_06067B4C[];
LIBSYM(X1ILLUST, 0x06067B54) extern u8 pds_illust_06067B54[];
LIB(X1ILLUST, 0x06060464) int pd_illust_06060464(int param_1,char param_2)
{
  gh_bool bVar1;
  int iVar2;
  gh_dword dVar3;
  int iVar4;
  
  iVar4 = 0;
  (*(volatile u32 *)((u32)((u32)&pds_illust_06060C58))) = x003_window_open_se(0x33,0x52,0x52,0x74,0);
  if ((((*(volatile u32 *)((u32)((u32)&pds_illust_06060C58))) == 0) ||
      ((*(volatile u32 *)((u32)((u32)&pds_illust_06060C54))) = x003_window_open_se(0xca,0x75,0xc0,0xba,0), (*(volatile u32 *)((u32)((u32)&pds_illust_06060C54))) == 0)) ||
     ((*(volatile u32 *)((u32)((u32)&pds_illust_06060C5C))) = x003_window_open_se(0x33,0xae,0x52,0x28,0), (*(volatile u32 *)((u32)((u32)&pds_illust_06060C5C))) == 0)) {
    return -1;
  }
  iVar2 = 7;
  do {
    x003_print_msg(iVar4 + 0xa07,(*(volatile u32 *)((u32)((u32)&pds_illust_06060C58))),2,iVar2);
    iVar4 = iVar4 + 1;
    iVar2 = iVar2 + 0xd;
  } while (iVar4 < 7);
  ((s32 (*)())pd_illust_06060314)(0);
  s1st_load_wait();
  (*(volatile u32 *)((u32)((u32)&pds_illust_06060C64))) = 0;
  if (param_2 == '\0') {
    (*(volatile u8 *)((u32)((u32)&pds_illust_06067B4C))) = 0;
    (*(volatile u32 *)((u32)((u32)&pds_illust_06067B48))) = 0;
    (*(volatile u32 *)((u32)((u32)&pds_illust_06067B54))) = 0;
  }
  else {
    bVar1 = 0;
    iVar4 = 0;
    dVar3 = ((u32)((u32)&pds_illust_06060C68));
    do {
      iVar2 = 0;
      do {
        if (*(int *)(dVar3 + iVar2 * 4) == param_1) {
          bVar1 = 1;
          (*(volatile u32 *)((u32)((u32)&pds_illust_06067B48))) = iVar4;
          (*(volatile u32 *)((u32)((u32)&pds_illust_06067B54))) = iVar2;
          break;
        }
        iVar2 = iVar2 + 1;
      } while (iVar2 < 0x19);
      iVar4 = iVar4 + 1;
      dVar3 = dVar3 + 100;
    } while (iVar4 < 7);
    if (!bVar1) {
      x003_window_close_se((*(volatile u32 *)((u32)((u32)&pds_illust_06060C58))));
      x003_window_close_se((*(volatile u32 *)((u32)((u32)&pds_illust_06060C54))));
      x003_window_close_se((*(volatile u32 *)((u32)((u32)&pds_illust_06060C5C))));
      s1st_wait_frames(1);
      return -1;
    }
  }
  (*(volatile u32 *)((u32)((u32)&pds_illust_06060C60))) = x003_cursor_new((*(volatile u32 *)((u32)((u32)&pds_illust_06060C58))),0,0x4c,0xd);
  ((s32 (*)())0x0603698C)((*(volatile u32 *)((u32)((u32)&pds_illust_06060C60))),2,8,6);
  pd_illust_06060720(0);
  bVar1 = 0;
  do {
    if (!bVar1) {
      pd_illust_060606B4();
      pd_illust_06060720(1);
      pd_illust_060607C8();
    }
    s1st_wait_frames(1);
    iVar4 = pd_illust_060608BC();
    bVar1 = iVar4 == 0;
  } while (-1 < iVar4);
  x003_window_close_se((*(volatile u32 *)((u32)((u32)&pds_illust_06060C58))));
  x003_window_close_se((*(volatile u32 *)((u32)((u32)&pds_illust_06060C54))));
  x003_window_close_se((*(volatile u32 *)((u32)((u32)&pds_illust_06060C5C))));
  s1st_wait_frames(1);
  iVar2 = 0;
  dVar3 = ((u32)((u32)&pds_illust_06066A20));
  do {
    ((s32 (*)())FN1ST(0x060139F8))(*(int *)(dVar3 + 4));
    iVar2 = iVar2 + 1;
    dVar3 = dVar3 + 0x1c;
  } while (iVar2 < 0x19);
  iVar2 = -1;
  if (iVar4 != -1) {
    iVar2 = *(int *)((*(volatile u32 *)((u32)((u32)&pds_illust_06067B48))) * 100 + ((u32)((u32)&pds_illust_06060C68)) + (*(volatile u32 *)((u32)((u32)&pds_illust_06067B54))) * 4);
  }
  s1st_debug_print(((u32)((u32)&pds_illust_06060458)),10,10);
  s1st_debug_print_dec(iVar2,10,0xb);
  s1st_debug_print_dec(iVar4,10,0xc);
  return iVar2;
}

/* X1ILLUST 0x060606B4: LIB, 2 files */
LIBSYM(X1ILLUST, 0x06060C5C) extern u8 pds_illust_06060C5C[];
LIBSYM(X1ILLUST, 0x06060C68) extern u8 pds_illust_06060C68[];
LIBSYM(X1ILLUST, 0x06067B48) extern u8 pds_illust_06067B48[];
LIBSYM(X1ILLUST, 0x06067B4C) extern u8 pds_illust_06067B4C[];
LIBSYM(X1ILLUST, 0x06067B54) extern u8 pds_illust_06067B54[];
LIB(X1ILLUST, 0x060606B4) void pd_illust_060606B4(void)
{
  x003_window_clear((*(volatile u32 *)((u32)((u32)&pds_illust_06060C5C))));
  x003_text_style_reset();
  if ((*(volatile u8 *)((u32)((u32)&pds_illust_06067B4C))) != '\0') {
    x003_print_msg(*(int *)((*(volatile u32 *)((u32)((u32)&pds_illust_06067B48))) * 100 + ((u32)((u32)&pds_illust_06060C68)) + (*(volatile u32 *)((u32)((u32)&pds_illust_06067B54))) * 4) + 0xa10,
                   (*(volatile u32 *)((u32)((u32)&pds_illust_06060C5C))),-1,4);
  }
  return;
}

/* X1ILLUST 0x06060720: LIB, 2 files */
LIBSYM(X1ILLUST, 0x06060C54) extern u8 pds_illust_06060C54[];
LIBSYM(X1ILLUST, 0x06060C68) extern u8 pds_illust_06060C68[];
LIBSYM(X1ILLUST, 0x06066A20) extern u8 pds_illust_06066A20[];
LIBSYM(X1ILLUST, 0x06067B48) extern u8 pds_illust_06067B48[];
LIB(X1ILLUST, 0x06060720) void pd_illust_06060720(gh_undefined1 param_1)
{
  int iVar1;
  int iVar2;
  gh_uint uVar3;
  int iVar4;
  
  uVar3 = 0;
  iVar4 = 0;
  do {
    iVar2 = (int)uVar3 / 5 + ((int)uVar3 >> 0x1f) + (gh_uint)((uVar3 & 0x80000000) != 0);
    iVar1 = *(int *)((*(volatile u32 *)((u32)((u32)&pds_illust_06067B48))) * 100 + ((u32)((u32)&pds_illust_06060C68)) + uVar3 * 4);
    ((s32 (*)())pd_illust_060603A8)((*(volatile u32 *)((u32)((u32)&pds_illust_06060C54))),iVar4 + ((u32)((u32)&pds_illust_06066A20)),iVar1,(uVar3 + iVar2 * -5) * 0x26 + 0x14,
               iVar2 * 0x24 + 0x14,0x10000,param_1,iVar1 == -1,0);
    uVar3 = uVar3 + 1;
    iVar4 = iVar4 + 0x1c;
  } while ((int)uVar3 < 0x19);
  return;
}

/* X1ILLUST 0x060607C8: LIB, 2 files */
LIBSYM(X1ILLUST, 0x06060C54) extern u8 pds_illust_06060C54[];
LIBSYM(X1ILLUST, 0x06060C58) extern u8 pds_illust_06060C58[];
LIBSYM(X1ILLUST, 0x06060C60) extern u8 pds_illust_06060C60[];
LIBSYM(X1ILLUST, 0x06060C64) extern u8 pds_illust_06060C64[];
LIBSYM(X1ILLUST, 0x06067B48) extern u8 pds_illust_06067B48[];
LIBSYM(X1ILLUST, 0x06067B4C) extern u8 pds_illust_06067B4C[];
LIBSYM(X1ILLUST, 0x06067B54) extern u8 pds_illust_06067B54[];
LIB(X1ILLUST, 0x060607C8) void pd_illust_060607C8(void)
{
  int iVar1;
  
  if ((*(volatile u8 *)((u32)((u32)&pds_illust_06067B4C))) == '\0') {
    if ((*(volatile u32 *)((u32)((u32)&pds_illust_06060C60))) == 0) {
      (*(volatile u32 *)((u32)((u32)&pds_illust_06060C60))) = x003_cursor_new((*(volatile u32 *)((u32)((u32)&pds_illust_06060C58))),0,0x4c,0xd);
    }
    ((s32 (*)())0x0603698C)((*(volatile u32 *)((u32)((u32)&pds_illust_06060C60))),2,(*(volatile u32 *)((u32)((u32)&pds_illust_06067B48))) * 0xd + 8,6);
    if ((*(volatile u32 *)((u32)((u32)&pds_illust_06060C64))) != 0) {
      ((s32 (*)())0x06036998)((*(volatile u32 *)((u32)((u32)&pds_illust_06060C64))));
      (*(volatile u32 *)((u32)((u32)&pds_illust_06060C64))) = 0;
    }
  }
  if ((*(volatile u8 *)((u32)((u32)&pds_illust_06067B4C))) == '\x01') {
    if ((*(volatile u32 *)((u32)((u32)&pds_illust_06060C64))) == 0) {
      (*(volatile u32 *)((u32)((u32)&pds_illust_06060C64))) = x003_cursor_new((*(volatile u32 *)((u32)((u32)&pds_illust_06060C54))),0,0x20,0x20);
    }
    iVar1 = (int)(*(volatile s32 *)((u32)((u32)&pds_illust_06067B54))) / 5 + ((int)(*(volatile s32 *)((u32)((u32)&pds_illust_06067B54))) >> 0x1f) +
            (gh_uint)(((*(volatile s32 *)((u32)((u32)&pds_illust_06067B54))) & 0x80000000) != 0);
    ((s32 (*)())0x0603698C)((*(volatile u32 *)((u32)((u32)&pds_illust_06060C64))),((*(volatile s32 *)((u32)((u32)&pds_illust_06067B54))) + iVar1 * -5) * 0x26 + 4,iVar1 * 0x24 + 4,0x17);
    if ((*(volatile u32 *)((u32)((u32)&pds_illust_06060C60))) != 0) {
      ((s32 (*)())0x06036998)((*(volatile u32 *)((u32)((u32)&pds_illust_06060C60))));
      (*(volatile u32 *)((u32)((u32)&pds_illust_06060C60))) = 0;
    }
  }
  return;
}

/* X1ILLUST 0x060608BC: LIB, 2 files */
LIBSYM(X1ILLUST, 0x06067B4C) extern u8 pds_illust_06067B4C[];
LIB(X1ILLUST, 0x060608BC) gh_undefined4 pd_illust_060608BC(void)
{
  gh_code *pcVar1;
  gh_undefined4 uVar2;
  
  if ((*(volatile u8 *)((u32)((u32)&pds_illust_06067B4C))) == '\0') {
    pcVar1 = (gh_code *)((u32)(&pd_illust_060608E8));
  }
  else {
    pcVar1 = (gh_code *)((u32)(&pd_illust_060609A0));
  }
  uVar2 = (*pcVar1)();
  return uVar2;
}

/* X1ILLUST 0x060608E8: LIB, 2 files */
LIBSYM(X1ILLUST, 0x06067B48) extern u8 pds_illust_06067B48[];
LIBSYM(X1ILLUST, 0x06067B4C) extern u8 pds_illust_06067B4C[];
LIBSYM(X1ILLUST, 0x06067B54) extern u8 pds_illust_06067B54[];
LIB(X1ILLUST, 0x060608E8) gh_undefined4 pd_illust_060608E8(void)
{
  gh_undefined4 *puVar1;
  
  if (((*(volatile s16 *)0x060214B4) & 0x1000) == 0) {
    if (((*(volatile s16 *)0x060214B4) & 0x2000) == 0) {
      if ((*(gh_ushort *)((*(volatile u32 *)0x0602A054) + 0x104) & (*(volatile u16 *)0x060214AE)) != 0) {
        s1st_sound_cmd(0x201);
        (*(volatile u8 *)((u32)((u32)&pds_illust_06067B4C))) = 1;
        return 1;
      }
      if (((*(volatile u16 *)0x060214AE) & 0x100) != 0) {
        s1st_sound_cmd(0x201);
        return 0xffffffff;
      }
      return 0;
    }
    s1st_sound_cmd(0x200);
    (*(volatile s32 *)((u32)((u32)&pds_illust_06067B48))) = (*(volatile s32 *)((u32)((u32)&pds_illust_06067B48))) + 1;
    if (6 < (*(volatile s32 *)((u32)((u32)&pds_illust_06067B48)))) {
      (*(volatile s32 *)((u32)((u32)&pds_illust_06067B48))) = 6;
      return 1;
    }
  }
  else {
    s1st_sound_cmd(0x200);
    puVar1 = (gh_undefined4 *)((u32)((u32)&pds_illust_06067B48));
    (*(volatile s32 *)((u32)((u32)&pds_illust_06067B48))) = (*(volatile s32 *)((u32)((u32)&pds_illust_06067B48))) + -1;
    if ((*(volatile s32 *)((u32)((u32)&pds_illust_06067B48))) < 0) goto LAB_06060932;
  }
  puVar1 = (gh_undefined4 *)((u32)((u32)&pds_illust_06067B54));
LAB_06060932:
  *puVar1 = 0;
  return 1;
}

/* X1ILLUST 0x060609A0: LIB, 2 files */
LIBSYM(X1ILLUST, 0x06067B4C) extern u8 pds_illust_06067B4C[];
LIBSYM(X1ILLUST, 0x06067B54) extern u8 pds_illust_06067B54[];
LIB(X1ILLUST, 0x060609A0) gh_undefined4 pd_illust_060609A0(void)
{
  gh_undefined4 uVar1;
  
  if (((*(volatile s16 *)0x060214B4) & 0x1000) == 0) {
    if (((*(volatile s16 *)0x060214B4) & 0x2000) == 0) {
      if (((*(volatile s16 *)0x060214B4) & 0x4000) == 0) {
        if (((int)(short)(*(volatile s16 *)0x060214B4) & 0x8000U) == 0) {
          if (((*(volatile s16 *)0x060214AE) & 0x100) != 0) {
            s1st_sound_cmd(0x201);
            (*(volatile u8 *)((u32)((u32)&pds_illust_06067B4C))) = 0;
            return 1;
          }
          if ((*(gh_ushort *)((*(volatile u32 *)0x0602A054) + 0x104) & (*(volatile s16 *)0x060214AE)) == 0) {
            return 0;
          }
          s1st_sound_cmd(0x201);
          (*(volatile u8 *)((u32)((u32)&pds_illust_06067B4C))) = 1;
          return 0xfffffffe;
        }
        s1st_sound_cmd(0x200);
        uVar1 = 3;
      }
      else {
        s1st_sound_cmd(0x200);
        uVar1 = 2;
      }
    }
    else {
      s1st_sound_cmd(0x200);
      uVar1 = 1;
    }
  }
  else {
    s1st_sound_cmd(0x200);
    uVar1 = 0;
  }
  (*(volatile u32 *)((u32)((u32)&pds_illust_06067B54))) = pd_illust_06060A8C((*(volatile u32 *)((u32)((u32)&pds_illust_06067B54))),uVar1);
  return 1;
}

/* X1ILLUST 0x06060A8C: LIB, 2 files */
LIBSYM(X1ILLUST, 0x06060C68) extern u8 pds_illust_06060C68[];
LIBSYM(X1ILLUST, 0x06067B48) extern u8 pds_illust_06067B48[];
LIB(X1ILLUST, 0x06060A8C) gh_uint pd_illust_06060A8C(gh_uint param_1,char param_2)
{
  gh_bool bVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  bVar1 = 0;
  iVar2 = 0;
  iVar3 = (int)param_1 / 5 + ((int)param_1 >> 0x1f) + (gh_uint)((param_1 & 0x80000000) != 0);
  iVar4 = param_1 + iVar3 * -5;
  while( 1 ) {
    if (param_2 == '\0') {
      iVar3 = iVar3 + -1;
    }
    if (param_2 == '\x01') {
      iVar3 = iVar3 + 1;
    }
    if (param_2 == '\x02') {
      iVar4 = iVar4 + -1;
    }
    if (param_2 == '\x03') {
      iVar4 = iVar4 + 1;
    }
    if (iVar3 < 0) {
      iVar3 = 4;
    }
    if (4 < iVar3) {
      iVar3 = 0;
    }
    if (iVar4 < 0) {
      iVar4 = 4;
    }
    if (4 < iVar4) {
      iVar4 = 0;
    }
    iVar2 = iVar2 + 1;
    if (*(int *)((*(volatile u32 *)((u32)((u32)&pds_illust_06067B48))) * 100 + ((u32)((u32)&pds_illust_06060C68)) + (iVar3 * 5 + iVar4) * 4) != -1) break;
    if (4 < iVar2) {
LAB_06060b18:
      if (bVar1) {
        param_1 = iVar4 + iVar3 * 5;
      }
      return param_1;
    }
  }
  bVar1 = 1;
  goto LAB_06060b18;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1OPMOV ---- */
extern void pd_opmov_0605F3AC(int param_1,int param_2);
/* X1OPMOV 0x0605F3AC: LIB, 2 files */
LIBSYM(X1OPMOV, 0x0605F260) extern u8 pds_opmov_0605F260[];
LIBSYM(X1OPMOV, 0x0605F328) extern u8 pds_opmov_0605F328[];
LIBSYM(X1OPMOV, 0x0605F350) extern u8 pds_opmov_0605F350[];
LIBSYM(X1OPMOV, 0x0605F378) extern u8 pds_opmov_0605F378[];
LIBSYM(X1OPMOV, 0x0605F390) extern u8 pds_opmov_0605F390[];
LIBSYM(X1OPMOV, 0x0605F624) extern u8 pds_opmov_0605F624[];
LIBSYM(X1OPMOV, 0x0605FF60) extern u8 pds_opmov_0605FF60[];
LIBSYM(X1OPMOV, 0x0605FF80) extern u8 pds_opmov_0605FF80[];
LIB(X1OPMOV, 0x0605F3AC) void pd_opmov_0605F3AC(int param_1,int param_2)
{
  int a0;
  int iVar1;
  int a0_00;
  int iVar2;
  
  a0 = s1st_vdp1_slot_find_free();
  iVar1 = s1st_vdp1_slot_alloc(a0,0x120,0x60,1,0,0x40);
  a0_00 = s1st_vdp1_slot_find_free();
  iVar2 = s1st_vdp1_slot_alloc(a0_00,0x30,0x30,1,0,0x40);
  (*(volatile u32 *)0x06023AF4) = 0x1e;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0x1e);
  if (param_1 < 1) {
    param_1 = 1;
  }
  if (7 < param_1) {
    param_1 = 7;
  }
  if (param_2 != 0) {
    if (iVar2 == 0) {
      s1st_debug_print(((u32)((u32)&pds_opmov_0605F378)),10,10);
    }
    else {
      bank_pd_file_load_part_wait(0x178,iVar2,0,0x1200);
    }
  }
  s1st_wait_frames(1);
  if (iVar1 == 0) {
    s1st_debug_print(((u32)((u32)&pds_opmov_0605F390)),10,0xb);
  }
  else {
    bank_pd_file_load_part_wait(0x178,iVar1,param_1 * 0xd800,0xd800);
  }
  s1st_fade_wait();
  if (param_2 != 0) {
    ((s32 (*)())((u32)&pds_opmov_0605F260))(((u32)((u32)&pds_opmov_0605FF80)),0,0x40,0x30,0x30,iVar2,0);
    s1st_task_add(((u32)((u32)&pds_opmov_0605F350)),0x100);
  }
  ((s32 (*)())((u32)&pds_opmov_0605F260))(((u32)((u32)&pds_opmov_0605FF60)),0,0xfffffff0,0x120,0x60,iVar1,0);
  s1st_task_add(((u32)((u32)&pds_opmov_0605F328)),0x100);
  x002_flag_set(0x113);
  x002_flag_set(0x10f);
  ((s32 (*)())((u32)&pds_opmov_0605F624))();
  s1st_wait_frames(1);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  if (param_2 == 0) {
    iVar1 = 0;
    if (param_1 == 7) {
      do {
        if ((*(volatile u16 *)0x060214AC) != 0) break;
        s1st_wait_frames(1);
        iVar1 = iVar1 + 1;
      } while (iVar1 < 300);
    }
    iVar1 = 0;
    do {
      if ((*(volatile u16 *)0x060214AC) != 0) break;
      s1st_wait_frames(1);
      iVar1 = iVar1 + 1;
    } while (iVar1 < 0x96);
  }
  else {
    s1st_sound_cmd(0);
    s1st_wait_frames(3);
    s1st_sound_cmd(0x102);
    s1st_jingle_wait();
    x002_flag_set(0x119);
  }
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  s1st_task_remove(((u32)((u32)&pds_opmov_0605F328)));
  s1st_task_remove(((u32)((u32)&pds_opmov_0605F350)));
  ((s32 (*)())FN1ST(0x060139F8))(a0);
  ((s32 (*)())FN1ST(0x060139F8))(a0_00);
  x002_flag_clear(0x113);
  x002_flag_clear(0x10f);
  ((s32 (*)())0x06043E68)();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTLP06 ---- */
extern int pd_btlp06_06060C10(short param_1, int param_2, int param_3, int param_4, short param_5, int param_6, int param_7, int param_8);
/* X1BTLP06 0x06060C10: LIB, 4 files */
LIB(X1BTLP06, 0x06060C10) int pd_btlp06_06060C10(short param_1, int param_2, int param_3, int param_4, short param_5, int param_6, int param_7, int param_8)
{
  s32 (*pcVar1)();
  short sVar3;
  int iVar2;

  if (param_1 == 0x80) {
    if (param_5 == 1) {
      pcVar1 = (s32 (*)())((u32)(&pd_btlp06_06060F28));
    }
    else {
      pcVar1 = (s32 (*)())((u32)(&pd_btlp06_06060E18));
    }
    sVar3 = pcVar1(0x80, param_7, param_8, param_4);
    iVar2 = (int)sVar3;
  }
  else {
    iVar2 = -1;
  }
  return iVar2;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTLP01 ---- */
extern gh_undefined4 pd_btlp01_0605E968(void);
extern void pd_btlp01_0605ECE0(int param_1);
/* X1BTLP01 0x0605E968: LIB, 10 files */
LIB(X1BTLP01, 0x0605E968) gh_undefined4 pd_btlp01_0605E968(void)
{
  int iVar1;
  int base;
  int iVar2;

  iVar1 = *(gh_byte *)((*(volatile u32 *)0x0602A054) + 0x102);
  base = 0xa93;
  x002_cutscene_begin();
  iVar1 = iVar1 - 1;
  iVar2 = s1st_rand16();
  (*(volatile u32 *)0x06023B04) = iVar1 * 3 + base + iVar2 % 3;
  /* X022's say (export 19) reads r4 and r5 only */
  x022_say(0x3c, 0x80);
  x002_cutscene_end();
  return 0;
}

/* X1BTLP01 0x0605ECE0: LIB, 11 files */
LIBSYM(X1BTLP01, 0x06061F20) extern u8 pds_btlp01_06061F20[];
LIBSYM(X1BTLP01, 0x06061F24) extern u8 pds_btlp01_06061F24[];
LIBSYM(X1BTLP01, 0x06061F28) extern u8 pds_btlp01_06061F28[];
LIB(X1BTLP01, 0x0605ECE0) void pd_btlp01_0605ECE0(int param_1)
{
  int iVar1;

  *(gh_word *)(param_1 + 8) = 0x8000;
  iVar1 = ((s32 (*)())FN1ST(0x060057E0))((int)(*(volatile s16 *)((u32)((u32)&pds_btlp01_060634BC + 0x3C))));
  *(int *)(param_1 + 0x1c) = (*(int *)((u32)((u32)&pds_btlp01_06061F20))) + iVar1 / 256;
  iVar1 = ((s32 (*)())FN1ST(0x060057E0))((int)(*(volatile s16 *)((u32)((u32)&pds_btlp01_060634BC + 0x3C))));
  *(int *)(param_1 + 0x20) = (*(int *)((u32)((u32)&pds_btlp01_06061F24))) - iVar1 / 256;
  iVar1 = ((s32 (*)())FN1ST(0x06005804))((int)(*(volatile s16 *)((u32)((u32)&pds_btlp01_060634BC + 0x3C))));
  *(int *)(param_1 + 0x24) = (*(int *)((u32)((u32)&pds_btlp01_06061F28))) + iVar1 / 256;
  (*(volatile s16 *)((u32)((u32)&pds_btlp01_060634BC + 0x3C))) = (*(volatile s16 *)((u32)((u32)&pds_btlp01_060634BC + 0x3C))) + 0x2d8;
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTLP02 ---- */
extern int pd_btlp02_06060A2C(short param_1, int param_2, int param_3, gh_undefined2 *param_4, int param_5);
extern gh_undefined4 pd_btlp02_06060C64(short param_1,int param_2,int param_3,gh_undefined2 *param_4,int param_5);
/* X1BTLP02 0x06060A2C: LIB, 2 files */
LIB(X1BTLP02, 0x06060A2C) int pd_btlp02_06060A2C(short param_1, int param_2, int param_3, gh_undefined2 *param_4, int param_5)
{
  /* funcdiff: --nargs 06070270=3 */  /* x012_unit_move_range reads r4-r6 only (PD fixer 04) */
  short sVar1;

  sVar1 = ((s32 (*)())pd_btlp02_06060C64)((int)param_1, param_2, param_3, param_4, param_5);
  return (int)sVar1;
}

/* X1BTLP02 0x06060C64: LIB, 2 files */
LIB(X1BTLP02, 0x06060C64) gh_undefined4 pd_btlp02_06060C64(short param_1,int param_2,int param_3,gh_undefined2 *param_4,int param_5)
{
  /* funcdiff: --nargs 06070270=3 */  /* x012_unit_move_range reads r4-r6 only (PD fixer 04) */
  u32 pipe_frame[58];   /* the stack locals at Ghidra's offsets */
  gh_byte bVar1;
  gh_bool bVar2;
  short sVar5;
  int iVar3;
  int iVar4;
  char cVar6;
  gh_byte *pbVar7;
  int a0;
  short *psVar8;
  int iVar9;
  
  a0 = (int)param_1;
  (*(int *)((u8 *)pipe_frame + 0xAC)) = param_3;
  sVar5 = ((s32 (*)())(&pd_btlp02_06060F94))(a0,1,((gh_byte *)((u8 *)pipe_frame + 0x0)),1);
  (*(int *)((u8 *)pipe_frame + 0xB0)) = (int)sVar5;
  if ((*(int *)((u8 *)pipe_frame + 0xB0)) != 0) {
    x012_unit_move_range(a0,param_2,(*(int *)((u8 *)pipe_frame + 0xAC)));
    iVar3 = x012_list_candidates(a0,(int)((short *)((u8 *)pipe_frame + 0x8)),2);
    (*(int *)((u8 *)pipe_frame + 0xB4)) = (int)(short)iVar3;
    iVar9 = 0;
    if (((short)iVar3 != 0) && (0 < (*(int *)((u8 *)pipe_frame + 0xB0)))) {
      do {
        bVar1 = ((gh_byte *)((u8 *)pipe_frame + 0x0))[iVar9 * 2];
        if ((bVar1 == 8) || (((7 < bVar1 && (bVar1 < 0x10)) && (0xb < bVar1)))) {
          ((s32 (*)())(&pd_btlp02_06061138))((u8)(bVar1),(u8)(*(gh_undefined1 *)((int)((short *)((u8 *)pipe_frame + 0x8)) + iVar9 * 2 + -7)),&(*(short *)((u8 *)pipe_frame + 0x9C)),&(*(short *)((u8 *)pipe_frame + 0x9E)));
          iVar3 = 0;
          if (0 < (*(int *)((u8 *)pipe_frame + 0xB4))) {
            (*(short * *)((u8 *)pipe_frame + 0xB8)) = &(*(short *)((u8 *)pipe_frame + 0xA0));
            do {
              psVar8 = ((short *)((u8 *)pipe_frame + 0x8)) + iVar3;
              if (*psVar8 != a0) {
                (*(int *)((u8 *)pipe_frame + 0xBC)) = (int)(*(short *)((u8 *)pipe_frame + 0x9C));
                iVar4 = x002_get_unit_record((int)*psVar8);
                bVar1 = *(gh_byte *)(iVar4 + 0x7e);
                iVar4 = x002_get_unit_record((int)*psVar8);
                x012_best_attack_cell
                          (a0,(u8)((gh_uint)*(gh_byte *)(iVar4 + 0x7c)),(u8)((gh_uint)bVar1),(*(int *)((u8 *)pipe_frame + 0xBC)),(int)(*(short *)((u8 *)pipe_frame + 0x9E)),
                           (int)(*(short * *)((u8 *)pipe_frame + 0xB8)),(int)((short *)((u8 *)pipe_frame + 0xA2)),param_2,(*(int *)((u8 *)pipe_frame + 0xAC)));
                if (-1 < *(*(short * *)((u8 *)pipe_frame + 0xB8))) {
                  bVar1 = ((gh_byte *)((u8 *)pipe_frame + 0x0))[iVar9 * 2];
                  if (bVar1 == 8) {
                    iVar4 = x002_get_unit_record((int)*psVar8);
                    bVar2 = -1 < *(char *)(iVar4 + 0x9d);
                  }
                  else {
                    if (bVar1 == 0xc) {
                      iVar4 = x002_get_unit_record((int)*psVar8);
                      if ((*(char *)(iVar4 + 0xa1) == '\0') &&
                         (iVar4 = x002_get_unit_record((int)*psVar8),
                         *(char *)(iVar4 + 0x84) != '\0')) goto LAB_06060eb4;
                      goto LAB_06060f34;
                    }
                    if (bVar1 == 0xd) {
                      iVar4 = x002_get_unit_record((int)*psVar8);
                      cVar6 = *(char *)(iVar4 + 0x9f);
                    }
                    else if (bVar1 == 0xe) {
                      iVar4 = x002_get_unit_record((int)*psVar8);
                      cVar6 = *(char *)(iVar4 + 0x9e);
                    }
                    else {
                      if (bVar1 != 0xf) goto LAB_06060eb4;
                      iVar4 = x002_get_unit_record((int)*psVar8);
                      cVar6 = *(char *)(iVar4 + 0xa4);
                    }
                    bVar2 = cVar6 == '\0';
                  }
                  if (bVar2) {
LAB_06060eb4:
                    *param_4 = 1;
                    iVar9 = iVar9 * 2;
                    param_4[1] = (gh_ushort)((gh_byte *)((u8 *)pipe_frame + 0x0))[iVar9];
                    pbVar7 = (gh_byte *)((int)((short *)((u8 *)pipe_frame + 0x8)) + iVar9 + -7);
                    param_4[2] = (gh_ushort)*pbVar7;
                    iVar9 = x012_list_spell_targets
                                      ((int)((short *)((u8 *)pipe_frame + 0x8))[iVar3],(u8)((gh_uint)((gh_byte *)((u8 *)pipe_frame + 0x0))[iVar9]),(u8)((gh_uint)*pbVar7),
                                       (int)(param_4 + 4),(*(int *)((u8 *)pipe_frame + 0xAC)));
                    param_4[3] = (short)iVar9;
                    x012_unit_path_to(a0,(int)(*(short *)((u8 *)pipe_frame + 0xA0)),(int)((short *)((u8 *)pipe_frame + 0xA2))[0],param_5,param_2,(*(int *)((u8 *)pipe_frame + 0xAC)));
                    return 1;
                  }
                }
              }
LAB_06060f34:
              iVar3 = (int)(short)((short)iVar3 + 1);
            } while (iVar3 < (*(int *)((u8 *)pipe_frame + 0xB4)));
          }
        }
        iVar9 = (int)(short)((short)iVar9 + 1);
      } while (iVar9 < (*(int *)((u8 *)pipe_frame + 0xB0)));
    }
  }
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1HNSNOP ---- */
extern void pd_hnsnop_0605E9EC(short *param_1,int param_2);
/* X1HNSNOP 0x0605E9EC: LIB, 2 files */
LIBSYM(X1HNSNOP, 0x0605ECF8) extern u8 pds_hnsnop_0605ECF8[];
LIBSYM(X1HNSNOP, 0x060633E0) extern u8 pds_hnsnop_060633E0[];
LIB(X1HNSNOP, 0x0605E9EC) void pd_hnsnop_0605E9EC(short *param_1,int param_2)
{
  /* funcdiff: --load "002A0000=WORK/decomp_build/PD/scenes/testdata/X1HNSNOP_0605E9EC_list.bin" --args 0x2A0000,0x2A0100,0,0 */
  /* the grid's junk pointers make the loop run to the step limit; this is a real 4-entry list (ids 0,-3,1,2; both +3 branches) with 4 objects, each pointing to data */
  u32 pipe_frame[18];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  short sVar2;
  gh_undefined4 *puVar3;
  int iVar4;
  int iVar5;
  
  iVar1 = s1st_slAtan((*(volatile u32 *)0x06023AF8) - (*(volatile u32 *)0x06023AE8),(*(volatile u32 *)0x06023AF0) - (*(volatile u32 *)0x06023AE0));
  ((s32 (*)())0x0601568A)(0);
  s1st_slLookAt(0x6023af0,0x6023ae0,(int)(*(volatile s16 *)0x06023A2C));
  ((s32 (*)())0x06015620)();
  ((s32 (*)())FN1ST(0x0600FAE8))();
  ((s32 (*)())FN1ST(0x0600A274))(((u32)((u32)&pds_hnsnop_060633E0)));
  ((s32 (*)())0x06015650)();
  if (*param_1 != -1) {
    sVar2 = *param_1;
    iVar5 = param_2;
    do {
      if (sVar2 != -3) {
        if (*(char *)((int)param_1 + 3) == '\x01') {
          puVar3 = *(gh_undefined4 **)(iVar5 + 0x34);
          (*(gh_undefined4 *)((u8 *)pipe_frame + 0x0)) = *puVar3;
          (*(gh_undefined4 *)((u8 *)pipe_frame + 0x4)) = puVar3[1];
          (*(gh_undefined4 *)((u8 *)pipe_frame + 0x8)) = puVar3[2];
          (*(gh_undefined2 *)((u8 *)pipe_frame + 0x18)) = *(gh_undefined2 *)(puVar3 + 3);
          (*(short *)((u8 *)pipe_frame + 0x1A)) = *(short *)((int)puVar3 + 0xe);
          (*(gh_undefined2 *)((u8 *)pipe_frame + 0x1C)) = *(gh_undefined2 *)(puVar3 + 4);
          (*(gh_undefined4 *)((u8 *)pipe_frame + 0xC)) = puVar3[5];
          (*(gh_undefined4 *)((u8 *)pipe_frame + 0x10)) = puVar3[6];
          (*(gh_undefined4 *)((u8 *)pipe_frame + 0x14)) = puVar3[7];
        }
        else {
          iVar4 = *(int *)(iVar5 + 0x34);
          (*(gh_undefined4 *)((u8 *)pipe_frame + 0x0)) = *(gh_undefined4 *)(iVar4 + 0xc);
          (*(gh_undefined4 *)((u8 *)pipe_frame + 0x4)) = *(gh_undefined4 *)(iVar4 + 0x10);
          (*(gh_undefined4 *)((u8 *)pipe_frame + 0x8)) = *(gh_undefined4 *)(iVar4 + 0x14);
          (*(gh_undefined2 *)((u8 *)pipe_frame + 0x18)) = *(gh_undefined2 *)(iVar4 + 6);
          (*(short *)((u8 *)pipe_frame + 0x1A)) = *(short *)(iVar4 + 8);
          (*(gh_undefined2 *)((u8 *)pipe_frame + 0x1C)) = *(gh_undefined2 *)(iVar4 + 10);
          (*(gh_undefined4 *)((u8 *)pipe_frame + 0xC)) = *(gh_undefined4 *)(iVar4 + 0x1c);
          (*(gh_undefined4 *)((u8 *)pipe_frame + 0x10)) = *(gh_undefined4 *)(iVar4 + 0x20);
          (*(gh_undefined4 *)((u8 *)pipe_frame + 0x14)) = *(gh_undefined4 *)(iVar4 + 0x24);
        }
        ((s32 (*)())0x06015620)();
        if (*(char *)(iVar5 + 2) != -1) {
          ((s32 (*)())FN1ST(0x0600CC60))(param_2 + *(char *)(iVar5 + 2) * 0x38 + 4);
        }
        if (*(char *)(iVar5 + 3) != '\0') {
          (*(short *)((u8 *)pipe_frame + 0x1A)) = (*(short *)((u8 *)pipe_frame + 0x1A)) + (short)iVar1;
        }
        ((s32 (*)())((u32)&pds_hnsnop_0605ECF8))(&(*(gh_undefined4 *)((u8 *)pipe_frame + 0x0)),&(*(gh_undefined2 *)((u8 *)pipe_frame + 0x18)),&(*(gh_undefined4 *)((u8 *)pipe_frame + 0xC)));
        ((s32 (*)())FN1ST(0x0600A274))(iVar5 + 4);
        ((s32 (*)())0x06015650)();
      }
      param_1 = param_1 + 4;
      sVar2 = *param_1;
      iVar5 = iVar5 + 0x38;
    } while (sVar2 != -1);
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: X1BTLP01 ---- */
extern __attribute__((optimize("no-optimize-sibling-calls"))) gh_undefined4 pd_btlp01_0605ED7C(void);
/* X1BTLP01 0x0605ED7C: LIB, 11 files */
LIBSYM(X1BTLP01, 0x0605F750) extern u8 pds_btlp01_0605F750[];
LIBSYM(X1BTLP01, 0x0605F7D0) extern u8 pds_btlp01_0605F7D0[];
LIBSYM(X1BTLP01, 0x0605FAA8) extern u8 pds_btlp01_0605FAA8[];
LIBSYM(X1BTLP01, 0x060649E0) extern u8 pds_btlp01_060649E0[];
LIBSYM(X1BTLP01, 0x060649E4) extern u8 pds_btlp01_060649E4[];
extern u8 pds_btlp01_060649E0[] __attribute__((aligned(4)));
extern u8 pds_btlp01_060649E4[] __attribute__((aligned(4)));
extern u8 pds_btlp01_060649E8[] __attribute__((aligned(4)));
LIB(X1BTLP01, 0x0605ED7C) __attribute__((optimize("no-optimize-sibling-calls"))) gh_undefined4 pd_btlp01_0605ED7C(void)
{
  /* funcdiff: --stub 0605F948=5,0605F4D0=5,0605F714=5 --stub-captured */  /* the attr callee (F948 in X1BTLP01, F4D0 in X1BTLP02, F714 in X1BTLP03) is a void callee (S3's sc_scenery_attr in C): the original returns the r0 it leaves, the C version leaves another; stubbed it returns the same in both */
  /* ED7C's own work (the three data stores, the calls and their arguments, FAA8's result) is still compared; equal with 0605FAA8 stubbed too */
  gh_uint uVar1;
  u8 *p;
  
  p = **(u8 ***)0x00290000;
  (*(u8 *volatile *)((u32)((u32)&pds_btlp01_060649E8))) = p;
  if ((((int)*p & 2U) == 0) || (((int)*p & 0x80U) != 0)) {
    (*(volatile u32 *)((u32)((u32)&pds_btlp01_060649E4))) = 0x29210c;
    (*(volatile u16 *)((u32)((u32)&pds_btlp01_060649E0))) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)((u32)((u32)&pds_btlp01_060649E4))) = 0x60a000c;
    (*(volatile u16 *)((u32)((u32)&pds_btlp01_060649E0))) = (*(volatile s16 *)0x060A0008);
  }
  ((s32 (*)())((u32)&pds_btlp01_0605F750))();
  ((s32 (*)())((u32)&pds_btlp01_0605F7D0))(((u32)((u32)&pds_btlp01_06061F28 + 0x48)));
  uVar1 = ((s32 (*)())0x06043D30)();
  return ((s32 (*)())((u32)&pds_btlp01_0605FAA8))(0,0,3,uVar1 & 0xffff);
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: X1BTLP03 ---- */
extern __attribute__((optimize("no-tree-switch-conversion", "no-jump-tables"))) gh_undefined4 pd_btlp03_0605E28C(void);
/* X1BTLP03 0x0605E28C: LIB, 6 files */
LIBSYM(X1BTLP03, 0x0605E980) extern u8 pds_btlp03_0605E980[];
LIBSYM(X1BTLP03, 0x0605F8B0) extern u8 pds_btlp03_0605F8B0[];
LIBSYM(X1BTLP03, 0x06060630) extern u8 pds_btlp03_06060630[];
LIBSYM(X1BTLP03, 0x06060970) extern u8 pds_btlp03_06060970[];
LIBSYM(X1BTLP03, 0x06060CD4) extern u8 pds_btlp03_06060CD4[];
LIBSYM(X1BTLP03, 0x06060D84) extern u8 pds_btlp03_06060D84[];
LIBSYM(X1BTLP03, 0x06062110) extern u8 pds_btlp03_06062110[];
LIBSYM(X1BTLP03, 0x06062140) extern u8 pds_btlp03_06062140[];
LIBSYM(X1BTLP03, 0x06062170) extern u8 pds_btlp03_06062170[];
LIBSYM(X1BTLP03, 0x060621A0) extern u8 pds_btlp03_060621A0[];
LIB(X1BTLP03, 0x0605E28C) __attribute__((optimize("no-tree-switch-conversion", "no-jump-tables"))) gh_undefined4 pd_btlp03_0605E28C(void)
{
  /* funcdiff: --args 0,0,0,0;1,0,0,0 --stub 06070468=0,0605E980=0,06070060=0,060701A4=0,06070210=0,06070294=0x06020000,06070150=0x06020000,0607024C=0,0605F8B0=0x06020000,06070000=0,06070354=0,06060630=0,06060CD4=0,06060970=0,06060D84=0,0607015C=0,060701B0=0,0607018C=0,06070198=0,0602A33C=0,0602A30C=0,0602B044=0,02431280=0,06074BF8=0,0602A530=0,0605E8C0=0,0605F7F0=0x06020000,060601D0=0,06060874=0,06060510=0,06060924=0,0605E92C=0,0605F85C=0x06020000,0606023C=0,060608E0=0,0606057C=0,06060990=0 --nargs 060701A4=3,06070210=2,06070294=0,06070150=1,0607024C=2,06070000=1,06070354=3,0607015C=3,060701B0=2,0607018C=3,06070198=1,06070060=1,0605F8B0=1,06060630=4,06060CD4=4,06060970=4,06060D84=1,0605E980=1,0602A33C=0,0602A30C=1,0605E8C0=1,0605F7F0=1,060601D0=4,06060874=4,06060510=4,06060924=1,0605E92C=1,0605F85C=1,0606023C=4,060608E0=4,0606057C=4,06060990=1 */
  /* the callees run X012/X022 gh_code on a battle state's junk (they call back scene tasks and wander); stubbed they return at once, their calls stay compared; the in-file helpers of X1BTLP04 and X1BTLP06 (this block is a library copy) are listed at their own addresses; the counts are the engine functions' real arities */
  gh_byte bVar1;
  int iVar2;
  gh_uint uVar3;
  int iVar4;
  u16 *cam;
  int iVar7;
  volatile u16 *b;
  u16 v;
  int a0;
  
  a0 = 0;
  iVar2 = s1st_rand_n(100);
  iVar4 = 0x19;
  if (0x31 < iVar2) {
    iVar4 = 0x25;
  }
  s1st_sound_cmd(iVar4);
  iVar2 = x002_flagbyte_get(0xce0);
  switch(iVar2) {
  case 1:
    iVar2 = 2;
    break;
  case 2:
    iVar2 = 3;
    break;
  case 3:
    iVar2 = 4;
    break;
  case 4:
    iVar2 = 5;
    break;
  case 5:
    iVar2 = 6;
    break;
  case 6:
    iVar2 = 7;
    break;
  case 7:
    iVar2 = 8;
    break;
  case 8:
    iVar2 = 9;
    break;
  case 9:
    iVar2 = 10;
    break;
  case 10:
    iVar2 = 0;
    break;
  default:
    goto switchD_0605e2d0_default;
  }
  x002_flagbyte_set(0xce0,iVar2);
switchD_0605e2d0_default:
  bank_pd_file_load(0x19a,0);
  s1st_fade_to_black(0x73,0x1e);
  s1st_fade_wait();
  x002_cutscene_begin();
  ((s32 (*)())0x06070468)();
  bVar1 = *(gh_byte *)((*(volatile u32 *)0x0602A054) + 0x102);
  if (bVar1 == 2) {
    a0 = 0x14;
    ((s32 (*)())((u32)&pds_btlp03_0605E980))(0x14);
    x012_battle_deploy(((u32)((u32)&pds_btlp03_06062140)));
  }
  else if (bVar1 < 3) {
    if (bVar1 != 1) goto LAB_0605e3e8;
    a0 = 0;
    ((s32 (*)())((u32)&pds_btlp03_0605E980))(0);
    x012_battle_deploy(((u32)((u32)&pds_btlp03_06062110)));
  }
  else {
    if (bVar1 != 3) goto LAB_0605e3e8;
    a0 = 7;
    ((s32 (*)())((u32)&pds_btlp03_0605E980))(7);
    x012_battle_deploy(((u32)((u32)&pds_btlp03_06062170)));
  }
LAB_0605e3e8:
  x012_ai_strategy_item(a0,0x1300000,0x1b00000);
  x012_unit_slot_param(a0,0);
  iVar2 = x012_occ_build(a0,0);
  *(gh_undefined1 *)(iVar2 + 0x5d) = 0;
  x012_unit_path_to(a0);
  iVar2 = s1st_rand_n(100);
  if (iVar2 < 0x32) {
    v = 0x7a2e;
  }
  else {
    iVar2 = s1st_rand_n(100);
    v = 0;
    if (iVar2 < 0x32) {
      v = 0x85d2;
    }
  }
  cam = (*(u16 *volatile *)0x0603CA80);
  cam[1] = v;
  *(*(u16 *volatile *)0x0603CA20) = *cam;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  x012_ai_strategy_magic(a0,0);
  iVar2 = x012_unit_path_to(a0);
  *(gh_undefined1 *)(iVar2 + 0x5c) = 1;
  iVar2 = ((s32 (*)())((u32)&pds_btlp03_0605F8B0))(0x2000);
  *(gh_undefined1 *)(iVar2 + 0x5c) = 0;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x012_cost_fill(0x28);
  s1st_sound_cmd(0x221);
  (*(volatile u32 *)0x06023AF4) = 3;
  x012_unit_clear_status(0xff,0xff,0xff);
  s1st_fade_wait();
  ((s32 (*)())((u32)&pds_btlp03_06060630))(0x28,0x2e,8,0x2e,3,4);
  ((s32 (*)())((u32)&pds_btlp03_06060CD4))(0x28,0x2e,8,0x2e,3,4);
  ((s32 (*)())((u32)&pds_btlp03_06060970))(0x28,0x2e,8,0x2e,3,4);
  ((s32 (*)())((u32)&pds_btlp03_06060D84))(((u32)((u32)&pds_btlp03_060621A0)));
  s1st_wait_frames(3);
  (*(volatile u32 *)0x06023AF4) = 10;
  x012_unit_clear_status(0,0,0);
  b = (volatile u16 *)((u32)((u32)&pds_btlp03_060621A0));
  iVar7 = 1;
  do {
    uVar3 = 0x1fU - iVar7 & 0x1f;
    v = (gh_ushort)(uVar3 << 10) | (gh_ushort)(uVar3 << 5) | (gh_ushort)uVar3;
    b[2] = v;
    b[3] = v;
    b[4] = v;
    b[5] = v;
    b[8] = v;
    b[9] = v;
    b[10] = v;
    b[11] = v;
    b[14] = v;
    b[15] = v;
    b[16] = v;
    b[17] = v;
    b[20] = v;
    b[21] = v;
    b[22] = v;
    b[23] = v;
    b[26] = v;
    b[27] = v;
    b[28] = v;
    b[29] = v;
    b[32] = v;
    b[33] = v;
    b[34] = v;
    b[35] = v;
    b[38] = v;
    b[39] = v;
    b[40] = v;
    b[41] = v;
    b[44] = v;
    b[45] = v;
    b[46] = v;
    b[47] = v;
    b[50] = v;
    b[51] = v;
    b[52] = v;
    b[53] = v;
    b[56] = v;
    b[57] = v;
    b[58] = v;
    b[59] = v;
    b[62] = v;
    b[63] = v;
    b[64] = v;
    b[65] = v;
    b[68] = v;
    b[69] = v;
    b[70] = v;
    b[71] = v;
    ((s32 (*)())((u32)&pds_btlp03_06060D84))(((u32)((u32)&pds_btlp03_060621A0)));
    s1st_wait_frames(2);
    iVar7 = iVar7 + 1;
  } while (iVar7 < 0xe);
  cam = (*(u16 *volatile *)0x0603CA80);
  cam[10] = 0xc00;
  cam[1] = 0;
  x012_cost_fill(0x28);
  x012_unit_path_to_partial(a0,0x20000,0x10000);
  x012_e36(a0,2);
  x012_AI(a0,0x1300000,0x2900000);
  x012_unit_slot_flags(a0);
  x012_e36(a0,1);
  s1st_sound_cmd(0x20c);
  (*(volatile u32 *)0x06023AF4) = 0x28;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0x28);
  s1st_fade_wait();
  x002_cutscene_end();
  x002_force_heal(-1);
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-10: X1BTLP01 ---- */
extern void pd_btlp01_0605EC30(int param_1);
/* X1BTLP01 0x0605EC30: LIB, 9 files */
LIB(X1BTLP01, 0x0605EC30) void pd_btlp01_0605EC30(int param_1)
{
  /* funcdiff: --args 0x060E0000,0,0,0;0x060E0100,1,0,0 */  /* the grid's junk argument points into the file's own gh_code; a pointer to scratch memory instead (same in both) */
  x005_sprite_register_sheet(param_1);
  asm volatile("");
  return;
}

#pragma GCC diagnostic pop   /* scene_pipe.py adds its blocks above this line */
