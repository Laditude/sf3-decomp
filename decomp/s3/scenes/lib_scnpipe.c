/* lib_scnpipe.c: functions two or more scene files share (the batches' PAIR and LIB lines), drafted from Ghidra's
 * export by tools/decomp/ghidra2c.py and tested by tools/decomp/scene_pipe.py, which appends them here; to be named
 * and read. Each block is written from the file its batch names (sc_<file>_<address>); the in-file addresses it uses
 * are LIBSYMs (scs_<file>_<address>, or the name a lib file already gives the address). Ghidra's types carry a gh_
 * prefix here (ghidra.h's own names would reach every file compiled after this one). */
#include "scene.h"

#pragma GCC diagnostic push
#pragma GCC diagnostic warning "-Wint-conversion"
#pragma GCC diagnostic warning "-Wincompatible-pointer-types"
typedef unsigned char gh_undefined, gh_undefined1, gh_byte;
typedef unsigned short gh_undefined2, gh_word, gh_ushort;
typedef unsigned int gh_undefined4, gh_dword, gh_uint;
typedef unsigned long long gh_undefined8, gh_ulonglong;
typedef long long gh_longlong;
typedef int gh_bool;
typedef s32 gh_code();
#define GH_CONCAT44(hi, lo) (((unsigned long long)(u32)(hi) << 32) | (u32)(lo))

/* ---- tools/decomp/scene_pipe.py, 2026-11-03: X1JASN00 ---- */
extern void sc_jasn00_06061F5C(void);
/* X1JASN00 0x06061F5C: PAIR with X1LEMO_C.BIN */
extern void sc_jasn00_06061FD0(void);
LIBSYM(X1JASN00, 0x06062384) extern u8 scs_jasn00_06062384[];
LIBSYM(X1JASN00, 0x0606246C) extern u8 scs_jasn00_0606246C[];
LIBSYM(X1JASN00, 0x06064410) extern u8 scs_jasn00_06064410[];
LIB(X1JASN00, 0x06061F5C) void sc_jasn00_06061F5C(void)
{
  (*(volatile u32 *)((u32)((u32)&scs_jasn00_06064410 + 0x4))) = (*(volatile u32 *)((u32)((u32)&scs_jasn00_06064410 + 0x4))) + 0x40000;
  (*(volatile u32 *)((u32)((u32)&scs_jasn00_06064410 + 0x10))) = (*(volatile u32 *)((u32)((u32)&scs_jasn00_06064410 + 0x10))) + 0x40000;
  (*(volatile u32 *)((u32)((u32)&scs_jasn00_06064410 + 0x1C))) = (*(volatile u32 *)((u32)((u32)&scs_jasn00_06064410 + 0x1C))) + 0x40000;
  (*(volatile u32 *)((u32)((u32)&scs_jasn00_06064410 + 0x28))) = (*(volatile u32 *)((u32)((u32)&scs_jasn00_06064410 + 0x28))) + 0x40000;
  if ((int)0x3e7ffff < (*(volatile s32 *)((u32)((u32)&scs_jasn00_06064410 + 0x4)))) {
    s1st_task_remove(((u32)((u32)&sc_jasn00_06061FD0)));
    s1st_task_remove(((u32)((u32)&scs_jasn00_06062384)));
    s1st_task_remove(((u32)((u32)&scs_jasn00_0606246C)));
    s1st_task_remove(((u32)(&sc_jasn00_06061F5C)));
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-03: X1DLMA2J ---- */
extern void sc_dlma2j_0605E06C(void);
extern int sc_dlma2j_0605E574(int param_1,int param_2);
extern void sc_dlma2j_06060050(int param_1,int param_2);
/* X1DLMA2J 0x0605E06C: PAIR with X1DLMA_J.BIN */
LIB(X1DLMA2J, 0x0605E06C) void sc_dlma2j_0605E06C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  s1st_file_load(0x300,0);
  s1st_file_load(0x1da,0);
  (*(volatile u32 *)0x06023B04) = 0x9d3;
  x022_say(-1,0x80);
  while ((*(volatile u16 *)0x060214AC) != 0) {
    s1st_wait_frames(1);
  }
  iVar1 = (*(gh_code *)0x606809c)(0);
  x003_windows_close_all();
  if (iVar1 == 0) {
    s1st_file_load(0x300,0x200000);
    s1st_file_load(0x1da,0x6078000);
    s1st_load_wait();
    x033_new_game();
    x002_scene_load_files(0x5d);
    s1st_load_wait();
  }
  else {
    ((s32 (*)())FN1ST(0x06011F7C))();
  }
  x002_cutscene_end();
  return;
}

/* X1DLMA2J 0x0605E574: PAIR with X1DLMA_J.BIN */
LIB(X1DLMA2J, 0x0605E574) int sc_dlma2j_0605E574(int param_1,int param_2)
{
  int iVar1;
  
  x022_portrait_open(param_1,0x2c,0x34,0x80);
  s1st_file_load_wait(0x1db,0x6078000);
  iVar1 = 0x5a;
  x003_msg_window(param_2,0x5a,0x14,0x81);
  s1st_load_wait();
  do {
    iVar1 = x033_set_class(0,iVar1);
    x003_windows_close_all();
    switch(iVar1) {
    case 1:
      x033_apply_pending_exp(param_2 + 1);
      break;
    case 2:
      x033_level_to(param_2 + 7,0x9b7);
      break;
    case 3:
      x002_force_party_resize(0xc);
      iVar1 = x002_force_list(2,0);
      if (iVar1 == 0) {
        x003_msg_window(param_2 + 0x12,0x5a,0x14,0x81);
      }
      else {
        x022_portrait_close(param_1);
        x033_new_game();
        x022_portrait_open(param_1,0x2c,0x34,0x80);
      }
      break;
    case -1:
    case 0:
      x022_portrait_close(param_1);
      return iVar1;
    }
    iVar1 = 0x5a;
    x003_msg_window(param_2,0x5a,0x14,0x81);
  } while( 1 );
}

/* X1DLMA2J 0x06060050: PAIR with X1DLMA_J.BIN */
LIB(X1DLMA2J, 0x06060050) void sc_dlma2j_06060050(int param_1,int param_2)
{
  gh_bool bVar1;
  int iVar2;
  
  iVar2 = x002_flag_test(0x103);
  if ((iVar2 != 0) && (bVar1 = param_2 < 5, param_2 = 1, bVar1)) {
    param_2 = 0;
  }
  (*(volatile u32 *)0x06023B04) = param_2 + 0x9dc;
  x022_say(param_1,0x80);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: X1DEKA ---- */
extern void sc_deka_06060B14(void);
/* X1DEKA 0x06060B14: PAIR with X1OHCAVE.BIN */
LIBSYM(X1DEKA, 0x060624D4) extern u8 scs_deka_060624D4[];
LIB(X1DEKA, 0x06060B14) void sc_deka_06060B14(void)
{
  gh_uint uVar1;
  gh_uint uVar2;
  gh_uint uVar3;
  gh_ushort *puVar4;
  int iVar5;
  gh_ushort uVar6;
  gh_uint uVar7;
  int iVar8;
  gh_ushort *puVar9;
  
  iVar8 = 0;
  puVar9 = (gh_ushort *)((u32)((u32)&scs_deka_060624D4));
  do {
    uVar7 = 0;
    puVar4 = puVar9;
    do {
      if (iVar8 == 0) {
        uVar1 = uVar7;
        if ((int)uVar7 < 0) {
          uVar1 = uVar7 + 3;
        }
        uVar1 = ((int)uVar1 >> 2) + 0xb;
        if (0x1f < (int)uVar1) {
          uVar1 = 0x1f;
        }
        uVar3 = uVar7 & 1;
        if (uVar3 == 0) {
          uVar1 = uVar1 - 2;
        }
        uVar2 = uVar7;
        if ((int)uVar7 < 0) {
          uVar2 = uVar7 + 3;
        }
        iVar5 = ((int)uVar2 >> 2) + 3;
        if (0x1f < iVar5) {
          iVar5 = 0x1f;
        }
        uVar6 = (gh_ushort)iVar5;
        if (uVar3 == 0) {
          uVar6 = uVar6 - 2;
        }
        uVar2 = uVar7;
        if ((int)uVar7 < 0) {
          uVar2 = uVar7 + 3;
        }
        uVar2 = ((int)uVar2 >> 2) + 6;
        if (0x1f < (int)uVar2) {
          uVar2 = 0x1f;
        }
        if (uVar3 == 0) {
          uVar2 = uVar2 - 2;
        }
      }
      else {
        uVar1 = uVar7 - 0x40;
        if ((int)uVar1 < 0) {
          uVar1 = 0;
        }
        uVar6 = (short)((gh_ulonglong)((gh_longlong)(int)uVar1 * 0x2aaaaaab) >> 0x20) +
                (gh_ushort)((uVar1 & 0x80000000) != 0);
        uVar2 = uVar1 + 4;
        uVar2 = (int)uVar2 / 3 + ((int)uVar2 >> 0x1f) + (gh_uint)((uVar2 & 0x80000000) != 0);
        if (0x1f < (int)uVar2) {
          uVar2 = 0x1f;
        }
        if ((int)uVar1 < 0) {
          uVar1 = uVar1 + 3;
        }
        uVar1 = (int)uVar1 >> 2;
        if (0x1f < (int)uVar1) {
          uVar1 = 0x1f;
        }
      }
      *puVar4 = (gh_ushort)((uVar1 & 0x1f) << 10) | (gh_ushort)((uVar2 & 0x1f) << 5) | uVar6 & 0x1f |
                0x8000;
      uVar7 = uVar7 + 1;
      puVar4 = puVar4 + 1;
    } while (0x7f >= (int)uVar7);
    puVar9 = puVar9 + 0x80;
    iVar8 = iVar8 + 1;
  } while (iVar8 <= (int)(gh_uint)(0x7f < (int)uVar7));
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: X1DAIDAI ---- */
extern void sc_daidai_06063834(void);
/* X1DAIDAI 0x06063834: PAIR with X1TODI00.BIN */
LIBSYM(X1DAIDAI, 0x06063810) extern u8 scs_daidai_06063810[];
LIBSYM(X1DAIDAI, 0x0606381C) extern u8 scs_daidai_0606381C[];
LIBSYM(X1DAIDAI, 0x06063828) extern u8 scs_daidai_06063828[];
LIBSYM(X1DAIDAI, 0x06065B0C) extern u8 scs_daidai_06065B0C[];
LIBSYM(X1DAIDAI, 0x06065B0D) extern u8 scs_daidai_06065B0D[];
LIBSYM(X1DAIDAI, 0x06065B0E) extern u8 scs_daidai_06065B0E[];
LIBSYM(X1DAIDAI, 0x06065B10) extern u8 scs_daidai_06065B10[];
LIBSYM(X1DAIDAI, 0x06065B14) extern u8 scs_daidai_06065B14[];
LIBSYM(X1DAIDAI, 0x06065B18) extern u8 scs_daidai_06065B18[];
LIBSYM(X1DAIDAI, 0x06065FF4) extern u8 scs_daidai_06065FF4[];
LIB(X1DAIDAI, 0x06063834) void sc_daidai_06063834(void)
{
  gh_bool bVar1;
  short *psVar2;
  int iVar3;
  gh_uint a1;
  gh_uint a1_00;
  gh_uint a1_01;
  
  bVar1 = **(short **)((*(volatile u32 *)((u32)((u32)&scs_daidai_06065FF4))) + 0x1c) == -1;
  if (((*(volatile u16 *)0x060214BA) & 0x800) != 0) {
    (*(volatile u8 *)((u32)((u32)&scs_daidai_06065B0C))) = '\0';
    (*(volatile u8 *)((u32)((u32)&scs_daidai_06065B0D))) = '\0';
    (*(volatile u8 *)((u32)((u32)&scs_daidai_06065B0E))) = '\0';
  }
  if (((*(volatile u32 *)((u32)((u32)&scs_daidai_06065B10))) == 0) || (((*(volatile u16 *)0x060214BA) & 0x80) != 0)) {
    if (((*(volatile u16 *)0x060214BA) & 0x40) == 0) {
      if (((*(volatile u16 *)0x060214BA) & 0x400) != 0) {
        (*(volatile u8 *)((u32)((u32)&scs_daidai_06065B0C))) = (*(volatile u8 *)((u32)((u32)&scs_daidai_06065B0C))) + '\x01';
      }
    }
    else {
      (*(volatile u8 *)((u32)((u32)&scs_daidai_06065B0C))) = (*(volatile u8 *)((u32)((u32)&scs_daidai_06065B0C))) + -1;
    }
    (*(volatile u32 *)((u32)((u32)&scs_daidai_06065B10))) = 4;
  }
  if (((*(volatile u32 *)((u32)((u32)&scs_daidai_06065B14))) == 0) || (((*(volatile u16 *)0x060214BA) & 0x80) != 0)) {
    if (((*(volatile u16 *)0x060214BA) & 0x20) == 0) {
      if (((*(volatile u16 *)0x060214BA) & 0x100) != 0) {
        (*(volatile u8 *)((u32)((u32)&scs_daidai_06065B0D))) = (*(volatile u8 *)((u32)((u32)&scs_daidai_06065B0D))) + '\x01';
      }
    }
    else {
      (*(volatile u8 *)((u32)((u32)&scs_daidai_06065B0D))) = (*(volatile u8 *)((u32)((u32)&scs_daidai_06065B0D))) + -1;
    }
    (*(volatile u32 *)((u32)((u32)&scs_daidai_06065B14))) = 4;
  }
  if (((*(volatile u32 *)((u32)((u32)&scs_daidai_06065B18))) == 0) || (((*(volatile u16 *)0x060214BA) & 0x80) != 0)) {
    if (((*(volatile u16 *)0x060214BA) & 0x10) == 0) {
      if (((*(volatile u16 *)0x060214BA) & 0x200) != 0) {
        (*(volatile u8 *)((u32)((u32)&scs_daidai_06065B0E))) = (*(volatile u8 *)((u32)((u32)&scs_daidai_06065B0E))) + '\x01';
      }
    }
    else {
      (*(volatile u8 *)((u32)((u32)&scs_daidai_06065B0E))) = (*(volatile u8 *)((u32)((u32)&scs_daidai_06065B0E))) + -1;
    }
    (*(volatile u32 *)((u32)((u32)&scs_daidai_06065B18))) = 4;
  }
  if (0 < (*(volatile s32 *)((u32)((u32)&scs_daidai_06065B10)))) {
    (*(volatile u32 *)((u32)((u32)&scs_daidai_06065B10))) = (*(volatile u32 *)((u32)((u32)&scs_daidai_06065B10))) + -1;
  }
  if (0 < (*(volatile s32 *)((u32)((u32)&scs_daidai_06065B14)))) {
    (*(volatile u32 *)((u32)((u32)&scs_daidai_06065B14))) = (*(volatile u32 *)((u32)((u32)&scs_daidai_06065B14))) + -1;
  }
  if (0 < (*(volatile s32 *)((u32)((u32)&scs_daidai_06065B18)))) {
    (*(volatile u32 *)((u32)((u32)&scs_daidai_06065B18))) = (*(volatile u32 *)((u32)((u32)&scs_daidai_06065B18))) + -1;
  }
  iVar3 = *(int *)((*(volatile u32 *)((u32)((u32)&scs_daidai_06065FF4))) + 0x1c);
  a1_00 = (int)*(short *)(iVar3 + 0x12) + (int)(*(volatile u8 *)((u32)((u32)&scs_daidai_06065B0C))) & 0x1f;
  a1_01 = (int)*(short *)(iVar3 + 0x14) + (int)(*(volatile u8 *)((u32)((u32)&scs_daidai_06065B0D))) & 0x1f;
  if (bVar1) {
    psVar2 = (short *)(*(int *)((*(volatile u32 *)((u32)((u32)&scs_daidai_06065FF4))) + 0xc) + 0xc);
  }
  else {
    psVar2 = (short *)(iVar3 + 0x16);
  }
  a1 = (int)*psVar2 + (int)(*(volatile u8 *)((u32)((u32)&scs_daidai_06065B0E))) & 0x1f;
  s1st_set_sys_byte(5,a1_00);
  s1st_set_sys_byte(1,a1_01);
  if (bVar1) {
    s1st_set_sys_byte(-5,a1);
  }
  else {
    s1st_set_sys_byte(-7,a1);
    s1st_debug_print(((u32)((u32)&scs_daidai_06063810)),0x18,0x14);
    s1st_debug_print_dec(a1_00 + 1,0x18,0x15);
    s1st_debug_print_dec(0x1f - a1_00,0x14,0x15);
    s1st_debug_print(((u32)((u32)&scs_daidai_0606381C)),0x18,0x16);
    s1st_debug_print_dec(a1_01 + 1,0x18,0x17);
    s1st_debug_print_dec(0x1f - a1_01,0x14,0x17);
  }
  s1st_debug_print(((u32)((u32)&scs_daidai_06063828)),0x18,0x18);
  s1st_debug_print_dec(a1 + 1,0x18,0x19);
  s1st_debug_print_dec(0x1f - a1,0x14,0x19);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: X1DLMAN2 ---- */
extern void sc_dlman2_06060C50(gh_undefined4 param_1,gh_uint param_2);
/* X1DLMAN2 0x06060C50: PAIR with X1DLMANT.BIN */
LIBSYM(X1DLMAN2, 0x0606243C) extern u8 scs_dlman2_0606243C[];
LIBSYM(X1DLMAN2, 0x06062478) extern u8 scs_dlman2_06062478[];
LIBSYM(X1DLMAN2, 0x060626F8) extern u8 scs_dlman2_060626F8[];
LIBSYM(X1DLMAN2, 0x06064138) extern u8 scs_dlman2_06064138[];
LIBSYM(X1DLMAN2, 0x06064180) extern u8 scs_dlman2_06064180[];
LIB(X1DLMAN2, 0x06060C50) void sc_dlman2_06060C50(gh_undefined4 param_1,gh_uint param_2)
{
  gh_uint uVar1;
  int iVar2;
  
  uVar1 = param_2 + ((param_2 & 0x80000000) != 0);
  (*(volatile u32 *)((u32)((u32)&scs_dlman2_06064180 + 0xC))) =
       ((int)uVar1 >> 1) +
       (((int)uVar1 >> 1) / 0x18 + ((int)uVar1 >> 0x1f) + (gh_uint)((uVar1 & 0x80000000) != 0)) * -0x18
  ;
  (*(volatile u32 *)((u32)((u32)&scs_dlman2_06064138 + 0x30))) = (*(volatile u32 *)((u32)((u32)&scs_dlman2_0606243C)));
  (*(volatile u32 *)((u32)((u32)&scs_dlman2_06064138 + 0x34))) = (*(volatile u32 *)((u32)((u32)&scs_dlman2_06064180 + 0xC))) * 0x30 + (*(volatile u32 *)((u32)((u32)&scs_dlman2_060626F8)));
  (*(volatile u32 *)((u32)((u32)&scs_dlman2_06064138 + 0x3C))) = (0x18 - (*(volatile u32 *)((u32)((u32)&scs_dlman2_06064180 + 0xC)))) * 0x18;
  (*(volatile u32 *)((u32)((u32)&scs_dlman2_06064138 + 0x40))) = 0;
  param_2 = param_2 * 2;
  (*(volatile u32 *)((u32)((u32)&scs_dlman2_06064180))) = (*(volatile u32 *)((u32)((u32)&scs_dlman2_0606243C))) + (0x17 - (*(volatile u32 *)((u32)((u32)&scs_dlman2_06064180 + 0xC)))) * 0x30;
  (*(volatile u32 *)((u32)((u32)&scs_dlman2_06064180 + 0x4))) = (*(volatile u32 *)((u32)((u32)&scs_dlman2_060626F8)));
  (*(volatile u32 *)((u32)((u32)&scs_dlman2_06064180 + 0x8))) = (*(volatile u32 *)((u32)((u32)&scs_dlman2_060626F8)));
  (*(volatile u32 *)((u32)((u32)&scs_dlman2_06064180 + 0xC))) = (*(volatile u32 *)((u32)((u32)&scs_dlman2_06064180 + 0xC))) * 0x18;
  (*(volatile u32 *)((u32)((u32)&scs_dlman2_06064180 + 0x10))) = 0;
  (*(volatile u32 *)((u32)((u32)&scs_dlman2_06064180 + 0x14))) = 0;
  (*(volatile u32 *)((u32)((u32)&scs_dlman2_06064180 + 0x18))) = (*(volatile u32 *)((u32)((u32)&scs_dlman2_060626F8)));
  (*(volatile u32 *)((u32)((u32)&scs_dlman2_06064180 + 0x1C))) = (*(volatile u32 *)((u32)((u32)&scs_dlman2_060626F8)));
  (*(volatile u32 *)((u32)((u32)&scs_dlman2_06064180 + 0x20))) = (*(volatile u32 *)((u32)((u32)&scs_dlman2_060626F8 + 0x4)));
  (*(volatile u32 *)((u32)((u32)&scs_dlman2_06064180 + 0x24))) = 0x240;
  (*(volatile u32 *)((u32)((u32)&scs_dlman2_06064180 + 0x28))) = 1;
  (*(volatile u32 *)((u32)((u32)&scs_dlman2_06064180 + 0x2C))) = 0;
  iVar2 = param_2 + ((int)param_2 / 0x18 + ((int)param_2 >> 0x1f) +
                    (gh_uint)((param_2 & 0x80000000) != 0)) * -0x18;
  (*(volatile u32 *)((u32)((u32)&scs_dlman2_06064180 + 0x34))) = (*(volatile u32 *)((u32)((u32)&scs_dlman2_06062478)));
  (*(volatile u32 *)((u32)((u32)&scs_dlman2_06064180 + 0x30))) = (*(volatile u32 *)((u32)((u32)&scs_dlman2_060626F8 + 0x4))) + iVar2 * 0x30;
  (*(volatile u32 *)((u32)((u32)&scs_dlman2_06064138 + 0x38))) = (*(volatile u32 *)((u32)((u32)&scs_dlman2_06064138 + 0x34)));
  (*(volatile u32 *)((u32)((u32)&scs_dlman2_06064180 + 0x38))) = ((s32 (*)())FN1ST(0x06013BEC))(0x33);
  (*(volatile u32 *)((u32)((u32)&scs_dlman2_06064180 + 0x38))) = (*(volatile u32 *)((u32)((u32)&scs_dlman2_06064180 + 0x38))) + iVar2 * 0x30;
  (*(volatile u32 *)((u32)((u32)&scs_dlman2_06064180 + 0x3C))) = (0x18 - iVar2) * 0x18;
  (*(volatile u32 *)((u32)((u32)&scs_dlman2_06064180 + 0x40))) = 4;
  (*(volatile u32 *)((u32)((u32)&scs_dlman2_06064180 + 0x4C))) = (*(volatile u32 *)((u32)((u32)&scs_dlman2_06062478))) + (0x17 - iVar2) * 0x30;
  (*(volatile u32 *)((u32)((u32)&scs_dlman2_06064180 + 0x48))) = (*(volatile u32 *)((u32)((u32)&scs_dlman2_060626F8 + 0x4)));
  (*(volatile u32 *)((u32)((u32)&scs_dlman2_06064180 + 0x50))) = ((s32 (*)())FN1ST(0x06013BEC))(0x33);
  (*(volatile u32 *)((u32)((u32)&scs_dlman2_06064180 + 0x54))) = iVar2 * 0x18;
  (*(volatile u32 *)((u32)((u32)&scs_dlman2_06064180 + 0x58))) = 4;
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: X1DLMA_C ---- */
extern gh_undefined4 sc_dlma_c_0605F36C(void);
/* X1DLMA_C 0x0605F36C: PAIR with X1LEMO2C.BIN */
LIB(X1DLMA_C, 0x0605F36C) gh_undefined4 sc_dlma_c_0605F36C(void)
{
  x002_cutscene_begin();
  x002_cutscene_end();
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: X1BUBBLE ---- */
extern void sc_bubble_0605E4D8(void);
/* X1BUBBLE 0x0605E4D8: PAIR with X1GLRM01.BIN */
LIBSYM(X1BUBBLE, 0x060625C4) extern u8 scs_bubble_060625C4[];
LIB(X1BUBBLE, 0x0605E4D8) void sc_bubble_0605E4D8(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  ((s32 (*)())((u32)&scs_bubble_060625C4))(0x92d);
  x002_cutscene_end();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: X1DLROOM ---- */
extern gh_undefined4 sc_dlroom_0605E06C(void);
/* X1DLROOM 0x0605E06C: PAIR with X1LEMIN1.BIN */
LIBSYM(X1DLROOM, 0x06060414) extern s32 sc_say_random(s32 msg);
LIB(X1DLROOM, 0x0605E06C) gh_undefined4 sc_dlroom_0605E06C(void)
{
  gh_undefined4 uVar1;
  
  uVar1 = ((s32 (*)())((u32)&sc_say_random))(0x991);
  return uVar1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: X1DORA ---- */
extern void sc_dora_060623B8(gh_uint param_1,int param_2);
/* X1DORA 0x060623B8: PAIR with X1TODI00.BIN */
LIB(X1DORA, 0x060623B8) void sc_dora_060623B8(gh_uint param_1,int param_2)
{
  u32 pipe_frame[9];   /* the stack locals at Ghidra's offsets */
  short sVar1;
  gh_dword dVar2;
  gh_word wVar3;
  gh_uint uVar4;
  gh_dword dVar5;
  
  uVar4 = param_1 & 0xffff;
  wVar3 = 0;
  (*(int *)((u8 *)pipe_frame + 0x0)) = 0;
  (*(gh_dword *)((u8 *)pipe_frame + 0x4)) = 0;
  dVar5 = 0x40000;
  (*(gh_dword *)((u8 *)pipe_frame + 0x8)) = 0;
  if ((param_1 & 0x80) != 0) {
    dVar5 = 0xc0000;
  }
  if ((param_1 & 0xf000) != 0) {
    if ((uVar4 >> 0xc & 1) == 0) {
      if ((uVar4 >> 0xd & 1) == 0) {
        if (uVar4 >> 0xf == 0) {
          if ((uVar4 >> 0xe & 1) != 0) {
            wVar3 = 0x4000;
          }
        }
        else {
          wVar3 = 0xc000;
        }
      }
      else if (uVar4 >> 0xf == 0) {
        if ((uVar4 >> 0xe & 1) != 0) {
          wVar3 = 0x2000;
        }
      }
      else {
        wVar3 = 0xe000;
      }
    }
    else if (uVar4 >> 0xf == 0) {
      wVar3 = 0x8000;
      if ((uVar4 >> 0xe & 1) != 0) {
        wVar3 = 0x6000;
      }
    }
    else {
      wVar3 = 0xa000;
    }
    sVar1 = *(short *)((*(volatile u32 *)0x0603CA20) + 2);
    (*(int *)((u8 *)pipe_frame + 0x0)) = 0;
    (*(gh_dword *)((u8 *)pipe_frame + 0x8)) = dVar5;
    ((s32 (*)())0x06015676)();
    ((s32 (*)())0x06009ADC)((int)(short)(sVar1 + wVar3 + 0x8000));
    s1st_slCalcPoint((*(int *)((u8 *)pipe_frame + 0x0)),(*(gh_dword *)((u8 *)pipe_frame + 0x4)),(*(gh_dword *)((u8 *)pipe_frame + 0x8)),(int)&(*(int *)((u8 *)pipe_frame + 0x0)));
    ((s32 (*)())0x06015650)();
  }
  dVar2 = -dVar5;
  if (((param_1 & 0x20) == 0) && (dVar2 = (*(gh_dword *)((u8 *)pipe_frame + 0x4)), (uVar4 >> 8 & 1) != 0)) {
    dVar2 = dVar5;
  }
  (*(gh_dword *)((u8 *)pipe_frame + 0x4)) = dVar2;
  *(int *)(param_2 + 0xc) = *(int *)(param_2 + 0xc) + (*(int *)((u8 *)pipe_frame + 0x0));
  *(gh_dword *)(param_2 + 0x10) = *(int *)(param_2 + 0x10) + (*(gh_dword *)((u8 *)pipe_frame + 0x4));
  *(gh_dword *)(param_2 + 0x14) = *(int *)(param_2 + 0x14) + (*(gh_dword *)((u8 *)pipe_frame + 0x8));
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: X1DST_C ---- */
extern void sc_dst_c_0605FA54(int *param_1,int *param_2,short param_3,int param_4);
/* X1DST_C 0x0605FA54: PAIR with X1SINKO.BIN */
LIB(X1DST_C, 0x0605FA54) void sc_dst_c_0605FA54(int *param_1,int *param_2,short param_3,int param_4)
{
  int iVar1;
  int *piVar2;
  int iVar3;
  
  iVar3 = 0;
  piVar2 = param_2;
  if (0 < param_4) {
    do {
      x022_actor_set_speed(*piVar2,0x60000,0x30000);
      iVar1 = x022_actor_get(7);
      if (iVar1 != 0) {
        x022_actor_set_pos(*piVar2,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
      }
      iVar1 = x022_actor_get(*piVar2);
      *(gh_byte *)(iVar1 + 0x62) = *(gh_byte *)(iVar1 + 0x62) & 0xfe;
      x022_actor_walk_to(*piVar2,*param_1 << 0x10,param_1[1] << 0x10);
      iVar3 = iVar3 + 1;
      param_1 = param_1 + 2;
      piVar2 = piVar2 + 1;
    } while (iVar3 < param_4);
  }
  iVar3 = 0;
  if (0 < param_4) {
    do {
      x022_actor_wait_move(*param_2);
      iVar1 = x022_actor_get(*param_2);
      *(gh_byte *)(iVar1 + 0x62) = *(gh_byte *)(iVar1 + 0x62) | 1;
      x022_actor_set_anim(*param_2,1);
      iVar1 = *param_2;
      param_2 = param_2 + 1;
      x022_actor_turn_to(iVar1,(int)param_3);
      iVar3 = iVar3 + 1;
    } while (iVar3 < param_4);
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: X1FED83 ---- */
extern void sc_fed83_0605E6A8(void);
/* X1FED83 0x0605E6A8: PAIR with X1FED89.BIN */
LIBSYM(X1FED83, 0x0605FA64) extern u8 scs_fed83_0605FA64[];
LIBSYM(X1FED83, 0x06061B08) extern u8 scs_fed83_06061B08[];
LIBSYM(X1FED83, 0x06061B0C) extern u8 scs_fed83_06061B0C[];
LIBSYM(X1FED83, 0x06061B10) extern u8 scs_fed83_06061B10[];
LIBSYM(X1FED83, 0x06062A20) extern u8 scs_fed83_06062A20[];
LIBSYM(X1FED83, 0x06062D04) extern u8 scs_fed83_06062D04[];
LIB(X1FED83, 0x0605E6A8) void sc_fed83_0605E6A8(void)
{
  int iVar1;
  short sVar2;
  int fx;
  u32 a;
  u32 b;
  
  sVar2 = (*(volatile short *)((u32)((u32)&scs_fed83_06061B08)));
  (*(volatile u16 *)((u32)((u32)&scs_fed83_06061B08))) = sVar2 + 1;
  iVar1 = ((s32 (*)())FN1ST(0x060057E0))((int)(short)((short)(sVar2 % 0x2e) * 0x590));
  fx = s1st_slMulFX(0x10000,iVar1 + 0x10000);
  (*(volatile u32 *)((u32)((u32)&scs_fed83_06062A20))) = fx;
  ((s32 (*)())0x06043E44)
            ((*(volatile u32 *)((u32)((u32)&scs_fed83_06061B10))),
             (*(short *)((*(volatile u32 *)((u32)((u32)&scs_fed83_06062D04))) + 0x4e) + 6) * 0x10000 -
             ((fx + (int)((u32)fx >> 31)) >> 1),
             (*(volatile u32 *)((u32)((u32)&scs_fed83_06061B0C))) + fx);
  a = (*(volatile u32 *)((u32)((u32)&scs_fed83_06061B0C))) + 0xccc;
  (*(volatile u32 *)((u32)((u32)&scs_fed83_06061B0C))) = a;
  b = (*(volatile u32 *)((u32)((u32)&scs_fed83_06061B10))) + 0xa3d;
  (*(volatile u32 *)((u32)((u32)&scs_fed83_06061B10))) = b;
  if ((int)0x75300000 < (int)a) {
    (*(volatile u32 *)((u32)((u32)&scs_fed83_06061B0C))) = 0;
  }
  if ((int)0x75300000 < (int)b) {
    (*(volatile u32 *)((u32)((u32)&scs_fed83_06061B10))) = 0;
  }
  ((s32 (*)())((u32)&scs_fed83_0605FA64))(0x10000);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: X1FNK1_J ---- */
extern void sc_fnk1_j_0605E080(void);
extern void sc_fnk1_j_0605E208(void);
/* X1FNK1_J 0x0605E080: PAIR with X1FNK6_J.BIN */
LIB(X1FNK1_J, 0x0605E080) void sc_fnk1_j_0605E080(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  s1st_file_load(0x300,0);
  s1st_file_load(0x1da,0);
  (*(volatile u32 *)0x06023B04) = 0xa0b;
  x022_say(-1,0x80);
  while ((*(volatile u16 *)0x060214AC) != 0) {
    s1st_wait_frames(1);
  }
  iVar1 = (*(gh_code *)0x606809c)(0);
  x003_windows_close_all();
  if (iVar1 == 0) {
    s1st_file_load(0x300,0x200000);
    s1st_file_load(0x1da,0x6078000);
    s1st_load_wait();
    x033_new_game();
    x002_scene_load_files(0x5d);
    s1st_load_wait();
  }
  else {
    ((s32 (*)())FN1ST(0x06011F7C))();
  }
  x002_cutscene_end();
  return;
}

/* X1FNK1_J 0x0605E208: PAIR with X1FNK6_J.BIN */
LIBSYM(X1FNK1_J, 0x06061E24) extern u8 scs_fnk1_j_06061E24[];
extern s32 sc_hq_menu(s32 face, s32 msg);
LIB(X1FNK1_J, 0x0605E208) void sc_fnk1_j_0605E208(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3d,7);
  iVar1 = x002_flag_test(0x82f);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0xa0c;
    x022_say(0x3d,0x80);
    x002_flag_set(0x82f);
  }
  iVar1 = ((s32 (*)())(&sc_hq_menu))(0x3d,0x9f8);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)((u32)((u32)&scs_fnk1_j_06061E24)));
    x022_say(0x3d,0x80);
  }
  x002_cutscene_end();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: X1FNKA01 ---- */
extern void sc_fnka01_0605E3CC(void);
/* X1FNKA01 0x0605E3CC: PAIR with X1FNKA6.BIN */
LIBSYM(X1FNKA01, 0x060601B0) extern u8 scs_fnka01_060601B0[];
LIBSYM(X1FNKA01, 0x06062BE8) extern u8 scs_fnka01_06062BE8[];
LIB(X1FNKA01, 0x0605E3CC) void sc_fnka01_0605E3CC(void)
{
  int iVar1;
  
  iVar1 = ((s32 (*)())((u32)&scs_fnka01_060601B0))(2);
  *(gh_undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = ((s32 (*)())((u32)&scs_fnka01_060601B0))(3);
  *(gh_undefined1 *)(iVar1 + 0x5c) = 3;
  ((s32 (*)())((u32)&scs_fnka01_06062BE8))(1,100,0xf8a);
  iVar1 = ((s32 (*)())((u32)&scs_fnka01_060601B0))(2);
  *(gh_undefined1 *)(iVar1 + 0x5c) = 3;
  iVar1 = ((s32 (*)())((u32)&scs_fnka01_060601B0))(3);
  *(gh_undefined1 *)(iVar1 + 0x5c) = 0;
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: X1FUTT_C ---- */
extern void sc_futt_c_0605E26C(int param_1,int param_2);
extern gh_undefined4 sc_futt_c_0605E740(int param_1);
/* X1FUTT_C 0x0605E26C: PAIR with X1LEMO_C.BIN */
LIBSYM(X1FUTT_C, 0x060621A8) extern u8 scs_futt_c_060621A8[];
LIB(X1FUTT_C, 0x0605E26C) void sc_futt_c_0605E26C(int param_1,int param_2)
{
  if ((*(volatile u32 *)((u32)((u32)&scs_futt_c_060621A8))) != 0) {
    x003_window_close_se((*(volatile u32 *)((u32)((u32)&scs_futt_c_060621A8))));
    (*(volatile u32 *)((u32)((u32)&scs_futt_c_060621A8))) = 0;
  }
  (*(volatile u32 *)((u32)((u32)&scs_futt_c_060621A8))) = x003_window_open_se(param_1,param_2,0x54,0x1c,0);
  x003_print_msg(0x97a,(*(volatile u32 *)((u32)((u32)&scs_futt_c_060621A8))),0,-1);
  x003_print_msg(0x97b,(*(volatile u32 *)((u32)((u32)&scs_futt_c_060621A8))),0x48,0xf);
  x003_print_number(*(int *)((*(volatile u32 *)0x0602A054) + 0xc),6,(*(volatile u32 *)((u32)((u32)&scs_futt_c_060621A8))),8,0xf);
  return;
}

/* X1FUTT_C 0x0605E740: PAIR with X1LEMO_C.BIN */
LIBSYM(X1FUTT_C, 0x0605E240) extern u8 scs_futt_c_0605E240[];
LIBSYM(X1FUTT_C, 0x0605E318) extern u8 scs_futt_c_0605E318[];
LIBSYM(X1FUTT_C, 0x06063164) extern u8 scs_futt_c_06063164[];
LIB(X1FUTT_C, 0x0605E740) gh_undefined4 sc_futt_c_0605E740(int param_1)
{
  u32 pipe_frame[44];   /* the stack locals at Ghidra's offsets */
  gh_ushort uVar1;
  gh_ushort uVar2;
  short sVar3;
  gh_bool bVar4;
  int iVar5;
  int iVar6;
  gh_ushort *puVar7;
  short *psVar8;
  int iVar9;
  int a1;
  
  psVar8 = ((short *)((u8 *)pipe_frame + 0x0));
  bVar4 = 0;
  (*(gh_code *)0x28c00c)(1);
  (*(gh_code *)0x28c048)(0x977,0x977);
  iVar5 = x002_force_list(0,(int)((short *)((u8 *)pipe_frame + 0x0)));
  iVar9 = 0;
  if (0 < iVar5) {
    do {
      iVar6 = x002_get_unit_record((int)*psVar8);
      iVar9 = iVar9 + 1;
      if (*(short *)(iVar6 + 0x36) == 0) {
        bVar4 = 1;
        break;
      }
      psVar8 = psVar8 + 1;
    } while (iVar9 < iVar5);
  }
  ((s32 (*)())((u32)&scs_futt_c_0605E318))(1);
  iVar5 = 0;
  do {
    iVar9 = x002_get_unit_record(param_1);
    uVar1 = *(gh_ushort *)(iVar9 + iVar5 * 2 + 0x2c);
    a1 = (int)(short)uVar1;
    iVar6 = (int)(short)(uVar1 & 0x1ff);
    puVar7 = (gh_ushort *)x002_item_data(iVar6);
    uVar2 = *puVar7;
    iVar9 = x002_item_data(iVar6);
    if ((*(gh_byte *)(iVar9 + 3) & 1) != 0) {
      iVar9 = x002_give_item(param_1,a1);
      if (iVar9 == -1) {
        if (!bVar4) {
          x003_msg_window((*(volatile u32 *)((u32)((u32)&scs_futt_c_06063164))) + 4,0x57,0x14,0x81);
          x003_msg_arg_set(iVar6,2);
          x003_msg_window((*(volatile u32 *)((u32)((u32)&scs_futt_c_06063164))) + 7,0x57,0x14,0x81);
          iVar9 = x002_get_unit_record(param_1);
          *(gh_undefined2 *)(iVar9 + iVar5 * 2 + 0x2c) = 0;
          x002_depot_add(a1);
          ((s32 (*)())((u32)&scs_futt_c_0605E240))(-(gh_uint)(uVar2 >> 2));
          break;
        }
        x003_msg_window((*(volatile u32 *)((u32)((u32)&scs_futt_c_06063164))) + 4,0x57,0x14,0x81);
        x003_msg_arg_set(iVar6,2);
        x003_msg_window((*(volatile u32 *)((u32)((u32)&scs_futt_c_06063164))) + 5,0x57,0x14,0x81);
        while( 1 ) {
          iVar9 = (*(gh_code *)0x28c018)(1,0,uVar1 & 0x1ff);
          x003_windows_close_all();
          if (iVar9 == -1) {
            (*(gh_code *)0x28c024)(1);
            x003_msg_window((*(volatile u32 *)((u32)((u32)&scs_futt_c_06063164))) + 6,0x57,0x14,0x81);
            x003_windows_close_all();
            return 0xffffffff;
          }
          sVar3 = ((short *)((u8 *)pipe_frame + 0x0))[iVar9];
          iVar9 = x002_get_unit_record((int)sVar3);
          if (*(short *)(iVar9 + 0x36) == 0) break;
          ((s32 (*)())0x06054590)();
          s1st_sound_cmd(0x202);
        }
        (*(gh_code *)0x28c024)(1);
        x002_give_item((int)sVar3,a1);
      }
      iVar9 = x002_get_unit_record(param_1);
      *(gh_undefined2 *)(iVar5 * 2 + iVar9 + 0x2c) = 0;
      ((s32 (*)())((u32)&scs_futt_c_0605E240))(-(gh_uint)(uVar2 >> 2));
    }
    iVar5 = iVar5 + 1;
  } while (iVar5 < 2);
  iVar5 = x002_get_unit_record(param_1);
  *(gh_undefined1 *)(iVar5 + 0xa6) = 0;
  x002_unit_recalc(param_1);
  s1st_sound_cmd(0x101);
  sc_futt_c_0605E26C(0xf0,0x98);
  x003_msg_arg_set(param_1,1);
  s1st_jingle_wait();
  x003_msg_window((*(volatile u32 *)((u32)((u32)&scs_futt_c_06063164))) + 3,0x57,0x14,0x81);
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: X1FUTTIN ---- */
extern gh_undefined4 sc_futtin_0605E8EC(void);
/* X1FUTTIN 0x0605E8EC: PAIR with X1GLRM01.BIN */
LIBSYM(X1FUTTIN, 0x060618A4) extern u8 scs_futtin_060618A4[];
LIB(X1FUTTIN, 0x0605E8EC) gh_undefined4 sc_futtin_0605E8EC(void)
{
  gh_undefined4 uVar1;
  
  uVar1 = ((s32 (*)())((u32)&scs_futtin_060618A4))(0x9b9);
  return uVar1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: X1HIGASI ---- */
extern void sc_higasi_0605F4DC(int param_1);
extern void sc_higasi_0605F5D8(int param_1,int param_2,int param_3);
/* X1HIGASI 0x0605F4DC: PAIR with X1NISI.BIN */
LIB(X1HIGASI, 0x0605F4DC) void sc_higasi_0605F4DC(int param_1)
{
  int iVar1;
  
  s1st_sound_cmd(0x248);
  ((s32 (*)())0x0603CAB0)(0x140000,1);
  iVar1 = x022_actor_get(param_1);
  *(gh_undefined1 *)(iVar1 + 0x5c) = 1;
  x022_wait(3);
  iVar1 = x022_actor_get(param_1);
  *(gh_undefined1 *)(iVar1 + 0x5c) = 0;
  x022_wait(1);
  iVar1 = x022_actor_get(param_1);
  *(gh_undefined1 *)(iVar1 + 0x5c) = 1;
  x022_wait(3);
  iVar1 = x022_actor_get(param_1);
  *(gh_undefined1 *)(iVar1 + 0x5c) = 0;
  x022_wait(1);
  iVar1 = x022_actor_get(param_1);
  *(gh_undefined1 *)(iVar1 + 0x5c) = 1;
  x022_wait(3);
  iVar1 = x022_actor_get(param_1);
  *(gh_undefined1 *)(iVar1 + 0x5c) = 0;
  x022_wait(1);
  iVar1 = x022_actor_get(param_1);
  *(gh_undefined1 *)(iVar1 + 0x5c) = 1;
  x022_wait(3);
  iVar1 = x022_actor_get(param_1);
  *(gh_undefined1 *)(iVar1 + 0x5c) = 0;
  x022_wait(1);
  iVar1 = x022_actor_get(param_1);
  *(gh_undefined1 *)(iVar1 + 0x5c) = 1;
  x022_wait(3);
  iVar1 = x022_actor_get(param_1);
  *(gh_undefined1 *)(iVar1 + 0x5c) = 0;
  x022_wait(1);
  iVar1 = x022_actor_get(param_1);
  *(gh_undefined1 *)(iVar1 + 0x5c) = 1;
  x022_wait(3);
  iVar1 = x022_actor_get(param_1);
  *(gh_undefined1 *)(iVar1 + 0x5c) = 0;
  x022_wait(1);
  ((s32 (*)())0x0603CAB0)(0,1);
  return;
}

/* X1HIGASI 0x0605F5D8: PAIR with X1NISI.BIN */
LIBSYM(X1HIGASI, 0x06062968) extern u8 scs_higasi_06062968[];
LIBSYM(X1HIGASI, 0x060629D4) extern u8 scs_higasi_060629D4[];
LIB(X1HIGASI, 0x0605F5D8) void sc_higasi_0605F5D8(int param_1,int param_2,int param_3)
{
  int a0;
  int a0_00;
  
  a0 = x005_obj_create(0x1197,param_1 << 0x10,param_2 << 0x10,param_3 << 0x10);
  a0_00 = x005_obj_create(0x112c,0,0xfc180000,0);
  if (a0_00 != 0) {
    *(gh_undefined1 *)(a0_00 + 0x5d) = 0;
    *(gh_undefined1 *)(a0_00 + 0x61) = 0;
    *(gh_byte *)(a0_00 + 0x62) = *(gh_byte *)(a0_00 + 0x62) | 2;
    *(gh_undefined1 *)(a0_00 + 0x5c) = 0;
    x005_obj_set_anim(a0_00,0);
  }
  if (a0 != 0) {
    *(gh_undefined1 *)(a0 + 0x5d) = 0;
    *(gh_undefined1 *)(a0 + 0x61) = 0;
    *(gh_byte *)(a0 + 0x62) = *(gh_byte *)(a0 + 0x62) | 2;
    *(gh_byte *)(a0 + 0x5c) = *(gh_byte *)(a0 + 0x5c) | 0x40;
    *(gh_dword *)(a0 + 0x1c) = 0x8000;
    *(gh_undefined4 *)(a0 + 0x20) = 0;
    s1st_sound_cmd(0x24f);
    x005_obj_set_script(a0,((u32)((u32)&scs_higasi_06062968)));
  }
  s1st_wait_frames(0x40);
  if (a0_00 != 0) {
    *(int *)(a0_00 + 0xc) = param_1 << 0x10;
    *(gh_dword *)(a0_00 + 0x10) = param_2 + 0xfe980000;
    *(int *)(a0_00 + 0x14) = param_3 << 0x10;
    *(gh_dword *)(a0_00 + 0x3c) = 0x80000000;
    *(gh_dword *)(a0_00 + 0x40) = 0x80000000;
    *(gh_dword *)(a0_00 + 0x44) = 0x80000000;
    *(gh_undefined1 *)(a0_00 + 0x5c) = 0x41;
    s1st_sound_cmd(0x250);
    x005_obj_set_anim(a0_00,1);
  }
  s1st_wait_frames(0x32);
  if (a0 != 0) {
    x005_obj_set_script(a0,((u32)((u32)&scs_higasi_060629D4)));
  }
  if (a0_00 != 0) {
    x005_obj_set_script(a0_00,((u32)((u32)&scs_higasi_060629D4)));
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: X1HOWIN ---- */
extern void sc_howin_0605FEF8(void);
/* X1HOWIN 0x0605FEF8: PAIR with X1PARIN.BIN */
LIBSYM(X1HOWIN, 0x06063234) extern u8 scs_howin_06063234[];
LIBSYM(X1HOWIN, 0x06063238) extern u8 scs_howin_06063238[];
LIBSYM(X1HOWIN, 0x0606323C) extern u8 scs_howin_0606323C[];
LIBSYM(X1HOWIN, 0x06064250) extern u8 scs_howin_06064250[];
LIBSYM(X1HOWIN, 0x06064E50) extern u8 scs_howin_06064E50[];
LIB(X1HOWIN, 0x0605FEF8) void sc_howin_0605FEF8(void)
{
  int iVar1;
  gh_dword dVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  int *piVar6;
  
  switch((*(volatile u8 *)((u32)((u32)&scs_howin_06064E50)))) {
  case 0:
    (*(volatile u32 *)((u32)((u32)&scs_howin_06063234))) = (*(volatile u32 *)((u32)((u32)&scs_howin_06063234))) - 0x20000;
    dVar2 = 0xc0000;
    break;
  case 1:
    (*(volatile u32 *)((u32)((u32)&scs_howin_06063234))) = (*(volatile u32 *)((u32)((u32)&scs_howin_06063234))) - 0x40000;
    dVar2 = 0x10000;
    break;
  case 2:
    (*(volatile u32 *)((u32)((u32)&scs_howin_06063234))) = (*(volatile u32 *)((u32)((u32)&scs_howin_06063234))) - 0x80000;
    dVar2 = 0x20000;
    break;
  case 3:
    (*(volatile u32 *)((u32)((u32)&scs_howin_06063234))) = (*(volatile u32 *)((u32)((u32)&scs_howin_06063234))) - 0xc0000;
    dVar2 = 0x30000;
    break;
  default:
    goto switchD_0605ff1e_default;
  }
  (*(volatile u32 *)((u32)((u32)&scs_howin_06063238))) = (*(volatile u32 *)((u32)((u32)&scs_howin_06063238))) + dVar2;
switchD_0605ff1e_default:
  if ((int)0x1ffffff < (*(volatile s32 *)((u32)((u32)&scs_howin_06063238)))) {
    (*(volatile u32 *)((u32)((u32)&scs_howin_06063238))) = (*(volatile u32 *)((u32)((u32)&scs_howin_06063238))) + 0xfe000000;
  }
  if ((*(volatile s32 *)((u32)((u32)&scs_howin_06063234))) < (int)0xff000000) {
    (*(volatile u32 *)((u32)((u32)&scs_howin_06063234))) = (*(volatile u32 *)((u32)((u32)&scs_howin_06063234))) + 0x1000000;
  }
  (*(volatile u16 *)((u32)((u32)&scs_howin_0606323C))) = 0;
  iVar3 = 0;
  piVar6 = (int *)((u32)((u32)&scs_howin_06064250));
  piVar5 = (int *)&(*(volatile u32 *)((u32)((u32)&scs_howin_06064250 + 0x8)));
  iVar4 = 0;
  do {
    iVar1 = ((s32 (*)())FN1ST(0x06005804))((int)(*(volatile u16 *)((u32)((u32)&scs_howin_0606323C))));
    *piVar6 = (0x10000U - iVar1) * 200 + (*(volatile u32 *)((u32)((u32)&scs_howin_06063238)));
    *(int *)(iVar4 + ((u32)((u32)&scs_howin_06064250 + 0x4))) = iVar3 * 0x10000 + (*(volatile u32 *)((u32)((u32)&scs_howin_06063234)));
    iVar1 = ((s32 (*)())FN1ST(0x06005804))((int)(*(volatile u16 *)((u32)((u32)&scs_howin_0606323C))));
    iVar1 = s1st_slDivFX(0x10000,0x10000 - iVar1);
    *piVar5 = 0x18000 - iVar1;
    piVar5 = piVar5 + 3;
    piVar6 = piVar6 + 3;
    iVar3 = iVar3 + 1;
    (*(volatile u16 *)((u32)((u32)&scs_howin_0606323C))) = (*(volatile u16 *)((u32)((u32)&scs_howin_0606323C))) + 0x51;
    iVar4 = iVar4 + 0xc;
  } while (iVar3 < 0xf0);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: X1IWAOKA ---- */
extern void sc_iwaoka_0605F1C0(void);
/* X1IWAOKA 0x0605F1C0: PAIR with X1KANPO.BIN */
LIBSYM(X1IWAOKA, 0x060627DE) extern u8 scs_iwaoka_060627DE[];
LIBSYM(X1IWAOKA, 0x06063C84) extern u8 scs_iwaoka_06063C84[];
LIB(X1IWAOKA, 0x0605F1C0) void sc_iwaoka_0605F1C0(void)
{
  gh_uint uVar1;
  
  uVar1 = ((s32 (*)())FN1ST(0x060057E0))((int)(*(volatile u16 *)((u32)((u32)&scs_iwaoka_060627DE))));
  (*(volatile u32 *)((u32)((u32)&scs_iwaoka_06063C84))) = (*(volatile u32 *)((u32)((u32)&scs_iwaoka_06063C84))) + ((int)(uVar1 + ((uVar1 & 0x80000000) != 0)) >> 1);
  (*(volatile u16 *)((u32)((u32)&scs_iwaoka_060627DE))) = (*(volatile u16 *)((u32)((u32)&scs_iwaoka_060627DE))) + 0x200;
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: X1LECHA2 ---- */
extern void sc_lecha2_0605E098(int param_1,int param_2);
extern gh_undefined4 sc_lecha2_0605E56C(int param_1);
/* X1LECHA2 0x0605E098: PAIR with X1LEMO2C.BIN */
LIBSYM(X1LECHA2, 0x06063464) extern u8 scs_lecha2_06063464[];
LIB(X1LECHA2, 0x0605E098) void sc_lecha2_0605E098(int param_1,int param_2)
{
  if ((*(volatile u32 *)((u32)((u32)&scs_lecha2_06063464))) != 0) {
    x003_window_close_se((*(volatile u32 *)((u32)((u32)&scs_lecha2_06063464))));
    (*(volatile u32 *)((u32)((u32)&scs_lecha2_06063464))) = 0;
  }
  (*(volatile u32 *)((u32)((u32)&scs_lecha2_06063464))) = x003_window_open_se(param_1,param_2,0x54,0x1c,0);
  x003_print_msg(0x9a4,(*(volatile u32 *)((u32)((u32)&scs_lecha2_06063464))),0,-1);
  x003_print_msg(0x9a5,(*(volatile u32 *)((u32)((u32)&scs_lecha2_06063464))),0x48,0xf);
  x003_print_number(*(int *)((*(volatile u32 *)0x0602A054) + 0xc),6,(*(volatile u32 *)((u32)((u32)&scs_lecha2_06063464))),8,0xf);
  return;
}

/* X1LECHA2 0x0605E56C: PAIR with X1LEMO2C.BIN */
LIBSYM(X1LECHA2, 0x0605E06C) extern u8 scs_lecha2_0605E06C[];
LIBSYM(X1LECHA2, 0x0605E144) extern u8 scs_lecha2_0605E144[];
LIBSYM(X1LECHA2, 0x0606481C) extern u8 scs_lecha2_0606481C[];
LIB(X1LECHA2, 0x0605E56C) gh_undefined4 sc_lecha2_0605E56C(int param_1)
{
  u32 pipe_frame[44];   /* the stack locals at Ghidra's offsets */
  gh_ushort uVar1;
  gh_ushort uVar2;
  short sVar3;
  gh_bool bVar4;
  int iVar5;
  int iVar6;
  gh_ushort *puVar7;
  short *psVar8;
  int iVar9;
  int a1;
  
  psVar8 = ((short *)((u8 *)pipe_frame + 0x0));
  bVar4 = 0;
  (*(gh_code *)0x28c00c)(1);
  (*(gh_code *)0x28c048)(0x9a1,0x9a1);
  iVar5 = x002_force_list(0,(int)((short *)((u8 *)pipe_frame + 0x0)));
  iVar9 = 0;
  if (0 < iVar5) {
    do {
      iVar6 = x002_get_unit_record((int)*psVar8);
      iVar9 = iVar9 + 1;
      if (*(short *)(iVar6 + 0x36) == 0) {
        bVar4 = 1;
        break;
      }
      psVar8 = psVar8 + 1;
    } while (iVar9 < iVar5);
  }
  ((s32 (*)())((u32)&scs_lecha2_0605E144))(1);
  iVar5 = 0;
  do {
    iVar9 = x002_get_unit_record(param_1);
    uVar1 = *(gh_ushort *)(iVar9 + iVar5 * 2 + 0x2c);
    a1 = (int)(short)uVar1;
    iVar6 = (int)(short)(uVar1 & 0x1ff);
    puVar7 = (gh_ushort *)x002_item_data(iVar6);
    uVar2 = *puVar7;
    iVar9 = x002_item_data(iVar6);
    if ((*(gh_byte *)(iVar9 + 3) & 1) != 0) {
      iVar9 = x002_give_item(param_1,a1);
      if (iVar9 == -1) {
        if (!bVar4) {
          x003_msg_window((*(volatile u32 *)((u32)((u32)&scs_lecha2_0606481C))) + 4,0x57,0x14,0x81);
          x003_msg_arg_set(iVar6,2);
          x003_msg_window((*(volatile u32 *)((u32)((u32)&scs_lecha2_0606481C))) + 7,0x57,0x14,0x81);
          iVar9 = x002_get_unit_record(param_1);
          *(gh_undefined2 *)(iVar9 + iVar5 * 2 + 0x2c) = 0;
          x002_depot_add(a1);
          ((s32 (*)())((u32)&scs_lecha2_0605E06C))(-(gh_uint)(uVar2 >> 2));
          break;
        }
        x003_msg_window((*(volatile u32 *)((u32)((u32)&scs_lecha2_0606481C))) + 4,0x57,0x14,0x81);
        x003_msg_arg_set(iVar6,2);
        x003_msg_window((*(volatile u32 *)((u32)((u32)&scs_lecha2_0606481C))) + 5,0x57,0x14,0x81);
        while( 1 ) {
          iVar9 = (*(gh_code *)0x28c018)(1,0,uVar1 & 0x1ff);
          x003_windows_close_all();
          if (iVar9 == -1) {
            (*(gh_code *)0x28c024)(1);
            x003_msg_window((*(volatile u32 *)((u32)((u32)&scs_lecha2_0606481C))) + 6,0x57,0x14,0x81);
            x003_windows_close_all();
            return 0xffffffff;
          }
          sVar3 = ((short *)((u8 *)pipe_frame + 0x0))[iVar9];
          iVar9 = x002_get_unit_record((int)sVar3);
          if (*(short *)(iVar9 + 0x36) == 0) break;
          ((s32 (*)())0x06054590)();
          s1st_sound_cmd(0x202);
        }
        (*(gh_code *)0x28c024)(1);
        x002_give_item((int)sVar3,a1);
      }
      iVar9 = x002_get_unit_record(param_1);
      *(gh_undefined2 *)(iVar5 * 2 + iVar9 + 0x2c) = 0;
      ((s32 (*)())((u32)&scs_lecha2_0605E06C))(-(gh_uint)(uVar2 >> 2));
    }
    iVar5 = iVar5 + 1;
  } while (iVar5 < 2);
  iVar5 = x002_get_unit_record(param_1);
  *(gh_undefined1 *)(iVar5 + 0xa6) = 0;
  x002_unit_recalc(param_1);
  s1st_sound_cmd(0x101);
  sc_lecha2_0605E098(0xf0,0x98);
  x003_msg_arg_set(param_1,1);
  s1st_jingle_wait();
  x003_msg_window((*(volatile u32 *)((u32)((u32)&scs_lecha2_0606481C))) + 3,0x57,0x14,0x81);
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: X1LEMIN2 ---- */
extern gh_undefined4 sc_lemin2_0605E08C(void);
extern void sc_lemin2_0605E538(void);
/* X1LEMIN2 0x0605E08C: PAIR with X1LEMIN4.BIN */
LIBSYM(X1LEMIN2, 0x0605FCA8) extern u8 scs_lemin2_0605FCA8[];
LIB(X1LEMIN2, 0x0605E08C) gh_undefined4 sc_lemin2_0605E08C(void)
{
  gh_undefined4 uVar1;
  
  uVar1 = ((s32 (*)())((u32)&scs_lemin2_0605FCA8))(1,0x708,0xf9b);
  return uVar1;
}

/* X1LEMIN2 0x0605E538: PAIR with X1LEMIN4.BIN */
LIBSYM(X1LEMIN2, 0x06062908) extern u8 scs_lemin2_06062908[];
LIBSYM(X1LEMIN2, 0x0606290A) extern u8 scs_lemin2_0606290A[];
LIBSYM(X1LEMIN2, 0x0606290C) extern u8 scs_lemin2_0606290C[];
LIBSYM(X1LEMIN2, 0x0606290E) extern u8 scs_lemin2_0606290E[];
LIBSYM(X1LEMIN2, 0x06062910) extern u8 scs_lemin2_06062910[];
LIBSYM(X1LEMIN2, 0x06062911) extern u8 scs_lemin2_06062911[];
LIBSYM(X1LEMIN2, 0x06062912) extern u8 scs_lemin2_06062912[];
LIBSYM(X1LEMIN2, 0x06062914) extern u8 scs_lemin2_06062914[];
LIBSYM(X1LEMIN2, 0x06062915) extern u8 scs_lemin2_06062915[];
LIBSYM(X1LEMIN2, 0x06062916) extern u8 scs_lemin2_06062916[];
LIB(X1LEMIN2, 0x0605E538) void sc_lemin2_0605E538(void)
{
  short sVar1;
  gh_undefined1 *puVar2;
  char cVar3;
  char *pcVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  iVar5 = 0;
  puVar2 = (gh_undefined1 *)((u32)((u32)&scs_lemin2_06062910));
  do {
    *puVar2 = 0;
    iVar5 = iVar5 + 1;
    puVar2 = puVar2 + 1;
  } while (iVar5 < 0x10);
  switch(*(gh_undefined2 *)((*(volatile u32 *)0x0602A054) + 0x12)) {
  case 2:
    puVar2 = (gh_undefined1 *)((u32)((u32)&scs_lemin2_06062910));
    break;
  case 3:
  case 4:
    puVar2 = (gh_undefined1 *)((u32)((u32)&scs_lemin2_06062916));
    break;
  case 5:
    puVar2 = (gh_undefined1 *)((u32)((u32)&scs_lemin2_06062912));
    break;
  case 6:
    puVar2 = (gh_undefined1 *)((u32)((u32)&scs_lemin2_06062914));
    break;
  case 7:
    puVar2 = (gh_undefined1 *)((u32)((u32)&scs_lemin2_06062911));
    break;
  default:
    iVar5 = 0;
    puVar2 = (gh_undefined1 *)((u32)((u32)&scs_lemin2_06062910));
    do {
      *puVar2 = 1;
      iVar5 = iVar5 + 1;
      puVar2 = puVar2 + 1;
    } while (iVar5 < 0x10);
    goto LAB_0605e5b4;
  case 9:
    puVar2 = (gh_undefined1 *)((u32)((u32)&scs_lemin2_06062915));
  }
  *puVar2 = 1;
LAB_0605e5b4:
  (*(volatile u16 *)((u32)((u32)&scs_lemin2_0606290C))) = 4;
  (*(volatile u16 *)((u32)((u32)&scs_lemin2_06062908))) = 4;
  (*(volatile u16 *)((u32)((u32)&scs_lemin2_0606290E))) = -1;
  (*(volatile u16 *)((u32)((u32)&scs_lemin2_0606290A))) = -1;
  iVar5 = 0;
  do {
    iVar7 = 0;
    do {
      iVar6 = iVar5 * 4 + iVar7;
      pcVar4 = (char *)(iVar6 + ((u32)((u32)&scs_lemin2_06062910)));
      if (*pcVar4 == '\0') {
        cVar3 = -4;
      }
      else {
        if (iVar7 < (*(volatile u16 *)((u32)((u32)&scs_lemin2_06062908)))) {
          (*(volatile u16 *)((u32)((u32)&scs_lemin2_06062908))) = (short)iVar7;
        }
        if ((short)(*(volatile u16 *)((u32)((u32)&scs_lemin2_0606290A))) < iVar7) {
          (*(volatile u16 *)((u32)((u32)&scs_lemin2_0606290A))) = (short)iVar7;
        }
        if (iVar5 < (*(volatile u16 *)((u32)((u32)&scs_lemin2_0606290C)))) {
          (*(volatile u16 *)((u32)((u32)&scs_lemin2_0606290C))) = (short)iVar5;
        }
        if ((short)(*(volatile u16 *)((u32)((u32)&scs_lemin2_0606290E))) < iVar5) {
          (*(volatile u16 *)((u32)((u32)&scs_lemin2_0606290E))) = (short)iVar5;
        }
        cVar3 = (char)iVar6 * '\x04' + -0x40;
      }
      iVar7 = iVar7 + 1;
      *pcVar4 = cVar3;
    } while (iVar7 < 4);
    iVar5 = iVar5 + 1;
  } while (iVar5 < 4);
  if ((*(volatile u16 *)((u32)((u32)&scs_lemin2_06062908))) == 4) {
    (*(volatile u16 *)((u32)((u32)&scs_lemin2_0606290C))) = 0;
    (*(volatile u16 *)((u32)((u32)&scs_lemin2_06062908))) = 0;
    (*(volatile u16 *)((u32)((u32)&scs_lemin2_0606290E))) = 0x800;
    (*(volatile u16 *)((u32)((u32)&scs_lemin2_0606290A))) = 0x800;
  }
  else {
    (*(volatile u16 *)((u32)((u32)&scs_lemin2_06062908))) = (*(volatile u16 *)((u32)((u32)&scs_lemin2_06062908))) * 0x200;
    (*(volatile u16 *)((u32)((u32)&scs_lemin2_0606290A))) = ((*(volatile u16 *)((u32)((u32)&scs_lemin2_0606290A))) + 1) * 0x200;
    sVar1 = 3 - (*(volatile u16 *)((u32)((u32)&scs_lemin2_0606290E)));
    (*(volatile u16 *)((u32)((u32)&scs_lemin2_0606290E))) = (4 - (*(volatile u16 *)((u32)((u32)&scs_lemin2_0606290C)))) * 0x200;
    (*(volatile u16 *)((u32)((u32)&scs_lemin2_0606290C))) = sVar1 * 0x200;
    ((s32 (*)())FN1ST(0x0600CE84))(((u32)((u32)&scs_lemin2_06062910)));
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: X1LEMIN1 ---- */
extern gh_undefined4 sc_lemin1_0605E06C(void);
extern gh_undefined4 sc_lemin1_0605E0CC(void);
extern gh_undefined4 sc_lemin1_0605E0E4(void);
extern gh_undefined4 sc_lemin1_0605E0FC(void);
extern gh_undefined4 sc_lemin1_0605E114(void);
extern gh_undefined4 sc_lemin1_0605E158(void);
extern gh_undefined4 sc_lemin1_0605E188(void);
extern void sc_lemin1_0605E1A4(void);
extern void sc_lemin1_0605E1E4(void);
extern void sc_lemin1_0605E2DC(void);
extern void sc_lemin1_0605E3BC(void);
extern void sc_lemin1_0605E530(void);
extern void sc_lemin1_0605E6A4(void);
extern void sc_lemin1_0605E818(void);
extern void sc_lemin1_0605E98C(void);
extern void sc_lemin1_0605EA6C(void);
extern void sc_lemin1_0605EBE0(void);
extern void sc_lemin1_0605ED54(void);
extern void sc_lemin1_0605EEC8(void);
extern void sc_lemin1_0605EFDC(void);
extern void sc_lemin1_0605F0F0(void);
extern void sc_lemin1_0605F204(void);
extern void sc_lemin1_0605F318(void);
extern void sc_lemin1_0605F428(void);
extern void sc_lemin1_0605F538(void);
extern void sc_lemin1_0605F648(void);
extern void sc_lemin1_0605F758(void);
extern void sc_lemin1_0605F868(void);
extern void sc_lemin1_0605F978(void);
extern void sc_lemin1_0605FB24(void);
extern void sc_lemin1_060601C8(void);
extern void sc_lemin1_060602D0(gh_undefined1 param_1);
extern void sc_lemin1_060635F0(void);
extern void sc_lemin1_060637B4(void);
/* X1LEMIN1 0x0605E06C: PAIR with X1MAYAIN.BIN */
LIBSYM(X1LEMIN1, 0x06061F5C) extern u8 scs_lemin1_06061F5C[];
LIB(X1LEMIN1, 0x0605E06C) gh_undefined4 sc_lemin1_0605E06C(void)
{
  gh_undefined4 uVar1;
  
  uVar1 = ((s32 (*)())((u32)&scs_lemin1_06061F5C))(0x990);
  return uVar1;
}

/* X1LEMIN1 0x0605E0CC: PAIR with X1LEMIN3.BIN */
LIBSYM(X1LEMIN1, 0x06061F5C) extern u8 scs_lemin1_06061F5C[];
LIB(X1LEMIN1, 0x0605E0CC) gh_undefined4 sc_lemin1_0605E0CC(void)
{
  gh_undefined4 uVar1;
  
  uVar1 = ((s32 (*)())((u32)&scs_lemin1_06061F5C))(0x994);
  return uVar1;
}

/* X1LEMIN1 0x0605E0E4: PAIR with X1LEMIN3.BIN */
LIBSYM(X1LEMIN1, 0x06061F5C) extern u8 scs_lemin1_06061F5C[];
LIB(X1LEMIN1, 0x0605E0E4) gh_undefined4 sc_lemin1_0605E0E4(void)
{
  gh_undefined4 uVar1;
  
  uVar1 = ((s32 (*)())((u32)&scs_lemin1_06061F5C))(0x995);
  return uVar1;
}

/* X1LEMIN1 0x0605E0FC: PAIR with X1LEMIN3.BIN */
LIBSYM(X1LEMIN1, 0x06061F5C) extern u8 scs_lemin1_06061F5C[];
LIB(X1LEMIN1, 0x0605E0FC) gh_undefined4 sc_lemin1_0605E0FC(void)
{
  gh_undefined4 uVar1;
  
  uVar1 = ((s32 (*)())((u32)&scs_lemin1_06061F5C))(0x996);
  return uVar1;
}

/* X1LEMIN1 0x0605E114: PAIR with X1LEMIN3.BIN */
LIBSYM(X1LEMIN1, 0x06061F5C) extern u8 scs_lemin1_06061F5C[];
LIB(X1LEMIN1, 0x0605E114) gh_undefined4 sc_lemin1_0605E114(void)
{
  gh_undefined4 uVar1;
  
  uVar1 = ((s32 (*)())((u32)&scs_lemin1_06061F5C))(0x997);
  return uVar1;
}

/* X1LEMIN1 0x0605E158: PAIR with X1LEMIN3.BIN */
LIBSYM(X1LEMIN1, 0x06061D38) extern u8 scs_lemin1_06061D38[];
LIB(X1LEMIN1, 0x0605E158) gh_undefined4 sc_lemin1_0605E158(void)
{
  gh_undefined4 uVar1;
  
  uVar1 = ((s32 (*)())((u32)&scs_lemin1_06061D38))(2,0x640,0xf99);
  return uVar1;
}

/* X1LEMIN1 0x0605E188: PAIR with X1LEMIN3.BIN */
LIBSYM(X1LEMIN1, 0x06061D38) extern u8 scs_lemin1_06061D38[];
LIB(X1LEMIN1, 0x0605E188) gh_undefined4 sc_lemin1_0605E188(void)
{
  gh_undefined4 uVar1;
  
  uVar1 = ((s32 (*)())((u32)&scs_lemin1_06061D38))(4,0x6a4,0xf9a);
  return uVar1;
}

/* X1LEMIN1 0x0605E1A4: PAIR with X1LEMIN3.BIN */
LIBSYM(X1LEMIN1, 0x06061490) extern u8 scs_lemin1_06061490[];
LIBSYM(X1LEMIN1, 0x0606395C) extern u8 scs_lemin1_0606395C[];
LIBSYM(X1LEMIN1, 0x06065CE0) extern u8 scs_lemin1_06065CE0[];
LIB(X1LEMIN1, 0x0605E1A4) void sc_lemin1_0605E1A4(void)
{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 0;
  do {
    iVar2 = ((s32 (*)())((u32)&scs_lemin1_06061490))(*(gh_undefined4 *)(iVar3 * 4 + ((u32)((u32)&scs_lemin1_0606395C))));
    iVar1 = iVar3 * 2;
    iVar3 = iVar3 + 1;
    *(gh_undefined2 *)(iVar1 + ((u32)((u32)&scs_lemin1_06065CE0))) = *(gh_undefined2 *)(iVar2 + 8);
  } while (iVar3 < 0xb);
  return;
}

/* X1LEMIN1 0x0605E1E4: PAIR with X1LEMIN3.BIN */
LIBSYM(X1LEMIN1, 0x06061490) extern u8 scs_lemin1_06061490[];
LIBSYM(X1LEMIN1, 0x0606395C) extern u8 scs_lemin1_0606395C[];
LIBSYM(X1LEMIN1, 0x06065CE0) extern u8 scs_lemin1_06065CE0[];
LIB(X1LEMIN1, 0x0605E1E4) void sc_lemin1_0605E1E4(void)
{
  int iVar1;
  gh_undefined4 *puVar2;
  int iVar3;
  
  iVar3 = 0;
  do {
    puVar2 = (gh_undefined4 *)(iVar3 * 4 + ((u32)((u32)&scs_lemin1_0606395C)));
    iVar1 = ((s32 (*)())((u32)&scs_lemin1_06061490))(*puVar2);
    *(gh_undefined2 *)(iVar1 + 8) = *(gh_undefined2 *)(iVar3 * 2 + ((u32)((u32)&scs_lemin1_06065CE0)));
    iVar1 = ((s32 (*)())((u32)&scs_lemin1_06061490))(*puVar2);
    *(gh_undefined1 *)(iVar1 + 0x5c) = 3;
    iVar3 = iVar3 + 1;
  } while (iVar3 < 0xb);
  return;
}

/* X1LEMIN1 0x0605E2DC: PAIR with X1LEMIN3.BIN */
LIBSYM(X1LEMIN1, 0x06061490) extern u8 scs_lemin1_06061490[];
LIBSYM(X1LEMIN1, 0x06061528) extern u8 scs_lemin1_06061528[];
LIBSYM(X1LEMIN1, 0x060615A0) extern u8 scs_lemin1_060615A0[];
LIBSYM(X1LEMIN1, 0x06064E58) extern u8 scs_lemin1_06064E58[];
LIBSYM(X1LEMIN1, 0x06065CD0) extern u8 scs_lemin1_06065CD0[];
LIB(X1LEMIN1, 0x0605E2DC) void sc_lemin1_0605E2DC(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(6);
  *(gh_undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  ((s32 (*)())((u32)&scs_lemin1_06061528))(0x126,((u32)((u32)&scs_lemin1_06064E58)));
  ((s32 (*)())((u32)&scs_lemin1_060615A0))(0x126);
  iVar1 = ((s32 (*)())((u32)&scs_lemin1_06061490))(0x126);
  *(gh_undefined1 *)(iVar1 + 0x5c) = 0;
  x022_wait(10);
  x022_actor_set_speed((*(volatile u32 *)((u32)((u32)&scs_lemin1_06065CD0))),0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim((*(volatile u32 *)((u32)((u32)&scs_lemin1_06065CD0))),2);
  x022_actor_walk_to((*(volatile u32 *)((u32)((u32)&scs_lemin1_06065CD0))),0x2500000,0x8100000);
  x022_wait(10);
  *(gh_undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 6;
  x002_cutscene_end();
  return;
}

/* X1LEMIN1 0x0605E3BC: PAIR with X1LEMIN3.BIN */
LIBSYM(X1LEMIN1, 0x06060690) extern u8 scs_lemin1_06060690[];
LIBSYM(X1LEMIN1, 0x060606E8) extern u8 scs_lemin1_060606E8[];
LIBSYM(X1LEMIN1, 0x06061528) extern u8 scs_lemin1_06061528[];
LIBSYM(X1LEMIN1, 0x060615A0) extern u8 scs_lemin1_060615A0[];
LIBSYM(X1LEMIN1, 0x06064DF8) extern u8 scs_lemin1_06064DF8[];
LIBSYM(X1LEMIN1, 0x06065CD0) extern u8 scs_lemin1_06065CD0[];
LIB(X1LEMIN1, 0x0605E3BC) void sc_lemin1_0605E3BC(void)
{
  gh_undefined2 *puVar1;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  (*(u16 *volatile *)0x0603CA80)[1] = 0x4000;
  ((s32 (*)())((u32)&scs_lemin1_06061528))(0x125,((u32)((u32)&scs_lemin1_06064DF8)));
  ((s32 (*)())((u32)&scs_lemin1_060615A0))(0x125);
  x022_actor_set_speed((*(volatile u32 *)((u32)((u32)&scs_lemin1_06065CD0))),0x20000,0x10000);
  x022_actor_set_anim((*(volatile u32 *)((u32)((u32)&scs_lemin1_06065CD0))),2);
  x022_actor_walk_to((*(volatile u32 *)((u32)((u32)&scs_lemin1_06065CD0))),0x2d00000,0x7900000);
  s1st_sound_cmd(0x20c);
  x022_wait(10);
  (*(volatile u32 *)0x06023AF4) = 0xf;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xf);
  s1st_fade_wait();
  sc_lemin1_0605E1E4();
  s1st_task_remove(((u32)((u32)&scs_lemin1_06060690)));
  ((s32 (*)())((u32)&scs_lemin1_060606E8))(8);
  x022_actor_set_pos((*(volatile u32 *)((u32)((u32)&scs_lemin1_06065CD0))),0x2300000,0x1100000);
  x022_actor_turn_to((*(volatile u32 *)((u32)((u32)&scs_lemin1_06065CD0))),0x4000);
  x022_camera_follow((*(volatile u32 *)((u32)((u32)&scs_lemin1_06065CD0))),0);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x4000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(5);
  x002_cutscene_end();
  return;
}

/* X1LEMIN1 0x0605E530: PAIR with X1LEMIN3.BIN */
LIBSYM(X1LEMIN1, 0x06060690) extern u8 scs_lemin1_06060690[];
LIBSYM(X1LEMIN1, 0x060606E8) extern u8 scs_lemin1_060606E8[];
LIBSYM(X1LEMIN1, 0x06061528) extern u8 scs_lemin1_06061528[];
LIBSYM(X1LEMIN1, 0x060615A0) extern u8 scs_lemin1_060615A0[];
LIBSYM(X1LEMIN1, 0x06064DF8) extern u8 scs_lemin1_06064DF8[];
LIBSYM(X1LEMIN1, 0x06065CD0) extern u8 scs_lemin1_06065CD0[];
LIB(X1LEMIN1, 0x0605E530) void sc_lemin1_0605E530(void)
{
  gh_undefined2 *puVar1;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  (*(u16 *volatile *)0x0603CA80)[1] = 0x8000;
  ((s32 (*)())((u32)&scs_lemin1_06061528))(299,((u32)((u32)&scs_lemin1_06064DF8)));
  ((s32 (*)())((u32)&scs_lemin1_060615A0))(299);
  x022_actor_set_speed((*(volatile u32 *)((u32)((u32)&scs_lemin1_06065CD0))),0x20000,0x10000);
  x022_actor_set_anim((*(volatile u32 *)((u32)((u32)&scs_lemin1_06065CD0))),2);
  x022_actor_walk_to((*(volatile u32 *)((u32)((u32)&scs_lemin1_06065CD0))),0x2500000,0x6f00000);
  s1st_sound_cmd(0x20c);
  x022_wait(10);
  (*(volatile u32 *)0x06023AF4) = 0xf;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xf);
  s1st_fade_wait();
  sc_lemin1_0605E1E4();
  s1st_task_remove(((u32)((u32)&scs_lemin1_06060690)));
  ((s32 (*)())((u32)&scs_lemin1_060606E8))(0xd);
  x022_actor_set_pos((*(volatile u32 *)((u32)((u32)&scs_lemin1_06065CD0))),0x4900000,0x3100000);
  x022_actor_turn_to((*(volatile u32 *)((u32)((u32)&scs_lemin1_06065CD0))),-0x8000);
  x022_camera_follow((*(volatile u32 *)((u32)((u32)&scs_lemin1_06065CD0))),0);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x8000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(5);
  x002_cutscene_end();
  return;
}

/* X1LEMIN1 0x0605E6A4: PAIR with X1LEMIN3.BIN */
LIBSYM(X1LEMIN1, 0x06060690) extern u8 scs_lemin1_06060690[];
LIBSYM(X1LEMIN1, 0x060606E8) extern u8 scs_lemin1_060606E8[];
LIBSYM(X1LEMIN1, 0x06061528) extern u8 scs_lemin1_06061528[];
LIBSYM(X1LEMIN1, 0x060615A0) extern u8 scs_lemin1_060615A0[];
LIBSYM(X1LEMIN1, 0x06064DF8) extern u8 scs_lemin1_06064DF8[];
LIBSYM(X1LEMIN1, 0x06065CD0) extern u8 scs_lemin1_06065CD0[];
LIB(X1LEMIN1, 0x0605E6A4) void sc_lemin1_0605E6A4(void)
{
  gh_undefined2 *puVar1;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  (*(u16 *volatile *)0x0603CA80)[1] = 0x8000;
  ((s32 (*)())((u32)&scs_lemin1_06061528))(300,((u32)((u32)&scs_lemin1_06064DF8)));
  ((s32 (*)())((u32)&scs_lemin1_060615A0))(300);
  x022_actor_set_speed((*(volatile u32 *)((u32)((u32)&scs_lemin1_06065CD0))),0x20000,0x10000);
  x022_actor_set_anim((*(volatile u32 *)((u32)((u32)&scs_lemin1_06065CD0))),2);
  x022_actor_walk_to((*(volatile u32 *)((u32)((u32)&scs_lemin1_06065CD0))),0x1700000,0x6700000);
  s1st_sound_cmd(0x20c);
  x022_wait(10);
  (*(volatile u32 *)0x06023AF4) = 0xf;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xf);
  s1st_fade_wait();
  sc_lemin1_0605E1E4();
  s1st_task_remove(((u32)((u32)&scs_lemin1_06060690)));
  ((s32 (*)())((u32)&scs_lemin1_060606E8))(0xb);
  x022_actor_set_pos((*(volatile u32 *)((u32)((u32)&scs_lemin1_06065CD0))),0x4500000,0x7500000);
  x022_actor_turn_to((*(volatile u32 *)((u32)((u32)&scs_lemin1_06065CD0))),-0x8000);
  x022_camera_follow((*(volatile u32 *)((u32)((u32)&scs_lemin1_06065CD0))),0);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x8000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(5);
  x002_cutscene_end();
  return;
}

/* X1LEMIN1 0x0605E818: PAIR with X1LEMIN3.BIN */
LIBSYM(X1LEMIN1, 0x06060690) extern u8 scs_lemin1_06060690[];
LIBSYM(X1LEMIN1, 0x060606E8) extern u8 scs_lemin1_060606E8[];
LIBSYM(X1LEMIN1, 0x06061528) extern u8 scs_lemin1_06061528[];
LIBSYM(X1LEMIN1, 0x060615A0) extern u8 scs_lemin1_060615A0[];
LIBSYM(X1LEMIN1, 0x06064DF8) extern u8 scs_lemin1_06064DF8[];
LIBSYM(X1LEMIN1, 0x06065CD0) extern u8 scs_lemin1_06065CD0[];
LIB(X1LEMIN1, 0x0605E818) void sc_lemin1_0605E818(void)
{
  gh_undefined2 *puVar1;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  (*(u16 *volatile *)0x0603CA80)[1] = 0x8000;
  ((s32 (*)())((u32)&scs_lemin1_06061528))(0x235,((u32)((u32)&scs_lemin1_06064DF8)));
  ((s32 (*)())((u32)&scs_lemin1_060615A0))(0x235);
  x022_actor_set_speed((*(u32 *)((u32)((u32)&scs_lemin1_06065CD0))),0x20000,0x10000);
  x022_actor_set_anim((*(u32 *)((u32)((u32)&scs_lemin1_06065CD0))),2);
  x022_actor_walk_to((*(u32 *)((u32)((u32)&scs_lemin1_06065CD0))),0xd00000,0x6700000);
  s1st_sound_cmd(0x20c);
  x022_wait(10);
  (*(volatile u32 *)0x06023AF4) = 0xf;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xf);
  s1st_fade_wait();
  sc_lemin1_0605E1E4();
  s1st_task_remove(((u32)((u32)&scs_lemin1_06060690)));
  ((s32 (*)())((u32)&scs_lemin1_060606E8))(0xc);
  x022_actor_set_pos((*(u32 *)((u32)((u32)&scs_lemin1_06065CD0))),0x7300000,0x7500000);
  x022_actor_turn_to((*(u32 *)((u32)((u32)&scs_lemin1_06065CD0))),-0x8000);
  x022_camera_follow((*(u32 *)((u32)((u32)&scs_lemin1_06065CD0))),0);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x8000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(5);
  x002_cutscene_end();
  return;
}

/* X1LEMIN1 0x0605E98C: PAIR with X1LEMIN3.BIN */
LIBSYM(X1LEMIN1, 0x06061490) extern u8 scs_lemin1_06061490[];
LIBSYM(X1LEMIN1, 0x06061528) extern u8 scs_lemin1_06061528[];
LIBSYM(X1LEMIN1, 0x060615A0) extern u8 scs_lemin1_060615A0[];
LIBSYM(X1LEMIN1, 0x06064E58) extern u8 scs_lemin1_06064E58[];
LIBSYM(X1LEMIN1, 0x06065CD0) extern u8 scs_lemin1_06065CD0[];
LIB(X1LEMIN1, 0x0605E98C) void sc_lemin1_0605E98C(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(7);
  *(gh_undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  ((s32 (*)())((u32)&scs_lemin1_06061528))(0x12d,((u32)((u32)&scs_lemin1_06064E58)));
  ((s32 (*)())((u32)&scs_lemin1_060615A0))(0x12d);
  iVar1 = ((s32 (*)())((u32)&scs_lemin1_06061490))(0x12d);
  *(gh_undefined1 *)(iVar1 + 0x5c) = 0;
  x022_wait(10);
  x022_actor_set_speed((*(u32 *)((u32)((u32)&scs_lemin1_06065CD0))),0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim((*(u32 *)((u32)((u32)&scs_lemin1_06065CD0))),2);
  x022_actor_walk_to((*(u32 *)((u32)((u32)&scs_lemin1_06065CD0))),0xb00000,0x5f00000);
  x022_wait(10);
  *(gh_undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 7;
  x002_cutscene_end();
  return;
}

/* X1LEMIN1 0x0605EA6C: PAIR with X1LEMIN3.BIN */
LIBSYM(X1LEMIN1, 0x06060690) extern u8 scs_lemin1_06060690[];
LIBSYM(X1LEMIN1, 0x060606E8) extern u8 scs_lemin1_060606E8[];
LIBSYM(X1LEMIN1, 0x06061528) extern u8 scs_lemin1_06061528[];
LIBSYM(X1LEMIN1, 0x060615A0) extern u8 scs_lemin1_060615A0[];
LIBSYM(X1LEMIN1, 0x06064DF8) extern u8 scs_lemin1_06064DF8[];
LIBSYM(X1LEMIN1, 0x06065CD0) extern u8 scs_lemin1_06065CD0[];
LIB(X1LEMIN1, 0x0605EA6C) void sc_lemin1_0605EA6C(void)
{
  gh_undefined2 *puVar1;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  (*(u16 *volatile *)0x0603CA80)[1] = 0x8000;
  ((s32 (*)())((u32)&scs_lemin1_06061528))(0x130,((u32)((u32)&scs_lemin1_06064DF8)));
  ((s32 (*)())((u32)&scs_lemin1_060615A0))(0x130);
  x022_actor_set_speed((*(u32 *)((u32)((u32)&scs_lemin1_06065CD0))),0x20000,0x10000);
  x022_actor_set_anim((*(u32 *)((u32)((u32)&scs_lemin1_06065CD0))),2);
  x022_actor_walk_to((*(u32 *)((u32)((u32)&scs_lemin1_06065CD0))),0x2300000,0x4500000);
  s1st_sound_cmd(0x20c);
  x022_wait(10);
  (*(volatile u32 *)0x06023AF4) = 0xf;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xf);
  s1st_fade_wait();
  sc_lemin1_0605E1E4();
  s1st_task_remove(((u32)((u32)&scs_lemin1_06060690)));
  ((s32 (*)())((u32)&scs_lemin1_060606E8))(9);
  x022_actor_set_pos((*(u32 *)((u32)((u32)&scs_lemin1_06065CD0))),0x4700000,0x5500000);
  x022_actor_turn_to((*(u32 *)((u32)((u32)&scs_lemin1_06065CD0))),-0x8000);
  x022_camera_follow((*(u32 *)((u32)((u32)&scs_lemin1_06065CD0))),0);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x8000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(5);
  x002_cutscene_end();
  return;
}

/* X1LEMIN1 0x0605EBE0: PAIR with X1LEMIN3.BIN */
LIBSYM(X1LEMIN1, 0x06060690) extern u8 scs_lemin1_06060690[];
LIBSYM(X1LEMIN1, 0x060606E8) extern u8 scs_lemin1_060606E8[];
LIBSYM(X1LEMIN1, 0x06061528) extern u8 scs_lemin1_06061528[];
LIBSYM(X1LEMIN1, 0x060615A0) extern u8 scs_lemin1_060615A0[];
LIBSYM(X1LEMIN1, 0x06064DF8) extern u8 scs_lemin1_06064DF8[];
LIBSYM(X1LEMIN1, 0x06065CD0) extern u8 scs_lemin1_06065CD0[];
LIB(X1LEMIN1, 0x0605EBE0) void sc_lemin1_0605EBE0(void)
{
  gh_undefined2 *puVar1;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  (*(u16 *volatile *)0x0603CA80)[1] = 0x8000;
  ((s32 (*)())((u32)&scs_lemin1_06061528))(0x12e,((u32)((u32)&scs_lemin1_06064DF8)));
  ((s32 (*)())((u32)&scs_lemin1_060615A0))(0x12e);
  x022_actor_set_speed((*(u32 *)((u32)((u32)&scs_lemin1_06065CD0))),0x20000,0x10000);
  x022_actor_set_anim((*(u32 *)((u32)((u32)&scs_lemin1_06065CD0))),2);
  x022_actor_walk_to((*(u32 *)((u32)((u32)&scs_lemin1_06065CD0))),0x1900000,0x4500000);
  s1st_sound_cmd(0x20c);
  x022_wait(10);
  (*(volatile u32 *)0x06023AF4) = 0xf;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xf);
  s1st_fade_wait();
  sc_lemin1_0605E1E4();
  s1st_task_remove(((u32)((u32)&scs_lemin1_06060690)));
  ((s32 (*)())((u32)&scs_lemin1_060606E8))(10);
  x022_actor_set_pos((*(u32 *)((u32)((u32)&scs_lemin1_06065CD0))),0x7300000,0x5500000);
  x022_actor_turn_to((*(u32 *)((u32)((u32)&scs_lemin1_06065CD0))),-0x8000);
  x022_camera_follow((*(u32 *)((u32)((u32)&scs_lemin1_06065CD0))),0);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x8000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(5);
  x002_cutscene_end();
  return;
}

/* X1LEMIN1 0x0605ED54: PAIR with X1LEMIN3.BIN */
LIBSYM(X1LEMIN1, 0x06060690) extern u8 scs_lemin1_06060690[];
LIBSYM(X1LEMIN1, 0x060606E8) extern u8 scs_lemin1_060606E8[];
LIBSYM(X1LEMIN1, 0x06061528) extern u8 scs_lemin1_06061528[];
LIBSYM(X1LEMIN1, 0x060615A0) extern u8 scs_lemin1_060615A0[];
LIBSYM(X1LEMIN1, 0x06064DF8) extern u8 scs_lemin1_06064DF8[];
LIBSYM(X1LEMIN1, 0x06065CD0) extern u8 scs_lemin1_06065CD0[];
LIB(X1LEMIN1, 0x0605ED54) void sc_lemin1_0605ED54(void)
{
  gh_undefined2 *puVar1;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  (*(u16 *volatile *)0x0603CA80)[1] = 0x8000;
  ((s32 (*)())((u32)&scs_lemin1_06061528))(0x132,((u32)((u32)&scs_lemin1_06064DF8)));
  ((s32 (*)())((u32)&scs_lemin1_060615A0))(0x132);
  x022_actor_set_speed((*(u32 *)((u32)((u32)&scs_lemin1_06065CD0))),0x20000,0x10000);
  x022_actor_set_anim((*(u32 *)((u32)((u32)&scs_lemin1_06065CD0))),2);
  x022_actor_walk_to((*(u32 *)((u32)((u32)&scs_lemin1_06065CD0))),0xb00000,0x4d00000);
  s1st_sound_cmd(0x20c);
  x022_wait(10);
  (*(volatile u32 *)0x06023AF4) = 0xe;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xe);
  s1st_fade_wait();
  sc_lemin1_0605E1E4();
  s1st_task_remove(((u32)((u32)&scs_lemin1_06060690)));
  ((s32 (*)())((u32)&scs_lemin1_060606E8))(0xe);
  x022_actor_set_pos((*(u32 *)((u32)((u32)&scs_lemin1_06065CD0))),0x6b00000,0x3100000);
  x022_actor_turn_to((*(u32 *)((u32)((u32)&scs_lemin1_06065CD0))),-0x8000);
  x022_camera_follow((*(u32 *)((u32)((u32)&scs_lemin1_06065CD0))),0);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x8000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(5);
  x002_cutscene_end();
  return;
}

/* X1LEMIN1 0x0605EEC8: PAIR with X1LEMIN3.BIN */
LIBSYM(X1LEMIN1, 0x06060690) extern u8 scs_lemin1_06060690[];
LIBSYM(X1LEMIN1, 0x060606E8) extern u8 scs_lemin1_060606E8[];
LIBSYM(X1LEMIN1, 0x06065CD0) extern u8 scs_lemin1_06065CD0[];
LIB(X1LEMIN1, 0x0605EEC8) void sc_lemin1_0605EEC8(void)
{
  gh_undefined2 *puVar1;
  int iVar2;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  s1st_sound_cmd(0x20c);
  (*(volatile u32 *)0x06023AF4) = 0xf;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xf);
  s1st_fade_wait();
  s1st_task_remove(((u32)((u32)&scs_lemin1_06060690)));
  ((s32 (*)())((u32)&scs_lemin1_060606E8))(1);
  x022_actor_set_pos((*(volatile u32 *)((u32)((u32)&scs_lemin1_06065CD0))),0x1500000,0x1000000);
  x022_actor_turn_to((*(volatile u32 *)((u32)((u32)&scs_lemin1_06065CD0))),-0x4000);
  x022_wait(5);
  iVar2 = x022_camera_obj();
  *(gh_undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_follow((*(volatile u32 *)((u32)((u32)&scs_lemin1_06065CD0))),0);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0xc000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  return;
}

/* X1LEMIN1 0x0605EFDC: PAIR with X1LEMIN3.BIN */
LIBSYM(X1LEMIN1, 0x06060690) extern u8 scs_lemin1_06060690[];
LIBSYM(X1LEMIN1, 0x060606E8) extern u8 scs_lemin1_060606E8[];
LIBSYM(X1LEMIN1, 0x06065CD0) extern u8 scs_lemin1_06065CD0[];
LIB(X1LEMIN1, 0x0605EFDC) void sc_lemin1_0605EFDC(void)
{
  gh_undefined2 *puVar1;
  int iVar2;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  s1st_sound_cmd(0x20c);
  (*(volatile u32 *)0x06023AF4) = 0xf;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xf);
  s1st_fade_wait();
  s1st_task_remove(((u32)((u32)&scs_lemin1_06060690)));
  ((s32 (*)())((u32)&scs_lemin1_060606E8))(1);
  x022_actor_set_pos((*(volatile u32 *)((u32)((u32)&scs_lemin1_06065CD0))),0x300000,0x1000000);
  x022_actor_turn_to((*(volatile u32 *)((u32)((u32)&scs_lemin1_06065CD0))),0x4000);
  x022_wait(5);
  iVar2 = x022_camera_obj();
  *(gh_undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_follow((*(volatile u32 *)((u32)((u32)&scs_lemin1_06065CD0))),0);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x4000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  return;
}

/* X1LEMIN1 0x0605F0F0: PAIR with X1LEMIN3.BIN */
LIBSYM(X1LEMIN1, 0x06060690) extern u8 scs_lemin1_06060690[];
LIBSYM(X1LEMIN1, 0x060606E8) extern u8 scs_lemin1_060606E8[];
LIBSYM(X1LEMIN1, 0x06065CD0) extern u8 scs_lemin1_06065CD0[];
LIB(X1LEMIN1, 0x0605F0F0) void sc_lemin1_0605F0F0(void)
{
  gh_undefined2 *puVar1;
  int iVar2;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  s1st_sound_cmd(0x20c);
  (*(volatile u32 *)0x06023AF4) = 0xf;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xf);
  s1st_fade_wait();
  s1st_task_remove(((u32)((u32)&scs_lemin1_06060690)));
  ((s32 (*)())((u32)&scs_lemin1_060606E8))(6);
  x022_actor_set_pos((*(u32 *)((u32)((u32)&scs_lemin1_06065CD0))),0x700000,0x7200000);
  x022_actor_turn_to((*(u32 *)((u32)((u32)&scs_lemin1_06065CD0))),0x4000);
  x022_wait(5);
  iVar2 = x022_camera_obj();
  *(gh_undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_follow((*(u32 *)((u32)((u32)&scs_lemin1_06065CD0))),0);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x4000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  return;
}

/* X1LEMIN1 0x0605F204: PAIR with X1LEMIN3.BIN */
LIBSYM(X1LEMIN1, 0x06060690) extern u8 scs_lemin1_06060690[];
LIBSYM(X1LEMIN1, 0x060606E8) extern u8 scs_lemin1_060606E8[];
LIBSYM(X1LEMIN1, 0x06065CD0) extern u8 scs_lemin1_06065CD0[];
LIB(X1LEMIN1, 0x0605F204) void sc_lemin1_0605F204(void)
{
  gh_undefined2 *puVar1;
  int iVar2;

  x002_flag_set(0x138);
  x002_cutscene_begin();
  s1st_sound_cmd(0x20c);
  (*(volatile u32 *)0x06023AF4) = 0xf;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xf);
  s1st_fade_wait();
  s1st_task_remove(((u32)((u32)&scs_lemin1_06060690)));
  ((s32 (*)())((u32)&scs_lemin1_060606E8))(7);
  x022_actor_set_pos((*(u32 *)((u32)((u32)&scs_lemin1_06065CD0))),0x2900000,0x5000000);
  x022_actor_turn_to((*(u32 *)((u32)((u32)&scs_lemin1_06065CD0))),-0x4000);
  x022_wait(5);
  iVar2 = x022_camera_obj();
  *(gh_undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_follow((*(u32 *)((u32)((u32)&scs_lemin1_06065CD0))),0);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0xc000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  return;
}

/* X1LEMIN1 0x0605F318: PAIR with X1LEMIN3.BIN */
LIBSYM(X1LEMIN1, 0x06060690) extern u8 scs_lemin1_06060690[];
LIBSYM(X1LEMIN1, 0x060606E8) extern u8 scs_lemin1_060606E8[];
LIBSYM(X1LEMIN1, 0x06065CD0) extern u8 scs_lemin1_06065CD0[];
LIB(X1LEMIN1, 0x0605F318) void sc_lemin1_0605F318(void)
{
  gh_undefined2 *puVar1;
  int iVar2;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  s1st_sound_cmd(0x20c);
  (*(volatile u32 *)0x06023AF4) = 0xf;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xf);
  s1st_fade_wait();
  s1st_task_remove(((u32)((u32)&scs_lemin1_06060690)));
  ((s32 (*)())((u32)&scs_lemin1_060606E8))(6);
  x022_actor_set_pos((*(volatile u32 *)((u32)((u32)&scs_lemin1_06065CD0))),0x2900000,0x7900000);
  x022_actor_turn_to((*(volatile u32 *)((u32)((u32)&scs_lemin1_06065CD0))),-0x4000);
  x022_wait(5);
  iVar2 = x022_camera_obj();
  *(gh_undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_follow((*(volatile u32 *)((u32)((u32)&scs_lemin1_06065CD0))),0);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0xf000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  return;
}

/* X1LEMIN1 0x0605F428: PAIR with X1LEMIN3.BIN */
LIBSYM(X1LEMIN1, 0x06060690) extern u8 scs_lemin1_06060690[];
LIBSYM(X1LEMIN1, 0x060606E8) extern u8 scs_lemin1_060606E8[];
LIBSYM(X1LEMIN1, 0x06065CD0) extern u8 scs_lemin1_06065CD0[];
LIB(X1LEMIN1, 0x0605F428) void sc_lemin1_0605F428(void)
{
  gh_undefined2 *puVar1;
  int iVar2;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  s1st_sound_cmd(0x20c);
  (*(volatile u32 *)0x06023AF4) = 0xf;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xf);
  s1st_fade_wait();
  s1st_task_remove(((u32)((u32)&scs_lemin1_06060690)));
  ((s32 (*)())((u32)&scs_lemin1_060606E8))(7);
  x022_actor_set_pos((*(volatile u32 *)((u32)((u32)&scs_lemin1_06065CD0))),0x2300000,0x4900000);
  x022_actor_turn_to((*(volatile u32 *)((u32)((u32)&scs_lemin1_06065CD0))),0);
  x022_wait(5);
  iVar2 = x022_camera_obj();
  *(gh_undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_follow((*(volatile u32 *)((u32)((u32)&scs_lemin1_06065CD0))),0);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0xf000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  return;
}

/* X1LEMIN1 0x0605F538: PAIR with X1LEMIN3.BIN */
LIBSYM(X1LEMIN1, 0x06060690) extern u8 scs_lemin1_06060690[];
LIBSYM(X1LEMIN1, 0x060606E8) extern u8 scs_lemin1_060606E8[];
LIBSYM(X1LEMIN1, 0x06065CD0) extern u8 scs_lemin1_06065CD0[];
LIB(X1LEMIN1, 0x0605F538) void sc_lemin1_0605F538(void)
{
  gh_undefined2 *puVar1;
  int iVar2;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  s1st_sound_cmd(0x20c);
  (*(volatile u32 *)0x06023AF4) = 0xf;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xf);
  s1st_fade_wait();
  s1st_task_remove(((u32)((u32)&scs_lemin1_06060690)));
  ((s32 (*)())((u32)&scs_lemin1_060606E8))(7);
  x022_actor_set_pos((*(volatile u32 *)((u32)((u32)&scs_lemin1_06065CD0))),0x1900000,0x4900000);
  x022_actor_turn_to((*(volatile u32 *)((u32)((u32)&scs_lemin1_06065CD0))),0);
  x022_wait(5);
  iVar2 = x022_camera_obj();
  *(gh_undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_follow((*(volatile u32 *)((u32)((u32)&scs_lemin1_06065CD0))),0);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0xf000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  return;
}

/* X1LEMIN1 0x0605F648: PAIR with X1LEMIN3.BIN */
LIBSYM(X1LEMIN1, 0x06060690) extern u8 scs_lemin1_06060690[];
LIBSYM(X1LEMIN1, 0x060606E8) extern u8 scs_lemin1_060606E8[];
LIBSYM(X1LEMIN1, 0x06065CD0) extern u8 scs_lemin1_06065CD0[];
LIB(X1LEMIN1, 0x0605F648) void sc_lemin1_0605F648(void)
{
  gh_undefined2 *puVar1;
  int iVar2;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  s1st_sound_cmd(0x20c);
  (*(volatile u32 *)0x06023AF4) = 0xf;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xf);
  s1st_fade_wait();
  s1st_task_remove(((u32)((u32)&scs_lemin1_06060690)));
  ((s32 (*)())((u32)&scs_lemin1_060606E8))(6);
  x022_actor_set_pos((*(volatile u32 *)((u32)((u32)&scs_lemin1_06065CD0))),0x1700000,0x6b00000);
  x022_actor_turn_to((*(volatile u32 *)((u32)((u32)&scs_lemin1_06065CD0))),0);
  x022_wait(5);
  iVar2 = x022_camera_obj();
  *(gh_undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_follow((*(volatile u32 *)((u32)((u32)&scs_lemin1_06065CD0))),0);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0xf000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  return;
}

/* X1LEMIN1 0x0605F758: PAIR with X1LEMIN3.BIN */
LIBSYM(X1LEMIN1, 0x06060690) extern u8 scs_lemin1_06060690[];
LIBSYM(X1LEMIN1, 0x060606E8) extern u8 scs_lemin1_060606E8[];
LIBSYM(X1LEMIN1, 0x06065CD0) extern u8 scs_lemin1_06065CD0[];
LIB(X1LEMIN1, 0x0605F758) void sc_lemin1_0605F758(void)
{
  gh_undefined2 *puVar1;
  int iVar2;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  s1st_sound_cmd(0x20c);
  (*(volatile u32 *)0x06023AF4) = 0xf;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xf);
  s1st_fade_wait();
  s1st_task_remove(((u32)((u32)&scs_lemin1_06060690)));
  ((s32 (*)())((u32)&scs_lemin1_060606E8))(6);
  x022_actor_set_pos((*(volatile u32 *)((u32)((u32)&scs_lemin1_06065CD0))),0xd00000,0x6b00000);
  x022_actor_turn_to((*(volatile u32 *)((u32)((u32)&scs_lemin1_06065CD0))),0);
  x022_wait(5);
  iVar2 = x022_camera_obj();
  *(gh_undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_follow((*(volatile u32 *)((u32)((u32)&scs_lemin1_06065CD0))),0);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0xf000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  return;
}

/* X1LEMIN1 0x0605F868: PAIR with X1LEMIN3.BIN */
LIBSYM(X1LEMIN1, 0x06060690) extern u8 scs_lemin1_06060690[];
LIBSYM(X1LEMIN1, 0x060606E8) extern u8 scs_lemin1_060606E8[];
LIBSYM(X1LEMIN1, 0x06065CD0) extern u8 scs_lemin1_06065CD0[];
LIB(X1LEMIN1, 0x0605F868) void sc_lemin1_0605F868(void)
{
  gh_undefined2 *puVar1;
  int iVar2;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  s1st_sound_cmd(0x20c);
  (*(volatile u32 *)0x06023AF4) = 0xf;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xf);
  s1st_fade_wait();
  s1st_task_remove(((u32)((u32)&scs_lemin1_06060690)));
  ((s32 (*)())((u32)&scs_lemin1_060606E8))(6);
  x022_actor_set_pos((*(volatile u32 *)((u32)((u32)&scs_lemin1_06065CD0))),0x2500000,0x7300000);
  x022_actor_turn_to((*(volatile u32 *)((u32)((u32)&scs_lemin1_06065CD0))),0);
  x022_wait(5);
  iVar2 = x022_camera_obj();
  *(gh_undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_follow((*(volatile u32 *)((u32)((u32)&scs_lemin1_06065CD0))),0);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0xf000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  return;
}

/* X1LEMIN1 0x0605F978: PAIR with X1LEMIN3.BIN */
LIBSYM(X1LEMIN1, 0x06060690) extern u8 scs_lemin1_06060690[];
LIBSYM(X1LEMIN1, 0x060606E8) extern u8 scs_lemin1_060606E8[];
LIBSYM(X1LEMIN1, 0x06065CD0) extern u8 scs_lemin1_06065CD0[];
LIB(X1LEMIN1, 0x0605F978) void sc_lemin1_0605F978(void)
{
  gh_undefined2 *puVar1;
  int iVar2;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  s1st_sound_cmd(0x20c);
  (*(volatile u32 *)0x06023AF4) = 0xf;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xf);
  s1st_fade_wait();
  s1st_task_remove(((u32)((u32)&scs_lemin1_06060690)));
  ((s32 (*)())((u32)&scs_lemin1_060606E8))(7);
  x022_actor_set_pos((*(u32 *)((u32)((u32)&scs_lemin1_06065CD0))),0xb00000,0x5100000);
  x022_actor_turn_to((*(u32 *)((u32)((u32)&scs_lemin1_06065CD0))),-0x3000);
  x022_wait(5);
  iVar2 = x022_camera_obj();
  *(gh_undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_follow((*(u32 *)((u32)((u32)&scs_lemin1_06065CD0))),0);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0xf000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  return;
}

/* X1LEMIN1 0x0605FB24: PAIR with X1LEMIN3.BIN */
LIBSYM(X1LEMIN1, 0x06065CD0) extern u8 scs_lemin1_06065CD0[];
LIB(X1LEMIN1, 0x0605FB24) void sc_lemin1_0605FB24(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x97d;
  x022_actors_face_each_other((*(volatile u32 *)((u32)((u32)&scs_lemin1_06065CD0))),0x52);
  x022_wait(5);
  x022_say(0x52,0x80);
  x002_cutscene_end();
  return;
}

/* X1LEMIN1 0x060601C8: PAIR with X1LEMIN3.BIN */
LIBSYM(X1LEMIN1, 0x06065CD4) extern u8 scs_lemin1_06065CD4[];
LIB(X1LEMIN1, 0x060601C8) void sc_lemin1_060601C8(void)
{
  if ((*(int *)((*(volatile u32 *)((u32)((u32)&scs_lemin1_06065CD4))) + 0xc) + 0xfb9fffffU < 0x1fffff) &&
     (*(int *)((*(volatile u32 *)((u32)((u32)&scs_lemin1_06065CD4))) + 0x14) + 0xfa9fffffU < 0x1fffff)) {
    *(*(u32 *volatile *)0x0602A06C) = 0x10;
    return;
  }
  if ((*(int *)((*(volatile u32 *)((u32)((u32)&scs_lemin1_06065CD4))) + 0xc) + 0xf8dfffffU < 0x1fffff) &&
     (*(int *)((*(volatile u32 *)((u32)((u32)&scs_lemin1_06065CD4))) + 0x14) + 0xfa9fffffU < 0x1fffff)) {
    *(*(u32 *volatile *)0x0602A06C) = 0x11;
    return;
  }
  if ((*(int *)((*(volatile u32 *)((u32)((u32)&scs_lemin1_06065CD4))) + 0xc) + 0xfbbfffffU < 0x1fffff) &&
     (*(int *)((*(volatile u32 *)((u32)((u32)&scs_lemin1_06065CD4))) + 0x14) + 0xf89fffffU < 0x1fffff)) {
    *(*(u32 *volatile *)0x0602A06C) = 0x12;
    return;
  }
  if ((*(int *)((*(volatile u32 *)((u32)((u32)&scs_lemin1_06065CD4))) + 0xc) + 0xf8dfffffU < 0x1fffff) &&
     (*(int *)((*(volatile u32 *)((u32)((u32)&scs_lemin1_06065CD4))) + 0x14) + 0xf89fffffU < 0x1fffff)) {
    *(*(u32 *volatile *)0x0602A06C) = 0x13;
    return;
  }
  if ((*(int *)((*(volatile u32 *)((u32)((u32)&scs_lemin1_06065CD4))) + 0xc) + 0xfb7fffffU < 0x1fffff) &&
     (*(int *)((*(volatile u32 *)((u32)((u32)&scs_lemin1_06065CD4))) + 0x14) + 0xfcdfffffU < 0x1fffff)) {
    *(*(u32 *volatile *)0x0602A06C) = 0x14;
    return;
  }
  if ((*(int *)((*(volatile u32 *)((u32)((u32)&scs_lemin1_06065CD4))) + 0xc) + 0xf95fffffU < 0x1fffff) &&
     (*(int *)((*(volatile u32 *)((u32)((u32)&scs_lemin1_06065CD4))) + 0x14) + 0xfcdfffffU < 0x1fffff)) {
    *(*(u32 *volatile *)0x0602A06C) = 0x15;
    return;
  }
  return;
}

/* X1LEMIN1 0x060602D0: PAIR with X1LEMIN3.BIN */
LIBSYM(X1LEMIN1, 0x060604BC) extern u8 scs_lemin1_060604BC[];
LIBSYM(X1LEMIN1, 0x060651C8) extern u8 scs_lemin1_060651C8[];
LIBSYM(X1LEMIN1, 0x060651CA) extern u8 scs_lemin1_060651CA[];
LIBSYM(X1LEMIN1, 0x060651CC) extern u8 scs_lemin1_060651CC[];
LIBSYM(X1LEMIN1, 0x060651CE) extern u8 scs_lemin1_060651CE[];
LIBSYM(X1LEMIN1, 0x060651D0) extern u8 scs_lemin1_060651D0[];
LIBSYM(X1LEMIN1, 0x060651D2) extern u8 scs_lemin1_060651D2[];
LIBSYM(X1LEMIN1, 0x060651D3) extern u8 scs_lemin1_060651D3[];
LIBSYM(X1LEMIN1, 0x060651D6) extern u8 scs_lemin1_060651D6[];
LIBSYM(X1LEMIN1, 0x060651D7) extern u8 scs_lemin1_060651D7[];
LIBSYM(X1LEMIN1, 0x060651D8) extern u8 scs_lemin1_060651D8[];
LIBSYM(X1LEMIN1, 0x060651DA) extern u8 scs_lemin1_060651DA[];
LIBSYM(X1LEMIN1, 0x060651DB) extern u8 scs_lemin1_060651DB[];
LIBSYM(X1LEMIN1, 0x060651DC) extern u8 scs_lemin1_060651DC[];
LIBSYM(X1LEMIN1, 0x060651DD) extern u8 scs_lemin1_060651DD[];
LIB(X1LEMIN1, 0x060602D0) void sc_lemin1_060602D0(gh_undefined1 param_1)
{
  short sVar1;
  int iVar2;
  int iVar3;
  gh_undefined1 *puVar4;
  char cVar5;
  char *pcVar6;
  gh_undefined4 uVar7;
  int iVar8;
  
  iVar2 = 0;
  puVar4 = (gh_undefined1 *)((u32)((u32)&scs_lemin1_060651D0));
  do {
    *puVar4 = 0;
    iVar2 = iVar2 + 1;
    puVar4 = puVar4 + 1;
  } while (iVar2 < 0x10);
  switch(param_1) {
  case 1:
    (*(volatile u8 *)((u32)((u32)&scs_lemin1_060651DC))) = 1;
    uVar7 = 1;
    break;
  case 2:
  case 3:
  case 4:
  case 5:
    (*(volatile u8 *)((u32)((u32)&scs_lemin1_060651D8))) = 1;
    uVar7 = 5;
    break;
  case 6:
    (*(volatile u8 *)((u32)((u32)&scs_lemin1_060651D0))) = 1;
    (*(volatile u8 *)((u32)((u32)&scs_lemin1_060651D0 + 0x1))) = 1;
    uVar7 = 6;
    break;
  case 7:
    (*(volatile u8 *)((u32)((u32)&scs_lemin1_060651D3 + 0x1))) = 1;
    (*(volatile u8 *)((u32)((u32)&scs_lemin1_060651D3 + 0x2))) = 1;
    uVar7 = 7;
    break;
  case 8:
    (*(volatile u8 *)((u32)((u32)&scs_lemin1_060651DD))) = 1;
    uVar7 = 8;
    break;
  case 9:
    (*(volatile u8 *)((u32)((u32)&scs_lemin1_060651D6))) = 1;
    uVar7 = 9;
    break;
  case 10:
    (*(volatile u8 *)((u32)((u32)&scs_lemin1_060651D7))) = 1;
    uVar7 = 10;
    break;
  case 0xb:
    (*(volatile u8 *)((u32)((u32)&scs_lemin1_060651D2))) = 1;
    uVar7 = 0xb;
    break;
  case 0xc:
    (*(volatile u8 *)((u32)((u32)&scs_lemin1_060651D3))) = 1;
    uVar7 = 0xc;
    break;
  case 0xd:
    (*(volatile u8 *)((u32)((u32)&scs_lemin1_060651DA))) = 1;
    uVar7 = 0xd;
    break;
  case 0xe:
    (*(volatile u8 *)((u32)((u32)&scs_lemin1_060651DB))) = 1;
    uVar7 = 0xe;
    break;
  default:
    goto switchD_060602fc_default;
  }
  ((s32 (*)())((u32)&scs_lemin1_060604BC))(uVar7);
switchD_060602fc_default:
  (*(volatile u16 *)((u32)((u32)&scs_lemin1_060651CC))) = 4;
  (*(volatile u16 *)((u32)((u32)&scs_lemin1_060651C8))) = 4;
  (*(volatile u16 *)((u32)((u32)&scs_lemin1_060651CE))) = -1;
  (*(volatile u16 *)((u32)((u32)&scs_lemin1_060651CA))) = -1;
  iVar2 = 0;
  do {
    iVar8 = 0;
    do {
      iVar3 = iVar2 * 4 + iVar8;
      pcVar6 = (char *)(iVar3 + ((u32)((u32)&scs_lemin1_060651D0)));
      if (*pcVar6 == '\0') {
        cVar5 = -4;
      }
      else {
        if (iVar8 < (*(volatile u16 *)((u32)((u32)&scs_lemin1_060651C8)))) {
          (*(volatile u16 *)((u32)((u32)&scs_lemin1_060651C8))) = (short)iVar8;
        }
        if ((short)(*(volatile u16 *)((u32)((u32)&scs_lemin1_060651CA))) < iVar8) {
          (*(volatile u16 *)((u32)((u32)&scs_lemin1_060651CA))) = (short)iVar8;
        }
        if (iVar2 < (*(volatile u16 *)((u32)((u32)&scs_lemin1_060651CC)))) {
          (*(volatile u16 *)((u32)((u32)&scs_lemin1_060651CC))) = (short)iVar2;
        }
        if ((short)(*(volatile u16 *)((u32)((u32)&scs_lemin1_060651CE))) < iVar2) {
          (*(volatile u16 *)((u32)((u32)&scs_lemin1_060651CE))) = (short)iVar2;
        }
        cVar5 = (char)iVar3 * '\x04' + -0x40;
      }
      iVar8 = iVar8 + 1;
      *pcVar6 = cVar5;
    } while (iVar8 < 4);
    iVar2 = iVar2 + 1;
  } while (iVar2 < 4);
  if ((*(volatile u16 *)((u32)((u32)&scs_lemin1_060651C8))) == 4) {
    (*(volatile u16 *)((u32)((u32)&scs_lemin1_060651CC))) = 0;
    (*(volatile u16 *)((u32)((u32)&scs_lemin1_060651C8))) = 0;
    (*(volatile u16 *)((u32)((u32)&scs_lemin1_060651CE))) = 0x800;
    (*(volatile u16 *)((u32)((u32)&scs_lemin1_060651CA))) = 0x800;
  }
  else {
    (*(volatile u16 *)((u32)((u32)&scs_lemin1_060651C8))) = (*(volatile u16 *)((u32)((u32)&scs_lemin1_060651C8))) * 0x200;
    (*(volatile u16 *)((u32)((u32)&scs_lemin1_060651CA))) = ((*(volatile u16 *)((u32)((u32)&scs_lemin1_060651CA))) + 1) * 0x200;
    sVar1 = 3 - (*(volatile u16 *)((u32)((u32)&scs_lemin1_060651CE)));
    (*(volatile u16 *)((u32)((u32)&scs_lemin1_060651CE))) = (4 - (*(volatile u16 *)((u32)((u32)&scs_lemin1_060651CC)))) * 0x200;
    (*(volatile u16 *)((u32)((u32)&scs_lemin1_060651CC))) = sVar1 * 0x200;
    ((s32 (*)())FN1ST(0x0600CE84))(((u32)((u32)&scs_lemin1_060651D0)));
  }
  return;
}

/* X1LEMIN1 0x060635F0: PAIR with X1LEMIN3.BIN */
LIBSYM(X1LEMIN1, 0x06065268) extern u8 scs_lemin1_06065268[];
LIB(X1LEMIN1, 0x060635F0) void sc_lemin1_060635F0(void)
{
  gh_uint uVar1;
  gh_uint uVar2;
  gh_uint color;  /* r2: set on the first row (the only one, iVar5 < 1) and kept across columns */
  gh_uint uVar3;
  gh_uint uVar4;
  int iVar5;
  gh_undefined2 *puVar6;
  gh_undefined2 *puVar7;
  
  iVar5 = 0;
  puVar7 = (gh_undefined2 *)((u32)((u32)&scs_lemin1_06065268));
  do {
    uVar4 = 0;
    puVar6 = puVar7;
    do {
      if (iVar5 == 0) {
        uVar1 = uVar4;
        if ((int)uVar4 < 0) {
          uVar1 = uVar4 + 7;
        }
        uVar1 = ((int)uVar1 >> 3) + 0xc;
        if (0x1f < (int)uVar1) {
          uVar1 = 0x1f;
        }
        uVar2 = uVar4;
        if ((int)uVar4 < 0) {
          uVar2 = uVar4 + 7;
        }
        uVar2 = ((int)uVar2 >> 3) + 0x10;
        if (0x1f < (int)uVar2) {
          uVar2 = 0x1f;
        }
        uVar3 = uVar4;
        if ((int)uVar4 < 0) {
          uVar3 = uVar4 + 7;
        }
        uVar3 = ((int)uVar3 >> 3) + (uVar4 & 1) + 0xf;
        if (0x1f < (int)uVar3) {
          uVar3 = 0x1f;
        }
        color = (uVar1 & 0x1f) << 10 | (uVar3 & 0x1f) << 5 | uVar2 & 0x1f | 0x8000;
      }
      *puVar6 = (short)color;
      uVar4 = uVar4 + 1;
      puVar6 = puVar6 + 1;
    } while ((int)uVar4 < 0x80);
    iVar5 = iVar5 + 1;
    puVar7 = puVar7 + 0x80;
  } while (iVar5 < 1);
  return;
}

/* X1LEMIN1 0x060637B4: PAIR with X1LEMIN3.BIN */
LIBSYM(X1LEMIN1, 0x06063690) extern u8 scs_lemin1_06063690[];
LIBSYM(X1LEMIN1, 0x06065128) extern u8 scs_lemin1_06065128[];
LIBSYM(X1LEMIN1, 0x06065150) extern u8 scs_lemin1_06065150[];
LIBSYM(X1LEMIN1, 0x06065BA8) extern u8 scs_lemin1_06065BA8[];
LIB(X1LEMIN1, 0x060637B4) void sc_lemin1_060637B4(void)
{
  int iVar1;
  gh_uint uVar2;
  
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)((u32)((u32)&scs_lemin1_06065150 + 0x30))) = s1st_vdp1_slot_alloc(iVar1,0x20,0x20,1,0,0x10);
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)((u32)((u32)&scs_lemin1_06065150 + 0x6C))) = s1st_vdp1_slot_alloc(iVar1,0x20,0x10,1,0,0x10);
  ((s32 (*)())FN1ST(0x06015174))(0x11,((u32)((u32)&scs_lemin1_06065128)),((u32)((u32)&scs_lemin1_06063690)),1);
  ((s32 (*)())FN1ST(0x060152A0))(0x22,((u32)((u32)&scs_lemin1_06065150)),0);
  ((s32 (*)())FN1ST(0x060152A0))(0x22,((u32)((u32)&scs_lemin1_06065150 + 0x3C)),0);
  sc_lemin1_060635F0();
  (*(volatile u32 *)((u32)((u32)&scs_lemin1_06065BA8 + 0x4))) = (*(volatile u32 *)((u32)((u32)&scs_lemin1_06065150 + 0x30)));
  (*(volatile u32 *)((u32)((u32)&scs_lemin1_06065BA8))) = ((s32 (*)())FN1ST(0x06013BEC))(0x6d);
  (*(volatile u32 *)((u32)((u32)&scs_lemin1_06065BA8 + 0x8))) = ((s32 (*)())FN1ST(0x06013BEC))(0x41);
  (*(volatile u32 *)((u32)((u32)&scs_lemin1_06065BA8 + 0xC))) = 0x400;
  (*(volatile u32 *)((u32)((u32)&scs_lemin1_06065BA8 + 0x10))) = 3;
  (*(volatile u32 *)((u32)((u32)&scs_lemin1_06065BA8 + 0x14))) = 1;
  (*(volatile u32 *)((u32)((u32)&scs_lemin1_06065BA8 + 0x1C))) = (*(volatile u32 *)((u32)((u32)&scs_lemin1_06065150 + 0x6C)));
  (*(volatile u32 *)((u32)((u32)&scs_lemin1_06065BA8 + 0x18))) = ((s32 (*)())FN1ST(0x06013BEC))(0x74);
  (*(volatile u32 *)((u32)((u32)&scs_lemin1_06065BA8 + 0x20))) = ((s32 (*)())FN1ST(0x06013BEC))(0x75);
  (*(volatile u32 *)((u32)((u32)&scs_lemin1_06065BA8 + 0x20))) = (*(volatile u32 *)((u32)((u32)&scs_lemin1_06065BA8 + 0x20))) + 0x200;
  (*(volatile u32 *)((u32)((u32)&scs_lemin1_06065BA8 + 0x24))) = 0x240;
  (*(volatile u32 *)((u32)((u32)&scs_lemin1_06065BA8 + 0x28))) = 3;
  (*(volatile u32 *)((u32)((u32)&scs_lemin1_06065BA8 + 0x2C))) = 1;
  uVar2 = 0;
  iVar1 = 0;
  do {
    ((s32 (*)())FN1ST(0x060152A0))(0x33,iVar1 + ((u32)((u32)&scs_lemin1_06065BA8)),0);
    uVar2 = uVar2 + 1;
    iVar1 = iVar1 + 0x18;
  } while (uVar2 < 2);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: X1MAYA ---- */
extern void sc_maya_0605E078(void);
extern void sc_maya_0605E138(void);
extern void sc_maya_0605F74C(void);
extern void sc_maya_0605F88C(int param_1);
extern void sc_maya_0605F8CC(int param_1);
extern void sc_maya_06060150(void);
extern int sc_maya_060607F0(short *param_1,int param_2);
/* X1MAYA 0x0605E078: PAIR with X1MAYA2.BIN */
LIBSYM(X1MAYA, 0x0606110C) extern u8 scs_maya_0606110C[];
LIBSYM(X1MAYA, 0x06061184) extern u8 scs_maya_06061184[];
LIBSYM(X1MAYA, 0x06064B98) extern u8 scs_maya_06064B98[];
LIB(X1MAYA, 0x0605E078) void sc_maya_0605E078(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(2);
  *(gh_word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  ((s32 (*)())((u32)&scs_maya_0606110C))(0x6d,((u32)((u32)&scs_maya_06064B98)));
  ((s32 (*)())((u32)&scs_maya_06061184))(0x6d);
  x022_wait(10);
  x022_actor_set_speed(7,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x900000,0x700000);
  x022_wait(10);
  *(gh_undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
  x002_cutscene_end();
  return;
}

/* X1MAYA 0x0605E138: PAIR with X1MAYA2.BIN */
LIBSYM(X1MAYA, 0x0606110C) extern u8 scs_maya_0606110C[];
LIBSYM(X1MAYA, 0x06061184) extern u8 scs_maya_06061184[];
LIBSYM(X1MAYA, 0x06064B98) extern u8 scs_maya_06064B98[];
LIB(X1MAYA, 0x0605E138) void sc_maya_0605E138(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(3);
  *(gh_word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
  ((s32 (*)())((u32)&scs_maya_0606110C))(0x6e,((u32)((u32)&scs_maya_06064B98)));
  ((s32 (*)())((u32)&scs_maya_06061184))(0x6e);
  x022_wait(10);
  x022_actor_set_speed(7,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x1d00000,0x1d00000);
  x022_wait(10);
  *(gh_undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 3;
  x002_cutscene_end();
  return;
}

/* X1MAYA 0x0605F74C: PAIR with X1MAYA2.BIN */
LIB(X1MAYA, 0x0605F74C) void sc_maya_0605F74C(void)
{
  short sVar1;
  
  sVar1 = 0;
  do {
    s1st_sound_cmd(0x21d);
    x022_wait(10);
    sVar1 = sVar1 + 1;
  } while (sVar1 < 3);
  return;
}

/* X1MAYA 0x0605F88C: PAIR with X1MAYA2.BIN */
LIBSYM(X1MAYA, 0x060637EC) extern u8 scs_maya_060637EC[];
LIB(X1MAYA, 0x0605F88C) void sc_maya_0605F88C(int param_1)
{
  int iVar1;
  gh_undefined2 uVar2;
  
  iVar1 = ((s32 (*)())FN1ST(0x060057E0))((int)(*(volatile u16 *)((u32)((u32)&scs_maya_060637EC))));
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0x3f;
  }
  uVar2 = (gh_undefined2)iVar1;
  ((s32 (*)())0x06020E00)();
  *(gh_undefined2 *)(param_1 + 8) = uVar2;
  (*(volatile u16 *)((u32)((u32)&scs_maya_060637EC))) = (*(volatile u16 *)((u32)((u32)&scs_maya_060637EC))) + 0x2d8;
  return;
}

/* X1MAYA 0x0605F8CC: PAIR with X1MAYA2.BIN */
LIBSYM(X1MAYA, 0x06063800) extern u8 scs_maya_06063800[];
LIBSYM(X1MAYA, 0x06063802) extern u8 scs_maya_06063802[];
LIB(X1MAYA, 0x0605F8CC) void sc_maya_0605F8CC(int param_1)
{
  int iVar1;
  
  iVar1 = ((s32 (*)())FN1ST(0x060057E0))((int)(*(volatile u16 *)((u32)((u32)&scs_maya_06063800))));
  *(int *)(param_1 + 0xc) = iVar1 * 0x20;
  iVar1 = ((s32 (*)())FN1ST(0x06005804))((int)(*(volatile u16 *)((u32)((u32)&scs_maya_06063800))));
  *(int *)(param_1 + 0x14) = iVar1 * 0x20;
  iVar1 = ((s32 (*)())FN1ST(0x060057E0))((int)(*(volatile u16 *)((u32)((u32)&scs_maya_06063802))));
  *(int *)(param_1 + 0x10) = iVar1 * 0x20;
  (*(volatile u16 *)((u32)((u32)&scs_maya_06063800))) = (*(volatile u16 *)((u32)((u32)&scs_maya_06063800))) + 0xb6;
  (*(volatile u16 *)((u32)((u32)&scs_maya_06063802))) = (*(volatile u16 *)((u32)((u32)&scs_maya_06063802))) + 0x5b;
  return;
}

/* X1MAYA 0x06060150: PAIR with X1MAYA2.BIN */
LIBSYM(X1MAYA, 0x06063FDC) extern u8 scs_maya_06063FDC[];
LIBSYM(X1MAYA, 0x06063FDE) extern u8 scs_maya_06063FDE[];
LIBSYM(X1MAYA, 0x06063FE0) extern u8 scs_maya_06063FE0[];
LIBSYM(X1MAYA, 0x06065A70) extern u8 scs_maya_06065A70[];
LIBSYM(X1MAYA, 0x06066380) extern u8 scs_maya_06066380[];
LIBSYM(X1MAYA, 0x060663B0) extern u8 scs_maya_060663B0[];
LIB(X1MAYA, 0x06060150) void sc_maya_06060150(void)
{
  int a0;
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 0;
  ((s32 (*)())0x06043E5C)();
  iVar2 = 0;
  ((s32 (*)())0x06015620)();
  ((s32 (*)())0x0601568A)(0);
  s1st_slLookAt(0x6023ae0,0x6023ad0,(int)(*(volatile u16 *)0x06023A1C));
  ((s32 (*)())FN1ST(0x0600A274))(((u32)((u32)&scs_maya_06066380)));
  iVar1 = 0;
  do {
    ((s32 (*)())0x06015620)();
    s1st_slTranslate(*(int *)(iVar1 + ((u32)((u32)&scs_maya_06065A70))),-*(int *)(&(*(volatile u8 *)((u32)((u32)&scs_maya_06065A70 + 0x4))) + iVar1),
                     *(int *)(&(*(volatile u8 *)((u32)((u32)&scs_maya_06065A70 + 0x8))) + iVar1));
    ((s32 (*)())FN1ST(0x06009B54))((int)*(short *)(&(*(volatile u8 *)((u32)((u32)&scs_maya_06065A70 + 0x1C))) + iVar1));
    iVar3 = iVar3 + 1;
    ((s32 (*)())0x06009ADC)((int)*(short *)(&(*(volatile u8 *)((u32)((u32)&scs_maya_06065A70 + 0x1A))) + iVar1));
    ((s32 (*)())0x06009A64)((int)*(short *)(&(*(volatile u8 *)((u32)((u32)&scs_maya_06065A70 + 0x18))) + iVar1));
    s1st_slScale(0x10000,0x10000,0x10000);
    s1st_slTranslate(-*(int *)(iVar1 + ((u32)((u32)&scs_maya_06065A70))),*(int *)(&(*(volatile u8 *)((u32)((u32)&scs_maya_06065A70 + 0x4))) + iVar1),
                     -*(int *)(&(*(volatile u8 *)((u32)((u32)&scs_maya_06065A70 + 0x8))) + iVar1));
    s1st_slTranslate(*(int *)(&(*(volatile u8 *)((u32)((u32)&scs_maya_06065A70 + 0xC))) + iVar1),*(int *)(&(*(volatile u8 *)((u32)((u32)&scs_maya_06065A70 + 0x10))) + iVar1),
                     *(int *)(&(*(volatile u8 *)((u32)((u32)&scs_maya_06065A70 + 0x14))) + iVar1));
    a0 = iVar2 + ((u32)((u32)&scs_maya_060663B0));
    iVar2 = iVar2 + 0x30;
    ((s32 (*)())FN1ST(0x0600A274))(a0);
    ((s32 (*)())0x06015650)();
    iVar1 = iVar1 + 0x20;
  } while (iVar3 < 9);
  ((s32 (*)())0x06015650)();
  (*(volatile u16 *)((u32)((u32)&scs_maya_06063FDC))) = (*(volatile u16 *)((u32)((u32)&scs_maya_06063FDC))) + 0x2d8;
  (*(volatile u16 *)((u32)((u32)&scs_maya_06063FDE))) = (*(volatile u16 *)((u32)((u32)&scs_maya_06063FDE))) + 0x2d8;
  (*(volatile u16 *)((u32)((u32)&scs_maya_06063FE0))) = (*(volatile u16 *)((u32)((u32)&scs_maya_06063FE0))) + 0x1b4;
  return;
}

/* X1MAYA 0x060607F0: PAIR with X1MAYA2.BIN */
LIBSYM(X1MAYA, 0x06060C78) extern u8 scs_maya_06060C78[];
LIBSYM(X1MAYA, 0x06060CE0) extern s32 scs_maya_06060CE0();   /* a function, named so (not the name above + an offset) so that relinking moves it (9 Nov 2026) */
LIBSYM(X1MAYA, 0x06060D60) extern s32 scs_maya_06060D60();   /* a function, named so (not the name above + an offset) so that relinking moves it (9 Nov 2026) */
LIBSYM(X1MAYA, 0x06066380) extern u8 scs_maya_06066380[];
LIBSYM(X1MAYA, 0x060663B0) extern u8 scs_maya_060663B0[];
LIBSYM(X1MAYA, 0x060663E0) extern u8 scs_maya_060663E0[];
LIBSYM(X1MAYA, 0x06066410) extern u8 scs_maya_06066410[];
LIBSYM(X1MAYA, 0x06066440) extern u8 scs_maya_06066440[];
LIBSYM(X1MAYA, 0x06066470) extern u8 scs_maya_06066470[];
LIBSYM(X1MAYA, 0x060664A0) extern u8 scs_maya_060664A0[];
LIBSYM(X1MAYA, 0x060664D0) extern u8 scs_maya_060664D0[];
LIBSYM(X1MAYA, 0x06066500) extern u8 scs_maya_06066500[];
LIBSYM(X1MAYA, 0x06066530) extern u8 scs_maya_06066530[];
LIBSYM(X1MAYA, 0x060665B0) extern u8 scs_maya_060665B0[];
LIB(X1MAYA, 0x060607F0) int sc_maya_060607F0(short *param_1,int param_2)
{
  u32 pipe_frame[18];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  int *piVar3;
  gh_dword a0;
  int iVar4;
  
  iVar1 = s1st_slAtan((*(volatile u32 *)0x06023AE8) - (*(volatile u32 *)0x06023AD8),(*(volatile u32 *)0x06023AE0) - (*(volatile u32 *)0x06023AD0));
  if (*param_1 == -1) {
    iVar2 = -1;
  }
  else {
    iVar2 = (int)*param_1;
    iVar4 = param_2;
    do {
      if (iVar2 != -3) {
        if (*(char *)((int)param_1 + 3) == '\x01') {
          piVar3 = *(int **)(iVar4 + 0x34);
          (*(int *)((u8 *)pipe_frame + 0x0)) = *piVar3;
          (*(int *)((u8 *)pipe_frame + 0x4)) = piVar3[1];
          (*(int *)((u8 *)pipe_frame + 0x8)) = piVar3[2];
          (*(gh_undefined2 *)((u8 *)pipe_frame + 0x18)) = *(gh_undefined2 *)(piVar3 + 3);
          (*(short *)((u8 *)pipe_frame + 0x1A)) = *(short *)((int)piVar3 + 0xe);
          (*(gh_undefined2 *)((u8 *)pipe_frame + 0x1C)) = *(gh_undefined2 *)(piVar3 + 4);
          (*(int *)((u8 *)pipe_frame + 0xC)) = piVar3[5];
          (*(int *)((u8 *)pipe_frame + 0x10)) = piVar3[6];
          (*(int *)((u8 *)pipe_frame + 0x14)) = piVar3[7];
        }
        else {
          iVar2 = *(int *)(iVar4 + 0x34);
          (*(int *)((u8 *)pipe_frame + 0x0)) = *(int *)(iVar2 + 0xc);
          (*(int *)((u8 *)pipe_frame + 0x4)) = *(int *)(iVar2 + 0x10);
          (*(int *)((u8 *)pipe_frame + 0x8)) = *(int *)(iVar2 + 0x14);
          (*(gh_undefined2 *)((u8 *)pipe_frame + 0x18)) = *(gh_undefined2 *)(iVar2 + 6);
          (*(short *)((u8 *)pipe_frame + 0x1A)) = *(short *)(iVar2 + 8);
          (*(gh_undefined2 *)((u8 *)pipe_frame + 0x1C)) = *(gh_undefined2 *)(iVar2 + 10);
          (*(int *)((u8 *)pipe_frame + 0xC)) = *(int *)(iVar2 + 0x1c);
          (*(int *)((u8 *)pipe_frame + 0x10)) = *(int *)(iVar2 + 0x20);
          (*(int *)((u8 *)pipe_frame + 0x14)) = *(int *)(iVar2 + 0x24);
        }
        ((s32 (*)())0x06015620)();
        if (*(char *)(iVar4 + 2) == -1) {
          if ((*(int *)((u8 *)pipe_frame + 0x0)) < (int)0x4000000) {
LAB_06060a84:
            a0 = ((u32)((u32)&scs_maya_06066380));
          }
          else if (((*(int *)((u8 *)pipe_frame + 0x0)) + 0xfbc00000U < 0xa00001) && ((*(int *)((u8 *)pipe_frame + 0x8)) + 0xfdc00000U < 0x1600001)) {
            a0 = ((u32)((u32)&scs_maya_060663B0));
          }
          else if (((*(int *)((u8 *)pipe_frame + 0x0)) + 0xfaa00000U < 0x1800001) && ((*(int *)((u8 *)pipe_frame + 0x8)) - 0x400000U < 0x800001)) {
            a0 = ((u32)((u32)&scs_maya_06066530));
          }
          else if (((*(int *)((u8 *)pipe_frame + 0x0)) + 0xfbc00000U < 0x800001) && ((*(int *)((u8 *)pipe_frame + 0x8)) - 0xa00000U < 0xc00001)) {
            a0 = ((u32)((u32)&scs_maya_060663E0));
          }
          else if (((*(int *)((u8 *)pipe_frame + 0x0)) + 0xfb600000U < 0xc00001) && ((*(int *)((u8 *)pipe_frame + 0x8)) + 0xfe600000U < 0x800001)) {
            a0 = ((u32)((u32)&scs_maya_06066410));
          }
          else if (((*(int *)((u8 *)pipe_frame + 0x0)) + 0xfa800000U < 0xc00001) && ((*(int *)((u8 *)pipe_frame + 0x8)) + 0xfce00000U < 0x800001)) {
            a0 = ((u32)((u32)&scs_maya_06066440));
          }
          else if (((*(int *)((u8 *)pipe_frame + 0x0)) + 0xf9a00000U < 0xc00001) && ((*(int *)((u8 *)pipe_frame + 0x8)) + 0xfce00000U < 0x800001)) {
            a0 = ((u32)((u32)&scs_maya_06066470));
          }
          else if (((*(int *)((u8 *)pipe_frame + 0x0)) + 0xf8e00000U < 0x800001) && ((*(int *)((u8 *)pipe_frame + 0x8)) + 0xfd800000U < 0x1200001)) {
            a0 = ((u32)((u32)&scs_maya_060664A0));
          }
          else if (((*(int *)((u8 *)pipe_frame + 0x0)) + 0xf9000000U < 0x800001) && ((*(int *)((u8 *)pipe_frame + 0x8)) - 0x1000000U < 0xe00001)) {
            a0 = ((u32)((u32)&scs_maya_060664D0));
          }
          else {
            if ((0x800000 < (*(int *)((u8 *)pipe_frame + 0x0)) + 0xf8e00000U) || (0xc00000 < (*(int *)((u8 *)pipe_frame + 0x8)) - 0x400000U))
            goto LAB_06060a84;
            a0 = ((u32)((u32)&scs_maya_06066500));
          }
          ((s32 (*)())FN1ST(0x0600CC60))(a0);
          ((s32 (*)())0x06015620)();
          ((s32 (*)())FN1ST(0x0600FAE8))();
          ((s32 (*)())FN1ST(0x0600A274))(((u32)((u32)&scs_maya_060665B0)));
          ((s32 (*)())0x06015650)();
        }
        else {
          ((s32 (*)())FN1ST(0x0600CC60))(param_2 + *(char *)(iVar4 + 2) * 0x38 + 4);
        }
        if (*(char *)(iVar4 + 3) != '\0') {
          (*(short *)((u8 *)pipe_frame + 0x1A)) = (*(short *)((u8 *)pipe_frame + 0x1A)) + (short)iVar1;
        }
        ((s32 (*)())((u32)&scs_maya_06060C78))(&(*(int *)((u8 *)pipe_frame + 0x0)),&(*(gh_undefined2 *)((u8 *)pipe_frame + 0x18)),&(*(int *)((u8 *)pipe_frame + 0xC)));
        ((s32 (*)())FN1ST(0x0600A274))(iVar4 + 4);
        ((s32 (*)())0x06015650)();
      }
      param_1 = param_1 + 4;
      iVar2 = (int)*param_1;
      iVar4 = iVar4 + 0x38;
    } while (iVar2 != -1);
  }
  return iVar2;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: X1MAYAIN ---- */
extern void sc_mayain_0605E3CC(void);
extern void sc_mayain_0605E450(void);
extern void sc_mayain_0605E4D4(void);
extern void sc_mayain_0605E7C4(void);
/* X1MAYAIN 0x0605E3CC: PAIR with X1SONCHO.BIN */
LIBSYM(X1MAYAIN, 0x0605F6AC) extern u8 scs_mayain_0605F6AC[];
LIBSYM(X1MAYAIN, 0x0605F744) extern u8 scs_mayain_0605F744[];
LIBSYM(X1MAYAIN, 0x0605F7BC) extern u8 scs_mayain_0605F7BC[];
LIBSYM(X1MAYAIN, 0x06062ABC) extern u8 scs_mayain_06062ABC[];
LIB(X1MAYAIN, 0x0605E3CC) void sc_mayain_0605E3CC(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x201);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    ((s32 (*)())((u32)&scs_mayain_0605F744))(0x9c,((u32)((u32)&scs_mayain_06062ABC)));
    ((s32 (*)())((u32)&scs_mayain_0605F7BC))(0x9c);
    iVar1 = ((s32 (*)())((u32)&scs_mayain_0605F6AC))(0x9c);
    *(gh_undefined1 *)(iVar1 + 0x5c) = 0;
    x002_flag_set(0x201);
    x002_cutscene_end();
  }
  return;
}

/* X1MAYAIN 0x0605E450: PAIR with X1SONCHO.BIN */
LIBSYM(X1MAYAIN, 0x0605F6AC) extern u8 scs_mayain_0605F6AC[];
LIBSYM(X1MAYAIN, 0x0605F744) extern u8 scs_mayain_0605F744[];
LIBSYM(X1MAYAIN, 0x0605F7BC) extern u8 scs_mayain_0605F7BC[];
LIBSYM(X1MAYAIN, 0x06062ABC) extern u8 scs_mayain_06062ABC[];
LIB(X1MAYAIN, 0x0605E450) void sc_mayain_0605E450(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x202);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    ((s32 (*)())((u32)&scs_mayain_0605F744))(0x9d,((u32)((u32)&scs_mayain_06062ABC)));
    ((s32 (*)())((u32)&scs_mayain_0605F7BC))(0x9d);
    iVar1 = ((s32 (*)())((u32)&scs_mayain_0605F6AC))(0x9d);
    *(gh_undefined1 *)(iVar1 + 0x5c) = 0;
    x002_flag_set(0x202);
    x002_cutscene_end();
  }
  return;
}

/* X1MAYAIN 0x0605E4D4: PAIR with X1SONCHO.BIN */
LIBSYM(X1MAYAIN, 0x0605F6AC) extern u8 scs_mayain_0605F6AC[];
LIBSYM(X1MAYAIN, 0x0605F744) extern u8 scs_mayain_0605F744[];
LIBSYM(X1MAYAIN, 0x0605F7BC) extern u8 scs_mayain_0605F7BC[];
LIBSYM(X1MAYAIN, 0x06062ABC) extern u8 scs_mayain_06062ABC[];
LIB(X1MAYAIN, 0x0605E4D4) void sc_mayain_0605E4D4(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x203);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    ((s32 (*)())((u32)&scs_mayain_0605F744))(0x9e,((u32)((u32)&scs_mayain_06062ABC)));
    ((s32 (*)())((u32)&scs_mayain_0605F7BC))(0x9e);
    iVar1 = ((s32 (*)())((u32)&scs_mayain_0605F6AC))(0x9e);
    *(gh_undefined1 *)(iVar1 + 0x5c) = 0;
    x002_flag_set(0x203);
    x002_cutscene_end();
  }
  return;
}

/* X1MAYAIN 0x0605E7C4: PAIR with X1SONCHO.BIN */
LIBSYM(X1MAYAIN, 0x06062D8C) extern u8 scs_mayain_06062D8C[];
LIBSYM(X1MAYAIN, 0x06062D8E) extern u8 scs_mayain_06062D8E[];
LIBSYM(X1MAYAIN, 0x06062D90) extern u8 scs_mayain_06062D90[];
LIBSYM(X1MAYAIN, 0x06062D92) extern u8 scs_mayain_06062D92[];
LIBSYM(X1MAYAIN, 0x06062D94) extern u8 scs_mayain_06062D94[];
LIBSYM(X1MAYAIN, 0x06062D98) extern u8 scs_mayain_06062D98[];
LIBSYM(X1MAYAIN, 0x06062D9C) extern u8 scs_mayain_06062D9C[];
LIBSYM(X1MAYAIN, 0x06062D9D) extern u8 scs_mayain_06062D9D[];
LIBSYM(X1MAYAIN, 0x06062DA0) extern u8 scs_mayain_06062DA0[];
LIBSYM(X1MAYAIN, 0x06062DA1) extern u8 scs_mayain_06062DA1[];
LIB(X1MAYAIN, 0x0605E7C4) void sc_mayain_0605E7C4(void)
{
  short sVar1;
  gh_undefined1 *puVar2;
  char cVar3;
  char *pcVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  iVar5 = 0;
  puVar2 = (gh_undefined1 *)((u32)((u32)&scs_mayain_06062D94));
  do {
    *puVar2 = 0;
    iVar5 = iVar5 + 1;
    puVar2 = puVar2 + 1;
  } while (iVar5 < 0x10);
  switch(*(gh_undefined2 *)((*(volatile u32 *)0x0602A054) + 0x12)) {
  case 1:
  case 2:
    puVar2 = (gh_undefined1 *)((u32)((u32)&scs_mayain_06062D94));
    break;
  case 3:
    puVar2 = (gh_undefined1 *)((u32)((u32)&scs_mayain_06062D98));
    break;
  case 4:
  case 9:
  case 0xf:
  case 0x10:
    (*(volatile u8 *)((u32)((u32)&scs_mayain_06062D94 + 0x1))) = 1;
    (*(volatile u8 *)((u32)((u32)&scs_mayain_06062D98 + 0x1))) = 1;
    goto LAB_0605e860;
  case 5:
    puVar2 = (gh_undefined1 *)((u32)((u32)&scs_mayain_06062DA0));
    break;
  case 6:
    puVar2 = (gh_undefined1 *)((u32)((u32)&scs_mayain_06062D9C));
    break;
  case 7:
    puVar2 = (gh_undefined1 *)((u32)((u32)&scs_mayain_06062D9D));
    break;
  case 8:
    puVar2 = (gh_undefined1 *)((u32)((u32)&scs_mayain_06062DA1));
    break;
  default:
    iVar5 = 0;
    puVar2 = (gh_undefined1 *)((u32)((u32)&scs_mayain_06062D94));
    do {
      *puVar2 = 1;
      iVar5 = iVar5 + 1;
      puVar2 = puVar2 + 1;
    } while (iVar5 < 0x10);
    goto LAB_0605e860;
  }
  *puVar2 = 1;
LAB_0605e860:
  (*(volatile u16 *)((u32)((u32)&scs_mayain_06062D90))) = 4;
  (*(volatile u16 *)((u32)((u32)&scs_mayain_06062D8C))) = 4;
  (*(volatile u16 *)((u32)((u32)&scs_mayain_06062D92))) = -1;
  (*(volatile u16 *)((u32)((u32)&scs_mayain_06062D8E))) = -1;
  iVar5 = 0;
  do {
    iVar7 = 0;
    do {
      iVar6 = iVar5 * 4 + iVar7;
      pcVar4 = (char *)(iVar6 + ((u32)((u32)&scs_mayain_06062D94)));
      if (*pcVar4 == '\0') {
        cVar3 = -4;
      }
      else {
        if (iVar7 < (*(volatile u16 *)((u32)((u32)&scs_mayain_06062D8C)))) {
          (*(volatile u16 *)((u32)((u32)&scs_mayain_06062D8C))) = (short)iVar7;
        }
        if ((short)(*(volatile u16 *)((u32)((u32)&scs_mayain_06062D8E))) < iVar7) {
          (*(volatile u16 *)((u32)((u32)&scs_mayain_06062D8E))) = (short)iVar7;
        }
        if (iVar5 < (*(volatile u16 *)((u32)((u32)&scs_mayain_06062D90)))) {
          (*(volatile u16 *)((u32)((u32)&scs_mayain_06062D90))) = (short)iVar5;
        }
        if ((short)(*(volatile u16 *)((u32)((u32)&scs_mayain_06062D92))) < iVar5) {
          (*(volatile u16 *)((u32)((u32)&scs_mayain_06062D92))) = (short)iVar5;
        }
        cVar3 = (char)iVar6 * '\x04' + -0x40;
      }
      iVar7 = iVar7 + 1;
      *pcVar4 = cVar3;
    } while (iVar7 < 4);
    iVar5 = iVar5 + 1;
  } while (iVar5 < 4);
  if ((*(volatile u16 *)((u32)((u32)&scs_mayain_06062D8C))) == 4) {
    (*(volatile u16 *)((u32)((u32)&scs_mayain_06062D90))) = 0;
    (*(volatile u16 *)((u32)((u32)&scs_mayain_06062D8C))) = 0;
    (*(volatile u16 *)((u32)((u32)&scs_mayain_06062D92))) = 0x800;
    (*(volatile u16 *)((u32)((u32)&scs_mayain_06062D8E))) = 0x800;
  }
  else {
    (*(volatile u16 *)((u32)((u32)&scs_mayain_06062D8C))) = (*(volatile u16 *)((u32)((u32)&scs_mayain_06062D8C))) * 0x200;
    (*(volatile u16 *)((u32)((u32)&scs_mayain_06062D8E))) = ((*(volatile u16 *)((u32)((u32)&scs_mayain_06062D8E))) + 1) * 0x200;
    sVar1 = 3 - (*(volatile u16 *)((u32)((u32)&scs_mayain_06062D92)));
    (*(volatile u16 *)((u32)((u32)&scs_mayain_06062D92))) = (4 - (*(volatile u16 *)((u32)((u32)&scs_mayain_06062D90)))) * 0x200;
    (*(volatile u16 *)((u32)((u32)&scs_mayain_06062D90))) = sVar1 * 0x200;
    ((s32 (*)())FN1ST(0x0600CE84))(((u32)((u32)&scs_mayain_06062D94)));
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: X1DREAM ---- */
extern gh_undefined4 sc_dream_0605E4A8(void);
extern void sc_dream_060604D8(int param_1);
extern void sc_dream_0606052C(void);
extern void sc_dream_06060828(void);
extern void sc_dma_job_done(void);
/* X1DREAM 0x0605E4A8: PAIR with X1EPILOG.BIN */
LIBSYM(X1DREAM, 0x06061D7C) extern u8 scs_dream_06061D7C[];
LIBSYM(X1DREAM, 0x06061D80) extern u8 scs_dream_06061D80[];
LIBSYM(X1DREAM, 0x06061D84) extern u8 scs_dream_06061D84[];
LIB(X1DREAM, 0x0605E4A8) gh_undefined4 sc_dream_0605E4A8(void)
{
  gh_undefined4 pipe_r0;
  
  ((s32 (*)())0x0600A234)(0,0);
  ((s32 (*)())0x06015676)();
  s1st_slTranslate((*(volatile u32 *)((u32)((u32)&scs_dream_06061D84))),(*(volatile u32 *)((u32)((u32)&scs_dream_06061D80))),(*(volatile u32 *)((u32)((u32)&scs_dream_06061D7C))));
  ((s32 (*)())0x06009A64)(-0x28);
  ((s32 (*)())FN1ST(0x06009D28))();
  ((s32 (*)())FN1ST(0x06009D50))();
  pipe_r0 = ((s32 (*)())s1st_15650)();
  return pipe_r0;
}

/* X1DREAM 0x060604D8: PAIR with X1LEMON.BIN */
LIBSYM(X1DREAM, 0x06061D88) extern u8 scs_dream_06061D88[];
LIB(X1DREAM, 0x060604D8) void sc_dream_060604D8(int param_1)
{
  int iVar1;
  int iVar2;
  gh_uint uVar3;
  gh_ushort *puVar4;
  int iVar5;
  
  iVar1 = x002_get_unit_record(param_1);
  uVar3 = 0;
  puVar4 = (gh_ushort *)((u32)((u32)&scs_dream_06061D88));
  do {
    iVar5 = 0;
    iVar2 = iVar1;
    do {
      if ((*(gh_ushort *)(iVar2 + 0x30) & 0x1ff) == *puVar4) {
        *(gh_ushort *)(iVar2 + 0x30) = 0x56;
      }
      iVar5 = iVar5 + 1;
      iVar2 = iVar2 + 2;
    } while (iVar5 < 4);
    uVar3 = uVar3 + 1;
    puVar4 = puVar4 + 1;
  } while (uVar3 < 6);
  return;
}

/* X1DREAM 0x0606052C: PAIR with X1LEMON.BIN */
LIBSYM(X1DREAM, 0x06061D94) extern u8 scs_dream_06061D94[];
LIB(X1DREAM, 0x0606052C) void sc_dream_0606052C(void)
{
  gh_undefined1 uVar1;
  gh_undefined1 *puVar2;
  gh_uint uVar3;
  
  uVar3 = 0;
  puVar2 = (gh_undefined1 *)((u32)((u32)&scs_dream_06061D94));
  do {
    uVar1 = *puVar2;
    puVar2 = puVar2 + 1;
    sc_dream_060604D8(uVar1);
    uVar3 = uVar3 + 1;
  } while (uVar3 < 0x25);
  return;
}

/* X1DREAM 0x06060828: PAIR with X1LEMON.BIN */
LIB(X1DREAM, 0x06060828) void sc_dream_06060828(void)
{
  int iVar1;
  gh_dword dVar2;
  
  dVar2 = *(gh_dword *)((*(volatile u32 *)0x0602A054) + 0xc);
  iVar1 = x002_flag_test(0x160);
  if (iVar1 != 0) {
    dVar2 = dVar2 + 100000;
  }
  iVar1 = x002_flag_test(0x161);
  if (iVar1 != 0) {
    dVar2 = dVar2 + 100000;
  }
  iVar1 = x002_flag_test(0x162);
  if (iVar1 != 0) {
    dVar2 = dVar2 + 300000;
  }
  iVar1 = x002_flag_test(0x16f);
  if (iVar1 != 0) {
    dVar2 = dVar2 + 200000;
  }
  if ((int)999999 < (int)dVar2) {
    dVar2 = 999999;
  }
  *(gh_dword *)((*(volatile u32 *)0x0602A054) + 0xc) = dVar2;
  sc_dream_0606052C();
  return;
}

/* X1DREAM 0x060608AC: LIB, 3 files */
LIB(X1DREAM, 0x060608AC) void sc_dma_job_done(void)
{
  (*(volatile u32 *)0x060224CC) = 0;
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: X1BTL92 ---- */
extern void sc_btl92_0605E554(int *param_1,gh_undefined4 *param_2,short param_3,int param_4);
extern int * sc_btl92_06061C74(void);
extern int * sc_btl92_06061CA8(void);
/* X1BTL92 0x0605E554: PAIR with X1BTLAHL.BIN */
LIB(X1BTL92, 0x0605E554) void sc_btl92_0605E554(int *param_1,gh_undefined4 *param_2,short param_3,int param_4)
{
  gh_undefined *puVar1;
  gh_undefined *puVar2;
  int iVar3;
  gh_undefined4 uVar4;
  gh_undefined4 *puVar5;
  int iVar6;
  
  puVar1 = ((u32)0x06070150);
  iVar6 = 0;
  puVar5 = param_2;
  if (0 < param_4) {
    do {
      (*(gh_code *)((u32)0x0607015C))(*puVar5,((s32)0x00060000),((s32)0x00030000));
      iVar3 = (*(gh_code *)puVar1)(7);
      if (iVar3 != 0) {
        (*(gh_code *)((u32)0x060701A4))
                  (*puVar5,*(gh_undefined4 *)(iVar3 + 0xc),*(gh_undefined4 *)(iVar3 + 0x14));
      }
      iVar3 = (*(gh_code *)puVar1)(*puVar5);
      *(gh_byte *)(iVar3 + 0x62) = *(gh_byte *)(iVar3 + 0x62) & 0xfe;
      (*(gh_code *)((u32)0x0607018C))(*puVar5,*param_1 << 0x10,param_1[1] << 0x10);
      iVar6 = iVar6 + 1;
      param_1 = param_1 + 2;
      puVar5 = puVar5 + 1;
    } while (iVar6 < param_4);
  }
  puVar2 = ((u32)0x060701B0);
  puVar1 = ((u32)0x06070210);
  iVar6 = 0;
  puVar5 = param_2;
  if (0 < param_4) {
    do {
      (*(gh_code *)((u32)0x06070198))(*puVar5);
      (*(gh_code *)puVar1)(*puVar5,(int)param_3);
      iVar3 = (*(gh_code *)((u32)0x06070150))(*puVar5);
      *(gh_byte *)(iVar3 + 0x62) = *(gh_byte *)(iVar3 + 0x62) | 1;
      (*(gh_code *)puVar2)(*puVar5,1);
      iVar6 = iVar6 + 1;
      puVar5 = puVar5 + 1;
    } while (iVar6 < param_4);
  }
  puVar1 = ((u32)0x06070210);
  iVar6 = 0;
  if (0 < param_4) {
    do {
      uVar4 = *param_2;
      param_2 = param_2 + 1;
      (*(gh_code *)puVar1)(uVar4,(int)param_3);
      iVar6 = iVar6 + 1;
    } while (iVar6 < param_4);
  }
  return;
}

/* X1BTL92 0x06061C74: PAIR with X1BTLAHL.BIN */
LIBSYM(X1BTL92, 0x060646F4) extern u8 scs_btl92_060646F4[];
LIBSYM(X1BTL92, 0x06066300) extern u8 scs_btl92_06066300[];
LIB(X1BTL92, 0x06061C74) int * sc_btl92_06061C74(void)
{
  gh_undefined *puVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  int iVar5;
  
  iVar2 = ((s32)((u32)((u32)&scs_btl92_06066300)));
  puVar1 = ((u32)((u32)((u32)&scs_btl92_060646F4)));
  iVar5 = 0;
  do {
    iVar3 = *(int *)puVar1;
    *(gh_uint *)puVar1 = iVar3 + 1U & 0x2f;
    piVar4 = (int *)(iVar3 * 0x2c + iVar2);
    iVar5 = iVar5 + 1;
    if (*piVar4 == 0) {
      return piVar4;
    }
  } while (iVar5 < 0x30);
  return piVar4;
}

/* X1BTL92 0x06061CA8: PAIR with X1BTLAHL.BIN */
LIBSYM(X1BTL92, 0x060646F8) extern u8 scs_btl92_060646F8[];
LIBSYM(X1BTL92, 0x06066B50) extern u8 scs_btl92_06066B50[];
LIB(X1BTL92, 0x06061CA8) int * sc_btl92_06061CA8(void)
{
  gh_undefined *puVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  int iVar5;
  
  iVar2 = ((s32)((u32)((u32)&scs_btl92_06066B50)));
  puVar1 = ((u32)((u32)((u32)&scs_btl92_060646F8)));
  iVar5 = 0;
  do {
    iVar3 = *(int *)puVar1;
    piVar4 = (int *)(iVar3 * 0x10 + iVar2);
    *(gh_uint *)puVar1 = iVar3 + 1U & 0x2f;
    iVar5 = iVar5 + 1;
    if (*piVar4 == 0) {
      return piVar4;
    }
  } while (iVar5 < 0x30);
  return piVar4;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: X1GUILD ---- */
extern void sc_guild_0605E958(int param_1);
/* X1GUILD 0x0605E958: PAIR with X1RYUTA.BIN */
LIBSYM(X1GUILD, 0x060621C4) extern u8 scs_guild_060621C4[];
LIBSYM(X1GUILD, 0x060621C6) extern u8 scs_guild_060621C6[];
LIB(X1GUILD, 0x0605E958) void sc_guild_0605E958(int param_1)
{
  if ((*(volatile u16 *)((u32)((u32)&scs_guild_060621C6))) < (short)0xa0) {
    (*(volatile u16 *)((u32)((u32)&scs_guild_060621C4))) = (*(volatile u16 *)((u32)((u32)&scs_guild_060621C4))) + 2;
  }
  else {
    (*(volatile u16 *)((u32)((u32)&scs_guild_060621C4))) = (*(volatile u16 *)((u32)((u32)&scs_guild_060621C4))) + -2;
  }
  (*(volatile u16 *)((u32)((u32)&scs_guild_060621C6))) = (*(volatile u16 *)((u32)((u32)&scs_guild_060621C6))) + 1;
  if ((short)0x13f < (*(volatile u16 *)((u32)((u32)&scs_guild_060621C6)))) {
    (*(volatile u16 *)((u32)((u32)&scs_guild_060621C6))) = 0;
    (*(volatile u16 *)((u32)((u32)&scs_guild_060621C4))) = 0;
  }
  *(short *)(param_1 + 8) = *(short *)(param_1 + 8) - (*(volatile u16 *)((u32)((u32)&scs_guild_060621C4)));
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: X1HIGASI ---- */
extern gh_dword * sc_higasi_0605F7C8(void);
/* X1HIGASI 0x0605F7C8: PAIR with X1NISI.BIN */
LIBSYM(X1HIGASI, 0x0605FAB4) extern u8 scs_higasi_0605FAB4[];
LIBSYM(X1HIGASI, 0x060604AC) extern u8 scs_higasi_060604AC[];
LIBSYM(X1HIGASI, 0x0606052C) extern u8 scs_higasi_0606052C[];
LIBSYM(X1HIGASI, 0x06061110) extern u8 scs_higasi_06061110[];
LIBSYM(X1HIGASI, 0x060639A0) extern u8 scs_higasi_060639A0[];
LIB(X1HIGASI, 0x0605F7C8) gh_dword * sc_higasi_0605F7C8(void)
{
  gh_dword *pdVar1;
  
  (*(char *volatile *)((u32)((u32)&scs_higasi_060639A0 + 0x8))) = (char *)*(*(u32 *volatile *)0x00290000);
  if ((((int)*(*(char *volatile *)((u32)((u32)&scs_higasi_060639A0 + 0x8))) & 2U) == 0) || (((int)*(*(char *volatile *)((u32)((u32)&scs_higasi_060639A0 + 0x8))) & 0x80U) != 0)) {
    (*(volatile u32 *)((u32)((u32)&scs_higasi_060639A0 + 0x4))) = 0x29210c;
    (*(volatile u16 *)((u32)((u32)&scs_higasi_060639A0 + 0x0))) = (*(volatile u16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)((u32)((u32)&scs_higasi_060639A0 + 0x4))) = 0x60a000c;
    (*(volatile u16 *)((u32)((u32)&scs_higasi_060639A0 + 0x0))) = (*(volatile u16 *)0x060A0008);
  }
  ((s32 (*)())((u32)&scs_higasi_060604AC))();
  ((s32 (*)())((u32)&scs_higasi_0606052C))(((u32)((u32)&scs_higasi_060629D4 + 0xC)));
  ((s32 (*)())((u32)&scs_higasi_0605FAB4))(0x937,0x80000);
  ((s32 (*)())0x06043D24)(((u32)((u32)&scs_higasi_060629D4 + 0x20)));
  ((s32 (*)())((u32)&scs_higasi_06061110))();
  ((s32 (*)())FN1ST(0x0600CD5C))(0);
  ((s32 (*)())FN1ST(0x06009D0C))(5,3);
  ((s32 (*)())FN1ST(0x0600DEC0))(0x10);
  pdVar1 = (gh_dword *)((s32 (*)())0x06043E5C)();
  *(gh_undefined2 *)(pdVar1 + 3) = 0xffd8;
  pdVar1[2] = 0x2000000;
  pdVar1[1] = 0xff900000;
  *pdVar1 = 0xff5c0000;
  return pdVar1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: X1BTL303 ---- */
extern s32 sc_btl303_0605FEE0(u8 *p);
extern s32 sc_btl303_0605FF04(void);
extern s32 sc_btl303_0605FFA4(void);
extern void sc_btl303_06060154(void);
extern void sc_btl303_060603B0(void);
extern void sc_btl303_0606048C(void);
/* X1BTL303 0x0605FEE0: PAIR with X1IWAOKA.BIN */
LIB(X1BTL303, 0x0605FEE0) s32 sc_btl303_0605FEE0(u8 *p)
{
  s32 a;

  a = s1st_slAtan(*(s32 *)(p + 48), *(s32 *)(p + 40));
  *(s16 *)(p + 8) = a + 0xC000;
  return a;
}

/* X1BTL303 0x0605FF04: PAIR with X1IWAOKA.BIN */
LIBSYM(X1BTL303, 0x060626D8) extern u8 scs_btl303_060626D8[];
LIB(X1BTL303, 0x0605FF04) s32 sc_btl303_0605FF04(void)
{
  s32 a, b, c, d, e, f;
  s32 *p;

  p = (s32 *)((u32)((u32)&scs_btl303_060626D8));
  a = s1st_rand16();
  b = s1st_rand16();
  p[26] = 0x02EE0000 - (a + b) * 0xA0;
  c = s1st_rand16();
  d = s1st_rand16();
  p[27] = 0xFF800000 - ((c + d) << 4);
  e = s1st_rand16();
  f = s1st_rand16();
  p[28] = 0x045A0000 - (e + f) * 0xA0;
  return 0;
}

/* X1BTL303 0x0605FFA4: PAIR with X1IWAOKA.BIN */
LIBSYM(X1BTL303, 0x0606275C) extern u8 scs_btl303_0606275C[];
LIB(X1BTL303, 0x0605FFA4) s32 sc_btl303_0605FFA4(void)
{
  s32 a, b, c, d, e, f;
  s32 *p;

  p = (s32 *)((u32)((u32)&scs_btl303_0606275C));
  a = s1st_rand16();
  b = s1st_rand16();
  p[26] = 0x04420000 - (a + b) * 0xA0;
  c = s1st_rand16();
  d = s1st_rand16();
  p[27] = 0xFF600000 - ((c + d) << 4);
  e = s1st_rand16();
  f = s1st_rand16();
  p[28] = 0x06180000 - (e + f) * 0xA0;
  return 0;
}

/* X1BTL303 0x06060154: PAIR with X1IWAOKA.BIN */
LIBSYM(X1BTL303, 0x06062BA8) extern u8 scs_btl303_06062BA8[];
LIBSYM(X1BTL303, 0x06062BAC) extern u8 scs_btl303_06062BAC[];
LIBSYM(X1BTL303, 0x06062BB0) extern u8 scs_btl303_06062BB0[];
LIB(X1BTL303, 0x06060154) void sc_btl303_06060154(void)
{
  ((s32 (*)())0x06015676)();
  s1st_slTranslate(*(volatile s32 *)((u32)((u32)&scs_btl303_06062BB0)), *(volatile s32 *)((u32)((u32)&scs_btl303_06062BAC)), *(volatile s32 *)((u32)((u32)&scs_btl303_06062BA8)));
  ((s32 (*)())0x06009A64)(-40);
  ((s32 (*)())FN1ST(0x06009D28))();
  ((s32 (*)())FN1ST(0x06009D50))();
  ((s32 (*)())0x06015650)();
}

/* X1BTL303 0x060603B0: PAIR with X1IWAOKA.BIN */
LIBSYM(X1BTL303, 0x060602B0) extern u8 scs_btl303_060602B0[];
LIB(X1BTL303, 0x060603B0) void sc_btl303_060603B0(void)
{
  s32 pos[3];
  s32 scale[3];
  s16 ang[3];
  s32 v[3];
  s16 *e;
  u8 *o;
  s32 i;

  if (x002_flag_test(0x111) == 1) {
    ((s32 (*)())0x06043D84)();
  }
  scale[0] = 0x10000;
  scale[1] = 0x10000;
  scale[2] = 0x10000;
  ang[0] = 0;
  ang[1] = 0;
  ang[2] = 0;
  e = (s16 *)0x0604AD00;
  o = (u8 *)0x0604AF80;
  for (i = 0; i < 64; i++, e += 5, o += 20) {
    if (e[0] < 0) continue;
    if (e[1] > 0x600) continue;
    pos[0] = e[1] << 16;
    pos[1] = e[2] << 16;
    pos[2] = e[3] << 16;
    v[0] = pos[0];
    v[1] = pos[1];
    v[2] = pos[2];
    pos[1] = 0;
    if (((s32 (*)())FN1ST(0x0600C91C))(v, 0xB40000) < 0) continue;
    ((s32 (*)())((u32)((u32)&scs_btl303_060602B0)))(o, pos, scale, ang);
  }
}

/* X1BTL303 0x0606048C: PAIR with X1IWAOKA.BIN */
LIBSYM(X1BTL303, 0x060602B0) extern u8 scs_btl303_060602B0[];
LIBSYM(X1BTL303, 0x06062BB4) extern u8 scs_btl303_06062BB4[];
LIB(X1BTL303, 0x0606048C) void sc_btl303_0606048C(void)
{
  s32 pos[3];
  s32 scale[3];
  s16 ang[3];
  s16 *a;
  u8 *b;
  u8 *o;
  u8 *q;
  s32 j;
  s32 f8;
  s32 r;

  f8 = *(u8 *)(*(u32 *)((u32)((u32)&sc_map_header)) + 1) & 8;
  if (((s32 (*)())0x06043DA8)() != 0) {
    *(u8 *)((u32)((u32)&scs_btl303_06062BB4)) = 1;
  }
  ((s32 (*)())0x06043E8C)();
  scale[0] = 0x10000;
  scale[1] = 0x10000;
  scale[2] = 0x10000;
  ang[0] = 0;
  ang[1] = 0;
  ang[2] = 0;
  o = (u8 *)0x002BEEE0;
  b = (u8 *)0x002BE7D8;
  a = (s16 *)0x002BFA98;
  for (j = 0; j < 150; j++, o += 20, b += 12, a += 4) {
    if (a[0] < 0) continue;
    if (a[1] > 0x600) continue;
    pos[0] = a[1] << 16;
    pos[1] = a[2] << 16;
    pos[2] = a[3] << 16;
    if (*(u8 *)((u32)((u32)&scs_btl303_06062BB4)) != 0) {
      q = (u8 *)((s32 (*)())0x06043D90)(a[1] / 32, a[3] / 32);
      if (q == 0) continue;
      *(s16 *)(b + 8) = *(s16 *)(q + 8);
      *(s16 *)(b + 4) = *(s16 *)(q + 4);
      *(s16 *)(b + 10) = *(s16 *)(q + 10);
      if (*(u16 *)(q + 2) == 0xFF) {
        if (*(u16 *)(q + 6) == 0x7FFF) {
          b[1] = 127;
        } else if (f8 != 0) {
          b[1] = 66;
          *(s16 *)(b + 6) = 0xBDEF;
        }
      } else {
        b[1] = 70;
        *(s16 *)(b + 2) = *(u16 *)(q + 2);
      }
    }
    r = ((s32 (*)())FN1ST(0x0600C91C))(pos, 0x500000);
    if (r < 0) continue;
    if (*(u16 *)(b + 2) == 0xFF) continue;
    ((s32 (*)())((u32)((u32)&scs_btl303_060602B0)))(o, pos, scale, ang);
  }
  if ((s8)*(u8 *)((u32)((u32)&scs_btl303_06062BB4)) > 0) {
    *(u8 *)((u32)((u32)&scs_btl303_06062BB4)) = *(u8 *)((u32)((u32)&scs_btl303_06062BB4)) - 1;
  }
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: X1MAYA ---- */
extern void sc_maya_0605F930(void);
extern void sc_maya_0605FA38(void);
/* X1MAYA 0x0605F930: PAIR with X1MAYA2.BIN */
LIBSYM(X1MAYA, 0x0605FB6C) extern u8 scs_maya_0605FB6C[];
LIBSYM(X1MAYA, 0x06061074) extern u8 scs_maya_06061074[];
LIBSYM(X1MAYA, 0x06061998) extern u8 scs_maya_06061998[];
LIBSYM(X1MAYA, 0x06063BE4) extern u8 scs_maya_06063BE4[];
LIBSYM(X1MAYA, 0x06063FCC) extern u8 scs_maya_06063FCC[];
LIBSYM(X1MAYA, 0x06065278) extern u8 scs_maya_06065278[];
LIBSYM(X1MAYA, 0x060658A8) extern u8 scs_maya_060658A8[];
LIBSYM(X1MAYA, 0x06065BB0) extern u8 scs_maya_06065BB0[];
LIB(X1MAYA, 0x0605F930) void sc_maya_0605F930(void)
{
  u8 *g;
  int iVar1;

  g = **(u8 ***)0x00290000;
  (*(u8 *volatile *)((u32)((u32)&scs_maya_06065BB0))) = g;
  if (((*g & 2) == 0) || ((*g & 0x80) != 0)) {
    (*(volatile u32 *)((u32)((u32)&scs_maya_060658A8))) = 0x29210c;
    (*(volatile u16 *)((u32)((u32)&scs_maya_06065278))) = (*(volatile u16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)((u32)((u32)&scs_maya_060658A8))) = 0x60a000c;
    (*(volatile u16 *)((u32)((u32)&scs_maya_06065278))) = (*(volatile u16 *)0x060A0008);
  }
  scs_maya_06060CE0();
  scs_maya_06060D60(((u32)((u32)&scs_maya_06063BE4)));
  ((s32 (*)())0x06043D24)(((u32)((u32)&scs_maya_06063FCC)));
  ((s32 (*)())((u32)&scs_maya_0605FB6C))((int)(char)*(gh_undefined2 *)(*(int *)((*(u8 *volatile *)((u32)((u32)&scs_maya_06065BB0))) + 0xc) + 0xc));
  ((s32 (*)())((u32)&scs_maya_06061998))();
  sc_maya_0605FA38();
  iVar1 = ((s32 (*)())((u32)&scs_maya_06061074))(0xe9);
  *(gh_undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = ((s32 (*)())((u32)&scs_maya_06061074))(0x11b);
  *(gh_undefined1 *)(iVar1 + 0x5c) = 0;
  return;
}

/* X1MAYA 0x0605FA38: PAIR with X1MAYA2.BIN */
LIBSYM(X1MAYA, ((u32)((u32)&scs_maya_06065A70))) extern u8 scs_maya_06065A70[];
LIB(X1MAYA, 0x0605FA38) void sc_maya_0605FA38(void)
{
  u32 *p;
  int iVar2;

  iVar2 = 0;
  p = (u32 *)((u32)&scs_maya_06065A70);
  do {
    p[3] = 0xfc000000;
    p[4] = 0;
    p[5] = 0;
    *(u16 *)((u32)p + 0x18) = 0;
    *(u16 *)((u32)p + 0x1a) = 0;
    *(u16 *)((u32)p + 0x1c) = 0;
    iVar2 = iVar2 + 1;
    p = p + 8;
  } while (iVar2 < 10);
  p = (u32 *)((u32)&scs_maya_06065A70);
  p[0] = 0x4a20000;
  p[1] = 0;
  p[2] = 0x2f20000;
  p[8] = 0x4800000;
  p[9] = 0;
  p[10] = 0xf00000;
  p[16] = 0x5100000;
  p[17] = 0;
  p[18] = 0x1e00000;
  p[24] = 0x5d00000;
  p[25] = 0;
  p[26] = 0x3600000;
  p[32] = 0x6b00000;
  p[33] = 0;
  p[34] = 0x3600000;
  p[40] = 0x7600000;
  p[41] = 0;
  p[42] = 0x3000000;
  p[48] = 0x7400000;
  p[49] = 0;
  p[50] = 0x1900000;
  p[56] = 0x4e00000;
  p[57] = 0;
  p[58] = 0x900000;
  p[64] = 0x6200000;
  p[65] = 0;
  p[66] = 0x800000;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: X1MAYA ---- */
extern void sc_maya_0605FDA8(void);
/* X1MAYA 0x0605FDA8: PAIR with X1MAYA2.BIN */
LIBSYM(X1MAYA, 0x0605FD40) extern u8 scs_maya_0605FD40[];
LIB(X1MAYA, 0x0605FDA8) void sc_maya_0605FDA8(void)
{
  u32 pipe_frame[24];   /* the stack locals at Ghidra's offsets */
  gh_ushort uVar1;
  int iVar2;
  char *pcVar3;
  short sVar4;
  gh_dword a0;
  int iVar5;
  int *piVar6;
  gh_ushort *puVar7;
  
  ((s32 (*)())(&sc_maya_06060150))();
  (*(int *)((u8 *)pipe_frame + 0x20)) = *(short *)((*(volatile u32 *)((u32)((u32)&scs_maya_06065BB0))) + 0x10) * 0x20000;
  iVar2 = s1st_slAtan((*(volatile u32 *)0x06023AE8) - (*(volatile u32 *)0x06023AD8),(*(volatile u32 *)0x06023AE0) - (*(volatile u32 *)0x06023AD0));
  (*(int *)((u8 *)pipe_frame + 0x1C)) = (int)(short)iVar2;
  iVar2 = 0;
  pcVar3 = ((char *)((u8 *)pipe_frame + 0x14));
  sVar4 = 0;
  do {
    *pcVar3 = (gh_ushort)((sVar4 - (short)(*(int *)((u8 *)pipe_frame + 0x1C))) + 0x4cccU) < 0x9999;
    sVar4 = sVar4 + 0x2000;
    iVar2 = iVar2 + 1;
    pcVar3 = pcVar3 + 1;
  } while (iVar2 < 8);
  ((s32 (*)())0x06015620)();
  ((s32 (*)())0x06009ADC)((int)*(short *)((*(volatile u32 *)((u32)((u32)&scs_maya_06065BB0))) + 0x30));
  piVar6 = (*(volatile u32 *)((u32)((u32)&scs_maya_060658A8)));
  if ((*(volatile u32 *)((u32)((u32)&scs_maya_060658A8))) < 0x6000000) {
    piVar6 = (int *)((gh_uint)(*(volatile u32 *)((u32)((u32)&scs_maya_060658A8))) | 0x20000000);
  }
  (*(int *)((u8 *)pipe_frame + 0x24)) = (*(volatile u16 *)((u32)((u32)&scs_maya_06066530 + 0x70))) * -0x10000;
  (*(int *)((u8 *)pipe_frame + 0x28)) = (*(volatile u16 *)((u32)((u32)&scs_maya_060665B0 + 0x34))) * -0x10000;
  (*(int *)((u8 *)pipe_frame + 0x2C)) = (*(volatile u16 *)((u32)((u32)&scs_maya_06066530 + 0x78))) * -0x10000;
  (*(int *)((u8 *)pipe_frame + 0x30)) = (*(volatile u16 *)((u32)((u32)&scs_maya_06066530 + 0x7A))) * -0x10000;
  iVar2 = (int)(*(volatile u16 *)((u32)((u32)&scs_maya_06065278)));
  if (iVar2 != 0) {
    puVar7 = (gh_ushort *)((int)piVar6 + 0x3a);
    do {
      iVar5 = (int)*(short *)(piVar6 + 8);
      uVar1 = *(gh_ushort *)(piVar6 + 9);
      (*(int *)((u8 *)pipe_frame + 0x0)) = iVar5 << 0x10;
      (*(int *)((u8 *)pipe_frame + 0x4)) = (int)*(short *)((int)piVar6 + 0x22) << 0x10;
      (*(int *)((u8 *)pipe_frame + 0x8)) = (gh_uint)uVar1 << 0x10;
      if ((0 < *piVar6) &&
         (((*(volatile u8 *)((u32)((u32)&scs_maya_060665B0 + 0x38))) != '\x01' ||
          (((((*(int *)((u8 *)pipe_frame + 0x0)) <= (*(int *)((u8 *)pipe_frame + 0x24)) && ((*(int *)((u8 *)pipe_frame + 0x8)) <= (*(int *)((u8 *)pipe_frame + 0x28)))) && ((*(int *)((u8 *)pipe_frame + 0x2C)) <= (*(int *)((u8 *)pipe_frame + 0x0)))) &&
           ((*(int *)((u8 *)pipe_frame + 0x30)) <= (*(int *)((u8 *)pipe_frame + 0x8)))))))) {
        (*(gh_undefined2 *)((u8 *)pipe_frame + 0xC)) = *(gh_undefined2 *)((int)piVar6 + 0x26);
        (*(short *)((u8 *)pipe_frame + 0xE)) = *(short *)(piVar6 + 10);
        (*(gh_undefined2 *)((u8 *)pipe_frame + 0x10)) = *(gh_undefined2 *)((int)piVar6 + 0x2a);
        if (iVar5 < -0x3ff) {
          if (((iVar5 + 0x4e0U & 0xffff) < 0xa1) && ((gh_ushort)(uVar1 + 0x3a0) < 0x161)) {
            a0 = ((u32)((u32)&scs_maya_060663B0));
          }
          else if (((iVar5 + 0x6e0U & 0xffff) < 0x181) && ((gh_ushort)(uVar1 + 0xc0) < 0x81)) {
            a0 = ((u32)((u32)&scs_maya_06066530));
          }
          else if (((iVar5 + 0x4c0U & 0xffff) < 0x81) && ((gh_ushort)(uVar1 + 0x160) < 0xc1)) {
            a0 = ((u32)((u32)&scs_maya_060663E0));
          }
          else if (((iVar5 + 0x560U & 0xffff) < 0xc1) && ((gh_ushort)(uVar1 + 0x220) < 0x81)) {
            a0 = ((u32)((u32)&scs_maya_06066410));
          }
          else if (((iVar5 + 0x640U & 0xffff) < 0xc1) && ((gh_ushort)(uVar1 + 0x3a0) < 0x81)) {
            a0 = ((u32)((u32)&scs_maya_06066440));
          }
          else if (((iVar5 + 0x720U & 0xffff) < 0xc1) && ((gh_ushort)(uVar1 + 0x3a0) < 0x81)) {
            a0 = ((u32)((u32)&scs_maya_06066470));
          }
          else if (((iVar5 + 0x7a0U & 0xffff) < 0x81) && ((gh_ushort)(uVar1 + 0x3a0) < 0x121)) {
            a0 = ((u32)((u32)&scs_maya_060664A0));
          }
          else if (((iVar5 + 0x780U & 0xffff) < 0x81) && ((gh_ushort)(uVar1 + 0x1e0) < 0xe1)) {
            a0 = ((u32)((u32)&scs_maya_060664D0));
          }
          else {
            if ((0x80 < (iVar5 + 0x7a0U & 0xffff)) || (0xc0 < (gh_ushort)(uVar1 + 0x100)))
            goto LAB_0606008a;
            a0 = ((u32)((u32)&scs_maya_06066500));
          }
        }
        else {
LAB_0606008a:
          a0 = ((u32)((u32)&scs_maya_06066380));
        }
        ((s32 (*)())FN1ST(0x0600CC60))(a0);
        ((s32 (*)())0x06009ADC)((int)*(short *)((*(volatile u32 *)((u32)((u32)&scs_maya_06065BB0))) + 0x30));
        iVar5 = ((s32 (*)())FN1ST(0x0600C91C))((int)&(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x20)));
        if (-1 < iVar5) {
          if ((*puVar7 & 8) != 0) {
            (*(short *)((u8 *)pipe_frame + 0xE)) = (*(short *)((u8 *)pipe_frame + 0xE)) + (short)(*(int *)((u8 *)pipe_frame + 0x1C));
          }
          (*(int *)((u8 *)pipe_frame + 0x34)) = iVar5;
          ((s32 (*)())((u32)&scs_maya_0605FD40))(&(*(int *)((u8 *)pipe_frame + 0x0)),piVar6 + 0xb,&(*(gh_undefined2 *)((u8 *)pipe_frame + 0xC)));
          iVar5 = (*(int *)((u8 *)pipe_frame + 0x34));
          iVar5 = iVar5 >> 23;
          if (7 < iVar5) {
            iVar5 = 7;
          }
          if ((((int)(short)*puVar7 & 0x10U) == 0) || (((char *)((u8 *)pipe_frame + 0x14))[(int)(short)*puVar7 & 7] != '\0')) {
            s1st_slPutPolygon(piVar6[iVar5]);
          }
        }
      }
      iVar2 = iVar2 + -1;
      puVar7 = puVar7 + 0x1e;
      piVar6 = piVar6 + 0xf;
    } while (iVar2 != 0);
  }
  ((s32 (*)())0x06015650)();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: X1BTL303 ---- */
extern void sc_btl303_06060074(void);
/* X1BTL303 0x06060074: PAIR with X1IWAOKA.BIN */
LIBSYM(X1BTL303, 0x0605F918) extern u8 scs_btl303_0605F918[];
LIBSYM(X1BTL303, 0x0605F998) extern u8 scs_btl303_0605F998[];
LIBSYM(X1BTL303, 0x060629B0) extern u8 scs_btl303_060629B0[];
LIBSYM(X1BTL303, 0x06062B7C) extern u8 scs_btl303_06062B7C[];
LIBSYM(X1BTL303, 0x06062B90) extern u8 scs_btl303_06062B90[];
LIB(X1BTL303, 0x06060074) void sc_btl303_06060074(void)
{
  s8 *hdr;
  s16 v;
  u32 *gs;
  s32 (*fn)();
  s32 (*last)();
  u32 arg;

  hdr = **(s8 ***)0x00290000;
  *(volatile u32 *)((u32)((u32)&sc_map_header)) = (u32)hdr;
  if (((*hdr & 2) == 0) || ((*hdr & 0x80) != 0)) {
    *(volatile u32 *)((u32)((u32)&sc_props_recs)) = 0x0029210C;
    v = *(s16 *)(0x0029210C - 4);
  } else {
    *(volatile u32 *)((u32)((u32)&sc_props_recs)) = 0x060A000C;
    v = *(s16 *)0x060A0008;
  }
  *(volatile s16 *)((u32)((u32)&sc_props_count)) = v;
  ((s32 (*)())((u32)&scs_btl303_0605F918))();
  gs = (u32 *)0x0602A054;
  if (*(u8 *)(*gs + 0x101) == 4) {
    last = ((s32 (*)())((u32)&scs_btl303_0605F998));
    arg = ((u32)((u32)&scs_btl303_06062B7C));
  } else {
    ((s32 (*)())((u32)&scs_btl303_0605F998))(((u32)((u32)&scs_btl303_060629B0)));
    ((s32 (*)())0x06043D24)(((u32)((u32)&scs_btl303_06062B90)));
    fn = (s32 (*)())FN1ST(0x0600DEC0);
    fn(0x10);
    s1st_task_add(((u32)(&sc_btl303_06060154)), 0x100);
    if (*(s16 *)(*gs + 0x18) == 0) {
      fn(1);
    }
    last = ((s32 (*)())(&sc_props_shade));
    arg = 0;
  }
  last(arg);
  __asm__ volatile("");
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: X1BTL306 ---- */
extern void sc_btl306_06060FF4(void);
extern void sc_btl306_060624F4(s32 unused, s32 t);
extern void sc_btl306_06062608(s32 unused, s32 t);
extern void sc_btl306_0606272C(void);
/* X1BTL306 0x06060FF4: PAIR with X1DORA.BIN */
LIBSYM(X1BTL306, 0x06060F8C) extern u8 scs_btl306_06060F8C[];
LIB(X1BTL306, 0x06060FF4) void sc_btl306_06060FF4(void)
{
  u32 pipe_frame[24];   /* the stack locals at the original's offsets */
  gh_ushort uVar1;
  int iVar2;
  char *pcVar3;
  short sVar4;
  int iVar5;
  int *piVar6;
  gh_ushort *puVar7;

  (*(int *)((u8 *)pipe_frame + 0x20)) = *(short *)((*(volatile u32 *)((u32)((u32)&sc_map_header))) + 0x10) * 0x20000;
  iVar2 = s1st_slAtan((*(volatile u32 *)0x06023AE8) - (*(volatile u32 *)0x06023AD8),(*(volatile u32 *)0x06023AE0) - (*(volatile u32 *)0x06023AD0));
  (*(int *)((u8 *)pipe_frame + 0x1C)) = (int)(short)iVar2;
  iVar2 = 0;
  pcVar3 = ((char *)((u8 *)pipe_frame + 0x14));
  sVar4 = 0;
  do {
    *pcVar3 = (gh_ushort)((sVar4 - (short)(*(int *)((u8 *)pipe_frame + 0x1C))) + 0x4cccU) < 0x9999;
    sVar4 = sVar4 + 0x2000;
    iVar2 = iVar2 + 1;
    pcVar3 = pcVar3 + 1;
  } while (iVar2 < 8);
  ((s32 (*)())0x06015620)();
  ((s32 (*)())0x0601568A)(0);
  s1st_slLookAt(0x6023ae0,0x6023ad0,(int)(*(volatile s16 *)0x06023A1C));
  ((s32 (*)())FN1ST(0x0600A274))(((u32)((u32)&sc_line_colours_124 + 0x8)));
  ((s32 (*)())0x06015650)();
  ((s32 (*)())0x06015620)();
  ((s32 (*)())0x06009ADC)((int)*(short *)((*(volatile u32 *)((u32)((u32)&sc_map_header))) + 0x30));
  piVar6 = (int *)(*(volatile u32 *)((u32)((u32)&sc_k03_props)));
  if ((*(volatile u32 *)((u32)((u32)&sc_k03_props))) < 0x6000000) {
    piVar6 = (int *)((gh_uint)(*(volatile u32 *)((u32)((u32)&sc_k03_props))) | 0x20000000);
  }
  iVar2 = (int)(*(volatile s16 *)((u32)((u32)&sc_k03_props_n)));
  if (iVar2 != 0) {
    puVar7 = (gh_ushort *)((int)piVar6 + 0x3a);
    do {
      uVar1 = *(gh_ushort *)(piVar6 + 9);
      (*(int *)((u8 *)pipe_frame + 0x0)) = (int)*(short *)(piVar6 + 8) << 0x10;
      (*(int *)((u8 *)pipe_frame + 0x4)) = (int)*(short *)((int)piVar6 + 0x22) << 0x10;
      (*(int *)((u8 *)pipe_frame + 0x8)) = (int)(short)uVar1 << 0x10;
      if (0 < *piVar6) {
        (*(gh_undefined2 *)((u8 *)pipe_frame + 0xC)) = *(gh_undefined2 *)((int)piVar6 + 0x26);
        (*(short *)((u8 *)pipe_frame + 0xE)) = *(short *)(piVar6 + 10);
        (*(gh_undefined2 *)((u8 *)pipe_frame + 0x10)) = *(gh_undefined2 *)((int)piVar6 + 0x2a);
        ((s32 (*)())FN1ST(0x0600CC60))(((u32)((u32)&sc_line_colours_124 + 0x8)));
        if (x002_flag_test(0x280) == 0) {
          ((s32 (*)())0x06016CE6)((*(int *)((u32)((u32)&sc_line_colours_to))) / 8);
        }
        else {
          ((s32 (*)())0x06016D00)();
        }
        ((s32 (*)())0x06009ADC)((int)*(short *)((*(volatile u32 *)((u32)((u32)&sc_map_header))) + 0x30));
        iVar5 = ((s32 (*)())FN1ST(0x0600C91C))((int)&(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x20)));
        if (-1 < iVar5) {
          if ((*puVar7 & 8) != 0) {
            (*(short *)((u8 *)pipe_frame + 0xE)) = (*(short *)((u8 *)pipe_frame + 0xE)) + (short)(*(int *)((u8 *)pipe_frame + 0x1C));
          }
          ((s32 (*)())((u32)&scs_btl306_06060F8C))(&(*(int *)((u8 *)pipe_frame + 0x0)),piVar6 + 0xb,&(*(gh_undefined2 *)((u8 *)pipe_frame + 0xC)));
          iVar5 = iVar5 >> 23;
          if (7 < iVar5) {
            iVar5 = 7;
          }
          if ((((int)(short)*puVar7 & 0x10U) == 0) || (((char *)((u8 *)pipe_frame + 0x14))[(int)(short)*puVar7 & 7] != '\0')) {
            s1st_slPutPolygon(piVar6[iVar5]);
          }
        }
      }
      iVar2 = iVar2 + -1;
      puVar7 = puVar7 + 0x1e;
      piVar6 = piVar6 + 0xf;
    } while (iVar2 != 0);
  }
  ((s32 (*)())0x06015650)();
  return;
}

/* X1BTL306 0x060624F4: PAIR with X1DORA.BIN */
LIBSYM(X1BTL306, 0x060655C4) extern u8 scs_btl306_060655C4[];
LIBSYM(X1BTL306, 0x06065888) extern u8 scs_btl306_06065888[];
LIBSYM(X1BTL306, 0x06066AC8) extern u8 scs_btl306_06066AC8[];
LIB(X1BTL306, 0x060624F4) void sc_btl306_060624F4(s32 unused, s32 t)
{
  u32 sr, a, b;
  s32 n;

  __asm__ volatile("stc sr,%0" : "=r"(sr));
  __asm__ volatile("ldc %0,sr" : : "r"(sr | 0xF0) : "memory");
  n = t / 2 % 48;
  a = *(u32 *)((u32)((u32)&scs_btl306_060655C4));
  b = *(u32 *)((u32)((u32)&scs_btl306_06065888));
  *(u32 *)((u32)((u32)&scs_btl306_06066AC8 + 0x48)) = a;
  *(u32 *)((u32)((u32)&scs_btl306_06066AC8 + 0x4C)) = b + n * 48;
  *(u32 *)((u32)((u32)&scs_btl306_06066AC8 + 0x50)) = b + n * 48;
  *(u32 *)((u32)((u32)&scs_btl306_06066AC8 + 0x54)) = (48 - n) * 24;
  *(u32 *)((u32)((u32)&scs_btl306_06066AC8 + 0x58)) = 0;
  *(u32 *)((u32)((u32)&scs_btl306_06066AC8 + 0x60)) = a + (47 - n) * 48;
  *(u32 *)((u32)((u32)&scs_btl306_06066AC8 + 0x64)) = b;
  *(u32 *)((u32)((u32)&scs_btl306_06066AC8 + 0x68)) = b;
  *(u32 *)((u32)((u32)&scs_btl306_06066AC8 + 0x6C)) = n * 24;
  *(u32 *)((u32)((u32)&scs_btl306_06066AC8 + 0x70)) = 0;
  *(u32 *)((u32)((u32)&scs_btl306_06066AC8 + 0x74)) = 0;
  *(u32 *)((u32)((u32)&scs_btl306_06066AC8 + 0x78)) = ((u32 (*)(s32))FN1ST(0x06013BEC))(18);
  *(u32 *)((u32)((u32)&scs_btl306_06066AC8 + 0x7C)) = *(u32 *)((u32)((u32)&scs_btl306_06065888));
  *(u32 *)((u32)((u32)&scs_btl306_06066AC8 + 0x80)) = ((u32 (*)(s32))FN1ST(0x06013BEC))(17);
  *(u32 *)((u32)((u32)&scs_btl306_06066AC8 + 0x84)) = 0x480;
  *(u32 *)((u32)((u32)&scs_btl306_06066AC8 + 0x88)) = 3;
  *(u32 *)((u32)((u32)&scs_btl306_06066AC8 + 0x8C)) = 1;
  __asm__ volatile("stc sr,%0" : "=r"(sr) : : "memory");
  __asm__ volatile("ldc %0,sr" : : "r"(sr & 0xFFFFFF0F) : "memory");
}

/* X1BTL306 0x06062608: PAIR with X1DORA.BIN */
LIBSYM(X1BTL306, 0x06065588) extern u8 scs_btl306_06065588[];
LIBSYM(X1BTL306, 0x0606588C) extern u8 scs_btl306_0606588C[];
LIBSYM(X1BTL306, 0x06066B58) extern u8 scs_btl306_06066B58[];
LIBSYM(X1BTL306, 0x06066B5C) extern u8 scs_btl306_06066B5C[];
LIBSYM(X1BTL306, 0x06066B60) extern u8 scs_btl306_06066B60[];
LIBSYM(X1BTL306, 0x06066B64) extern u8 scs_btl306_06066B64[];
LIBSYM(X1BTL306, 0x06066B68) extern u8 scs_btl306_06066B68[];
LIBSYM(X1BTL306, 0x06066B70) extern u8 scs_btl306_06066B70[];
LIBSYM(X1BTL306, 0x06066B74) extern u8 scs_btl306_06066B74[];
LIBSYM(X1BTL306, 0x06066B78) extern u8 scs_btl306_06066B78[];
LIBSYM(X1BTL306, 0x06066B7C) extern u8 scs_btl306_06066B7C[];
LIBSYM(X1BTL306, 0x06066B80) extern u8 scs_btl306_06066B80[];
LIBSYM(X1BTL306, 0x06066B84) extern u8 scs_btl306_06066B84[];
LIBSYM(X1BTL306, 0x06066B88) extern u8 scs_btl306_06066B88[];
LIBSYM(X1BTL306, 0x06066B8C) extern u8 scs_btl306_06066B8C[];
LIBSYM(X1BTL306, 0x06066B90) extern u8 scs_btl306_06066B90[];
LIBSYM(X1BTL306, 0x06066B94) extern u8 scs_btl306_06066B94[];
LIBSYM(X1BTL306, 0x06066B98) extern u8 scs_btl306_06066B98[];
LIBSYM(X1BTL306, 0x06066B9C) extern u8 scs_btl306_06066B9C[];
LIB(X1BTL306, 0x06062608) void sc_btl306_06062608(s32 unused, s32 t)
{
  u32 sr, a, b;
  s32 n;

  __asm__ volatile("stc sr,%0" : "=r"(sr));
  __asm__ volatile("ldc %0,sr" : : "r"(sr | 0xF0) : "memory");
  n = t / 2 % 24;
  a = *(u32 *)((u32)((u32)&scs_btl306_06065588));
  *(u32 *)((u32)((u32)&scs_btl306_06066B58)) = a;
  b = *(u32 *)((u32)((u32)&scs_btl306_0606588C));
  *(u32 *)((u32)((u32)&scs_btl306_06066B5C)) = b + n * 48;
  *(u32 *)((u32)((u32)&scs_btl306_06066B60)) = b + n * 48;
  *(u32 *)((u32)((u32)&scs_btl306_06066B64)) = (24 - n) * 24;
  *(u32 *)((u32)((u32)&scs_btl306_06066B68)) = 0;
  *(u32 *)((u32)((u32)&scs_btl306_06066B70)) = a + (23 - n) * 48;
  *(u32 *)((u32)((u32)&scs_btl306_06066B74)) = b;
  *(u32 *)((u32)((u32)&scs_btl306_06066B78)) = b;
  *(u32 *)((u32)((u32)&scs_btl306_06066B7C)) = n * 24;
  *(u32 *)((u32)((u32)&scs_btl306_06066B80)) = 0;
  *(u32 *)((u32)((u32)&scs_btl306_06066B84)) = 0;
  *(u32 *)((u32)((u32)&scs_btl306_06066B88)) = ((u32 (*)(s32))FN1ST(0x06013BEC))(20);
  *(u32 *)((u32)((u32)&scs_btl306_06066B8C)) = *(u32 *)((u32)((u32)&scs_btl306_0606588C));
  *(u32 *)((u32)((u32)&scs_btl306_06066B90)) = ((u32 (*)(s32))FN1ST(0x06013BEC))(19);
  *(u32 *)((u32)((u32)&scs_btl306_06066B94)) = 0x240;
  *(u32 *)((u32)((u32)&scs_btl306_06066B98)) = 3;
  *(u32 *)((u32)((u32)&scs_btl306_06066B9C)) = 1;
  __asm__ volatile("stc sr,%0" : "=r"(sr) : : "memory");
  __asm__ volatile("ldc %0,sr" : : "r"(sr & 0xFFFFFF0F) : "memory");
}

/* X1BTL306 0x0606272C: PAIR with X1DORA.BIN */
LIBSYM(X1BTL306, 0x060654CC) extern u8 scs_btl306_060654CC[];
LIBSYM(X1BTL306, 0x060654F4) extern u8 scs_btl306_060654F4[];
LIBSYM(X1BTL306, 0x06065530) extern u8 scs_btl306_06065530[];
LIBSYM(X1BTL306, 0x06065558) extern u8 scs_btl306_06065558[];
LIBSYM(X1BTL306, 0x060655C4) extern u8 scs_btl306_060655C4[];
LIBSYM(X1BTL306, 0x060655D0) extern u8 scs_btl306_060655D0[];
LIBSYM(X1BTL306, 0x060655F8) extern u8 scs_btl306_060655F8[];
LIBSYM(X1BTL306, 0x06065888) extern u8 scs_btl306_06065888[];
LIBSYM(X1BTL306, 0x06066AC8) extern u8 scs_btl306_06066AC8[];
LIB(X1BTL306, 0x0606272C) void sc_btl306_0606272C(void)
{
  gh_undefined *puVar1;
  gh_undefined *puVar2;
  gh_undefined *puVar3;
  gh_undefined4 uVar4;
  gh_undefined *puVar5;
  gh_undefined4 *puVar6;
  gh_uint uVar7;
  
  puVar1 = ((u32)FN1ST(0x06013C38));
  uVar4 = (*(gh_code *)((u32)FN1ST(0x06013C38)))();
  puVar5 = ((u32)FN1ST(0x06013A80));
  uVar4 = (*(gh_code *)((u32)FN1ST(0x06013A80)))(uVar4,0x18,0x18,1,0,0x10);
  *(gh_undefined4 *)(((u32)((u32)((u32)&scs_btl306_060654F4))) + 0x30) = uVar4;
  puVar2 = ((u32)FN1ST(0x06015174));
  (*(gh_code *)((u32)FN1ST(0x06015174)))(0x11,((u32)((u32)((u32)&scs_btl306_060654CC))),((u32)((u32)(&sc_mesh_drops2))),1);
  (*(gh_code *)((u32)FN1ST(0x060152A0)))(0x22,((u32)((u32)((u32)&scs_btl306_060654F4))),0);
  uVar4 = (*(gh_code *)puVar1)();
  uVar4 = (*(gh_code *)puVar5)(uVar4,0x18,0x18,1,0,0x10);
  puVar3 = ((u32)((u32)((u32)&scs_btl306_06065558)));
  *(gh_undefined4 *)(((u32)((u32)((u32)&scs_btl306_06065558))) + 0x30) = uVar4;
  uVar4 = (*(gh_code *)puVar1)();
  uVar4 = (*(gh_code *)puVar5)(uVar4,0x18,0x18,1,0,0x10);
  puVar6 = (gh_undefined4 *)((u32)((u32)&scs_btl306_06065888));
  ((gh_undefined4 *)((u32)((u32)&scs_btl306_06065888)))[1] = uVar4;
  (*(gh_code *)puVar2)(0x11,((u32)((u32)((u32)&scs_btl306_06065530))),((u32)((u32)(&sc_mesh_drops2))),1);
  (*(gh_code *)((u32)FN1ST(0x060152A0)))(0x22,puVar3,0);
  uVar4 = (*(gh_code *)puVar1)();
  uVar4 = (*(gh_code *)puVar5)(uVar4,0x18,0x30,1,0,0x10);
  *(gh_undefined4 *)((u32)((u32)((u32)&scs_btl306_060655C4))) = uVar4;
  uVar4 = (*(gh_code *)puVar1)();
  uVar4 = (*(gh_code *)puVar5)(uVar4,0x18,0x30,1,0,0x10);
  *puVar6 = uVar4;
  (*(gh_code *)((u32)FN1ST(0x060152A0)))(0x22,puVar3 + 0x3c,0);
  uVar4 = (*(gh_code *)puVar1)();
  uVar4 = (*(gh_code *)puVar5)(uVar4,0x30,0x30,1,0,0x10);
  puVar1 = ((u32)((u32)((u32)&scs_btl306_060655F8)));
  *(gh_undefined4 *)(((u32)((u32)((u32)&scs_btl306_060655F8))) + 0x30) = uVar4;
  (*(gh_code *)puVar2)(0x11,((u32)((u32)((u32)&scs_btl306_060655D0))),((u32)((u32)(&sc_mesh_drops2))),1);
  (*(gh_code *)((u32)FN1ST(0x060152A0)))(0x22,puVar1,0);
  (*(gh_code *)((u32)((u32)(&sc_ruins_ramp_make))))();
  puVar5 = ((u32)FN1ST(0x06013BEC));
  puVar6 = (gh_undefined4 *)((u32)((u32)&scs_btl306_06066AC8));
  ((gh_undefined4 *)((u32)((u32)&scs_btl306_06066AC8)))[1] = *(gh_undefined4 *)(puVar1 + 0x30);
  uVar4 = (*(gh_code *)puVar5)(0xd);
  *puVar6 = uVar4;
  uVar4 = (*(gh_code *)puVar5)(0xb);
  puVar6[2] = uVar4;
  puVar6[3] = (int)((s16)0x0900);
  puVar6[4] = 3;
  puVar6[5] = 1;
  puVar6[7] = *(gh_undefined4 *)(((u32)((u32)((u32)&scs_btl306_060654F4))) + 0x30);
  uVar4 = (*(gh_code *)puVar5)(0xe);
  puVar6[6] = uVar4;
  uVar4 = (*(gh_code *)puVar5)(0xc);
  puVar6[8] = uVar4;
  puVar6[9] = (int)((s16)0x0240);
  puVar6[10] = 3;
  puVar6[0xb] = 1;
  puVar6[0xd] = *(gh_undefined4 *)((u32)((u32)((u32)&scs_btl306_060655C4)));
  uVar4 = (*(gh_code *)puVar5)(0x10);
  puVar6[0xc] = uVar4;
  uVar4 = (*(gh_code *)puVar5)(0xf);
  puVar6[0xe] = uVar4;
  puVar6[0xf] = (int)((s16)0x0480);
  puVar6[0x10] = 3;
  puVar6[0x11] = 1;
  puVar1 = ((u32)FN1ST(0x060152A0));
  uVar7 = 0;
  do {
    puVar5 = ((u32)((u32)(&sc_btl306_060624F4)));
    if ((uVar7 != 3) && (puVar5 = (gh_undefined *)0x0, uVar7 == 6)) {
      puVar5 = ((u32)((u32)(&sc_btl306_06062608)));
    }
    (*(gh_code *)puVar1)(0x33,puVar6,puVar5);
    uVar7 = uVar7 + 1;
    puVar6 = puVar6 + 6;
  } while (uVar7 < 9);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: X1DORA ---- */
extern void sc_dora_060625E4(void);
/* X1DORA 0x060625E4: PAIR with X1TODI00.BIN */
LIBSYM(X1DORA, 0x06062514) extern u8 scs_dora_06062514[];
LIBSYM(X1DORA, 0x06062524) extern u8 scs_dora_06062524[];
LIBSYM(X1DORA, 0x0606252C) extern u8 scs_dora_0606252C[];
LIBSYM(X1DORA, 0x06062534) extern u8 scs_dora_06062534[];
LIBSYM(X1DORA, 0x0606253C) extern u8 scs_dora_0606253C[];
LIBSYM(X1DORA, 0x06062544) extern u8 scs_dora_06062544[];
LIBSYM(X1DORA, 0x0606254C) extern u8 scs_dora_0606254C[];
LIBSYM(X1DORA, 0x06062554) extern u8 scs_dora_06062554[];
LIBSYM(X1DORA, 0x0606255C) extern u8 scs_dora_0606255C[];
LIBSYM(X1DORA, 0x06062564) extern u8 scs_dora_06062564[];
LIBSYM(X1DORA, 0x0606256C) extern u8 scs_dora_0606256C[];
LIBSYM(X1DORA, 0x06062574) extern u8 scs_dora_06062574[];
LIBSYM(X1DORA, 0x06062580) extern u8 scs_dora_06062580[];
LIBSYM(X1DORA, 0x0606258C) extern u8 scs_dora_0606258C[];
LIBSYM(X1DORA, 0x06062598) extern u8 scs_dora_06062598[];
LIBSYM(X1DORA, 0x060625B0) extern u8 scs_dora_060625B0[];
LIBSYM(X1DORA, 0x060625C0) extern u8 scs_dora_060625C0[];
LIBSYM(X1DORA, 0x060625D4) extern u8 scs_dora_060625D4[];
LIBSYM(X1DORA, 0x060640DC) extern u8 scs_dora_060640DC[];
LIBSYM(X1DORA, 0x060640E0) extern u8 scs_dora_060640E0[];
LIBSYM(X1DORA, 0x060640E1) extern u8 scs_dora_060640E1[];
LIBSYM(X1DORA, 0x060640E2) extern u8 scs_dora_060640E2[];
LIBSYM(X1DORA, 0x060640E3) extern u8 scs_dora_060640E3[];
LIBSYM(X1DORA, 0x06067244) extern u8 scs_dora_06067244[];
LIBSYM(X1DORA, 0x06067248) extern u8 scs_dora_06067248[];
LIB(X1DORA, 0x060625E4) void sc_dora_060625E4(void)
{
  gh_bool bVar1;
  char cVar2;
  int iVar3;
  gh_ushort uVar4;
  gh_dword a0;
  
  if (((*(volatile u16 *)0x060214AC) & 0x10) == 0) {
    (*(volatile u8 *)((u32)((u32)&scs_dora_060640E1))) = '\0';
  }
  else if ((*(volatile u8 *)((u32)((u32)&scs_dora_060640E1))) == '\0') {
    (*(volatile u8 *)((u32)((u32)&scs_dora_060640E0))) = (*(volatile u8 *)((u32)((u32)&scs_dora_060640E0))) == '\0';
    (*(volatile u8 *)((u32)((u32)&scs_dora_060640E1))) = '\x01';
  }
  cVar2 = '\0';
  if ((((*(volatile u16 *)0x060214AC) & 0x200) != 0) && (cVar2 = (*(volatile u8 *)((u32)((u32)&scs_dora_060640E3))), (*(volatile u8 *)((u32)((u32)&scs_dora_060640E3))) == '\0')) {
    (*(volatile u8 *)((u32)((u32)&scs_dora_060640E2))) = (*(volatile u8 *)((u32)((u32)&scs_dora_060640E2))) == '\0';
    cVar2 = '\x01';
  }
  (*(volatile u8 *)((u32)((u32)&scs_dora_060640E3))) = cVar2;
  if ((*(volatile u8 *)((u32)((u32)&scs_dora_060640E0))) == '\0') {
    ((s32 (*)())(&sc_dora_060623B8))((*(volatile u16 *)0x060214AC),(*(volatile u32 *)((u32)((u32)&scs_dora_06067248))));
    uVar4 = (*(volatile u16 *)0x060214BA);
  }
  else {
    ((s32 (*)())(&sc_dora_060623B8))((*(volatile u16 *)0x060214BA),(*(volatile u32 *)((u32)((u32)&scs_dora_06067248))));
    uVar4 = (*(volatile u16 *)0x060214AC);
  }
  ((s32 (*)())(&sc_dora_060623B8))(uVar4,(*(volatile u32 *)((u32)((u32)&scs_dora_06067244))));
  iVar3 = 7;
  if ((*(volatile u8 *)((u32)((u32)&scs_dora_060640E2))) == '\0') {
    if ((*(volatile u8 *)((u32)((u32)&scs_dora_060640E0))) == '\0') {
      s1st_debug_print(((u32)((u32)&scs_dora_06062524)),0x15,7);
      a0 = ((u32)((u32)&scs_dora_0606252C));
    }
    else {
      s1st_debug_print(((u32)((u32)&scs_dora_0606252C)),0x15,7);
      a0 = ((u32)((u32)&scs_dora_06062524));
    }
    s1st_debug_print(a0,0x15,0xc);
    s1st_debug_print(((u32)((u32)&scs_dora_06062534)),0x1c,7);
    iVar3 = *(int *)((*(volatile u32 *)((u32)((u32)&scs_dora_06067244))) + 0xc);
    if (iVar3 < 0) {
      iVar3 = iVar3 + 0xffff;
    }
    s1st_debug_print_dec((int)(short)((gh_uint)iVar3 >> 0x10),0x1c,8);
    s1st_debug_print(((u32)((u32)&scs_dora_0606253C)),0x15,8);
    iVar3 = *(int *)((*(volatile u32 *)((u32)((u32)&scs_dora_06067244))) + 0x10);
    if (iVar3 < 0) {
      iVar3 = iVar3 + 0xffff;
    }
    s1st_debug_print_dec((int)(short)((gh_uint)iVar3 >> 0x10),0x1c,9);
    s1st_debug_print(((u32)((u32)&scs_dora_06062544)),0x15,9);
    iVar3 = *(int *)((*(volatile u32 *)((u32)((u32)&scs_dora_06067244))) + 0x14);
    if (iVar3 < 0) {
      iVar3 = iVar3 + 0xffff;
    }
    s1st_debug_print_dec((int)(short)((gh_uint)iVar3 >> 0x10),0x1c,10);
    s1st_debug_print(((u32)((u32)&scs_dora_0606254C)),0x15,10);
    s1st_debug_print(((u32)((u32)&scs_dora_06062554)),0x1c,0xc);
    iVar3 = *(int *)((*(volatile u32 *)((u32)((u32)&scs_dora_06067248))) + 0xc);
    if (iVar3 < 0) {
      iVar3 = iVar3 + 0xffff;
    }
    s1st_debug_print_dec((int)(short)((gh_uint)iVar3 >> 0x10),0x1c,0xd);
    s1st_debug_print(((u32)((u32)&scs_dora_0606255C)),0x15,0xd);
    iVar3 = *(int *)((*(volatile u32 *)((u32)((u32)&scs_dora_06067248))) + 0x10);
    if (iVar3 < 0) {
      iVar3 = iVar3 + 0xffff;
    }
    s1st_debug_print_dec((int)(short)((gh_uint)iVar3 >> 0x10),0x1c,0xe);
    s1st_debug_print(((u32)((u32)&scs_dora_06062564)),0x15,0xe);
    iVar3 = *(int *)((*(volatile u32 *)((u32)((u32)&scs_dora_06067248))) + 0x14);
    if (iVar3 < 0) {
      iVar3 = iVar3 + 0xffff;
    }
    s1st_debug_print_dec((int)(short)((gh_uint)iVar3 >> 0x10),0x1c,0xf);
    s1st_debug_print(((u32)((u32)&scs_dora_0606256C)),0x15,0xf);
    s1st_debug_print_hex((int)*(*(s16 *volatile *)0x0603CA20),0x1c,0x11);
    s1st_debug_print(((u32)((u32)&scs_dora_06062574)),0x10,0x11);
    s1st_debug_print_hex((int)(*(s16 *volatile *)0x0603CA20)[1],0x1c,0x12);
    s1st_debug_print(((u32)((u32)&scs_dora_06062580)),0x10,0x12);
    iVar3 = *(*(s32 *volatile *)0x0603CA2C);
    if (iVar3 < 0) {
      iVar3 = iVar3 + 0xffff;
    }
    s1st_debug_print_dec((int)(short)((gh_uint)iVar3 >> 0x10),0x1c,0x13);
    s1st_debug_print(((u32)((u32)&scs_dora_0606258C)),0x10,0x13);
    s1st_debug_print(((u32)((u32)&scs_dora_06062598)),0x10,0x15);
    s1st_debug_print(((u32)((u32)&scs_dora_060625B0)),0x10,0x16);
    s1st_debug_print(((u32)((u32)&scs_dora_060625C0)),0x10,0x17);
    s1st_debug_print(((u32)((u32)&scs_dora_060625D4)),0x10,0x18);
  }
  else {
    bVar1 = 0;
    do {
      if (!bVar1) {
        s1st_debug_print((int)(*(u8 *volatile *)((u32)((u32)&scs_dora_060640DC))),0x10,iVar3);
      }
      iVar3 = iVar3 + 1;
      bVar1 = iVar3 == 0x16;
    } while (iVar3 < 0x19);
    s1st_debug_print(((u32)((u32)&scs_dora_06062514)),0x10,0x16);
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: X1FED83 ---- */
extern gh_undefined4 sc_fed83_0605E924(void);
/* X1FED83 0x0605E924: PAIR with X1FED89.BIN */
LIBSYM(X1FED83, 0x0605E788) extern u8 scs_fed83_0605E788[];
LIBSYM(X1FED83, 0x0605E9BC) extern u8 scs_fed83_0605E9BC[];
LIBSYM(X1FED83, 0x0605EAE8) extern u8 scs_fed83_0605EAE8[];
LIBSYM(X1FED83, 0x0605F53C) extern u8 scs_fed83_0605F53C[];
LIBSYM(X1FED83, 0x0606045C) extern u8 scs_fed83_0606045C[];
LIB(X1FED83, 0x0605E924) gh_undefined4 sc_fed83_0605E924(void)
{
  ((s32 (*)())((u32)&scs_fed83_0605E788))();
  s1st_task_add(((u32)((u32)&scs_fed83_0605F53C)),0x100);
  s1st_task_add(((u32)((u32)&scs_fed83_0606045C)),0x100);
  s1st_task_add(((u32)((u32)&scs_fed83_0605E9BC)),0x100);
  s1st_task_add(((u32)((u32)&scs_fed83_0605EAE8)),10);
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: X1DLMANT ---- */
extern gh_undefined4 sc_dlmant_0605E06C(void);
/* X1DLMANT 0x0605E06C: PAIR with X1LEMONC.BIN */
LIBSYM(X1DLMANT, 0x06063200) extern u8 scs_dlmant_06063200[];
LIBSYM(X1DLMANT, 0x0606326C) extern u8 scs_dlmant_0606326C[];
LIB(X1DLMANT, 0x0605E06C) gh_undefined4 sc_dlmant_0605E06C(void)
{
  gh_undefined4 pipe_r0;
  int iVar1;
  gh_undefined4 *puVar2;
  gh_undefined4 *puVar3;
  
  iVar1 = 0;
  puVar2 = (gh_undefined4 *)((u32)((u32)&scs_dlmant_06063200));
  puVar3 = (gh_undefined4 *)((u32)((u32)&scs_dlmant_0606326C));
  do {
    iVar1 = iVar1 + 1;
    *puVar2 = *puVar3;
    puVar2[1] = puVar3[1];
    puVar2[2] = puVar3[2];
    puVar2 = puVar2 + 3;
    puVar3 = puVar3 + 3;
  } while (iVar1 < 7);
  pipe_r0 = ((s32 (*)())0x060545FC)();
  return pipe_r0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: X1DORA ---- */
extern void sc_dora_0606226C(void);
/* X1DORA 0x0606226C: PAIR with X1TODI00.BIN */
LIBSYM(X1DORA, 0x06062224) extern u8 scs_dora_06062224[];
LIBSYM(X1DORA, 0x06063370) extern u8 scs_dora_06063370[];
LIB(X1DORA, 0x0606226C) void sc_dora_0606226C(void)
{
  u32 pipe_frame[18];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  
  ((s32 (*)())((u32)&scs_dora_06063370))(((gh_undefined1 *)((u8 *)pipe_frame + 0x0)),((u32)((u32)&scs_dora_06062224)),0xe);
  x002_cutscene_begin();
  x022_cutscene_start((int)((gh_undefined1 *)((u8 *)pipe_frame + 0x0)));
  x022_actor_set_anim(0x3e,0);
  (*(volatile u32 *)((u32)((u32)&scs_dora_06067244))) = x022_actor_get(0x3d);
  (*(volatile u32 *)((u32)((u32)&scs_dora_06067248))) = x022_actor_get(0x3e);
  *(gh_undefined1 *)((*(volatile u32 *)((u32)((u32)&scs_dora_06067244))) + 0x5d) = 0;
  *(gh_undefined1 *)((*(volatile u32 *)((u32)((u32)&scs_dora_06067248))) + 0x5d) = 0;
  iVar1 = (*(volatile u32 *)((u32)((u32)&scs_dora_06067244)));
  *(gh_undefined4 *)((*(volatile u32 *)((u32)((u32)&scs_dora_06067244))) + 0xc) = (*(volatile u32 *)0x06023AE0);
  *(gh_undefined4 *)(iVar1 + 0x10) = (*(volatile u32 *)0x06023AE4);
  *(gh_undefined4 *)(iVar1 + 0x14) = (*(volatile u32 *)0x06023AE8);
  iVar1 = (*(volatile u32 *)((u32)((u32)&scs_dora_06067248)));
  *(gh_undefined4 *)((*(volatile u32 *)((u32)((u32)&scs_dora_06067248))) + 0xc) = (*(volatile u32 *)0x06023AD0);
  *(gh_undefined4 *)(iVar1 + 0x10) = (*(volatile u32 *)0x06023AD4);
  *(gh_undefined4 *)(iVar1 + 0x14) = (*(volatile u32 *)0x06023AD8);
  x022_camrig_start();
  x022_camrig_bind((*(volatile u32 *)((u32)((u32)&scs_dora_06067244))),(*(volatile u32 *)((u32)((u32)&scs_dora_06067248))),0);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  s1st_task_add(((u32)(&sc_dora_060625E4)),0x100);
  while (((*(volatile u16 *)0x060214AC) & 0x800) == 0) {
    s1st_wait_frames(1);
  }
  iVar1 = 7;
  do {
    s1st_debug_print((int)(*(u8 *volatile *)((u32)((u32)&scs_dora_060640DC))),0x10,iVar1);
    iVar1 = iVar1 + 1;
  } while (iVar1 < 0x19);
  s1st_task_remove(((u32)(&sc_dora_060625E4)));
  x022_camrig_stop();
  x002_cutscene_end();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: X1FNKA01 ---- */
extern void sc_fnka01_0605E06C(int param_1);
/* X1FNKA01 0x0605E06C: PAIR with X1FNKA6.BIN */
LIBSYM(X1FNKA01, 0x06063530) extern u8 scs_fnka01_06063530[];
LIBSYM(X1FNKA01, 0x06063534) extern u8 scs_fnka01_06063534[];
LIBSYM(X1FNKA01, 0x06063594) extern u8 scs_fnka01_06063594[];
LIBSYM(X1FNKA01, 0x060635F4) extern u8 scs_fnka01_060635F4[];
LIB(X1FNKA01, 0x0605E06C) void sc_fnka01_0605E06C(int param_1)
{
  gh_undefined4 *puVar1;
  gh_undefined4 *puVar2;
  int iVar3;
  gh_undefined4 *puVar4;
  gh_undefined4 *puVar5;
  
  if (param_1 == 0) {
    iVar3 = 0;
    if (0 < (*(volatile s32 *)((u32)((u32)&scs_fnka01_06063530)))) {
      puVar4 = (gh_undefined4 *)((u32)((u32)&scs_fnka01_06063534));
      puVar5 = (gh_undefined4 *)((u32)((u32)&scs_fnka01_060635F4));
      do {
        puVar1 = puVar5 + 1;
        *puVar4 = *puVar5;
        puVar2 = puVar5 + 2;
        puVar5 = puVar5 + 3;
        puVar4[1] = *puVar1;
        iVar3 = iVar3 + 1;
        puVar4[2] = *puVar2;
        puVar4 = puVar4 + 3;
      } while (iVar3 < (*(volatile s32 *)((u32)((u32)&scs_fnka01_06063530))));
    }
  }
  else {
    iVar3 = 0;
    if (0 < (*(volatile s32 *)((u32)((u32)&scs_fnka01_06063530)))) {
      puVar4 = (gh_undefined4 *)((u32)((u32)&scs_fnka01_06063534));
      puVar5 = (gh_undefined4 *)((u32)((u32)&scs_fnka01_06063594));
      do {
        puVar1 = puVar5 + 1;
        *puVar4 = *puVar5;
        puVar2 = puVar5 + 2;
        puVar5 = puVar5 + 3;
        puVar4[1] = *puVar1;
        iVar3 = iVar3 + 1;
        puVar4[2] = *puVar2;
        puVar4 = puVar4 + 3;
      } while (iVar3 < (*(volatile s32 *)((u32)((u32)&scs_fnka01_06063530))));
    }
  }
  ((void (*)())0x060545FC)();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: X1JASN00 ---- */
extern void sc_jasn00_06061FD0(void);
/* X1JASN00 0x06061FD0: PAIR with X1LEMO_C.BIN */
LIBSYM(X1JASN00, 0x060653E4) extern u8 scs_jasn00_060653E4[];
LIBSYM(X1JASN00, 0x06065414) extern u8 scs_jasn00_06065414[];
LIBSYM(X1JASN00, 0x06065424) extern u8 scs_jasn00_06065424[];
LIBSYM(X1JASN00, 0x06065434) extern u8 scs_jasn00_06065434[];
LIBSYM(X1JASN00, 0x06065444) extern u8 scs_jasn00_06065444[];
LIBSYM(X1JASN00, 0x0606544C) extern u8 scs_jasn00_0606544C[];
LIBSYM(X1JASN00, 0x060654AC) extern u8 scs_jasn00_060654AC[];
LIBSYM(X1JASN00, 0x060654B0) extern u8 scs_jasn00_060654B0[];
#define ANGDIV(expr) ((s32)(short)(((s32)(expr) << 16) / 360))
LIB(X1JASN00, 0x06061FD0) void sc_jasn00_06061FD0(void)
{
  short sVar1;
  int iVar2;
  int iVar4;
  
  sVar1 = 0;
  iVar4 = 0;
  do {
    iVar2 = *(int *)(iVar4 + ((u32)((u32)&scs_jasn00_0606544C)));
    if (iVar2 < (int)0x10000) {
      *(int *)(iVar4 + ((u32)((u32)&scs_jasn00_0606544C))) = iVar2 + 0x28f;
    }
    if (*(int *)(iVar4 + ((u32)((u32)&scs_jasn00_0606544C + 0x4))) < (int)0x20000) {
      *(int *)(iVar4 + ((u32)((u32)&scs_jasn00_0606544C + 0x4))) = *(int *)(iVar4 + ((u32)((u32)&scs_jasn00_0606544C + 0x4))) + 0x51e;
    }
    sVar1 = sVar1 + 1;
    iVar4 = sVar1 * 0xc;
  } while (sVar1 < 8);
  if ((*(volatile u8 *)((u32)((u32)&scs_jasn00_060654B0))) == '\0') {
    (*(volatile int *)(((u32)((u32)&scs_jasn00_060654AC)))) = (*(volatile int *)(((u32)((u32)&scs_jasn00_060654AC)))) + 1;
  }
  else {
    (*(volatile int *)(((u32)((u32)&scs_jasn00_060654AC)))) = (*(volatile int *)(((u32)((u32)&scs_jasn00_060654AC)))) + -1;
  }
  if (10 < (*(volatile int *)(((u32)((u32)&scs_jasn00_060654AC))))) {
    (*(volatile u8 *)((u32)((u32)&scs_jasn00_060654B0))) = '\x01';
  }
  if ((*(volatile int *)(((u32)((u32)&scs_jasn00_060654AC)))) < -2) {
    (*(volatile u8 *)((u32)((u32)&scs_jasn00_060654B0))) = '\0';
  }
  iVar4 = ((s32 (*)())FN1ST(0x060057E0))(ANGDIV((*(volatile int *)(((u32)((u32)&scs_jasn00_060654AC))))));
  (*(volatile u16 *)(((u32)((u32)&scs_jasn00_060653E4 + 0x4)))) = (*(volatile u16 *)(((u32)((u32)&scs_jasn00_06065414)))) + (short)iVar4;
  iVar4 = ((s32 (*)())FN1ST(0x060057E0))(ANGDIV((0xb4 - (*(volatile int *)(((u32)((u32)&scs_jasn00_060654AC)))))));
  (*(volatile u16 *)(((u32)((u32)&scs_jasn00_060653E4 + 0xA)))) = (*(volatile u16 *)(((u32)((u32)&scs_jasn00_06065414 + 0x2)))) + (short)iVar4;
  iVar4 = ((s32 (*)())FN1ST(0x060057E0))(ANGDIV((*(volatile int *)(((u32)((u32)&scs_jasn00_060654AC))))));
  (*(volatile u16 *)(((u32)((u32)&scs_jasn00_060653E4 + 0x10)))) = (*(volatile u16 *)(((u32)((u32)&scs_jasn00_06065414 + 0x4)))) + (short)iVar4;
  iVar4 = ((s32 (*)())FN1ST(0x060057E0))(ANGDIV((0x8c - (*(volatile int *)(((u32)((u32)&scs_jasn00_060654AC)))))));
  (*(volatile u16 *)(((u32)((u32)&scs_jasn00_060653E4 + 0x16)))) = (*(volatile u16 *)(((u32)((u32)&scs_jasn00_06065414 + 0x6)))) + (short)iVar4;
  iVar4 = ((s32 (*)())FN1ST(0x060057E0))(ANGDIV((*(volatile int *)(((u32)((u32)&scs_jasn00_060654AC))))));
  (*(volatile u16 *)(((u32)((u32)&scs_jasn00_060653E4 + 0x1C)))) = (*(volatile u16 *)(((u32)((u32)&scs_jasn00_06065414 + 0x8)))) + (short)iVar4;
  iVar4 = ((s32 (*)())FN1ST(0x060057E0))(ANGDIV((100 - (*(volatile int *)(((u32)((u32)&scs_jasn00_060654AC)))))));
  (*(volatile u16 *)(((u32)((u32)&scs_jasn00_060653E4 + 0x22)))) = (*(volatile u16 *)(((u32)((u32)&scs_jasn00_06065414 + 0xA)))) + (short)iVar4;
  iVar4 = ((s32 (*)())FN1ST(0x060057E0))(ANGDIV((*(volatile int *)(((u32)((u32)&scs_jasn00_060654AC))))));
  (*(volatile u16 *)(((u32)((u32)&scs_jasn00_060653E4 + 0x28)))) = (*(volatile u16 *)(((u32)((u32)&scs_jasn00_06065414 + 0xC)))) + (short)iVar4;
  iVar4 = ((s32 (*)())FN1ST(0x060057E0))(ANGDIV((0x3c - (*(volatile int *)(((u32)((u32)&scs_jasn00_060654AC)))))));
  (*(volatile u16 *)(((u32)((u32)&scs_jasn00_060653E4 + 0x2E)))) = (*(volatile u16 *)(((u32)((u32)&scs_jasn00_06065414 + 0xE)))) + (short)iVar4;
  (*(volatile u16 *)(((u32)((u32)&scs_jasn00_06065424)))) = (*(volatile u16 *)(((u32)((u32)&scs_jasn00_06065424)))) + 0x222;
  ((s32 (*)())0x06015620)();
  ((s32 (*)())0x0601568A)(0);
  sVar1 = 0;
  s1st_slLookAt(0x6023ae0,0x6023ad0,(int)(*(volatile u16 *)0x06023A1C));
  s1st_slTranslate((*(volatile u32 *)(((u32)((u32)&scs_jasn00_06065434 + 0x8)))),(*(volatile u32 *)(((u32)((u32)&scs_jasn00_06065434 + 0xC)))),(*(volatile u32 *)(((u32)((u32)&scs_jasn00_06065444)))));
  ((s32 (*)())0x06009A64)(0);
  ((s32 (*)())0x06009ADC)(ANGDIV((*(volatile u16 *)(((u32)((u32)&scs_jasn00_06065424))))));
  ((s32 (*)())FN1ST(0x06009B54))(0);
  s1st_slScale(0x10000,0x10000,0x10000);
  do {
    ((s32 (*)())0x06015620)();
    s1st_slTranslate((*(volatile u32 *)(((u32)((u32)&scs_jasn00_06065424 + 0x8)))),(*(volatile u32 *)(((u32)((u32)&scs_jasn00_06065424 + 0xC)))),(*(volatile u32 *)(((u32)((u32)&scs_jasn00_06065434)))));
    iVar4 = sVar1 * 6;
    ((s32 (*)())0x06009A64)((int)*(short *)(iVar4 + ((u32)((u32)&scs_jasn00_060653E4))));
    ((s32 (*)())0x06009ADC)((int)*(short *)(&(*(volatile u8 *)((u32)((u32)&scs_jasn00_060653E4 + 0x2))) + iVar4));
    ((s32 (*)())FN1ST(0x06009B54))((int)*(short *)(&(*(volatile u8 *)((u32)((u32)&scs_jasn00_060653E4 + 0x4))) + iVar4));
    iVar4 = sVar1 * 0xc;
    s1st_slScale(*(int *)(iVar4 + ((u32)((u32)&scs_jasn00_0606544C))),*(int *)(iVar4 + ((u32)((u32)&scs_jasn00_0606544C + 0x4))),*(int *)(iVar4 + ((u32)((u32)&scs_jasn00_0606544C + 0x8)))
                );
    ((s32 (*)())FN1ST(0x060170DC))(((u32)((u32)&scs_jasn00_06064410 + 0x50)));
    ((s32 (*)())0x06015650)();
    sVar1 = sVar1 + 1;
  } while (sVar1 < 8);
  ((s32 (*)())0x06015650)();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: X1DREAM ---- */
extern int sc_dream_06060584(volatile int param_1);
/* X1DREAM 0x06060584: PAIR with X1LEMON.BIN */
LIBSYM(X1DREAM, 0x0606055C) extern u8 scs_dream_0606055C[];
LIBSYM(X1DREAM, 0x06060564) extern u8 scs_dream_06060564[];
LIBSYM(X1DREAM, 0x0606056C) extern u8 scs_dream_0606056C[];
LIBSYM(X1DREAM, 0x06060574) extern u8 scs_dream_06060574[];
LIBSYM(X1DREAM, 0x0606057C) extern u8 scs_dream_0606057C[];
LIBSYM(X1DREAM, 0x06061F28) extern u8 scs_dream_06061F28[];
LIB(X1DREAM, 0x06060584) int sc_dream_06060584(volatile int param_1)
{
  short sVar1;
  gh_bool bVar2;
  gh_ushort *puVar3;
  int iVar4;
  gh_code *pcVar5;
  gh_ushort uVar6;
  int iVar7;
  gh_uint uVar8;
  int a0;
  short *psVar10;
  int iVar11;
  int uVar12;
  gh_byte *pbVar13;
  short *volatile psStack_28;
  gh_byte *volatile pbStack_24;
  
  pbVar13 = (*(volatile u32 *)0x0602A39C);
  uVar12 = *(int *)((*(volatile u32 *)0x0602A054) + 0xc);
  psStack_28 = (short *)0x0;
  pbStack_24 = (*(volatile u32 *)0x0602A390);
  if (param_1 == 1) {
    s1st_debug_print(((u32)((u32)&scs_dream_0606055C)),0x14,10);
    psStack_28 = (short *)((u32)((u32)&scs_dream_06061D94 + 0x26));
  }
  if (param_1 == 2) {
    s1st_debug_print(((u32)((u32)&scs_dream_06060564)),0x14,10);
    psStack_28 = (short *)((u32)((u32)&scs_dream_06061F28));
  }
  iVar11 = 1;
  if (psStack_28 == (short *)0x0) {
    iVar11 = 0;
  }
  else {
    do {
      bVar2 = 0;
      iVar4 = 0;
      psVar10 = psStack_28;
      do {
        if (*psVar10 == -1) break;
        iVar4 = iVar4 + 1;
        if (*psVar10 == iVar11) {
          bVar2 = 1;
          break;
        }
        psVar10 = psVar10 + 3;
      } while (iVar4 < 0x100);
      iVar4 = (gh_uint)*pbStack_24 + (gh_uint)*pbVar13;
      s1st_debug_print_dec((gh_uint)*pbStack_24,10,8);
      s1st_debug_print_dec((gh_uint)*pbVar13,10,9);
      puVar3 = (gh_ushort *)x002_item_data(iVar11);
      s1st_debug_print_dec(iVar11,10,10);
      s1st_debug_print(((u32)((u32)&scs_dream_0606056C)),10,10);
      if (bVar2) {
        iVar7 = (int)psVar10[2];
        a0 = iVar4;
        if (iVar7 < iVar4) {
          a0 = iVar7;
        }
        if (iVar7 < 0x10) {
          s1st_debug_print_dec(a0,10,0xb);
          s1st_debug_print(((u32)((u32)&scs_dream_06060574)),10,0xb);
          sVar1 = psVar10[1];
          pcVar5 = (gh_code *)0x602a108;
        }
        else {
          s1st_debug_print_dec(a0,10,0xb);
          s1st_debug_print(((u32)((u32)&scs_dream_0606057C)),10,0xb);
          sVar1 = psVar10[1];
          pcVar5 = (gh_code *)0x602a0cc;
        }
        iVar4 = iVar4 - a0;
        (*pcVar5)((int)sVar1,a0);
        if (0 < iVar4) {
          uVar6 = *puVar3;
          goto LAB_060606ec;
        }
      }
      else {
        s1st_debug_print_dec(iVar4,10,0xb);
        uVar6 = *puVar3;
LAB_060606ec:
        uVar8 = iVar4 * (gh_uint)uVar6 * 4;
        uVar12 = uVar12 + (int)uVar8 / 3;
      }
      iVar11 = iVar11 + 1;
      *pbStack_24 = 0;
      pbStack_24 = pbStack_24 + 1;
      *pbVar13 = 0;
      pbVar13 = pbVar13 + 1;
    } while (iVar11 < 0xff);
    if (param_1 == 1) {
      x002_flagbyte_set(0x6c0,uVar12 & 0xff);
      x002_flagbyte_set(0x6c8,(uVar12 >> 8) & 0xff);
      x002_flagbyte_set(0x6d0,(uVar12 >> 16) & 0xff);
      x002_flagbyte_set(0x6d8,(uVar12 >> 24) & 0xff);
    }
    if (param_1 == 2) {
      x002_flagbyte_set(0x9e0,uVar12 & 0xff);
      x002_flagbyte_set(0x9e8,(uVar12 >> 8) & 0xff);
      x002_flagbyte_set(0x9f0,(uVar12 >> 16) & 0xff);
      x002_flagbyte_set(0x9f8,(uVar12 >> 24) & 0xff);
    }
    iVar11 = 0x600;
    *(gh_undefined4 *)((*(volatile u32 *)0x0602A054) + 0xc) = 500;
    do {
      x002_flag_clear(iVar11);
      iVar11 = iVar11 + 1;
    } while (iVar11 < 0x67f);
    x002_flagbyte_set(0x180,0);
    x002_flagbyte_set(0x188,0);
    x002_flagbyte_set(400,0);
    x002_flagbyte_set(0x198,0);
    x002_flagbyte_set(0x1a0,0);
    x002_flagbyte_set(0x1a8,0);
    x002_flagbyte_set(0x1b0,0);
    iVar11 = x002_flagbyte_set(0x1b8,0);
  }
  return iVar11;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: X1DORA ---- */
extern void sc_dora_060628CC(int param_1,int param_2);
/* X1DORA 0x060628CC: PAIR with X1TODI00.BIN */
LIB(X1DORA, 0x060628CC) void sc_dora_060628CC(int param_1,int param_2)
{
  int a2;
  
  x022_camrig_start();
  (*(volatile u32 *)((u32)((u32)&scs_dora_06067244))) = param_1;
  (*(volatile u32 *)((u32)((u32)&scs_dora_06067248))) = param_2;
  x022_camrig_bind(param_1,param_2,0);
  s1st_task_add(((u32)(&sc_dora_060625E4)),0x100);
  while (((*(volatile u16 *)0x060214AC) & 0x800) == 0) {
    s1st_wait_frames(1);
  }
  a2 = 7;
  do {
    s1st_debug_print((int)(*(u8 *volatile *)((u32)((u32)&scs_dora_060640DC))),0x10,a2);
    a2 = a2 + 1;
  } while (a2 < 0x19);
  s1st_task_remove(((u32)(&sc_dora_060625E4)));
  x022_camrig_stop();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: X1BTL305 ---- */
extern void sc_btl305_06063104(void);
/* X1BTL305 0x06063104: PAIR with X1DIDO00.BIN */
LIBSYM(X1BTL305, 0x06065280) extern u8 scs_btl305_06065280[];
LIBSYM(X1BTL305, 0x060652A8) extern u8 scs_btl305_060652A8[];
LIBSYM(X1BTL305, 0x060652E4) extern u8 scs_btl305_060652E4[];
LIBSYM(X1BTL305, 0x0606530C) extern u8 scs_btl305_0606530C[];
LIBSYM(X1BTL305, 0x0606674C) extern u8 scs_btl305_0606674C[];
LIB(X1BTL305, 0x06063104) void sc_btl305_06063104(void)
{
  gh_undefined4 *puVar1;
  gh_undefined *puVar2;
  gh_undefined *puVar3;
  gh_undefined4 *puVar4;
  gh_undefined4 uVar5;
  int iVar6;
  gh_uint uVar7;
  gh_undefined4 *puVar8;
  int iVar9;
  
  puVar2 = ((u32)FN1ST(0x06013C38));
  puVar1 = ((s32)((u32)((u32)&sc_lava_mask_a)));
  uVar5 = (*(gh_code *)((u32)FN1ST(0x06013C38)))();
  puVar3 = ((u32)FN1ST(0x06013A80));
  uVar5 = (*(gh_code *)((u32)FN1ST(0x06013A80)))(uVar5,0x20,0x20,1,0,0x10);
  *puVar1 = uVar5;
  uVar5 = (*(gh_code *)puVar2)();
  uVar5 = (*(gh_code *)puVar3)(uVar5,0x20,0x20,1,0,0x10);
  *(volatile u32 *)((u32)((u32)&sc_lava_mask_b)) = uVar5;
  (*(gh_code *)((u32)((u32)(&sc_lava_masks))))();
  uVar5 = (*(gh_code *)puVar2)();
  uVar5 = (*(gh_code *)puVar3)(uVar5,0x20,0x20,1,0,0x10);
  puVar2 = ((u32)((u32)((u32)&scs_btl305_060652A8)));
  *(gh_undefined4 *)(((u32)((u32)((u32)&scs_btl305_060652A8))) + 0x30) = uVar5;
  (*(gh_code *)((u32)FN1ST(0x06015174)))(0x11,((u32)((u32)((u32)&scs_btl305_06065280))),((u32)((u32)(&sc_mesh_drops))),1);
  (*(gh_code *)((u32)FN1ST(0x060152A0)))(0x22,puVar2,0);
  puVar8 = (gh_undefined4 *)(puVar2 + 0x30);
  (*(gh_code *)((u32)((u32)(&sc_lava_ramps))))();
  puVar2 = ((u32)FN1ST(0x06013BEC));
  puVar4 = ((s32)((u32)((u32)&scs_btl305_0606674C)));
  puVar4[1] = *puVar8;
  uVar5 = (*(gh_code *)puVar2)(0x6e);
  *puVar4 = uVar5;
  uVar5 = (*(gh_code *)puVar2)(0x5e);
  puVar4[2] = uVar5;
  iVar9 = (int)((s16)0x0400);
  puVar4[3] = iVar9;
  puVar4[4] = 3;
  puVar4[5] = 1;
  puVar4[7] = *puVar8;
  uVar5 = (*(gh_code *)puVar2)(0x6f);
  puVar4[6] = uVar5;
  uVar5 = (*(gh_code *)puVar2)(0x73);
  puVar4[8] = uVar5;
  puVar4[9] = iVar9;
  puVar4[10] = 3;
  puVar4[0xb] = 1;
  uVar5 = (*(gh_code *)puVar2)(0x73);
  puVar4[0x1f] = uVar5;
  puVar4[0x1e] = *puVar1;
  uVar5 = (*(gh_code *)puVar2)(0x5f);
  *(gh_undefined4 *)((int)((s16)0x0080) + (int)puVar4) = uVar5;
  *(int *)((int)((s16)0x0084) + (int)puVar4) = iVar9;
  *(gh_undefined4 *)((int)((s16)0x0088) + (int)puVar4) = 4;
  puVar4[0xd] = *puVar8;
  uVar5 = (*(gh_code *)puVar2)(0x70);
  puVar4[0xc] = uVar5;
  uVar5 = (*(gh_code *)puVar2)(0x74);
  puVar4[0xe] = uVar5;
  puVar4[0xf] = iVar9;
  puVar4[0x10] = 3;
  puVar4[0x11] = 1;
  uVar5 = (*(gh_code *)puVar2)(0x74);
  puVar4[0x19] = uVar5;
  puVar4[0x18] = *(volatile u32 *)((u32)((u32)&sc_lava_mask_b));
  uVar5 = (*(gh_code *)puVar2)(0x60);
  puVar4[0x1a] = uVar5;
  puVar4[0x1b] = iVar9;
  puVar4[0x1c] = 4;
  puVar4[0x13] = *puVar8;
  uVar5 = (*(gh_code *)puVar2)(0x71);
  puVar4[0x12] = uVar5;
  uVar5 = (*(gh_code *)puVar2)(0x6c);
  puVar4[0x14] = uVar5;
  puVar4[0x15] = iVar9;
  puVar4[0x16] = 3;
  puVar4[0x17] = 1;
  puVar2 = ((u32)FN1ST(0x060152A0));
  uVar7 = 0;
  iVar9 = 0;
  do {
    puVar1 = ((s32)((u32)((u32)&scs_btl305_0606674C)));
    (*(gh_code *)puVar2)(0x33,iVar9 + (int)((s32)((u32)((u32)&scs_btl305_0606674C))),0);
    uVar7 = uVar7 + 1;
    iVar9 = iVar9 + 0x18;
  } while (uVar7 < 7);
  uVar5 = (*(gh_code *)((u32)FN1ST(0x06013C38)))();
  uVar5 = (*(gh_code *)((u32)FN1ST(0x06013A80)))(uVar5,0x20,8,1,0,0x10);
  puVar3 = ((u32)((u32)((u32)&scs_btl305_0606530C)));
  *(gh_undefined4 *)(((u32)((u32)((u32)&scs_btl305_0606530C))) + 0x30) = uVar5;
  (*(gh_code *)((u32)FN1ST(0x06015174)))(0x11,((u32)((u32)((u32)&scs_btl305_060652E4))),((u32)((u32)(&sc_mesh_ripple))),1);
  (*(gh_code *)((u32)FN1ST(0x060152A0)))(0x22,puVar3,0);
  puVar2 = ((u32)FN1ST(0x06013BEC));
  *(gh_undefined4 *)((int)((s16)0x0094) + (int)puVar1) = *(gh_undefined4 *)(puVar3 + 0x30);
  iVar9 = (*(gh_code *)puVar2)(0x72);
  iVar6 = (int)((s16)0x0200);
  *(int *)((int)((s16)0x0090) + (int)puVar1) = iVar9 + iVar6;
  iVar9 = (*(gh_code *)puVar2)(0x59);
  *(int *)((int)((s16)0x0098) + (int)puVar1) = iVar9 + iVar6;
  *(int *)((int)((s16)0x009C) + (int)puVar1) = (int)((s16)0x0100);
  *(gh_undefined4 *)((int)((s16)0x00A0) + (int)puVar1) = 3;
  *(gh_undefined4 *)((int)((s16)0x00A4) + (int)puVar1) = 0;
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: X1DLMAN2 ---- */
extern void sc_dlman2_06060DF4(void);
/* X1DLMAN2 0x06060DF4: PAIR with X1DLMANT.BIN */
LIBSYM(X1DLMAN2, 0x06062344) extern u8 scs_dlman2_06062344[];
LIBSYM(X1DLMAN2, 0x0606236C) extern u8 scs_dlman2_0606236C[];
LIBSYM(X1DLMAN2, 0x060623D8) extern u8 scs_dlman2_060623D8[];
LIBSYM(X1DLMAN2, 0x060623E4) extern u8 scs_dlman2_060623E4[];
LIBSYM(X1DLMAN2, 0x0606240C) extern u8 scs_dlman2_0606240C[];
extern void sc_wave_colours_init(void);
extern void sc_ripple_job2(u8 *p, s32 call);
LIB(X1DLMAN2, 0x06060DF4) void sc_dlman2_06060DF4(void)
{
  int iVar1;
  gh_dword a2;
  gh_dword a1;
  gh_uint uVar2;
  
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)((u32)((u32)&scs_dlman2_0606236C + 0x30))) = s1st_vdp1_slot_alloc(iVar1,0x20,0x20,1,0,0x10);
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)((u32)((u32)&scs_dlman2_060623D8))) = s1st_vdp1_slot_alloc(iVar1,0x20,0x10,1,0,0x10);
  ((s32 (*)())FN1ST(0x06015174))(0x11,((u32)((u32)&scs_dlman2_06062344)),((u32)(&sc_ripple_job2)),1);
  ((s32 (*)())FN1ST(0x060152A0))(0x22,((u32)((u32)&scs_dlman2_0606236C)),0);
  ((s32 (*)())FN1ST(0x060152A0))(0x22,((u32)((u32)&scs_dlman2_0606236C + 0x3C)),0);
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)((u32)((u32)&scs_dlman2_0606240C + 0x30))) = s1st_vdp1_slot_alloc(iVar1,0x18,0x18,1,0,0x10);
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)((u32)((u32)&scs_dlman2_0606240C + 0x6C))) = s1st_vdp1_slot_alloc(iVar1,0x18,0x18,1,0,0x10);
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)((u32)((u32)&scs_dlman2_060626F8))) = s1st_vdp1_slot_alloc(iVar1,0x18,0x18,1,0,0x10);
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)((u32)((u32)&scs_dlman2_060626F8 + 0x4))) = s1st_vdp1_slot_alloc(iVar1,0x18,0x18,1,0,0x10);
  ((s32 (*)())FN1ST(0x06015174))(0x11,((u32)((u32)&scs_dlman2_060623E4)),((u32)(&sc_ripple_job2)),1);
  ((s32 (*)())FN1ST(0x060152A0))(0x22,((u32)((u32)&scs_dlman2_0606240C)),0);
  ((s32 (*)())FN1ST(0x060152A0))(0x22,((u32)((u32)&scs_dlman2_0606240C + 0x3C)),0);
  ((s32 (*)())(&sc_wave_colours_init))();
  a1 = ((u32)((u32)&scs_dlman2_06064138));
  (*(volatile u32 *)((u32)((u32)&scs_dlman2_06064138 + 0x4))) = (*(volatile u32 *)((u32)((u32)&scs_dlman2_0606236C + 0x30)));
  (*(volatile u32 *)((u32)((u32)&scs_dlman2_06064138))) = ((s32 (*)())FN1ST(0x06013BEC))(0x56);
  (*(volatile u32 *)((u32)((u32)&scs_dlman2_06064138 + 0x8))) = ((s32 (*)())FN1ST(0x06013BEC))(0x28);
  (*(volatile u32 *)((u32)((u32)&scs_dlman2_06064138 + 0xC))) = 0x400;
  (*(volatile u32 *)((u32)((u32)&scs_dlman2_06064138 + 0x10))) = 3;
  (*(volatile u32 *)((u32)((u32)&scs_dlman2_06064138 + 0x14))) = 1;
  (*(volatile u32 *)((u32)((u32)&scs_dlman2_06064138 + 0x1C))) = (*(volatile u32 *)((u32)((u32)&scs_dlman2_060623D8)));
  (*(volatile u32 *)((u32)((u32)&scs_dlman2_06064138 + 0x18))) = ((s32 (*)())FN1ST(0x06013BEC))(0x55);
  (*(volatile u32 *)((u32)((u32)&scs_dlman2_06064138 + 0x20))) = ((s32 (*)())FN1ST(0x06013BEC))(0x27);
  (*(volatile u32 *)((u32)((u32)&scs_dlman2_06064138 + 0x20))) = (*(volatile u32 *)((u32)((u32)&scs_dlman2_06064138 + 0x20))) + 0x200;
  (*(volatile u32 *)((u32)((u32)&scs_dlman2_06064138 + 0x24))) = 0x240;
  (*(volatile u32 *)((u32)((u32)&scs_dlman2_06064138 + 0x28))) = 3;
  (*(volatile u32 *)((u32)((u32)&scs_dlman2_06064138 + 0x2C))) = 1;
  uVar2 = 0;
  do {
    a2 = 0;
    if (uVar2 == 2) {
      a2 = ((u32)(&sc_dlman2_06060C50));
    }
    ((s32 (*)())FN1ST(0x060152A0))(0x33,a1,a2);
    uVar2 = uVar2 + 1;
    a1 = a1 + 0x18;
  } while (uVar2 < 7);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: X1FNKA01 ---- */
extern void sc_fnka01_0605F328(void);
/* X1FNKA01 0x0605F328: PAIR with X1FNKA6.BIN */
LIBSYM(X1FNKA01, 0x0605F494) extern u8 scs_fnka01_0605F494[];
LIBSYM(X1FNKA01, 0x0605FE1C) extern u8 scs_fnka01_0605FE1C[];
LIBSYM(X1FNKA01, 0x0605FE9C) extern u8 scs_fnka01_0605FE9C[];
LIBSYM(X1FNKA01, 0x060604E0) extern u8 scs_fnka01_060604E0[];
LIBSYM(X1FNKA01, 0x06063ECC) extern u8 scs_fnka01_06063ECC[];
LIBSYM(X1FNKA01, 0x06065B30) extern u8 scs_fnka01_06065B30[];
LIBSYM(X1FNKA01, 0x06065D00) extern u8 scs_fnka01_06065D00[];
LIBSYM(X1FNKA01, 0x06065D04) extern u8 scs_fnka01_06065D04[];
LIB(X1FNKA01, 0x0605F328) void sc_fnka01_0605F328(void)
{
  char *p;
  int iVar1;
  
  p = (char *)*(*(u32 *volatile *)0x00290000);
  (*(char *volatile *)((u32)((u32)&scs_fnka01_06065D04))) = p;
  if ((((int)*p & 2U) == 0) || (((int)*p & 0x80U) != 0)) {
    (*(volatile u32 *)((u32)((u32)&scs_fnka01_06065D00))) = 0x29210c;
    (*(volatile u16 *)((u32)((u32)&scs_fnka01_06065B30))) = (*(volatile u16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)((u32)((u32)&scs_fnka01_06065D00))) = 0x60a000c;
    (*(volatile u16 *)((u32)((u32)&scs_fnka01_06065B30))) = (*(volatile u16 *)0x060A0008);
  }
  ((s32 (*)())((u32)&scs_fnka01_0605FE1C))();
  ((s32 (*)())((u32)&scs_fnka01_0605FE9C))(((u32)((u32)&scs_fnka01_06063ECC)));
  ((s32 (*)())((u32)&scs_fnka01_060604E0))((int)(char)*(volatile u16 *)(*(int *)((*(char *volatile *)((u32)((u32)&scs_fnka01_06065D04))) + 0xc) + 0xc));
  iVar1 = *(int *)((*(char *volatile *)((u32)((u32)&scs_fnka01_06065D04))) + 0xc);
  ((s32 (*)())((u32)&scs_fnka01_0605F494))((int)(char)*(volatile u16 *)(iVar1 + 6),(int)(char)*(volatile u16 *)(iVar1 + 8),
             (int)(char)*(volatile u16 *)(iVar1 + 10));
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: X1DLMA2J ---- */
extern int sc_dlma2j_0606009C(int param_1);
/* X1DLMA2J 0x0606009C: PAIR with X1DLMA_J.BIN */
LIBSYM(X1DLMA2J, 0x0605FDA8) extern u8 scs_dlma2j_0605FDA8[];
LIBSYM(X1DLMA2J, 0x0605FDD4) extern u8 scs_dlma2j_0605FDD4[];
LIBSYM(X1DLMA2J, 0x0605FE10) extern u8 scs_dlma2j_0605FE10[];
LIBSYM(X1DLMA2J, 0x0605FE90) extern u8 scs_dlma2j_0605FE90[];
LIBSYM(X1DLMA2J, 0x0605FFA8) extern u8 scs_dlma2j_0605FFA8[];
LIBSYM(X1DLMA2J, 0x0605FFD8) extern u8 scs_dlma2j_0605FFD8[];
LIBSYM(X1DLMA2J, 0x06060008) extern u8 scs_dlma2j_06060008[];
LIB(X1DLMA2J, 0x0606009C) int sc_dlma2j_0606009C(int param_1)
{
  gh_word wVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  gh_undefined4 uVar5;
  int iVar6;
  s16 *lv;
  
  iVar6 = 0x80;
  do {
    iVar2 = x002_get_unit_record(iVar6);
    if (((*(short *)(iVar2 + 0x82) == 0) && (*(char *)(iVar2 + 0x99) != '\0')) &&
       (((int)*(char *)(iVar2 + 0xf) & 0x80U) != 0)) {
      ((s32 (*)())((u32)&scs_dlma2j_0605FFD8))(iVar6);
    }
    iVar6 = iVar6 + 1;
  } while (iVar6 < 0xbc);
  iVar6 = ((s32 (*)())((u32)&scs_dlma2j_0605FDA8))();
  lv = (s16 *)MEM32(0x060545E4);
  if (((param_1 == iVar6) && (lv[0] == 0)) && (0 < lv[3])) {
    iVar6 = (int)lv[4];
    if (iVar6 < 0x80) {
      return 0;
    }
    iVar2 = x002_get_unit_record(iVar6);
    if (*(short *)(iVar2 + 0x82) < 1) {
      iVar2 = ((s32 (*)())((u32)&scs_dlma2j_0605FDD4))(MON_LEGACY((gh_undefined1 *)iVar2));
      if (iVar2 == 0) {
        return 0;
      }
      iVar3 = ((s32 (*)())((u32)&scs_dlma2j_0605FE90))();
      iVar4 = ((s32 (*)())((u32)&scs_dlma2j_06060008))(0);
      if (iVar3 <= iVar4) {
        return 0;
      }
      iVar3 = ((s32 (*)())((u32)&scs_dlma2j_0605FFA8))(iVar6);
      if (iVar3 != -1) {
        x002_cutscene_begin();
        ((s32 (*)())0x06070474)(iVar6,0);
        x022_wait(0xf);
        x022_camera_follow(iVar6,1);
        x022_actor_turn_toward(iVar6,param_1);
        x022_wait(0xf);
        uVar5 = ((s32 (*)())((u32)&scs_dlma2j_0605FE10))(iVar2);
        ((s32 (*)())(&sc_dlma2j_06060050))(iVar6,uVar5);
        x003_msg_arg_set(iVar6,1);
        (*(volatile u32 *)0x06023B04) = 0x9db;
        x022_say(-1,0x80);
        while ((*(volatile u16 *)0x060214AC) != 0) {
          s1st_wait_frames(1);
        }
        iVar2 = (*(gh_code *)0x606809c)(0);
        x003_windows_close_all();
        if (iVar2 == 0) {
          iVar2 = x022_actor_get(param_1, 0x1);
          x022_actor_walk_to(iVar6,*(int *)(iVar2 + 0xc),*(int *)(iVar2 + 0x14));
          x022_actor_wait_move(iVar6);
          x022_camera_follow(param_1,1);
          x022_actor_set_pos(iVar6,0x10000000,0x10000000);
          x003_msg_arg_set(param_1,1);
          x003_msg_arg_set(iVar6,1);
          (*(volatile u32 *)0x06023B04) = 0x9db;
          iVar2 = 0x80;
          x022_say(-1,0x80);
          wVar1 = 0x107;
        }
        else {
          x022_camera_follow(param_1,1);
          x022_actor_set_pos(iVar6,0x10000000,0x10000000);
          x003_msg_arg_set(iVar6,1);
          (*(volatile u32 *)0x06023B04) = 0x9dc;
          iVar2 = 0x80;
          x022_say(-1,0x80);
          ((s32 (*)())((u32)&scs_dlma2j_0605FFD8))(iVar6);
          wVar1 = 0x103;
        }
        s1st_sound_cmd((int)(short)wVar1);
        s1st_jingle_wait();
        s1st_wait_frames(2);
        x003_windows_close_all();
        ((s32 (*)())0x060545D8)(iVar6,iVar2);
        iVar2 = x002_get_unit_record(iVar6);
        *(gh_undefined1 *)(iVar2 + 0x99) = 0;
        iVar2 = x002_get_unit_record(iVar6);
        *(gh_undefined1 *)(iVar2 + 0x98) = 0;
        x002_cutscene_end();
        return iVar6;
      }
    }
  }
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTL337 ---- */
extern void sc_btl337_06060E2C(short param_1,short *param_2);
/* X1BTL337 0x06060E2C: PAIR with X1BTL339.BIN */
LIB(X1BTL337, 0x06060E2C) void sc_btl337_06060E2C(short param_1,short *param_2)
{
  short i;
  
  x002_get_unit_record(param_1);
  i = 0;
  do {
    param_2[i] = -1;
    i = i + 1;
  } while (i < 0x10);
  if (param_1 == 0x80) {
    param_2[7] = 0x40;
  }
  else if ((gh_ushort)(param_1 - 0x81) < 2) {
    param_2[2] = 0x40;
    param_2[5] = 0x40;
  }
  else if ((gh_ushort)(param_1 - 0x83) < 8) {
    param_2[9] = 0x40;
  }
  else {
    i = 1;
    do {
      if (i != 1) {
        param_2[i] = 0x40;
      }
      i = i + 1;
    } while (i < 10);
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTL92 ---- */
extern void sc_btl92_06061A00(void);
extern void sc_btl92_06061A94(void);
extern int sc_btl92_06061CDC(int *param_1,int *param_2,gh_undefined4 param_3,int param_4);
extern void sc_btl92_06061E14(int param_1);
extern void sc_btl92_06061E44(void);
extern void sc_btl92_06061E68(void);
/* X1BTL92 0x06061A00: PAIR with X1BTLAHL.BIN */
LIBSYM(X1BTL92, 0x06066E58) extern u8 scs_btl92_06066E58[];
LIBSYM(X1BTL92, 0x06066E64) extern u8 scs_btl92_06066E64[];
LIBSYM(X1BTL92, 0x06066E68) extern u8 scs_btl92_06066E68[];
LIB(X1BTL92, 0x06061A00) void sc_btl92_06061A00(void)
{
  ((s32 (*)())FN1ST(0x0601706C))(((u32)((u32)&scs_btl92_06066300)),0x210);
  ((s32 (*)())FN1ST(0x0601706C))(((u32)((u32)&scs_btl92_06066B50)),0xc0);
  (*(volatile u16 *)((u32)((u32)&scs_btl92_06066E58))) = 0xad75;
  (*(volatile u16 *)((u32)((u32)&scs_btl92_06066E58 + 0x2))) = 0xad75;
  (*(volatile u16 *)((u32)((u32)&scs_btl92_06066E58 + 0x4))) = 0xad75;
  (*(volatile u16 *)((u32)((u32)&scs_btl92_06066E58 + 0x6))) = 0xad75;
  (*(volatile u32 *)((u32)((u32)&scs_btl92_060646F4))) = 0;
  (*(volatile u32 *)((u32)((u32)&scs_btl92_060646F8))) = 0;
  (*(volatile u32 *)((u32)((u32)&scs_btl92_060646F8 + 0x4))) = 0;
  (*(volatile u8 *)((u32)((u32)&scs_btl92_06066E64))) = 0;
  (*(volatile u32 *)((u32)((u32)&scs_btl92_06066E68))) = 0;
  s1st_task_add(((u32)(&sc_btl92_06061E68)),0);
  s1st_task_add(((u32)(&sc_btl92_06061A94)),0x100);
  return;
}

/* X1BTL92 0x06061A94: PAIR with X1BTLAHL.BIN */
LIBSYM(X1BTL92, 0x060646F0) extern u8 scs_btl92_060646F0[];
LIBSYM(X1BTL92, 0x060662F0) extern u8 scs_btl92_060662F0[];
LIBSYM(X1BTL92, 0x06066B40) extern u8 scs_btl92_06066B40[];
LIBSYM(X1BTL92, 0x06066B44) extern u8 scs_btl92_06066B44[];
LIBSYM(X1BTL92, 0x06066B48) extern u8 scs_btl92_06066B48[];
LIB(X1BTL92, 0x06061A94) void sc_btl92_06061A94(void)
{
  u32 pipe_frame[13];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  gh_uint uVar3;
  int *piVar4;
  gh_uint *puVar5;
  int iVar6;
  
  (*(volatile u16 *)((u32)((u32)&scs_btl92_060646F8 + 0xE))) = 0xabde;
  ((s32 (*)())0x06015676)();
  iVar6 = 0;
  s1st_slLookAt(0x6023ae0,0x6023ad0,(int)(*(volatile s16 *)0x06023A1C));
  piVar4 = (int *)((u32)((u32)&scs_btl92_06066300));
  puVar5 = (gh_uint *)&(*(volatile s32 *)((u32)((u32)&scs_btl92_06066300 + 0x10)));
  do {
    if (*piVar4 != 0) {
      ((s32 (*)())0x06015676)();
      s1st_slTranslate((*(volatile u32 *)((u32)((u32)&scs_btl92_06066B40))),(*(volatile u32 *)((u32)((u32)&scs_btl92_06066B44))),(*(volatile u32 *)((u32)((u32)&scs_btl92_06066B48))));
      ((s32 (*)())0x06009ADC)((int)(*(volatile s16 *)((u32)((u32)&scs_btl92_060646F0))));
      s1st_slTranslate(-(*(volatile u32 *)((u32)((u32)&scs_btl92_06066B40))),-(*(volatile u32 *)((u32)((u32)&scs_btl92_06066B44))),-(*(volatile u32 *)((u32)((u32)&scs_btl92_06066B48))));
      s1st_slTranslate(*piVar4,piVar4[1] + (*(volatile u32 *)((u32)((u32)&scs_btl92_060662F0))),piVar4[2]);
      iVar1 = s1st_rand16();
      ((s32 (*)())0x06009A64)((int)(short)iVar1);
      iVar1 = s1st_rand16();
      ((s32 (*)())0x06009ADC)((int)(short)iVar1);
      s1st_slCalcPoint(0,0,piVar4[3],(int)((gh_undefined1 *)((u8 *)pipe_frame + 0x0)));
      ((s32 (*)())0x06015650)();
      (*(int *)((u8 *)pipe_frame + 0x4)) = (*(int *)((u8 *)pipe_frame + 0x4)) - ((int)(*puVar5 + (gh_uint)((*puVar5 & 0x80000000) != 0)) >> 1);
      iVar1 = ((s32 (*)())FN1ST(0x0600C9F4))((int)((gh_undefined1 *)((u8 *)pipe_frame + 0x0)),(int)(piVar4 + 5));
      piVar4[9] = iVar1;
      (*(int *)((u8 *)pipe_frame + 0x4)) = (*(int *)((u8 *)pipe_frame + 0x4)) + *puVar5;
      ((s32 (*)())FN1ST(0x0600C9F4))((int)((gh_undefined1 *)((u8 *)pipe_frame + 0x0)),(int)(piVar4 + 7));
    }
    iVar6 = iVar6 + 1;
    puVar5 = puVar5 + 0xb;
    piVar4 = piVar4 + 0xb;
  } while (iVar6 < 0x30);
  iVar6 = 0;
  ((s32 (*)())0x06015650)();
  piVar4 = (int *)((u32)((u32)&scs_btl92_06066B50));
  do {
    iVar1 = *piVar4;
    if ((((iVar1 != 0) && (0 < *(int *)(iVar1 + 0x24))) && (iVar2 = piVar4[1], iVar2 != 0)) &&
       (0 < *(int *)(iVar2 + 0x24))) {
      (*(volatile u16 *)((u32)((u32)&scs_btl92_060646F8 + 0x14))) = (gh_undefined2)*(gh_undefined4 *)(iVar1 + 0x14);
      (*(volatile u16 *)((u32)((u32)&scs_btl92_060646F8 + 0x16))) = (gh_undefined2)*(gh_undefined4 *)(iVar1 + 0x18);
      (*(volatile u16 *)((u32)((u32)&scs_btl92_060646F8 + 0x18))) = (short)*(gh_undefined4 *)(iVar2 + 0x14) + -10;
      (*(volatile u16 *)((u32)((u32)&scs_btl92_060646F8 + 0x1A))) = (gh_undefined2)*(gh_undefined4 *)(iVar2 + 0x18);
      (*(volatile u16 *)((u32)((u32)&scs_btl92_060646F8 + 0x1C))) = (short)*(gh_undefined4 *)(iVar2 + 0x1c) + 10;
      (*(volatile u16 *)((u32)((u32)&scs_btl92_060646F8 + 0x1E))) = (gh_undefined2)*(gh_undefined4 *)(iVar2 + 0x20);
      (*(volatile u16 *)((u32)((u32)&scs_btl92_060646F8 + 0x20))) = (gh_undefined2)*(gh_undefined4 *)(iVar1 + 0x1c);
      (*(volatile u16 *)((u32)((u32)&scs_btl92_060646F8 + 0x22))) = (gh_undefined2)*(gh_undefined4 *)(iVar1 + 0x20);
      uVar3 = *(int *)(iVar1 + 0x24) + *(int *)(iVar2 + 0x24);
      ((s32 (*)())FN1ST(0x06005544))(((u32)((u32)&scs_btl92_060646F8 + 0x8)),((int)(uVar3 + ((uVar3 & 0x80000000) != 0)) >> 1) + 0x800000);
    }
    iVar6 = iVar6 + 1;
    piVar4 = piVar4 + 4;
  } while (iVar6 < 0x30);
  (*(volatile s16 *)((u32)((u32)&scs_btl92_060646F0))) = (*(volatile s16 *)((u32)((u32)&scs_btl92_060646F0))) + 0x4700;
  return;
}

/* X1BTL92 0x06061CDC: PAIR with X1BTLAHL.BIN */
LIBSYM(X1BTL92, 0x06066B40) extern u8 scs_btl92_06066B40[];
LIBSYM(X1BTL92, 0x06066E68) extern u8 scs_btl92_06066E68[];
LIB(X1BTL92, 0x06061CDC) int sc_btl92_06061CDC(int *param_1,int *param_2,gh_undefined4 param_3,int param_4)
{
  int *piVar1;
  gh_undefined4 *puVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int a1;
  int iVar10;
  int *piVar11;
  
  (*(volatile s32 *)((u32)((u32)&scs_btl92_060646F8 + 0x4))) = (*(volatile s32 *)((u32)((u32)&scs_btl92_060646F8 + 0x4))) + 1;
  if (200 < (*(volatile s32 *)((u32)((u32)&scs_btl92_060646F8 + 0x4)))) {
    (*(volatile s32 *)((u32)((u32)&scs_btl92_060646F8 + 0x4))) = 0;
  }
  (*(volatile u32 *)((u32)((u32)&scs_btl92_06066B40))) = *param_1;
  (*(volatile u32 *)((u32)((u32)&scs_btl92_06066B40 + 0x4))) = param_1[1];
  (*(volatile u32 *)((u32)((u32)&scs_btl92_06066B40 + 0x8))) = param_1[2];
  iVar7 = *param_2;
  iVar3 = *param_1;
  iVar8 = param_2[1];
  iVar4 = param_1[1];
  iVar10 = 0;
  iVar9 = param_2[2];
  iVar5 = param_1[2];
  piVar11 = (int *)0x0;
  (*(volatile u32 *)((u32)((u32)&scs_btl92_06066E68))) = param_3;
  do {
    piVar1 = (int *)((s32 (*)())(&sc_btl92_06061C74))();
    iVar6 = iVar10 * 0x100 + -0x80;
    iVar6 = s1st___sdivsi3((iVar6 * iVar6 + -0x4000) * param_4 * 4,1);
    piVar1[3] = iVar6;
    a1 = 1;
    iVar6 = s1st___sdivsi3((iVar7 - iVar3) * iVar10,1);
    *piVar1 = *param_1 + iVar6;
    iVar6 = s1st___sdivsi3((iVar8 - iVar4) * iVar10,a1);
    piVar1[1] = (param_1[1] + iVar6) - piVar1[3];
    iVar6 = s1st___sdivsi3((iVar9 - iVar5) * iVar10,a1);
    piVar1[2] = param_1[2] + iVar6;
    piVar1[4] = 0x20000;
    if ((iVar10 == 0) || (iVar10 == 1)) {
      piVar1[10] = -10;
    }
    else {
      piVar1[10] = iVar10;
    }
    if ((piVar11 != (int *)0x0) && (piVar1 != (int *)0x0)) {
      puVar2 = (gh_undefined4 *)((s32 (*)())(&sc_btl92_06061CA8))();
      if (puVar2 != (gh_undefined4 *)0x0) {
        *puVar2 = piVar11;
        puVar2[1] = piVar1;
        puVar2[3] = (*(volatile s32 *)((u32)((u32)&scs_btl92_060646F8 + 0x4)));
      }
    }
    iVar10 = iVar10 + 1;
    piVar11 = piVar1;
  } while (iVar10 < 2);
  return (*(volatile s32 *)((u32)((u32)&scs_btl92_060646F8 + 0x4)));
}

/* X1BTL92 0x06061E14: PAIR with X1BTLAHL.BIN */
LIB(X1BTL92, 0x06061E14) void sc_btl92_06061E14(int param_1)
{
  gh_undefined4 *puVar1;
  int iVar2;
  
  puVar1 = (gh_undefined4 *)((u32)((u32)&scs_btl92_06066B50));
  iVar2 = 0;
  do {
    if (puVar1[3] == param_1) {
      if ((gh_undefined4 *)*puVar1 != (gh_undefined4 *)0x0) {
        *(gh_undefined4 *)*puVar1 = 0;
      }
      if ((gh_undefined4 *)puVar1[1] != (gh_undefined4 *)0x0) {
        *(gh_undefined4 *)puVar1[1] = 0;
      }
      *puVar1 = 0;
    }
    iVar2 = iVar2 + 1;
    puVar1 = puVar1 + 4;
  } while (iVar2 < 0x30);
  return;
}

/* X1BTL92 0x06061E44: PAIR with X1BTLAHL.BIN */
LIB(X1BTL92, 0x06061E44) void sc_btl92_06061E44(void)
{
  s1st_task_remove(((u32)(&sc_btl92_06061A94)));
  s1st_task_remove(((u32)(&sc_btl92_06061E68)));
  return;
}

/* X1BTL92 0x06061E68: PAIR with X1BTLAHL.BIN */
LIBSYM(X1BTL92, 0x06066E64) extern u8 scs_btl92_06066E64[];
LIB(X1BTL92, 0x06061E68) void sc_btl92_06061E68(void)
{
  if ((*(volatile u8 *)((u32)((u32)&scs_btl92_06066E64))) < 0xf) {
    (*(volatile u16 *)((u32)((u32)&scs_btl92_060646F8 + 0xE))) = 0xabde;
  }
  else if ((*(volatile u8 *)((u32)((u32)&scs_btl92_06066E64))) < 0x1e) {
    (*(volatile u16 *)((u32)((u32)&scs_btl92_060646F8 + 0xE))) = 0xffff;
  }
  else {
    (*(volatile u8 *)((u32)((u32)&scs_btl92_06066E64))) = 0;
  }
  (*(volatile u8 *)((u32)((u32)&scs_btl92_06066E64))) = (*(volatile u8 *)((u32)((u32)&scs_btl92_06066E64))) + 1;
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: X1BORO ---- */
extern void sc_boro_060600BC(void);
extern void sc_boro_0606037C(void);
extern int sc_boro_0606045C(void);
extern void sc_boro_060615B0(gh_ushort *param_1);
extern gh_undefined4 sc_boro_060616B4(short param_1,short param_2,short param_3,short param_4,short param_5,short param_6);
extern void sc_boro_06061DF4(short *param_1);
/* X1BTL399 0x0605E4EC: PAIR with X1YSKI00.BIN */
LIBSYM(X1BTL399, 0x0605E618) extern u8 scs_btl399_0605E618[];
LIBSYM(X1BTL399, 0x0605F010) extern u8 scs_btl399_0605F010[];
LIBSYM(X1BTL399, 0x0605F090) extern u8 scs_btl399_0605F090[];
LIBSYM(X1BTL399, 0x06061BD4) extern u8 scs_btl399_06061BD4[];
LIBSYM(X1BTL399, 0x06061C10) extern u8 scs_btl399_06061C10[];
LIBSYM(X1BTL399, 0x06065460) extern u8 scs_btl399_06065460[];
LIBSYM(X1BTL399, 0x06065464) extern u8 scs_btl399_06065464[];
LIBSYM(X1BTL399, 0x06065468) extern u8 scs_btl399_06065468[];
LIB(X1BTL399, 0x0605E4EC) void sc_btl399_0605E4EC(void)
{
  gh_dword *pdVar1;
  gh_undefined4 pipe_r0;
  
  (*(char *volatile *)((u32)((u32)&scs_btl399_06065468))) = (char *)*(*(u32 *volatile *)0x00290000);
  if ((((int)*(*(char *volatile *)((u32)((u32)&scs_btl399_06065468))) & 2U) == 0) || (((int)*(*(char *volatile *)((u32)((u32)&scs_btl399_06065468))) & 0x80U) != 0)) {
    (*(volatile u32 *)((u32)((u32)&scs_btl399_06065464))) = 0x29210c;
    (*(volatile u16 *)((u32)((u32)&scs_btl399_06065460))) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)((u32)((u32)&scs_btl399_06065464))) = 0x60a000c;
    (*(volatile u16 *)((u32)((u32)&scs_btl399_06065460))) = (*(volatile s16 *)0x060A0008);
  }
  ((s32 (*)())((u32)&scs_btl399_0605F010))();
  ((s32 (*)())((u32)&scs_btl399_0605F090))(((u32)((u32)&scs_btl399_06061BD4)));
  ((s32 (*)())FN1ST(0x0600CD5C))(1);
  ((s32 (*)())FN1ST(0x06009D0C))(5,3);
  ((s32 (*)())FN1ST(0x0600DEC0))(0x10);
  ((s32 (*)())FN1ST(0x0600E590))(0x52);
  s1st_set_sys_byte(5,0xb);
  pdVar1 = (gh_dword *)((s32 (*)())0x06043E5C)();
  *(gh_undefined2 *)(pdVar1 + 3) = 0xffd8;
  pdVar1[2] = 0x2000000;
  pdVar1[1] = 0xff900000;
  *pdVar1 = 0xff5c0000;
  ((s32 (*)())((u32)&scs_btl399_0605E618))(0x624,0xc0000);
  pipe_r0 = ((s32 (*)())((s32 (*)())0x06043D24))(((u32)((u32)&scs_btl399_06061C10)));
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: X1BTL304 ---- */
extern void sc_btl304_0605EE40(void);
extern void sc_btl304_0605EEA4(void);
extern void sc_btl304_0605EEFC(void);
extern void sc_btl304_0605F150(char param_1);
extern void sc_btl304_06060624(void);
extern gh_undefined4 sc_btl304_06061CBC(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6);
extern int sc_btl304_06061DA4(gh_undefined4 param_1,gh_undefined4 param_2,gh_undefined4 param_3,gh_undefined4 param_4);
extern void sc_btl304_06061DF4(void);
extern s32 sc_first_slot(void);
extern gh_undefined4 sc_btl304_06062834(short param_1);
extern int sc_btl304_06062848(short param_1,short param_2,short param_3);
/* X1BTL304 0x0605EE40: PAIR with X1BTL328.BIN */
LIBSYM(X1BTL304, 0x060603F0) extern u8 scs_btl304_060603F0[];
LIBSYM(X1BTL304, 0x06065EF8) extern u8 scs_btl304_06065EF8[];
LIB(X1BTL304, 0x0605EE40) void sc_btl304_0605EE40(void)
{
  int iVar1;
  int iVar2;
  
  iVar1 = ((s32 (*)())((u32)&scs_btl304_060603F0))(0x4000);
  iVar2 = ((s32 (*)())FN1ST(0x060057E0))((int)(*(volatile s16 *)((u32)((u32)&scs_btl304_06065EF8))));
  if (iVar2 < 0) {
    iVar2 = iVar2 + 3;
  }
  *(int *)(iVar1 + 0x10) = *(int *)(iVar1 + 0x10) + (iVar2 >> 2);
  iVar1 = ((s32 (*)())((u32)&scs_btl304_060603F0))(0x4000);
  *(gh_dword *)(iVar1 + 0x40) = 0x80000000;
  (*(volatile s16 *)((u32)((u32)&scs_btl304_06065EF8))) = (*(volatile s16 *)((u32)((u32)&scs_btl304_06065EF8))) + 0x200;
  return;
}

/* X1BTL304 0x0605EEA4: PAIR with X1BTL328.BIN */
LIBSYM(X1BTL304, 0x06065FA0) extern u8 scs_btl304_06065FA0[];
LIBSYM(X1BTL304, 0x06065FC0) extern u8 scs_btl304_06065FC0[];
LIB(X1BTL304, 0x0605EEA4) void sc_btl304_0605EEA4(void)
{
  int a0;
  
  a0 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)((u32)((u32)&scs_btl304_06065FA0))) = s1st_vdp1_slot_alloc(a0,8,8,2,0x60b0000,0);
  (*(volatile u16 *)((u32)((u32)&scs_btl304_06065FC0))) = 0x801f;
  (*(volatile u16 *)((u32)((u32)&scs_btl304_06065FC0 + 0x2))) = 0x801f;
  (*(volatile u16 *)((u32)((u32)&scs_btl304_06065FC0 + 0x4))) = 0x801f;
  (*(volatile u16 *)((u32)((u32)&scs_btl304_06065FC0 + 0x6))) = 0x801f;
  return;
}

/* X1BTL304 0x0605EEFC: PAIR with X1BTL328.BIN */
LIBSYM(X1BTL304, 0x060639BA) extern u8 scs_btl304_060639BA[];
LIBSYM(X1BTL304, 0x060639BC) extern u8 scs_btl304_060639BC[];
LIBSYM(X1BTL304, 0x06065EFA) extern u8 scs_btl304_06065EFA[];
LIBSYM(X1BTL304, 0x06065FA4) extern u8 scs_btl304_06065FA4[];
LIBSYM(X1BTL304, 0x06065FC0) extern u8 scs_btl304_06065FC0[];
LIB(X1BTL304, 0x0605EEFC) void sc_btl304_0605EEFC(void)
{
  int iVar1;
  short sVar2;
  
  iVar1 = (int)(*(volatile s8 *)((u32)((u32)&scs_btl304_06065FA4)));
  if (iVar1 == -1) {
    (*(volatile s16 *)((u32)((u32)&scs_btl304_06065EFA))) = 0;
    (*(volatile s16 *)((u32)((u32)&scs_btl304_060639BA))) = 0;
  }
  else if (iVar1 < 0) {
    if (iVar1 == -2) {
      if ((*(volatile s8 *)((u32)((u32)&scs_btl304_060639BC))) == '\0') {
        iVar1 = s1st_rand_n(100);
        if (iVar1 < 0x32) {
          (*(volatile s16 *)((u32)((u32)&scs_btl304_06065EFA))) = 0x1f;
          ((s32 (*)())s1st_sound_cmd)(0x25b);
        }
        else {
          (*(volatile s16 *)((u32)((u32)&scs_btl304_06065EFA))) = 0;
        }
      }
      (*(volatile s8 *)((u32)((u32)&scs_btl304_060639BC))) = (*(volatile s8 *)((u32)((u32)&scs_btl304_060639BC))) + '\x01';
      if ('\x02' < (*(volatile s8 *)((u32)((u32)&scs_btl304_060639BC)))) {
        (*(volatile s8 *)((u32)((u32)&scs_btl304_060639BC))) = '\0';
      }
    }
  }
  else if (iVar1 == 1) {
    (*(volatile s8 *)((u32)((u32)&scs_btl304_060639BC))) = '\0';
    iVar1 = ((s32 (*)())FN1ST(0x060057E0))((int)(*(volatile s16 *)((u32)((u32)&scs_btl304_060639BA))));
    if (iVar1 < 0) {
      iVar1 = iVar1 + 0x1fff;
    }
    sVar2 = (short)(iVar1 / 0x2000);
    (*(volatile s16 *)((u32)((u32)&scs_btl304_06065EFA))) = sVar2 + 0x18;
    (*(volatile s16 *)((u32)((u32)&scs_btl304_060639BA))) = (*(volatile s16 *)((u32)((u32)&scs_btl304_060639BA))) + 0x5b0;
  }
  (*(volatile u16 *)((u32)((u32)&scs_btl304_06065FC0))) = (*(volatile s16 *)((u32)((u32)&scs_btl304_06065EFA))) | 0x8000;
  (*(volatile u16 *)((u32)((u32)&scs_btl304_06065FC0 + 0x2))) = (*(volatile u16 *)((u32)((u32)&scs_btl304_06065FC0)));
  (*(volatile u16 *)((u32)((u32)&scs_btl304_06065FC0 + 0x4))) = (*(volatile u16 *)((u32)((u32)&scs_btl304_06065FC0)));
  (*(volatile u16 *)((u32)((u32)&scs_btl304_06065FC0 + 0x6))) = (*(volatile u16 *)((u32)((u32)&scs_btl304_06065FC0)));
}

/* X1BTL304 0x0605F150: PAIR with X1BTL328.BIN */
LIBSYM(X1BTL304, 0x060603F0) extern u8 scs_btl304_060603F0[];
LIBSYM(X1BTL304, 0x06065F00) extern u8 scs_btl304_06065F00[];
LIB(X1BTL304, 0x0605F150) void sc_btl304_0605F150(char param_1)
{
  int iVar1;
  gh_uint uVar2;
  int iVar3;
  
  iVar3 = 0;
  iVar1 = ((s32 (*)())((u32)&scs_btl304_060603F0))(0x4000);
  if (iVar1 != 0) {
    (*(volatile u32 *)((u32)((u32)&scs_btl304_06065F00))) = *(int *)(iVar1 + 0xc);
    (*(volatile u32 *)((u32)((u32)&scs_btl304_06065F00 + 0x4))) = *(gh_undefined4 *)(iVar1 + 0x10);
    (*(volatile u32 *)((u32)((u32)&scs_btl304_06065F00 + 0x8))) = *(int *)(iVar1 + 0x14);
    do {
      while( 1 ) {
        iVar3 = iVar3 + 1;
        uVar2 = s1st_rand16();
        uVar2 = (uVar2 + ((int)uVar2 / 100 + ((int)uVar2 >> 0x1f) +
                         (gh_uint)((uVar2 & 0x80000000) != 0)) * -100) - 200;
        *(gh_uint *)(iVar1 + 0xc) =
             (*(volatile u32 *)((u32)((u32)&scs_btl304_06065F00))) +
             ((int)uVar2 / 0x32 + ((int)uVar2 >> 0x1f) + (gh_uint)((uVar2 & 0x80000000) != 0)) *
             0x10000;
        *(gh_undefined4 *)(iVar1 + 0x10) = (*(volatile u32 *)((u32)((u32)&scs_btl304_06065F00 + 0x4)));
        uVar2 = s1st_rand16();
        uVar2 = (uVar2 + ((int)uVar2 / 100 + ((int)uVar2 >> 0x1f) +
                         (gh_uint)((uVar2 & 0x80000000) != 0)) * -100) - 200;
        *(gh_uint *)(iVar1 + 0x14) =
             (*(volatile u32 *)((u32)((u32)&scs_btl304_06065F00 + 0x8))) +
             ((int)uVar2 / 0x32 + ((int)uVar2 >> 0x1f) + (gh_uint)((uVar2 & 0x80000000) != 0)) *
             0x10000;
        *(gh_dword *)(iVar1 + 0x3c) = 0x80000000;
        *(gh_dword *)(iVar1 + 0x40) = 0x80000000;
        *(gh_dword *)(iVar1 + 0x44) = 0x80000000;
        s1st_wait_frames(1);
        if (param_1 != '\0') break;
        if (0x5a < iVar3) goto LAB_0605f236;
      }
    } while (iVar3 < 0x1f);
LAB_0605f236:
    *(int *)(iVar1 + 0xc) = (*(volatile u32 *)((u32)((u32)&scs_btl304_06065F00)));
    *(gh_undefined4 *)(iVar1 + 0x10) = (*(volatile u32 *)((u32)((u32)&scs_btl304_06065F00 + 0x4)));
    *(int *)(iVar1 + 0x14) = (*(volatile u32 *)((u32)((u32)&scs_btl304_06065F00 + 0x8)));
    *(gh_dword *)(iVar1 + 0x3c) = 0x80000000;
    *(gh_dword *)(iVar1 + 0x40) = 0x80000000;
    *(gh_dword *)(iVar1 + 0x44) = 0x80000000;
    s1st_wait_frames(1);
  }
  return;
}

/* X1BTL304 0x06060624: PAIR with X1DESUTO.BIN */
LIBSYM(X1BTL304, 0x0606005C) extern u8 scs_btl304_0606005C[];
LIBSYM(X1BTL304, 0x060600DC) extern u8 scs_btl304_060600DC[];
LIBSYM(X1BTL304, 0x06063BA4) extern u8 scs_btl304_06063BA4[];
LIBSYM(X1BTL304, 0x06066020) extern u8 scs_btl304_06066020[];
LIBSYM(X1BTL304, 0x06066024) extern u8 scs_btl304_06066024[];
LIBSYM(X1BTL304, 0x06066028) extern u8 scs_btl304_06066028[];
LIB(X1BTL304, 0x06060624) void sc_btl304_06060624(void)
{
  gh_undefined4 uVar1;
  
  (*(char *volatile *)((u32)((u32)&scs_btl304_06066028))) = (char *)*(*(u32 *volatile *)0x00290000);
  if ((((int)*(*(char *volatile *)((u32)((u32)&scs_btl304_06066028))) & 2U) == 0) || (((int)*(*(char *volatile *)((u32)((u32)&scs_btl304_06066028))) & 0x80U) != 0)) {
    (*(volatile u32 *)((u32)((u32)&scs_btl304_06066024))) = 0x29210c;
    (*(volatile u16 *)((u32)((u32)&scs_btl304_06066020))) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)((u32)((u32)&scs_btl304_06066024))) = 0x60a000c;
    (*(volatile u16 *)((u32)((u32)&scs_btl304_06066020))) = (*(volatile s16 *)0x060A0008);
  }
  ((s32 (*)())((u32)&scs_btl304_0606005C))();
  uVar1 = ((s32 (*)())((u32)&scs_btl304_060600DC))(((u32)((u32)&scs_btl304_06063BA4)));
  return;
}

/* X1BTL304 0x06061CBC: LIB, 3 files */
LIB(X1BTL304, 0x06061CBC) gh_undefined4 sc_btl304_06061CBC(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6)
{
  short *psVar1;
  short *psVar2;
  int iVar3;
  int iVar4;
  
  if (((param_2 == -1) || (param_1 == param_2)) &&
     ((iVar4 = (int)*(*(s16 *volatile *)0x060545E4), param_3 == -1 || (iVar4 == param_3)))) {
    psVar2 = (*(s16 *volatile *)0x060545E4);
    for (iVar3 = 0; iVar3 < (*(s16 *volatile *)0x060545E4)[3]; iVar3 = iVar3 + 1) {
      psVar1 = psVar2 + 4;
      psVar2 = psVar2 + 1;
      if (*psVar1 == param_6) {
        if (iVar4 == 1) {
          if ((param_4 != -1) && ((*(s16 *volatile *)0x060545E4)[1] != param_4)) {
            return 0;
          }
          if ((param_5 != -1) && ((*(s16 *volatile *)0x060545E4)[2] != param_5)) {
            return 0;
          }
        }
        if (iVar4 == 2) {
          s1st_debug_print_dec((int)(*(s16 *volatile *)0x060545E4)[2],10,10);
          s1st_debug_print_dec(param_4,10,0xb);
          if ((param_4 != -1) && ((*(s16 *volatile *)0x060545E4)[2] != param_4)) {
            return 0;
          }
        }
        if (iVar4 != 3) {
          return 1;
        }
        if (param_4 != -1) {
          if ((*(s16 *volatile *)0x060545E4)[2] != param_4) {
            return 0;
          }
          return 1;
        }
        return 1;
      }
    }
  }
  return 0;
}

/* X1BTL304 0x06061DA4: PAIR with X1DESUTO.BIN */
LIBSYM(X1BTL304, 0x06066A30) extern u8 scs_btl304_06066A30[];
LIBSYM(X1BTL304, 0x06066A3C) extern u8 scs_btl304_06066A3C[];
LIBSYM(X1BTL304, 0x06066A40) extern u8 scs_btl304_06066A40[];
LIBSYM(X1BTL304, 0x06067A40) extern u8 scs_btl304_06067A40[];
LIB(X1BTL304, 0x06061DA4) int sc_btl304_06061DA4(gh_undefined4 param_1,gh_undefined4 param_2,gh_undefined4 param_3,gh_undefined4 param_4)
{
  gh_dword dVar1;
  int iVar2;
  
  iVar2 = 0;
  dVar1 = ((u32)((u32)&scs_btl304_06066A40));
  do {
    *(gh_undefined4 *)(dVar1 + 0x3c) = 0;
    iVar2 = iVar2 + 1;
    dVar1 = dVar1 + 0x40;
  } while (iVar2 < 0x40);
  (*(volatile u8 *)((u32)((u32)&scs_btl304_06066A3C))) = 0;
  (*(volatile u32 *)((u32)((u32)&scs_btl304_06066A30))) = param_1;
  (*(volatile u32 *)((u32)((u32)&scs_btl304_06066A30 + 0x4))) = param_2;
  (*(volatile u32 *)((u32)((u32)&scs_btl304_06066A30 + 0x8))) = param_3;
  (*(volatile u32 *)((u32)((u32)&scs_btl304_06067A40))) = param_4;
  iVar2 = s1st_task_add(((u32)(&sc_btl304_06061DF4)),0x100);
  return iVar2;
}

/* X1BTL304 0x06061DF4: PAIR with X1DESUTO.BIN */
LIBSYM(X1BTL304, 0x06063E30) extern u8 scs_btl304_06063E30[];
LIBSYM(X1BTL304, 0x06063E32) extern u8 scs_btl304_06063E32[];
LIBSYM(X1BTL304, 0x06063E38) extern u8 scs_btl304_06063E38[];
LIBSYM(X1BTL304, 0x06066A30) extern u8 scs_btl304_06066A30[];
LIBSYM(X1BTL304, 0x06066A34) extern u8 scs_btl304_06066A34[];
LIBSYM(X1BTL304, 0x06066A38) extern u8 scs_btl304_06066A38[];
LIBSYM(X1BTL304, 0x06066A3C) extern u8 scs_btl304_06066A3C[];
LIBSYM(X1BTL304, 0x06066A40) extern u8 scs_btl304_06066A40[];
LIBSYM(X1BTL304, 0x06067A40) extern u8 scs_btl304_06067A40[];
LIB(X1BTL304, 0x06061DF4) void sc_btl304_06061DF4(void)
{
  u32 pipe_frame[5];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  gh_undefined4 uVar3;
  int a0;
  int iVar4;
  int *piVar5;
  gh_ushort uVar6;
  short sVar7;
  gh_ulonglong uVar8;
  
  (*(int *)((u8 *)pipe_frame + 0xC)) = 0;
  ((s32 (*)())0x06015676)();
  s1st_slLookAt(0x6023ae0,0x6023ad0,(int)(*(volatile s16 *)0x06023A1C));
  iVar1 = ((s32 (*)())FN1ST(0x0600C91C))(((u32)((u32)&scs_btl304_06066A30)),0x4000000);
  if (-1 < iVar1) {
    iVar1 = 0;
    (*(int *)((u8 *)pipe_frame + 0xC)) = 1;
    if ((*(volatile s8 *)((u32)((u32)&scs_btl304_06066A3C))) == '\x01') {
      iVar4 = 0;
      do {
        if ((*(int *)(((u8 *)((u32)((u32)&scs_btl304_06066A40 + 0x3C))) + iVar4) == 0) && (iVar2 = s1st_rand_n(100), iVar2 < 0x14)) {
          iVar1 = s1st_rand16();
          iVar2 = iVar1 / 0x168;
          a0 = (int)(short)(((iVar1 - iVar2 * 0x168) * 0x10000) / 0x168);
          iVar1 = (*(volatile s32 *)((u32)((u32)&scs_btl304_06067A40)));
          iVar2 = ((s32 (*)())FN1ST(0x060057E0))(a0);
          iVar1 = s1st_slMulFX(iVar2,iVar1);
          *(int *)(iVar4 + ((u32)((u32)&scs_btl304_06066A40))) = iVar1;
          *(gh_undefined4 *)(iVar4 + ((u32)((u32)&scs_btl304_06066A40 + 0x4))) = 0;
          iVar1 = (*(volatile s32 *)((u32)((u32)&scs_btl304_06067A40)));
          iVar2 = ((s32 (*)())FN1ST(0x06005804))((s16)(a0));
          iVar1 = s1st_slMulFX(iVar2,iVar1);
          *(int *)(iVar4 + ((u32)((u32)&scs_btl304_06066A40 + 0x8))) = iVar1;
          *(gh_undefined4 *)(iVar4 + ((u32)((u32)&scs_btl304_06066A40 + 0x18))) = 0;
          *(int *)(iVar4 + ((u32)((u32)&scs_btl304_06066A40 + 0xC))) = *(int *)(iVar4 + ((u32)((u32)&scs_btl304_06066A40)));
          *(gh_undefined4 *)(iVar4 + ((u32)((u32)&scs_btl304_06066A40 + 0x1C))) = 0;
          *(gh_undefined4 *)(iVar4 + ((u32)((u32)&scs_btl304_06066A40 + 0x10))) = *(gh_undefined4 *)(iVar4 + ((u32)((u32)&scs_btl304_06066A40 + 0x4)));
          *(gh_undefined4 *)(iVar4 + ((u32)((u32)&scs_btl304_06066A40 + 0x20))) = 0;
          *(gh_undefined4 *)(iVar4 + ((u32)((u32)&scs_btl304_06066A40 + 0x14))) = *(gh_undefined4 *)(iVar4 + ((u32)((u32)&scs_btl304_06066A40 + 0x8)));
          *(gh_undefined4 *)(((u8 *)((u32)((u32)&scs_btl304_06066A40 + 0x3C))) + iVar4) = 1;
          break;
        }
        iVar1 = iVar1 + 1;
        iVar4 = iVar4 + 0x40;
      } while (iVar1 < 0x40);
    }
    iVar1 = 0;
    (*(int *)((u8 *)pipe_frame + 0x10)) = 0;
    do {
      iVar4 = (*(int *)((u8 *)pipe_frame + 0x10));
      piVar5 = (int *)((*(int *)((u8 *)pipe_frame + 0x10)) + ((u32)((u32)&scs_btl304_06066A40)));
      iVar2 = *(int *)(((u8 *)((u32)((u32)&scs_btl304_06066A40 + 0x3C))) + (*(int *)((u8 *)pipe_frame + 0x10)));
      if (iVar2 != 0) {
        iVar2 = s1st_slDivFX(0x38400000,(iVar2 * iVar2 + iVar2 * 0x3c) * 0x10000);
        *(int *)(iVar4 + ((u32)((u32)&scs_btl304_06066A40 + 0x1C))) = *(int *)(iVar4 + ((u32)((u32)&scs_btl304_06066A40 + 0x1C))) - iVar2;
        ((s32 (*)())0x06015676)();
        s1st_slLookAt(0x6023ae0,0x6023ad0,(int)(*(volatile s16 *)0x06023A1C));
        iVar2 = *(int *)(iVar4 + ((u32)((u32)&scs_btl304_06066A40 + 0x4))) + *(int *)(iVar4 + ((u32)((u32)&scs_btl304_06066A40 + 0x1C)));
        *(int *)(iVar4 + ((u32)((u32)&scs_btl304_06066A40 + 0x4))) = iVar2;
        if (iVar2 < (int)0xff7c0000) {
          *(gh_dword *)(iVar4 + ((u32)((u32)&scs_btl304_06066A40 + 0x4))) = 0xff7c0000;
        }
        ((s32 (*)())0x06015676)();
        s1st_slTranslate((*(volatile u32 *)((u32)((u32)&scs_btl304_06066A30))),(*(volatile u32 *)((u32)((u32)&scs_btl304_06066A34))),(*(volatile u32 *)((u32)((u32)&scs_btl304_06066A38))));
        ((s32 (*)())0x06009ADC)((int)(*(volatile s16 *)((u32)((u32)&scs_btl304_06063E30))));
        s1st_slCalcPoint(*piVar5,*(int *)(iVar4 + ((u32)((u32)&scs_btl304_06066A40 + 0x4))),*(int *)(iVar4 + ((u32)((u32)&scs_btl304_06066A40 + 0x8))),
                         (int)((gh_undefined1 *)((u8 *)pipe_frame + 0x0)));
        ((s32 (*)())0x06015650)();
        iVar2 = ((s32 (*)())FN1ST(0x0600C9F4))((int)((gh_undefined1 *)((u8 *)pipe_frame + 0x0)),iVar4 + ((u32)((u32)&scs_btl304_06066A40 + 0x24)));
        *(int *)(iVar4 + ((u32)((u32)&scs_btl304_06066A40 + 0x34))) = iVar2;
        iVar2 = s1st_slMulFX(*(int *)(iVar4 + ((u32)((u32)&scs_btl304_06066A40 + 0x1C))),0x14ccc);
        iVar2 = *(int *)(iVar4 + ((u32)((u32)&scs_btl304_06066A40 + 0x10))) + iVar2;
        *(int *)(iVar4 + ((u32)((u32)&scs_btl304_06066A40 + 0x10))) = iVar2;
        if (iVar2 < (int)0xff7c0000) {
          *(gh_dword *)(iVar4 + ((u32)((u32)&scs_btl304_06066A40 + 0x10))) = 0xff7c0000;
        }
        ((s32 (*)())0x06015676)();
        s1st_slTranslate((*(volatile u32 *)((u32)((u32)&scs_btl304_06066A30))),(*(volatile u32 *)((u32)((u32)&scs_btl304_06066A34))),(*(volatile u32 *)((u32)((u32)&scs_btl304_06066A38))));
        ((s32 (*)())0x06009ADC)((int)(*(volatile s16 *)((u32)((u32)&scs_btl304_06063E30))));
        s1st_slCalcPoint(*(int *)(iVar4 + ((u32)((u32)&scs_btl304_06066A40 + 0xC))),*(int *)(iVar4 + ((u32)((u32)&scs_btl304_06066A40 + 0x10))),
                         *(int *)(iVar4 + ((u32)((u32)&scs_btl304_06066A40 + 0x14))),(int)((gh_undefined1 *)((u8 *)pipe_frame + 0x0)));
        ((s32 (*)())0x06015650)();
        iVar2 = ((s32 (*)())FN1ST(0x0600C9F4))((int)((gh_undefined1 *)((u8 *)pipe_frame + 0x0)),iVar4 + ((u32)((u32)&scs_btl304_06066A40 + 0x2C)));
        *(int *)(iVar4 + ((u32)((u32)&scs_btl304_06066A40 + 0x38))) = iVar2;
        ((s32 (*)())0x06015650)();
        if (*(int *)(iVar4 + ((u32)((u32)&scs_btl304_06066A40 + 0x4))) < (int)0xff7c0001) {
          *(gh_undefined4 *)(((u8 *)((u32)((u32)&scs_btl304_06066A40 + 0x3C))) + iVar4) = 0;
        }
        else {
          *(int *)(((u8 *)((u32)((u32)&scs_btl304_06066A40 + 0x3C))) + iVar4) = *(int *)(((u8 *)((u32)((u32)&scs_btl304_06066A40 + 0x3C))) + iVar4) + 1;
        }
      }
      iVar1 = iVar1 + 1;
      (*(int *)((u8 *)pipe_frame + 0x10)) = (*(int *)((u8 *)pipe_frame + 0x10)) + 0x40;
    } while (iVar1 < 0x40);
  }
  ((s32 (*)())0x06015650)();
  if ((*(int *)((u8 *)pipe_frame + 0xC)) != 0) {
    if ((*(volatile s8 *)((u32)((u32)&scs_btl304_06066A3C))) != -1) {
      iVar1 = ((s32 (*)())FN1ST(0x060057E0))((int)(*(volatile s16 *)((u32)((u32)&scs_btl304_06063E30))));
      iVar1 = iVar1 * 9;
      if (iVar1 < 0) {
        iVar1 = iVar1 + 0xffff;
      }
      sVar7 = (short)((gh_uint)iVar1 >> 0x10);
      iVar1 = 0;
      uVar6 = sVar7 + 0x17;
      iVar4 = 0;
      do {
        if (*(int *)(((u8 *)((u32)((u32)&scs_btl304_06066A40 + 0x3C))) + iVar4) != 0) {
          (*(volatile u16 *)((u32)((u32)&scs_btl304_06063E38 + 0x6))) = (gh_undefined2)*(gh_undefined4 *)(iVar4 + ((u32)((u32)&scs_btl304_06066A40 + 0x24)));
          (*(volatile u16 *)((u32)((u32)&scs_btl304_06063E38 + 0x8))) = (gh_undefined2)*(gh_undefined4 *)(iVar4 + ((u32)((u32)&scs_btl304_06066A40 + 0x28)));
          (*(volatile u16 *)((u32)((u32)&scs_btl304_06063E38 + 0xA))) = (gh_undefined2)*(gh_undefined4 *)(iVar4 + ((u32)((u32)&scs_btl304_06066A40 + 0x24)));
          (*(volatile u16 *)((u32)((u32)&scs_btl304_06063E38 + 0xC))) = (gh_undefined2)*(gh_undefined4 *)(iVar4 + ((u32)((u32)&scs_btl304_06066A40 + 0x28)));
          (*(volatile u16 *)((u32)((u32)&scs_btl304_06063E38 + 0xE))) = (gh_undefined2)*(gh_undefined4 *)(iVar4 + ((u32)((u32)&scs_btl304_06066A40 + 0x2C)));
          (*(volatile u16 *)((u32)((u32)&scs_btl304_06063E38 + 0x10))) = (gh_undefined2)*(gh_undefined4 *)(iVar4 + ((u32)((u32)&scs_btl304_06066A40 + 0x30)));
          (*(volatile u16 *)((u32)((u32)&scs_btl304_06063E38 + 0x12))) = (gh_undefined2)*(gh_undefined4 *)(iVar4 + ((u32)((u32)&scs_btl304_06066A40 + 0x2C)));
          (*(volatile u16 *)((u32)((u32)&scs_btl304_06063E38 + 0x14))) = (gh_undefined2)*(gh_undefined4 *)(iVar4 + ((u32)((u32)&scs_btl304_06066A40 + 0x30)));
          (*(volatile u16 *)((u32)((u32)&scs_btl304_06063E38))) = (sVar7 + 0xe) * 0x20 | 0x8000U | uVar6 * 0x400 | uVar6;
          ((s32 (*)())FN1ST(0x06005544))(((u32)((u32)&scs_btl304_06063E32)),*(int *)(iVar4 + ((u32)((u32)&scs_btl304_06066A40 + 0x34))) + 0x800000);
        }
        iVar1 = iVar1 + 1;
        iVar4 = iVar4 + 0x40;
      } while (iVar1 < 0x40);
    }
    (*(volatile s16 *)((u32)((u32)&scs_btl304_06063E30))) = (*(volatile s16 *)((u32)((u32)&scs_btl304_06063E30))) - 0x222;
  }
  return;
}

/* X1BTL304 0x060627D8: LIB, 3 files */
LIBSYM(X1BTL304, 0x06064EE0) extern u8 scs_btl304_06064EE0[];
LIB(X1BTL304, 0x060627D8) s32 sc_first_slot(void)
{
  int iVar1;
  
  iVar1 = 0;
  do {
    if (*(int *)((*(u8 *volatile *)((u32)((u32)&scs_btl304_06064EE0))) + iVar1 * 4) != 0) {
      return (int)(short)((short)iVar1 + 1);
    }
    iVar1 = (int)(short)((short)iVar1 + 1);
  } while (3 >= iVar1);
  return (3 < iVar1);
}

/* X1BTL304 0x06062834: PAIR with X1BTL305.BIN */
LIBSYM(X1BTL304, 0x06064EE0) extern u8 scs_btl304_06064EE0[];
LIB(X1BTL304, 0x06062834) gh_undefined4 sc_btl304_06062834(short param_1)
{
  return *(gh_undefined4 *)((*(u8 *volatile *)((u32)((u32)&scs_btl304_06064EE0))) + param_1 * 4 + -4);
}

/* X1BTL304 0x06062848: PAIR with X1BTL305.BIN */
LIB(X1BTL304, 0x06062848) int sc_btl304_06062848(short param_1,short param_2,short param_3)
{
  int iVar1;
  int iVar2;
  short sVar3;
  int iVar4;
  int a0;
  
  a0 = (int)param_2;
  iVar4 = (int)param_3;
  if (((param_1 == -1) || (iVar1 = sc_btl304_06062834((u8)(*(gh_undefined1 *)((*(volatile u32 *)0x0602A054) + 0x101))), iVar1 == 0))
     || (*(short *)(iVar1 + 2) < param_1)) {
    iVar4 = 0;
  }
  else {
    iVar1 = iVar1 + param_1 * 0x12;
    if (*(char *)(iVar1 + 0xa9a) == '\x03') {
      iVar4 = x012_monster((s16)(a0),(s16)(iVar4),(int)*(short *)(iVar1 + 0xa9c),(int)*(short *)(iVar1 + 0xa9e),
                           (int)*(short *)(iVar1 + 0xaa0),(int)*(short *)(iVar1 + 0xaa2),
                           (int)*(short *)(iVar1 + 0xaa4),(int)*(short *)(iVar1 + 0xaa6));
      sVar3 = (short)iVar4;
    }
    else {
      iVar2 = x012_monster(a0,(s16)(iVar4),(int)*(short *)(iVar1 + 0xa9c),(int)*(short *)(iVar1 + 0xa9e),
                           (int)*(short *)(iVar1 + 0xaa0),(int)*(short *)(iVar1 + 0xaa2),
                           (int)*(short *)(iVar1 + 0xaa8),(int)*(short *)(iVar1 + 0xaaa));
      if ((short)iVar2 == 1) {
        return 1;
      }
      iVar4 = x012_monster(a0,(s16)(iVar4),(int)*(short *)(iVar1 + 0xaa4),(int)*(short *)(iVar1 + 0xaa6),
                           (int)*(short *)(iVar1 + 0xaa0),(int)*(short *)(iVar1 + 0xaa2),
                           (int)*(short *)(iVar1 + 0xaa8),(int)*(short *)(iVar1 + 0xaaa));
      sVar3 = (short)iVar4;
    }
    iVar4 = (int)sVar3;
  }
  return iVar4;
}
LIBSYM(X1BTL399, 0x0605E6A0) extern u8 scs_btl399_0605E6A0[];   /* sc_wave_apply there */
/* ---- tools/decomp/scene_pipe.py, 2026-11-10: X1BTL399 ---- */
extern void sc_btl399_0605E38C(void);
/* X1BTL399 0x0605E38C: PAIR with X1YSKI00.BIN */
LIBSYM(X1BTL399, 0x060653BC) extern u8 scs_btl399_060653BC[];
LIB(X1BTL399, 0x0605E38C) void sc_btl399_0605E38C(void)
{
  s32 pt[3];
  s32 iVar1;
  u8 *light;

  light = (u8 *)((s32 (*)())0x06043E5C)();
  ((s32 (*)())0x06015620)();
  ((s32 (*)())FN1ST(0x0600CC60))((u32)light + 0x68);
  s1st_slCalcPoint((*(volatile s32 *)(((u32)((u32)&scs_btl399_060653BC)) - 8)), (*(volatile s32 *)(((u32)((u32)&scs_btl399_060653BC)) - 4)), (*(volatile s32 *)((u32)((u32)&scs_btl399_060653BC))), pt);
  ((s32 (*)())0x06015650)();
  (*(volatile s32 *)(((u32)((u32)&scs_btl399_06061BD4 + 0x30)) + 4)) = 0;
  (*(volatile s32 *)((u32)((u32)&scs_btl399_06061BD4 + 0x30))) = (*(volatile s32 *)((u32)((u32)&scs_btl399_06061BD4 + 0x30))) - pt[0] / 2;
  ((s32 (*)())0x06043E44)((*(volatile s32 *)((u32)((u32)&scs_btl399_06061BD4 + 0x1C))) + (*(volatile s32 *)((u32)((u32)&scs_btl399_06061BD4 + 0x28))) - (*(volatile s32 *)((u32)((u32)&scs_btl399_06061BD4 + 0x30))),
                        (*(volatile s32 *)((u32)((u32)&scs_btl399_06061BD4 + 0x18))) + (*(volatile s32 *)((u32)((u32)&scs_btl399_06061BD4 + 0x24))),
                        (*(volatile s32 *)((u32)((u32)&scs_btl399_06061BD4 + 0x14))) + (*(volatile s32 *)((u32)((u32)&scs_btl399_06061BD4 + 0x20))));
  iVar1 = ((s32 (*)())FN1ST(0x060057E0))((s16)(*(s16 *)((*(volatile u32 *)0x0603CA20) + 2) + 0xe000));
  iVar1 = s1st_slMulFX(iVar1, 0x20000);
  (*(volatile s32 *)((u32)((u32)&scs_btl399_06061BD4 + 0x28))) = (*(volatile s32 *)((u32)((u32)&scs_btl399_06061BD4 + 0x28))) - iVar1;
  if ((*(volatile s32 *)((u32)((u32)&scs_btl399_06061BD4 + 0x28))) > 0x2000000) {
    (*(volatile s32 *)((u32)((u32)&scs_btl399_06061BD4 + 0x28))) = 0;
  }
  (*(volatile s32 *)((u32)((u32)&scs_btl399_06061BD4 + 0x24))) = (*(volatile s32 *)((u32)((u32)&scs_btl399_06061BD4 + 0x24))) + 0x18000;
  if ((*(volatile s32 *)((u32)((u32)&scs_btl399_06061BD4 + 0x24))) > 0x2000000) {
    (*(volatile s32 *)((u32)((u32)&scs_btl399_06061BD4 + 0x24))) = 0;
  }
  iVar1 = ((s32 (*)())FN1ST(0x060057E0))((int)(*(volatile s16 *)((u32)((u32)&scs_btl399_06061BD4 + 0x2C))));
  (*(volatile s32 *)((u32)((u32)&scs_btl399_06061BD4 + 0x20))) = iVar1 << 4;
  (*(volatile s16 *)((u32)((u32)&scs_btl399_06061BD4 + 0x2C))) = (*(volatile s16 *)((u32)((u32)&scs_btl399_06061BD4 + 0x2C))) + 0x100;
  (*(volatile s32 *)(((u32)((u32)&scs_btl399_060653BC)) - 8)) = (*(volatile u32 *)0x06023AE0);
  (*(volatile s32 *)(((u32)((u32)&scs_btl399_060653BC)) - 4)) = (*(volatile u32 *)0x06023AE4);
  (*(volatile s32 *)((u32)((u32)&scs_btl399_060653BC))) = (*(volatile u32 *)0x06023AE8);
  ((s32 (*)())((u32)&scs_btl399_0605E6A0))(0xcccc);
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-10: X1BORO ---- */
extern void sc_boro_060600BC(void);
extern void sc_boro_0606037C(void);
extern void sc_boro_060615B0(gh_ushort *param_1);
extern gh_undefined4 sc_boro_060616B4(short param_1,short param_2,short param_3,short param_4,short param_5,short param_6);
extern void sc_boro_06061DF4(short *param_1);
/* X1BORO 0x060600BC: PAIR with X1BTL313.BIN */
LIBSYM(X1BORO, 0x0606020C) extern u8 scs_boro_0606020C[];
LIBSYM(X1BORO, 0x06060F4C) extern u8 scs_boro_06060F4C[];
LIBSYM(X1BORO, 0x06060FCC) extern u8 scs_boro_06060FCC[];
LIBSYM(X1BORO, 0x06063E8C) extern u8 scs_boro_06063E8C[];
LIBSYM(X1BORO, 0x06063EA0) extern u8 scs_boro_06063EA0[];
LIBSYM(X1BORO, 0x06065010) extern u8 scs_boro_06065010[];
LIBSYM(X1BORO, 0x06065014) extern u8 scs_boro_06065014[];
LIBSYM(X1BORO, 0x06065018) extern u8 *sc_map_header;
LIB(X1BORO, 0x060600BC) void sc_boro_060600BC(void)
{
  gh_undefined4 uVar1;
  
  (*(char *volatile *)((u32)((u32)&sc_map_header))) = (char *)*(*(u32 *volatile *)0x00290000);
  if ((((int)*(*(char *volatile *)((u32)((u32)&sc_map_header))) & 2U) == 0) || (((int)*(*(char *volatile *)((u32)((u32)&sc_map_header))) & 0x80U) != 0)) {
    (*(volatile u32 *)((u32)((u32)&scs_boro_06065014))) = 0x29210c;
    (*(volatile u16 *)((u32)((u32)&scs_boro_06065010))) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)((u32)((u32)&scs_boro_06065014))) = 0x60a000c;
    (*(volatile u16 *)((u32)((u32)&scs_boro_06065010))) = (*(volatile s16 *)0x060A0008);
  }
  ((s32 (*)())((u32)&scs_boro_06060F4C))();
  ((s32 (*)())((u32)&scs_boro_06060FCC))(((u32)((u32)&scs_boro_06063E8C)));
  ((s32 (*)())0x06043D24)(((u32)((u32)&scs_boro_06063EA0)));
  uVar1 = ((s32 (*)())((u32)&scs_boro_0606020C))(10,9,8);
  return;
}

/* X1BORO 0x0606037C: PAIR with X1BTL313.BIN */
LIBSYM(X1BORO, 0x0606027C) extern u8 scs_boro_0606027C[];
LIB(X1BORO, 0x0606037C) void sc_boro_0606037C(void)
{
  u32 pipe_frame[11];   /* the stack locals: the original's add #-44 */
  int iVar1;
  int iVar2;
  short *psVar3;
  gh_dword dVar4;
  
  iVar1 = x002_flag_test(0x111);
  if (iVar1 == 1) {
    ((s32 (*)())0x06043D84)();
  }
  ((gh_dword *)((u8 *)pipe_frame + 0xC))[0] = 0x10000;
  ((gh_dword *)((u8 *)pipe_frame + 0xC))[1] = 0x10000;
  ((gh_dword *)((u8 *)pipe_frame + 0xC))[2] = 0x10000;
  (*(gh_undefined2 *)((u8 *)pipe_frame + 0x18)) = 0;
  (*(gh_undefined2 *)((u8 *)pipe_frame + 0x1A)) = 0;
  (*(gh_undefined2 *)((u8 *)pipe_frame + 0x1C)) = 0;
  iVar1 = 0;
  dVar4 = 0x604af80;
  psVar3 = (short *)0x604ad00;
  do {
    if ((-1 < *psVar3) && (psVar3[1] < 0x461)) {
      ((int *)((u8 *)pipe_frame + 0x0))[0] = (int)psVar3[1] << 0x10;
      if (psVar3[3] < 0x461) {
        (*(int *)((u8 *)pipe_frame + 0x24)) = (int)psVar3[2] << 0x10;
        ((int *)((u8 *)pipe_frame + 0x0))[2] = (int)psVar3[3] << 0x10;
        ((int *)((u8 *)pipe_frame + 0x0))[1] = 0;
        (*(int *)((u8 *)pipe_frame + 0x20)) = ((int *)((u8 *)pipe_frame + 0x0))[0];
        (*(int *)((u8 *)pipe_frame + 0x28)) = ((int *)((u8 *)pipe_frame + 0x0))[2];
        iVar2 = ((s32 (*)())FN1ST(0x0600C91C))((int)&(*(int *)((u8 *)pipe_frame + 0x20)),0xb40000);
        if (-1 < iVar2) {
          ((s32 (*)())((u32)&scs_boro_0606027C))(dVar4,((int *)((u8 *)pipe_frame + 0x0)),((gh_dword *)((u8 *)pipe_frame + 0xC)),&(*(gh_undefined2 *)((u8 *)pipe_frame + 0x18)));
        }
      }
    }
    dVar4 = dVar4 + 0x14;
    iVar1 = iVar1 + 1;
    psVar3 = psVar3 + 5;
  } while (iVar1 < 0x40);
  return;
}

/* X1BORO 0x060615B0: PAIR with X1BTL313.BIN */
LIBSYM(X1BORO, 0x06065018) extern u8 *sc_map_header;
LIB(X1BORO, 0x060615B0) void sc_boro_060615B0(gh_ushort *param_1)
{
  gh_ushort uVar1;
  int iVar2;
  gh_uint uVar3;
  gh_uint uVar4;
  gh_uint uVar5;
  gh_ushort *puVar6;
  int iVar7;
  int iVar8;
  gh_ushort *puVar9;
  gh_ushort *puVar10;
  gh_dword dVar11;
  
  if ((*(*(u8 *volatile *)((u32)((u32)&sc_map_header))) & 2) != 0) {
    dVar11 = (*(volatile u32 *)0x00292010);
    if ((*(*(u8 *volatile *)((u32)((u32)&sc_map_header))) & 0xc0) == 0x80) {
      dVar11 = 0x60a0000;
    }
    iVar7 = 0;
    puVar10 = param_1 + 1;
    puVar9 = param_1 + 2;
    do {
      if (*param_1 == 0xffff) break;
      iVar2 = -(int)(short)*puVar9;
      uVar5 = iVar2 + 0x3f;
      uVar3 = uVar5;
      if ((int)uVar5 < 0) {
        uVar3 = iVar2 + 0x42;
      }
      iVar8 = (int)(short)*puVar10;
      if (iVar8 < 0) {
        iVar8 = iVar8 + 3;
      }
      uVar4 = uVar5;
      if ((int)uVar5 < 0) {
        uVar4 = iVar2 + 0x42;
      }
      puVar6 = (gh_ushort *)
               (((((int)uVar3 >> 2) * 0x10 + (iVar8 >> 2)) * 0x10 +
                (uVar5 - (uVar4 & 0xfffffffc)) * 4 + (int)((short)*puVar10 % 4)) * 2 + dVar11);
      puVar10 = puVar10 + 3;
      uVar1 = *puVar6;
      puVar9 = puVar9 + 3;
      *puVar6 = uVar1 & 0xff00;
      iVar7 = iVar7 + 1;
      *puVar6 = uVar1 & 0xff00 | *param_1 & 0xff;
      param_1 = param_1 + 3;
    } while (iVar7 < 0x1000);
    iVar7 = 0;
    do {
      *(gh_undefined1 *)(iVar7 + 0x60b9000) = 0xff;
      iVar7 = iVar7 + 1;
    } while (iVar7 < 0x1000);
    ((s32 (*)())0x06043E38)();
    ((s32 (*)())0x06043D48)(4);
  }
  return;
}

/* X1BORO 0x060616B4: PAIR with X1BTL313.BIN */
LIBSYM(X1BORO, 0x06065018) extern u8 *sc_map_header;
LIB(X1BORO, 0x060616B4) gh_undefined4 sc_boro_060616B4(short param_1,short param_2,short param_3,short param_4,short param_5,short param_6)
{
  int iVar1;
  gh_undefined4 pipe_r0;
  gh_undefined4 uVar2;
  short sVar9;
  gh_uint uVar3;
  gh_uint uVar4;
  gh_uint uVar5;
  short sVar10;
  gh_uint uVar6;
  gh_uint uVar7;
  gh_uint uVar8;
  gh_ushort *puVar11;
  int iVar12;
  gh_dword dVar13;
  int iVar14;
  gh_uint uVar15;
  gh_uint uVar16;
  
  if ((*(*(u8 *volatile *)((u32)((u32)&sc_map_header))) & 2) == 0) {
    uVar2 = 0;
  }
  else {
    iVar12 = 0;
    dVar13 = (*(volatile u32 *)0x00292010);
    if ((*(*(u8 *volatile *)((u32)((u32)&sc_map_header))) & 0xc0) == 0x80) {
      dVar13 = 0x60a0000;
    }
    if (0 < param_6) {
      do {
        iVar14 = 0;
        if (0 < param_5) {
          do {
            sVar9 = param_1 + (short)iVar14;
            uVar3 = (gh_uint)sVar9;
            iVar1 = -(int)(short)(param_2 + (short)iVar12);
            uVar15 = iVar1 + 0x3f;
            uVar4 = uVar15;
            if ((int)uVar15 < 0) {
              uVar4 = iVar1 + 0x42;
            }
            if ((int)uVar3 < 0) {
              uVar3 = uVar3 + 3;
            }
            uVar5 = uVar15;
            if ((int)uVar15 < 0) {
              uVar5 = iVar1 + 0x42;
            }
            sVar10 = param_3 + (short)iVar14;
            uVar6 = (gh_uint)sVar10;
            iVar1 = -(int)(short)(param_4 + (short)iVar12);
            uVar16 = iVar1 + 0x3f;
            uVar7 = uVar16;
            if ((int)uVar16 < 0) {
              uVar7 = iVar1 + 0x42;
            }
            if ((int)uVar6 < 0) {
              uVar6 = uVar6 + 3;
            }
            uVar8 = uVar16;
            if ((int)uVar16 < 0) {
              uVar8 = iVar1 + 0x42;
            }
            iVar14 = iVar14 + 1;
            puVar11 = (gh_ushort *)
                      (((((int)uVar7 >> 2) * 0x10 + (int)(short)((uVar6 & 0x3ffff) >> 2)) * 0x10 +
                       (uVar16 - (uVar8 & 0xfffffffc)) * 4 + (int)(sVar10 % 4)) * 2 + dVar13);
            *puVar11 = *puVar11 & 0xff00 |
                       *(gh_ushort *)
                        (dVar13 + ((((int)uVar4 >> 2) * 0x10 + (int)(short)((uVar3 & 0x3ffff) >> 2))
                                   * 0x10 + (uVar15 - (uVar5 & 0xfffffffc)) * 4 + (int)(sVar9 % 4))
                                  * 2) & 0xff;
          } while (iVar14 < param_5);
        }
        iVar12 = iVar12 + 1;
      } while (iVar12 < param_6);
    }
    iVar12 = 0;
    do {
      *(gh_undefined1 *)(iVar12 + 0x60b9000) = 0xff;
      iVar12 = iVar12 + 1;
    } while (iVar12 < 0x1000);
    ((s32 (*)())0x06043E38)();
    pipe_r0 = ((s32 (*)())((s32 (*)())0x06043D48))(4);
    uVar2 = pipe_r0;
  }
  return uVar2;
}

/* X1BORO 0x06061DF4: PAIR with X1BTL313.BIN */
LIBSYM(X1BORO, 0x06065018) extern u8 *sc_map_header;
LIB(X1BORO, 0x06061DF4) void sc_boro_06061DF4(short *param_1)
{
  short *psVar1;
  short *psVar2;
  int iVar3;
  short *psVar4;
  int iVar5;
  
  iVar5 = 0;
  if ((*(*(s8 *volatile *)((u32)((u32)&sc_map_header))) & 2) != 0) {
    psVar2 = param_1 + 1;
    do {
      if (*param_1 == -1) break;
      iVar3 = 0;
      psVar1 = (short *)((*psVar2 * 0x40 + (int)*param_1) * 8 + 0x2c0000);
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
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-22: X1BORO ---- */
extern int sc_boro_0606045C(void);
/* X1BORO 0x0606045C: PAIR with X1BTL313.BIN */
LIBSYM(X1BORO, ((u32)((u32)&scs_boro_0606027C))) extern u8 scs_boro_0606027C[];
LIBSYM(X1BORO, ((u32)((u32)&sc_map_header))) extern u8 *sc_map_header;
LIB(X1BORO, 0x0606045C) int sc_boro_0606045C(void)
{
  u32 pipe_frame[8];    /* the stack locals: the original's add #-32 */
  gh_byte bVar1;
  int iVar2;
  gh_word wVar3;
  gh_word *pwVar4;
  short *psVar5;
  int iVar6;
  gh_dword dVar7;
  short *psVar8;
  gh_dword dVar9;
  int iVar10;
  
  bVar1 = *(gh_byte *)((*(volatile u32 *)((u32)((u32)&sc_map_header))) + 1);
  iVar2 = ((s32 (*)())0x06043DA8)();
  if (iVar2 != 0) {
    (*(volatile s8 *)((u32)((u32)&scs_boro_06063EA0[0x18]))) = '\x01';
  }
  iVar10 = 0;
  iVar2 = ((s32 (*)())0x06043E8C)();
  ((gh_dword *)((u8 *)pipe_frame + 0xC))[0] = 0x10000;
  ((gh_dword *)((u8 *)pipe_frame + 0xC))[1] = 0x10000;
  ((gh_dword *)((u8 *)pipe_frame + 0xC))[2] = 0x10000;
  (*(gh_undefined2 *)((u8 *)pipe_frame + 0x18)) = 0;
  (*(gh_undefined2 *)((u8 *)pipe_frame + 0x1A)) = 0;
  (*(gh_undefined2 *)((u8 *)pipe_frame + 0x1C)) = 0;
  dVar9 = 0x2beee0;
  dVar7 = 0x2be7d8;
  psVar8 = (short *)0x2bfa98;
  do {
    if (-1 < *psVar8) {
      (*(int *)((u8 *)pipe_frame + 0x0)) = (int)psVar8[1];
      if (((*(int *)((u8 *)pipe_frame + 0x0)) < 0x461) && (psVar5 = psVar8 + 3, *psVar5 < 0x461)) {
        (*(int *)((u8 *)pipe_frame + 0x0)) = (*(int *)((u8 *)pipe_frame + 0x0)) << 0x10;
        (*(int *)((u8 *)pipe_frame + 0x4)) = (int)psVar8[2] << 0x10;
        (*(int *)((u8 *)pipe_frame + 0x8)) = (int)*psVar5 << 0x10;
        if ((*(volatile s8 *)((u32)((u32)&scs_boro_06063EA0[0x18]))) == '\0') goto LAB_060605c6;
        iVar2 = (int)*psVar5;
        if (iVar2 < 0) {
          iVar2 = iVar2 + 0x1f;
        }
        iVar6 = (int)psVar8[1];
        if (iVar6 < 0) {
          iVar6 = iVar6 + 0x1f;
        }
        iVar2 = ((s32 (*)())0x06043D90)((s16)((int)(short)(iVar6 >> 5)),(int)(short)(iVar2 >> 5));
        if (iVar2 != 0) {
          *(gh_undefined2 *)(dVar7 + 8) = *(gh_undefined2 *)(iVar2 + 8);
          *(gh_undefined2 *)(dVar7 + 4) = *(gh_undefined2 *)(iVar2 + 4);
          *(gh_undefined2 *)(dVar7 + 10) = *(gh_undefined2 *)(iVar2 + 10);
          if (*(gh_word *)(iVar2 + 2) == 0xff) {
            if (*(short *)(iVar2 + 6) == 0x7fff) {
              *(gh_undefined1 *)(dVar7 + 1) = 0x7f;
            }
            else if ((bVar1 & 8) != 0) {
              *(gh_undefined1 *)(dVar7 + 1) = 0x42;
              wVar3 = 0xbdef;
              pwVar4 = (gh_word *)(dVar7 + 6);
              goto LAB_060605c4;
            }
          }
          else {
            *(gh_undefined1 *)(dVar7 + 1) = 0x46;
            wVar3 = *(gh_word *)(iVar2 + 2);
            pwVar4 = (gh_word *)(dVar7 + 2);
LAB_060605c4:
            *pwVar4 = wVar3;
          }
LAB_060605c6:
          iVar2 = ((s32 (*)())0x0600C91C)((int)&(*(int *)((u8 *)pipe_frame + 0x0)),0x500000);
          if ((-1 < iVar2) && (*(short *)(dVar7 + 2) != 0xff)) {
            iVar2 = ((s32 (*)())((u32)&scs_boro_0606027C))(dVar9,&(*(int *)((u8 *)pipe_frame + 0x0)),((gh_dword *)((u8 *)pipe_frame + 0xC)),&(*(gh_undefined2 *)((u8 *)pipe_frame + 0x18)));
          }
        }
      }
    }
    dVar9 = dVar9 + 0x14;
    dVar7 = dVar7 + 0xc;
    iVar10 = iVar10 + 1;
    psVar8 = psVar8 + 4;
    if (0x95 < iVar10) {
      if ('\0' < (*(volatile s8 *)((u32)((u32)&scs_boro_06063EA0[0x18])))) {
        (*(volatile s8 *)((u32)((u32)&scs_boro_06063EA0[0x18]))) = (*(volatile s8 *)((u32)((u32)&scs_boro_06063EA0[0x18]))) + -1;
      }
      return iVar2;
    }
  } while( 1 );
}

#pragma GCC diagnostic pop   /* scene_pipe.py adds its blocks above this line */
