/* lib_scnpipe_s2.c: functions two or more of S2's scene files share (the batches' PAIR and LIB lines), drafted from Ghidra's
 * export by tools/decomp/ghidra2c.py and tested by tools/decomp/scene_pipe.py, which appends them here; to be named
 * and read. Each block is written from the file its batch names (s2_<file>_<address>; files are S2's); the in-file addresses it uses
 * are LIBSYMs (s2s_<file>_<address>, or the name a lib file already gives the address). Ghidra's types carry a gh_
 * prefix here (ghidra.h's own names would reach every file compiled after this one). */
#include "scene.h"
#include "map_header.h"   /* MAPHDR_S12: the header offsets the original code names, on the converted maps (wtr1) */
#include "wide_classes.h"   /* the tier tests and CLS_REC (the PC's 16-bit classes; wfix, 2 Dec 2026) */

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

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X12BALJI ---- */
extern void s2_2balji_0605E2C4(gh_dword *param_1);
extern int s2_2balji_0605E53C(int param_1,int param_2);
/* X12BALJI 0x0605E2C4: LIB, 15 files */
LIBSYM(X12BALJI, 0x0605E298) extern u8 s2s_2balji_0605E298[];
LIBSYM(X12BALJI, 0x0605F72C) extern u8 s2s_2balji_0605F72C[];
LIBSYM(X12BALJI, 0x0605FA84) extern u8 s2s_2balji_0605FA84[];
LIBSYM(X12BALJI, 0x0605FCB4) extern u8 s2s_2balji_0605FCB4[];
LIB(X12BALJI, 0x0605E2C4) void s2_2balji_0605E2C4(gh_dword *param_1)
{
  u32 pipe_frame[43];   /* the stack locals at Ghidra's offsets */
  gh_ushort uVar1;
  gh_ushort uVar2;
  gh_word *pwVar3;
  gh_undefined2 *puVar4;
  int iVar5;
  gh_dword *pdVar6;
  int iVar7;
  gh_dword dVar8;
  gh_uint a0;
  short *psVar9;
  int iVar10;
  gh_dword a0_00;
  
  (*(gh_uint *)((u8 *)pipe_frame + 0x7C)) = 0;
  x002_flag_set(0x22e);
  (*(int *)((u8 *)pipe_frame + 0x78)) = bank_s2_force_list(0,((short *)((u8 *)pipe_frame + 0x0)));
  a0_00 = 0x290000;
  iVar10 = 0;
  pwVar3 = (gh_word *)((int)param_1 + 2);
  pdVar6 = param_1;
  do {
    if (*(short *)pdVar6 == -1) break;
    *pwVar3 = 0x1103;
    iVar10 = iVar10 + 1;
    pwVar3 = pwVar3 + 0xc;
    pdVar6 = pdVar6 + 6;
  } while (iVar10 < 0x44);
  iVar10 = 0;
  psVar9 = ((short *)((u8 *)pipe_frame + 0x0));
  if (0 < (*(int *)((u8 *)pipe_frame + 0x78))) {
    do {
      (*(short * *)((u8 *)pipe_frame + 0x80)) = psVar9;
      a0 = (gh_uint)*(*(short * *)((u8 *)pipe_frame + 0x80));
      if (a0 != *(gh_byte *)((*(volatile u32 *)0x0602A054) + 0x100)) {
        iVar7 = 0;
        puVar4 = (gh_undefined2 *)((int)param_1 + 2);
        pdVar6 = param_1;
        do {
          if ((int)*(short *)pdVar6 == 0xffffffff) {
            iVar7 = 0x3c;
            break;
          }
          if ((int)*(short *)pdVar6 == a0) {
            *puVar4 = 0xffff;
            break;
          }
          iVar7 = iVar7 + 1;
          puVar4 = puVar4 + 0xc;
          pdVar6 = pdVar6 + 6;
        } while (iVar7 < 0x3c);
        if (iVar7 < 0x3c) {
          iVar7 = x005_sprite_get_entry(a0);
          iVar5 = 0;
          if (iVar7 == 0) {
            psVar9 = (short *)((u32)((u32)&s2s_2balji_0605FA84));
            do {
              iVar5 = iVar5 + 1;
              if ((int)*psVar9 == a0) break;
              psVar9 = psVar9 + 0xe;
            } while (iVar5 < 0x3c);
            iVar7 = x002_promotion_tier(a0);
            uVar1 = psVar9[iVar7 * 4 + 2];
            uVar2 = psVar9[iVar7 * 4 + 3];
            a0_00 = a0_00 + (gh_uint)uVar2 * -0x10;
            s1st_debug_print_hex(a0_00,0x20,2);
            /* the original passes two more on the stack: the callback 0x0605E298 (the file's, s2s_2balji_0605E298)
               and the destination again; Ghidra dropped them and the loader took two stale stack words (S2's
               temples stopped at their start: lockstep 18 of 61 logic states, 9 Nov 2026) */
            bank_s2_file_load_cb((int)psVar9[1],a0_00,(gh_uint)uVar1 << 0xb,(gh_uint)uVar2 * 0x10,
                                    ((u32)&s2s_2balji_0605E298),a0_00);
          }
        }
      }
      (*(short * *)((u8 *)pipe_frame + 0x80)) = (*(short * *)((u8 *)pipe_frame + 0x80)) + 1;
      iVar10 = iVar10 + 1;
      psVar9 = (*(short * *)((u8 *)pipe_frame + 0x80));
    } while (iVar10 < (*(int *)((u8 *)pipe_frame + 0x78)));
  }
  iVar10 = 0;
  do {
    iVar7 = x002_flagbyte_get(iVar10 * 8 + 0x180);
    iVar7 = ((s32 (*)())((u32)&s2s_2balji_0605F72C))(iVar7);
    if (iVar7 != 0) {
      iVar5 = 0;
      pdVar6 = param_1;
      do {
        if (*(short *)pdVar6 == -1) {
          iVar5 = 0x44;
          break;
        }
        if (*pdVar6 == 0x270f1103) {
          *(gh_word *)pdVar6 = (short)iVar7 + 200;
          *(gh_undefined2 *)((int)pdVar6 + 2) = 0xffff;
          break;
        }
        iVar5 = iVar5 + 1;
        pdVar6 = pdVar6 + 6;
      } while (iVar5 < 0x44);
      if ((iVar5 < 0x44) && (iVar5 = x005_sprite_get_entry(iVar7 + 200), iVar5 == 0)) {
        uVar2 = *(gh_ushort *)(iVar7 * 4 + ((u32)((u32)&s2s_2balji_0605FCB4)));
        uVar1 = *(gh_ushort *)(((u8 *)((u32)((u32)&s2s_2balji_0605FCB4 + 0x2))) + iVar7 * 4);
        a0_00 = a0_00 + (gh_uint)uVar1 * -0x10;
        s1st_debug_print_hex(a0_00,0x20,2);
        (*(gh_uint *)((u8 *)pipe_frame + 0x7C)) = (*(gh_uint *)((u8 *)pipe_frame + 0x7C)) ^ 1;
        if ((*(gh_uint *)((u8 *)pipe_frame + 0x7C)) == 0) {
          dVar8 = 0x82;
        }
        else {
          dVar8 = 0x81;
        }
        bank_s2_file_load_part_wait(dVar8,a0_00,(gh_uint)uVar2 << 0xb,(gh_uint)uVar1 * 0x10);
        ((s32 (*)())((u32)&s2s_2balji_0605E298))(a0_00);
      }
    }
    iVar10 = iVar10 + 1;
    if (7 < iVar10) {
      s1st_load_wait();
      ((s32 (*)())0x06054518)((int)param_1,0x47);
      return;
    }
  } while( 1 );
}

/* X12BALJI 0x0605E53C: LIB, 2 files */
LIB(X12BALJI, 0x0605E53C) int s2_2balji_0605E53C(int param_1,int param_2)
{
  int iVar1;
  
  x022_portrait_open(param_1,0x2c,0x34,0x80);
  bank_s2_file_load_wait(0x177,0x6078000);
  iVar1 = 0x5a;
  x003_msg_window(param_2,0x5a,0x14,0x81);
  s1st_load_wait();
  do {
    iVar1 = x033_set_class(0,iVar1);
    x003_windows_close_all();
    switch(iVar1) {
    case 1:
      x033_apply_pending_exp(param_2 + 1, 0xa56);
      break;
    case 2:
      x033_level_to(param_2 + 6,0xa56);
      break;
    case 3:
      x002_force_party_resize(0xc);
      iVar1 = bank_s2_force_list(2,0);
      if (iVar1 == 0) {
        x003_msg_window(param_2 + 0x11,0x5a,0x14,0x81);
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

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X12BALCH ---- */
extern void s2_2balch_0605E270(void);
extern gh_undefined4 s2_2balch_0605E2A0(void);
extern void s2_2balch_0605E2C0(void);
extern int s2_2balch_0605EC3C(void);
/* X12BALCH 0x0605E270: LIB, 15 files */
LIB(X12BALCH, 0x0605E270) void s2_2balch_0605E270(void)
{
  bank_s2_file_load(0x175,0x28c000);
  bank_s2_file_load(0x17a,0x6078000);
  return;
}

/* X12BALCH 0x0605E2A0: LIB, 15 files */
LIB(X12BALCH, 0x0605E2A0) gh_undefined4 s2_2balch_0605E2A0(void)
{
  gh_undefined4 uVar1;
  
  uVar1 = bank_s2_file_load(0x179,0x6088000);
  return uVar1;
}

/* X12BALCH 0x0605E2C0: LIB, 15 files */
LIB(X12BALCH, 0x0605E2C0) void s2_2balch_0605E2C0(void)
{
  bank_s2_file_load(0x16f,0x6088000);
  bank_s2_file_load(0x9e,0x2d0000);
  return;
}

/* X12BALCH 0x0605EC3C: LIB, 15 files */
LIB(X12BALCH, 0x0605EC3C) int s2_2balch_0605EC3C(void)
{
  u32 pipe_frame[39];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  short *psVar3;
  int iVar4;
  int iVar5;
  
  psVar3 = ((short *)((u8 *)pipe_frame + 0x0));
  iVar1 = bank_s2_force_list(0,((short *)((u8 *)pipe_frame + 0x0)));
  iVar5 = 0;
  iVar4 = 0;
  if (0 < iVar1) {
    do {
      iVar2 = x002_get_unit_record((int)*psVar3);
      if ((CLS_LE31(CLS_REC((u8 *)iVar2))) &&
         (iVar2 = x002_get_unit_record((int)*psVar3), 9 < *(gh_byte *)(iVar2 + 0x13))) {
        iVar5 = iVar5 + 1;
      }
      iVar4 = iVar4 + 1;
      psVar3 = psVar3 + 1;
    } while (iVar4 < iVar1);
  }
  return iVar5;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X12BAL ---- */
extern gh_undefined4 s2_2bal_0605F130(void);
extern void s2_2bal_060601CC(void);
extern int s2_2bal_06060770(void);
extern gh_undefined4 s2_2bal_06061058(void);
/* X12BAL 0x0605F130: LIB, 56 files */
LIBSYM(X12BAL, 0x0605FB08) extern u8 s2s_2bal_0605FB08[];
LIBSYM(X12BAL, 0x0605FB88) extern u8 s2s_2bal_0605FB88[];
LIBSYM(X12BAL, 0x06060724) extern u8 s2s_2bal_06060724[];
LIBSYM(X12BAL, 0x06061888) extern u8 s2s_2bal_06061888[];
LIBSYM(X12BAL, 0x06062810) extern u8 s2s_2bal_06062810[];
LIBSYM(X12BAL, 0x06062814) extern u8 s2s_2bal_06062814[];
LIBSYM(X12BAL, 0x06062818) extern u8 s2s_2bal_06062818[];
LIB(X12BAL, 0x0605F130) gh_undefined4 s2_2bal_0605F130(void)
{
  gh_undefined4 uVar1;
  
  (*(char *volatile *)((u32)((u32)&s2s_2bal_06062818))) = (char *)*(*(u32 *volatile *)0x00290000);
  if ((((int)*(*(char *volatile *)((u32)((u32)&s2s_2bal_06062818))) & 2U) == 0) || (((int)*(*(char *volatile *)((u32)((u32)&s2s_2bal_06062818))) & 0x80U) != 0)) {
    (*(volatile u32 *)((u32)((u32)&s2s_2bal_06062814))) = 0x29210c;
    (*(volatile u16 *)((u32)((u32)&s2s_2bal_06062810))) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)((u32)((u32)&s2s_2bal_06062814))) = 0x60a000c;
    (*(volatile u16 *)((u32)((u32)&s2s_2bal_06062810))) = (*(volatile s16 *)0x060A0008);
  }
  ((s32 (*)())((u32)&s2s_2bal_0605FB08))();
  ((s32 (*)())((u32)&s2s_2bal_0605FB88))(((u32)((u32)&s2s_2bal_06061888)));
  s2_2bal_060601CC();
  uVar1 = ((s32 (*)())((u32)&s2s_2bal_06060724))();
  return uVar1;
}

/* X12BAL 0x060601CC: LIB, 152 files */
LIBSYM(X12BAL, 0x06062810) extern u8 s2s_2bal_06062810[];
LIBSYM(X12BAL, 0x06062814) extern u8 s2s_2bal_06062814[];
LIBSYM(X12BAL, 0x06062BF0) extern u8 s2s_2bal_06062BF0[];
LIB(X12BAL, 0x060601CC) void s2_2bal_060601CC(void)
{
  int iVar1;
  short sVar2;
  short sVar3;
  int iVar4;
  gh_ushort *puVar5;
  int iVar6;
  int iVar7;
  short *psVar8;
  gh_word *pwVar9;
  int iVar10;
  gh_word *pwVar11;
  gh_uint uVar12;
  
  s1st_set_sys_byte(-5,0x14);
  iVar1 = 0;
  do {
    iVar6 = (int)(short)((short)iVar1 + 1);
    *(gh_undefined1 *)(iVar1 + ((u32)((u32)&s2s_2bal_06062BF0))) = 8;
    iVar1 = iVar6;
  } while (iVar6 < 0x40);
  iVar6 = 0;
  iVar1 = s1st_vdp1_slot_find_free();
  s1st_vdp1_slot_alloc((int)(short)iVar1,8,8,2,((u32)((u32)&s2s_2bal_06062BF0)),0);
  uVar12 = (gh_uint)(*(volatile u16 *)((u32)((u32)&s2s_2bal_06062810)));
  if (uVar12 != 0) {
    pwVar11 = (gh_word *)((*(volatile u32 *)((u32)((u32)&s2s_2bal_06062814))) + 0x38);
    iVar10 = (*(volatile u32 *)((u32)((u32)&s2s_2bal_06062814)));
    do {
      if (*pwVar11 == 2000) {
        iVar7 = 0;
        do {
          iVar4 = *(int *)(iVar10 + iVar7 * 4);
          sVar3 = 0;
          sVar2 = (short)*(gh_undefined4 *)(iVar4 + 0xc);
          iVar4 = *(int *)(iVar4 + 0x10);
          if (0 < sVar2) {
            psVar8 = (short *)(iVar4 + 2);
            pwVar9 = (gh_word *)(iVar4 + 6);
            puVar5 = (gh_ushort *)(iVar4 + 4);
            do {
              *puVar5 = *puVar5 & 0xfff7 | 0x40;
              *pwVar9 = 0x4800;
              *psVar8 = (short)iVar1;
              sVar3 = sVar3 + 1;
              psVar8 = psVar8 + 6;
              pwVar9 = pwVar9 + 6;
              puVar5 = puVar5 + 6;
            } while (sVar3 < sVar2);
          }
          iVar7 = (int)(short)((short)iVar7 + 1);
        } while (iVar7 < 8);
      }
      pwVar11 = pwVar11 + 0x1e;
      iVar6 = (int)(short)((short)iVar6 + 1);
      iVar10 = iVar10 + 0x3c;
    } while (iVar6 < (int)uVar12);
  }
  return;
}

/* X12BAL 0x06060770: LIB, 127 files */
LIBSYM(X12BAL, 0x0606057C) extern u8 s2s_2bal_0606057C[];
LIBSYM(X12BAL, 0x06060654) extern u8 s2s_2bal_06060654[];
LIBSYM(X12BAL, 0x06060694) extern u8 s2s_2bal_06060694[];
LIBSYM(X12BAL, 0x06060740) extern u8 s2s_2bal_06060740[];
LIBSYM(X12BAL, 0x06060750) extern u8 s2s_2bal_06060750[];
LIBSYM(X12BAL, 0x06060754) extern u8 s2s_2bal_06060754[];
LIBSYM(X12BAL, 0x06060758) extern u8 s2s_2bal_06060758[];
LIBSYM(X12BAL, 0x06060760) extern u8 s2s_2bal_06060760[];
LIBSYM(X12BAL, 0x06060768) extern u8 s2s_2bal_06060768[];
LIBSYM(X12BAL, 0x06060E28) extern u8 s2s_2bal_06060E28[];
LIBSYM(X12BAL, 0x06060FF4) extern u8 s2s_2bal_06060FF4[];
LIBSYM(X12BAL, 0x06062744) extern u8 s2s_2bal_06062744[];
LIBSYM(X12BAL, 0x06062758) extern u8 s2s_2bal_06062758[];
LIBSYM(X12BAL, 0x0606275A) extern u8 s2s_2bal_0606275A[];
LIBSYM(X12BAL, 0x0606275C) extern u8 s2s_2bal_0606275C[];
LIBSYM(X12BAL, 0x0606275E) extern u8 s2s_2bal_0606275E[];
LIBSYM(X12BAL, 0x060627FC) extern u8 s2s_2bal_060627FC[];
LIBSYM(X12BAL, 0x06062818) extern u8 s2s_2bal_06062818[];
LIBSYM(X12BAL, 0x06063C70) extern u8 s2s_2bal_06063C70[];
LIB(X12BAL, 0x06060770) int s2_2bal_06060770(void)
{
  u32 pipe_frame[22];   /* the stack locals at Ghidra's offsets */
  gh_word wVar1;
  short sVar2;
  gh_undefined2 uVar3;
  gh_bool bVar4;
  int *piVar5;
  int iVar6;
  int iVar7;
  int pipe_r0;
  short *psVar8;
  gh_dword dVar9;
  gh_undefined4 uVar10;
  gh_undefined4 uVar11;
  gh_undefined4 uVar12;
  
  iVar6 = x002_flag_test(0x13e);
  if (iVar6 == 1) {
    iVar6 = x002_flag_test(0x110);
    if (iVar6 == 0) {
      ((s32 (*)())((u32)&s2s_2bal_06060E28))();
      iVar6 = s1st_task_add(((u32)((u32)&s2s_2bal_06060FF4)),0);
      return iVar6;
    }
    iVar6 = s2_2bal_06061058();
    return iVar6;
  }
  iVar7 = x002_flag_test(0x110);
  piVar5 = (*(u8 *volatile *)((u32)((u32)&s2s_2bal_06063C70)));
  iVar6 = (*(volatile u32 *)((u32)((u32)&s2s_2bal_06062818)));
  if (iVar7 == 0) {
    return 0;
  }
  if (((*(volatile u16 *)0x060214BA) & 0x800) != 0) {
    *(gh_undefined2 *)((*(u8 *volatile *)((u32)((u32)&s2s_2bal_06063C70))) + 8) = **(gh_undefined2 **)((*(volatile u32 *)((u32)((u32)&s2s_2bal_06062818))) + 8);
    *(gh_undefined2 *)((int)piVar5 + 0x22) = *(gh_undefined2 *)(*(int *)(iVar6 + 8) + 2);
  }
  iVar6 = x002_flag_test(0x112);
  if (iVar6 != 0) {
    if ((*(volatile s16 *)((u32)((u32)&s2s_2bal_0606275E))) != -1) {
      *(short *)((int)(*(u8 *volatile *)((u32)((u32)&s2s_2bal_06063C70))) + (*(volatile s16 *)((u32)((u32)&s2s_2bal_0606275C))) * 2 + 0x26) = (*(volatile s16 *)((u32)((u32)&s2s_2bal_0606275E)));
    }
    if (((*(volatile u16 *)0x060214BA) & 0x800) != 0) {
      iVar6 = 0;
      if (((*(volatile u16 *)0x060214BA) & 8) == 0) {
        *(gh_undefined2 *)((int)(*(u8 *volatile *)((u32)((u32)&s2s_2bal_06063C70))) + (*(volatile s16 *)((u32)((u32)&s2s_2bal_0606275C))) * 2 + 0x26) =
             *(gh_undefined2 *)(*(int *)((*(volatile u32 *)((u32)((u32)&s2s_2bal_06062818))) + 4) + (*(volatile s16 *)((u32)((u32)&s2s_2bal_0606275C))) * 2);
      }
      else {
        do {
          *(gh_undefined2 *)((int)(*(u8 *volatile *)((u32)((u32)&s2s_2bal_06063C70))) + iVar6 * 2 + 0x26) =
               *(gh_undefined2 *)(iVar6 * 2 + *(int *)((*(volatile u32 *)((u32)((u32)&s2s_2bal_06062818))) + 4));
          iVar6 = (int)(short)((short)iVar6 + 1);
        } while (iVar6 < 0x20);
      }
    }
    uVar12 = 0;
    if (((*(volatile s16 *)((u32)((u32)&s2s_2bal_06062758))) == 0) || (((*(volatile u16 *)0x060214BA) & 0x80) != 0)) {
      uVar11 = 0;
      uVar10 = 0;
      if (((*(volatile u16 *)0x060214BA) & 0x40) == 0) {
        if (((*(volatile u16 *)0x060214BA) & 0x400) != 0) {
          uVar12 = 0xffffffff;
        }
      }
      else {
        uVar12 = 1;
      }
      if (((*(volatile u16 *)0x060214BA) & 0x20) == 0) {
        if (((*(volatile u16 *)0x060214BA) & 0x100) != 0) {
          uVar11 = 0xffffffff;
        }
      }
      else {
        uVar11 = 1;
      }
      if (((*(volatile u16 *)0x060214BA) & 0x10) == 0) {
        if (((*(volatile u16 *)0x060214BA) & 0x200) != 0) {
          uVar10 = 0xffffffff;
        }
      }
      else {
        uVar10 = 1;
      }
      if ((*(volatile u16 *)0x060214BA) != 0) {
        (*(volatile s16 *)((u32)((u32)&s2s_2bal_06062758))) = 3;
      }
      if (((*(volatile u16 *)0x060214BA) & 0x2000) == 0) {
        if ((((*(volatile u16 *)0x060214BA) & 0x1000) != 0) && ((*(volatile s16 *)((u32)((u32)&s2s_2bal_0606275C))) = (*(volatile s16 *)((u32)((u32)&s2s_2bal_0606275C))) + -1, (*(volatile s16 *)((u32)((u32)&s2s_2bal_0606275C))) < 0))
        {
          (*(volatile s16 *)((u32)((u32)&s2s_2bal_0606275C))) = 0;
        }
      }
      else {
        (*(volatile s16 *)((u32)((u32)&s2s_2bal_0606275C))) = (*(volatile s16 *)((u32)((u32)&s2s_2bal_0606275C))) + 1;
        if (0x1f < (*(volatile s16 *)((u32)((u32)&s2s_2bal_0606275C)))) {
          (*(volatile s16 *)((u32)((u32)&s2s_2bal_0606275C))) = 0x1f;
        }
      }
      iVar6 = 0;
      if (((*(volatile u16 *)0x060214BA) & 8) == 0) {
        ((s32 (*)())((u32)&s2s_2bal_06060694))(uVar12,uVar11,uVar10,(int)(*(u8 *volatile *)((u32)((u32)&s2s_2bal_06063C70))) + (*(volatile s16 *)((u32)((u32)&s2s_2bal_0606275C))) * 2 + 0x26);
      }
      else {
        do {
          ((s32 (*)())((u32)&s2s_2bal_06060694))(uVar12,uVar11,uVar10,(int)(*(u8 *volatile *)((u32)((u32)&s2s_2bal_06063C70))) + iVar6 * 2 + 0x26);
          iVar6 = (int)(short)((short)iVar6 + 1);
        } while (iVar6 < 0x20);
      }
    }
    (*(volatile s16 *)((u32)((u32)&s2s_2bal_0606275E))) = -1;
    if (((*(volatile u16 *)0x060214BA) & 0x4000) != 0) {
      psVar8 = (short *)((int)(*(u8 *volatile *)((u32)((u32)&s2s_2bal_06063C70))) + (*(volatile s16 *)((u32)((u32)&s2s_2bal_0606275C))) * 2 + 0x26);
      (*(volatile s16 *)((u32)((u32)&s2s_2bal_0606275E))) = *psVar8;
      *psVar8 = 0x1f;
    }
    iVar6 = 0;
    ((s32 (*)())((u32)&s2s_2bal_06060654))();
    s1st_debug_print(((u32)((u32)&s2s_2bal_06060740)),0x1c,0xd);
    do {
      if ((((*(volatile s16 *)((u32)((u32)&s2s_2bal_0606275C))) == 0) && (iVar6 == 0)) || (((*(volatile s16 *)((u32)((u32)&s2s_2bal_0606275C))) == 0x1f && (iVar6 == 2)))) {
        iVar7 = 0;
        do {
          s1st_debug_print(((u32)((u32)&s2s_2bal_06060750)),iVar7 + 0x1c,iVar6 + 0xe);
          iVar7 = (int)(short)((short)iVar7 + 1);
        } while (iVar7 < 0xd);
      }
      else {
        iVar7 = iVar6 + 0xe;
        uVar3 = *(gh_undefined2 *)((int)(*(u8 *volatile *)((u32)((u32)&s2s_2bal_06063C70))) + ((*(volatile s16 *)((u32)((u32)&s2s_2bal_0606275C))) + iVar6) * 2 + 0x24);
        s1st_debug_print_dec(0,0x20,iVar7);
        s1st_debug_print_dec(0,0x1d,iVar7);
        s1st_debug_print_dec((gh_uint)uVar3 & 0x1f,0x1a,iVar7);
        s1st_debug_print_dec((int)(*(volatile s16 *)((u32)((u32)&s2s_2bal_0606275C))) + iVar6 + -1,0x16,iVar7);
        if (iVar6 == 1) {
          s1st_debug_print(((u32)((u32)&s2s_2bal_06060754)),0x1a,0xf);
        }
      }
      iVar6 = (int)(short)((short)iVar6 + 1);
    } while (iVar6 < 3);
    goto LAB_06060c10;
  }
  if ((*(gh_byte *)((*(volatile u32 *)((u32)((u32)&s2s_2bal_06062818))) + 1) & 2) != 0) {
    if (((*(volatile u16 *)0x060214BA) & 0x1000) == 0) {
      if (((*(volatile u16 *)0x060214BA) & 0x2000) != 0) {
        sVar2 = *(short *)((*(u8 *volatile *)((u32)((u32)&s2s_2bal_06063C70))) + 8);
        wVar1 = 0xfd28;
        goto LAB_0606082e;
      }
    }
    else {
      wVar1 = 0x2d8;
      sVar2 = *(short *)((*(u8 *volatile *)((u32)((u32)&s2s_2bal_06063C70))) + 8);
LAB_0606082e:
      *(gh_word *)((*(u8 *volatile *)((u32)((u32)&s2s_2bal_06063C70))) + 8) = sVar2 + wVar1;
    }
    if (((*(volatile u16 *)0x060214BA) & 0x4000) == 0) {
      if (((int)(short)(*(volatile u16 *)0x060214BA) & 0x8000U) == 0) goto LAB_06060860;
      sVar2 = *(short *)((int)(*(u8 *volatile *)((u32)((u32)&s2s_2bal_06063C70))) + 0x22);
      wVar1 = 0xfd28;
    }
    else {
      wVar1 = 0x2d8;
      sVar2 = *(short *)((int)(*(u8 *volatile *)((u32)((u32)&s2s_2bal_06063C70))) + 0x22);
    }
    *(gh_word *)((int)(*(u8 *volatile *)((u32)((u32)&s2s_2bal_06063C70))) + 0x22) = sVar2 + wVar1;
  }
LAB_06060860:
  bVar4 = 0;
  if (((*(volatile s16 *)((u32)((u32)&s2s_2bal_06062758))) != 0) && ((*(volatile s16 *)((u32)((u32)&s2s_2bal_0606275A))) != 0xc)) goto LAB_06060c10;
  if (((*(volatile u16 *)0x060214BA) & 0x40) == 0) {
    if (((*(volatile u16 *)0x060214BA) & 0x400) != 0) {
      iVar6 = *(*(u8 *volatile *)((u32)((u32)&s2s_2bal_06063C70)));
      dVar9 = 0xfff80000;
      goto LAB_060608e0;
    }
  }
  else {
    dVar9 = 0x80000;
    iVar6 = *(*(u8 *volatile *)((u32)((u32)&s2s_2bal_06063C70)));
LAB_060608e0:
    *(*(u8 *volatile *)((u32)((u32)&s2s_2bal_06063C70))) = iVar6 + dVar9;
    bVar4 = 1;
  }
  if (((*(volatile u16 *)0x060214BA) & 0x10) == 0) {
    bVar4 = !bVar4;
    if (((*(volatile u16 *)0x060214BA) & 0x200) != 0) {
      iVar6 = (*(u8 *volatile *)((u32)((u32)&s2s_2bal_06063C70)))[2];
      dVar9 = 0xfff80000;
      goto LAB_0606090e;
    }
  }
  else {
    dVar9 = 0x80000;
    iVar6 = (*(u8 *volatile *)((u32)((u32)&s2s_2bal_06063C70)))[2];
LAB_0606090e:
    (*(u8 *volatile *)((u32)((u32)&s2s_2bal_06063C70)))[2] = iVar6 + dVar9;
    bVar4 = 0;
  }
  if (bVar4) {
    (*(volatile s16 *)((u32)((u32)&s2s_2bal_0606275A))) = 0;
    (*(volatile s16 *)((u32)((u32)&s2s_2bal_06062758))) = 0;
  }
  else {
    (*(volatile s16 *)((u32)((u32)&s2s_2bal_0606275A))) = (*(volatile s16 *)((u32)((u32)&s2s_2bal_0606275A))) + 4;
    if (0xc < (*(volatile s16 *)((u32)((u32)&s2s_2bal_0606275A)))) {
      (*(volatile s16 *)((u32)((u32)&s2s_2bal_0606275A))) = 0xc;
    }
    (*(volatile s16 *)((u32)((u32)&s2s_2bal_06062758))) = 4;
  }
LAB_06060c10:
  if (0 < (*(volatile s16 *)((u32)((u32)&s2s_2bal_06062758)))) {
    (*(volatile s16 *)((u32)((u32)&s2s_2bal_06062758))) = (*(volatile s16 *)((u32)((u32)&s2s_2bal_06062758))) + -1;
  }
  if ((*(gh_byte *)((*(volatile u32 *)((u32)((u32)&s2s_2bal_06062818))) + 1) & 2) != 0) {
    (*(volatile u32 *)((u32)((u32)&s2s_2bal_060627FC))) = 0x3c0000;
    (*(volatile u32 *)((u32)((u32)&s2s_2bal_060627FC + 0x4))) = 0x100000;
    (*(volatile u32 *)((u32)((u32)&s2s_2bal_060627FC + 0x8))) = 0xf00000;
    ((s32 (*)())FN1ST(0x0600CC60))((int)((*(u8 *volatile *)((u32)((u32)&s2s_2bal_06063C70))) + 0x1a));
    ((s32 (*)())FN1ST(0x0600FAE8))();
    s1st_slCalcPoint((*(volatile u32 *)((u32)((u32)&s2s_2bal_060627FC))),(*(volatile u32 *)((u32)((u32)&s2s_2bal_060627FC + 0x4))),(*(volatile u32 *)((u32)((u32)&s2s_2bal_060627FC + 0x8))),(int)((gh_undefined1 *)((u8 *)pipe_frame + 0x0)));
    ((s32 (*)())FN1ST(0x0600CC60))((int)((*(u8 *volatile *)((u32)((u32)&s2s_2bal_06063C70))) + 0x1a));
    ((gh_dword *)((u8 *)pipe_frame + 0xC))[0] = 0x10000;
    ((gh_dword *)((u8 *)pipe_frame + 0xC))[1] = 0x10000;
    ((gh_dword *)((u8 *)pipe_frame + 0xC))[2] = 0x10000;
    ((s32 (*)())((u32)&s2s_2bal_0606057C))(((u32)((u32)&s2s_2bal_06062744)),((gh_undefined1 *)((u8 *)pipe_frame + 0x0)),((gh_dword *)((u8 *)pipe_frame + 0xC)),(*(u8 *volatile *)((u32)((u32)&s2s_2bal_06063C70))) + 8);
    s1st_debug_print_hex((int)*(short *)((*(u8 *volatile *)((u32)((u32)&s2s_2bal_06063C70))) + 8),0x20,0x16);
    s1st_debug_print_hex((int)*(short *)((int)(*(u8 *volatile *)((u32)((u32)&s2s_2bal_06063C70))) + 0x22),0x20,0x17);
  }
  ((s32 (*)())0x06043E44)(*(*(u8 *volatile *)((u32)((u32)&s2s_2bal_06063C70))),(*(u8 *volatile *)((u32)((u32)&s2s_2bal_06063C70)))[1],(*(u8 *volatile *)((u32)((u32)&s2s_2bal_06063C70)))[2]);
  s1st_debug_print_hex((int)(*(volatile u16 *)0x060FFC76),0x20,2);
  s1st_debug_print(((u32)((u32)&s2s_2bal_06060758)),0x1e,2);
  s1st_debug_print_hex((int)(*(volatile u16 *)0x060FFC74),0x20,3);
  s1st_debug_print(((u32)((u32)&s2s_2bal_06060760)),0x1e,3);
  s1st_debug_print_hex((int)(*(volatile u16 *)0x060FFCA4),0x20,4);
  s1st_debug_print(((u32)((u32)&s2s_2bal_06060768)),0x1e,4);
  iVar6 = s1st_text_cell_addr(0x1d,0x19);
  s1st_SGL(*(*(u8 *volatile *)((u32)((u32)&s2s_2bal_06063C70))),iVar6);
  iVar6 = s1st_text_cell_addr(0x1d,0x1a);
  pipe_r0 = ((s32 (*)())s1st_SGL)((*(u8 *volatile *)((u32)((u32)&s2s_2bal_06063C70)))[2],iVar6);
  return pipe_r0;
}

/* X12BAL 0x06061058: LIB, 127 files */
LIBSYM(X12BAL, 0x06061034) extern u8 s2s_2bal_06061034[];
LIBSYM(X12BAL, 0x06061040) extern u8 s2s_2bal_06061040[];
LIBSYM(X12BAL, 0x0606104C) extern u8 s2s_2bal_0606104C[];
LIBSYM(X12BAL, 0x06062770) extern u8 s2s_2bal_06062770[];
LIBSYM(X12BAL, 0x06062771) extern u8 s2s_2bal_06062771[];
LIBSYM(X12BAL, 0x06062772) extern u8 s2s_2bal_06062772[];
LIBSYM(X12BAL, 0x06062774) extern u8 s2s_2bal_06062774[];
LIBSYM(X12BAL, 0x06062778) extern u8 s2s_2bal_06062778[];
LIBSYM(X12BAL, 0x0606277C) extern u8 s2s_2bal_0606277C[];
LIBSYM(X12BAL, 0x06062818) extern u8 s2s_2bal_06062818[];
LIB(X12BAL, 0x06061058) gh_undefined4 s2_2bal_06061058(void)
{
  gh_undefined4 pipe_r0;
  gh_undefined4 uVar1;
  int iVar2;
  gh_uint a1;
  gh_uint a1_00;
  gh_uint a1_01;
  
  if (**(short **)((*(volatile u32 *)((u32)((u32)&s2s_2bal_06062818))) + 0x1c) == -1) {
    uVar1 = 0xffffffff;
  }
  else {
    if (((*(volatile s16 *)0x060214BA) & 0x800) != 0) {
      (*(volatile u8 *)((u32)((u32)&s2s_2bal_06062770))) = '\0';
      (*(volatile u8 *)((u32)((u32)&s2s_2bal_06062771))) = '\0';
      (*(volatile u8 *)((u32)((u32)&s2s_2bal_06062772))) = '\0';
    }
    if (((*(volatile s32 *)((u32)((u32)&s2s_2bal_06062774))) == 0) || (((*(volatile s16 *)0x060214BA) & 0x80) != 0)) {
      if (((*(volatile s16 *)0x060214BA) & 0x40) == 0) {
        if (((*(volatile s16 *)0x060214BA) & 0x400) != 0) {
          (*(volatile u8 *)((u32)((u32)&s2s_2bal_06062770))) = (*(volatile u8 *)((u32)((u32)&s2s_2bal_06062770))) + '\x01';
        }
      }
      else {
        (*(volatile u8 *)((u32)((u32)&s2s_2bal_06062770))) = (*(volatile u8 *)((u32)((u32)&s2s_2bal_06062770))) + -1;
      }
      (*(volatile s32 *)((u32)((u32)&s2s_2bal_06062774))) = 4;
    }
    if (((*(volatile s32 *)((u32)((u32)&s2s_2bal_06062778))) == 0) || (((*(volatile s16 *)0x060214BA) & 0x80) != 0)) {
      if (((*(volatile s16 *)0x060214BA) & 0x20) == 0) {
        if (((*(volatile s16 *)0x060214BA) & 0x100) != 0) {
          (*(volatile u8 *)((u32)((u32)&s2s_2bal_06062771))) = (*(volatile u8 *)((u32)((u32)&s2s_2bal_06062771))) + '\x01';
        }
      }
      else {
        (*(volatile u8 *)((u32)((u32)&s2s_2bal_06062771))) = (*(volatile u8 *)((u32)((u32)&s2s_2bal_06062771))) + -1;
      }
      (*(volatile s32 *)((u32)((u32)&s2s_2bal_06062778))) = 4;
    }
    if (((*(volatile s32 *)((u32)((u32)&s2s_2bal_0606277C))) == 0) || (((*(volatile s16 *)0x060214BA) & 0x80) != 0)) {
      if (((*(volatile s16 *)0x060214BA) & 0x10) == 0) {
        if (((*(volatile s16 *)0x060214BA) & 0x200) != 0) {
          (*(volatile u8 *)((u32)((u32)&s2s_2bal_06062772))) = (*(volatile u8 *)((u32)((u32)&s2s_2bal_06062772))) + '\x01';
        }
      }
      else {
        (*(volatile u8 *)((u32)((u32)&s2s_2bal_06062772))) = (*(volatile u8 *)((u32)((u32)&s2s_2bal_06062772))) + -1;
      }
      (*(volatile s32 *)((u32)((u32)&s2s_2bal_0606277C))) = 4;
    }
    if (0 < (*(volatile s32 *)((u32)((u32)&s2s_2bal_06062774)))) {
      (*(volatile s32 *)((u32)((u32)&s2s_2bal_06062774))) = (*(volatile s32 *)((u32)((u32)&s2s_2bal_06062774))) + -1;
    }
    if (0 < (*(volatile s32 *)((u32)((u32)&s2s_2bal_06062778)))) {
      (*(volatile s32 *)((u32)((u32)&s2s_2bal_06062778))) = (*(volatile s32 *)((u32)((u32)&s2s_2bal_06062778))) + -1;
    }
    if (0 < (*(volatile s32 *)((u32)((u32)&s2s_2bal_0606277C)))) {
      (*(volatile s32 *)((u32)((u32)&s2s_2bal_0606277C))) = (*(volatile s32 *)((u32)((u32)&s2s_2bal_0606277C))) + -1;
    }
    iVar2 = *(int *)((*(volatile u32 *)((u32)((u32)&s2s_2bal_06062818))) + 0x1c);
    a1 = (int)*(short *)(iVar2 + 0x12) + (int)(*(volatile u8 *)((u32)((u32)&s2s_2bal_06062770))) & 0x1f;
    a1_00 = (int)*(short *)(iVar2 + 0x14) + (int)(*(volatile u8 *)((u32)((u32)&s2s_2bal_06062771))) & 0x1f;
    a1_01 = (int)*(short *)(iVar2 + 0x16) + (int)(*(volatile u8 *)((u32)((u32)&s2s_2bal_06062772))) & 0x1f;
    s1st_set_sys_byte(5,a1);
    s1st_set_sys_byte(1,a1_00);
    s1st_set_sys_byte(-7,a1_01);
    s1st_debug_print(((u32)((u32)&s2s_2bal_06061034)),0x18,0x14);
    s1st_debug_print_dec(a1 + 1,0x18,0x15);
    s1st_debug_print_dec(0x1f - a1,0x14,0x15);
    s1st_debug_print(((u32)((u32)&s2s_2bal_06061040)),0x18,0x16);
    s1st_debug_print_dec(a1_00 + 1,0x18,0x17);
    s1st_debug_print_dec(0x1f - a1_00,0x14,0x17);
    s1st_debug_print(((u32)((u32)&s2s_2bal_0606104C)),0x18,0x18);
    s1st_debug_print_dec(a1_01 + 1,0x18,0x19);
    pipe_r0 = ((s32 (*)())s1st_debug_print_dec)(0x1f - a1_01,0x14,0x19);
    uVar1 = pipe_r0;
  }
  return uVar1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1AIROIN ---- */
extern void s2_airoin_0605E6AC(void);
extern void s2_airoin_0605E778(void);
/* X1AIROIN 0x0605E6AC: LIB, 19 files */
LIBSYM(X1AIROIN, 0x06061AB0) extern u8 s2s_airoin_06061AB0[];
LIB(X1AIROIN, 0x0605E6AC) void s2_airoin_0605E6AC(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  ((s32 (*)())((u32)&s2s_airoin_06061AB0))(0x894);
  x002_cutscene_end();
  return;
}

/* X1AIROIN 0x0605E778: LIB, 13 files */
LIBSYM(X1AIROIN, 0x060616A0) extern u8 s2s_airoin_060616A0[];
LIB(X1AIROIN, 0x0605E778) void s2_airoin_0605E778(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  ((s32 (*)())((u32)&s2s_airoin_060616A0))(2,0xffffffff);
  x002_cutscene_end();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1AIROCH ---- */
extern void s2_airoch_0605E0A0(void);
extern gh_undefined4 s2_airoch_0605E27C(void);
/* X1AIROCH 0x0605E0A0: LIB, 9 files */
LIBSYM(X1AIROCH, 0x06060304) extern u8 s2s_airoch_06060304[];
LIBSYM(X1AIROCH, 0x0606037C) extern u8 s2s_airoch_0606037C[];
LIBSYM(X1AIROCH, 0x06060A50) extern u8 s2s_airoch_06060A50[];
LIBSYM(X1AIROCH, 0x06060A74) extern u8 s2s_airoch_06060A74[];
LIB(X1AIROCH, 0x0605E0A0) void s2_airoch_0605E0A0(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(1);
  *(gh_word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  s1st_sound_cmd(0x234);
  ((s32 (*)())((u32)&s2s_airoch_06060304))(0x2c,((u32)((u32)&s2s_airoch_06060A74)));
  ((s32 (*)())((u32)&s2s_airoch_06060304))(0x2d,((u32)((u32)&s2s_airoch_06060A50)));
  ((s32 (*)())((u32)&s2s_airoch_0606037C))(0x2c);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x6a00000,0x5200000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  *(gh_undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  x002_cutscene_end();
  return;
}

/* X1AIROCH 0x0605E27C: LIB, 2 files */
LIBSYM(X1AIROCH, 0x0605E2F8) extern u8 s2s_airoch_0605E2F8[];
LIB(X1AIROCH, 0x0605E27C) gh_undefined4 s2_airoch_0605E27C(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x901);
  if ((iVar1 != 0) && (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 2)) {
    ((s32 (*)())((u32)&s2s_airoch_0605E2F8))();
  }
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X12BAL_1 ---- */
extern int s2_2bal_1_0605E078(void);
extern void s2_2bal_1_0605F4C8(int param_1,gh_dword param_2);
extern void s2_2bal_1_0605F580(gh_uint param_1,short param_2,short param_3);
extern int s2_2bal_1_0605F86C(int param_1);
/* X12BAL_1 0x0605E078: LIB, 7 files */
LIBSYM(X12BAL_1, 0x0605F8D8) extern u8 s2s_2bal_1_0605F8D8[];
LIB(X12BAL_1, 0x0605E078) int s2_2bal_1_0605E078(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  ((s32 (*)())((u32)&s2s_2bal_1_0605F8D8))(0x894);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* X12BAL_1 0x0605F4C8: LIB, 6 files */
LIB(X12BAL_1, 0x0605F4C8) void s2_2bal_1_0605F4C8(int param_1,gh_dword param_2)
{
  gh_uint uVar1;
  int iVar2;
  
  if (param_2 == 0xffffffff) {
    uVar1 = s1st_rand16();
    iVar2 = uVar1 + ((int)uVar1 / 0xc + ((int)uVar1 >> 0x1f) + (gh_uint)((uVar1 & 0x80000000) != 0)) *
                    -0xc;
    if (iVar2 < 10) {
      param_2 = iVar2 + 0x9cd;
    }
    else {
      param_2 = 0x908;
    }
  }
  x002_flag_set(param_1 + 0x2c0);
  s1st_sound_cmd(0x24e);
  x022_wait(0xc);
  (*(volatile u32 *)0x06023B04) = param_2;
  x022_say(-1,0x80);
  x002_flag_clear(param_1 + 0x2c0);
  s1st_sound_cmd(0x20e);
  x002_flag_clear(0x141);
  return;
}

/* X12BAL_1 0x0605F580: LIB, 6 files */
LIB(X12BAL_1, 0x0605F580) void s2_2bal_1_0605F580(gh_uint param_1,short param_2,short param_3)
{
  gh_undefined1 uVar1;
  int a0;
  int iVar2;
  int iVar3;
  
  a0 = (int)param_2;
  uVar1 = *(gh_undefined1 *)((*(volatile u32 *)0x0602A054) + 0x100);
  iVar2 = x002_flag_test(a0);
  if (iVar2 == 0) {
    s1st_sound_cmd(0x108);
    x003_msg_arg_set((int)uVar1,1);
    x003_msg_arg_set(param_1 & 0xfff,5);
    x003_msg_window(0x9cc,0xa0,0x90,1);
    iVar2 = (*(volatile u32 *)0x0602A054);
    iVar3 = *(int *)((*(volatile u32 *)0x0602A054) + 0xc) + (param_1 & 0xffff);
    *(int *)((*(volatile u32 *)0x0602A054) + 0xc) = iVar3;
    if (iVar3 < 0) {
      *(gh_undefined4 *)(iVar2 + 0xc) = 0;
    }
    if ((int)999999 < *(int *)((*(volatile u32 *)0x0602A054) + 0xc)) {
      *(gh_dword *)((*(volatile u32 *)0x0602A054) + 0xc) = 999999;
    }
    if (a0 != -1) {
      x002_flag_set(a0);
    }
  }
  else {
    x003_msg_window((int)param_3 + 0x9cb,0xa0,0x90,1);
  }
  return;
}

/* X12BAL_1 0x0605F86C: LIB, 6 files */
LIBSYM(X12BAL_1, 0x06060620) extern u8 s2s_2bal_1_06060620[];
LIB(X12BAL_1, 0x0605F86C) int s2_2bal_1_0605F86C(int param_1)
{
  gh_uint uVar1;
  int iVar2;
  
  if (param_1 == -1) {
    uVar1 = s1st_rand16();
    param_1 = *(int *)(uVar1 * 4 +
                       ((int)uVar1 / 3 + ((int)uVar1 >> 0x1f) + (gh_uint)((uVar1 & 0x80000000) != 0)) *
                       -0xc + ((u32)((u32)&s2s_2bal_1_06060620))) + 0x9cb;
  }
  (*(volatile u32 *)0x06023B04) = param_1;
  x022_say(-1,0x80);
  iVar2 = x002_flag_clear(0x141);
  return iVar2;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1ANAJI ---- */
extern void s2_anaji_0605E1A4(void);
extern gh_undefined4 s2_anaji_0605E208(void);
/* X1ANAJI 0x0605E1A4: LIB, 3 files */
LIB(X1ANAJI, 0x0605E1A4) void s2_anaji_0605E1A4(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x46d);
  if (iVar1 == 0) {
    iVar1 = x002_flag_test(0x46f);
    if (((iVar1 == 0) && (iVar1 = x002_flag_test(0x463), iVar1 != 0)) &&
       (iVar1 = x002_flag_test(0x45e), iVar1 != 0)) {
      x002_flag_set(0x46f);
    }
  }
  x002_cutscene_end();
  return;
}

/* X1ANAJI 0x0605E208: LIB, 2 files */
LIBSYM(X1ANAJI, 0x0605E280) extern u8 s2s_anaji_0605E280[];
LIBSYM(X1ANAJI, 0x0605F7B4) extern u8 s2s_anaji_0605F7B4[];
LIBSYM(X1ANAJI, 0x0605F97C) extern u8 s2s_anaji_0605F97C[];
LIBSYM(X1ANAJI, 0x0605F998) extern u8 s2s_anaji_0605F998[];
LIB(X1ANAJI, 0x0605E208) gh_undefined4 s2_anaji_0605E208(void)
{
  x002_cutscene_begin();
  ((s32 (*)())((u32)&s2s_anaji_0605E280))(((u32)((u32)&s2s_anaji_0605F7B4)));
  x022_set_talk(((u32)((u32)&s2s_anaji_0605F998)));
  (*(volatile u32 *)((u32)((u32)&s2s_anaji_0605F97C))) = 0x966;
  x002_cutscene_end();
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1B4_DAS ---- */
extern void s2_b4_das_0605E070(void);
extern void s2_b4_das_0605E110(short param_1);
extern void s2_b4_das_0605E21C(void);
/* X1B4_DAS 0x0605E070: LIB, 2 files */
LIBSYM(X1B4_DAS, 0x0605E310) extern u8 s2s_b4_das_0605E310[];
LIBSYM(X1B4_DAS, 0x0605EC98) extern u8 s2s_b4_das_0605EC98[];
LIBSYM(X1B4_DAS, 0x0605ED18) extern u8 s2s_b4_das_0605ED18[];
LIBSYM(X1B4_DAS, 0x0605F35C) extern u8 s2s_b4_das_0605F35C[];
LIBSYM(X1B4_DAS, 0x0605F760) extern u8 s2s_b4_das_0605F760[];
LIBSYM(X1B4_DAS, 0x06060360) extern u8 s2s_b4_das_06060360[];
LIBSYM(X1B4_DAS, 0x06060850) extern u8 s2s_b4_das_06060850[];
LIBSYM(X1B4_DAS, 0x06060852) extern u8 s2s_b4_das_06060852[];
LIBSYM(X1B4_DAS, 0x06060854) extern u8 s2s_b4_das_06060854[];
LIBSYM(X1B4_DAS, 0x06060858) extern u8 s2s_b4_das_06060858[];
LIB(X1B4_DAS, 0x0605E070) void s2_b4_das_0605E070(void)
{
  gh_undefined4 uVar1;
  
  (*(char *volatile *)((u32)((u32)&s2s_b4_das_06060858))) = (char *)*(*(u32 *volatile *)0x00290000);
  if ((((int)*(*(char *volatile *)((u32)((u32)&s2s_b4_das_06060858))) & 2U) == 0) || (((int)*(*(char *volatile *)((u32)((u32)&s2s_b4_das_06060858))) & 0x80U) != 0)) {
    (*(volatile u32 *)((u32)((u32)&s2s_b4_das_06060854))) = 0x29210c;
    (*(volatile u16 *)((u32)((u32)&s2s_b4_das_06060850))) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)((u32)((u32)&s2s_b4_das_06060854))) = 0x60a000c;
    (*(volatile u16 *)((u32)((u32)&s2s_b4_das_06060850))) = (*(volatile s16 *)0x060A0008);
  }
  ((s32 (*)())((u32)&s2s_b4_das_0605EC98))();
  ((s32 (*)())((u32)&s2s_b4_das_0605ED18))(((u32)((u32)&s2s_b4_das_06060360)));
  ((s32 (*)())((u32)&s2s_b4_das_0605F35C))();
  ((s32 (*)())((u32)&s2s_b4_das_0605F760))();
  (*(volatile u8 *)((u32)((u32)&s2s_b4_das_06060852))) = 1;
  uVar1 = ((s32 (*)())((u32)&s2s_b4_das_0605E310))(5,3,3);
  return;
}

/* X1B4_DAS 0x0605E110: LIB, 2 files */
LIBSYM(X1B4_DAS, 0x0605EE64) extern u8 s2s_b4_das_0605EE64[];
LIBSYM(X1B4_DAS, 0x06060852) extern u8 s2s_b4_das_06060852[];
LIB(X1B4_DAS, 0x0605E110) void s2_b4_das_0605E110(short param_1)
{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  short sVar5;
  short sVar6;
  int a2;
  int a3;
  
  iVar4 = (*(volatile u32 *)0x06023AD8) - (*(volatile s32 *)0x06023AE8);
  iVar1 = s1st_slDivFX(0x80000,(*(volatile u32 *)0x06023AD0) - (*(volatile s32 *)0x06023AE0));
  iVar4 = s1st_slDivFX(0x80000,iVar4);
  iVar2 = s1st_slMulFX(iVar1,iVar1);
  iVar3 = s1st_slMulFX(iVar4,iVar4);
  iVar2 = ((s32 (*)())FN1ST(0x0600A6E4))(iVar2 + iVar3);
  iVar1 = s1st_slDivFX(iVar2,iVar1);
  iVar4 = s1st_slDivFX(iVar2,iVar4);
  iVar2 = (*(volatile s32 *)0x06023AE0) + iVar1 * 0x26c;
  iVar4 = (*(volatile s32 *)0x06023AE8) + iVar4 * 0x26c;
  iVar1 = iVar2;
  if (iVar2 < 0) {
    iVar1 = iVar2 + 0xffff;
  }
  sVar5 = (short)((gh_uint)iVar1 >> 0x10);
  if (iVar4 < 0) {
    iVar4 = iVar4 + 0xffff;
  }
  sVar6 = (short)((gh_uint)iVar4 >> 0x10);
  a3 = (int)(short)(sVar5 + param_1);
  a2 = (int)(short)(sVar6 - param_1);
  iVar3 = (int)(short)(sVar5 - param_1);
  iVar4 = (int)(short)(sVar6 + param_1);
  iVar1 = iVar4;
  ((s32 (*)())0x06043E08)((int)(*(volatile s8 *)((u32)((u32)&s2s_b4_das_06060852))),iVar3,a2,a3,iVar4);
  ((s32 (*)())((u32)&s2s_b4_das_0605EE64))((int)(*(volatile s8 *)((u32)((u32)&s2s_b4_das_06060852))),iVar3,a2,a3,iVar4,iVar1,iVar2);
  return;
}

/* X1B4_DAS 0x0605E21C: LIB, 2 files */
LIB(X1B4_DAS, 0x0605E21C) void s2_b4_das_0605E21C(void)
{
  gh_undefined4 uVar1;
  
  s2_b4_das_0605E110(0x208);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1ANA ---- */
extern void s2_ana_0605EAE8(gh_undefined4 param_1,int param_2);
extern void s2_ana_0605EEF0(void);
extern int s2_ana_0605EF6C(void);
extern void s2_ana_0605F504(void);
extern void s2_ana_0605F704(void);
/* X1ANA 0x0605EAE8: LIB, 3 files */
LIBSYM(X1ANA, 0x06062FD0) extern u8 s2s_ana_06062FD0[];
LIBSYM(X1ANA, 0x06063FD0) extern u8 s2s_ana_06063FD0[];
LIB(X1ANA, 0x0605EAE8) void s2_ana_0605EAE8(gh_undefined4 param_1,int param_2)
{
  int iVar1;
  int iVar2;
  gh_uint uVar3;
  short sVar5;
  gh_word *pwVar4;
  
  if (param_2 == 0) {
    uVar3 = 0;
    sVar5 = 0;
    do {
      iVar1 = (uVar3 & 0x3ff) * 4;
      *(short *)(iVar1 + ((u32)((u32)&s2s_ana_06062FD0))) = sVar5;
      *(gh_undefined2 *)(iVar1 + ((u32)((u32)&s2s_ana_06062FD0 + 0x2))) = 0;
      uVar3 = uVar3 + 1;
      sVar5 = sVar5 + 3;
    } while ((int)uVar3 < 0x400);
    iVar1 = 0;
    pwVar4 = (gh_word *)((u32)((u32)&s2s_ana_06063FD0));
    do {
      *pwVar4 = 0xff;
      pwVar4[1] = 0x400;
      if (0x3bf < iVar1) {
        *pwVar4 = 0xfa;
        pwVar4[1] = 0x10;
      }
      if (iVar1 < 0x20) {
        *pwVar4 = 200;
      }
      iVar1 = iVar1 + 1;
      pwVar4 = pwVar4 + 2;
    } while (iVar1 < 0x400);
  }
  else {
    iVar1 = 0;
    do {
      iVar1 = iVar1 + 1;
      uVar3 = s1st_rand16();
      iVar2 = s1st_rand16();
      *(gh_ushort *)(((uVar3 & 0x1e) + 0x3c0) * 4 + ((u32)((u32)&s2s_ana_06062FD0 + 0x2))) = ((gh_ushort)iVar2 & 0x1f) * 0x40 + 0xd80;
      iVar2 = s1st_rand16();
      *(gh_ushort *)(((uVar3 & 0x1e) + 0x3c1) * 4 + ((u32)((u32)&s2s_ana_06062FD0 + 0x2))) = ((gh_ushort)iVar2 & 0x1f) * 0x40 + 0xd80;
      uVar3 = s1st_rand16();
      iVar2 = s1st_rand16();
      *(gh_ushort *)(((uVar3 & 0x1e) + 0x3c0) * 4 + ((u32)((u32)&s2s_ana_06062FD0))) = ((gh_ushort)iVar2 & 0x1f) * 0x40 + 0xd80;
      iVar2 = s1st_rand16();
      *(gh_ushort *)(((uVar3 & 0x1e) + 0x3c1) * 4 + ((u32)((u32)&s2s_ana_06062FD0))) = ((gh_ushort)iVar2 & 0x1f) * 0x40 + 0xd80;
    } while (iVar1 < 2);
  }
  return;
}

/* X1ANA 0x0605EEF0: LIB, 6 files */
LIBSYM(X1ANA, 0x060606D0) extern u8 s2s_ana_060606D0[];
LIBSYM(X1ANA, 0x06061F98) extern u8 s2s_ana_06061F98[];
LIBSYM(X1ANA, 0x06061F9C) extern u8 s2s_ana_06061F9C[];
LIBSYM(X1ANA, 0x06061FA0) extern u8 s2s_ana_06061FA0[];
LIBSYM(X1ANA, 0x06065068) extern u8 s2s_ana_06065068[];
LIB(X1ANA, 0x0605EEF0) void s2_ana_0605EEF0(void)
{
  (*(volatile s16 *)((u32)((u32)&s2s_ana_06061F98))) = (*(volatile s16 *)((u32)((u32)&s2s_ana_06061F98))) + 1;
  ((s32 (*)())0x06043E44)((*(volatile s32 *)((u32)((u32)&s2s_ana_06061FA0))),(int)*(short *)((*(volatile u32 *)((u32)((u32)&s2s_ana_06065068))) + MAPHDR_S12(0x46)) << 0x10,(*(volatile s32 *)((u32)((u32)&s2s_ana_06061F9C))));
  (*(volatile s32 *)((u32)((u32)&s2s_ana_06061F9C))) = (*(volatile s32 *)((u32)((u32)&s2s_ana_06061F9C))) + 0x2666;
  (*(volatile s32 *)((u32)((u32)&s2s_ana_06061FA0))) = (*(volatile s32 *)((u32)((u32)&s2s_ana_06061FA0))) + -0x4ccc;
  if ((int)0x75300000 < (*(volatile s32 *)((u32)((u32)&s2s_ana_06061F9C)))) {
    (*(volatile s32 *)((u32)((u32)&s2s_ana_06061F9C))) = 0;
  }
  if ((int)0x75300000 < (*(volatile s32 *)((u32)((u32)&s2s_ana_06061FA0)))) {
    (*(volatile s32 *)((u32)((u32)&s2s_ana_06061FA0))) = 0;
  }
  ((s32 (*)())((u32)&s2s_ana_060606D0))(0x10000);
  return;
}

/* X1ANA 0x0605EF6C: LIB, 2 files */
LIBSYM(X1ANA, 0x0606009C) extern u8 s2s_ana_0606009C[];
LIBSYM(X1ANA, 0x0606011C) extern u8 s2s_ana_0606011C[];
LIBSYM(X1ANA, 0x06060664) extern u8 s2s_ana_06060664[];
LIBSYM(X1ANA, 0x06060760) extern u8 s2s_ana_06060760[];
LIBSYM(X1ANA, 0x06060B64) extern u8 s2s_ana_06060B64[];
LIBSYM(X1ANA, 0x06061F20) extern u8 s2s_ana_06061F20[];
LIBSYM(X1ANA, 0x06061FA4) extern u8 s2s_ana_06061FA4[];
LIBSYM(X1ANA, 0x06065060) extern u8 s2s_ana_06065060[];
LIBSYM(X1ANA, 0x06065064) extern u8 s2s_ana_06065064[];
LIBSYM(X1ANA, 0x06065068) extern u8 s2s_ana_06065068[];
LIB(X1ANA, 0x0605EF6C) int s2_ana_0605EF6C(void)
{
  int iVar1;
  
  (*(char *volatile *)((u32)((u32)&s2s_ana_06065068))) = (char *)*(*(u32 *volatile *)0x00290000);
  if ((((int)*(*(char *volatile *)((u32)((u32)&s2s_ana_06065068))) & 2U) == 0) || (((int)*(*(char *volatile *)((u32)((u32)&s2s_ana_06065068))) & 0x80U) != 0)) {
    (*(volatile u32 *)((u32)((u32)&s2s_ana_06065064))) = 0x29210c;
    (*(volatile u16 *)((u32)((u32)&s2s_ana_06065060))) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)((u32)((u32)&s2s_ana_06065064))) = 0x60a000c;
    (*(volatile u16 *)((u32)((u32)&s2s_ana_06065060))) = (*(volatile s16 *)0x060A0008);
  }
  ((s32 (*)())((u32)&s2s_ana_0606009C))();
  ((s32 (*)())((u32)&s2s_ana_0606011C))(((u32)((u32)&s2s_ana_06061F20)));
  ((s32 (*)())((u32)&s2s_ana_06060760))();
  ((s32 (*)())((u32)&s2s_ana_06060B64))();
  ((s32 (*)())((u32)&s2s_ana_06060664))(0xc4,0xc0000);
  ((s32 (*)())0x06043D24)(((u32)((u32)&s2s_ana_06061FA4)));
  iVar1 = ((s32 (*)())0x06043E5C)();
  *(gh_dword *)(iVar1 + 0x10) = 0x40000;
  return iVar1;
}

/* X1ANA 0x0605F504: LIB, 2 files */
LIBSYM(X1ANA, 0x06061FBC) extern u8 s2s_ana_06061FBC[];
LIBSYM(X1ANA, 0x06061FBE) extern u8 s2s_ana_06061FBE[];
LIBSYM(X1ANA, 0x06061FC0) extern u8 s2s_ana_06061FC0[];
LIBSYM(X1ANA, 0x06061FC2) extern u8 s2s_ana_06061FC2[];
LIBSYM(X1ANA, 0x06061FC4) extern u8 s2s_ana_06061FC4[];
LIBSYM(X1ANA, 0x06065230) extern u8 s2s_ana_06065230[];
LIBSYM(X1ANA, 0x06065270) extern u8 s2s_ana_06065270[];
LIBSYM(X1ANA, 0x060652A0) extern u8 s2s_ana_060652A0[];
LIBSYM(X1ANA, 0x060652D0) extern u8 s2s_ana_060652D0[];
LIBSYM(X1ANA, 0x06065300) extern u8 s2s_ana_06065300[];
LIBSYM(X1ANA, 0x06065330) extern u8 s2s_ana_06065330[];
LIBSYM(X1ANA, 0x06065360) extern u8 s2s_ana_06065360[];
LIB(X1ANA, 0x0605F504) void s2_ana_0605F504(void)
{
  int iVar1;
  int iVar2;
  
  ((s32 (*)())0x06015620)();
  ((s32 (*)())0x0601568A)(0);
  s1st_slLookAt(0x6023ae0,0x6023ad0,(int)(*(volatile s16 *)0x06023A1C));
  ((s32 (*)())FN1ST(0x0600A274))(((u32)((u32)&s2s_ana_06065330)));
  iVar1 = ((s32 (*)())FN1ST(0x06005804))((int)(*(volatile s16 *)((u32)((u32)&s2s_ana_06061FBE))));
  iVar1 = s1st_slMulFX(iVar1,0x18000);
  iVar2 = ((s32 (*)())FN1ST(0x06005804))((int)(*(volatile s16 *)((u32)((u32)&s2s_ana_06061FBC))));
  iVar2 = s1st_slMulFX(iVar2,0x19999);
  s1st_slTranslate(0,iVar2,iVar1);
  ((s32 (*)())FN1ST(0x0600A274))(((u32)((u32)&s2s_ana_06065270)));
  ((s32 (*)())FN1ST(0x0600CC60))(((u32)((u32)&s2s_ana_06065330)));
  iVar1 = ((s32 (*)())FN1ST(0x06005804))((int)(short)((*(volatile s16 *)((u32)((u32)&s2s_ana_06061FBE))) + 0x8000));
  iVar1 = s1st_slMulFX(iVar1,0x18000);
  iVar2 = ((s32 (*)())FN1ST(0x06005804))((int)(short)((*(volatile s16 *)((u32)((u32)&s2s_ana_06061FBC))) + 0x8000));
  iVar2 = s1st_slMulFX(iVar2,0x19999);
  s1st_slTranslate(0,iVar2,iVar1);
  ((s32 (*)())FN1ST(0x0600A274))(((u32)((u32)&s2s_ana_060652A0)));
  ((s32 (*)())FN1ST(0x0600CC60))(((u32)((u32)&s2s_ana_06065330)));
  iVar1 = ((s32 (*)())FN1ST(0x06005804))((int)(*(volatile s16 *)((u32)((u32)&s2s_ana_06061FC0))));
  iVar1 = s1st_slMulFX(iVar1,0x19999);
  iVar2 = ((s32 (*)())FN1ST(0x06005804))((int)(*(volatile s16 *)((u32)((u32)&s2s_ana_06061FC2))));
  iVar2 = s1st_slMulFX(iVar2,0x18000);
  s1st_slTranslate(iVar2,iVar1,0);
  ((s32 (*)())FN1ST(0x0600A274))(((u32)((u32)&s2s_ana_06065300)));
  ((s32 (*)())FN1ST(0x0600CC60))(((u32)((u32)&s2s_ana_06065330)));
  iVar1 = ((s32 (*)())FN1ST(0x06005804))((int)(short)((*(volatile s16 *)((u32)((u32)&s2s_ana_06061FC0))) + 0x8000));
  iVar1 = s1st_slMulFX(iVar1,0x19999);
  iVar2 = ((s32 (*)())FN1ST(0x06005804))((int)(short)((*(volatile s16 *)((u32)((u32)&s2s_ana_06061FC2))) + 0x8000));
  iVar2 = s1st_slMulFX(iVar2,0x18000);
  s1st_slTranslate(iVar2,iVar1,0);
  ((s32 (*)())FN1ST(0x0600A274))(((u32)((u32)&s2s_ana_06065230)));
  ((s32 (*)())FN1ST(0x0600CC60))(((u32)((u32)&s2s_ana_06065330)));
  iVar1 = ((s32 (*)())FN1ST(0x06005804))((int)(*(volatile s16 *)((u32)((u32)&s2s_ana_06061FC4))));
  iVar1 = s1st_slMulFX(iVar1,0x19999);
  s1st_slTranslate(0,iVar1,0);
  ((s32 (*)())FN1ST(0x0600A274))(((u32)((u32)&s2s_ana_06065360)));
  ((s32 (*)())FN1ST(0x0600CC60))(((u32)((u32)&s2s_ana_06065330)));
  iVar1 = ((s32 (*)())FN1ST(0x06005804))((int)(short)((*(volatile s16 *)((u32)((u32)&s2s_ana_06061FC4))) + 0x4000));
  iVar1 = s1st_slMulFX(iVar1,0x19999);
  s1st_slTranslate(0,iVar1,0);
  ((s32 (*)())FN1ST(0x0600A274))(((u32)((u32)&s2s_ana_060652D0)));
  ((s32 (*)())0x06015650)();
  (*(volatile s16 *)((u32)((u32)&s2s_ana_06061FBC))) = (*(volatile s16 *)((u32)((u32)&s2s_ana_06061FBC))) + 0x2d8;
  (*(volatile s16 *)((u32)((u32)&s2s_ana_06061FBE))) = (*(volatile s16 *)((u32)((u32)&s2s_ana_06061FBE))) + 0x2d8;
  (*(volatile s16 *)((u32)((u32)&s2s_ana_06061FC0))) = (*(volatile s16 *)((u32)((u32)&s2s_ana_06061FC0))) + 0x38e;
  (*(volatile s16 *)((u32)((u32)&s2s_ana_06061FC2))) = (*(volatile s16 *)((u32)((u32)&s2s_ana_06061FC2))) + 0x38e;
  (*(volatile s16 *)((u32)((u32)&s2s_ana_06061FC4))) = (*(volatile s16 *)((u32)((u32)&s2s_ana_06061FC4))) + 0x222;
  return;
}

/* X1ANA 0x0605F704: LIB, 13 files */
LIBSYM(X1ANA, 0x06062064) extern u8 s2s_ana_06062064[];
LIBSYM(X1ANA, 0x06062068) extern u8 s2s_ana_06062068[];
LIBSYM(X1ANA, 0x06065068) extern u8 s2s_ana_06065068[];
LIBSYM(X1ANA, 0x06065260) extern u8 s2s_ana_06065260[];
LIB(X1ANA, 0x0605F704) void s2_ana_0605F704(void)
{
  short sVar1;
  gh_dword dVar2;
  
  if ((*(volatile u8 *)((u32)((u32)&s2s_ana_06062068))) == 0) {
    sVar1 = *(short *)((*(volatile u32 *)((u32)((u32)&s2s_ana_06065068))) + MAPHDR_S12(0x46));
    dVar2 = 0xffff8000;
  }
  else {
    dVar2 = 0x8000;
    sVar1 = *(short *)((*(volatile u32 *)((u32)((u32)&s2s_ana_06065068))) + MAPHDR_S12(0x46));
  }
  ((s32 (*)())0x06043E44)
            ((*(volatile s32 *)((u32)((u32)&s2s_ana_06062064))),sVar1 * 0x10000 + dVar2,(int)*(short *)((*(volatile u32 *)((u32)((u32)&s2s_ana_06065068))) + MAPHDR_S12(0x48)) << 0x10);
  (*(volatile s32 *)((u32)((u32)&s2s_ana_06062064))) = (*(volatile s32 *)((u32)((u32)&s2s_ana_06062064))) + (*(volatile s32 *)((u32)((u32)&s2s_ana_06065260)));
  (*(volatile u8 *)((u32)((u32)&s2s_ana_06062068))) = (*(volatile u8 *)((u32)((u32)&s2s_ana_06062068))) ^ 1;
  if ((*(volatile s32 *)((u32)((u32)&s2s_ana_06065260))) * 0x2aa < (*(volatile s32 *)((u32)((u32)&s2s_ana_06062064)))) {
    (*(volatile s32 *)((u32)((u32)&s2s_ana_06062064))) = 0;
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1AT_BTL ---- */
extern void s2_at_btl_0605F478(short param_1);
extern void s2_at_btl_0605F594(short param_1);
extern void s2_at_btl_0605F970(gh_ushort *param_1,gh_ushort *param_2,int param_3,int param_4,int param_5);
extern int s2_at_btl_0605FEF0(short *param_1,int param_2);
extern void s2_at_btl_060602DC(int *param_1);
extern void s2_at_btl_06060CE0(void);
extern void s2_at_btl_06060E70(void);
/* X1AT_BTL 0x0605F478: LIB, 2 files */
LIBSYM(X1AT_BTL, 0x060612C4) extern u8 s2s_at_btl_060612C4[];
LIBSYM(X1AT_BTL, 0x06061960) extern u8 s2s_at_btl_06061960[];
LIB(X1AT_BTL, 0x0605F478) void s2_at_btl_0605F478(short param_1)
{
  int iVar1;
  
  if (((int)param_1 - 2U & 0xffff) < 4) {
    ((s32 (*)())((u32)&s2s_at_btl_06061960))(2,2,0x21,(int)(short)(param_1 * -4 + 0x2f),10,4);
    ((s32 (*)())((u32)&s2s_at_btl_060612C4))(2,2,0x21,(int)(short)(param_1 * -4 + 0x32),10,4);
    iVar1 = param_1 * 0x200;
    *(gh_undefined1 *)(iVar1 + 0x60b68c7) = 2;
    *(gh_undefined1 *)(iVar1 + 0x60b68d1) = 2;
  }
  return;
}

/* X1AT_BTL 0x0605F594: LIB, 2 files */
LIBSYM(X1AT_BTL, 0x060607C0) extern u8 s2s_at_btl_060607C0[];
LIBSYM(X1AT_BTL, 0x06061C50) extern u8 s2s_at_btl_06061C50[];
LIBSYM(X1AT_BTL, 0x060641E0) extern u8 s2s_at_btl_060641E0[];
LIB(X1AT_BTL, 0x0605F594) void s2_at_btl_0605F594(short param_1)
{
  short *psVar1;
  int iVar2;
  int iVar3;
  short *psVar4;
  
  iVar3 = (*(volatile u32 *)((u32)((u32)&s2s_at_btl_060641E0)));
  iVar2 = (int)param_1;
  if (iVar2 < 1) {
    *(gh_dword *)((*(volatile u32 *)((u32)((u32)&s2s_at_btl_060641E0))) + 0xc) = 0x4c00000;
    *(gh_dword *)(iVar3 + 0x14) = 0xec780000;
  }
  else if (iVar2 < 5) {
    *(gh_dword *)((*(volatile u32 *)((u32)((u32)&s2s_at_btl_060641E0))) + 0xc) = 0x4c00000;
    *(int *)(iVar3 + 0x14) = (iVar2 * 0x80 + 0x120) * 0x10000;
  }
  else {
    *(gh_dword *)((*(volatile u32 *)((u32)((u32)&s2s_at_btl_060641E0))) + 0xc) = 0x4c00000;
    *(gh_dword *)(iVar3 + 0x14) = 0x3a00000;
  }
  if (0 < iVar2) {
    if (5 < iVar2) {
      iVar2 = 5;
    }
    iVar3 = 0;
    if (0 < iVar2) {
      psVar1 = (short *)((u32)((u32)&s2s_at_btl_06061C50));
      psVar4 = &(*(volatile s16 *)((u32)((u32)&s2s_at_btl_06061C50 + 0x2)));
      do {
        ((s32 (*)())((u32)&s2s_at_btl_060607C0))((int)*psVar1,0x10000000,0x10000000);
        ((s32 (*)())((u32)&s2s_at_btl_060607C0))((int)*psVar4,0x10000000,0x10000000);
        psVar4 = psVar4 + 2;
        iVar3 = iVar3 + 1;
        psVar1 = psVar1 + 2;
      } while (iVar3 < iVar2);
    }
  }
  return;
}

/* X1AT_BTL 0x0605F970: LIB, 2 files */
LIBSYM(X1AT_BTL, 0x0605F95C) extern u8 s2s_at_btl_0605F95C[];
LIBSYM(X1AT_BTL, 0x06060288) extern u8 s2s_at_btl_06060288[];
LIBSYM(X1AT_BTL, 0x06063A70) extern u8 s2s_at_btl_06063A70[];
LIBSYM(X1AT_BTL, 0x06064120) extern u8 s2s_at_btl_06064120[];
LIBSYM(X1AT_BTL, 0x0606416C) extern u8 s2s_at_btl_0606416C[];
LIB(X1AT_BTL, 0x0605F970) void s2_at_btl_0605F970(gh_ushort *param_1,gh_ushort *param_2,int param_3,int param_4,int param_5)
{
  u32 pipe_frame[30];   /* the stack locals at Ghidra's offsets */
  int a1;
  int a0;
  gh_uint uVar1;
  gh_uint *puVar2;
  gh_undefined4 *puVar3;
  int iVar4;
  
  (*(int * *)((u8 *)pipe_frame + 0x2C)) = (int *)0x0;
  puVar3 = (gh_undefined4 *)0x0;
  (*(gh_ushort * *)((u8 *)pipe_frame + 0x20)) = param_1;
  (*(int *)((u8 *)pipe_frame + 0x24)) = param_3;
  (*(int *)((u8 *)pipe_frame + 0x28)) = param_4;
  if (*param_1 != 0xffff) {
    (*(short * *)((u8 *)pipe_frame + 0x38)) = &(*(short *)((u8 *)pipe_frame + 0x18));
    (*(short * *)((u8 *)pipe_frame + 0x3C)) = &(*(short *)((u8 *)pipe_frame + 0x1A));
    (*(gh_ushort * *)((u8 *)pipe_frame + 0x40)) = param_1;
    (*(gh_ushort * *)((u8 *)pipe_frame + 0x44)) = param_2;
    do {
      if (*(char *)((int)(*(gh_ushort * *)((u8 *)pipe_frame + 0x40)) + 3) == '\x01') {
        (*(int * *)((u8 *)pipe_frame + 0x2C)) = (int *)((s32 (*)())((u32)&s2s_at_btl_06060288))();
        if ((*(int * *)((u8 *)pipe_frame + 0x2C)) != (int *)0x0) {
          *(int **)((*(gh_ushort * *)((u8 *)pipe_frame + 0x44)) + 0x1a) = (*(int * *)((u8 *)pipe_frame + 0x2C));
          goto LAB_0605fa20;
        }
        *(*(gh_ushort * *)((u8 *)pipe_frame + 0x40)) = 0xfffd;
LAB_0605fa0a:
        s1st_debug_print(((u32)((u32)&s2s_at_btl_0605F95C)),10,0xc);
      }
      else {
        puVar3 = (gh_undefined4 *)x005_obj_alloc();
        if (puVar3 == (gh_undefined4 *)0x0) {
          *(*(gh_ushort * *)((u8 *)pipe_frame + 0x40)) = 0xfffd;
          goto LAB_0605fa0a;
        }
        *(gh_undefined4 **)((*(gh_ushort * *)((u8 *)pipe_frame + 0x44)) + 0x1a) = puVar3;
        (*(volatile u32 *)((u32)((u32)&s2s_at_btl_06064120))) = (*(volatile u32 *)((u32)((u32)&s2s_at_btl_06064120))) + 1;
LAB_0605fa20:
        *(*(gh_ushort * *)((u8 *)pipe_frame + 0x44)) = *(*(gh_ushort * *)((u8 *)pipe_frame + 0x40));
        *(gh_undefined1 *)((*(gh_ushort * *)((u8 *)pipe_frame + 0x44)) + 1) = *(gh_undefined1 *)((*(gh_ushort * *)((u8 *)pipe_frame + 0x40)) + 1);
        *(gh_undefined1 *)((int)(*(gh_ushort * *)((u8 *)pipe_frame + 0x44)) + 3) = 0;
        if (*(*(gh_ushort * *)((u8 *)pipe_frame + 0x40)) == 0xfffe) {
          puVar3[0x16] = 0;
          puVar3[3] = (*(int *)((u8 *)pipe_frame + 0x24));
          puVar3[4] = (*(int *)((u8 *)pipe_frame + 0x28));
          puVar3[5] = param_5;
          puVar3[0xf] = (*(int *)((u8 *)pipe_frame + 0x24));
          puVar3[0x10] = (*(int *)((u8 *)pipe_frame + 0x28));
          puVar3[0x11] = param_5;
          *(gh_undefined2 *)((int)puVar3 + 6) = 0;
          *(gh_word *)(puVar3 + 2) = 0x8000;
          *(gh_undefined2 *)((int)puVar3 + 10) = 0;
          puVar3[7] = 0x10000;
          puVar3[8] = 0x10000;
          puVar3[9] = 0x10000;
          *puVar3 = *(gh_undefined4 *)((*(gh_ushort * *)((u8 *)pipe_frame + 0x40)) + 2);
          *(gh_undefined2 *)(puVar3 + 1) = 0;
          *(gh_undefined1 *)(puVar3 + 0x17) = 3;
          puVar3[0xd] = 0x40000;
          puVar3[0xe] = 0x20000;
          puVar3[0x13] = 0x20000;
          puVar3[0x12] = 0x4000;
          puVar3[0x14] = (*(int *)((u8 *)pipe_frame + 0x28));
        }
        else {
          uVar1 = (*(volatile u32 *)((u32)((u32)&s2s_at_btl_06063A70)));
          if ((*(*(gh_ushort * *)((u8 *)pipe_frame + 0x40)) & 0x2000) != 0) {
            uVar1 = (*(volatile u32 *)((u32)((u32)&s2s_at_btl_0606416C)));
          }
          if (uVar1 < 0x6000000) {
            uVar1 = uVar1 | 0x20000000;
          }
          puVar2 = (gh_uint *)(uVar1 + ((int)(short)*(*(gh_ushort * *)((u8 *)pipe_frame + 0x40)) & 0xdfffU) * 0x3c);
          if ((*(gh_ushort *)((int)puVar2 + 0x3a) & 8) != 0) {
            *(gh_byte *)((int)(*(gh_ushort * *)((u8 *)pipe_frame + 0x44)) + 3) = *(gh_byte *)((int)(*(gh_ushort * *)((u8 *)pipe_frame + 0x44)) + 3) | 1;
          }
          (*(gh_uint *)((u8 *)pipe_frame + 0x30)) = *puVar2;
          *puVar2 = (*(gh_uint *)((u8 *)pipe_frame + 0x30)) | 0x80000000;
          if (*(char *)((*(gh_ushort * *)((u8 *)pipe_frame + 0x40)) + 1) == -1) {
            (*(int *)((u8 *)pipe_frame + 0x0)) = *(short *)(puVar2 + 8) * -0x10000;
            (*(int *)((u8 *)pipe_frame + 0x4)) = (int)*(short *)((int)puVar2 + 0x22) << 0x10;
            (*(int *)((u8 *)pipe_frame + 0x8)) = *(short *)(puVar2 + 9) * -0x10000;
            *(*(short * *)((u8 *)pipe_frame + 0x38)) = *(short *)((int)puVar2 + 0x26);
            *(*(short * *)((u8 *)pipe_frame + 0x3C)) = *(short *)(puVar2 + 10) + 0x8000;
LAB_0605fcd4:
            (*(short *)((u8 *)pipe_frame + 0x1C)) = *(short *)((int)puVar2 + 0x2a);
            (*(gh_uint *)((u8 *)pipe_frame + 0xC)) = puVar2[0xb];
            (*(gh_uint *)((u8 *)pipe_frame + 0x10)) = puVar2[0xc];
            (*(gh_uint *)((u8 *)pipe_frame + 0x14)) = puVar2[0xd];
          }
          else {
            if ((*(gh_ushort * *)((u8 *)pipe_frame + 0x20))[*(char *)((*(gh_ushort * *)((u8 *)pipe_frame + 0x40)) + 1) * 4] == 0xfffe) {
              (*(int *)((u8 *)pipe_frame + 0x0)) = *(short *)(puVar2 + 8) * -0x10000 - (*(int *)((u8 *)pipe_frame + 0x24));
              (*(int *)((u8 *)pipe_frame + 0x4)) = *(short *)((int)puVar2 + 0x22) * 0x10000 - (*(int *)((u8 *)pipe_frame + 0x28));
              (*(int *)((u8 *)pipe_frame + 0x8)) = *(short *)(puVar2 + 9) * -0x10000 - param_5;
              ((s32 (*)())0x06015676)();
              ((s32 (*)())0x06009ADC)(-0x8000);
              s1st_slCalcPoint((*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)),(*(int *)((u8 *)pipe_frame + 0x8)),(int)&(*(int *)((u8 *)pipe_frame + 0x0)));
              ((s32 (*)())0x06015650)();
              *(*(short * *)((u8 *)pipe_frame + 0x38)) = *(short *)((int)puVar2 + 0x26);
              *(*(short * *)((u8 *)pipe_frame + 0x3C)) = *(short *)(puVar2 + 10);
              goto LAB_0605fcd4;
            }
            uVar1 = (*(volatile u32 *)((u32)((u32)&s2s_at_btl_06063A70)));
            if (((*(gh_ushort * *)((u8 *)pipe_frame + 0x20))[*(char *)((*(gh_ushort * *)((u8 *)pipe_frame + 0x40)) + 1) * 4] & 0x2000) != 0) {
              uVar1 = (*(volatile u32 *)((u32)((u32)&s2s_at_btl_0606416C)));
            }
            iVar4 = uVar1 + ((int)(short)(*(gh_ushort * *)((u8 *)pipe_frame + 0x20))[*(char *)((*(gh_ushort * *)((u8 *)pipe_frame + 0x40)) + 1) * 4] & 0xdfffU) * 0x3c;
            (*(int *)((u8 *)pipe_frame + 0x0)) = ((int)*(short *)(puVar2 + 8) - (int)*(short *)(iVar4 + 0x20)) * 0x10000;
            (*(int *)((u8 *)pipe_frame + 0x4)) = ((int)*(short *)((int)puVar2 + 0x22) - (int)*(short *)(iVar4 + 0x22)) *
                        0x10000;
            (*(int *)((u8 *)pipe_frame + 0x8)) = ((int)*(short *)(puVar2 + 9) - (int)*(short *)(iVar4 + 0x24)) * 0x10000;
            ((s32 (*)())0x06015676)();
            (*(short * *)((u8 *)pipe_frame + 0x34)) = (short *)(iVar4 + 0x2a);
            ((s32 (*)())FN1ST(0x06009B54))((int)*(*(short * *)((u8 *)pipe_frame + 0x34)));
            ((s32 (*)())0x06009ADC)((int)*(short *)(iVar4 + 0x28));
            (*(short * *)((u8 *)pipe_frame + 0x4C)) = (short *)(iVar4 + 0x26);
            ((s32 (*)())0x06009A64)((int)*(*(short * *)((u8 *)pipe_frame + 0x4C)));
            (*(int *)((u8 *)pipe_frame + 0x48)) = s1st_slDivFX(*(int *)(iVar4 + 0x34),0x10000);
            a1 = s1st_slDivFX(*(int *)(iVar4 + 0x30),0x10000);
            a0 = s1st_slDivFX(*(int *)(iVar4 + 0x2c),0x10000);
            s1st_slScale(a0,a1,(*(int *)((u8 *)pipe_frame + 0x48)));
            s1st_slCalcPoint((*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)),(*(int *)((u8 *)pipe_frame + 0x8)),(int)&(*(int *)((u8 *)pipe_frame + 0x0)));
            ((s32 (*)())0x06015650)();
            *(*(short * *)((u8 *)pipe_frame + 0x38)) = *(short *)((int)puVar2 + 0x26) - *(*(short * *)((u8 *)pipe_frame + 0x4C));
            *(*(short * *)((u8 *)pipe_frame + 0x3C)) = *(short *)(puVar2 + 10) - *(short *)(iVar4 + 0x28);
            (*(short *)((u8 *)pipe_frame + 0x1C)) = *(short *)((int)puVar2 + 0x2a) - *(*(short * *)((u8 *)pipe_frame + 0x34));
            (*(gh_uint *)((u8 *)pipe_frame + 0xC)) = s1st_slDivFX(*(int *)(iVar4 + 0x2c),puVar2[0xb]);
            (*(gh_uint *)((u8 *)pipe_frame + 0x10)) = s1st_slDivFX(*(int *)(iVar4 + 0x30),puVar2[0xc]);
            (*(gh_uint *)((u8 *)pipe_frame + 0x14)) = s1st_slDivFX(*(int *)(iVar4 + 0x34),puVar2[0xd]);
          }
          if (*(char *)((int)(*(gh_ushort * *)((u8 *)pipe_frame + 0x40)) + 3) == '\x01') {
            *(*(int * *)((u8 *)pipe_frame + 0x2C)) = (*(int *)((u8 *)pipe_frame + 0x0));
            (*(int * *)((u8 *)pipe_frame + 0x2C))[1] = (*(int *)((u8 *)pipe_frame + 0x4));
            (*(int * *)((u8 *)pipe_frame + 0x2C))[2] = (*(int *)((u8 *)pipe_frame + 0x8));
            *(short *)((*(int * *)((u8 *)pipe_frame + 0x2C)) + 3) = *(*(short * *)((u8 *)pipe_frame + 0x38));
            *(short *)((int)(*(int * *)((u8 *)pipe_frame + 0x2C)) + 0xe) = *(*(short * *)((u8 *)pipe_frame + 0x3C));
            *(short *)((*(int * *)((u8 *)pipe_frame + 0x2C)) + 4) = (*(short *)((u8 *)pipe_frame + 0x1C));
            (*(int * *)((u8 *)pipe_frame + 0x2C))[5] = (*(gh_uint *)((u8 *)pipe_frame + 0xC));
            (*(int * *)((u8 *)pipe_frame + 0x2C))[6] = (*(gh_uint *)((u8 *)pipe_frame + 0x10));
            (*(int * *)((u8 *)pipe_frame + 0x2C))[7] = (*(gh_uint *)((u8 *)pipe_frame + 0x14));
            (*(int * *)((u8 *)pipe_frame + 0x2C))[8] = (*(gh_uint *)((u8 *)pipe_frame + 0x30)) & 0x7fffffff;
          }
          else {
            puVar3[3] = (*(int *)((u8 *)pipe_frame + 0x0));
            puVar3[4] = (*(int *)((u8 *)pipe_frame + 0x4));
            puVar3[5] = (*(int *)((u8 *)pipe_frame + 0x8));
            *(short *)((int)puVar3 + 6) = *(*(short * *)((u8 *)pipe_frame + 0x38));
            *(short *)(puVar3 + 2) = *(*(short * *)((u8 *)pipe_frame + 0x3C));
            *(short *)((int)puVar3 + 10) = (*(short *)((u8 *)pipe_frame + 0x1C));
            puVar3[7] = (*(gh_uint *)((u8 *)pipe_frame + 0xC));
            puVar3[8] = (*(gh_uint *)((u8 *)pipe_frame + 0x10));
            puVar3[9] = (*(gh_uint *)((u8 *)pipe_frame + 0x14));
            puVar3[0x16] = (*(gh_uint *)((u8 *)pipe_frame + 0x30)) & 0x7fffffff;
            *puVar3 = *(gh_undefined4 *)((*(gh_ushort * *)((u8 *)pipe_frame + 0x40)) + 2);
            *(gh_undefined2 *)(puVar3 + 1) = 0;
            *(gh_undefined1 *)(puVar3 + 0x17) = 3;
            puVar3[0xd] = 0x40000;
            puVar3[0xe] = 0x20000;
            puVar3[0x13] = 0x20000;
            puVar3[0x12] = 0x4000;
            puVar3[0xf] = puVar3[3];
            puVar3[0x10] = puVar3[4];
            puVar3[0x11] = puVar3[5];
            puVar3[0x14] = puVar3[4];
          }
        }
      }
      (*(gh_ushort * *)((u8 *)pipe_frame + 0x40)) = (*(gh_ushort * *)((u8 *)pipe_frame + 0x40)) + 4;
      (*(gh_ushort * *)((u8 *)pipe_frame + 0x44)) = (*(gh_ushort * *)((u8 *)pipe_frame + 0x44)) + 0x1c;
    } while (*(*(gh_ushort * *)((u8 *)pipe_frame + 0x40)) != 0xffff);
  }
  s1st_debug_print_dec((*(volatile u32 *)((u32)((u32)&s2s_at_btl_06064120))),0x18,0x16);
  return;
}

/* X1AT_BTL 0x0605FEF0: LIB, 5 files */
LIBSYM(X1AT_BTL, 0x060601F4) extern u8 s2s_at_btl_060601F4[];
LIBSYM(X1AT_BTL, 0x0606025C) extern s32 s2s_at_btl_0606025C();   /* a function, named so (not the name above + an offset) so that relinking moves it (9 Nov 2026) */
LIBSYM(X1AT_BTL, 0x06064130) extern u8 s2s_at_btl_06064130[];
LIBSYM(X1AT_BTL, 0x06064180) extern u8 s2s_at_btl_06064180[];
LIBSYM(X1AT_BTL, 0x060641B0) extern u8 s2s_at_btl_060641B0[];
LIBSYM(X1AT_BTL, 0x060641EC) extern u8 s2s_at_btl_060641EC[];
LIB(X1AT_BTL, 0x0605FEF0) int s2_at_btl_0605FEF0(short *param_1,int param_2)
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
          if ((*(int *)((u8 *)pipe_frame + 0x0)) < (int)(*(volatile s16 *)((u32)((u32)&s2s_at_btl_060641EC))) << 0x10) {
            a0 = ((u32)((u32)&s2s_at_btl_06064180));
          }
          else {
            a0 = ((u32)((u32)&s2s_at_btl_060641B0));
          }
          ((s32 (*)())FN1ST(0x0600CC60))(a0);
          ((s32 (*)())0x06015620)();
          ((s32 (*)())FN1ST(0x0600FAE8))();
          ((s32 (*)())FN1ST(0x0600A274))(((u32)((u32)&s2s_at_btl_06064130)));
          ((s32 (*)())0x06015650)();
        }
        else {
          ((s32 (*)())FN1ST(0x0600CC60))(param_2 + *(char *)(iVar4 + 2) * 0x38 + 4);
        }
        if (*(char *)(iVar4 + 3) != '\0') {
          (*(short *)((u8 *)pipe_frame + 0x1A)) = (*(short *)((u8 *)pipe_frame + 0x1A)) + (short)iVar1;
        }
        ((s32 (*)())((u32)&s2s_at_btl_060601F4))(&(*(int *)((u8 *)pipe_frame + 0x0)),&(*(gh_undefined2 *)((u8 *)pipe_frame + 0x18)),&(*(int *)((u8 *)pipe_frame + 0xC)));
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

/* X1AT_BTL 0x060602DC: LIB, 2 files */
LIBSYM(X1AT_BTL, 0x06064110) extern u8 s2s_at_btl_06064110[];
LIBSYM(X1AT_BTL, 0x06064120) extern u8 s2s_at_btl_06064120[];
LIBSYM(X1AT_BTL, 0x06064160) extern u8 s2s_at_btl_06064160[];
LIBSYM(X1AT_BTL, 0x06064166) extern u8 s2s_at_btl_06064166[];
LIBSYM(X1AT_BTL, 0x06064168) extern u8 s2s_at_btl_06064168[];
LIBSYM(X1AT_BTL, 0x0606416C) extern u8 s2s_at_btl_0606416C[];
LIB(X1AT_BTL, 0x060602DC) void s2_at_btl_060602DC(int *param_1)
{
  gh_undefined2 *puVar1;
  int iVar2;
  int bVar3;
  
  (*(volatile u8 *)((u32)((u32)&s2s_at_btl_06064168))) = 0;
  bVar3 = (int)*(*(s8 *volatile *)((u32)((u32)&s2s_at_btl_06064110)));
  if (((bVar3 & 2U) == 0) || ((bVar3 & 0x80U) != 0)) {
    (*(volatile u32 *)((u32)((u32)&s2s_at_btl_0606416C))) = 0x60a000c;
    puVar1 = (gh_undefined2 *)0x60a0008;
  }
  else {
    (*(volatile u32 *)((u32)((u32)&s2s_at_btl_0606416C))) = 0x29210c;
    puVar1 = (gh_undefined2 *)&(*(volatile u8 *)0x00292108);
  }
  (*(volatile u16 *)((u32)((u32)&s2s_at_btl_06064166))) = *puVar1;
  (*(volatile u32 *)((u32)((u32)&s2s_at_btl_06064120))) = 0;
  iVar2 = *param_1;
  (*(volatile u32 *)((u32)((u32)&s2s_at_btl_06064160))) = param_1;
  while (iVar2 != 0) {
    s2_at_btl_0605F970(*param_1,param_1[1],param_1[2],param_1[3],param_1[4]);
    param_1 = param_1 + 5;
    iVar2 = *param_1;
  }
  return;
}

/* X1AT_BTL 0x06060CE0: LIB, 2 files */
LIBSYM(X1AT_BTL, 0x060608C0) extern u8 s2s_at_btl_060608C0[];
LIBSYM(X1AT_BTL, 0x06062B58) extern u8 s2s_at_btl_06062B58[];
LIBSYM(X1AT_BTL, 0x06064180) extern u8 s2s_at_btl_06064180[];
LIBSYM(X1AT_BTL, 0x060641B0) extern u8 s2s_at_btl_060641B0[];
LIBSYM(X1AT_BTL, 0x060641EC) extern u8 s2s_at_btl_060641EC[];
LIB(X1AT_BTL, 0x06060CE0) void s2_at_btl_06060CE0(void)
{
  u32 pipe_frame[18];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  int iVar3;
  gh_dword a0;
  int iVar4;
  short *psVar5;
  gh_dword dVar6;
  gh_dword a0_00;
  
  iVar1 = ((s32 (*)())0x06043DA8)();
  if (iVar1 != 0) {
    (*(volatile s8 *)((u32)((u32)&s2s_at_btl_06062B58))) = '\x01';
  }
  iVar1 = 0;
  ((s32 (*)())0x06043E8C)();
  ((gh_dword *)((u8 *)pipe_frame + 0xC))[0] = 0x10000;
  ((gh_dword *)((u8 *)pipe_frame + 0xC))[1] = 0x10000;
  ((gh_dword *)((u8 *)pipe_frame + 0xC))[2] = 0x10000;
  (*(gh_undefined2 *)((u8 *)pipe_frame + 0x18)) = 0;
  (*(gh_undefined2 *)((u8 *)pipe_frame + 0x1A)) = 0;
  (*(gh_undefined2 *)((u8 *)pipe_frame + 0x1C)) = 0;
  a0_00 = 0x2beee0;
  dVar6 = 0x2be7d8;
  psVar5 = (short *)0x2bfa98;
  do {
    if (-1 < *psVar5) {
      (*(int *)((u8 *)pipe_frame + 0x0)) = (int)psVar5[1] << 0x10;
      (*(int *)((u8 *)pipe_frame + 0x4)) = (int)psVar5[2] << 0x10;
      (*(int *)((u8 *)pipe_frame + 0x8)) = (int)psVar5[3] << 0x10;
      if ((*(int *)((u8 *)pipe_frame + 0x0)) < (int)(*(volatile s16 *)((u32)((u32)&s2s_at_btl_060641EC))) << 0x10) {
        a0 = ((u32)((u32)&s2s_at_btl_06064180));
      }
      else {
        a0 = ((u32)((u32)&s2s_at_btl_060641B0));
      }
      ((s32 (*)())FN1ST(0x0600CC60))(a0);
      iVar2 = ((s32 (*)())FN1ST(0x0600C91C))((int)&(*(int *)((u8 *)pipe_frame + 0x0)),0x500000);
      if ((*(volatile s8 *)((u32)((u32)&s2s_at_btl_06062B58))) != '\0') {
        iVar3 = (int)psVar5[3];
        if (iVar3 < 0) {
          iVar3 = iVar3 + 0x1f;
        }
        iVar4 = (int)psVar5[1];
        if (iVar4 < 0) {
          iVar4 = iVar4 + 0x1f;
        }
        iVar3 = ((s32 (*)())0x06043D90)((int)(short)(iVar4 >> 5),(int)(short)(iVar3 >> 5));
        if (iVar3 == 0) goto LAB_06060dfa;
        *(gh_undefined2 *)(dVar6 + 8) = *(gh_undefined2 *)(iVar3 + 8);
        *(gh_undefined2 *)(dVar6 + 4) = *(gh_undefined2 *)(iVar3 + 4);
        *(gh_undefined2 *)(dVar6 + 2) = *(gh_undefined2 *)(iVar3 + 2);
      }
      if ((-1 < iVar2) && (*(short *)(dVar6 + 2) != 0xff)) {
        ((s32 (*)())((u32)&s2s_at_btl_060608C0))(&(*(int *)((u8 *)pipe_frame + 0x0)),((gh_dword *)((u8 *)pipe_frame + 0xC)),&(*(gh_undefined2 *)((u8 *)pipe_frame + 0x18)));
        s1st_slPutPolygon(a0_00);
      }
    }
LAB_06060dfa:
    a0_00 = a0_00 + 0x14;
    dVar6 = dVar6 + 0xc;
    iVar1 = iVar1 + 1;
    psVar5 = psVar5 + 4;
    if (0x95 < iVar1) {
      if ('\0' < (*(volatile s8 *)((u32)((u32)&s2s_at_btl_06062B58)))) {
        (*(volatile s8 *)((u32)((u32)&s2s_at_btl_06062B58))) = (*(volatile s8 *)((u32)((u32)&s2s_at_btl_06062B58))) + -1;
      }
      return;
    }
  } while( 1 );
}

/* X1AT_BTL 0x06060E70: LIB, 2 files */
LIBSYM(X1AT_BTL, 0x06062B54) extern u8 s2s_at_btl_06062B54[];
LIBSYM(X1AT_BTL, 0x06064180) extern u8 s2s_at_btl_06064180[];
LIBSYM(X1AT_BTL, 0x060641B0) extern u8 s2s_at_btl_060641B0[];
LIBSYM(X1AT_BTL, 0x060641E0) extern u8 s2s_at_btl_060641E0[];
LIBSYM(X1AT_BTL, 0x060641E4) extern u8 s2s_at_btl_060641E4[];
LIB(X1AT_BTL, 0x06060E70) void s2_at_btl_06060E70(void)
{
  int a0;
  int iVar1;
  int iVar2;
  
  ((s32 (*)())0x06015620)();
  ((s32 (*)())0x0601568A)(0);
  s1st_slLookAt(0x6023ae0,0x6023ad0,(int)(*(volatile s16 *)0x06023A1C));
  ((s32 (*)())FN1ST(0x0600A274))(((u32)((u32)&s2s_at_btl_060641B0)));
  iVar1 = (*(volatile u32 *)((u32)((u32)&s2s_at_btl_060641E4)));
  iVar2 = *(int *)((*(volatile u32 *)((u32)((u32)&s2s_at_btl_060641E0))) + 0x14);
  a0 = ((s32 (*)())FN1ST(0x06005804))((int)(*(volatile s16 *)((u32)((u32)&s2s_at_btl_06062B54))));
  iVar1 = s1st_slMulFX(a0,iVar1);
  s1st_slTranslate(*(int *)((*(volatile u32 *)((u32)((u32)&s2s_at_btl_060641E0))) + 0xc) + 0xfe2c0000,*(int *)((*(volatile u32 *)((u32)((u32)&s2s_at_btl_060641E0))) + 0x10) + iVar1
                   ,iVar2 + 0xfc580000);
  ((s32 (*)())FN1ST(0x0600A274))(((u32)((u32)&s2s_at_btl_06064180)));
  ((s32 (*)())0x06015650)();
  (*(volatile s16 *)((u32)((u32)&s2s_at_btl_06062B54))) = (*(volatile s16 *)((u32)((u32)&s2s_at_btl_06062B54))) + 0x2000;
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTL201 ---- */
extern void s2_btl201_0605E36C(void);
extern void s2_btl201_0605E524(void);
extern gh_uint s2_btl201_06060790(short param_1,short param_2);
extern gh_undefined1 s2_btl201_0606080C(short param_1,short param_2);
extern short * s2_btl201_06060884(gh_word param_1);
extern gh_undefined1 s2_btl201_06060954(short param_1);
/* X1BTL201 0x0605E36C: LIB, 8 files */
LIB(X1BTL201, 0x0605E36C) void s2_btl201_0605E36C(void)
{
  int iVar1;
  int a0;
  
  a0 = 0x80;
  do {
    iVar1 = x002_get_unit_record(a0);
    if ((*(short *)(iVar1 + 0x82) < 1) && (MON_LEGACY((char *)iVar1) == '_')) {
      iVar1 = x012_unit_slot_param(a0);
      x002_flag_set((int)(short)iVar1);
    }
    a0 = (int)(short)((short)a0 + 1);
  } while (a0 < 0xbc);
  return;
}

/* X1BTL201 0x0605E524: LIB, 3 files */
LIBSYM(X1BTL201, 0x060624B0) extern u8 s2s_btl201_060624B0[];
LIB(X1BTL201, 0x0605E524) void s2_btl201_0605E524(void)
{
  int iVar1;
  gh_uint uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  gh_ushort *puVar6;
  
  iVar1 = ((s32 (*)())0x06043E5C)();
  iVar4 = *(int *)(iVar1 + 0x9c);
  if (iVar4 < 0) {
    iVar4 = iVar4 + 0xffff;
  }
  iVar4 = 0x8b - ((int)(short)((gh_uint)iVar4 >> 0x10) - (int)*(short *)(iVar1 + 0x1e));
  iVar1 = 0x48;
  if (-1 < iVar4) {
    if (iVar4 < 0x81) {
      iVar1 = iVar4 * 0x36;
      if (iVar1 < 0) {
        iVar1 = iVar1 + 0x7f;
      }
      ((s32 (*)())0x06020DFE)();
      iVar1 = 0x48 - iVar1;
    }
    else {
      iVar1 = 0x12;
    }
  }
  puVar6 = (gh_ushort *)((u32)((u32)&s2s_btl201_060624B0));
  iVar5 = 0;
  do {
    uVar2 = 0x1f;
    if (iVar4 <= iVar5) {
      if (iVar5 < iVar4 + iVar1) {
        iVar3 = s1st___sdivsi3((iVar5 - iVar4) * 0x12,iVar1);
        uVar2 = 0x1eU - iVar3 & 0xffff;
      }
      else {
        uVar2 = 0xc;
      }
    }
    *puVar6 = (gh_ushort)((uVar2 & 0x1f) << 10) | (gh_ushort)((uVar2 & 0x1f) << 5) | (gh_ushort)uVar2 & 0x1f
              | 0x8000;
    iVar5 = iVar5 + 1;
    puVar6 = puVar6 + 1;
  } while (iVar5 < 0x100);
  return;
}

/* X1BTL201 0x06060790: LIB, 36 files */
LIBSYM(X1BTL201, 0x0606228C) extern u8 s2s_btl201_0606228C[];
LIB(X1BTL201, 0x06060790) gh_uint s2_btl201_06060790(short param_1,short param_2)
{
  int iVar1;
  gh_uint uVar2;
  
  iVar1 = x002_get_unit_record((int)param_2);
  if (((*(char *)(iVar1 + 0x97) == '\0') || (MON_LEGACY((char *)iVar1) != 'Y')) &&
     (*(char *)(iVar1 + 0x97) == '\0')) {
    iVar1 = x002_get_unit_record((int)param_1);
    uVar2 = 0;
    do {
      if ((gh_uint)*(gh_byte *)(*(int *)((gh_uint)*(gh_byte *)(iVar1 + 0x51) * 4 + ((u32)((u32)&s2s_btl201_0606228C))) + uVar2) ==
          ((int)param_2 & 0xffU)) {
        return uVar2;
      }
      uVar2 = uVar2 + 1 & 0xff;
    } while (uVar2 < 0x28);
  }
  return 0;
}

/* X1BTL201 0x0606080C: LIB, 36 files */
LIBSYM(X1BTL201, 0x060623CC) extern u8 s2s_btl201_060623CC[];
LIB(X1BTL201, 0x0606080C) gh_undefined1 s2_btl201_0606080C(short param_1,short param_2)
{
  int iVar1;
  gh_undefined1 uVar2;
  int a0;
  
  a0 = (int)param_2;
  iVar1 = x002_get_unit_record(a0);
  if ((*(char *)(iVar1 + 0x97) == '\0') || (MON_LEGACY((char *)iVar1) != 'Y')) {
    uVar2 = 0;
    if (a0 < 0x80) {
      if (*(char *)(iVar1 + 0x97) == '\0') {
        iVar1 = x002_get_unit_record((int)param_1);
        uVar2 = *(gh_undefined1 *)(a0 + *(int *)((gh_uint)*(gh_byte *)(iVar1 + 0x51) * 4 + ((u32)((u32)&s2s_btl201_060623CC))));
      }
      else {
        uVar2 = 0;
      }
    }
  }
  else {
    uVar2 = 7;
  }
  return uVar2;
}

/* X1BTL201 0x06060884: LIB, 22 files */
LIBSYM(X1BTL201, 0x06062098) extern u8 s2s_btl201_06062098[];
LIB(X1BTL201, 0x06060884) short * s2_btl201_06060884(gh_word param_1)
{
  int iVar1;
  gh_word wVar2;
  short sVar3;
  int iVar4;
  short *psVar5;
  
  wVar2 = 0x80;
  iVar4 = 0;
  do {
    psVar5 = *(short **)((*(u8 *volatile *)((u32)((u32)&s2s_btl201_06062098))) + iVar4 * 4);
    if (psVar5 != (short *)0x0) {
      sVar3 = 0;
      if (0 < *psVar5) {
        do {
          iVar1 = (int)sVar3;
          if ((-1 < psVar5[iVar1 * 0x1a + 5]) && (-1 < psVar5[iVar1 * 0x1a + 6])) {
            if ((wVar2 == param_1) ||
               ((psVar5[iVar1 * 0x1a + 5] == 0x5b &&
                (*(gh_byte *)(psVar5 + iVar1 * 0x1a + 0xb) == param_1)))) {
              return psVar5 + iVar1 * 0x1a + 5;
            }
            wVar2 = wVar2 + 1;
          }
          sVar3 = sVar3 + 1;
        } while (sVar3 < *psVar5);
      }
    }
    iVar4 = (int)(short)((short)iVar4 + 1);
    if (3 < iVar4) {
      return (short *)0x0;
    }
  } while( 1 );
}

/* X1BTL201 0x06060954: LIB, 22 files */
LIB(X1BTL201, 0x06060954) gh_undefined1 s2_btl201_06060954(short param_1)
{
  u32 pipe_frame[44];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  
  iVar1 = x002_get_leader();
  ((short *)((u8 *)pipe_frame + 0x94))[0] = 0;
  iVar2 = x012_AI((int)param_1,(int)((short *)((u8 *)pipe_frame + 0x0)),(int)((short *)((u8 *)pipe_frame + 0x94)),0,0);
  if ((short)iVar2 == 1) {
    iVar2 = 0;
    if (((short *)((u8 *)pipe_frame + 0x94))[0] < 1) {
      return 0;
    }
    do {
      if (((short *)((u8 *)pipe_frame + 0x0))[iVar2] == (short)iVar1) {
        return 1;
      }
      iVar2 = (int)(short)((short)iVar2 + 1);
    } while (iVar2 < ((short *)((u8 *)pipe_frame + 0x94))[0]);
  }
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTL202 ---- */
extern void s2_btl202_0605F694(int param_1);
extern gh_undefined1 s2_btl202_0605FB84(int param_1);
extern void s2_btl202_0605FBEC(void);
extern void s2_btl202_0605FCCC(void);
extern void s2_btl202_0605FD60(void);
extern void s2_btl202_0606275C(void);
/* X1BTL202 0x0605F694: LIB, 6 files */
LIBSYM(X1BTL202, 0x06062E74) extern u8 s2s_btl202_06062E74[];
LIB(X1BTL202, 0x0605F694) void s2_btl202_0605F694(int param_1)
{
  int iVar1;
  
  iVar1 = ((s32 (*)())FN1ST(0x060057E0))((int)(*(volatile s16 *)((u32)((u32)&s2s_btl202_06062E74))));
  *(gh_dword *)(param_1 + 0x10) = iVar1 - 0xbbccccU;
  *(gh_dword *)(param_1 + 0x40) = iVar1 - 0xbbccccU;
  (*(volatile s16 *)((u32)((u32)&s2s_btl202_06062E74))) = (*(volatile s16 *)((u32)((u32)&s2s_btl202_06062E74))) + 0x444;
  return;
}

/* X1BTL202 0x0605FB84: LIB, 4 files */
LIB(X1BTL202, 0x0605FB84) gh_undefined1 s2_btl202_0605FB84(int param_1)
{
  u32 pipe_frame[40];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  short *psVar5;
  
  psVar5 = ((short *)((u8 *)pipe_frame + 0x0));
  iVar1 = bank_s2_force_list(1,((short *)((u8 *)pipe_frame + 0x0)));
  iVar4 = 0;
  if (0 < iVar1) {
    do {
      iVar2 = x002_get_unit_record((int)*psVar5);
      iVar3 = 0;
      do {
        iVar3 = iVar3 + 1;
        if (*(short *)(iVar2 + 0x30) == param_1) {
          return 1;
        }
        iVar2 = iVar2 + 2;
      } while (iVar3 < 4);
      iVar4 = iVar4 + 1;
      psVar5 = psVar5 + 1;
    } while (iVar4 < iVar1);
  }
  return 0;
}

/* X1BTL202 0x0605FBEC: LIB, 14 files */
LIBSYM(X1BTL202, 0x06060DE4) extern u8 s2s_btl202_06060DE4[];
LIBSYM(X1BTL202, 0x06062F80) extern u8 s2s_btl202_06062F80[];
LIBSYM(X1BTL202, 0x06062F84) extern u8 s2s_btl202_06062F84[];
LIBSYM(X1BTL202, 0x06062F88) extern u8 s2s_btl202_06062F88[];
LIBSYM(X1BTL202, 0x060651C4) extern u8 s2s_btl202_060651C4[];
LIBSYM(X1BTL202, 0x06065258) extern u8 s2s_btl202_06065258[];
LIB(X1BTL202, 0x0605FBEC) void s2_btl202_0605FBEC(void)
{
  int iVar1;
  short sVar2;
  short sVar3;
  u32 uVar4;
  int iVar5;
  int iVar6;
  
  sVar3 = (*(volatile s16 *)((u32)((u32)&s2s_btl202_06062F80)));
  sVar2 = sVar3 - (sVar3 / 0x2e) * 0x2e;
  (*(volatile s16 *)((u32)((u32)&s2s_btl202_06062F80))) = sVar3 + 1;
  iVar1 = ((s32 (*)())FN1ST(0x060057E0))((int)(short)(sVar2 * 0x590));
  uVar4 = s1st_slMulFX(0x10000,iVar1 + 0x10000);
  (*(volatile u32 *)((u32)((u32)&s2s_btl202_060651C4))) = uVar4;
  ((s32 (*)())0x06043E44)
            ((*(volatile s32 *)((u32)((u32)&s2s_btl202_06062F88))),
             (*(short *)((*(volatile u32 *)((u32)((u32)&s2s_btl202_06065258))) + MAPHDR_S12(0x46)) + 6) * 0x10000 -
             ((int)(((uVar4 & 0x80000000) != 0) + uVar4) >> 1),
             (*(volatile s32 *)((u32)((u32)&s2s_btl202_06062F84))) + uVar4);
  iVar5 = (*(volatile s32 *)((u32)((u32)&s2s_btl202_06062F84))) + 0xccc;
  (*(volatile s32 *)((u32)((u32)&s2s_btl202_06062F84))) = iVar5;
  iVar6 = (*(volatile s32 *)((u32)((u32)&s2s_btl202_06062F88))) + 0x51e;
  (*(volatile s32 *)((u32)((u32)&s2s_btl202_06062F88))) = iVar6;
  if ((int)0x75300000 < iVar5) {
    (*(volatile s32 *)((u32)((u32)&s2s_btl202_06062F84))) = 0;
  }
  if ((int)0x75300000 < iVar6) {
    (*(volatile s32 *)((u32)((u32)&s2s_btl202_06062F88))) = 0;
  }
  ((s32 (*)())((u32)&s2s_btl202_06060DE4))(0x10000);
  return;
}

/* X1BTL202 0x0605FCCC: LIB, 4 files */
LIBSYM(X1BTL202, 0x060607B0) extern u8 s2s_btl202_060607B0[];
LIBSYM(X1BTL202, 0x06060830) extern u8 s2s_btl202_06060830[];
LIBSYM(X1BTL202, 0x06060D78) extern u8 s2s_btl202_06060D78[];
LIBSYM(X1BTL202, 0x06062F58) extern u8 s2s_btl202_06062F58[];
LIBSYM(X1BTL202, 0x06062F8C) extern u8 s2s_btl202_06062F8C[];
LIBSYM(X1BTL202, 0x06065250) extern u8 s2s_btl202_06065250[];
LIBSYM(X1BTL202, 0x06065254) extern u8 s2s_btl202_06065254[];
LIBSYM(X1BTL202, 0x06065258) extern u8 s2s_btl202_06065258[];
LIB(X1BTL202, 0x0605FCCC) void s2_btl202_0605FCCC(void)
{
  gh_undefined4 pipe_r0;
  
  (*(char *volatile *)((u32)((u32)&s2s_btl202_06065258))) = (char *)*(*(u32 *volatile *)0x00290000);
  if ((((int)*(*(char *volatile *)((u32)((u32)&s2s_btl202_06065258))) & 2U) == 0) || (((int)*(*(char *volatile *)((u32)((u32)&s2s_btl202_06065258))) & 0x80U) != 0)) {
    (*(volatile u32 *)((u32)((u32)&s2s_btl202_06065254))) = 0x29210c;
    (*(volatile u16 *)((u32)((u32)&s2s_btl202_06065250))) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)((u32)((u32)&s2s_btl202_06065254))) = 0x60a000c;
    (*(volatile u16 *)((u32)((u32)&s2s_btl202_06065250))) = (*(volatile s16 *)0x060A0008);
  }
  ((s32 (*)())((u32)&s2s_btl202_060607B0))();
  ((s32 (*)())((u32)&s2s_btl202_06060830))(((u32)((u32)&s2s_btl202_06062F58)));
  ((s32 (*)())((u32)&s2s_btl202_06060D78))(0x66,0x200000);
  pipe_r0 = ((s32 (*)())((s32 (*)())0x06043D24))(((u32)((u32)&s2s_btl202_06062F8C)));
  return;
}

/* X1BTL202 0x0605FD60: LIB, 3 files */
LIB(X1BTL202, 0x0605FD60) void s2_btl202_0605FD60(void)
{
  int iVar1;
  gh_uint uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  gh_ushort *puVar6;
  
  iVar1 = ((s32 (*)())0x06043E5C)();
  iVar4 = *(int *)(iVar1 + 0x9c);
  if (iVar4 < 0) {
    iVar4 = iVar4 + 0xffff;
  }
  iVar4 = 0x77 - ((int)(short)((gh_uint)iVar4 >> 0x10) - (int)*(short *)(iVar1 + 0x1e));
  iVar1 = 0x5a;
  if (-1 < iVar4) {
    if (iVar4 < 0x81) {
      iVar1 = iVar4 * 0x36;
      if (iVar1 < 0) {
        iVar1 = iVar1 + 0x7f;
      }
      ((s32 (*)())0x06020DFE)();
      iVar1 = 0x48 - iVar1;
    }
    else {
      iVar1 = 0x12;
    }
  }
  puVar6 = (gh_ushort *)0x25f00600;
  iVar5 = 0;
  do {
    uVar2 = 0x1f;
    if (iVar4 <= iVar5) {
      if (iVar5 < iVar4 + iVar1) {
        iVar3 = s1st___sdivsi3((iVar5 - iVar4) * 0x12,iVar1);
        uVar2 = 0x1eU - iVar3 & 0xffff;
      }
      else {
        uVar2 = 0xc;
      }
    }
    *puVar6 = (gh_ushort)((uVar2 & 0x1f) << 10) | (gh_ushort)((uVar2 & 0x1f) << 5) | (gh_ushort)uVar2 & 0x1f
              | 0x8000;
    iVar5 = iVar5 + 1;
    puVar6 = puVar6 + 1;
  } while (iVar5 < 0x100);
  iVar1 = s1st_text_cell_addr(0x18,0x18);
  s1st_SGL(iVar4 * 0x10000,iVar1);
  iVar1 = s1st_text_cell_addr(0x18,0x19);
  s1st_SGL(*(*(s16 *volatile *)0x0603CA80) * 0x168,iVar1);
  return;
}

/* X1BTL202 0x0606275C: LIB, 11 files */
LIB(X1BTL202, 0x0606275C) void s2_btl202_0606275C(void)
{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  do {
    iVar1 = x002_get_unit_record(iVar2);
    if ((*(char *)(iVar1 + 0x98) == '\x04') && (0 < *(short *)(iVar1 + 0x82))) {
      x012_unit_move_to_group((int)(short)iVar2,(int)*(gh_undefined1 *)((*(volatile u32 *)0x0602A054) + 0x102),-1);
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0x3c);
  iVar2 = 0x80;
  do {
    iVar1 = x002_get_unit_record(iVar2);
    if ((*(char *)(iVar1 + 0x98) == '\x04') && (0 < *(short *)(iVar1 + 0x82))) {
      *(short *)(iVar1 + 0x82) = 0;
      *(gh_undefined1 *)(iVar1 + 0x99) = 0;
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0xbc);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTL203 ---- */
extern void s2_btl203_06060004(void);
extern void s2_btl203_060600DC(int param_1,gh_uint param_2,gh_ushort param_3);
extern int s2_btl203_06061A70(short param_1,int param_2);
/* X1BTL203 0x06060004: LIB, 2 files */
LIBSYM(X1BTL203, 0x06060A44) extern u8 s2s_btl203_06060A44[];
LIBSYM(X1BTL203, 0x06060AC4) extern u8 s2s_btl203_06060AC4[];
LIBSYM(X1BTL203, 0x0606100C) extern u8 s2s_btl203_0606100C[];
LIBSYM(X1BTL203, 0x06062848) extern u8 s2s_btl203_06062848[];
LIBSYM(X1BTL203, 0x06062898) extern u8 s2s_btl203_06062898[];
LIBSYM(X1BTL203, 0x060628B8) extern u8 s2s_btl203_060628B8[];
LIBSYM(X1BTL203, 0x06065A00) extern u8 s2s_btl203_06065A00[];
LIBSYM(X1BTL203, 0x06065A04) extern u8 s2s_btl203_06065A04[];
LIBSYM(X1BTL203, 0x06065A08) extern u8 s2s_btl203_06065A08[];
LIB(X1BTL203, 0x06060004) void s2_btl203_06060004(void)
{
  gh_undefined4 uVar1;
  gh_dword dVar2;
  
  (*(char *volatile *)((u32)((u32)&s2s_btl203_06065A08))) = (char *)*(*(u32 *volatile *)0x00290000);
  if ((((int)*(*(char *volatile *)((u32)((u32)&s2s_btl203_06065A08))) & 2U) == 0) || (((int)*(*(char *volatile *)((u32)((u32)&s2s_btl203_06065A08))) & 0x80U) != 0)) {
    (*(volatile u32 *)((u32)((u32)&s2s_btl203_06065A04))) = 0x29210c;
    (*(volatile u16 *)((u32)((u32)&s2s_btl203_06065A00))) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)((u32)((u32)&s2s_btl203_06065A04))) = 0x60a000c;
    (*(volatile u16 *)((u32)((u32)&s2s_btl203_06065A00))) = (*(volatile s16 *)0x060A0008);
  }
  ((s32 (*)())((u32)&s2s_btl203_06060A44))();
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x04') {
    dVar2 = ((u32)((u32)&s2s_btl203_06062898));
  }
  else {
    ((s32 (*)())((u32)&s2s_btl203_0606100C))(0x66,0x200000);
    ((s32 (*)())0x06043D24)(((u32)((u32)&s2s_btl203_060628B8)));
    dVar2 = ((u32)((u32)&s2s_btl203_06062848));
  }
  uVar1 = ((s32 (*)())((u32)&s2s_btl203_06060AC4))(dVar2);
  return;
}

/* X1BTL203 0x060600DC: LIB, 2 files */
LIBSYM(X1BTL203, 0x06065A04) extern u8 s2s_btl203_06065A04[];
LIB(X1BTL203, 0x060600DC) void s2_btl203_060600DC(int param_1,gh_uint param_2,gh_ushort param_3)
{
  int iVar1;
  gh_uint *puVar2;
  gh_ushort *puVar3;
  int iVar4;
  int iVar5;
  
  iVar1 = 0;
  puVar2 = (gh_uint *)((*(volatile u32 *)((u32)((u32)&s2s_btl203_06065A04))) + param_1 * 0x3c);
  do {
    iVar4 = *(int *)((*puVar2 & 0x7fffffff) + 0xc);
    iVar5 = 0;
    if (0 < iVar4) {
      puVar3 = (gh_ushort *)(*(int *)((*puVar2 & 0x7fffffff) + 0x10) + 2);
      do {
        if (*puVar3 == param_2) {
          *puVar3 = param_3;
        }
        iVar5 = iVar5 + 1;
        puVar3 = puVar3 + 6;
      } while (iVar5 < iVar4);
    }
    iVar1 = iVar1 + 1;
    puVar2 = puVar2 + 1;
  } while (iVar1 < 8);
  return;
}

/* X1BTL203 0x06061A70: LIB, 6 files */
LIBSYM(X1BTL203, 0x06064D98) extern u8 s2s_btl203_06064D98[];
LIB(X1BTL203, 0x06061A70) int s2_btl203_06061A70(short param_1,int param_2)
{
  u32 pipe_frame[46];   /* the stack locals at Ghidra's offsets */
  short sVar2;
  int iVar1;
  int iVar3;
  int iVar4;
  int iVar5;
  
  sVar2 = bank_s2_force_list(1,((short *)((u8 *)pipe_frame + 0x0)));
  iVar4 = (int)sVar2;
  if (param_2 == -1) {
    iVar1 = 0;
    if (0 < iVar4) {
      do {
        iVar3 = x002_get_unit_record((int)((short *)((u8 *)pipe_frame + 0x0))[iVar1]);
        iVar5 = 0;
        do {
          if (*(short *)(iVar5 * 2 + iVar3 + 0x30) == param_1) {
            return iVar3;
          }
          iVar5 = (int)(short)((short)iVar5 + 1);
        } while (iVar5 < 4);
        iVar1 = (int)(short)((short)iVar1 + 1);
      } while (iVar1 < iVar4);
    }
  }
  else {
    iVar1 = x002_flag_test(param_2);
    iVar3 = 0;
    if ((iVar1 == 0) && (0 < iVar4)) {
      do {
        iVar1 = x002_get_unit_record((int)((short *)((u8 *)pipe_frame + 0x0))[iVar3]);
        iVar5 = 0;
        do {
          if (*(short *)(iVar5 * 2 + iVar1 + 0x30) == param_1) {
            iVar4 = x002_flag_set(0x290);
            return iVar4;
          }
          iVar5 = (int)(short)((short)iVar5 + 1);
        } while (iVar5 < 4);
        iVar3 = (int)(short)((short)iVar3 + 1);
      } while (iVar3 < iVar4);
    }
  }
  iVar4 = 0x80;
  do {
    iVar3 = x002_get_unit_record(iVar4);
    iVar1 = 0;
    do {
      iVar5 = iVar1;
      if (MON_LEGACY((char *)iVar3) == *(char *)(iVar5 + ((u32)((u32)&s2s_btl203_06064D98)))) {
        *(gh_undefined1 *)(iVar3 + 0x98) = 0;
        *(gh_undefined1 *)(iVar3 + 0x99) = 0;
        *(gh_undefined2 *)(iVar3 + 0x82) = 0;
      }
      iVar1 = (int)(short)((short)iVar5 + 1);
    } while (iVar1 < 6);
    iVar4 = (int)(short)((short)iVar4 + 1);
  } while (iVar4 < 0xbc);
  return iVar5;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BLANJI ---- */
extern void s2_blanji_0605E06C(void);
extern int s2_blanji_0605E4FC(int param_1,int param_2);
/* X1BLANJI 0x0605E06C: LIB, 2 files */
LIB(X1BLANJI, 0x0605E06C) void s2_blanji_0605E06C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  bank_s2_file_load(0x2ea,0);
  bank_s2_file_load(0x176,0);
  (*(volatile u32 *)0x06023B04) = 0x990;
  x022_say(-1,0x80);
  while ((*(volatile u16 *)0x060214AC) != 0) {
    s1st_wait_frames(1);
  }
  iVar1 = (*(gh_code *)0x606809c)(0);
  x003_windows_close_all();
  if (iVar1 == 0) {
    bank_s2_file_load(0x2ea,0x200000);
    bank_s2_file_load(0x176,0x6078000);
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

/* X1BLANJI 0x0605E4FC: LIB, 2 files */
LIB(X1BLANJI, 0x0605E4FC) int s2_blanji_0605E4FC(int param_1,int param_2)
{
  int iVar1;
  
  x022_portrait_open(param_1,0x2c,0x34,0x80);
  bank_s2_file_load_wait(0x177,0x6078000);
  iVar1 = 0x5a;
  x003_msg_window(param_2,0x5a,0x14,0x81);
  s1st_load_wait();
  do {
    iVar1 = x033_set_class(0,iVar1);
    x003_windows_close_all();
    switch(iVar1) {
    case 1:
      x033_apply_pending_exp(param_2 + 1, 0x975);
      break;
    case 2:
      x033_level_to(param_2 + 6,0x975);
      break;
    case 3:
      x002_force_party_resize(0xc);
      iVar1 = bank_s2_force_list(2,0);
      if (iVar1 == 0) {
        x003_msg_window(param_2 + 0x11,0x5a,0x14,0x81);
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

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTL207 ---- */
extern gh_undefined4 s2_btl207_0605F2B0(void);
extern void s2_btl207_0605F32C(void);
extern void s2_btl207_0605F384(void);
extern void s2_btl207_0605F4E0(int param_1,gh_uint param_2);
extern void s2_btl207_06060E04(void);
extern void s2_btl207_06061320(gh_undefined4 param_1,gh_uint param_2);
/* X1BTL207 0x0605F2B0: LIB, 2 files */
LIB(X1BTL207, 0x0605F2B0) gh_undefined4 s2_btl207_0605F2B0(void)
{
  x002_force_nibble_set(0x6c,0);
  return 0;
}

/* X1BTL207 0x0605F32C: LIB, 7 files */
LIBSYM(X1BTL207, 0x0606048C) extern u8 s2s_btl207_0606048C[];
LIBSYM(X1BTL207, 0x06061AA8) extern u8 s2s_btl207_06061AA8[];
LIBSYM(X1BTL207, 0x06064F64) extern u8 s2s_btl207_06064F64[];
LIB(X1BTL207, 0x0605F32C) void s2_btl207_0605F32C(void)
{
  ((s32 (*)())0x06043E44)
            ((int)*(short *)((*(volatile u32 *)((u32)((u32)&s2s_btl207_06064F64))) + MAPHDR_S12(0x44)) << 0x10,
             (int)*(short *)((*(volatile u32 *)((u32)((u32)&s2s_btl207_06064F64))) + MAPHDR_S12(0x46)) << 0x10,(*(volatile s32 *)((u32)((u32)&s2s_btl207_06061AA8))));
  (*(volatile s32 *)((u32)((u32)&s2s_btl207_06061AA8))) = (*(volatile s32 *)((u32)((u32)&s2s_btl207_06061AA8))) + -0x1999;
  if ((int)0x75300000 < (*(volatile s32 *)((u32)((u32)&s2s_btl207_06061AA8)))) {
    (*(volatile s32 *)((u32)((u32)&s2s_btl207_06061AA8))) = 0;
  }
  ((s32 (*)())((u32)&s2s_btl207_0606048C))(0x20000);
  return;
}

/* X1BTL207 0x0605F384: LIB, 3 files */
LIBSYM(X1BTL207, 0x0605FE58) extern u8 s2s_btl207_0605FE58[];
LIBSYM(X1BTL207, 0x0605FED8) extern u8 s2s_btl207_0605FED8[];
LIBSYM(X1BTL207, 0x06060420) extern u8 s2s_btl207_06060420[];
LIBSYM(X1BTL207, 0x0606051C) extern u8 s2s_btl207_0606051C[];
LIBSYM(X1BTL207, 0x06061A80) extern u8 s2s_btl207_06061A80[];
LIBSYM(X1BTL207, 0x06061AAC) extern u8 s2s_btl207_06061AAC[];
LIBSYM(X1BTL207, 0x06064ED0) extern u8 s2s_btl207_06064ED0[];
LIBSYM(X1BTL207, 0x06064ED4) extern u8 s2s_btl207_06064ED4[];
LIBSYM(X1BTL207, 0x06064EE0) extern u8 s2s_btl207_06064EE0[];
LIBSYM(X1BTL207, 0x06064F60) extern u8 s2s_btl207_06064F60[];
LIBSYM(X1BTL207, 0x06064F64) extern u8 s2s_btl207_06064F64[];
LIB(X1BTL207, 0x0605F384) void s2_btl207_0605F384(void)
{
  gh_undefined2 *puVar1;
  int iVar2;
  
  (*(char *volatile *)((u32)((u32)&s2s_btl207_06064F64))) = (char *)*(*(u32 *volatile *)0x00290000);
  if ((((int)*(*(char *volatile *)((u32)((u32)&s2s_btl207_06064F64))) & 2U) == 0) || (((int)*(*(char *volatile *)((u32)((u32)&s2s_btl207_06064F64))) & 0x80U) != 0)) {
    (*(volatile u32 *)((u32)((u32)&s2s_btl207_06064F60))) = 0x29210c;
    (*(volatile u16 *)((u32)((u32)&s2s_btl207_06064ED0))) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)((u32)((u32)&s2s_btl207_06064F60))) = 0x60a000c;
    (*(volatile u16 *)((u32)((u32)&s2s_btl207_06064ED0))) = (*(volatile s16 *)0x060A0008);
  }
  ((s32 (*)())((u32)&s2s_btl207_0605FE58))();
  ((s32 (*)())((u32)&s2s_btl207_0605FED8))(((u32)((u32)&s2s_btl207_06061A80)));
  ((s32 (*)())((u32)&s2s_btl207_0606051C))();
  ((s32 (*)())0x06043D24)(((u32)((u32)&s2s_btl207_06061AAC)));
  ((s32 (*)())((u32)&s2s_btl207_06060420))(0x41,0x200000);
  iVar2 = 0;
  puVar1 = (gh_undefined2 *)((u32)((u32)&s2s_btl207_06064EE0));
  do {
    *puVar1 = 0;
    iVar2 = iVar2 + 1;
    puVar1 = puVar1 + 1;
  } while (iVar2 < 0x40);
  (*(volatile u32 *)((u32)((u32)&s2s_btl207_06064ED4))) = s1st_vdp1_slot_find_free();
  s1st_vdp1_slot_alloc((*(volatile u32 *)((u32)((u32)&s2s_btl207_06064ED4))),8,8,1,((u32)((u32)&s2s_btl207_06064EE0)),0);
  s2_btl207_0605F4E0(0x72,0x91);
  s2_btl207_0605F4E0(0x84,0x91);
  s2_btl207_0605F4E0(0x87,0x91);
  s2_btl207_0605F4E0(0x6f,0x91);
  s2_btl207_0605F4E0(0x78,0x91);
  s2_btl207_0605F4E0(0x7b,0x91);
  s2_btl207_0605F4E0(0x7e,0x91);
  s2_btl207_0605F4E0(0x81,0x91);
  s2_btl207_0605F4E0(0x75,0x91);
  return;
}

/* X1BTL207 0x0605F4E0: LIB, 5 files */
LIBSYM(X1BTL207, 0x06064ED4) extern u8 s2s_btl207_06064ED4[];
LIBSYM(X1BTL207, 0x06064F60) extern u8 s2s_btl207_06064F60[];
LIB(X1BTL207, 0x0605F4E0) void s2_btl207_0605F4E0(int param_1,gh_uint param_2)
{
  int iVar1;
  int *piVar2;
  gh_ushort *puVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  gh_ushort *puVar7;
  
  iVar5 = 0;
  piVar2 = (int *)((*(volatile u32 *)((u32)((u32)&s2s_btl207_06064F60))) + param_1 * 0x3c);
  do {
    iVar4 = *(int *)(*piVar2 + 0xc);
    iVar6 = 0;
    iVar1 = *(int *)(*piVar2 + 0x10);
    if (0 < iVar4) {
      puVar7 = (gh_ushort *)(iVar1 + 2);
      puVar3 = (gh_ushort *)(iVar1 + 4);
      do {
        if (*puVar7 == param_2) {
          *puVar3 = *puVar3 | 0x40;
          *puVar7 = (gh_ushort)(*(volatile u32 *)((u32)((u32)&s2s_btl207_06064ED4)));
        }
        puVar7 = puVar7 + 6;
        iVar6 = iVar6 + 1;
        puVar3 = puVar3 + 6;
      } while (iVar6 < iVar4);
    }
    iVar5 = iVar5 + 1;
    piVar2 = piVar2 + 1;
  } while (iVar5 < 8);
  return;
}

/* X1BTL207 0x06060E04: LIB, 5 files */
LIBSYM(X1BTL207, 0x06063C9C) extern u8 s2s_btl207_06063C9C[];
LIB(X1BTL207, 0x06060E04) void s2_btl207_06060E04(void)
{
  gh_uint uVar1;
  gh_uint uVar2;
  gh_ushort uVar3;
  int iVar4;
  int iVar5;
  gh_uint uVar6;
  gh_uint uVar7;
  int iVar8;
  
  iVar8 = 0;
  do {
    uVar7 = 0;
    do {
      if (iVar8 == 0) {
        uVar1 = uVar7;
        if ((int)uVar7 < 0) {
          uVar1 = uVar7 + 7;
        }
        uVar6 = ((int)uVar1 >> 3) + 0x17;
        if (0x1f < (int)uVar6) {
          uVar6 = 0x1f;
        }
        uVar1 = uVar7;
        if ((int)uVar7 < 0) {
          uVar1 = uVar7 + 7;
        }
        iVar5 = (uVar7 & 1) * 2;
        iVar4 = ((int)uVar1 >> 3) + iVar5 + 8;
        if (0x1f < iVar4) {
          iVar4 = 0x1f;
        }
        uVar3 = (gh_ushort)iVar4;
        uVar1 = uVar7;
        if ((int)uVar7 < 0) {
          uVar1 = uVar7 + 7;
        }
        uVar1 = iVar5 + 10 + ((int)uVar1 >> 3);
        if (0x1f < (int)uVar1) {
          uVar1 = 0x1f;
        }
LAB_06060f7c:
        uVar3 = (gh_ushort)((uVar6 & 0x1f) << 10) | (gh_ushort)((uVar1 & 0x1f) << 5) | uVar3 & 0x1f |
                0x8000;
      }
      else {
        if (iVar8 == 1) {
          uVar1 = uVar7 - 0x36;
        }
        else {
          uVar1 = 0x75 - uVar7;
        }
        uVar3 = 0;
        if ((-1 < (int)uVar1) && ((0x31 < (int)uVar1 || ((uVar1 & 8) != 0)))) {
          uVar6 = uVar1;
          if ((int)uVar1 < 0) {
            uVar6 = uVar1 + 3;
          }
          uVar6 = ((int)uVar6 >> 2) + 0x19;
          if (0x1f < (int)uVar6) {
            uVar6 = 0x1f;
          }
          uVar2 = uVar1;
          if ((int)uVar1 < 0) {
            uVar2 = uVar1 + 3;
          }
          iVar5 = ((int)uVar2 >> 2) + 8;
          if (0x17 < iVar5) {
            iVar5 = 0x17;
          }
          uVar3 = (gh_ushort)iVar5;
          uVar2 = uVar1;
          if ((int)uVar1 < 0) {
            uVar2 = uVar1 + 3;
          }
          uVar1 = ((int)uVar2 >> 2) + (uVar1 & 1) + 0xb;
          if (0x19 < (int)uVar1) {
            uVar1 = 0x19;
          }
          goto LAB_06060f7c;
        }
      }
      *(gh_ushort *)(iVar8 * 0x100 + ((u32)((u32)&s2s_btl207_06063C9C)) + uVar7 * 2) = uVar3;
      uVar7 = uVar7 + 1;
    } while ((int)uVar7 < 0x80);
    iVar8 = iVar8 + 1;
    if (2 < iVar8) {
      return;
    }
  } while( 1 );
}

/* X1BTL207 0x06061320: LIB, 5 files */
LIBSYM(X1BTL207, 0x06064D9C) extern u8 s2s_btl207_06064D9C[];
LIBSYM(X1BTL207, 0x06064EBC) extern u8 s2s_btl207_06064EBC[];
LIBSYM(X1BTL207, 0x06064EC0) extern u8 s2s_btl207_06064EC0[];
LIB(X1BTL207, 0x06061320) void s2_btl207_06061320(gh_undefined4 param_1,gh_uint param_2)
{
  gh_uint uVar1;
  gh_uint uVar2;
  int iVar3;
  
  uVar1 = (gh_uint)((param_2 & 0x80000000) != 0);
  uVar2 = param_2 + uVar1;
  iVar3 = ((int)uVar2 >> 1) +
          (((int)uVar2 >> 1) / 0x18 + ((int)uVar2 >> 0x1f) + (gh_uint)((uVar2 & 0x80000000) != 0)) *
          -0x18;
  (*(volatile u32 *)((u32)((u32)&s2s_btl207_06064D9C))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s2s_btl207_06064EBC)))));
  (*(volatile u32 *)((u32)((u32)&s2s_btl207_06064D9C + 0x4))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s2s_btl207_06064EC0)))));
  (*(volatile u32 *)((u32)((u32)&s2s_btl207_06064D9C + 0x4))) = (*(volatile u32 *)((u32)((u32)&s2s_btl207_06064D9C + 0x4))) + iVar3 * 0x40;
  (*(volatile u32 *)((u32)((u32)&s2s_btl207_06064D9C + 0x8))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s2s_btl207_06064EC0)))));
  (*(volatile u32 *)((u32)((u32)&s2s_btl207_06064D9C + 0x8))) = (*(volatile u32 *)((u32)((u32)&s2s_btl207_06064D9C + 0x8))) + iVar3 * 0x40;
  (*(volatile u32 *)((u32)((u32)&s2s_btl207_06064D9C + 0xC))) = (0x18 - iVar3) * 0x20;
  (*(volatile u32 *)((u32)((u32)&s2s_btl207_06064D9C + 0x10))) = 0;
  (*(volatile u32 *)((u32)((u32)&s2s_btl207_06064D9C + 0x18))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s2s_btl207_06064EBC)))));
  (*(volatile u32 *)((u32)((u32)&s2s_btl207_06064D9C + 0x18))) = (0x17 - iVar3) * 0x40 + (*(volatile u32 *)((u32)((u32)&s2s_btl207_06064D9C + 0x18)));
  (*(volatile u32 *)((u32)((u32)&s2s_btl207_06064D9C + 0x1C))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s2s_btl207_06064EC0)))));
  (*(volatile u32 *)((u32)((u32)&s2s_btl207_06064D9C + 0x20))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s2s_btl207_06064EC0)))));
  (*(volatile u32 *)((u32)((u32)&s2s_btl207_06064D9C + 0x24))) = iVar3 * 0x20;
  (*(volatile u32 *)((u32)((u32)&s2s_btl207_06064D9C + 0x28))) = 0;
  iVar3 = param_2 + ((int)param_2 / 0x18 + ((int)param_2 >> 0x1f) + uVar1) * -0x18;
  (*(volatile u32 *)((u32)((u32)&s2s_btl207_06064D9C + 0x30))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s2s_btl207_06064EBC + 0x2)))));
  (*(volatile u32 *)((u32)((u32)&s2s_btl207_06064D9C + 0x34))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s2s_btl207_06064EC0)))));
  (*(volatile u32 *)((u32)((u32)&s2s_btl207_06064D9C + 0x34))) = (*(volatile u32 *)((u32)((u32)&s2s_btl207_06064D9C + 0x34))) + iVar3 * 0x40;
  (*(volatile u32 *)((u32)((u32)&s2s_btl207_06064D9C + 0x38))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s2s_btl207_06064EC0 + 0x2)))));
  (*(volatile u32 *)((u32)((u32)&s2s_btl207_06064D9C + 0x38))) = (*(volatile u32 *)((u32)((u32)&s2s_btl207_06064D9C + 0x38))) + iVar3 * 0x40;
  (*(volatile u32 *)((u32)((u32)&s2s_btl207_06064D9C + 0x3C))) = (0x18 - iVar3) * 0x20;
  (*(volatile u32 *)((u32)((u32)&s2s_btl207_06064D9C + 0x40))) = 2;
  (*(volatile u32 *)((u32)((u32)&s2s_btl207_06064D9C + 0x48))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s2s_btl207_06064EBC + 0x2)))));
  (*(volatile u32 *)((u32)((u32)&s2s_btl207_06064D9C + 0x48))) = (0x17 - iVar3) * 0x40 + (*(volatile u32 *)((u32)((u32)&s2s_btl207_06064D9C + 0x48)));
  (*(volatile u32 *)((u32)((u32)&s2s_btl207_06064D9C + 0x4C))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s2s_btl207_06064EC0)))));
  (*(volatile u32 *)((u32)((u32)&s2s_btl207_06064D9C + 0x50))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s2s_btl207_06064EC0 + 0x2)))));
  (*(volatile u32 *)((u32)((u32)&s2s_btl207_06064D9C + 0x54))) = iVar3 * 0x20;
  (*(volatile u32 *)((u32)((u32)&s2s_btl207_06064D9C + 0x58))) = 2;
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTL206 ---- */
extern void s2_btl206_0606098C(void);
extern void s2_btl206_060609F8(void);
extern int s2_btl206_06060AB8(gh_ushort *param_1,gh_ushort *param_2,int param_3,int param_4,int param_5);
extern int s2_btl206_06061004(short *param_1,int param_2);
extern void s2_btl206_06061430(int *param_1);
extern void s2_btl206_06061500(void);
/* X1BTL206 0x0606098C: LIB, 2 files */
LIBSYM(X1BTL206, 0x06063C00) extern u8 s2s_btl206_06063C00[];
LIBSYM(X1BTL206, 0x06063C04) extern u8 s2s_btl206_06063C04[];
LIBSYM(X1BTL206, 0x06063C08) extern u8 s2s_btl206_06063C08[];
LIBSYM(X1BTL206, 0x06065A98) extern u8 s2s_btl206_06065A98[];
LIB(X1BTL206, 0x0606098C) void s2_btl206_0606098C(void)
{
  (*(volatile s16 *)((u32)((u32)&s2s_btl206_06063C00))) = (*(volatile s16 *)((u32)((u32)&s2s_btl206_06063C00))) + 1;
  ((s32 (*)())0x06043E44)((*(volatile s32 *)((u32)((u32)&s2s_btl206_06063C08))),(int)*(short *)((*(volatile u32 *)((u32)((u32)&s2s_btl206_06065A98))) + MAPHDR_S12(0x46)) << 0x10,(*(volatile s32 *)((u32)((u32)&s2s_btl206_06063C04))));
  (*(volatile s32 *)((u32)((u32)&s2s_btl206_06063C04))) = (*(volatile s32 *)((u32)((u32)&s2s_btl206_06063C04))) + 0x2666;
  (*(volatile s32 *)((u32)((u32)&s2s_btl206_06063C08))) = (*(volatile s32 *)((u32)((u32)&s2s_btl206_06063C08))) + -0x4ccc;
  if ((int)0x75300000 < (*(volatile s32 *)((u32)((u32)&s2s_btl206_06063C04)))) {
    (*(volatile s32 *)((u32)((u32)&s2s_btl206_06063C04))) = 0;
  }
  if ((int)0x75300000 < (*(volatile s32 *)((u32)((u32)&s2s_btl206_06063C08)))) {
    (*(volatile s32 *)((u32)((u32)&s2s_btl206_06063C08))) = 0;
  }
  return;
}

/* X1BTL206 0x060609F8: LIB, 3 files */
LIBSYM(X1BTL206, 0x060613B0) extern u8 s2s_btl206_060613B0[];
LIBSYM(X1BTL206, 0x06063BC4) extern u8 s2s_btl206_06063BC4[];
LIBSYM(X1BTL206, 0x06063C0C) extern u8 s2s_btl206_06063C0C[];
LIBSYM(X1BTL206, 0x06065A90) extern u8 s2s_btl206_06065A90[];
LIBSYM(X1BTL206, 0x06065A94) extern u8 s2s_btl206_06065A94[];
LIBSYM(X1BTL206, 0x06065A98) extern u8 s2s_btl206_06065A98[];
LIB(X1BTL206, 0x060609F8) void s2_btl206_060609F8(void)
{
  gh_undefined4 pipe_r0;
  
  (*(char *volatile *)((u32)((u32)&s2s_btl206_06065A98))) = (char *)*(*(u32 *volatile *)0x00290000);
  if ((((int)*(*(char *volatile *)((u32)((u32)&s2s_btl206_06065A98))) & 2U) == 0) || (((int)*(*(char *volatile *)((u32)((u32)&s2s_btl206_06065A98))) & 0x80U) != 0)) {
    (*(volatile u32 *)((u32)((u32)&s2s_btl206_06065A94))) = 0x29210c;
    (*(volatile u16 *)((u32)((u32)&s2s_btl206_06065A90))) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)((u32)((u32)&s2s_btl206_06065A94))) = 0x60a000c;
    (*(volatile u16 *)((u32)((u32)&s2s_btl206_06065A90))) = (*(volatile s16 *)0x060A0008);
  }
  ((s32 (*)())((u32)&s2s_btl206_060613B0))();
  s2_btl206_06061430(((u32)((u32)&s2s_btl206_06063BC4)));
  pipe_r0 = ((s32 (*)())((s32 (*)())0x06043D24))(((u32)((u32)&s2s_btl206_06063C0C)));
  return;
}

/* X1BTL206 0x06060AB8: LIB, 2 files */
LIBSYM(X1BTL206, 0x06060AA4) extern u8 s2s_btl206_06060AA4[];
LIBSYM(X1BTL206, 0x060613DC) extern u8 s2s_btl206_060613DC[];
LIBSYM(X1BTL206, 0x06065A94) extern u8 s2s_btl206_06065A94[];
LIBSYM(X1BTL206, 0x06065B5C) extern u8 s2s_btl206_06065B5C[];
LIB(X1BTL206, 0x06060AB8) int s2_btl206_06060AB8(gh_ushort *param_1,gh_ushort *param_2,int param_3,int param_4,int param_5)
{
  u32 pipe_frame[30];   /* the stack locals at Ghidra's offsets */
  int a1;
  int a0;
  int iVar1;
  gh_uint *puVar2;
  gh_undefined4 *puVar3;
  
  (*(int * *)((u8 *)pipe_frame + 0x2C)) = (int *)0x0;
  puVar3 = (gh_undefined4 *)0x0;
  if (*param_1 == 0xffff) {
    iVar1 = -1;
  }
  else {
    (*(short * *)((u8 *)pipe_frame + 0x38)) = &(*(short *)((u8 *)pipe_frame + 0x18));
    (*(short * *)((u8 *)pipe_frame + 0x3C)) = &(*(short *)((u8 *)pipe_frame + 0x1A));
    (*(gh_ushort * *)((u8 *)pipe_frame + 0x20)) = param_1;
    (*(int *)((u8 *)pipe_frame + 0x24)) = param_3;
    (*(int *)((u8 *)pipe_frame + 0x28)) = param_4;
    (*(gh_ushort * *)((u8 *)pipe_frame + 0x40)) = param_1;
    (*(gh_ushort * *)((u8 *)pipe_frame + 0x44)) = param_2;
    do {
      if (*(char *)((int)(*(gh_ushort * *)((u8 *)pipe_frame + 0x40)) + 3) == '\x01') {
        (*(int * *)((u8 *)pipe_frame + 0x2C)) = (int *)((s32 (*)())((u32)&s2s_btl206_060613DC))();
        if ((*(int * *)((u8 *)pipe_frame + 0x2C)) != (int *)0x0) {
          *(int **)((*(gh_ushort * *)((u8 *)pipe_frame + 0x44)) + 0x1a) = (*(int * *)((u8 *)pipe_frame + 0x2C));
          goto LAB_06060b60;
        }
        *(*(gh_ushort * *)((u8 *)pipe_frame + 0x40)) = 0xfffd;
LAB_06060b52:
        s1st_debug_print(((u32)((u32)&s2s_btl206_06060AA4)),0x18,0x18);
      }
      else {
        puVar3 = (gh_undefined4 *)x005_obj_alloc();
        if (puVar3 == (gh_undefined4 *)0x0) {
          *(*(gh_ushort * *)((u8 *)pipe_frame + 0x40)) = 0xfffd;
          goto LAB_06060b52;
        }
        *(gh_undefined4 **)((*(gh_ushort * *)((u8 *)pipe_frame + 0x44)) + 0x1a) = puVar3;
LAB_06060b60:
        *(*(gh_ushort * *)((u8 *)pipe_frame + 0x44)) = *(*(gh_ushort * *)((u8 *)pipe_frame + 0x40));
        *(gh_undefined1 *)((*(gh_ushort * *)((u8 *)pipe_frame + 0x44)) + 1) = *(gh_undefined1 *)((*(gh_ushort * *)((u8 *)pipe_frame + 0x40)) + 1);
        *(gh_undefined1 *)((int)(*(gh_ushort * *)((u8 *)pipe_frame + 0x44)) + 3) = 0;
        if (*(*(gh_ushort * *)((u8 *)pipe_frame + 0x40)) == 0xfffe) {
          puVar3[0x16] = 0;
          puVar3[3] = (*(int *)((u8 *)pipe_frame + 0x24));
          puVar3[4] = (*(int *)((u8 *)pipe_frame + 0x28));
          puVar3[5] = param_5;
          puVar3[0xf] = (*(int *)((u8 *)pipe_frame + 0x24));
          puVar3[0x10] = (*(int *)((u8 *)pipe_frame + 0x28));
          puVar3[0x11] = param_5;
          *(gh_undefined2 *)((int)puVar3 + 6) = 0;
          *(gh_word *)(puVar3 + 2) = 0x8000;
          *(gh_undefined2 *)((int)puVar3 + 10) = 0;
          puVar3[7] = 0x10000;
          puVar3[8] = 0x10000;
          puVar3[9] = 0x10000;
          *puVar3 = *(gh_undefined4 *)((*(gh_ushort * *)((u8 *)pipe_frame + 0x40)) + 2);
          *(gh_undefined2 *)(puVar3 + 1) = 0;
          *(gh_undefined1 *)(puVar3 + 0x17) = 3;
          puVar3[0xd] = 0x40000;
          puVar3[0xe] = 0x20000;
          puVar3[0x13] = 0x20000;
          puVar3[0x12] = 0x4000;
          puVar3[0x14] = (*(int *)((u8 *)pipe_frame + 0x28));
        }
        else {
          iVar1 = (*(volatile u32 *)((u32)((u32)&s2s_btl206_06065A94)));
          if ((*(*(gh_ushort * *)((u8 *)pipe_frame + 0x40)) & 0x2000) != 0) {
            iVar1 = (*(volatile u32 *)((u32)((u32)&s2s_btl206_06065B5C)));
          }
          puVar2 = (gh_uint *)(iVar1 + ((int)(short)*(*(gh_ushort * *)((u8 *)pipe_frame + 0x40)) & 0xdfffU) * 0x3c);
          if ((*(gh_ushort *)((int)puVar2 + 0x3a) & 8) != 0) {
            *(gh_byte *)((int)(*(gh_ushort * *)((u8 *)pipe_frame + 0x44)) + 3) = *(gh_byte *)((int)(*(gh_ushort * *)((u8 *)pipe_frame + 0x44)) + 3) | 1;
          }
          (*(gh_uint *)((u8 *)pipe_frame + 0x30)) = *puVar2;
          *puVar2 = (*(gh_uint *)((u8 *)pipe_frame + 0x30)) | 0x80000000;
          if (*(char *)((*(gh_ushort * *)((u8 *)pipe_frame + 0x40)) + 1) == -1) {
            (*(int *)((u8 *)pipe_frame + 0x0)) = *(short *)(puVar2 + 8) * -0x10000;
            (*(int *)((u8 *)pipe_frame + 0x4)) = (int)*(short *)((int)puVar2 + 0x22) << 0x10;
            (*(int *)((u8 *)pipe_frame + 0x8)) = *(short *)(puVar2 + 9) * -0x10000;
            *(*(short * *)((u8 *)pipe_frame + 0x38)) = *(short *)((int)puVar2 + 0x26);
            *(*(short * *)((u8 *)pipe_frame + 0x3C)) = *(short *)(puVar2 + 10) + 0x8000;
LAB_06060dfc:
            (*(short *)((u8 *)pipe_frame + 0x1C)) = *(short *)((int)puVar2 + 0x2a);
            (*(gh_uint *)((u8 *)pipe_frame + 0xC)) = puVar2[0xb];
            (*(gh_uint *)((u8 *)pipe_frame + 0x10)) = puVar2[0xc];
            (*(gh_uint *)((u8 *)pipe_frame + 0x14)) = puVar2[0xd];
          }
          else {
            if ((*(gh_ushort * *)((u8 *)pipe_frame + 0x20))[*(char *)((*(gh_ushort * *)((u8 *)pipe_frame + 0x40)) + 1) * 4] == 0xfffe) {
              (*(int *)((u8 *)pipe_frame + 0x0)) = *(short *)(puVar2 + 8) * -0x10000 - (*(int *)((u8 *)pipe_frame + 0x24));
              (*(int *)((u8 *)pipe_frame + 0x4)) = *(short *)((int)puVar2 + 0x22) * 0x10000 - (*(int *)((u8 *)pipe_frame + 0x28));
              (*(int *)((u8 *)pipe_frame + 0x8)) = *(short *)(puVar2 + 9) * -0x10000 - param_5;
              ((s32 (*)())0x06015676)();
              ((s32 (*)())0x06009ADC)(-0x8000);
              s1st_slCalcPoint((*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)),(*(int *)((u8 *)pipe_frame + 0x8)),(int)&(*(int *)((u8 *)pipe_frame + 0x0)));
              ((s32 (*)())0x06015650)();
              *(*(short * *)((u8 *)pipe_frame + 0x38)) = *(short *)((int)puVar2 + 0x26);
              *(*(short * *)((u8 *)pipe_frame + 0x3C)) = *(short *)(puVar2 + 10);
              goto LAB_06060dfc;
            }
            iVar1 = (*(volatile u32 *)((u32)((u32)&s2s_btl206_06065A94)));
            if (((*(gh_ushort * *)((u8 *)pipe_frame + 0x20))[*(char *)((*(gh_ushort * *)((u8 *)pipe_frame + 0x40)) + 1) * 4] & 0x2000) != 0) {
              iVar1 = (*(volatile u32 *)((u32)((u32)&s2s_btl206_06065B5C)));
            }
            iVar1 = iVar1 + ((int)(short)(*(gh_ushort * *)((u8 *)pipe_frame + 0x20))[*(char *)((*(gh_ushort * *)((u8 *)pipe_frame + 0x40)) + 1) * 4] & 0xdfffU) * 0x3c;
            (*(int *)((u8 *)pipe_frame + 0x0)) = ((int)*(short *)(puVar2 + 8) - (int)*(short *)(iVar1 + 0x20)) * 0x10000;
            (*(int *)((u8 *)pipe_frame + 0x4)) = ((int)*(short *)((int)puVar2 + 0x22) - (int)*(short *)(iVar1 + 0x22)) *
                        0x10000;
            (*(int *)((u8 *)pipe_frame + 0x8)) = ((int)*(short *)(puVar2 + 9) - (int)*(short *)(iVar1 + 0x24)) * 0x10000;
            ((s32 (*)())0x06015676)();
            (*(short * *)((u8 *)pipe_frame + 0x34)) = (short *)(iVar1 + 0x2a);
            ((s32 (*)())FN1ST(0x06009B54))((int)*(*(short * *)((u8 *)pipe_frame + 0x34)));
            ((s32 (*)())0x06009ADC)((int)*(short *)(iVar1 + 0x28));
            (*(short * *)((u8 *)pipe_frame + 0x4C)) = (short *)(iVar1 + 0x26);
            ((s32 (*)())0x06009A64)((int)*(*(short * *)((u8 *)pipe_frame + 0x4C)));
            (*(int *)((u8 *)pipe_frame + 0x48)) = s1st_slDivFX(*(int *)(iVar1 + 0x34),0x10000);
            a1 = s1st_slDivFX(*(int *)(iVar1 + 0x30),0x10000);
            a0 = s1st_slDivFX(*(int *)(iVar1 + 0x2c),0x10000);
            s1st_slScale(a0,a1,(*(int *)((u8 *)pipe_frame + 0x48)));
            s1st_slCalcPoint((*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)),(*(int *)((u8 *)pipe_frame + 0x8)),(int)&(*(int *)((u8 *)pipe_frame + 0x0)));
            ((s32 (*)())0x06015650)();
            *(*(short * *)((u8 *)pipe_frame + 0x38)) = *(short *)((int)puVar2 + 0x26) - *(*(short * *)((u8 *)pipe_frame + 0x4C));
            *(*(short * *)((u8 *)pipe_frame + 0x3C)) = *(short *)(puVar2 + 10) - *(short *)(iVar1 + 0x28);
            (*(short *)((u8 *)pipe_frame + 0x1C)) = *(short *)((int)puVar2 + 0x2a) - *(*(short * *)((u8 *)pipe_frame + 0x34));
            (*(gh_uint *)((u8 *)pipe_frame + 0xC)) = s1st_slDivFX(*(int *)(iVar1 + 0x2c),puVar2[0xb]);
            (*(gh_uint *)((u8 *)pipe_frame + 0x10)) = s1st_slDivFX(*(int *)(iVar1 + 0x30),puVar2[0xc]);
            (*(gh_uint *)((u8 *)pipe_frame + 0x14)) = s1st_slDivFX(*(int *)(iVar1 + 0x34),puVar2[0xd]);
          }
          if (*(char *)((int)(*(gh_ushort * *)((u8 *)pipe_frame + 0x40)) + 3) == '\x01') {
            *(*(int * *)((u8 *)pipe_frame + 0x2C)) = (*(int *)((u8 *)pipe_frame + 0x0));
            (*(int * *)((u8 *)pipe_frame + 0x2C))[1] = (*(int *)((u8 *)pipe_frame + 0x4));
            (*(int * *)((u8 *)pipe_frame + 0x2C))[2] = (*(int *)((u8 *)pipe_frame + 0x8));
            *(short *)((*(int * *)((u8 *)pipe_frame + 0x2C)) + 3) = *(*(short * *)((u8 *)pipe_frame + 0x38));
            *(short *)((int)(*(int * *)((u8 *)pipe_frame + 0x2C)) + 0xe) = *(*(short * *)((u8 *)pipe_frame + 0x3C));
            *(short *)((*(int * *)((u8 *)pipe_frame + 0x2C)) + 4) = (*(short *)((u8 *)pipe_frame + 0x1C));
            (*(int * *)((u8 *)pipe_frame + 0x2C))[5] = (*(gh_uint *)((u8 *)pipe_frame + 0xC));
            (*(int * *)((u8 *)pipe_frame + 0x2C))[6] = (*(gh_uint *)((u8 *)pipe_frame + 0x10));
            (*(int * *)((u8 *)pipe_frame + 0x2C))[7] = (*(gh_uint *)((u8 *)pipe_frame + 0x14));
            (*(int * *)((u8 *)pipe_frame + 0x2C))[8] = (*(gh_uint *)((u8 *)pipe_frame + 0x30)) & 0x7fffffff;
          }
          else {
            puVar3[3] = (*(int *)((u8 *)pipe_frame + 0x0));
            puVar3[4] = (*(int *)((u8 *)pipe_frame + 0x4));
            puVar3[5] = (*(int *)((u8 *)pipe_frame + 0x8));
            *(short *)((int)puVar3 + 6) = *(*(short * *)((u8 *)pipe_frame + 0x38));
            *(short *)(puVar3 + 2) = *(*(short * *)((u8 *)pipe_frame + 0x3C));
            *(short *)((int)puVar3 + 10) = (*(short *)((u8 *)pipe_frame + 0x1C));
            puVar3[7] = (*(gh_uint *)((u8 *)pipe_frame + 0xC));
            puVar3[8] = (*(gh_uint *)((u8 *)pipe_frame + 0x10));
            puVar3[9] = (*(gh_uint *)((u8 *)pipe_frame + 0x14));
            puVar3[0x16] = (*(gh_uint *)((u8 *)pipe_frame + 0x30)) & 0x7fffffff;
            *puVar3 = *(gh_undefined4 *)((*(gh_ushort * *)((u8 *)pipe_frame + 0x40)) + 2);
            *(gh_undefined2 *)(puVar3 + 1) = 0;
            *(gh_undefined1 *)(puVar3 + 0x17) = 3;
            puVar3[0xd] = 0x40000;
            puVar3[0xe] = 0x20000;
            puVar3[0x13] = 0x20000;
            puVar3[0x12] = 0x4000;
            puVar3[0xf] = puVar3[3];
            puVar3[0x10] = puVar3[4];
            puVar3[0x11] = puVar3[5];
            puVar3[0x14] = puVar3[4];
          }
        }
      }
      (*(gh_ushort * *)((u8 *)pipe_frame + 0x40)) = (*(gh_ushort * *)((u8 *)pipe_frame + 0x40)) + 4;
      (*(gh_ushort * *)((u8 *)pipe_frame + 0x44)) = (*(gh_ushort * *)((u8 *)pipe_frame + 0x44)) + 0x1c;
      iVar1 = (int)(short)*(*(gh_ushort * *)((u8 *)pipe_frame + 0x40));
    } while (iVar1 != -1);
  }
  return iVar1;
}

/* X1BTL206 0x06061004: LIB, 2 files */
LIBSYM(X1BTL206, 0x06061348) extern u8 s2s_btl206_06061348[];
LIBSYM(X1BTL206, 0x060659C0) extern u8 s2s_btl206_060659C0[];
LIBSYM(X1BTL206, 0x06065A20) extern u8 s2s_btl206_06065A20[];
LIBSYM(X1BTL206, 0x06065A60) extern u8 s2s_btl206_06065A60[];
LIBSYM(X1BTL206, 0x06065B20) extern u8 s2s_btl206_06065B20[];
LIB(X1BTL206, 0x06061004) int s2_btl206_06061004(short *param_1,int param_2)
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
          if ((*(int *)((u8 *)pipe_frame + 0x8)) < (int)0x6c40001) {
            if (((*(int *)((u8 *)pipe_frame + 0x0)) < (int)0x24a0001) || ((int)0x3bfffff < (*(int *)((u8 *)pipe_frame + 0x8)))) {
              a0 = ((u32)((u32)&s2s_btl206_06065A60));
            }
            else {
              a0 = ((u32)((u32)&s2s_btl206_060659C0));
            }
          }
          else {
            a0 = ((u32)((u32)&s2s_btl206_06065A20));
          }
          ((s32 (*)())FN1ST(0x0600CC60))(a0);
          ((s32 (*)())0x06015620)();
          ((s32 (*)())FN1ST(0x0600FAE8))();
          ((s32 (*)())FN1ST(0x0600A274))(((u32)((u32)&s2s_btl206_06065B20)));
          ((s32 (*)())0x06015650)();
        }
        else {
          ((s32 (*)())FN1ST(0x0600CC60))(param_2 + *(char *)(iVar4 + 2) * 0x38 + 4);
        }
        if (*(char *)(iVar4 + 3) != '\0') {
          (*(short *)((u8 *)pipe_frame + 0x1A)) = (*(short *)((u8 *)pipe_frame + 0x1A)) + (short)iVar1;
        }
        ((s32 (*)())((u32)&s2s_btl206_06061348))(&(*(int *)((u8 *)pipe_frame + 0x0)),&(*(gh_undefined2 *)((u8 *)pipe_frame + 0x18)),&(*(int *)((u8 *)pipe_frame + 0xC)));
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

/* X1BTL206 0x06061430: LIB, 2 files */
LIBSYM(X1BTL206, 0x06061760) extern u8 s2s_btl206_06061760[];
LIBSYM(X1BTL206, 0x06065A98) extern u8 s2s_btl206_06065A98[];
LIBSYM(X1BTL206, 0x06065B50) extern u8 s2s_btl206_06065B50[];
LIBSYM(X1BTL206, 0x06065B58) extern u8 s2s_btl206_06065B58[];
LIBSYM(X1BTL206, 0x06065B5A) extern u8 s2s_btl206_06065B5A[];
LIBSYM(X1BTL206, 0x06065B5C) extern u8 s2s_btl206_06065B5C[];
LIB(X1BTL206, 0x06061430) void s2_btl206_06061430(int *param_1)
{
  int iVar1;
  short *psVar2;
  int iVar3;
  short sVar4;
  int iVar5;
  
  (*(volatile u8 *)((u32)((u32)&s2s_btl206_06065B5A))) = 0;
  if ((((int)(char)*(*(s8 *volatile *)((u32)((u32)&s2s_btl206_06065A98))) & 2U) == 0) || (((int)(char)*(*(s8 *volatile *)((u32)((u32)&s2s_btl206_06065A98))) & 0x80U) != 0)) {
    (*(volatile u32 *)((u32)((u32)&s2s_btl206_06065B5C))) = 0x60a000c;
    psVar2 = (short *)0x60a0008;
  }
  else {
    (*(volatile u32 *)((u32)((u32)&s2s_btl206_06065B5C))) = 0x29210c;
    psVar2 = (short *)&(*(volatile u8 *)0x00292108);
  }
  (*(volatile s16 *)((u32)((u32)&s2s_btl206_06065B58))) = *psVar2;
  if ((*(*(s8 *volatile *)((u32)((u32)&s2s_btl206_06065A98))) & 0x40) != 0) {
    iVar3 = 0;
    iVar1 = ((s32 (*)())0x06043D30)();
    iVar5 = (int)(*(volatile s16 *)((u32)((u32)&s2s_btl206_06065B58)));
    if (0 < iVar5) {
      sVar4 = 0;
      do {
        ((s32 (*)())((u32)&s2s_btl206_06061760))(0,(int)sVar4,3,(short)iVar1);
        iVar3 = iVar3 + 1;
        sVar4 = (short)iVar3;
      } while (iVar3 < iVar5);
    }
  }
  iVar1 = *param_1;
  (*(volatile u32 *)((u32)((u32)&s2s_btl206_06065B50))) = param_1;
  while (iVar1 != 0) {
    s2_btl206_06060AB8(*param_1,param_1[1],param_1[2],param_1[3],param_1[4]);
    param_1 = param_1 + 5;
    iVar1 = *param_1;
  }
  return;
}

/* X1BTL206 0x06061500: LIB, 2 files */
LIBSYM(X1BTL206, 0x060611C0) extern u8 s2s_btl206_060611C0[];
LIBSYM(X1BTL206, 0x06065B50) extern u8 s2s_btl206_06065B50[];
LIBSYM(X1BTL206, 0x06065B54) extern u8 s2s_btl206_06065B54[];
LIB(X1BTL206, 0x06061500) void s2_btl206_06061500(void)
{
  int iVar1;
  int *piVar2;
  
  (*(volatile s16 *)((u32)((u32)&s2s_btl206_06065B54))) = 0;
  iVar1 = *(*(u32 *volatile *)((u32)((u32)&s2s_btl206_06065B50)));
  piVar2 = (*(u32 *volatile *)((u32)((u32)&s2s_btl206_06065B50)));
  while (iVar1 != 0) {
    s2_btl206_06061004(*piVar2,piVar2[1]);
    ((s32 (*)())((u32)&s2s_btl206_060611C0))(*piVar2,piVar2[1]);
    piVar2 = piVar2 + 5;
    (*(volatile s16 *)((u32)((u32)&s2s_btl206_06065B54))) = (*(volatile s16 *)((u32)((u32)&s2s_btl206_06065B54))) + 1;
    iVar1 = *piVar2;
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTL211 ---- */
extern gh_undefined4 s2_btl211_0605E364(void);
extern void s2_btl211_0605EB18(void);
extern void s2_btl211_0605ED08(void);
extern void s2_btl211_0605ED84(void);
/* X1BTL211 0x0605E364: LIB, 3 files */
LIB(X1BTL211, 0x0605E364) gh_undefined4 s2_btl211_0605E364(void)
{
  s1st_sound_cmd(0xf0);
  x002_flag_set(0x11a);
  return 0;
}

/* X1BTL211 0x0605EB18: LIB, 3 files */
LIBSYM(X1BTL211, 0x0605FB34) extern u8 s2s_btl211_0605FB34[];
LIBSYM(X1BTL211, 0x06060D5C) extern u8 s2s_btl211_06060D5C[];
LIB(X1BTL211, 0x0605EB18) void s2_btl211_0605EB18(void)
{
  u32 pipe_frame[15];   /* the stack locals at Ghidra's offsets */
  short sVar1;
  int iVar2;
  int a0;
  gh_undefined2 *puVar3;
  short *psVar4;
  short sVar5;
  int a1;
  int iVar6;
  
  psVar4 = ((short *)((u8 *)pipe_frame + 0x0));
  ((short *)((u8 *)pipe_frame + 0x0))[0] = 0x65;
  ((short *)((u8 *)pipe_frame + 0x0))[1] = 0x66;
  ((short *)((u8 *)pipe_frame + 0x0))[2] = 0x67;
  ((short *)((u8 *)pipe_frame + 0x0))[3] = 0x68;
  ((short *)((u8 *)pipe_frame + 0x0))[4] = 0x69;
  ((short *)((u8 *)pipe_frame + 0x0))[5] = 0x6a;
  ((short *)((u8 *)pipe_frame + 0x0))[6] = 0x6b;
  ((short *)((u8 *)pipe_frame + 0x0))[7] = 0x150;
  ((short *)((u8 *)pipe_frame + 0x0))[8] = 0xffff;
  iVar6 = 0;
  a1 = 0x40;
  sVar5 = 0;
  do {
    sVar1 = *psVar4;
    psVar4 = psVar4 + 1;
    iVar2 = ((s32 (*)())((u32)&s2s_btl211_0605FB34))((int)sVar1);
    a0 = ((s32 (*)())FN1ST(0x060057E0))((s16)((int)(short)((*(volatile s16 *)((u32)((u32)&s2s_btl211_06060D5C))) + sVar5)));
    puVar3 = (gh_undefined2 *)(iVar2 + 10);
    iVar2 = s1st___sdivsi3(a0,a1);
    *puVar3 = (short)iVar2;
    a1 = a1 + 0x18;
    iVar6 = iVar6 + 1;
    sVar5 = sVar5 + 0xc00;
  } while (iVar6 < 8);
  (*(volatile s16 *)((u32)((u32)&s2s_btl211_06060D5C))) = (*(volatile s16 *)((u32)((u32)&s2s_btl211_06060D5C))) + 0x2d8;
  return;
}

/* X1BTL211 0x0605ED08: LIB, 3 files */
LIBSYM(X1BTL211, 0x0605FDD4) extern u8 s2s_btl211_0605FDD4[];
LIBSYM(X1BTL211, 0x06060F0C) extern u8 s2s_btl211_06060F0C[];
LIBSYM(X1BTL211, 0x06060F10) extern u8 s2s_btl211_06060F10[];
LIBSYM(X1BTL211, 0x06060F14) extern u8 s2s_btl211_06060F14[];
LIBSYM(X1BTL211, 0x06064458) extern u8 s2s_btl211_06064458[];
LIB(X1BTL211, 0x0605ED08) void s2_btl211_0605ED08(void)
{
  (*(volatile s16 *)((u32)((u32)&s2s_btl211_06060F0C))) = (*(volatile s16 *)((u32)((u32)&s2s_btl211_06060F0C))) + 1;
  ((s32 (*)())0x06043E44)((*(volatile s32 *)((u32)((u32)&s2s_btl211_06060F14))),(int)*(short *)((*(volatile u32 *)((u32)((u32)&s2s_btl211_06064458))) + MAPHDR_S12(0x46)) << 0x10,(*(volatile s32 *)((u32)((u32)&s2s_btl211_06060F10))));
  (*(volatile s32 *)((u32)((u32)&s2s_btl211_06060F10))) = (*(volatile s32 *)((u32)((u32)&s2s_btl211_06060F10))) + 0x2666;
  (*(volatile s32 *)((u32)((u32)&s2s_btl211_06060F14))) = (*(volatile s32 *)((u32)((u32)&s2s_btl211_06060F14))) + 0x6666;
  if ((int)0x75300000 < (*(volatile s32 *)((u32)((u32)&s2s_btl211_06060F10)))) {
    (*(volatile s32 *)((u32)((u32)&s2s_btl211_06060F10))) = 0;
  }
  if ((int)0x75300000 < (*(volatile s32 *)((u32)((u32)&s2s_btl211_06060F14)))) {
    (*(volatile s32 *)((u32)((u32)&s2s_btl211_06060F14))) = 0;
  }
  ((s32 (*)())((u32)&s2s_btl211_0605FDD4))(0xcccc);
  return;
}

/* X1BTL211 0x0605ED84: LIB, 2 files */
LIBSYM(X1BTL211, 0x0605F7A0) extern u8 s2s_btl211_0605F7A0[];
LIBSYM(X1BTL211, 0x0605F820) extern u8 s2s_btl211_0605F820[];
LIBSYM(X1BTL211, 0x0605FD68) extern u8 s2s_btl211_0605FD68[];
LIBSYM(X1BTL211, 0x0605FE34) extern u8 s2s_btl211_0605FE34[];
LIBSYM(X1BTL211, 0x06060E80) extern u8 s2s_btl211_06060E80[];
LIBSYM(X1BTL211, 0x06060EA8) extern u8 s2s_btl211_06060EA8[];
LIBSYM(X1BTL211, 0x06060F20) extern u8 s2s_btl211_06060F20[];
LIBSYM(X1BTL211, 0x06064050) extern u8 s2s_btl211_06064050[];
LIBSYM(X1BTL211, 0x06064178) extern u8 s2s_btl211_06064178[];
LIBSYM(X1BTL211, 0x06064458) extern u8 s2s_btl211_06064458[];
LIB(X1BTL211, 0x0605ED84) void s2_btl211_0605ED84(void)
{
  (*(char *volatile *)((u32)((u32)&s2s_btl211_06064458))) = (char *)*(*(u32 *volatile *)0x00290000);
  if ((((int)*(*(char *volatile *)((u32)((u32)&s2s_btl211_06064458))) & 2U) == 0) || (((int)*(*(char *volatile *)((u32)((u32)&s2s_btl211_06064458))) & 0x80U) != 0)) {
    (*(volatile u32 *)((u32)((u32)&s2s_btl211_06064178))) = 0x29210c;
    (*(volatile u16 *)((u32)((u32)&s2s_btl211_06064050))) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)((u32)((u32)&s2s_btl211_06064178))) = 0x60a000c;
    (*(volatile u16 *)((u32)((u32)&s2s_btl211_06064050))) = (*(volatile s16 *)0x060A0008);
  }
  ((s32 (*)())((u32)&s2s_btl211_0605F7A0))();
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x04') {
    ((s32 (*)())((u32)&s2s_btl211_0605F820))(((u32)((u32)&s2s_btl211_06060EA8)));
    ((s32 (*)())((u32)&s2s_btl211_0605FD68))(0x189,0xc0000);
    ((s32 (*)())0x06043D24)(((u32)((u32)&s2s_btl211_06060F20)));
    s1st_task_add(((u32)(&s2_btl211_0605EB18)),0x100);
    s1st_task_add(((u32)((u32)&s2s_btl211_0605FE34)),10);
  }
  else {
    ((s32 (*)())((u32)&s2s_btl211_0605F820))(((u32)((u32)&s2s_btl211_06060E80)));
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTL209 ---- */
extern gh_undefined1 s2_btl209_0605F97C(int param_1,int *param_2,int *param_3);
extern void s2_btl209_0606142C(void);
extern void s2_btl209_06061504(int param_1,gh_ushort param_2,gh_uint param_3);
extern gh_undefined4 s2_btl209_06061554(void);
extern int s2_btl209_060615E0(void);
/* X1BTL209 0x0605F97C: LIB, 3 files */
LIB(X1BTL209, 0x0605F97C) gh_undefined1 s2_btl209_0605F97C(int param_1,int *param_2,int *param_3)
{
  u32 pipe_frame[41];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  int iVar3;
  short *psVar4;
  int iVar5;
  gh_undefined1 uVar6;
  
  psVar4 = ((short *)((u8 *)pipe_frame + 0x0));
  uVar6 = 0;
  iVar1 = bank_s2_force_list(1,((short *)((u8 *)pipe_frame + 0x0)));
  iVar5 = 0;
  if (0 < iVar1) {
    do {
      iVar2 = x002_get_unit_record((int)*psVar4);
      iVar3 = 0;
      do {
        if (*(short *)(iVar2 + 0x30) == param_1) {
          *param_2 = (int)*psVar4;
          *param_3 = iVar3;
          uVar6 = 1;
          break;
        }
        iVar3 = iVar3 + 1;
        iVar2 = iVar2 + 2;
      } while (iVar3 < 4);
      iVar5 = iVar5 + 1;
      psVar4 = psVar4 + 1;
    } while (iVar5 < iVar1);
  }
  return uVar6;
}

/* X1BTL209 0x0606142C: LIB, 2 files */
LIBSYM(X1BTL209, 0x060607C0) extern u8 s2s_btl209_060607C0[];
LIBSYM(X1BTL209, 0x06060840) extern u8 s2s_btl209_06060840[];
LIBSYM(X1BTL209, 0x06060D88) extern u8 s2s_btl209_06060D88[];
LIBSYM(X1BTL209, 0x06065220) extern u8 s2s_btl209_06065220[];
LIBSYM(X1BTL209, 0x06065284) extern u8 s2s_btl209_06065284[];
LIBSYM(X1BTL209, 0x0606529C) extern u8 s2s_btl209_0606529C[];
LIBSYM(X1BTL209, 0x06066760) extern u8 s2s_btl209_06066760[];
LIBSYM(X1BTL209, 0x06066764) extern u8 s2s_btl209_06066764[];
LIBSYM(X1BTL209, 0x06066768) extern u8 s2s_btl209_06066768[];
LIB(X1BTL209, 0x0606142C) void s2_btl209_0606142C(void)
{
  gh_undefined4 uVar1;
  gh_dword dVar2;
  
  (*(char *volatile *)((u32)((u32)&s2s_btl209_06066768))) = (char *)*(*(u32 *volatile *)0x00290000);
  if ((((int)*(*(char *volatile *)((u32)((u32)&s2s_btl209_06066768))) & 2U) == 0) || (((int)*(*(char *volatile *)((u32)((u32)&s2s_btl209_06066768))) & 0x80U) != 0)) {
    (*(volatile u32 *)((u32)((u32)&s2s_btl209_06066764))) = 0x29210c;
    (*(volatile u16 *)((u32)((u32)&s2s_btl209_06066760))) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)((u32)((u32)&s2s_btl209_06066764))) = 0x60a000c;
    (*(volatile u16 *)((u32)((u32)&s2s_btl209_06066760))) = (*(volatile s16 *)0x060A0008);
  }
  ((s32 (*)())((u32)&s2s_btl209_060607C0))();
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x04') {
    dVar2 = ((u32)((u32)&s2s_btl209_06065284));
  }
  else {
    ((s32 (*)())0x06043D24)(((u32)((u32)&s2s_btl209_0606529C)));
    ((s32 (*)())((u32)&s2s_btl209_06060D88))(0x41,0x200000);
    dVar2 = ((u32)((u32)&s2s_btl209_06065220));
  }
  uVar1 = ((s32 (*)())((u32)&s2s_btl209_06060840))(dVar2);
  return;
}

/* X1BTL209 0x06061504: LIB, 2 files */
LIBSYM(X1BTL209, 0x06066764) extern u8 s2s_btl209_06066764[];
LIB(X1BTL209, 0x06061504) void s2_btl209_06061504(int param_1,gh_ushort param_2,gh_uint param_3)
{
  int iVar1;
  gh_uint *puVar2;
  gh_ushort *puVar3;
  int iVar4;
  int iVar5;
  
  iVar1 = 0;
  puVar2 = (gh_uint *)((*(volatile u32 *)((u32)((u32)&s2s_btl209_06066764))) + param_1 * 0x3c);
  do {
    iVar4 = *(int *)((*puVar2 & 0x7fffffff) + 0xc);
    iVar5 = 0;
    if (0 < iVar4) {
      puVar3 = (gh_ushort *)(*(int *)((*puVar2 & 0x7fffffff) + 0x10) + 2);
      do {
        if (*puVar3 == param_3) {
          *puVar3 = param_2;
        }
        iVar5 = iVar5 + 1;
        puVar3 = puVar3 + 6;
      } while (iVar5 < iVar4);
    }
    iVar1 = iVar1 + 1;
    puVar2 = puVar2 + 1;
  } while (iVar1 < 8);
  return;
}

/* X1BTL209 0x06061554: LIB, 5 files */
LIB(X1BTL209, 0x06061554) gh_undefined4 s2_btl209_06061554(void)
{
  u32 pipe_frame[37];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  gh_undefined4 uVar2;
  int iVar3;
  short sVar4;
  int iVar5;
  
  iVar5 = 0;
  sVar4 = 0;
  do {
    iVar1 = x012_unit_is_boss((s16)((int)(short)(sVar4 + 0x80U)));
    if ((short)iVar1 != 0) {
      ((short *)((u8 *)pipe_frame + 0x0))[iVar5] = sVar4 + 0x80U;
      iVar5 = (int)(short)((short)iVar5 + 1);
    }
    sVar4 = sVar4 + 1;
  } while (sVar4 < 0x3c);
  iVar1 = 0;
  if (iVar5 == 0) {
    uVar2 = 0xffffffff;
  }
  else {
    uVar2 = 1;
    if (0 < iVar5) {
      do {
        iVar3 = x002_get_unit_record((int)((short *)((u8 *)pipe_frame + 0x0))[iVar1]);
        if (0 < *(short *)(iVar3 + 0x82)) {
          return 0;
        }
        iVar1 = (int)(short)((short)iVar1 + 1);
      } while (iVar1 < iVar5);
      uVar2 = 1;
    }
  }
  return uVar2;
}

/* X1BTL209 0x060615E0: LIB, 6 files */
LIB(X1BTL209, 0x060615E0) int s2_btl209_060615E0(void)
{
  char cVar1;
  int iVar2;
  gh_uint a0;
  int iVar3;
  
  cVar1 = *(char *)((*(volatile u32 *)0x0602A054) + 0x101);
  iVar3 = 0;
  iVar2 = s2_btl209_06061554();
  if (iVar2 == 1) {
    iVar3 = 1;
    a0 = 0x80;
    do {
      iVar2 = x002_get_unit_record(a0);
      if (((*(char *)(iVar2 + 0x98) == '\x04') || (*(char *)(iVar2 + 0x98) == cVar1)) &&
         (0 < *(short *)(iVar2 + 0x82))) {
        switch(*(gh_undefined1 *)(iVar2 + 0x97)) {
        case 1:
        case 2:
        case 4:
        case 5:
          *(gh_undefined2 *)(iVar2 + 0x82) = 0;
          iVar3 = iVar3 + 1;
        }
      }
      a0 = a0 + 1 & 0xffff;
    } while (a0 < 0xbc);
  }
  return iVar3;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTL212 ---- */
extern void s2_btl212_0605E8A0(void);
extern void s2_btl212_0605EB00(void);
extern void s2_btl212_0605EB90(int param_1);
extern void s2_btl212_0605EC08(int param_1);
extern void s2_btl212_0605EC74(int param_1);
extern void s2_btl212_0605ED48(void);
extern void s2_btl212_0605EDA8(void);
extern int s2_btl212_0605EEC4(gh_ushort *param_1,gh_ushort *param_2,int param_3,int param_4,int param_5);
extern void s2_btl212_0605F8A4(void);
/* X1BTL212 0x0605E8A0: LIB, 2 files */
LIBSYM(X1BTL212, 0x06063FD0) extern u8 s2s_btl212_06063FD0[];
LIBSYM(X1BTL212, 0x06063FD8) extern u8 s2s_btl212_06063FD8[];
LIB(X1BTL212, 0x0605E8A0) void s2_btl212_0605E8A0(void)
{
  gh_undefined2 uVar1;
  int iVar2;
  gh_undefined2 *puVar3;
  int iVar4;
  
  iVar4 = 0;
  if ((*(volatile s8 *)0x060FFC13) == '\0') {
    puVar3 = (gh_undefined2 *)((u32)((u32)&s2s_btl212_06063FD8));
    do {
      iVar2 = iVar4 * 2;
      iVar4 = iVar4 + 1;
      uVar1 = *puVar3;
      puVar3 = puVar3 + 1;
      *(gh_undefined2 *)((*(volatile u32 *)((u32)((u32)&s2s_btl212_06063FD0))) + iVar2) = uVar1;
    } while (iVar4 < 0x10);
  }
  return;
}

/* X1BTL212 0x0605EB00: LIB, 2 files */
LIBSYM(X1BTL212, 0x06063FE2) extern u8 s2s_btl212_06063FE2[];
LIBSYM(X1BTL212, 0x06063FE4) extern u8 s2s_btl212_06063FE4[];
LIBSYM(X1BTL212, 0x06064498) extern u8 s2s_btl212_06064498[];
LIB(X1BTL212, 0x0605EB00) void s2_btl212_0605EB00(void)
{
  (*(volatile s16 *)((u32)((u32)&s2s_btl212_06063FE2))) = (*(volatile s16 *)((u32)((u32)&s2s_btl212_06063FE2))) + 0x5b0;
  (*(volatile s16 *)((u32)((u32)&s2s_btl212_06064498))) = (*(volatile s16 *)((u32)((u32)&s2s_btl212_06064498))) + 0x71c;
  (*(volatile s16 *)((u32)((u32)&s2s_btl212_06063FE4))) = (*(volatile s16 *)((u32)((u32)&s2s_btl212_06063FE4))) + 0x888;
  return;
}

/* X1BTL212 0x0605EB90: LIB, 2 files */
LIBSYM(X1BTL212, 0x06064498) extern u8 s2s_btl212_06064498[];
LIB(X1BTL212, 0x0605EB90) void s2_btl212_0605EB90(int param_1)
{
  gh_uint uVar1;
  
  uVar1 = ((s32 (*)())FN1ST(0x060057E0))((int)(*(volatile s16 *)((u32)((u32)&s2s_btl212_06064498))));
  *(gh_uint *)(param_1 + 0x1c) =
       (int)uVar1 / 0x38 + ((int)uVar1 >> 0x1f) + (gh_uint)((uVar1 & 0x80000000) != 0) + 0x10000;
  uVar1 = ((s32 (*)())FN1ST(0x06005804))((int)(*(volatile s16 *)((u32)((u32)&s2s_btl212_06064498))));
  *(gh_uint *)(param_1 + 0x24) =
       (int)uVar1 / 0x38 + ((int)uVar1 >> 0x1f) + (gh_uint)((uVar1 & 0x80000000) != 0) + 0x10000;
  return;
}

/* X1BTL212 0x0605EC08: LIB, 2 files */
LIBSYM(X1BTL212, 0x06063FE2) extern u8 s2s_btl212_06063FE2[];
LIB(X1BTL212, 0x0605EC08) void s2_btl212_0605EC08(int param_1)
{
  gh_uint uVar1;
  
  uVar1 = ((s32 (*)())FN1ST(0x060057E0))((int)(*(volatile s16 *)((u32)((u32)&s2s_btl212_06063FE2))));
  *(gh_uint *)(param_1 + 0x1c) =
       (int)uVar1 / 0x30 + ((int)uVar1 >> 0x1f) + (gh_uint)((uVar1 & 0x80000000) != 0) + 0x20000;
  uVar1 = ((s32 (*)())FN1ST(0x06005804))((int)(*(volatile s16 *)((u32)((u32)&s2s_btl212_06063FE2))));
  *(gh_uint *)(param_1 + 0x24) =
       (int)uVar1 / 0x30 + ((int)uVar1 >> 0x1f) + (gh_uint)((uVar1 & 0x80000000) != 0) + 0x20000;
  return;
}

/* X1BTL212 0x0605EC74: LIB, 2 files */
LIBSYM(X1BTL212, 0x06064498) extern u8 s2s_btl212_06064498[];
LIB(X1BTL212, 0x0605EC74) void s2_btl212_0605EC74(int param_1)
{
  gh_uint uVar1;
  
  uVar1 = ((s32 (*)())FN1ST(0x060057E0))((int)(*(volatile s16 *)((u32)((u32)&s2s_btl212_06064498))));
  *(gh_uint *)(param_1 + 0x1c) =
       (int)uVar1 / 0x38 + ((int)uVar1 >> 0x1f) + (gh_uint)((uVar1 & 0x80000000) != 0) + 0x20000;
  uVar1 = ((s32 (*)())FN1ST(0x06005804))((int)(*(volatile s16 *)((u32)((u32)&s2s_btl212_06064498))));
  *(gh_uint *)(param_1 + 0x24) =
       (int)uVar1 / 0x38 + ((int)uVar1 >> 0x1f) + (gh_uint)((uVar1 & 0x80000000) != 0) + 0x20000;
  return;
}

/* X1BTL212 0x0605ED48: LIB, 2 files */
LIBSYM(X1BTL212, 0x06061CB8) extern u8 s2s_btl212_06061CB8[];
LIBSYM(X1BTL212, 0x06061CBC) extern u8 s2s_btl212_06061CBC[];
LIBSYM(X1BTL212, 0x06064858) extern u8 s2s_btl212_06064858[];
LIB(X1BTL212, 0x0605ED48) void s2_btl212_0605ED48(void)
{
  ((s32 (*)())0x06043E44)((*(volatile s32 *)((u32)((u32)&s2s_btl212_06061CBC))),(int)*(short *)((*(volatile u32 *)((u32)((u32)&s2s_btl212_06064858))) + MAPHDR_S12(0x46)) << 0x10,(*(volatile s32 *)((u32)((u32)&s2s_btl212_06061CB8))));
  (*(volatile s32 *)((u32)((u32)&s2s_btl212_06061CB8))) = (*(volatile s32 *)((u32)((u32)&s2s_btl212_06061CB8))) + 0x2666;
  (*(volatile s32 *)((u32)((u32)&s2s_btl212_06061CBC))) = (*(volatile s32 *)((u32)((u32)&s2s_btl212_06061CBC))) + 0x6666;
  if ((int)0x75300000 < (*(volatile s32 *)((u32)((u32)&s2s_btl212_06061CB8)))) {
    (*(volatile s32 *)((u32)((u32)&s2s_btl212_06061CB8))) = 0;
  }
  if ((int)0x75300000 < (*(volatile s32 *)((u32)((u32)&s2s_btl212_06061CBC)))) {
    (*(volatile s32 *)((u32)((u32)&s2s_btl212_06061CBC))) = 0;
  }
  return;
}

/* X1BTL212 0x0605EDA8: LIB, 2 files */
LIBSYM(X1BTL212, 0x0605F798) extern u8 s2s_btl212_0605F798[];
LIBSYM(X1BTL212, 0x0605F818) extern u8 s2s_btl212_0605F818[];
LIBSYM(X1BTL212, 0x0605FB00) extern u8 s2s_btl212_0605FB00[];
LIBSYM(X1BTL212, 0x0605FB3C) extern s32 s2s_btl212_0605FB3C();   /* a function, named so (not the name above + an offset) so that relinking moves it (9 Nov 2026) */
LIBSYM(X1BTL212, 0x06061BB4) extern u8 s2s_btl212_06061BB4[];
LIBSYM(X1BTL212, 0x06061C90) extern u8 s2s_btl212_06061C90[];
LIBSYM(X1BTL212, 0x06061CC0) extern u8 s2s_btl212_06061CC0[];
LIBSYM(X1BTL212, 0x06063FE0) extern u8 s2s_btl212_06063FE0[];
LIBSYM(X1BTL212, 0x060640D0) extern u8 s2s_btl212_060640D0[];
LIBSYM(X1BTL212, 0x06064858) extern u8 s2s_btl212_06064858[];
LIB(X1BTL212, 0x0605EDA8) void s2_btl212_0605EDA8(void)
{
  gh_uint uVar1;
  
  (*(char *volatile *)((u32)((u32)&s2s_btl212_06064858))) = (char *)*(*(u32 *volatile *)0x00290000);
  if ((((int)*(*(char *volatile *)((u32)((u32)&s2s_btl212_06064858))) & 2U) == 0) || (((int)*(*(char *volatile *)((u32)((u32)&s2s_btl212_06064858))) & 0x80U) != 0)) {
    (*(volatile u32 *)((u32)((u32)&s2s_btl212_060640D0))) = 0x29210c;
    (*(volatile u16 *)((u32)((u32)&s2s_btl212_06063FE0))) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)((u32)((u32)&s2s_btl212_060640D0))) = 0x60a000c;
    (*(volatile u16 *)((u32)((u32)&s2s_btl212_06063FE0))) = (*(volatile s16 *)0x060A0008);
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 0xb) {
    (*(u8 *volatile *)((u32)((u32)&s2s_btl212_06061C90))) = (gh_undefined *)0x0;
  }
  ((s32 (*)())((u32)&s2s_btl212_0605F798))();
  ((s32 (*)())((u32)&s2s_btl212_0605F818))(((u32)((u32)&s2s_btl212_06061BB4)));
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 0xb) {
    uVar1 = ((s32 (*)())0x06043D30)();
    ((s32 (*)())((u32)&s2s_btl212_0605FB00))(0,0,3,(u16)(uVar1 & 0xffff));
  }
  ((s32 (*)())0x06043D24)(((u32)((u32)&s2s_btl212_06061CC0)));
  return;
}

/* X1BTL212 0x0605EEC4: LIB, 2 files */
LIBSYM(X1BTL212, 0x0605EEB0) extern u8 s2s_btl212_0605EEB0[];
LIBSYM(X1BTL212, 0x0605F7C4) extern u8 s2s_btl212_0605F7C4[];
LIBSYM(X1BTL212, 0x060640D0) extern u8 s2s_btl212_060640D0[];
LIBSYM(X1BTL212, 0x060649CC) extern u8 s2s_btl212_060649CC[];
LIB(X1BTL212, 0x0605EEC4) int s2_btl212_0605EEC4(gh_ushort *param_1,gh_ushort *param_2,int param_3,int param_4,int param_5)
{
  u32 pipe_frame[30];   /* the stack locals at Ghidra's offsets */
  int a0;
  int iVar1;
  gh_uint uVar2;
  gh_uint *puVar3;
  gh_undefined4 *puVar4;
  int iVar5;
  
  (*(int * *)((u8 *)pipe_frame + 0x2C)) = (int *)0x0;
  puVar4 = (gh_undefined4 *)0x0;
  if (*param_1 == 0xffff) {
    iVar1 = -1;
  }
  else {
    (*(short * *)((u8 *)pipe_frame + 0x38)) = &(*(short *)((u8 *)pipe_frame + 0x18));
    (*(short * *)((u8 *)pipe_frame + 0x3C)) = &(*(short *)((u8 *)pipe_frame + 0x1A));
    (*(gh_ushort * *)((u8 *)pipe_frame + 0x20)) = param_1;
    (*(int *)((u8 *)pipe_frame + 0x24)) = param_3;
    (*(int *)((u8 *)pipe_frame + 0x28)) = param_4;
    (*(gh_ushort * *)((u8 *)pipe_frame + 0x40)) = param_1;
    (*(gh_ushort * *)((u8 *)pipe_frame + 0x44)) = param_2;
    do {
      if (*(char *)((int)(*(gh_ushort * *)((u8 *)pipe_frame + 0x40)) + 3) == '\x01') {
        (*(int * *)((u8 *)pipe_frame + 0x2C)) = (int *)((s32 (*)())((u32)&s2s_btl212_0605F7C4))();
        if ((*(int * *)((u8 *)pipe_frame + 0x2C)) != (int *)0x0) {
          *(int **)((*(gh_ushort * *)((u8 *)pipe_frame + 0x44)) + 0x1a) = (*(int * *)((u8 *)pipe_frame + 0x2C));
          goto LAB_0605ef6c;
        }
        *(*(gh_ushort * *)((u8 *)pipe_frame + 0x40)) = 0xfffd;
LAB_0605ef5e:
        s1st_debug_print(((u32)((u32)&s2s_btl212_0605EEB0)),0x18,0x18);
      }
      else {
        puVar4 = (gh_undefined4 *)x005_obj_alloc();
        if (puVar4 == (gh_undefined4 *)0x0) {
          *(*(gh_ushort * *)((u8 *)pipe_frame + 0x40)) = 0xfffd;
          goto LAB_0605ef5e;
        }
        *(gh_undefined4 **)((*(gh_ushort * *)((u8 *)pipe_frame + 0x44)) + 0x1a) = puVar4;
LAB_0605ef6c:
        *(*(gh_ushort * *)((u8 *)pipe_frame + 0x44)) = *(*(gh_ushort * *)((u8 *)pipe_frame + 0x40));
        *(gh_undefined1 *)((*(gh_ushort * *)((u8 *)pipe_frame + 0x44)) + 1) = *(gh_undefined1 *)((*(gh_ushort * *)((u8 *)pipe_frame + 0x40)) + 1);
        *(gh_undefined1 *)((int)(*(gh_ushort * *)((u8 *)pipe_frame + 0x44)) + 3) = 0;
        if (*(*(gh_ushort * *)((u8 *)pipe_frame + 0x40)) == 0xfffe) {
          puVar4[0x16] = 0;
          puVar4[3] = (*(int *)((u8 *)pipe_frame + 0x24));
          puVar4[4] = (*(int *)((u8 *)pipe_frame + 0x28));
          puVar4[5] = param_5;
          puVar4[0xf] = (*(int *)((u8 *)pipe_frame + 0x24));
          puVar4[0x10] = (*(int *)((u8 *)pipe_frame + 0x28));
          puVar4[0x11] = param_5;
          *(gh_undefined2 *)((int)puVar4 + 6) = 0;
          *(gh_word *)(puVar4 + 2) = 0x8000;
          *(gh_undefined2 *)((int)puVar4 + 10) = 0;
          puVar4[7] = 0x10000;
          puVar4[8] = 0x10000;
          puVar4[9] = 0x10000;
          *puVar4 = *(gh_undefined4 *)((*(gh_ushort * *)((u8 *)pipe_frame + 0x40)) + 2);
          *(gh_undefined2 *)(puVar4 + 1) = 0;
          *(gh_undefined1 *)(puVar4 + 0x17) = 3;
          puVar4[0xd] = 0x40000;
          puVar4[0xe] = 0x20000;
          puVar4[0x13] = 0x20000;
          puVar4[0x12] = 0x4000;
          puVar4[0x14] = (*(int *)((u8 *)pipe_frame + 0x28));
        }
        else {
          uVar2 = (*(volatile u32 *)((u32)((u32)&s2s_btl212_060640D0)));
          if ((*(*(gh_ushort * *)((u8 *)pipe_frame + 0x40)) & 0x2000) != 0) {
            uVar2 = (*(volatile u32 *)((u32)((u32)&s2s_btl212_060649CC)));
          }
          if (uVar2 < 0x6000000) {
            uVar2 = uVar2 | 0x20000000;
          }
          puVar3 = (gh_uint *)(uVar2 + ((int)(short)*(*(gh_ushort * *)((u8 *)pipe_frame + 0x40)) & 0xdfffU) * 0x3c);
          if ((*(gh_ushort *)((int)puVar3 + 0x3a) & 8) != 0) {
            *(gh_byte *)((int)(*(gh_ushort * *)((u8 *)pipe_frame + 0x44)) + 3) = *(gh_byte *)((int)(*(gh_ushort * *)((u8 *)pipe_frame + 0x44)) + 3) | 1;
          }
          (*(gh_uint *)((u8 *)pipe_frame + 0x30)) = *puVar3;
          *puVar3 = (*(gh_uint *)((u8 *)pipe_frame + 0x30)) | 0x80000000;
          if (*(char *)((*(gh_ushort * *)((u8 *)pipe_frame + 0x40)) + 1) == -1) {
            (*(int *)((u8 *)pipe_frame + 0x0)) = *(short *)(puVar3 + 8) * -0x10000;
            (*(int *)((u8 *)pipe_frame + 0x4)) = (int)*(short *)((int)puVar3 + 0x22) << 0x10;
            (*(int *)((u8 *)pipe_frame + 0x8)) = *(short *)(puVar3 + 9) * -0x10000;
            *(*(short * *)((u8 *)pipe_frame + 0x38)) = *(short *)((int)puVar3 + 0x26);
            *(*(short * *)((u8 *)pipe_frame + 0x3C)) = *(short *)(puVar3 + 10) + 0x8000;
LAB_0605f21c:
            (*(short *)((u8 *)pipe_frame + 0x1C)) = *(short *)((int)puVar3 + 0x2a);
            (*(gh_uint *)((u8 *)pipe_frame + 0xC)) = puVar3[0xb];
            (*(gh_uint *)((u8 *)pipe_frame + 0x10)) = puVar3[0xc];
            (*(gh_uint *)((u8 *)pipe_frame + 0x14)) = puVar3[0xd];
          }
          else {
            if ((*(gh_ushort * *)((u8 *)pipe_frame + 0x20))[*(char *)((*(gh_ushort * *)((u8 *)pipe_frame + 0x40)) + 1) * 4] == 0xfffe) {
              (*(int *)((u8 *)pipe_frame + 0x0)) = *(short *)(puVar3 + 8) * -0x10000 - (*(int *)((u8 *)pipe_frame + 0x24));
              (*(int *)((u8 *)pipe_frame + 0x4)) = *(short *)((int)puVar3 + 0x22) * 0x10000 - (*(int *)((u8 *)pipe_frame + 0x28));
              (*(int *)((u8 *)pipe_frame + 0x8)) = *(short *)(puVar3 + 9) * -0x10000 - param_5;
              ((s32 (*)())0x06015676)();
              ((s32 (*)())0x06009ADC)(-0x8000);
              s1st_slCalcPoint((*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)),(*(int *)((u8 *)pipe_frame + 0x8)),(int)&(*(int *)((u8 *)pipe_frame + 0x0)));
              ((s32 (*)())0x06015650)();
              *(*(short * *)((u8 *)pipe_frame + 0x38)) = *(short *)((int)puVar3 + 0x26);
              *(*(short * *)((u8 *)pipe_frame + 0x3C)) = *(short *)(puVar3 + 10);
              goto LAB_0605f21c;
            }
            uVar2 = (*(volatile u32 *)((u32)((u32)&s2s_btl212_060640D0)));
            if (((*(gh_ushort * *)((u8 *)pipe_frame + 0x20))[*(char *)((*(gh_ushort * *)((u8 *)pipe_frame + 0x40)) + 1) * 4] & 0x2000) != 0) {
              uVar2 = (*(volatile u32 *)((u32)((u32)&s2s_btl212_060649CC)));
            }
            iVar5 = uVar2 + ((int)(short)(*(gh_ushort * *)((u8 *)pipe_frame + 0x20))[*(char *)((*(gh_ushort * *)((u8 *)pipe_frame + 0x40)) + 1) * 4] & 0xdfffU) * 0x3c;
            (*(int *)((u8 *)pipe_frame + 0x0)) = ((int)*(short *)(puVar3 + 8) - (int)*(short *)(iVar5 + 0x20)) * 0x10000;
            (*(int *)((u8 *)pipe_frame + 0x4)) = ((int)*(short *)((int)puVar3 + 0x22) - (int)*(short *)(iVar5 + 0x22)) *
                        0x10000;
            (*(int *)((u8 *)pipe_frame + 0x8)) = ((int)*(short *)(puVar3 + 9) - (int)*(short *)(iVar5 + 0x24)) * 0x10000;
            ((s32 (*)())0x06015676)();
            (*(short * *)((u8 *)pipe_frame + 0x34)) = (short *)(iVar5 + 0x2a);
            ((s32 (*)())FN1ST(0x06009B54))((int)*(*(short * *)((u8 *)pipe_frame + 0x34)));
            ((s32 (*)())0x06009ADC)((int)*(short *)(iVar5 + 0x28));
            (*(short * *)((u8 *)pipe_frame + 0x4C)) = (short *)(iVar5 + 0x26);
            ((s32 (*)())0x06009A64)((int)*(*(short * *)((u8 *)pipe_frame + 0x4C)));
            (*(int *)((u8 *)pipe_frame + 0x48)) = s1st_slDivFX(*(int *)(iVar5 + 0x34),0x10000);
            iVar1 = s1st_slDivFX(*(int *)(iVar5 + 0x30),0x10000);
            a0 = s1st_slDivFX(*(int *)(iVar5 + 0x2c),0x10000);
            s1st_slScale(a0,iVar1,(*(int *)((u8 *)pipe_frame + 0x48)));
            s1st_slCalcPoint((*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)),(*(int *)((u8 *)pipe_frame + 0x8)),(int)&(*(int *)((u8 *)pipe_frame + 0x0)));
            ((s32 (*)())0x06015650)();
            *(*(short * *)((u8 *)pipe_frame + 0x38)) = *(short *)((int)puVar3 + 0x26) - *(*(short * *)((u8 *)pipe_frame + 0x4C));
            *(*(short * *)((u8 *)pipe_frame + 0x3C)) = *(short *)(puVar3 + 10) - *(short *)(iVar5 + 0x28);
            (*(short *)((u8 *)pipe_frame + 0x1C)) = *(short *)((int)puVar3 + 0x2a) - *(*(short * *)((u8 *)pipe_frame + 0x34));
            (*(gh_uint *)((u8 *)pipe_frame + 0xC)) = s1st_slDivFX(*(int *)(iVar5 + 0x2c),puVar3[0xb]);
            (*(gh_uint *)((u8 *)pipe_frame + 0x10)) = s1st_slDivFX(*(int *)(iVar5 + 0x30),puVar3[0xc]);
            (*(gh_uint *)((u8 *)pipe_frame + 0x14)) = s1st_slDivFX(*(int *)(iVar5 + 0x34),puVar3[0xd]);
          }
          if (*(char *)((int)(*(gh_ushort * *)((u8 *)pipe_frame + 0x40)) + 3) == '\x01') {
            *(*(int * *)((u8 *)pipe_frame + 0x2C)) = (*(int *)((u8 *)pipe_frame + 0x0));
            (*(int * *)((u8 *)pipe_frame + 0x2C))[1] = (*(int *)((u8 *)pipe_frame + 0x4));
            (*(int * *)((u8 *)pipe_frame + 0x2C))[2] = (*(int *)((u8 *)pipe_frame + 0x8));
            *(short *)((*(int * *)((u8 *)pipe_frame + 0x2C)) + 3) = *(*(short * *)((u8 *)pipe_frame + 0x38));
            *(short *)((int)(*(int * *)((u8 *)pipe_frame + 0x2C)) + 0xe) = *(*(short * *)((u8 *)pipe_frame + 0x3C));
            *(short *)((*(int * *)((u8 *)pipe_frame + 0x2C)) + 4) = (*(short *)((u8 *)pipe_frame + 0x1C));
            (*(int * *)((u8 *)pipe_frame + 0x2C))[5] = (*(gh_uint *)((u8 *)pipe_frame + 0xC));
            (*(int * *)((u8 *)pipe_frame + 0x2C))[6] = (*(gh_uint *)((u8 *)pipe_frame + 0x10));
            (*(int * *)((u8 *)pipe_frame + 0x2C))[7] = (*(gh_uint *)((u8 *)pipe_frame + 0x14));
            (*(int * *)((u8 *)pipe_frame + 0x2C))[8] = (*(gh_uint *)((u8 *)pipe_frame + 0x30)) & 0x7fffffff;
          }
          else {
            puVar4[3] = (*(int *)((u8 *)pipe_frame + 0x0));
            puVar4[4] = (*(int *)((u8 *)pipe_frame + 0x4));
            puVar4[5] = (*(int *)((u8 *)pipe_frame + 0x8));
            *(short *)((int)puVar4 + 6) = *(*(short * *)((u8 *)pipe_frame + 0x38));
            *(short *)(puVar4 + 2) = *(*(short * *)((u8 *)pipe_frame + 0x3C));
            *(short *)((int)puVar4 + 10) = (*(short *)((u8 *)pipe_frame + 0x1C));
            puVar4[7] = (*(gh_uint *)((u8 *)pipe_frame + 0xC));
            puVar4[8] = (*(gh_uint *)((u8 *)pipe_frame + 0x10));
            puVar4[9] = (*(gh_uint *)((u8 *)pipe_frame + 0x14));
            puVar4[0x16] = (*(gh_uint *)((u8 *)pipe_frame + 0x30)) & 0x7fffffff;
            *puVar4 = *(gh_undefined4 *)((*(gh_ushort * *)((u8 *)pipe_frame + 0x40)) + 2);
            *(gh_undefined2 *)(puVar4 + 1) = 0;
            *(gh_undefined1 *)(puVar4 + 0x17) = 3;
            puVar4[0xd] = 0x40000;
            puVar4[0xe] = 0x20000;
            puVar4[0x13] = 0x20000;
            puVar4[0x12] = 0x4000;
            puVar4[0xf] = puVar4[3];
            puVar4[0x10] = puVar4[4];
            puVar4[0x11] = puVar4[5];
            puVar4[0x14] = puVar4[4];
          }
        }
      }
      (*(gh_ushort * *)((u8 *)pipe_frame + 0x40)) = (*(gh_ushort * *)((u8 *)pipe_frame + 0x40)) + 4;
      (*(gh_ushort * *)((u8 *)pipe_frame + 0x44)) = (*(gh_ushort * *)((u8 *)pipe_frame + 0x44)) + 0x1c;
      iVar1 = (int)(short)*(*(gh_ushort * *)((u8 *)pipe_frame + 0x40));
    } while (iVar1 != -1);
  }
  return iVar1;
}

/* X1BTL212 0x0605F8A4: LIB, 2 files */
LIBSYM(X1BTL212, 0x0605F424) extern u8 s2s_btl212_0605F424[];
LIBSYM(X1BTL212, 0x0605F5A8) extern u8 s2s_btl212_0605F5A8[];
LIBSYM(X1BTL212, 0x060649C0) extern u8 s2s_btl212_060649C0[];
LIB(X1BTL212, 0x0605F8A4) void s2_btl212_0605F8A4(void)
{
  int iVar1;
  int *piVar2;
  
  iVar1 = x002_flag_test(0x2f8);
  if (iVar1 == 0) {
    iVar1 = *(*(u32 *volatile *)((u32)((u32)&s2s_btl212_060649C0)));
    piVar2 = (*(u32 *volatile *)((u32)((u32)&s2s_btl212_060649C0)));
    while (iVar1 != 0) {
      ((s32 (*)())((u32)&s2s_btl212_0605F424))(*piVar2,piVar2[1]);
      ((s32 (*)())((u32)&s2s_btl212_0605F5A8))(*piVar2,piVar2[1]);
      piVar2 = piVar2 + 5;
      iVar1 = *piVar2;
    }
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTL216 ---- */
extern gh_undefined4 s2_btl216_0605EEE0(void);
/* X1BTL216 0x0605EEE0: LIB, 4 files */
LIBSYM(X1BTL216, 0x0605F8CC) extern u8 s2s_btl216_0605F8CC[];
LIBSYM(X1BTL216, 0x0605F94C) extern u8 s2s_btl216_0605F94C[];
LIBSYM(X1BTL216, 0x0605FE94) extern u8 s2s_btl216_0605FE94[];
LIBSYM(X1BTL216, 0x06060394) extern u8 s2s_btl216_06060394[];
LIBSYM(X1BTL216, 0x06061D9C) extern u8 s2s_btl216_06061D9C[];
LIBSYM(X1BTL216, 0x06061E0C) extern u8 s2s_btl216_06061E0C[];
LIBSYM(X1BTL216, 0x06064120) extern u8 s2s_btl216_06064120[];
LIBSYM(X1BTL216, 0x06064124) extern u8 s2s_btl216_06064124[];
LIBSYM(X1BTL216, 0x06064128) extern u8 s2s_btl216_06064128[];
LIB(X1BTL216, 0x0605EEE0) gh_undefined4 s2_btl216_0605EEE0(void)
{
  gh_undefined4 uVar1;
  
  (*(char *volatile *)((u32)((u32)&s2s_btl216_06064128))) = (char *)*(*(u32 *volatile *)0x00290000);
  if ((((int)*(*(char *volatile *)((u32)((u32)&s2s_btl216_06064128))) & 2U) == 0) || (((int)*(*(char *volatile *)((u32)((u32)&s2s_btl216_06064128))) & 0x80U) != 0)) {
    (*(volatile u32 *)((u32)((u32)&s2s_btl216_06064124))) = 0x29210c;
    (*(volatile u16 *)((u32)((u32)&s2s_btl216_06064120))) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)((u32)((u32)&s2s_btl216_06064124))) = 0x60a000c;
    (*(volatile u16 *)((u32)((u32)&s2s_btl216_06064120))) = (*(volatile s16 *)0x060A0008);
  }
  ((s32 (*)())((u32)&s2s_btl216_0605F8CC))();
  ((s32 (*)())((u32)&s2s_btl216_0605F94C))(((u32)((u32)&s2s_btl216_06061D9C)));
  ((s32 (*)())((u32)&s2s_btl216_0605FE94))(0x66,0x200000);
  ((s32 (*)())0x06043D24)(((u32)((u32)&s2s_btl216_06061E0C)));
  uVar1 = ((s32 (*)())((u32)&s2s_btl216_06060394))();
  return uVar1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTL208 ---- */
extern void s2_btl208_0605EAAC(void);
extern void s2_btl208_0605EAD0(void);
extern gh_undefined4 s2_btl208_06061318(short param_1,short param_2);
extern void s2_btl208_060616D8(void);
extern void s2_btl208_06061B6C(gh_undefined4 param_1,int param_2);
/* X1BTL208 0x0605EAAC: LIB, 2 files */
LIBSYM(X1BTL208, 0x06065540) extern u8 s2s_btl208_06065540[];
LIBSYM(X1BTL208, 0x06065670) extern u8 s2s_btl208_06065670[];
LIB(X1BTL208, 0x0605EAAC) void s2_btl208_0605EAAC(void)
{
  gh_undefined4 pipe_r0;
  
  pipe_r0 = ((s32 (*)())s1st_dma_copy)((*(volatile u32 *)((u32)((u32)&s2s_btl208_06065670))),((u32)((u32)&s2s_btl208_06065540)),0x100);
  return;
}

/* X1BTL208 0x0605EAD0: LIB, 2 files */
LIBSYM(X1BTL208, 0x06065540) extern u8 s2s_btl208_06065540[];
LIBSYM(X1BTL208, 0x060655C8) extern u8 s2s_btl208_060655C8[];
LIBSYM(X1BTL208, 0x060655D0) extern u8 s2s_btl208_060655D0[];
LIBSYM(X1BTL208, 0x060655D8) extern u8 s2s_btl208_060655D8[];
LIBSYM(X1BTL208, 0x060655E0) extern u8 s2s_btl208_060655E0[];
LIBSYM(X1BTL208, 0x060655E8) extern u8 s2s_btl208_060655E8[];
LIBSYM(X1BTL208, 0x060655F0) extern u8 s2s_btl208_060655F0[];
LIBSYM(X1BTL208, 0x060655F8) extern u8 s2s_btl208_060655F8[];
LIBSYM(X1BTL208, 0x06065600) extern u8 s2s_btl208_06065600[];
LIBSYM(X1BTL208, 0x06065608) extern u8 s2s_btl208_06065608[];
LIBSYM(X1BTL208, 0x06065610) extern u8 s2s_btl208_06065610[];
LIBSYM(X1BTL208, 0x06065618) extern u8 s2s_btl208_06065618[];
LIBSYM(X1BTL208, 0x06065620) extern u8 s2s_btl208_06065620[];
LIBSYM(X1BTL208, 0x06065628) extern u8 s2s_btl208_06065628[];
LIBSYM(X1BTL208, 0x06065630) extern u8 s2s_btl208_06065630[];
LIBSYM(X1BTL208, 0x06065638) extern u8 s2s_btl208_06065638[];
LIBSYM(X1BTL208, 0x06065670) extern u8 s2s_btl208_06065670[];
LIB(X1BTL208, 0x0605EAD0) void s2_btl208_0605EAD0(void)
{
  int iVar2;
  int i;
  u16 *t;
  
  iVar2 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)((u32)((u32)&s2s_btl208_06065670))) = s1st_vdp1_slot_alloc(iVar2,0x10,0x10,2,0x60b0000,0);
  t = (u16 *)((u32)((u32)&s2s_btl208_06065540));
  ((s32 (*)())0x060135AC)(0x4210,((u32)((u32)&s2s_btl208_06065540)));
  i = 0;
  do {
    t[i + 0x0] = 0x2506;
    t[i + 0x4] = 0x2d07;
    t[i + 0x8] = 0x296d;
    t[i + 0xc] = 0x21c8;
    t[i + 0x10] = 0x2148;
    t[i + 0x14] = 0x296c;
    t[i + 0x18] = 0x2969;
    t[i + 0x1c] = 0x354d;
    t[i + 0x20] = 0x298a;
    t[i + 0x24] = 0x318a;
    t[i + 0x28] = 0x296b;
    t[i + 0x2c] = 0x21a8;
    t[i + 0x30] = 0x2db3;
    t[i + 0x34] = 0x2dac;
    t[i + 0x38] = 0x2dcc;
    t[i + 0x3c] = 0x2dcd;
    t[i + 0x40] = 0x2dcd;
    t[i + 0x44] = 0x2dcd;
    t[i + 0x48] = 0x3207;
    t[i + 0x4c] = 0x42e5;
    t[i + 0x50] = 0x31ee;
    t[i + 0x54] = 0x260e;
    t[i + 0x58] = 0x2a4c;
    t[i + 0x5c] = 0x2a46;
    t[i + 0x60] = 0x2e2b;
    t[i + 0x64] = 0x360f;
    t[i + 0x68] = 0x2645;
    t[i + 0x6c] = 0x3630;
    t[i + 0x70] = 0x3630;
    t[i + 0x74] = 0x3a31;
    t[i + 0x78] = 0x3a95;
    t[i + 0x7c] = 0x39eb;
    i = i + 1;
  } while (i < 4);
  s1st_task_add(((u32)(&s2_btl208_0605EAAC)),10);
  return;
}

/* X1BTL208 0x06061318: LIB, 2 files */
LIB(X1BTL208, 0x06061318) gh_undefined4 s2_btl208_06061318(short param_1,short param_2)
{
  u32 pipe_frame[80];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  
  iVar1 = x012_AI((s16)((int)param_1),(int)((short *)((u8 *)pipe_frame + 0x0)),(int)&(*(short *)((u8 *)pipe_frame + 0x128)),(int)((gh_undefined1 *)((u8 *)pipe_frame + 0x94)),(int)((gh_undefined1 *)((u8 *)pipe_frame + 0x12A)));
  if ((short)iVar1 == 1) {
    iVar1 = 0;
    if ((*(short *)((u8 *)pipe_frame + 0x128)) < 1) {
      return 0;
    }
    do {
      if (((short *)((u8 *)pipe_frame + 0x0))[iVar1] != param_2) {
        return 1;
      }
      iVar1 = (int)(short)((short)iVar1 + 1);
    } while (iVar1 < (*(short *)((u8 *)pipe_frame + 0x128)));
  }
  return 0;
}

/* X1BTL208 0x060616D8: LIB, 2 files */
LIBSYM(X1BTL208, 0x060640A4) extern u8 s2s_btl208_060640A4[];
LIB(X1BTL208, 0x060616D8) void s2_btl208_060616D8(void)
{
  gh_uint uVar1;
  int iVar2;
  gh_ushort uVar3;
  gh_uint uVar4;
  gh_ushort uVar5;
  int iVar6;
  gh_uint uVar7;
  gh_uint uVar8;
  
  iVar6 = 0;
  do {
    uVar8 = 0;
    do {
      if (iVar6 == 0) {
        uVar4 = uVar8;
        if ((int)uVar8 < 0) {
          uVar4 = uVar8 + 3;
        }
        uVar4 = ((int)uVar4 >> 2) + 7;
        if (0x1f < (int)uVar4) {
          uVar4 = 0x1f;
        }
        uVar7 = uVar8 & 1;
        if (uVar7 == 0) {
          uVar4 = uVar4 - 2;
        }
        uVar1 = uVar8;
        if ((int)uVar8 < 0) {
          uVar1 = uVar8 + 3;
        }
        iVar2 = ((int)uVar1 >> 2) + 3;
        if (0x1f < iVar2) {
          iVar2 = 0x1f;
        }
        uVar5 = (gh_ushort)iVar2;
        if (uVar7 == 0) {
          uVar5 = uVar5 - 2;
        }
        uVar1 = uVar8;
        if ((int)uVar8 < 0) {
          uVar1 = uVar8 + 3;
        }
        uVar1 = ((int)uVar1 >> 2) + 6;
        if (0x1f < (int)uVar1) {
          uVar1 = 0x1f;
        }
        if (uVar7 == 0) {
          uVar1 = uVar1 - 2;
        }
        uVar3 = (gh_ushort)((uVar4 & 0x1f) << 10) | (gh_ushort)((uVar1 & 0x1f) << 5);
        uVar5 = uVar5 & 0x1f;
      }
      else {
        uVar4 = uVar8 - 0x40;
        if ((int)uVar4 < 0) {
          uVar4 = 0;
        }
        iVar2 = uVar4 * 3;
        if (iVar2 < 0) {
          iVar2 = iVar2 + 3;
        }
        uVar7 = iVar2 >> 2;
        if (0x1f < (int)uVar7) {
          uVar7 = 0x1f;
        }
        uVar4 = (int)(((uVar4 & 0x80000000) != 0) + uVar4) >> 1 & 0x1f;
        uVar5 = (gh_ushort)uVar4;
        uVar3 = (gh_ushort)((uVar7 & 0x1f) << 10) | (gh_ushort)(uVar4 << 5);
      }
      *(gh_ushort *)(iVar6 * 0x100 + ((u32)((u32)&s2s_btl208_060640A4)) + uVar8 * 2) = uVar3 | uVar5 | 0x8000;
      uVar8 = uVar8 + 1;
    } while ((int)uVar8 < 0x80);
    iVar6 = iVar6 + 1;
  } while (iVar6 < 1);
  return;
}

/* X1BTL208 0x06061B6C: LIB, 2 files */
LIBSYM(X1BTL208, 0x06064010) extern u8 s2s_btl208_06064010[];
LIBSYM(X1BTL208, 0x060641A4) extern u8 s2s_btl208_060641A4[];
LIBSYM(X1BTL208, 0x060651E4) extern u8 s2s_btl208_060651E4[];
LIB(X1BTL208, 0x06061B6C) void s2_btl208_06061B6C(gh_undefined4 param_1,int param_2)
{
  gh_uint uVar1;
  
  uVar1 = param_2 * 3 & 0x1f;
  (*(volatile u32 *)((u32)((u32)&s2s_btl208_060651E4))) = (*(volatile u32 *)((u32)((u32)&s2s_btl208_06064010)));
  (*(volatile u32 *)((u32)((u32)&s2s_btl208_060651E4 + 0x4))) = (*(volatile u32 *)((u32)((u32)&s2s_btl208_060641A4))) + uVar1 * 0x40;
  (*(volatile u32 *)((u32)((u32)&s2s_btl208_060651E4 + 0x10))) = 0;
  (*(volatile u32 *)((u32)((u32)&s2s_btl208_060651E4 + 0x1C))) = (*(volatile u32 *)((u32)((u32)&s2s_btl208_060641A4)));
  (*(volatile u32 *)((u32)((u32)&s2s_btl208_060651E4 + 0x20))) = (*(volatile u32 *)((u32)((u32)&s2s_btl208_060641A4)));
  (*(volatile u32 *)((u32)((u32)&s2s_btl208_060651E4 + 0x28))) = 0;
  (*(volatile u32 *)((u32)((u32)&s2s_btl208_060651E4 + 0x2C))) = 0;
  (*(volatile u32 *)((u32)((u32)&s2s_btl208_060651E4 + 0xC))) = (0x20 - uVar1) * 0x20;
  (*(volatile u32 *)((u32)((u32)&s2s_btl208_060651E4 + 0x30))) = (*(volatile u32 *)((u32)((u32)&s2s_btl208_060641A4)));
  (*(volatile u32 *)((u32)((u32)&s2s_btl208_060651E4 + 0x34))) = (*(volatile u32 *)((u32)((u32)&s2s_btl208_060641A4)));
  (*(volatile u32 *)((u32)((u32)&s2s_btl208_060651E4 + 0x24))) = uVar1 * 0x20;
  (*(volatile u32 *)((u32)((u32)&s2s_btl208_060651E4 + 0x18))) = (*(volatile u32 *)((u32)((u32)&s2s_btl208_06064010))) + (0x1f - uVar1) * 0x40;
  (*(volatile u32 *)((u32)((u32)&s2s_btl208_060651E4 + 0x8))) = (*(volatile u32 *)((u32)((u32)&s2s_btl208_060651E4 + 0x4)));
  (*(volatile u32 *)((u32)((u32)&s2s_btl208_060651E4 + 0x38))) = ((s32 (*)())FN1ST(0x06013BEC))(0x20);
  (*(volatile u32 *)((u32)((u32)&s2s_btl208_060651E4 + 0x3C))) = 0x400;
  (*(volatile u32 *)((u32)((u32)&s2s_btl208_060651E4 + 0x40))) = 1;
  (*(volatile u32 *)((u32)((u32)&s2s_btl208_060651E4 + 0x44))) = 0;
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTL214 ---- */
extern gh_undefined4 s2_btl214_0605F1D0(void);
extern gh_undefined4 s2_btl214_060604E4(short param_1);
extern void s2_btl214_06061478(void);
extern void s2_btl214_06061518(void);
/* X1BTL214 0x0605F1D0: LIB, 2 files */
LIBSYM(X1BTL214, 0x0605FBC4) extern u8 s2s_btl214_0605FBC4[];
LIBSYM(X1BTL214, 0x0605FC44) extern u8 s2s_btl214_0605FC44[];
LIBSYM(X1BTL214, 0x0606018C) extern u8 s2s_btl214_0606018C[];
LIBSYM(X1BTL214, 0x06061D94) extern u8 s2s_btl214_06061D94[];
LIBSYM(X1BTL214, 0x06061DF8) extern u8 s2s_btl214_06061DF8[];
LIBSYM(X1BTL214, 0x06061E18) extern u8 s2s_btl214_06061E18[];
LIBSYM(X1BTL214, 0x06065040) extern u8 s2s_btl214_06065040[];
LIBSYM(X1BTL214, 0x06065044) extern u8 s2s_btl214_06065044[];
LIBSYM(X1BTL214, 0x06065048) extern u8 s2s_btl214_06065048[];
LIB(X1BTL214, 0x0605F1D0) gh_undefined4 s2_btl214_0605F1D0(void)
{
  gh_undefined4 uVar1;
  gh_code *pcVar2;
  gh_dword dVar3;
  
  (*(char *volatile *)((u32)((u32)&s2s_btl214_06065048))) = (char *)*(*(u32 *volatile *)0x00290000);
  if ((((int)*(*(char *volatile *)((u32)((u32)&s2s_btl214_06065048))) & 2U) == 0) || (((int)*(*(char *volatile *)((u32)((u32)&s2s_btl214_06065048))) & 0x80U) != 0)) {
    (*(volatile u32 *)((u32)((u32)&s2s_btl214_06065044))) = 0x29210c;
    (*(volatile u16 *)((u32)((u32)&s2s_btl214_06065040))) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)((u32)((u32)&s2s_btl214_06065044))) = 0x60a000c;
    (*(volatile u16 *)((u32)((u32)&s2s_btl214_06065040))) = (*(volatile s16 *)0x060A0008);
  }
  ((s32 (*)())((u32)&s2s_btl214_0605FBC4))();
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x04') {
    dVar3 = ((u32)((u32)&s2s_btl214_06061DF8));
    pcVar2 = (gh_code *)((u32)((u32)&s2s_btl214_0605FC44));
  }
  else {
    ((s32 (*)())((u32)&s2s_btl214_0605FC44))(((u32)((u32)&s2s_btl214_06061D94)));
    ((s32 (*)())((u32)&s2s_btl214_0606018C))(0x66,0x200000);
    dVar3 = ((u32)((u32)&s2s_btl214_06061E18));
    pcVar2 = (gh_code *)0x6043d24;
  }
  uVar1 = (*pcVar2)(dVar3);
  return uVar1;
}

/* X1BTL214 0x060604E4: LIB, 2 files */
extern int s2_btl214_06061554(void);
LIB(X1BTL214, 0x060604E4) gh_undefined4 s2_btl214_060604E4(short param_1)
{
  int iVar1;
  gh_undefined1 uVar2;
  
  if (param_1 == 0x20) {
    iVar1 = x002_get_unit_record(0x20);
    iVar1 = x002_get_unit_record((u8)((int)*(gh_undefined1 *)(iVar1 + 0x47)));
    if (*(short *)(iVar1 + 0x82) < 1) {
      iVar1 = x002_get_unit_record(0x20);
      uVar2 = ((s32 (*)())((u32)&s2_btl214_06061554))();
      *(gh_undefined1 *)(iVar1 + 0x47) = uVar2;
    }
  }
  return 0;
}

/* X1BTL214 0x06061478: LIB, 7 files */
LIBSYM(X1BTL214, 0x06061468) extern u8 s2s_btl214_06061468[];
LIBSYM(X1BTL214, 0x06061470) extern u8 s2s_btl214_06061470[];
LIB(X1BTL214, 0x06061478) void s2_btl214_06061478(void)
{
  int iVar1;
  gh_uint uVar2;
  
  iVar1 = x002_get_unit_record(0x20);
  uVar2 = x002_force_nibble_get(0x80);
  if ((uVar2 & 8) == 0) {
    if (uVar2 == 0) {
      x002_force_nibble_set(0x80,(gh_uint)*(gh_byte *)((*(volatile u32 *)0x0602A054) + 0x102));
      s1st_debug_print(((u32)((u32)&s2s_btl214_06061470)),0x14,0x14);
    }
  }
  else {
    s1st_debug_print(((u32)((u32)&s2s_btl214_06061468)),0x14,0x14);
    x002_force_nibble_set(0x80,(u8)(uVar2 & 7));
  }
  if (*(short *)(iVar1 + 0x82) < 1) {
    *(short *)(iVar1 + 0x82) = 1;
  }
  *(gh_undefined1 *)(iVar1 + 0x96) = 1;
  return;
}

/* X1BTL214 0x06061518: LIB, 7 files */
LIB(X1BTL214, 0x06061518) void s2_btl214_06061518(void)
{
  int iVar1;
  int iVar2;
  
  iVar1 = x002_get_unit_record(0x20);
  iVar2 = bank_s2_force_list(1,0);
  if (0xc < iVar2) {
    x002_force_bench(0x20);
  }
  *(gh_undefined1 *)(iVar1 + 0x96) = 0;
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTL218 ---- */
extern void s2_btl218_0605FFB4(void);
extern void s2_btl218_060600E0(void);
extern void s2_btl218_060602B4(void);
extern void s2_btl218_0606073C(int param_1,gh_uint param_2,gh_undefined2 param_3);
extern int s2_btl218_060607B0(void);
extern void s2_btl218_06062C68(void);
extern void s2_btl218_06062E38(void);
/* X1BTL218 0x0605FFB4: LIB, 2 files */
LIBSYM(X1BTL218, 0x06061394) extern u8 s2s_btl218_06061394[];
LIBSYM(X1BTL218, 0x060631DC) extern u8 s2s_btl218_060631DC[];
LIB(X1BTL218, 0x0605FFB4) void s2_btl218_0605FFB4(void)
{
  u32 pipe_frame[13];   /* the stack locals at Ghidra's offsets */
  short sVar1;
  int iVar2;
  short *psVar3;
  gh_uint uVar4;
  
  ((short *)((u8 *)pipe_frame + 0x0))[0] = 0x13c;
  ((short *)((u8 *)pipe_frame + 0x0))[1] = 0x65;
  ((short *)((u8 *)pipe_frame + 0x0))[2] = 0x5f;
  ((short *)((u8 *)pipe_frame + 0x0))[3] = 0x147;
  ((short *)((u8 *)pipe_frame + 0x0))[4] = 0x161;
  ((short *)((u8 *)pipe_frame + 0x0))[5] = 0x161;
  ((short *)((u8 *)pipe_frame + 0x0))[6] = 0xf2;
  ((short *)((u8 *)pipe_frame + 0x0))[7] = 0xf4;
  ((short *)((u8 *)pipe_frame + 0x0))[8] = 0xffff;
  iVar2 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)((u32)((u32)&s2s_btl218_060631DC))) = s1st_vdp1_slot_alloc(iVar2,8,8,2,0x60b0000,0);
  psVar3 = ((short *)((u8 *)pipe_frame + 0x0));
  if ((*(volatile u32 *)((u32)((u32)&s2s_btl218_060631DC))) != 0) {
    iVar2 = (*(volatile u32 *)((u32)((u32)&s2s_btl218_060631DC)));
    if ((*(volatile u32 *)((u32)((u32)&s2s_btl218_060631DC))) < 0) {
      iVar2 = (*(volatile u32 *)((u32)((u32)&s2s_btl218_060631DC))) + 7;
    }
    uVar4 = iVar2 >> 3 & 0xffff;
    iVar2 = 0;
    do {
      ((s32 (*)())((u32)&s2s_btl218_06061394))(1,(int)*psVar3,4,4);
      sVar1 = *psVar3;
      psVar3 = psVar3 + 1;
      ((s32 (*)())((u32)&s2s_btl218_06061394))(1,(int)sVar1,6,(u16)(uVar4));
      iVar2 = iVar2 + 1;
    } while (iVar2 < 3);
    iVar2 = 3;
    psVar3 = ((short *)((u8 *)pipe_frame + 0x0)) + 3;
    do {
      ((s32 (*)())((u32)&s2s_btl218_06061394))(1,(int)*psVar3,4,4);
      sVar1 = *psVar3;
      psVar3 = psVar3 + 1;
      ((s32 (*)())((u32)&s2s_btl218_06061394))(1,(int)sVar1,6,(u16)(uVar4 + 1 & 0xffff));
      iVar2 = iVar2 + 1;
    } while (iVar2 < 6);
    iVar2 = 6;
    psVar3 = ((short *)((u8 *)pipe_frame + 0x0)) + 6;
    do {
      ((s32 (*)())((u32)&s2s_btl218_06061394))(1,(int)*psVar3,4,4);
      sVar1 = *psVar3;
      psVar3 = psVar3 + 1;
      ((s32 (*)())((u32)&s2s_btl218_06061394))(1,(int)sVar1,6,(u16)(uVar4 + 2 & 0xffff));
      iVar2 = iVar2 + 1;
    } while (iVar2 < 8);
  }
  return;
}

/* X1BTL218 0x060600E0: LIB, 2 files */
LIBSYM(X1BTL218, 0x060631E0) extern u8 s2s_btl218_060631E0[];
LIBSYM(X1BTL218, 0x060631E2) extern u8 s2s_btl218_060631E2[];
LIBSYM(X1BTL218, 0x06065728) extern u8 s2s_btl218_06065728[];
LIBSYM(X1BTL218, 0x06067910) extern u8 s2s_btl218_06067910[];
LIB(X1BTL218, 0x060600E0) void s2_btl218_060600E0(void)
{
  int iVar1;
  int iVar2;
  gh_uint uVar3;
  char cVar4;
  char cVar5;
  int iVar6;
  
  iVar1 = ((s32 (*)())FN1ST(0x060057E0))((int)(*(volatile s16 *)((u32)((u32)&s2s_btl218_060631E0))));
  iVar1 = (iVar1 + 0x10000U) * 3;
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0xffff;
  }
  cVar4 = '\x10' - (char)((gh_uint)iVar1 >> 0x10);
  (*(volatile s16 *)((u32)((u32)&s2s_btl218_060631E0))) = (*(volatile s16 *)((u32)((u32)&s2s_btl218_060631E0))) + 0xb6;
  iVar1 = ((s32 (*)())FN1ST(0x060057E0))((int)(*(volatile s16 *)((u32)((u32)&s2s_btl218_060631E2))));
  iVar1 = (iVar1 + 0x10000U) * 3;
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0xffff;
  }
  iVar6 = (int)(char)('\x10' - (char)((gh_uint)iVar1 >> 0x10));
  (*(volatile s16 *)((u32)((u32)&s2s_btl218_060631E2))) = (*(volatile s16 *)((u32)((u32)&s2s_btl218_060631E2))) + 0x7f;
  iVar1 = ((s32 (*)())FN1ST(0x060057E0))((int)(*(volatile s16 *)((u32)((u32)&s2s_btl218_06065728))));
  iVar2 = ((s32 (*)())FN1ST(0x06005804))((int)(*(volatile s16 *)((u32)((u32)&s2s_btl218_06065728))));
  iVar1 = ((int)(iVar1 + iVar2 + (gh_uint)((iVar1 + iVar2 & 0x80000000U) != 0)) >> 1) * 6;
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0xffff;
  }
  cVar5 = (char)((gh_uint)iVar1 >> 0x10);
  iVar1 = (int)cVar5;
  (*(volatile u16 *)((u32)((u32)&s2s_btl218_06067910))) =
       (gh_ushort)((iVar6 + iVar1 & 0x1fU) << 10) | (gh_ushort)((iVar1 + 0x10U & 0x1f) << 5) |
       (short)cVar4 + (short)cVar5 & 0x1fU;
  (*(volatile u16 *)((u32)((u32)&s2s_btl218_06067910 + 0x2))) =
       (gh_ushort)((iVar6 - iVar1 & 0x1fU) << 10) | (gh_ushort)((0x10U - iVar1 & 0x1f) << 5) |
       (short)cVar4 - (short)cVar5 & 0x1fU;
  (*(volatile u16 *)((u32)((u32)&s2s_btl218_06067910 + 0x4))) = (*(volatile u16 *)((u32)((u32)&s2s_btl218_06067910)));
  (*(volatile u16 *)((u32)((u32)&s2s_btl218_06067910 + 0x6))) = (*(volatile u16 *)((u32)((u32)&s2s_btl218_06067910 + 0x2)));
  uVar3 = iVar1 + 8U & 0x1f;
  (*(volatile u16 *)((u32)((u32)&s2s_btl218_06067910 + 0x10))) =
       (gh_ushort)(((int)cVar4 + iVar1 + -1 & 0x1fU) << 10) | (gh_ushort)(uVar3 << 5) | (gh_ushort)uVar3;
  (*(volatile u16 *)((u32)((u32)&s2s_btl218_06067910 + 0x12))) = 0x4210;
  (*(volatile u16 *)((u32)((u32)&s2s_btl218_06067910 + 0x14))) = 0x4210;
  (*(volatile u16 *)((u32)((u32)&s2s_btl218_06067910 + 0x16))) = (*(volatile u16 *)((u32)((u32)&s2s_btl218_06067910 + 0x10)));
  uVar3 = iVar1 + 0x14U & 0x1f;
  (*(volatile s16 *)((u32)((u32)&s2s_btl218_06065728))) = (*(volatile s16 *)((u32)((u32)&s2s_btl218_06065728))) + 0x444;
  (*(volatile u16 *)((u32)((u32)&s2s_btl218_06067910 + 0x8))) = (gh_ushort)(uVar3 << 10) | (gh_ushort)((iVar1 + 0x15U & 0x1f) << 5) | (gh_ushort)uVar3;
  uVar3 = 0x14U - iVar1 & 0x1f;
  (*(volatile u16 *)((u32)((u32)&s2s_btl218_06067910 + 0xA))) = (gh_ushort)(uVar3 << 10) | (gh_ushort)((0x15U - iVar1 & 0x1f) << 5) | (gh_ushort)uVar3;
  (*(volatile u16 *)((u32)((u32)&s2s_btl218_06067910 + 0xC))) = (*(volatile u16 *)((u32)((u32)&s2s_btl218_06067910 + 0x8)));
  (*(volatile u16 *)((u32)((u32)&s2s_btl218_06067910 + 0xE))) = (*(volatile u16 *)((u32)((u32)&s2s_btl218_06067910 + 0xA)));
  return;
}

/* X1BTL218 0x060602B4: LIB, 2 files */
LIBSYM(X1BTL218, 0x06061394) extern u8 s2s_btl218_06061394[];
LIBSYM(X1BTL218, 0x060631DC) extern u8 s2s_btl218_060631DC[];
LIB(X1BTL218, 0x060602B4) void s2_btl218_060602B4(void)
{
  u32 pipe_frame[16];   /* the stack locals at Ghidra's offsets */
  short sVar1;
  int iVar2;
  short *psVar3;
  gh_uint uVar4;
  gh_uint uVar5;
  short *psVar6;
  
  ((short *)((u8 *)pipe_frame + 0x0))[0] = 0xe;
  ((short *)((u8 *)pipe_frame + 0x0))[1] = 0x5d;
  ((short *)((u8 *)pipe_frame + 0x0))[2] = 0xd2;
  ((short *)((u8 *)pipe_frame + 0x0))[3] = 0xffff;
  ((short *)((u8 *)pipe_frame + 0x0))[4] = 0x23;
  ((short *)((u8 *)pipe_frame + 0x0))[5] = 0x22;
  ((short *)((u8 *)pipe_frame + 0x0))[6] = 0xffff;
  ((short *)((u8 *)pipe_frame + 0x10))[0] = 199;
  ((short *)((u8 *)pipe_frame + 0x10))[1] = 0xd0;
  ((short *)((u8 *)pipe_frame + 0x10))[2] = 0xcb;
  ((short *)((u8 *)pipe_frame + 0x10))[3] = 0xffff;
  ((short *)((u8 *)pipe_frame + 0x10))[4] = 0xc6;
  ((short *)((u8 *)pipe_frame + 0x10))[5] = 0xd1;
  ((short *)((u8 *)pipe_frame + 0x10))[6] = 0xca;
  ((short *)((u8 *)pipe_frame + 0x10))[7] = 0xffff;
  iVar2 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)((u32)((u32)&s2s_btl218_060631DC))) = s1st_vdp1_slot_alloc(iVar2,8,0x10,2,0x60b0000,0);
  psVar3 = ((short *)((u8 *)pipe_frame + 0x0));
  psVar6 = ((short *)((u8 *)pipe_frame + 0x0));
  if ((*(volatile u32 *)((u32)((u32)&s2s_btl218_060631DC))) != 0) {
    iVar2 = (*(volatile u32 *)((u32)((u32)&s2s_btl218_060631DC)));
    if ((*(volatile u32 *)((u32)((u32)&s2s_btl218_060631DC))) < 0) {
      iVar2 = (*(volatile u32 *)((u32)((u32)&s2s_btl218_060631DC))) + 7;
    }
    uVar5 = iVar2 >> 3 & 0xffff;
    iVar2 = 0;
    do {
      ((s32 (*)())((u32)&s2s_btl218_06061394))(1,(int)*psVar3,4,4);
      sVar1 = *psVar3;
      psVar3 = psVar3 + 1;
      ((s32 (*)())((u32)&s2s_btl218_06061394))(1,(int)sVar1,6,(u16)(uVar5));
      iVar2 = iVar2 + 1;
    } while (iVar2 < 3);
    iVar2 = 0;
    do {
      ((s32 (*)())((u32)&s2s_btl218_06061394))(1,(int)((short *)((u8 *)pipe_frame + 0x0))[iVar2 + 4],4,4);
      ((s32 (*)())((u32)&s2s_btl218_06061394))(1,(int)((short *)((u8 *)pipe_frame + 0x0))[iVar2 + 4],6,(u16)(uVar5 + 2 & 0xffff));
      iVar2 = iVar2 + 1;
    } while (iVar2 < 2);
    iVar2 = 0;
    do {
      uVar4 = (uVar5 + 3 & 0xffff) + iVar2 & 0xffff;
      s2_btl218_0606073C((int)*(short *)((int)psVar6 + 0x10),0x1b,(u16)(uVar4));
      s2_btl218_0606073C((int)*(short *)((int)psVar6 + 0x18),0x1b,(u16)(uVar4));
      iVar2 = iVar2 + 1;
      psVar6 = (short *)((int)psVar6 + 2);
    } while (iVar2 < 3);
  }
  return;
}

/* X1BTL218 0x0606073C: LIB, 2 files */
LIBSYM(X1BTL218, 0x06067990) extern u8 s2s_btl218_06067990[];
LIB(X1BTL218, 0x0606073C) void s2_btl218_0606073C(int param_1,gh_uint param_2,gh_undefined2 param_3)
{
  int iVar1;
  int iVar2;
  gh_byte *pbVar3;
  gh_ushort *puVar4;
  int iVar5;
  gh_undefined2 *puVar6;
  gh_ushort *puVar7;
  int *piVar8;
  int iVar9;
  
  iVar9 = 0;
  piVar8 = (int *)((*(volatile u32 *)((u32)((u32)&s2s_btl218_06067990))) + param_1 * 0x3c);
  do {
    iVar5 = *(int *)(*piVar8 + 0xc);
    iVar2 = 0;
    iVar1 = *(int *)(*piVar8 + 0x10);
    if (0 < iVar5) {
      puVar6 = (gh_undefined2 *)(iVar1 + 8);
      puVar7 = (gh_ushort *)(iVar1 + 4);
      pbVar3 = (gh_byte *)(iVar1 + 1);
      puVar4 = (gh_ushort *)(iVar1 + 2);
      do {
        if (*puVar4 == param_2) {
          *pbVar3 = *pbVar3 & 0xf7;
          *puVar7 = *puVar7 | 4;
          *puVar6 = param_3;
        }
        puVar6 = puVar6 + 6;
        puVar7 = puVar7 + 6;
        pbVar3 = pbVar3 + 0xc;
        iVar2 = iVar2 + 1;
        puVar4 = puVar4 + 6;
      } while (iVar2 < iVar5);
    }
    iVar9 = iVar9 + 1;
    piVar8 = piVar8 + 1;
  } while (iVar9 < 8);
  return;
}

/* X1BTL218 0x060607B0: LIB, 2 files */
LIBSYM(X1BTL218, 0x060631DC) extern u8 s2s_btl218_060631DC[];
LIBSYM(X1BTL218, 0x06067910) extern u8 s2s_btl218_06067910[];
LIB(X1BTL218, 0x060607B0) int s2_btl218_060607B0(void)
{
  gh_undefined2 uVar1;
  int iVar2;
  gh_undefined2 *puVar3;
  int iVar4;
  
  iVar2 = (int)(*(volatile s8 *)0x060FFC13);
  if (iVar2 != 1) {
    iVar4 = 0;
    if ((*(volatile u32 *)((u32)((u32)&s2s_btl218_060631DC))) != 0) {
      puVar3 = (gh_undefined2 *)((u32)((u32)&s2s_btl218_06067910));
      do {
        iVar2 = iVar4 * 2;
        iVar4 = iVar4 + 1;
        uVar1 = *puVar3;
        puVar3 = puVar3 + 1;
        *(gh_undefined2 *)((*(volatile u32 *)((u32)((u32)&s2s_btl218_060631DC))) + iVar2) = uVar1;
      } while (iVar4 < 0x10);
    }
    return iVar2;
  }
  return 1;
}

/* X1BTL218 0x06062C68: LIB, 2 files */
LIBSYM(X1BTL218, 0x060657C0) extern u8 s2s_btl218_060657C0[];
LIB(X1BTL218, 0x06062C68) void s2_btl218_06062C68(void)
{
  gh_uint uVar1;
  gh_uint uVar2;
  gh_undefined2 uVar3;
  gh_uint uVar4;
  int iVar5;
  gh_uint uVar6;
  
  iVar5 = 0;
  uVar4 = 0xffffff10;
  uVar6 = 0xffffff40;
  do {
    uVar1 = (int)(uVar4 + ((uVar4 & 0x80000000) != 0)) >> 1;
    uVar2 = uVar6;
    if ((int)uVar6 < 0) {
      uVar2 = 0;
    }
    if (0x1f < (int)uVar2) {
      uVar2 = 0x1f;
    }
    if (0x1f < (int)uVar1) {
      uVar1 = 0x1f;
    }
    if ((int)uVar1 < 0) {
      uVar1 = 0;
    }
    uVar2 = (uVar2 & 0x1f) << 10 | (uVar1 & 0x1f) << 5 | uVar2 & 0x1f | 0x8000;
    uVar3 = (gh_undefined2)uVar2;
    if (uVar2 == 0x8000) {
      uVar3 = 0;
    }
    *(gh_undefined2 *)(iVar5 * 2 + ((u32)((u32)&s2s_btl218_060657C0))) = uVar3;
    uVar4 = uVar4 + 3;
    iVar5 = iVar5 + 1;
    uVar6 = uVar6 + 2;
  } while (iVar5 < 0x80);
  return;
}

/* X1BTL218 0x06062E38: LIB, 2 files */
LIBSYM(X1BTL218, 0x06062CFC) extern u8 s2s_btl218_06062CFC[];
LIBSYM(X1BTL218, 0x06065688) extern u8 s2s_btl218_06065688[];
LIBSYM(X1BTL218, 0x060656B0) extern u8 s2s_btl218_060656B0[];
LIBSYM(X1BTL218, 0x060656EC) extern u8 s2s_btl218_060656EC[];
LIB(X1BTL218, 0x06062E38) void s2_btl218_06062E38(void)
{
  (*(volatile u32 *)((u32)((u32)&s2s_btl218_060656B0 + 0x30))) = ((s32 (*)())FN1ST(0x06013BEC))(0x19);
  (*(volatile u32 *)((u32)((u32)&s2s_btl218_060656EC + 0x30))) = ((s32 (*)())FN1ST(0x06013BEC))(0x1a);
  ((s32 (*)())FN1ST(0x06015174))(0x11,((u32)((u32)&s2s_btl218_06065688)),((u32)((u32)&s2s_btl218_06062CFC)),1);
  ((s32 (*)())FN1ST(0x060152A0))(0x11,((u32)((u32)&s2s_btl218_06065688)),((u32)((u32)&s2s_btl218_06062CFC)));
  ((s32 (*)())FN1ST(0x060152A0))(0x22,((u32)((u32)&s2s_btl218_060656B0)),0);
  ((s32 (*)())FN1ST(0x060152A0))(0x22,((u32)((u32)&s2s_btl218_060656EC)),0);
  s2_btl218_06062C68();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTL215 ---- */
extern void s2_btl215_0606012C(void);
extern void s2_btl215_06060370(void);
extern gh_undefined4 s2_btl215_060603EC(void);
extern void s2_btl215_060606D8(void);
extern void s2_btl215_06060758(void);
extern void s2_btl215_06062248(void);
/* X1BTL215 0x0606012C: LIB, 2 files */
LIBSYM(X1BTL215, 0x06066C14) extern u8 s2s_btl215_06066C14[];
LIBSYM(X1BTL215, 0x06066C40) extern u8 s2s_btl215_06066C40[];
LIBSYM(X1BTL215, 0x06066C44) extern u8 s2s_btl215_06066C44[];
LIB(X1BTL215, 0x0606012C) void s2_btl215_0606012C(void)
{
  gh_word wVar1;
  int iVar2;
  
  if (((*(volatile s16 *)0x060214BA) & 0x800) != 0) {
    (*(volatile u32 *)((u32)((u32)&s2s_btl215_06066C14))) = 0x11eb;
    (*(volatile u32 *)((u32)((u32)&s2s_btl215_06066C44))) = 0x11eb;
    (*(volatile u32 *)((u32)((u32)&s2s_btl215_06066C40))) = 0x11eb;
  }
  if (((*(volatile s16 *)0x060214BA) & 0x40) == 0) {
    if (((*(volatile s16 *)0x060214BA) & 0x400) != 0) {
      wVar1 = 0xff00;
      goto LAB_0606016c;
    }
  }
  else {
    wVar1 = 0x100;
LAB_0606016c:
    (*(volatile u32 *)((u32)((u32)&s2s_btl215_06066C14))) = (*(volatile u32 *)((u32)((u32)&s2s_btl215_06066C14))) + (short)wVar1;
  }
  if (((*(volatile s16 *)0x060214BA) & 0x20) == 0) {
    if (((*(volatile s16 *)0x060214BA) & 0x100) != 0) {
      wVar1 = 0xff00;
      goto LAB_06060192;
    }
  }
  else {
    wVar1 = 0x100;
LAB_06060192:
    (*(volatile u32 *)((u32)((u32)&s2s_btl215_06066C44))) = (*(volatile u32 *)((u32)((u32)&s2s_btl215_06066C44))) + (short)wVar1;
  }
  if (((*(volatile s16 *)0x060214BA) & 0x10) == 0) {
    if (((*(volatile s16 *)0x060214BA) & 0x200) == 0) goto LAB_060601bc;
    wVar1 = 0xff00;
  }
  else {
    wVar1 = 0x100;
  }
  (*(volatile u32 *)((u32)((u32)&s2s_btl215_06066C40))) = (*(volatile u32 *)((u32)((u32)&s2s_btl215_06066C40))) + (short)wVar1;
LAB_060601bc:
  iVar2 = s1st_text_cell_addr(0x18,0x18);
  s1st_SGL((*(volatile u32 *)((u32)((u32)&s2s_btl215_06066C14))),iVar2);
  iVar2 = s1st_text_cell_addr(0x18,0x19);
  s1st_SGL((*(volatile u32 *)((u32)((u32)&s2s_btl215_06066C44))),iVar2);
  iVar2 = s1st_text_cell_addr(0x18,0x1a);
  s1st_SGL((*(volatile u32 *)((u32)((u32)&s2s_btl215_06066C40))),iVar2);
  return;
}

/* X1BTL215 0x06060370: LIB, 2 files */
LIBSYM(X1BTL215, 0x060646B4) extern u8 s2s_btl215_060646B4[];
LIBSYM(X1BTL215, 0x060646B5) extern u8 s2s_btl215_060646B5[];
LIB(X1BTL215, 0x06060370) void s2_btl215_06060370(void)
{
  if ((*(volatile s8 *)((u32)((u32)&s2s_btl215_060646B5))) == '\0') {
    if (((*(volatile s16 *)0x060214AC) & 0x20) == 0) {
      if (((*(volatile s16 *)0x060214AC) & 0x100) == 0) goto LAB_060603a4;
      (*(volatile s8 *)((u32)((u32)&s2s_btl215_060646B4))) = (*(volatile s8 *)((u32)((u32)&s2s_btl215_060646B4))) + -1;
    }
    else {
      (*(volatile s8 *)((u32)((u32)&s2s_btl215_060646B4))) = (*(volatile s8 *)((u32)((u32)&s2s_btl215_060646B4))) + '\x01';
    }
    (*(volatile s8 *)((u32)((u32)&s2s_btl215_060646B5))) = '\x04';
  }
LAB_060603a4:
  s1st_set_sys_byte(5,(gh_uint)(*(volatile s8 *)((u32)((u32)&s2s_btl215_060646B4))) & 0x1f);
  s1st_debug_print_hex((gh_uint)(*(volatile s8 *)((u32)((u32)&s2s_btl215_060646B4))) & 0x1f,8,0x18);
  if ('\0' < (*(volatile s8 *)((u32)((u32)&s2s_btl215_060646B5)))) {
    (*(volatile s8 *)((u32)((u32)&s2s_btl215_060646B5))) = (*(volatile s8 *)((u32)((u32)&s2s_btl215_060646B5))) + -1;
  }
  return;
}

/* X1BTL215 0x060603EC: LIB, 2 files */
extern gh_undefined4 s2_btl215_060602AC(void);
LIBSYM(X1BTL215, 0x0606119C) extern u8 s2s_btl215_0606119C[];
LIBSYM(X1BTL215, 0x0606125C) extern u8 s2s_btl215_0606125C[];
LIBSYM(X1BTL215, 0x06061424) extern u8 s2s_btl215_06061424[];
LIBSYM(X1BTL215, 0x06062618) extern u8 s2s_btl215_06062618[];
LIBSYM(X1BTL215, 0x06062950) extern u8 s2s_btl215_06062950[];
LIBSYM(X1BTL215, 0x06062CB4) extern u8 s2s_btl215_06062CB4[];
LIBSYM(X1BTL215, 0x06063848) extern u8 s2s_btl215_06063848[];
LIBSYM(X1BTL215, 0x06066C14) extern u8 s2s_btl215_06066C14[];
LIBSYM(X1BTL215, 0x06066C40) extern u8 s2s_btl215_06066C40[];
LIBSYM(X1BTL215, 0x06066C44) extern u8 s2s_btl215_06066C44[];
LIB(X1BTL215, 0x060603EC) gh_undefined4 s2_btl215_060603EC(void)
{
  short sVar1;
  int iVar2;
  gh_undefined4 uVar3;
  gh_undefined4 uVar4;
  gh_undefined4 uVar5;
  gh_undefined4 uVar6;
  gh_undefined4 uVar7;
  gh_undefined4 uVar8;
  
  ((s32 (*)())((u32)&s2_btl215_060602AC))();
  s1st_task_add(((u32)((u32)&s2s_btl215_0606119C)),0x100);
  s1st_task_add(((u32)((u32)&s2s_btl215_06063848)),0x100);
  sVar1 = *(short *)((*(volatile u32 *)0x0602A054) + 0x12);
  if (sVar1 == 6) {
    iVar2 = ((s32 (*)())((u32)&s2s_btl215_06061424))(0x36);
    *(gh_undefined1 *)(iVar2 + 0x5c) = 0;
    uVar8 = 3;
    uVar7 = 3;
    uVar6 = 0x2f;
    uVar5 = 0xc;
    uVar4 = 0x1a;
    uVar3 = 0x18;
  }
  else {
    if (sVar1 == 5) {
      ((s32 (*)())((u32)&s2s_btl215_06062618))(0x2a,0,0,0,0x15,0x40);
      ((s32 (*)())((u32)&s2s_btl215_06062950))(0x2a,0,0,0,0x15,0x40);
      goto LAB_06060508;
    }
    if (sVar1 == 4) {
      ((s32 (*)())((u32)&s2s_btl215_06062618))(0x15,0x27,0,0x17,0x15,0xe);
      ((s32 (*)())((u32)&s2s_btl215_06062618))(0x15,0x35,0,0x23,0x15,8);
      ((s32 (*)())((u32)&s2s_btl215_06062618))(0x15,0x3d,0,0x2a,0x15,3);
      goto LAB_06060508;
    }
    if (sVar1 == 3) {
      ((s32 (*)())((u32)&s2s_btl215_06062618))(0x15,0x27,0,0x17,0x15,0xe);
      ((s32 (*)())((u32)&s2s_btl215_06062618))(0x15,0x35,0,0x23,0x15,8);
      goto LAB_06060508;
    }
    if (sVar1 != 2) goto LAB_06060508;
    uVar8 = 0xe;
    uVar3 = 0x15;
    uVar7 = 0x15;
    uVar6 = 0x17;
    uVar5 = 0;
    uVar4 = 0x27;
  }
  ((s32 (*)())((u32)&s2s_btl215_06062618))(uVar3,uVar4,uVar5,uVar6,uVar7,uVar8);
LAB_06060508:
  ((s32 (*)())0x06043E08)(1,0,-1000,0x300,3000);
  ((s32 (*)())((u32)&s2s_btl215_0606125C))(1,0,0xfffffc18,0x300,3000);
  iVar2 = x002_flag_test(0x891);
  if (iVar2 != 0) {
    ((s32 (*)())((u32)&s2s_btl215_06062618))(0x2a,0,0,0,0x15,0x40);
    ((s32 (*)())((u32)&s2s_btl215_06062CB4))(0x2a,0,0,0,0x15,0x40);
    ((s32 (*)())((u32)&s2s_btl215_06062950))(0x2a,0,0,0,0x15,0x40);
  }
  (*(volatile u32 *)((u32)((u32)&s2s_btl215_06066C14))) = 0x11eb;
  (*(volatile u32 *)((u32)((u32)&s2s_btl215_06066C44))) = 0x11eb;
  (*(volatile u32 *)((u32)((u32)&s2s_btl215_06066C40))) = 0x11eb;
  s2_btl215_060606D8();
  s1st_task_add(((u32)(&s2_btl215_06060758)),0);
  return 0;
}

/* X1BTL215 0x060606D8: LIB, 2 files */
LIBSYM(X1BTL215, 0x060613E8) extern u8 s2s_btl215_060613E8[];
LIBSYM(X1BTL215, 0x06066C20) extern u8 s2s_btl215_06066C20[];
LIBSYM(X1BTL215, 0x06066C4C) extern u8 s2s_btl215_06066C4C[];
LIB(X1BTL215, 0x060606D8) void s2_btl215_060606D8(void)
{
  int iVar1;
  gh_word *pwVar2;
  
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile s32 *)((u32)((u32)&s2s_btl215_06066C4C))) = s1st_vdp1_slot_alloc(iVar1,8,8,2,0x60b0000,0);
  ((s32 (*)())((u32)&s2s_btl215_060613E8))(1,0,4,4);
  iVar1 = (*(volatile s32 *)((u32)((u32)&s2s_btl215_06066C4C)));
  if ((*(volatile s32 *)((u32)((u32)&s2s_btl215_06066C4C))) < 0) {
    iVar1 = (*(volatile s32 *)((u32)((u32)&s2s_btl215_06066C4C))) + 7;
  }
  ((s32 (*)())((u32)&s2s_btl215_060613E8))(1,0,6,(u16)(iVar1 >> 3 & 0xffff));
  iVar1 = 0;
  pwVar2 = (gh_word *)((u32)((u32)&s2s_btl215_06066C20));
  do {
    *pwVar2 = 0x4d80;
    iVar1 = iVar1 + 1;
    pwVar2 = pwVar2 + 1;
  } while (iVar1 < 4);
  return;
}

/* X1BTL215 0x06060758: LIB, 2 files */
LIBSYM(X1BTL215, 0x06066C20) extern u8 s2s_btl215_06066C20[];
LIBSYM(X1BTL215, 0x06066C4C) extern u8 s2s_btl215_06066C4C[];
LIB(X1BTL215, 0x06060758) void s2_btl215_06060758(void)
{
  gh_undefined4 pipe_r0;
  
  pipe_r0 = ((s32 (*)())s1st_dma_copy)((*(volatile u32 *)((u32)((u32)&s2s_btl215_06066C4C))),((u32)((u32)&s2s_btl215_06066C20)),0x20);
  return;
}

/* X1BTL215 0x06062248: LIB, 2 files */
LIBSYM(X1BTL215, 0x060621E0) extern u8 s2s_btl215_060621E0[];
LIB(X1BTL215, 0x06062248) void s2_btl215_06062248(void)
{
  u32 pipe_frame[30];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  gh_dword a1;
  short *psVar3;
  gh_dword a0;
  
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
  ((s32 (*)())0x06015676)();
  iVar1 = 0;
  s1st_slLookAt(0x6023ae0,0x6023ad0,(int)(*(volatile s16 *)0x06023A1C));
  ((s32 (*)())FN1ST(0x0600A274))((int)((gh_undefined1 *)((u8 *)pipe_frame + 0x2C)));
  a0 = X006_WIN_MODELS;
  psVar3 = (short *)X006_WIN_PLACES;
  do {
    if ((-1 < *psVar3) && (iVar2 = (int)psVar3[1] << 0x10, psVar3[1] < 0x301)) {
      (*(int *)((u8 *)pipe_frame + 0x24)) = (int)psVar3[2] << 0x10;
      ((int *)((u8 *)pipe_frame + 0x0))[2] = (int)psVar3[3] << 0x10;
      ((int *)((u8 *)pipe_frame + 0x0))[1] = 0;
      a1 = 0xb40000;
      if (0xb4 < psVar3[4]) {
        a1 = (int)psVar3[4] << 0x10;
      }
      ((int *)((u8 *)pipe_frame + 0x0))[0] = iVar2;
      (*(int *)((u8 *)pipe_frame + 0x20)) = iVar2;
      (*(int *)((u8 *)pipe_frame + 0x28)) = ((int *)((u8 *)pipe_frame + 0x0))[2];
      ((s32 (*)())FN1ST(0x0600CC60))((int)((gh_undefined1 *)((u8 *)pipe_frame + 0x2C)));
      iVar2 = ((s32 (*)())FN1ST(0x0600C91C))((int)&(*(int *)((u8 *)pipe_frame + 0x20)),a1);
      if (-1 < iVar2) {
        ((s32 (*)())((u32)&s2s_btl215_060621E0))(((int *)((u8 *)pipe_frame + 0x0)),((gh_dword *)((u8 *)pipe_frame + 0xC)),&(*(gh_undefined2 *)((u8 *)pipe_frame + 0x18)));
        s1st_slPutPolygon(a0);
      }
    }
    a0 = a0 + 0x14;
    iVar1 = iVar1 + 1;
    psVar3 = psVar3 + 5;
  } while (iVar1 < X006_N);
  ((s32 (*)())0x06015650)();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTL220 ---- */
extern void s2_btl220_0606158C(void);
/* X1BTL220 0x0606158C: LIB, 2 files */
LIBSYM(X1BTL220, 0x06061440) extern u8 s2s_btl220_06061440[];
LIBSYM(X1BTL220, 0x060614F8) extern u8 s2s_btl220_060614F8[];
LIBSYM(X1BTL220, 0x06063BF0) extern u8 s2s_btl220_06063BF0[];
LIBSYM(X1BTL220, 0x06063C18) extern u8 s2s_btl220_06063C18[];
LIBSYM(X1BTL220, 0x06064BAC) extern u8 s2s_btl220_06064BAC[];
LIB(X1BTL220, 0x0606158C) void s2_btl220_0606158C(void)
{
  int iVar1;
  int iVar2;
  
  ((s32 (*)())FN1ST(0x06015174))(0x11,((u32)((u32)&s2s_btl220_06063BF0)),((u32)((u32)&s2s_btl220_060614F8)),3);
  (*(volatile u32 *)((u32)((u32)&s2s_btl220_06063C18 + 0x30))) = ((s32 (*)())FN1ST(0x06013BEC))(0xf4);
  ((s32 (*)())FN1ST(0x060152A0))(0x22,((u32)((u32)&s2s_btl220_06063C18)),0);
  (*(volatile u32 *)((u32)((u32)&s2s_btl220_06064BAC + 0x4))) = (*(volatile u32 *)((u32)((u32)&s2s_btl220_06063C18 + 0x30)));
  (*(volatile u32 *)((u32)((u32)&s2s_btl220_06064BAC))) = ((s32 (*)())FN1ST(0x06013BEC))(0xf1);
  (*(volatile u32 *)((u32)((u32)&s2s_btl220_06064BAC + 0x8))) = ((s32 (*)())FN1ST(0x06013BEC))(4);
  (*(volatile u32 *)((u32)((u32)&s2s_btl220_06064BAC + 0xC))) = 0x100;
  (*(volatile u32 *)((u32)((u32)&s2s_btl220_06064BAC + 0x10))) = 3;
  (*(volatile u32 *)((u32)((u32)&s2s_btl220_06064BAC + 0x14))) = 0;
  (*(volatile u32 *)((u32)((u32)&s2s_btl220_06064BAC + 0x1C))) = (*(volatile u32 *)((u32)((u32)&s2s_btl220_06063C18 + 0x30)));
  (*(volatile u32 *)((u32)((u32)&s2s_btl220_06064BAC + 0x18))) = ((s32 (*)())FN1ST(0x06013BEC))(0xf2);
  (*(volatile u32 *)((u32)((u32)&s2s_btl220_06064BAC + 0x20))) = ((s32 (*)())FN1ST(0x06013BEC))(0xf);
  (*(volatile u32 *)((u32)((u32)&s2s_btl220_06064BAC + 0x20))) = (*(volatile u32 *)((u32)((u32)&s2s_btl220_06064BAC + 0x20))) + 0x600;
  (*(volatile u32 *)((u32)((u32)&s2s_btl220_06064BAC + 0x24))) = 0x100;
  (*(volatile u32 *)((u32)((u32)&s2s_btl220_06064BAC + 0x28))) = 3;
  (*(volatile u32 *)((u32)((u32)&s2s_btl220_06064BAC + 0x2C))) = 0;
  (*(volatile u32 *)((u32)((u32)&s2s_btl220_06064BAC + 0x34))) = (*(volatile u32 *)((u32)((u32)&s2s_btl220_06063C18 + 0x30)));
  (*(volatile u32 *)((u32)((u32)&s2s_btl220_06064BAC + 0x30))) = ((s32 (*)())FN1ST(0x06013BEC))(0xf3);
  (*(volatile u32 *)((u32)((u32)&s2s_btl220_06064BAC + 0x38))) = ((s32 (*)())FN1ST(0x06013BEC))(0x83);
  (*(volatile u32 *)((u32)((u32)&s2s_btl220_06064BAC + 0x3C))) = 0x100;
  (*(volatile u32 *)((u32)((u32)&s2s_btl220_06064BAC + 0x40))) = 3;
  (*(volatile u32 *)((u32)((u32)&s2s_btl220_06064BAC + 0x44))) = 0;
  iVar2 = 0;
  iVar1 = 0;
  do {
    ((s32 (*)())FN1ST(0x060152A0))(0x33,iVar1 + ((u32)((u32)&s2s_btl220_06064BAC)),0);
    iVar2 = iVar2 + 1;
    iVar1 = iVar1 + 0x18;
  } while (iVar2 < 3);
  ((s32 (*)())((u32)&s2s_btl220_06061440))();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTL213 ---- */
extern gh_undefined4 s2_btl213_0605E78C(void);
/* X1BTL213 0x0605E78C: LIB, 2 files */
LIBSYM(X1BTL213, 0x0605F184) extern u8 s2s_btl213_0605F184[];
LIBSYM(X1BTL213, 0x0605F204) extern u8 s2s_btl213_0605F204[];
LIBSYM(X1BTL213, 0x0605F74C) extern u8 s2s_btl213_0605F74C[];
LIBSYM(X1BTL213, 0x0605F848) extern u8 s2s_btl213_0605F848[];
LIBSYM(X1BTL213, 0x0605FC4C) extern u8 s2s_btl213_0605FC4C[];
LIBSYM(X1BTL213, 0x06060DAC) extern u8 s2s_btl213_06060DAC[];
LIBSYM(X1BTL213, 0x06060DE0) extern u8 s2s_btl213_06060DE0[];
LIBSYM(X1BTL213, 0x060630F0) extern u8 s2s_btl213_060630F0[];
LIBSYM(X1BTL213, 0x060630F4) extern u8 s2s_btl213_060630F4[];
LIBSYM(X1BTL213, 0x060630F8) extern u8 s2s_btl213_060630F8[];
LIB(X1BTL213, 0x0605E78C) gh_undefined4 s2_btl213_0605E78C(void)
{
  gh_undefined4 uVar1;
  
  (*(char *volatile *)((u32)((u32)&s2s_btl213_060630F8))) = (char *)*(*(u32 *volatile *)0x00290000);
  if ((((int)*(*(char *volatile *)((u32)((u32)&s2s_btl213_060630F8))) & 2U) == 0) || (((int)*(*(char *volatile *)((u32)((u32)&s2s_btl213_060630F8))) & 0x80U) != 0)) {
    (*(volatile u32 *)((u32)((u32)&s2s_btl213_060630F4))) = 0x29210c;
    (*(volatile u16 *)((u32)((u32)&s2s_btl213_060630F0))) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)((u32)((u32)&s2s_btl213_060630F4))) = 0x60a000c;
    (*(volatile u16 *)((u32)((u32)&s2s_btl213_060630F0))) = (*(volatile s16 *)0x060A0008);
  }
  ((s32 (*)())((u32)&s2s_btl213_0605F184))();
  ((s32 (*)())((u32)&s2s_btl213_0605F204))(((u32)((u32)&s2s_btl213_06060DAC)));
  ((s32 (*)())((u32)&s2s_btl213_0605F74C))(0x66,0x200000);
  ((s32 (*)())0x06043D24)(((u32)((u32)&s2s_btl213_06060DE0)));
  ((s32 (*)())((u32)&s2s_btl213_0605F848))();
  uVar1 = ((s32 (*)())((u32)&s2s_btl213_0605FC4C))();
  return uVar1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTL221 ---- */
extern void s2_btl221_06061564(short param_1);
extern int s2_btl221_060615E4(void);
/* X1BTL221 0x06061564: LIB, 2 files */
LIB(X1BTL221, 0x06061564) void s2_btl221_06061564(short param_1)
{
  u32 pipe_frame[42];   /* the stack locals at Ghidra's offsets */
  gh_bool bVar1;
  short sVar2;
  int iVar3;
  int iVar4;
  int a0;
  
  a0 = (int)param_1;
  sVar2 = bank_s2_force_list(1,((short *)((u8 *)pipe_frame + 0x2)) + 1);
  iVar4 = (int)sVar2;
  bVar1 = 0;
  iVar3 = 0;
  if (0 < iVar4) {
    do {
      if (((short *)((u8 *)pipe_frame + 0x2))[iVar3 + 1] == a0) {
        bVar1 = 1;
      }
      iVar3 = (int)(short)((short)iVar3 + 1);
    } while (iVar3 < iVar4);
  }
  if (!bVar1) {
    x002_force_bench((int)((short *)((u8 *)pipe_frame + 0x2))[iVar4]);
    x002_force_unbench((s16)(a0));
  }
  iVar3 = x002_get_unit_record((s16)(a0));
  *(gh_undefined2 *)(iVar3 + 0x82) = *(gh_undefined2 *)(iVar3 + 0x10);
  return;
}

/* X1BTL221 0x060615E4: LIB, 2 files */
LIB(X1BTL221, 0x060615E4) int s2_btl221_060615E4(void)
{
  int iVar1;
  
  iVar1 = x002_force_party_resize(0xc);
  return iVar1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTL217 ---- */
extern void s2_btl217_0605F18C(void);
/* X1BTL217 0x0605F18C: LIB, 4 files */
LIBSYM(X1BTL217, 0x0605FB5C) extern u8 s2s_btl217_0605FB5C[];
LIBSYM(X1BTL217, 0x0605FBDC) extern u8 s2s_btl217_0605FBDC[];
LIBSYM(X1BTL217, 0x06062660) extern u8 s2s_btl217_06062660[];
LIBSYM(X1BTL217, 0x06062778) extern u8 s2s_btl217_06062778[];
LIBSYM(X1BTL217, 0x06064EB0) extern u8 s2s_btl217_06064EB0[];
LIBSYM(X1BTL217, 0x06064EB4) extern u8 s2s_btl217_06064EB4[];
LIBSYM(X1BTL217, 0x06065550) extern u8 s2s_btl217_06065550[];
LIB(X1BTL217, 0x0605F18C) void s2_btl217_0605F18C(void)
{
  gh_undefined4 uVar1;
  gh_dword dVar2;
  
  (*(char *volatile *)((u32)((u32)&s2s_btl217_06065550))) = (char *)*(*(u32 *volatile *)0x00290000);
  if ((((int)*(*(char *volatile *)((u32)((u32)&s2s_btl217_06065550))) & 2U) == 0) || (((int)*(*(char *volatile *)((u32)((u32)&s2s_btl217_06065550))) & 0x80U) != 0)) {
    (*(volatile u32 *)((u32)((u32)&s2s_btl217_06064EB4))) = 0x29210c;
    (*(volatile u16 *)((u32)((u32)&s2s_btl217_06064EB0))) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)((u32)((u32)&s2s_btl217_06064EB4))) = 0x60a000c;
    (*(volatile u16 *)((u32)((u32)&s2s_btl217_06064EB0))) = (*(volatile s16 *)0x060A0008);
  }
  ((s32 (*)())((u32)&s2s_btl217_0605FB5C))();
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x04') {
    dVar2 = ((u32)((u32)&s2s_btl217_06062778));
  }
  else {
    dVar2 = ((u32)((u32)&s2s_btl217_06062660));
  }
  uVar1 = ((s32 (*)())((u32)&s2s_btl217_0605FBDC))(dVar2);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTL222 ---- */
extern void s2_btl222_06060F38(void);
extern gh_uint s2_btl222_0606125C(int *param_1,gh_uint param_2);
extern void s2_btl222_060613FC(gh_undefined4 param_1,gh_uint param_2);
extern void s2_btl222_060615A4(void);
extern void s2_btl222_06061694(void);
extern void s2_btl222_06061828(int *param_1,int param_2);
extern void s2_btl222_06061A1C(gh_undefined4 param_1,int param_2);
/* X1BTL222 0x06060F38: LIB, 4 files */
LIBSYM(X1BTL222, 0x06064BDC) extern u8 s2s_btl222_06064BDC[];
LIB(X1BTL222, 0x06060F38) void s2_btl222_06060F38(void)
{
  gh_bool bVar1;
  gh_uint uVar2;
  gh_uint uVar3;
  gh_uint uVar4;
  int iVar5;
  gh_ushort uVar7;
  gh_uint uVar6;
  int iVar8;
  
  iVar8 = 0;
  do {
    uVar4 = 0;
    do {
      if (iVar8 == 0) {
        uVar3 = uVar4;
        if ((int)uVar4 < 0) {
          uVar3 = uVar4 + 3;
        }
        uVar3 = ((int)uVar3 >> 2) + 7;
        if (0x1f < (int)uVar3) {
          uVar3 = 0x1f;
        }
        uVar2 = uVar4 & 1;
        if (uVar2 == 0) {
          uVar3 = uVar3 - 2;
        }
        uVar6 = uVar4;
        if ((int)uVar4 < 0) {
          uVar6 = uVar4 + 3;
        }
        iVar5 = ((int)uVar6 >> 2) + 3;
        if (0x1f < iVar5) {
          iVar5 = 0x1f;
        }
        uVar7 = (gh_ushort)iVar5;
        if (uVar2 == 0) {
          uVar7 = uVar7 - 2;
        }
        uVar6 = uVar4;
        if ((int)uVar4 < 0) {
          uVar6 = uVar4 + 3;
        }
        uVar6 = ((int)uVar6 >> 2) + 6;
        if (0x1f < (int)uVar6) {
          uVar6 = 0x1f;
        }
        if (uVar2 == 0) {
          uVar6 = uVar6 - 2;
        }
        uVar7 = (gh_ushort)((uVar3 & 0x1f) << 10) | (gh_ushort)((uVar6 & 0x1f) << 5) | uVar7 & 0x1f |
                0x8000;
      }
      else {
        uVar3 = uVar4;
        if ((int)uVar4 < 0) {
          uVar3 = 0;
        }
        uVar2 = (int)(((uVar3 & 0x80000000) != 0) + uVar3) >> 1;
        if (0x1f < (int)uVar2) {
          uVar2 = 0x1f;
        }
        uVar6 = uVar2;
        if ((uVar3 & 1) == 0) {
          uVar6 = uVar2 - 8;
          uVar2 = uVar2 - 6;
        }
        if (((((int)uVar3 < 0x46) || (((int)uVar3 < 0x50 && ((uVar3 & 3) != 0)))) ||
            (((int)uVar3 < 100 && ((uVar3 & 1) != 0)))) ||
           (bVar1 = -1 < (int)uVar6, (uVar3 & 3) == 0)) {
          uVar2 = 0;
          uVar6 = 0;
          bVar1 = 1;
        }
        if (!bVar1) {
          uVar6 = 0;
        }
        if ((int)uVar2 < 0) {
          uVar2 = 0;
        }
        uVar3 = (uVar2 & 0x1f) << 10 | (uVar2 & 0x1f) << 5 | uVar6 & 0x1f | 0x8000;
        uVar7 = (gh_ushort)uVar3;
        if (uVar3 == 0x8000) {
          uVar7 = 0;
        }
      }
      *(gh_ushort *)(iVar8 * 0x100 + ((u32)((u32)&s2s_btl222_06064BDC)) + uVar4 * 2) = uVar7;
      uVar4 = uVar4 + 1;
    } while ((int)uVar4 < 0x80);
    iVar8 = iVar8 + 1;
  } while (iVar8 < 2);
  return;
}

/* X1BTL222 0x0606125C: LIB, 4 files */
LIB(X1BTL222, 0x0606125C) gh_uint s2_btl222_0606125C(int *param_1,gh_uint param_2)
{
  gh_uint uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  gh_uint uVar5;
  int a1;
  int iVar6;
  
  a1 = param_1[8];
  uVar1 = param_1[9];
  if (param_2 == 0) {
    iVar4 = 0;
    if (0 < (int)(a1 * uVar1)) {
      do {
        iVar3 = iVar4 * 4;
        iVar4 = iVar4 + 1;
        *(gh_undefined2 *)(*param_1 + iVar3) = 0;
        *(gh_undefined2 *)(iVar3 + *param_1 + 2) = 0;
      } while (iVar4 < (int)(a1 * uVar1));
    }
    uVar5 = uVar1;
    if (0 < (int)(a1 * uVar1)) {
      iVar4 = 0;
      do {
        iVar3 = iVar4 * 4;
        *(gh_word *)(iVar3 + param_1[5]) = 0xfa;
        *(gh_word *)(param_1[5] + iVar3 + 2) = 0x300;
        if (iVar4 < a1 * 2) {
          *(gh_undefined2 *)(param_1[5] + iVar3 + 2) = 0x28;
          *(gh_undefined2 *)(iVar3 + param_1[5]) = 0x28;
        }
        if ((int)(a1 * (uVar1 - 1)) <= iVar4) {
          *(gh_undefined2 *)(param_1[5] + iVar3 + 2) = 10;
          *(gh_word *)(iVar3 + param_1[5]) = 0xfe;
        }
        iVar4 = iVar4 + 1;
      } while (iVar4 < (int)(a1 * uVar1));
    }
  }
  else {
    iVar4 = 0;
    do {
      iVar3 = s1st_rand16();
      iVar2 = s1st___sdivsi3(iVar3,a1);
      iVar6 = a1 * (uVar1 - 1);
      uVar5 = (iVar3 - iVar2 * a1) + iVar6;
      iVar3 = s1st_rand16();
      *(gh_ushort *)(uVar5 * 4 + *param_1 + 2) = ((gh_ushort)iVar3 & 0x1f) * 0x80 - 0x7c0;
      iVar3 = s1st_rand16();
      *(gh_ushort *)((uVar5 ^ 1) * 4 + *param_1 + 2) = ((gh_ushort)iVar3 & 0x1f) * 0x80 - 0x7c0;
      uVar5 = param_2;
      if ((param_2 & 1) != 0) {
        iVar3 = s1st___sdivsi3(param_2,a1);
        uVar5 = (param_2 - iVar3 * a1) + iVar6;
        iVar3 = s1st_rand16();
        *(gh_ushort *)(*param_1 + uVar5 * 4) = ((gh_ushort)iVar3 & 0xf) * 0x40 + 0x1080;
        iVar3 = s1st_rand16();
        uVar5 = (uVar5 ^ 1) * 4;
        *(gh_ushort *)(*param_1 + uVar5) = ((gh_ushort)iVar3 & 0xf) * 0x40 + 0x1080;
      }
      iVar4 = iVar4 + 1;
    } while (iVar4 < 1);
  }
  return uVar5;
}

/* X1BTL222 0x060613FC: LIB, 2 files */
LIBSYM(X1BTL222, 0x0606463C) extern u8 s2s_btl222_0606463C[];
LIBSYM(X1BTL222, 0x060646A0) extern u8 s2s_btl222_060646A0[];
LIBSYM(X1BTL222, 0x06064DDC) extern u8 s2s_btl222_06064DDC[];
LIBSYM(X1BTL222, 0x06065C1C) extern u8 s2s_btl222_06065C1C[];
LIB(X1BTL222, 0x060613FC) void s2_btl222_060613FC(gh_undefined4 param_1,gh_uint param_2)
{
  int iVar1;
  
  param_2 = param_2 + ((param_2 & 0x80000000) != 0);
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_06065C1C + 0x24))) =
       ((int)param_2 >> 1) +
       (((int)param_2 >> 1) / 0x18 + ((int)param_2 >> 0x1f) + (gh_uint)((param_2 & 0x80000000) != 0)) *
       -0x18;
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_06065C1C))) = (*(volatile u32 *)((u32)((u32)&s2s_btl222_0606463C)));
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_06065C1C + 0xC))) = (0x18 - (*(volatile u32 *)((u32)((u32)&s2s_btl222_06065C1C + 0x24)))) * 0x10;
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_06065C1C + 0x4))) = (*(volatile u32 *)((u32)((u32)&s2s_btl222_06065C1C + 0x24))) * 0x20 + (*(volatile u32 *)((u32)((u32)&s2s_btl222_06064DDC)));
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_06065C1C + 0x10))) = 0;
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_06065C1C + 0x18))) = (*(volatile u32 *)((u32)((u32)&s2s_btl222_0606463C))) + (0x17 - (*(volatile u32 *)((u32)((u32)&s2s_btl222_06065C1C + 0x24)))) * 0x20;
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_06065C1C + 0x1C))) = (*(volatile u32 *)((u32)((u32)&s2s_btl222_06064DDC)));
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_06065C1C + 0x20))) = (*(volatile u32 *)((u32)((u32)&s2s_btl222_06064DDC)));
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_06065C1C + 0x24))) = (*(volatile u32 *)((u32)((u32)&s2s_btl222_06065C1C + 0x24))) * 0x10;
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_06065C1C + 0x28))) = 0;
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_06065C1C + 0x2C))) = 0;
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_06065C1C + 0x8))) = (*(volatile u32 *)((u32)((u32)&s2s_btl222_06065C1C + 0x4)));
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_06065C1C + 0x30))) = ((s32 (*)())FN1ST(0x06013BEC))(0x95);
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_06065C1C + 0x34))) = (*(volatile u32 *)((u32)((u32)&s2s_btl222_06064DDC)));
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_06065C1C + 0x38))) = ((s32 (*)())FN1ST(0x06013BEC))(0x87);
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_06065C1C + 0x3C))) = 0x180;
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_06065C1C + 0x40))) = 1;
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_06065C1C + 0x44))) = 0;
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_06065C1C + 0x4C))) = (*(volatile u32 *)((u32)((u32)&s2s_btl222_060646A0)));
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_06065C1C + 0x48))) = ((s32 (*)())FN1ST(0x06013BEC))(0x97);
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_06065C1C + 0x50))) = ((s32 (*)())FN1ST(0x06013BEC))(0x8a);
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_06065C1C + 0x54))) = 0x200;
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_06065C1C + 0x58))) = 2;
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_06065C1C + 0x5C))) = 1;
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_06065C1C + 0x64))) = (*(volatile u32 *)((u32)((u32)&s2s_btl222_060646A0)));
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_06065C1C + 0x60))) = ((s32 (*)())FN1ST(0x06013BEC))(0x96);
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_06065C1C + 0x68))) = ((s32 (*)())FN1ST(0x06013BEC))(0x89);
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_06065C1C + 0x6C))) = 0x100;
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_06065C1C + 0x70))) = 2;
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_06065C1C + 0x74))) = 1;
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_06065C1C + 0x7C))) = (*(volatile u32 *)((u32)((u32)&s2s_btl222_060646A0)));
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_06065C1C + 0x78))) = ((s32 (*)())FN1ST(0x06013BEC))(0x96);
  iVar1 = ((s32 (*)())FN1ST(0x06013BEC))(0x88);
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_06065C1C + 0x80))) = iVar1 + 0x200;
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_06065C1C + 0x84))) = 0x100;
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_06065C1C + 0x88))) = 2;
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_06065C1C + 0x8C))) = 1;
  return;
}

/* X1BTL222 0x060615A4: LIB, 2 files */
LIBSYM(X1BTL222, 0x06061130) extern u8 s2s_btl222_06061130[];
LIBSYM(X1BTL222, 0x060645E4) extern u8 s2s_btl222_060645E4[];
LIBSYM(X1BTL222, 0x0606460C) extern u8 s2s_btl222_0606460C[];
LIBSYM(X1BTL222, 0x06064648) extern u8 s2s_btl222_06064648[];
LIBSYM(X1BTL222, 0x06064670) extern u8 s2s_btl222_06064670[];
LIBSYM(X1BTL222, 0x06064DDC) extern u8 s2s_btl222_06064DDC[];
LIBSYM(X1BTL222, 0x06065C1C) extern u8 s2s_btl222_06065C1C[];
LIB(X1BTL222, 0x060615A4) void s2_btl222_060615A4(void)
{
  int iVar1;
  gh_dword a2;
  gh_dword a1;
  gh_uint uVar2;
  
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_0606460C + 0x30))) = s1st_vdp1_slot_alloc(iVar1,0x10,0x18,1,0,0x10);
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_06064DDC))) = s1st_vdp1_slot_alloc(iVar1,0x10,0x18,1,0,0x10);
  ((s32 (*)())FN1ST(0x06015174))(0x11,((u32)((u32)&s2s_btl222_060645E4)),((u32)((u32)&s2s_btl222_06061130)),1);
  ((s32 (*)())FN1ST(0x060152A0))(0x22,((u32)((u32)&s2s_btl222_0606460C)),0);
  uVar2 = 0;
  a1 = ((u32)((u32)&s2s_btl222_06065C1C));
  do {
    a2 = 0;
    if (uVar2 == 0) {
      a2 = ((u32)(&s2_btl222_060613FC));
    }
    ((s32 (*)())FN1ST(0x060152A0))(0x33,a1,a2);
    uVar2 = uVar2 + 1;
    a1 = a1 + 0x18;
  } while (uVar2 < 6);
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_06064670 + 0x30))) = s1st_vdp1_slot_alloc(iVar1,0x20,0x10,1,0,0x10);
  ((s32 (*)())FN1ST(0x060152A0))(0x11,((u32)((u32)&s2s_btl222_06064648)),((u32)((u32)&s2s_btl222_06061130)));
  ((s32 (*)())FN1ST(0x060152A0))(0x22,((u32)((u32)&s2s_btl222_06064670)),0);
  s2_btl222_06060F38();
  return;
}

/* X1BTL222 0x06061694: LIB, 2 files */
LIBSYM(X1BTL222, 0x06065D3C) extern u8 s2s_btl222_06065D3C[];
LIB(X1BTL222, 0x06061694) void s2_btl222_06061694(void)
{
  gh_uint uVar1;
  int iVar2;
  gh_ushort uVar3;
  int iVar4;
  int iVar5;
  gh_uint uVar6;
  gh_uint uVar7;
  
  iVar5 = 0;
  do {
    uVar7 = 0;
    do {
      if (iVar5 == 0) {
        uVar1 = uVar7;
        if ((int)uVar7 < 0) {
          uVar1 = uVar7 + 3;
        }
        uVar6 = ((int)uVar1 >> 2) + 5;
        if (0x1f < (int)uVar6) {
          uVar6 = 0x1f;
        }
        uVar1 = uVar7;
        if ((int)uVar7 < 0) {
          uVar1 = uVar7 + 3;
        }
        iVar4 = ((int)uVar1 >> 2) + 9;
        if (0x1f < iVar4) {
          iVar4 = 0x1f;
        }
        uVar3 = (gh_ushort)iVar4;
        uVar1 = uVar7;
        if ((int)uVar7 < 0) {
          uVar1 = uVar7 + 3;
        }
        iVar4 = (int)uVar1 >> 2;
        iVar2 = (uVar7 & 1) + 8;
LAB_060617b8:
        uVar1 = iVar4 + iVar2;
        if (0x1f < (int)uVar1) {
          uVar1 = 0x1f;
        }
        uVar3 = (gh_ushort)((uVar6 & 0x1f) << 10) | (gh_ushort)((uVar1 & 0x1f) << 5) | uVar3 & 0x1f |
                0x8000;
      }
      else if (iVar5 == 1) {
        uVar1 = uVar7 - 0x40;
        uVar3 = 0;
        if ((-1 < (int)uVar1) && ((uVar1 & 8) != 0)) {
          iVar4 = (int)(uVar1 + ((uVar1 & 0x80000000) != 0)) >> 1;
          uVar6 = iVar4 + 0x15;
          if (0x1f < (int)uVar6) {
            uVar6 = 0x1f;
          }
          iVar2 = iVar4 + 0x10;
          if (0x1f < iVar2) {
            iVar2 = 0x1f;
          }
          uVar3 = (gh_ushort)iVar2;
          iVar2 = (uVar1 & 1) + 0x13;
          goto LAB_060617b8;
        }
      }
      else {
        uVar3 = 0xffff;
        if ((uVar7 + 10 & 0x20) == 0) {
          uVar3 = 0;
        }
      }
      *(gh_ushort *)(iVar5 * 0x100 + ((u32)((u32)&s2s_btl222_06065D3C)) + uVar7 * 2) = uVar3;
      uVar7 = uVar7 + 1;
    } while ((int)uVar7 < 0x80);
    iVar5 = iVar5 + 1;
    if (2 < iVar5) {
      return;
    }
  } while( 1 );
}

/* X1BTL222 0x06061828: LIB, 2 files */
LIBSYM(X1BTL222, 0x06064738) extern u8 s2s_btl222_06064738[];
LIB(X1BTL222, 0x06061828) void s2_btl222_06061828(int *param_1,int param_2)
{
  /* the job record's buffer pointers at +0 and +0x14 are words (6 Nov 2026: read as bytes, the third job's
     fill wrote 2 KB from address 6 instead of its table; found by S2 fixer 14) */
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int a1;
  
  iVar4 = param_1[8];
  iVar6 = param_1[9];
  if (param_2 == 0) {
    for (iVar5 = 0; iVar5 < iVar4 * iVar6; iVar5 = iVar5 + 1) {
      iVar1 = s1st_rand16();
      *(gh_ushort *)(*param_1 + iVar5 * 4) = ((gh_ushort)iVar1 & 0x3ff) - 2000;
      *(gh_undefined2 *)(*param_1 + iVar5 * 4 + 2) = 0;
    }
    if (param_1 == (int *)((u32)((u32)&s2s_btl222_06064738))) {
      iVar5 = 0;
      if (0 < iVar4 * iVar6) {
        do {
          iVar1 = iVar5 * 4;
          *(gh_word *)(iVar1 + (*(volatile u32 *)((u32)((u32)&s2s_btl222_06064738 + 0x14)))) = 0xff;
          *(gh_word *)((*(volatile u32 *)((u32)((u32)&s2s_btl222_06064738 + 0x14))) + iVar1 + 2) = 0x200;
          if (iVar5 < iVar4) {
            *(gh_word *)(iVar1 + (*(volatile u32 *)((u32)((u32)&s2s_btl222_06064738 + 0x14)))) = 0xfa;
            *(gh_undefined2 *)((*(volatile u32 *)((u32)((u32)&s2s_btl222_06064738 + 0x14))) + iVar1 + 2) = 0x10;
          }
          if (iVar4 * (iVar6 + -1) < iVar5) {
            *(gh_word *)(iVar1 + (*(volatile u32 *)((u32)((u32)&s2s_btl222_06064738 + 0x14)))) = 200;
          }
          iVar5 = iVar5 + 1;
        } while (iVar5 < iVar4 * iVar6);
      }
    }
    else {
      iVar5 = 0;
      if (0 < iVar4 * iVar6) {
        do {
          iVar1 = iVar5 * 4;
          *(gh_word *)(iVar1 + param_1[5]) = 0xff;
          *(gh_word *)(param_1[5] + iVar1 + 2) = 0xb4;
          if ((iVar5 < iVar4) || (iVar4 * (iVar6 + -1) <= iVar5)) {
            *(gh_word *)(param_1[5] + iVar1 + 2) = 0xb4;
            *(gh_word *)(iVar1 + param_1[5]) = 0xf0;
          }
          iVar5 = iVar5 + 1;
        } while (iVar5 < iVar4 * iVar6);
      }
      *(gh_undefined2 *)param_1[5] = 0;
      *(gh_undefined2 *)(param_1[5] + 2) = 0x10;
      iVar4 = iVar4 * iVar6 * 4;
      *(gh_undefined2 *)(param_1[5] + iVar4 + -4) = 0;
      *(gh_undefined2 *)(iVar4 + param_1[5] + -2) = 0x10;
    }
  }
  else {
    iVar5 = 0;
    if (param_1 == (int *)((u32)((u32)&s2s_btl222_06064738))) {
      do {
        iVar5 = iVar5 + 1;
        iVar6 = s1st_rand16();
        iVar1 = s1st___sdivsi3(iVar6,iVar4);
        iVar2 = s1st_rand16();
        iVar1 = (iVar6 - iVar1 * iVar4) * 4;
        *(gh_ushort *)((*(volatile u32 *)((u32)((u32)&s2s_btl222_06064738))) + iVar1) = ((gh_ushort)iVar2 & 0x1f) * 0x40 + 0xd80;
        iVar6 = s1st_rand16();
        *(gh_ushort *)(iVar1 + (*(volatile u32 *)((u32)((u32)&s2s_btl222_06064738))) + 2) = ((gh_ushort)iVar6 & 0x1f) * 0x80 - 0x7c0;
      } while (iVar5 < 1);
    }
    else {
      do {
        iVar5 = iVar5 + 1;
        iVar1 = s1st_rand16();
        a1 = iVar4 * iVar6;
        iVar2 = s1st___sdivsi3(iVar1,a1);
        iVar3 = s1st_rand16();
        *(gh_ushort *)((iVar1 - iVar2 * a1) * 4 + *param_1 + 2) = ((gh_ushort)iVar3 & 0x1f) * 0x80 - 0x7c0
        ;
      } while (iVar5 < 1);
    }
  }
  return;
}

/* X1BTL222 0x06061A1C: LIB, 2 files */
LIBSYM(X1BTL222, 0x0606743C) extern u8 s2s_btl222_0606743C[];
LIBSYM(X1BTL222, 0x06067574) extern u8 s2s_btl222_06067574[];
LIBSYM(X1BTL222, 0x0606757A) extern u8 s2s_btl222_0606757A[];
LIBSYM(X1BTL222, 0x0606757C) extern u8 s2s_btl222_0606757C[];
LIB(X1BTL222, 0x06061A1C) void s2_btl222_06061A1C(gh_undefined4 param_1,int param_2)
{
  int iVar1;
  int iVar2;
  
  iVar1 = param_2;
  if (param_2 < 0) {
    iVar1 = param_2 + 0x1f;
  }
  iVar1 = param_2 + (iVar1 >> 5) * -0x20;
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_0606743C))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s2s_btl222_06067574)))));
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_0606743C + 0x4))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s2s_btl222_0606757A)))));
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_0606743C + 0x4))) = (*(volatile u32 *)((u32)((u32)&s2s_btl222_0606743C + 0x4))) + iVar1 * 0x40;
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_0606743C + 0x8))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s2s_btl222_0606757A)))));
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_0606743C + 0x8))) = (*(volatile u32 *)((u32)((u32)&s2s_btl222_0606743C + 0x8))) + iVar1 * 0x40;
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_0606743C + 0xC))) = (0x20 - iVar1) * 0x20;
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_0606743C + 0x10))) = 0;
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_0606743C + 0x18))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s2s_btl222_06067574)))));
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_0606743C + 0x18))) = (0x1f - iVar1) * 0x40 + (*(volatile u32 *)((u32)((u32)&s2s_btl222_0606743C + 0x18)));
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_0606743C + 0x1C))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s2s_btl222_0606757A)))));
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_0606743C + 0x20))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s2s_btl222_0606757A)))));
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_0606743C + 0x24))) = iVar1 * 0x20;
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_0606743C + 0x28))) = 0;
  iVar1 = param_2 * 2;
  iVar2 = iVar1;
  if (iVar1 < 0) {
    iVar2 = iVar1 + 0x1f;
  }
  iVar1 = iVar1 + (iVar2 >> 5) * -0x20;
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_0606743C + 0x30))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s2s_btl222_06067574 + 0x2)))));
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_0606743C + 0x34))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s2s_btl222_0606757A)))));
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_0606743C + 0x34))) = (*(volatile u32 *)((u32)((u32)&s2s_btl222_0606743C + 0x34))) + iVar1 * 0x40;
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_0606743C + 0x38))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s2s_btl222_0606757C)))));
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_0606743C + 0x38))) = (*(volatile u32 *)((u32)((u32)&s2s_btl222_0606743C + 0x38))) + iVar1 * 0x40;
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_0606743C + 0x3C))) = (0x20 - iVar1) * 0x20;
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_0606743C + 0x40))) = 2;
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_0606743C + 0x48))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s2s_btl222_06067574 + 0x2)))));
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_0606743C + 0x48))) = (0x1f - iVar1) * 0x40 + (*(volatile u32 *)((u32)((u32)&s2s_btl222_0606743C + 0x48)));
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_0606743C + 0x4C))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s2s_btl222_0606757A)))));
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_0606743C + 0x50))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s2s_btl222_0606757C)))));
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_0606743C + 0x54))) = iVar1 * 0x20;
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_0606743C + 0x58))) = 2;
  param_2 = param_2 * 3;
  iVar1 = param_2;
  if (param_2 < 0) {
    iVar1 = param_2 + 0x1f;
  }
  param_2 = param_2 + (iVar1 >> 5) * -0x20;
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_0606743C + 0x64))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s2s_btl222_0606757C + 0x2)))));
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_0606743C + 0x60))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s2s_btl222_0606757C)))));
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_0606743C + 0x60))) = (*(volatile u32 *)((u32)((u32)&s2s_btl222_0606743C + 0x60))) + param_2 * 0x40;
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_0606743C + 0x68))) = ((s32 (*)())FN1ST(0x06013BEC))(0x56);
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_0606743C + 0x68))) = (*(volatile u32 *)((u32)((u32)&s2s_btl222_0606743C + 0x68))) + param_2 * 0x40;
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_0606743C + 0x6C))) = (0x20 - param_2) * 0x20;
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_0606743C + 0x70))) = 4;
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_0606743C + 0x7C))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s2s_btl222_0606757C + 0x2)))));
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_0606743C + 0x7C))) = (0x1f - param_2) * 0x40 + (*(volatile u32 *)((u32)((u32)&s2s_btl222_0606743C + 0x7C)));
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_0606743C + 0x78))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s2s_btl222_0606757C)))));
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_0606743C + 0x80))) = ((s32 (*)())FN1ST(0x06013BEC))(0x56);
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_0606743C + 0x84))) = param_2 * 0x20;
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_0606743C + 0x88))) = 4;
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTL223 ---- */
extern void s2_btl223_0605E514(int param_1);
/* X1BTL223 0x0605E514: LIB, 3 files */
LIBSYM(X1BTL223, 0x06060DE8) extern u8 s2s_btl223_06060DE8[];
LIB(X1BTL223, 0x0605E514) void s2_btl223_0605E514(int param_1)
{
  int iVar1;
  
  iVar1 = ((s32 (*)())FN1ST(0x060057E0))((int)(*(volatile s16 *)((u32)((u32)&s2s_btl223_06060DE8))));
  *(gh_dword *)(param_1 + 0x10) = iVar1 - 0xbbccccU;
  *(gh_dword *)(param_1 + 0x40) = iVar1 - 0xbbccccU;
  (*(volatile s16 *)((u32)((u32)&s2s_btl223_06060DE8))) = (*(volatile s16 *)((u32)((u32)&s2s_btl223_06060DE8))) + 0x2d8;
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTL225 ---- */
extern void s2_btl225_0605E2CC(void);
extern gh_undefined4 s2_btl225_0605E370(void);
/* X1BTL225 0x0605E2CC: LIB, 2 files */
LIBSYM(X1BTL225, 0x06061074) extern u8 s2s_btl225_06061074[];
LIBSYM(X1BTL225, 0x06061078) extern u8 s2s_btl225_06061078[];
LIBSYM(X1BTL225, 0x0606336C) extern u8 s2s_btl225_0606336C[];
LIBSYM(X1BTL225, 0x06063608) extern u8 s2s_btl225_06063608[];
LIB(X1BTL225, 0x0605E2CC) void s2_btl225_0605E2CC(void)
{
  int iVar1;
  short sVar2;
  
  sVar2 = (*(volatile s16 *)((u32)((u32)&s2s_btl225_06061074))) +
          ((*(volatile s16 *)((u32)((u32)&s2s_btl225_06061074))) / 0x2e + ((*(volatile s16 *)((u32)((u32)&s2s_btl225_06061074))) >> 0xf) +
          (gh_ushort)(((int)(*(volatile s16 *)((u32)((u32)&s2s_btl225_06061074))) & 0x80000000U) != 0)) * -0x2e;
  (*(volatile s16 *)((u32)((u32)&s2s_btl225_06061074))) = (*(volatile s16 *)((u32)((u32)&s2s_btl225_06061074))) + 1;
  iVar1 = ((s32 (*)())FN1ST(0x060057E0))((s16)((int)(short)(sVar2 * 0x590)));
  (*(volatile u32 *)((u32)((u32)&s2s_btl225_0606336C))) = s1st_slMulFX(0x10000,iVar1 + 0x10000);
  ((s32 (*)())0x06043E44)((*(volatile s32 *)((u32)((u32)&s2s_btl225_06061078))),(int)*(short *)((*(volatile u32 *)((u32)((u32)&s2s_btl225_06063608))) + MAPHDR_S12(0x46)) << 0x10,(*(volatile s32 *)((u32)((u32)&s2s_btl225_06061078))));
  (*(volatile s32 *)((u32)((u32)&s2s_btl225_06061078))) = (*(volatile s32 *)((u32)((u32)&s2s_btl225_06061078))) + 0x4000;
  if ((int)0x2000000 < (*(volatile s32 *)((u32)((u32)&s2s_btl225_06061078)))) {
    (*(volatile s32 *)((u32)((u32)&s2s_btl225_06061078))) = 0;
  }
  return;
}

/* X1BTL225 0x0605E370: LIB, 2 files */
LIBSYM(X1BTL225, 0x0605E4EC) extern u8 s2s_btl225_0605E4EC[];
LIBSYM(X1BTL225, 0x0605EE74) extern u8 s2s_btl225_0605EE74[];
LIBSYM(X1BTL225, 0x0605EEF4) extern u8 s2s_btl225_0605EEF4[];
LIBSYM(X1BTL225, 0x0605F43C) extern u8 s2s_btl225_0605F43C[];
LIBSYM(X1BTL225, 0x0605F93C) extern u8 s2s_btl225_0605F93C[];
LIBSYM(X1BTL225, 0x06061060) extern u8 s2s_btl225_06061060[];
LIBSYM(X1BTL225, 0x0606107C) extern u8 s2s_btl225_0606107C[];
LIBSYM(X1BTL225, 0x06063600) extern u8 s2s_btl225_06063600[];
LIBSYM(X1BTL225, 0x06063604) extern u8 s2s_btl225_06063604[];
LIBSYM(X1BTL225, 0x06063608) extern u8 s2s_btl225_06063608[];
LIB(X1BTL225, 0x0605E370) gh_undefined4 s2_btl225_0605E370(void)
{
  gh_undefined4 uVar1;
  
  (*(char *volatile *)((u32)((u32)&s2s_btl225_06063608))) = (char *)*(*(u32 *volatile *)0x00290000);
  if ((((int)*(*(char *volatile *)((u32)((u32)&s2s_btl225_06063608))) & 2U) == 0) || (((int)*(*(char *volatile *)((u32)((u32)&s2s_btl225_06063608))) & 0x80U) != 0)) {
    (*(volatile u32 *)((u32)((u32)&s2s_btl225_06063604))) = 0x29210c;
    (*(volatile u16 *)((u32)((u32)&s2s_btl225_06063600))) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)((u32)((u32)&s2s_btl225_06063604))) = 0x60a000c;
    (*(volatile u16 *)((u32)((u32)&s2s_btl225_06063600))) = (*(volatile s16 *)0x060A0008);
  }
  ((s32 (*)())((u32)&s2s_btl225_0605EE74))();
  ((s32 (*)())((u32)&s2s_btl225_0605EEF4))(((u32)((u32)&s2s_btl225_06061060)));
  ((s32 (*)())((u32)&s2s_btl225_0605F43C))(0x66,0x200000);
  ((s32 (*)())0x06043D24)(((u32)((u32)&s2s_btl225_0606107C)));
  ((s32 (*)())((u32)&s2s_btl225_0605E4EC))(0,0xfffffffb,0xfffffff1);
  uVar1 = ((s32 (*)())((u32)&s2s_btl225_0605F93C))();
  return uVar1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTL224 ---- */
extern int s2_btl224_0605F278(void);
extern void s2_btl224_0606078C(void);
extern void s2_btl224_06060A7C(void);
/* X1BTL224 0x0605F278: LIB, 2 files */
LIBSYM(X1BTL224, 0x0605F234) extern u8 s2s_btl224_0605F234[];
LIBSYM(X1BTL224, 0x0605FC78) extern u8 s2s_btl224_0605FC78[];
LIBSYM(X1BTL224, 0x0605FCF8) extern u8 s2s_btl224_0605FCF8[];
LIBSYM(X1BTL224, 0x060612F0) extern u8 s2s_btl224_060612F0[];
LIBSYM(X1BTL224, 0x06061340) extern u8 s2s_btl224_06061340[];
LIBSYM(X1BTL224, 0x06065070) extern u8 s2s_btl224_06065070[];
LIBSYM(X1BTL224, 0x06065072) extern u8 s2s_btl224_06065072[];
LIBSYM(X1BTL224, 0x060654A8) extern u8 s2s_btl224_060654A8[];
LIBSYM(X1BTL224, 0x060654AC) extern u8 s2s_btl224_060654AC[];
LIB(X1BTL224, 0x0605F278) int s2_btl224_0605F278(void)
{
  int iVar1;
  
  (*(char *volatile *)((u32)((u32)&s2s_btl224_060654AC))) = (char *)*(*(u32 *volatile *)0x00290000);
  if ((((int)*(*(char *volatile *)((u32)((u32)&s2s_btl224_060654AC))) & 2U) == 0) || (((int)*(*(char *volatile *)((u32)((u32)&s2s_btl224_060654AC))) & 0x80U) != 0)) {
    (*(volatile u32 *)((u32)((u32)&s2s_btl224_060654A8))) = 0x29210c;
    (*(volatile u16 *)((u32)((u32)&s2s_btl224_06065072))) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)((u32)((u32)&s2s_btl224_060654A8))) = 0x60a000c;
    (*(volatile u16 *)((u32)((u32)&s2s_btl224_06065072))) = (*(volatile s16 *)0x060A0008);
  }
  ((s32 (*)())((u32)&s2s_btl224_0605FC78))();
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x04') {
    ((s32 (*)())((u32)&s2s_btl224_0605FCF8))(((u32)((u32)&s2s_btl224_06061340)));
    (*(volatile u16 *)((u32)((u32)&s2s_btl224_06065070))) = 0x1e;
    iVar1 = s1st_task_add(((u32)((u32)&s2s_btl224_0605F234)),0x100);
    return iVar1;
  }
  ((s32 (*)())((u32)&s2s_btl224_0605FCF8))(((u32)((u32)&s2s_btl224_060612F0)));
  iVar1 = ((s32 (*)())s2_btl224_06060A7C)();
  return iVar1;
}

/* X1BTL224 0x0606078C: LIB, 2 files */
LIBSYM(X1BTL224, 0x06064548) extern u8 s2s_btl224_06064548[];
LIB(X1BTL224, 0x0606078C) void s2_btl224_0606078C(void)
{
  gh_uint uVar1;
  gh_uint uVar2;
  int iVar3;
  gh_ushort uVar6;
  gh_uint uVar4;
  gh_uint uVar5;
  int iVar7;
  
  iVar7 = 0;
  do {
    uVar2 = 0;
    do {
      if (iVar7 == 0) {
        uVar1 = uVar2;
        if ((int)uVar2 < 0) {
          uVar1 = uVar2 + 3;
        }
        uVar1 = ((int)uVar1 >> 2) + 0xb;
        if (0x1f < (int)uVar1) {
          uVar1 = 0x1f;
        }
        uVar4 = uVar2 & 1;
        if (uVar4 == 0) {
          uVar1 = uVar1 - 1;
        }
        uVar5 = uVar2;
        if ((int)uVar2 < 0) {
          uVar5 = uVar2 + 3;
        }
        iVar3 = ((int)uVar5 >> 2) + 3;
        if (0x1f < iVar3) {
          iVar3 = 0x1f;
        }
        uVar6 = (gh_ushort)iVar3;
        if (uVar4 == 0) {
          uVar6 = uVar6 - 1;
        }
        uVar5 = uVar2;
        if ((int)uVar2 < 0) {
          uVar5 = uVar2 + 3;
        }
        uVar5 = ((int)uVar5 >> 2) + 6;
        if (0x1f < (int)uVar5) {
          uVar5 = 0x1f;
        }
        if (uVar4 == 0) {
          uVar5 = uVar5 - 1;
        }
        uVar6 = (gh_ushort)((uVar1 & 0x1f) << 10) | (gh_ushort)((uVar5 & 0x1f) << 5) | uVar6 & 0x1f |
                0x8000;
      }
      else {
        uVar1 = uVar2;
        if ((int)uVar2 < 0) {
          uVar1 = 0;
        }
        uVar4 = (int)(((uVar1 & 0x80000000) != 0) + uVar1) >> 1;
        if (0x1f < (int)uVar4) {
          uVar4 = 0x1f;
        }
        uVar5 = uVar4;
        if ((uVar1 & 1) == 0) {
          uVar5 = uVar4 - 8;
          uVar4 = uVar4 - 6;
        }
        if ((int)uVar5 < 0) {
          uVar5 = 0;
        }
        if ((int)uVar4 < 0) {
          uVar4 = 0;
        }
        uVar1 = (uVar4 & 0x1f) << 10 | (uVar4 & 0x1f) << 5 | uVar5 & 0x1f | 0x8000;
        uVar6 = (gh_ushort)uVar1;
        if (uVar1 == 0x8000) {
          uVar6 = 0;
        }
      }
      *(gh_ushort *)(iVar7 * 0x100 + ((u32)((u32)&s2s_btl224_06064548)) + uVar2 * 2) = uVar6;
      uVar2 = uVar2 + 1;
    } while ((int)uVar2 < 0x80);
    iVar7 = iVar7 + 1;
  } while (iVar7 < 2);
  return;
}

/* X1BTL224 0x06060A7C: LIB, 2 files */
LIBSYM(X1BTL224, 0x06060950) extern u8 s2s_btl224_06060950[];
LIBSYM(X1BTL224, 0x06063524) extern u8 s2s_btl224_06063524[];
LIBSYM(X1BTL224, 0x0606354C) extern u8 s2s_btl224_0606354C[];
LIBSYM(X1BTL224, 0x06064F48) extern u8 s2s_btl224_06064F48[];
LIB(X1BTL224, 0x06060A7C) void s2_btl224_06060A7C(void)
{
  int a0;
  
  a0 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)((u32)((u32)&s2s_btl224_0606354C + 0x30))) = s1st_vdp1_slot_alloc(a0,0x20,0x20,1,0,0x10);
  ((s32 (*)())FN1ST(0x06015174))(0x11,((u32)((u32)&s2s_btl224_06063524)),((u32)((u32)&s2s_btl224_06060950)),1);
  ((s32 (*)())FN1ST(0x060152A0))(0x22,((u32)((u32)&s2s_btl224_0606354C)),0);
  s2_btl224_0606078C();
  (*(volatile u32 *)((u32)((u32)&s2s_btl224_06064F48 + 0x4))) = (*(volatile u32 *)((u32)((u32)&s2s_btl224_0606354C + 0x30)));
  (*(volatile u32 *)((u32)((u32)&s2s_btl224_06064F48))) = ((s32 (*)())FN1ST(0x06013BEC))(100);
  (*(volatile u32 *)((u32)((u32)&s2s_btl224_06064F48 + 0x8))) = ((s32 (*)())FN1ST(0x06013BEC))(0x33);
  (*(volatile u32 *)((u32)((u32)&s2s_btl224_06064F48 + 0xC))) = 0x400;
  (*(volatile u32 *)((u32)((u32)&s2s_btl224_06064F48 + 0x10))) = 3;
  (*(volatile u32 *)((u32)((u32)&s2s_btl224_06064F48 + 0x14))) = 1;
  ((s32 (*)())FN1ST(0x060152A0))(0x33,((u32)((u32)&s2s_btl224_06064F48)),0);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTL227 ---- */
extern void s2_btl227_0605EE58(void);
extern void s2_btl227_0605F388(void);
extern void s2_btl227_0605F4A0(void);
extern void s2_btl227_0605F640(void);
extern int s2_btl227_06060B74(int param_1);
extern int s2_btl227_06060B94(int param_1);
extern int s2_btl227_06060C10(void);
extern void s2_btl227_06060C68(void);
extern int s2_btl227_06060CDC(int param_1);
extern int s2_btl227_06060D48(int param_1);
extern int s2_btl227_06060E20(short *param_1);
extern int s2_btl227_06060E78(int param_1,gh_undefined4 param_2,int param_3,int param_4);
/* X1BTL227 0x0605EE58: LIB, 2 files */
LIBSYM(X1BTL227, 0x0605EE40) extern u8 s2s_btl227_0605EE40[];
LIBSYM(X1BTL227, 0x060600CC) extern u8 s2s_btl227_060600CC[];
LIBSYM(X1BTL227, 0x0606014C) extern u8 s2s_btl227_0606014C[];
LIBSYM(X1BTL227, 0x06061EA0) extern u8 s2s_btl227_06061EA0[];
LIBSYM(X1BTL227, 0x06061EF0) extern u8 s2s_btl227_06061EF0[];
LIBSYM(X1BTL227, 0x06061F18) extern u8 s2s_btl227_06061F18[];
LIBSYM(X1BTL227, 0x06064438) extern u8 s2s_btl227_06064438[];
LIBSYM(X1BTL227, 0x060650A0) extern u8 s2s_btl227_060650A0[];
LIBSYM(X1BTL227, 0x060650A4) extern u8 s2s_btl227_060650A4[];
LIBSYM(X1BTL227, 0x060650A8) extern u8 s2s_btl227_060650A8[];
LIBSYM(X1BTL227, 0x060652E4) extern u8 s2s_btl227_060652E4[];
LIBSYM(X1BTL227, 0x060652E8) extern u8 s2s_btl227_060652E8[];
LIBSYM(X1BTL227, 0x060652F0) extern u8 s2s_btl227_060652F0[];
LIB(X1BTL227, 0x0605EE58) void s2_btl227_0605EE58(void)
{
  s32 extraout_r0;
  int iVar2;
  
  (*(char *volatile *)((u32)((u32)&s2s_btl227_060650A8))) = (char *)*(*(u32 *volatile *)0x00290000);
  if ((((int)*(*(char *volatile *)((u32)((u32)&s2s_btl227_060650A8))) & 2U) == 0) || (((int)*(*(char *volatile *)((u32)((u32)&s2s_btl227_060650A8))) & 0x80U) != 0)) {
    (*(volatile u32 *)((u32)((u32)&s2s_btl227_060650A4))) = 0x29210c;
    (*(volatile u16 *)((u32)((u32)&s2s_btl227_060650A0))) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)((u32)((u32)&s2s_btl227_060650A4))) = 0x60a000c;
    (*(volatile u16 *)((u32)((u32)&s2s_btl227_060650A0))) = (*(volatile s16 *)0x060A0008);
  }
  extraout_r0 = ((s32 (*)())((u32)&s2s_btl227_060600CC))();
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x04') {
    ((s32 (*)())((u32)&s2s_btl227_0606014C))(((u32)((u32)&s2s_btl227_06061EF0)));
    return;
  }
  ((s32 (*)())((u32)&s2s_btl227_0606014C))(((u32)((u32)&s2s_btl227_06061EA0)));
  ((s32 (*)())0x06043D24)(((u32)((u32)&s2s_btl227_06061F18)));
  (*(volatile u16 *)((u32)((u32)&s2s_btl227_060652F0))) = 0x400;
  (*(volatile u32 *)((u32)((u32)&s2s_btl227_060652E8))) = 0x6666;
  iVar2 = x005_obj_alloc();
  (*(volatile u32 *)((u32)((u32)&s2s_btl227_060652E4))) = iVar2;
  if (iVar2 == 0) {
    ((s32 (*)())s1st_debug_print)(((u32)((u32)&s2s_btl227_0605EE40)),0x18,0x18);
    return;
  }
  *(gh_undefined4 *)(iVar2 + 0x58) = 0;
  *(gh_undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = (*(volatile u32 *)((u32)((u32)&s2s_btl227_060652E4)));
  *(gh_dword *)((*(volatile u32 *)((u32)((u32)&s2s_btl227_060652E4))) + 0xc) = 0x3b00000;
  *(gh_undefined4 *)(iVar2 + 0x10) = 0;
  *(gh_dword *)(iVar2 + 0x14) = 0x1200000;
  *(gh_dword *)(iVar2 + 0x3c) = 0x80000000;
  *(gh_dword *)(iVar2 + 0x40) = 0x80000000;
  *(gh_dword *)(iVar2 + 0x3c) = 0x80000000;
  *(gh_undefined4 *)(iVar2 + 0x28) = 0;
  *(gh_undefined4 *)(iVar2 + 0x2c) = 0;
  *(gh_undefined4 *)(iVar2 + 0x30) = 0;
  *(gh_dword *)(iVar2 + 0x1c) = 0x10000;
  *(gh_dword *)(iVar2 + 0x20) = 0x10000;
  *(gh_dword *)(iVar2 + 0x24) = 0x10000;
  x005_obj_set_script(iVar2,((u32)((u32)&s2s_btl227_06064438)));
  return;
}

/* X1BTL227 0x0605F388: LIB, 2 files */
LIBSYM(X1BTL227, 0x0605F05C) extern u8 s2s_btl227_0605F05C[];
LIBSYM(X1BTL227, 0x06065280) extern u8 s2s_btl227_06065280[];
LIBSYM(X1BTL227, 0x060652B0) extern u8 s2s_btl227_060652B0[];
LIBSYM(X1BTL227, 0x060652F0) extern u8 s2s_btl227_060652F0[];
LIB(X1BTL227, 0x0605F388) void s2_btl227_0605F388(void)
{
  u32 pipe_frame[19];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  gh_dword a0;
  short *psVar3;
  gh_dword a0_00;
  
  s2_btl227_0605F640();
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
  a0_00 = X006_WIN_MODELS;
  psVar3 = (short *)X006_WIN_PLACES;
  do {
    if (-1 < *psVar3) {
      ((int *)((u8 *)pipe_frame + 0x0))[0] = (int)psVar3[1] << 0x10;
      (*(int *)((u8 *)pipe_frame + 0x24)) = (int)psVar3[2] << 0x10;
      ((int *)((u8 *)pipe_frame + 0x0))[2] = (int)psVar3[3] << 0x10;
      ((int *)((u8 *)pipe_frame + 0x0))[1] = 0;
      if (((int *)((u8 *)pipe_frame + 0x0))[2] < (*(volatile s16 *)((u32)((u32)&s2s_btl227_060652F0))) * -0x10000) {
        a0 = ((u32)((u32)&s2s_btl227_06065280));
      }
      else {
        a0 = ((u32)((u32)&s2s_btl227_060652B0));
      }
      (*(int *)((u8 *)pipe_frame + 0x20)) = ((int *)((u8 *)pipe_frame + 0x0))[0];
      (*(int *)((u8 *)pipe_frame + 0x28)) = ((int *)((u8 *)pipe_frame + 0x0))[2];
      ((s32 (*)())FN1ST(0x0600CC60))(a0);
      if ((psVar3[1] < (short)0x56a) && (iVar2 = ((s32 (*)())FN1ST(0x0600C91C))((int)&(*(int *)((u8 *)pipe_frame + 0x20)),0xb40000), -1 < iVar2)) {
        ((s32 (*)())((u32)&s2s_btl227_0605F05C))(((int *)((u8 *)pipe_frame + 0x0)),((gh_dword *)((u8 *)pipe_frame + 0xC)),&(*(gh_undefined2 *)((u8 *)pipe_frame + 0x18)));
        s1st_slPutPolygon(a0_00);
      }
    }
    a0_00 = a0_00 + 0x14;
    iVar1 = iVar1 + 1;
    psVar3 = psVar3 + 5;
  } while (iVar1 < X006_N);
  return;
}

/* X1BTL227 0x0605F4A0: LIB, 2 files */
LIBSYM(X1BTL227, 0x0605F05C) extern u8 s2s_btl227_0605F05C[];
LIBSYM(X1BTL227, 0x06061F3C) extern u8 s2s_btl227_06061F3C[];
LIBSYM(X1BTL227, 0x06065280) extern u8 s2s_btl227_06065280[];
LIBSYM(X1BTL227, 0x060652B0) extern u8 s2s_btl227_060652B0[];
LIBSYM(X1BTL227, 0x060652F0) extern u8 s2s_btl227_060652F0[];
LIB(X1BTL227, 0x0605F4A0) void s2_btl227_0605F4A0(void)
{
  u32 pipe_frame[17];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  int iVar3;
  gh_dword a0;
  int iVar4;
  short *psVar5;
  gh_dword dVar6;
  gh_dword a0_00;
  
  iVar1 = ((s32 (*)())0x06043DA8)();
  if (iVar1 != 0) {
    (*(volatile s8 *)((u32)((u32)&s2s_btl227_06061F3C))) = '\x01';
  }
  iVar1 = 0;
  ((s32 (*)())0x06043E8C)();
  ((gh_dword *)((u8 *)pipe_frame + 0xC))[0] = 0x10000;
  ((gh_dword *)((u8 *)pipe_frame + 0xC))[1] = 0x10000;
  ((gh_dword *)((u8 *)pipe_frame + 0xC))[2] = 0x10000;
  (*(gh_undefined2 *)((u8 *)pipe_frame + 0x18)) = 0;
  (*(gh_undefined2 *)((u8 *)pipe_frame + 0x1A)) = 0;
  (*(gh_undefined2 *)((u8 *)pipe_frame + 0x1C)) = 0;
  a0_00 = 0x2beee0;
  dVar6 = 0x2be7d8;
  psVar5 = (short *)0x2bfa98;
  do {
    if (-1 < *psVar5) {
      (*(int *)((u8 *)pipe_frame + 0x0)) = (int)psVar5[1] << 0x10;
      (*(int *)((u8 *)pipe_frame + 0x4)) = (int)psVar5[2] << 0x10;
      (*(int *)((u8 *)pipe_frame + 0x8)) = (int)psVar5[3] << 0x10;
      if ((*(int *)((u8 *)pipe_frame + 0x8)) < (*(volatile s16 *)((u32)((u32)&s2s_btl227_060652F0))) * -0x10000) {
        a0 = ((u32)((u32)&s2s_btl227_06065280));
      }
      else {
        a0 = ((u32)((u32)&s2s_btl227_060652B0));
      }
      ((s32 (*)())FN1ST(0x0600CC60))(a0);
      iVar2 = ((s32 (*)())FN1ST(0x0600C91C))((int)&(*(int *)((u8 *)pipe_frame + 0x0)),0x500000);
      if ((*(volatile s8 *)((u32)((u32)&s2s_btl227_06061F3C))) != '\0') {
        iVar3 = (int)psVar5[3];
        if (iVar3 < 0) {
          iVar3 = iVar3 + 0x1f;
        }
        iVar4 = (int)psVar5[1];
        if (iVar4 < 0) {
          iVar4 = iVar4 + 0x1f;
        }
        iVar3 = ((s32 (*)())0x06043D90)((s16)((int)(short)(iVar4 >> 5)),(int)(short)(iVar3 >> 5));
        if (iVar3 == 0) goto LAB_0605f5c8;
        *(gh_undefined2 *)(dVar6 + 8) = *(gh_undefined2 *)(iVar3 + 8);
        *(gh_undefined2 *)(dVar6 + 4) = *(gh_undefined2 *)(iVar3 + 4);
        *(gh_undefined2 *)(dVar6 + 2) = *(gh_undefined2 *)(iVar3 + 2);
      }
      if (((psVar5[1] < (short)0x56a) && (-1 < iVar2)) && (*(short *)(dVar6 + 2) != 0xff)) {
        ((s32 (*)())((u32)&s2s_btl227_0605F05C))(&(*(int *)((u8 *)pipe_frame + 0x0)),((gh_dword *)((u8 *)pipe_frame + 0xC)),&(*(gh_undefined2 *)((u8 *)pipe_frame + 0x18)));
        s1st_slPutPolygon(a0_00);
      }
    }
LAB_0605f5c8:
    a0_00 = a0_00 + 0x14;
    dVar6 = dVar6 + 0xc;
    iVar1 = iVar1 + 1;
    psVar5 = psVar5 + 4;
    if (0x95 < iVar1) {
      if ('\0' < (*(volatile s8 *)((u32)((u32)&s2s_btl227_06061F3C)))) {
        (*(volatile s8 *)((u32)((u32)&s2s_btl227_06061F3C))) = (*(volatile s8 *)((u32)((u32)&s2s_btl227_06061F3C))) + -1;
      }
      return;
    }
  } while( 1 );
}

/* X1BTL227 0x0605F640: LIB, 2 files */
LIBSYM(X1BTL227, 0x06061F38) extern u8 s2s_btl227_06061F38[];
LIBSYM(X1BTL227, 0x06065090) extern u8 s2s_btl227_06065090[];
LIBSYM(X1BTL227, 0x06065280) extern u8 s2s_btl227_06065280[];
LIBSYM(X1BTL227, 0x060652B0) extern u8 s2s_btl227_060652B0[];
LIBSYM(X1BTL227, 0x060652E0) extern u8 s2s_btl227_060652E0[];
LIBSYM(X1BTL227, 0x060652E4) extern u8 s2s_btl227_060652E4[];
LIBSYM(X1BTL227, 0x060652E8) extern u8 s2s_btl227_060652E8[];
LIB(X1BTL227, 0x0605F640) void s2_btl227_0605F640(void)
{
  int iVar1;
  int iVar2;
  gh_dword dVar3;
  int iVar4;
  
  ((s32 (*)())0x06015620)();
  ((s32 (*)())0x0601568A)(0);
  s1st_slLookAt(0x6023ae0,0x6023ad0,(int)(*(volatile s16 *)0x06023A1C));
  ((s32 (*)())FN1ST(0x0600A274))(((u32)((u32)&s2s_btl227_060652B0)));
  iVar2 = (*(volatile u32 *)((u32)((u32)&s2s_btl227_060652E8)));
  if ((*(volatile u8 *)((u32)((u32)&s2s_btl227_06065090))) == '\x01') {
    iVar4 = *(int *)((*(volatile u32 *)((u32)((u32)&s2s_btl227_060652E4))) + 0x14);
    iVar1 = ((s32 (*)())FN1ST(0x06005804))((int)(*(volatile s16 *)((u32)((u32)&s2s_btl227_06061F38))));
    iVar2 = s1st_slMulFX(iVar1,iVar2);
    dVar3 = (*(volatile u32 *)((u32)((u32)&s2s_btl227_060652E0))) + 0xfc500000;
    iVar1 = *(int *)((*(volatile u32 *)((u32)((u32)&s2s_btl227_060652E4))) + 0xc);
    iVar2 = *(int *)((*(volatile u32 *)((u32)((u32)&s2s_btl227_060652E4))) + 0x10) + iVar2;
  }
  else {
    iVar4 = *(int *)((*(volatile u32 *)((u32)((u32)&s2s_btl227_060652E4))) + 0x14);
    iVar2 = *(int *)((*(volatile u32 *)((u32)((u32)&s2s_btl227_060652E4))) + 0x10);
    iVar1 = *(int *)((*(volatile u32 *)((u32)((u32)&s2s_btl227_060652E4))) + 0xc);
    dVar3 = 0xfc500000;
  }
  s1st_slTranslate(iVar1 + dVar3,iVar2,iVar4 + 0xf8f00000);
  ((s32 (*)())FN1ST(0x0600A274))(((u32)((u32)&s2s_btl227_06065280)));
  ((s32 (*)())0x06015650)();
  (*(volatile s16 *)((u32)((u32)&s2s_btl227_06061F38))) = (*(volatile s16 *)((u32)((u32)&s2s_btl227_06061F38))) + 0x2000;
  return;
}

/* X1BTL227 0x06060B74: LIB, 11 files */
LIBSYM(X1BTL227, 0x060643BC) extern u8 s2s_btl227_060643BC[];
LIB(X1BTL227, 0x06060B74) int s2_btl227_06060B74(int param_1)
{
  short *psVar1;
  
  psVar1 = (short *)((u32)((u32)&s2s_btl227_060643BC));
  while( 1 ) {
    if (*psVar1 == -1) {
      return 0;
    }
    if (*psVar1 == param_1) break;
    psVar1 = psVar1 + 3;
  }
  return (int)psVar1[1];
}

/* X1BTL227 0x06060B94: LIB, 11 files */
LIBSYM(X1BTL227, 0x060643BC) extern u8 s2s_btl227_060643BC[];
LIB(X1BTL227, 0x06060B94) int s2_btl227_06060B94(int param_1)
{
  short *psVar1;
  
  psVar1 = (short *)((u32)((u32)&s2s_btl227_060643BC));
  while( 1 ) {
    if (*psVar1 == -1) {
      return 0;
    }
    if (*psVar1 == param_1) break;
    psVar1 = psVar1 + 3;
  }
  return (int)psVar1[2];
}

/* X1BTL227 0x06060C10: LIB, 12 files */
LIB(X1BTL227, 0x06060C10) int s2_btl227_06060C10(void)
{
  int iVar1;
  int iVar2;
  
  iVar1 = bank_s2_force_list(0,0);
  iVar2 = x002_flag_test(0x831);
  if (((iVar2 != 0) && (iVar2 = x002_flag_test(0x8f2), iVar2 != 0)) &&
     (iVar2 = x002_flag_test(0x8f3), iVar2 == 0)) {
    iVar1 = iVar1 + 1;
  }
  iVar1 = iVar1 + -0xc;
  if (iVar1 < 1) {
    iVar1 = 1;
  }
  return 8 - iVar1;
}

/* X1BTL227 0x06060C68: LIB, 11 files */
LIB(X1BTL227, 0x06060C68) void s2_btl227_06060C68(void)
{
  int iVar1;
  int iVar2;
  int a0;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar2 = 0;
  iVar5 = 0;
  a0 = 0x180;
  iVar3 = a0;
  do {
    iVar1 = x002_flagbyte_get(a0);
    iVar4 = iVar3;
    if ((short)iVar1 != 0) {
      iVar4 = iVar3 + 8;
      iVar5 = iVar5 + 1;
      x002_flagbyte_set(iVar3,(int)(short)iVar1);
    }
    iVar2 = iVar2 + 1;
    a0 = a0 + 8;
    iVar3 = iVar4;
  } while (iVar2 < 8);
  if (iVar5 < 8) {
    iVar3 = iVar5 * 8 + 0x180;
    do {
      x002_flagbyte_set(iVar3,0);
      iVar5 = iVar5 + 1;
      iVar3 = iVar3 + 8;
    } while (iVar5 < 8);
  }
  return;
}

/* X1BTL227 0x06060CDC: LIB, 11 files */
LIB(X1BTL227, 0x06060CDC) int s2_btl227_06060CDC(int param_1)   /* 2026-12-08 (wc1): the original hands its own r4 on to 0x06060B74 untouched (0x06060CEA...: no register is set before the call); the draft had no parameter, so B74 looked up whatever r4 held (on the PC, an uninitialised value) */
{
  int a1;
  int iVar1;
  int iVar2;
  int iVar3;
  
  a1 = ((s32 (*)())s2_btl227_06060B74)(param_1);
  iVar2 = 0;
  if (a1 - 1U < 0xff) {
    iVar3 = 0;
    do {
      iVar1 = x002_flagbyte_get(iVar3 + 0x180);
      if (iVar1 == 0) {
        x002_flagbyte_set(iVar3 + 0x180,a1);
        return iVar2;
      }
      iVar2 = iVar2 + 1;
      iVar3 = iVar3 + 8;
    } while (iVar2 < 8);
  }
  return -1;
}

/* X1BTL227 0x06060D48: LIB, 11 files */
LIB(X1BTL227, 0x06060D48) int s2_btl227_06060D48(int param_1)   /* 2026-12-08 (wc1): as 0x06060CDC: r4 passed on to 0x06060B74 untouched */
{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar1 = ((s32 (*)())s2_btl227_06060B74)(param_1);
  iVar3 = 0;
  if (iVar1 - 1U < 0xff) {
    iVar4 = 0;
    do {
      iVar2 = x002_flagbyte_get(iVar4 + 0x180);
      if (iVar2 == iVar1) {
        x002_flagbyte_set(iVar4 + 0x180,0);
        s2_btl227_06060C68();
        return iVar3;
      }
      iVar3 = iVar3 + 1;
      iVar4 = iVar4 + 8;
    } while (iVar3 < 8);
  }
  return -1;
}

/* X1BTL227 0x06060E20: LIB, 11 files */
LIB(X1BTL227, 0x06060E20) int s2_btl227_06060E20(short *param_1)
{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar4 = 0;
  iVar3 = 0;
  iVar2 = 0;
  do {
    iVar1 = x002_flagbyte_get(iVar2 + 0x180);
    if (((short)iVar1 != 0) && (iVar4 = iVar4 + 1, param_1 != (short *)0x0)) {
      *param_1 = (short)iVar1;
      param_1 = param_1 + 1;
    }
    iVar3 = iVar3 + 1;
    iVar2 = iVar2 + 8;
  } while (iVar3 < 8);
  if (param_1 != (short *)0x0) {
    *param_1 = -1;
  }
  return iVar4;
}

/* X1BTL227 0x06060E78: LIB, 10 files */
LIBSYM(X1BTL227, 0x06060DC0) extern u8 s2s_btl227_06060DC0[];
LIBSYM(X1BTL227, 0x06060DF0) extern u8 s2s_btl227_06060DF0[];
LIB(X1BTL227, 0x06060E78) int s2_btl227_06060E78(int param_1,gh_undefined4 param_2,int param_3,int param_4)
{
  gh_word wVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  gh_dword dVar5;
  int a0;
  int unaff_r12;
  int in_pr;
  
  if (((param_1 == 0x27) && (*(*(s16 *volatile *)0x060545E4) == 0)) && (0 < (*(s16 *volatile *)0x060545E4)[3])) {
    a0 = (int)(*(s16 *volatile *)0x060545E4)[4];
    if (a0 < 0x80) {
      return 0;
    }
    iVar2 = x002_get_unit_record(a0);
    if (*(short *)(iVar2 + 0x82) < 1) {
      iVar2 = s2_btl227_06060B74((u8)(*(gh_undefined1 *)(iVar2 + 0x78)));
      if (iVar2 == 0) {
        return 0;
      }
      iVar3 = s2_btl227_06060C10();
      iVar4 = s2_btl227_06060E20(0);
      if (iVar3 <= iVar4) {
        return 0;
      }
      iVar3 = ((s32 (*)())((u32)&s2s_btl227_06060DC0))(a0);
      if (iVar3 != -1) {
        x002_cutscene_begin();
        iVar3 = 0;
        ((s32 (*)())0x06070474)(a0, 0x0);
        x012_cost_fill(0xf,iVar3,param_3,param_4);
        x012_ai_strategy_magic(a0,1,param_3,param_4);
        x012_unit_set_trigger_mask(a0,0x27);
        x012_cost_fill(0xf,param_1,param_3,param_4);
        iVar2 = s2_btl227_06060B94(iVar2);
        iVar3 = s1st_rand_n(2);
        (*(volatile u32 *)0x06023B04) = iVar2 * 2 + iVar3 + 0x988;
        x012_e19(a0,0x80,param_3,param_4);
        x003_msg_arg_set(a0,1);
        (*(volatile u32 *)0x06023B04) = 0x985;
        x012_e19(-1,0x80,param_3,param_4);
        while ((*(volatile u16 *)0x060214AC) != 0) {
          s1st_wait_frames(1);
        }
        iVar2 = (*(gh_code *)0x606809c)(0);
        x003_windows_close_all();
        if (iVar2 == 0) {
          iVar2 = x012_unit_path_to(0x27,1,param_3,param_4);
          iVar3 = *(int *)(iVar2 + 0x14);
          x012_AI(a0,*(int *)(iVar2 + 0xc),iVar3,param_4);
          x012_unit_slot_flags(a0);
          x012_ai_strategy_magic(0x27,1,iVar3,param_4);
          dVar5 = 0x10000000;
          x012_ai_strategy_item(a0,0x10000000,0x10000000,param_4);
          x003_msg_arg_set(0x27,1);
          x003_msg_arg_set(a0,1);
          (*(volatile u32 *)0x06023B04) = 0x986;
          x012_e19(-1,0x80,dVar5,param_4);
          wVar1 = 0x107;
        }
        else {
          x012_ai_strategy_magic(0x27,1,param_3,param_4);
          dVar5 = 0x10000000;
          x012_ai_strategy_item(a0,0x10000000,0x10000000,param_4);
          x003_msg_arg_set(a0,1);
          (*(volatile u32 *)0x06023B04) = 0x987;
          x012_e19(-1,0x80,dVar5,param_4);
          ((s32 (*)())((u32)&s2s_btl227_06060DF0))(a0);
          wVar1 = 0x103;
        }
        s1st_sound_cmd((int)(short)wVar1);
        s1st_jingle_wait();
        s1st_wait_frames(2);
        x003_windows_close_all();
        ((s32 (*)())0x060545D8)(a0);
        iVar2 = x002_get_unit_record(a0);
        *(gh_undefined1 *)(iVar2 + 0x99) = 0;
        iVar2 = x002_get_unit_record(a0);
        *(gh_undefined1 *)(iVar2 + 0x98) = 0;
        x002_cutscene_end();
        return a0;
      }
    }
  }
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTL230 ---- */
extern gh_undefined4 s2_btl230_0605E1F0(void);
extern gh_undefined4 s2_btl230_0605E22C(int param_1,gh_undefined4 param_2,int param_3,int param_4);
extern gh_undefined4 s2_btl230_0605E6CC(void);
extern gh_undefined4 s2_btl230_06060860(short param_1);
extern gh_bool s2_btl230_060608E8(void);
/* X1BTL230 0x0605E1F0: LIB, 8 files */
LIB(X1BTL230, 0x0605E1F0) gh_undefined4 s2_btl230_0605E1F0(void)
{
  x003_msg_arg_set((int)*(short *)((*(volatile u32 *)0x0602A054) + 0x10),6);
  x003_msg_window(0x139,0xa0,0x58,0);
  return 0;
}

/* X1BTL230 0x0605E22C: LIB, 7 files */
extern void s2_btl230_0605E360(int param_1,int param_2,int param_3,int param_4);
LIBSYM(X1BTL230, 0x06061D10) extern u8 s2s_btl230_06061D10[];
LIBSYM(X1BTL230, 0x060621D4) extern u8 s2s_btl230_060621D4[];
LIBSYM(X1BTL230, 0x06063A34) extern u8 s2s_btl230_06063A34[];
LIBSYM(X1BTL230, 0x06063A35) extern u8 s2s_btl230_06063A35[];
LIB(X1BTL230, 0x0605E22C) gh_undefined4 s2_btl230_0605E22C(int param_1,gh_undefined4 param_2,int param_3,int param_4)
{
  char cVar1;
  int iVar2;
  int iVar3;
  gh_uint uVar4;
  int unaff_r9;
  int iVar5;
  int in_pr;
  
  ((s32 (*)())((u32)&s2s_btl230_06061D10))();
  iVar2 = x002_flag_test(0x280);
  if ((((iVar2 == 1) && (iVar2 = x002_get_unit_record(param_1), *(char *)(iVar2 + 0x97) == '\0')) &&
      (param_1 < 0x3c)) && ((*(gh_uint *)(iVar2 + 0x7c) & 0xff00ff00) == 0x4000400)) {
    x002_cutscene_begin();
    x002_prefetch_exit(1);
    x012_path_dirs(param_1,((u32)((u32)&s2s_btl230_060621D4)),param_3,param_4);
    s1st_sound_cmd(0x20c);
    (*(volatile u8 *)((u32)((u32)&s2s_btl230_06063A35))) = 1;
    x002_cutscene_end();
    return 1;
  }
  iVar5 = 0;
  iVar2 = 0x80;
  do {
    iVar3 = x002_get_unit_record(iVar2);
    if (((*(gh_byte *)(iVar3 + 0x98) != 0) && (*(gh_byte *)(iVar3 + 0x98) < 0x80)) &&
       (0 < *(short *)(iVar3 + 0x82))) {
      cVar1 = *(char *)(iVar3 + 0x97);
      if (((cVar1 != '\0') && (cVar1 != '\x03')) &&
         ((cVar1 != '\a' &&
          (((cVar1 != '\b' && (cVar1 != '\t')) &&
           (uVar4 = x012_unit_slot_flags(iVar2), (uVar4 & 0x40) == 0)))))) {
        iVar5 = iVar5 + 1;
      }
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0xbc);
  if ((iVar5 == 0) && (x002_prefetch_exit(1), (*(volatile s8 *)((u32)((u32)&s2s_btl230_06063A34))) == '\0')) {
    ((s32 (*)())((s32 (*)())((u32)&s2_btl230_0605E360)))();
  }
  return 0;
}

/* X1BTL230 0x0605E6CC: LIB, 7 files */
LIBSYM(X1BTL230, 0x06061030) extern u8 s2s_btl230_06061030[];
LIBSYM(X1BTL230, 0x060622AC) extern u8 s2s_btl230_060622AC[];
LIBSYM(X1BTL230, 0x06063A34) extern u8 s2s_btl230_06063A34[];
LIBSYM(X1BTL230, 0x06063A35) extern u8 s2s_btl230_06063A35[];
LIB(X1BTL230, 0x0605E6CC) gh_undefined4 s2_btl230_0605E6CC(void)
{
  int iVar1;
  gh_undefined1 uVar2;
  gh_undefined1 *puVar3;
  
  switch(*(gh_undefined2 *)((*(volatile u32 *)0x0602A054) + 0x18)) {
  case 0x46:
    iVar1 = x002_flag_test(0x3c6);
    if (iVar1 == 1) {
      ((s32 (*)())((u32)&s2s_btl230_06061030))(((u32)((u32)&s2s_btl230_060622AC)));
      x002_flag_set(0x280);
      (*(volatile u8 *)((u32)((u32)&s2s_btl230_06063A34))) = 1;
      puVar3 = (gh_undefined1 *)0x60b8104;
      uVar2 = 0x61;
      goto LAB_0605e81e;
    }
    break;
  case 0x47:
    iVar1 = x002_flag_test(0x3c7);
    if (iVar1 == 1) {
      ((s32 (*)())((u32)&s2s_btl230_06061030))(((u32)((u32)&s2s_btl230_060622AC)));
      x002_flag_set(0x280);
      (*(volatile u8 *)((u32)((u32)&s2s_btl230_06063A34))) = 1;
      puVar3 = (gh_undefined1 *)0x60b8104;
      uVar2 = 0x61;
      goto LAB_0605e81e;
    }
    break;
  case 0x48:
    iVar1 = x002_flag_test(0x3c8);
    if (iVar1 == 1) {
      ((s32 (*)())((u32)&s2s_btl230_06061030))(((u32)((u32)&s2s_btl230_060622AC)));
      x002_flag_set(0x280);
      (*(volatile u8 *)((u32)((u32)&s2s_btl230_06063A34))) = 1;
      puVar3 = (gh_undefined1 *)0x60b8104;
      uVar2 = 0x61;
      goto LAB_0605e81e;
    }
    break;
  case 0x49:
    iVar1 = x002_flag_test(0x3c9);
    if (iVar1 == 1) {
      ((s32 (*)())((u32)&s2s_btl230_06061030))(((u32)((u32)&s2s_btl230_060622AC)));
      x002_flag_set(0x280);
      (*(volatile u8 *)((u32)((u32)&s2s_btl230_06063A34))) = 1;
      puVar3 = (gh_undefined1 *)0x60b8104;
      uVar2 = 0x61;
      goto LAB_0605e81e;
    }
    break;
  case 0x4a:
    iVar1 = x002_flag_test(0x3ca);
    if (iVar1 == 1) {
      ((s32 (*)())((u32)&s2s_btl230_06061030))(((u32)((u32)&s2s_btl230_060622AC)));
      x002_flag_set(0x280);
      (*(volatile u8 *)((u32)((u32)&s2s_btl230_06063A34))) = 1;
      puVar3 = (gh_undefined1 *)0x60b8104;
      uVar2 = 0x61;
      goto LAB_0605e81e;
    }
    break;
  case 0x4b:
    iVar1 = x002_flag_test(0x3cb);
    if (iVar1 == 1) {
      ((s32 (*)())((u32)&s2s_btl230_06061030))(((u32)((u32)&s2s_btl230_060622AC)));
      x002_flag_set(0x280);
      (*(volatile u8 *)((u32)((u32)&s2s_btl230_06063A34))) = 1;
      puVar3 = (gh_undefined1 *)0x60b8104;
      uVar2 = 0x61;
      goto LAB_0605e81e;
    }
    break;
  case 0x4c:
    iVar1 = x002_flag_test(0x3cc);
    if (iVar1 == 1) {
      ((s32 (*)())((u32)&s2s_btl230_06061030))(((u32)((u32)&s2s_btl230_060622AC)));
      x002_flag_set(0x280);
      (*(volatile u8 *)((u32)((u32)&s2s_btl230_06063A34))) = 1;
      puVar3 = (gh_undefined1 *)0x60b8104;
      uVar2 = 0x61;
      goto LAB_0605e81e;
    }
  }
  puVar3 = (gh_undefined1 *)((u32)((u32)&s2s_btl230_06063A34));
  uVar2 = 0;
LAB_0605e81e:
  *puVar3 = uVar2;
  (*(volatile u8 *)((u32)((u32)&s2s_btl230_06063A35))) = 0;
  return 0;
}

/* X1BTL230 0x06060860: LIB, 7 files */
LIB(X1BTL230, 0x06060860) gh_undefined4 s2_btl230_06060860(short param_1)
{
  int iVar1;
  
  if (((((int)param_1 - 0x81U & 0xffff) < 4) &&
      (iVar1 = x002_get_unit_record((s16)((int)param_1)), *(short *)(iVar1 + 0x82) < 1)) &&
     (iVar1 = x012_AI(0,0,0,0,0), (short)iVar1 != 0)) {
    return 1;
  }
  return 0;
}

/* X1BTL230 0x060608E8: LIB, 7 files */
LIB(X1BTL230, 0x060608E8) gh_bool s2_btl230_060608E8(void)
{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x81;
  do {
    iVar1 = x002_get_unit_record(iVar2);
    *(gh_undefined1 *)(iVar1 + 0x98) = 2;
    *(gh_undefined1 *)(iVar1 + 0x99) = 1;
    iVar2 = (int)(short)((short)iVar2 + 1);
  } while (iVar2 < 0x85);
  iVar2 = 0x80;
  do {
    iVar1 = x002_get_unit_record(iVar2);
    *(char *)(iVar1 + 0x13) =
         *(char *)(iVar1 + 0x13) + (char)*(gh_undefined2 *)((*(volatile u32 *)0x0602A054) + 0x18) + -0x42;
    x002_unit_recalc(iVar2);
    iVar2 = (int)(short)((short)iVar2 + 1);
  } while (0x8c >= iVar2);
  return 0x8c < iVar2;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTL226 ---- */
extern void s2_btl226_0605EBC8(void);
extern void s2_btl226_0605EC4C(void);
extern int s2_btl226_06060030(void);
extern void s2_btl226_060615D4(void);
extern void s2_btl226_060616C8(int *param_1,int param_2);
extern void s2_btl226_060618C0(void);
/* X1BTL226 0x0605EBC8: LIB, 2 files */
LIB(X1BTL226, 0x0605EBC8) void s2_btl226_0605EBC8(void)
{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 0;
  do {
    iVar2 = (int)*(short *)(iVar3 * 2 + (*(volatile u32 *)0x0602A054) + 0x2c);
    if (iVar2 == -1) {
      return;
    }
    if ((iVar2 != 0x3c) && (iVar1 = x002_get_unit_record(iVar2), *(char *)(iVar1 + 0x98) == '\x02'))
    {
      iVar2 = ((s32 (*)())0x0605450C)(iVar2);
      if (iVar2 != 0) {
        *(gh_undefined1 *)(iVar2 + 0x5d) = 0;
      }
    }
    iVar3 = iVar3 + 1;
  } while (iVar3 < 100);
  return;
}

/* X1BTL226 0x0605EC4C: LIB, 2 files */
LIB(X1BTL226, 0x0605EC4C) void s2_btl226_0605EC4C(void)
{
  int iVar1;
  gh_undefined1 uVar2;
  int iVar3;
  int iVar4;
  
  iVar4 = 0;
  do {
    iVar3 = (int)*(short *)(iVar4 * 2 + (*(volatile u32 *)0x0602A054) + 0x2c);
    if (iVar3 == -1) {
      return;
    }
    if ((iVar3 != 0x3c) && (iVar1 = x002_get_unit_record(iVar3), *(char *)(iVar1 + 0x98) == '\x02'))
    {
      if ((gh_byte)(*(char *)(iVar1 + 0x51) - 5U) < 2) {
        iVar3 = ((s32 (*)())0x0605450C)(iVar3);
        if (iVar3 != 0) {
          uVar2 = 0x15;
LAB_0605ecb8:
          *(gh_undefined1 *)(iVar3 + 0x5d) = uVar2;
        }
      }
      else {
        iVar3 = ((s32 (*)())0x0605450C)(iVar3);
        if (iVar3 != 0) {
          uVar2 = 0x13;
          goto LAB_0605ecb8;
        }
      }
    }
    iVar4 = iVar4 + 1;
    if (99 < iVar4) {
      return;
    }
  } while( 1 );
}

/* X1BTL226 0x06060030: LIB, 2 files */
LIBSYM(X1BTL226, 0x06060B04) extern u8 s2s_btl226_06060B04[];
LIBSYM(X1BTL226, 0x06060B84) extern u8 s2s_btl226_06060B84[];
LIBSYM(X1BTL226, 0x060610CC) extern u8 s2s_btl226_060610CC[];
LIBSYM(X1BTL226, 0x06061198) extern u8 s2s_btl226_06061198[];
LIBSYM(X1BTL226, 0x06062598) extern u8 s2s_btl226_06062598[];
LIBSYM(X1BTL226, 0x060626EC) extern u8 s2s_btl226_060626EC[];
LIBSYM(X1BTL226, 0x0606270C) extern u8 s2s_btl226_0606270C[];
LIBSYM(X1BTL226, 0x06066630) extern u8 s2s_btl226_06066630[];
LIBSYM(X1BTL226, 0x06066634) extern u8 s2s_btl226_06066634[];
LIBSYM(X1BTL226, 0x06066638) extern u8 s2s_btl226_06066638[];
LIB(X1BTL226, 0x06060030) int s2_btl226_06060030(void)
{
  int iVar1;
  
  (*(char *volatile *)((u32)((u32)&s2s_btl226_06066638))) = (char *)*(*(u32 *volatile *)0x00290000);
  if ((((int)*(*(char *volatile *)((u32)((u32)&s2s_btl226_06066638))) & 2U) == 0) || (((int)*(*(char *volatile *)((u32)((u32)&s2s_btl226_06066638))) & 0x80U) != 0)) {
    (*(volatile u32 *)((u32)((u32)&s2s_btl226_06066634))) = 0x29210c;
    (*(volatile u16 *)((u32)((u32)&s2s_btl226_06066630))) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)((u32)((u32)&s2s_btl226_06066634))) = 0x60a000c;
    (*(volatile u16 *)((u32)((u32)&s2s_btl226_06066630))) = (*(volatile s16 *)0x060A0008);
  }
  ((s32 (*)())((u32)&s2s_btl226_06060B04))();
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x04') {
    iVar1 = ((s32 (*)())((u32)&s2s_btl226_06060B84))(((u32)((u32)&s2s_btl226_060626EC)));
    return iVar1;
  }
  ((s32 (*)())((u32)&s2s_btl226_06060B84))(((u32)((u32)&s2s_btl226_06062598)));
  ((s32 (*)())((u32)&s2s_btl226_060610CC))(0x24d,0x100000);
  ((s32 (*)())0x06043D24)(((u32)((u32)&s2s_btl226_0606270C)));
  s2_btl226_060618C0();
  iVar1 = s1st_task_add(((u32)((u32)&s2s_btl226_06061198)),10);
  return iVar1;
}

/* X1BTL226 0x060615D4: LIB, 2 files */
LIBSYM(X1BTL226, 0x06065A3C) extern u8 s2s_btl226_06065A3C[];
LIB(X1BTL226, 0x060615D4) void s2_btl226_060615D4(void)
{
  int iVar1;
  gh_uint uVar2;
  gh_uint uVar3;
  gh_uint uVar4;
  int iVar5;
  int iVar6;
  gh_ushort uVar7;
  gh_ushort *puVar8;
  int iVar9;
  gh_ushort *puVar10;
  
  iVar9 = 0;
  puVar10 = (gh_ushort *)((u32)((u32)&s2s_btl226_06065A3C));
  do {
    iVar5 = 0;
    uVar4 = 0xffffff10;
    puVar8 = puVar10;
    do {
      if (iVar9 == 0) {
        uVar2 = 0;
        if (0x60 < iVar5) {
          uVar2 = iVar5 - 0x60;
        }
        uVar3 = (iVar5 + -0x60) * 2;
        if ((int)uVar3 < 0) {
          uVar3 = 0;
        }
        if (0x1f < (int)uVar3) {
          uVar3 = 0x1f;
        }
        iVar6 = (int)(((uVar4 & 0x80000000) != 0) + uVar4) >> 1;
        if (0x1f < iVar6) {
          iVar6 = 0x1f;
        }
        if (iVar6 < 0) {
          iVar6 = 0;
        }
        uVar7 = (gh_ushort)iVar6;
      }
      else {
        iVar6 = iVar5 + -0x40;
        if (iVar6 < 0) {
          iVar6 = 0;
        }
        iVar1 = iVar6 * 3;
        if (iVar1 < 0) {
          iVar1 = iVar1 + 3;
        }
        iVar1 = iVar1 >> 2;
        if (0x1f < iVar1) {
          iVar1 = 0x1f;
        }
        uVar7 = (gh_ushort)iVar1;
        iVar1 = iVar6;
        if (iVar6 < 0) {
          iVar1 = iVar6 + 3;
        }
        uVar2 = iVar1 >> 2;
        if (iVar6 < 0) {
          iVar6 = iVar6 + 3;
        }
        uVar3 = iVar6 >> 2;
        if (0x1f < (int)uVar2) {
          uVar2 = 0x1f;
        }
      }
      *puVar8 = (gh_ushort)((uVar2 & 0x1f) << 10) | (gh_ushort)((uVar3 & 0x1f) << 5) | uVar7 & 0x1f |
                0x8000;
      puVar8 = puVar8 + 1;
      iVar5 = iVar5 + 1;
      uVar4 = uVar4 + 3;
    } while (0x7f >= iVar5);
    puVar10 = puVar10 + 0x80;
    iVar9 = iVar9 + 1;
  } while (iVar9 <= (int)(gh_uint)(0x7f < iVar5));
  return;
}

/* X1BTL226 0x060616C8: LIB, 2 files */
LIB(X1BTL226, 0x060616C8) void s2_btl226_060616C8(int *param_1,int param_2)
{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  gh_uint uVar6;
  int a1;
  int iVar7;
  gh_bool bVar8;
  int iVar9;
  int iStack_24;
  
  a1 = param_1[8];
  iVar7 = param_1[9];
  if (param_2 == 0) {
    iVar9 = a1 * iVar7;
    iVar3 = 0;
    bVar8 = iVar9 < 1;
    if (!bVar8) {
      iVar5 = 0;
      do {
        iVar4 = iVar3 * 4;
        iVar3 = iVar3 + 1;
        iVar2 = *param_1;
        iVar1 = s1st___sdivsi3(iVar5,iVar9);
        *(short *)(iVar2 + iVar4) = (short)iVar1;
        *(gh_undefined2 *)(*param_1 + iVar4 + 2) = 0;
        iVar5 = iVar5 + 0x1000;
      } while (iVar3 < iVar9);
      bVar8 = a1 * iVar7 < 1;
    }
    iVar9 = 0;
    if (!bVar8) {
      do {
        iVar3 = iVar9 * 4;
        *(gh_word *)(iVar3 + param_1[5]) = 0xff;
        *(gh_word *)(param_1[5] + iVar3 + 2) = 0x80;
        if (iVar9 < a1) {
          *(gh_undefined2 *)(param_1[5] + iVar3 + 2) = 0x28;
          *(gh_undefined2 *)(iVar3 + param_1[5]) = 0x28;
        }
        if (a1 * (iVar7 + -1) <= iVar9) {
          *(gh_undefined2 *)(param_1[5] + iVar3 + 2) = 0x28;
          *(gh_word *)(iVar3 + param_1[5]) = 0xf0;
        }
        iVar9 = iVar9 + 1;
      } while (iVar9 < a1 * iVar7);
    }
  }
  else {
    iStack_24 = 0;
    do {
      iVar9 = s1st_rand16();
      iVar3 = s1st___sdivsi3(iVar9,a1);
      iVar5 = a1 * (iVar7 + -1);
      uVar6 = (iVar9 - iVar3 * a1) + iVar5;
      iVar9 = s1st_rand16();
      *(gh_ushort *)(uVar6 * 4 + *param_1 + 2) = ((gh_ushort)iVar9 & 0x1f) * 0x80 - 0x7c0;
      iVar9 = s1st_rand16();
      *(gh_ushort *)((uVar6 ^ 1) * 4 + *param_1 + 2) = ((gh_ushort)iVar9 & 0x1f) * 0x80 - 0x7c0;
      iVar9 = s1st_rand16();
      iVar3 = s1st___sdivsi3(iVar9,a1);
      uVar6 = (iVar9 - iVar3 * a1) + iVar5;
      iVar9 = s1st_rand16();
      *(gh_ushort *)(*param_1 + uVar6 * 4) = ((gh_ushort)iVar9 & 0xf) * 0x40 + 0x1080;
      iVar9 = s1st_rand16();
      *(gh_ushort *)(*param_1 + (uVar6 ^ 1) * 4) = ((gh_ushort)iVar9 & 0xf) * 0x40 + 0x1080;
      iVar9 = param_2 * 2;
      iVar3 = s1st___sdivsi3(iVar9,a1);
      uVar6 = (iVar9 - iVar3 * a1) + iVar5;
      iVar9 = s1st_rand16();
      *(gh_ushort *)(*param_1 + uVar6 * 4) = ((gh_ushort)iVar9 & 0xf) * 0x40 + 0x1080;
      iVar9 = s1st_rand16();
      *(gh_ushort *)(*param_1 + (uVar6 ^ 1) * 4) = ((gh_ushort)iVar9 & 0xf) * 0x40 + 0x1080;
      iStack_24 = iStack_24 + 1;
    } while (iStack_24 < 1);
  }
  return;
}

/* X1BTL226 0x060618C0: LIB, 2 files */
LIBSYM(X1BTL226, 0x06064964) extern u8 s2s_btl226_06064964[];
LIBSYM(X1BTL226, 0x0606498C) extern u8 s2s_btl226_0606498C[];
LIBSYM(X1BTL226, 0x06064A7C) extern u8 s2s_btl226_06064A7C[];
LIBSYM(X1BTL226, 0x0606653C) extern u8 s2s_btl226_0606653C[];
LIB(X1BTL226, 0x060618C0) void s2_btl226_060618C0(void)
{
  int iVar1;
  gh_dword a1;
  int iVar2;
  int iVar3;
  
  iVar2 = 0;
  s2_btl226_060615D4();
  ((s32 (*)())FN1ST(0x06015174))(0x11,((u32)((u32)&s2s_btl226_06064964)),((u32)(&s2_btl226_060616C8)),1);
  iVar3 = 0;
  do {
    ((s32 (*)())FN1ST(0x060152A0))(0x22,iVar3 + ((u32)((u32)&s2s_btl226_0606498C)),0);
    iVar1 = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)*(gh_undefined2 *)(iVar2 * 2 + ((u32)((u32)&s2s_btl226_06064A7C)))));
    *(int *)((int)&(*(volatile u32 *)((u32)((u32)&s2s_btl226_0606498C + 0x30))) + iVar3) = iVar1;
    iVar2 = iVar2 + 1;
    iVar3 = iVar3 + 0x3c;
  } while (iVar2 < 3);
  iVar2 = 0;
  a1 = ((u32)((u32)&s2s_btl226_0606653C));
  do {
    *(gh_undefined4 *)(a1 + 0x10) = 3;
    *(gh_undefined4 *)(a1 + 0x14) = 1;
    ((s32 (*)())FN1ST(0x060152A0))(0x33,a1,0);
    iVar2 = iVar2 + 1;
    a1 = a1 + 0x18;
  } while (iVar2 < 4);
  (*(volatile u32 *)((u32)((u32)&s2s_btl226_0606653C))) = ((s32 (*)())FN1ST(0x06013BEC))(0x15);
  (*(volatile u32 *)((u32)((u32)&s2s_btl226_0606653C + 0x4))) = ((s32 (*)())FN1ST(0x06013BEC))(0x1c);
  (*(volatile u32 *)((u32)((u32)&s2s_btl226_0606653C + 0x8))) = ((s32 (*)())FN1ST(0x06013BEC))(0xc);
  (*(volatile u32 *)((u32)((u32)&s2s_btl226_0606653C + 0xC))) = 0x400;
  (*(volatile u32 *)((u32)((u32)&s2s_btl226_0606653C + 0x18))) = ((s32 (*)())FN1ST(0x06013BEC))(0x16);
  (*(volatile u32 *)((u32)((u32)&s2s_btl226_0606653C + 0x1C))) = ((s32 (*)())FN1ST(0x06013BEC))(0x1a);
  (*(volatile u32 *)((u32)((u32)&s2s_btl226_0606653C + 0x20))) = ((s32 (*)())FN1ST(0x06013BEC))(0xd);
  (*(volatile u32 *)((u32)((u32)&s2s_btl226_0606653C + 0x24))) = 0x200;
  (*(volatile u32 *)((u32)((u32)&s2s_btl226_0606653C + 0x30))) = ((s32 (*)())FN1ST(0x06013BEC))(0x17);
  (*(volatile u32 *)((u32)((u32)&s2s_btl226_0606653C + 0x30))) = (*(volatile u32 *)((u32)((u32)&s2s_btl226_0606653C + 0x30))) + 0x1000;
  (*(volatile u32 *)((u32)((u32)&s2s_btl226_0606653C + 0x34))) = ((s32 (*)())FN1ST(0x06013BEC))(0x1b);
  (*(volatile u32 *)((u32)((u32)&s2s_btl226_0606653C + 0x38))) = ((s32 (*)())FN1ST(0x06013BEC))(0xe);
  (*(volatile u32 *)((u32)((u32)&s2s_btl226_0606653C + 0x38))) = (*(volatile u32 *)((u32)((u32)&s2s_btl226_0606653C + 0x38))) + 0x1000;
  (*(volatile u32 *)((u32)((u32)&s2s_btl226_0606653C + 0x3C))) = 0x800;
  (*(volatile u32 *)((u32)((u32)&s2s_btl226_0606653C + 0x48))) = ((s32 (*)())FN1ST(0x06013BEC))(0x18);
  (*(volatile u32 *)((u32)((u32)&s2s_btl226_0606653C + 0x48))) = (*(volatile u32 *)((u32)((u32)&s2s_btl226_0606653C + 0x48))) + 0x800;
  (*(volatile u32 *)((u32)((u32)&s2s_btl226_0606653C + 0x4C))) = ((s32 (*)())FN1ST(0x06013BEC))(0x1c);
  iVar2 = ((s32 (*)())FN1ST(0x06013BEC))(0x11);
  (*(volatile u32 *)((u32)((u32)&s2s_btl226_0606653C + 0x50))) = iVar2 + 0x800;
  (*(volatile u32 *)((u32)((u32)&s2s_btl226_0606653C + 0x54))) = 0x400;
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTL49 ---- */
extern int s2_btl49_0605E628(gh_undefined4 param_1,gh_undefined4 param_2,int param_3,int param_4);
extern int s2_btl49_0605E670(gh_undefined4 param_1,gh_undefined4 param_2,int param_3,int param_4);
/* X1BTL49 0x0605E628: LIB, 2 files */
LIB(X1BTL49, 0x0605E628) int s2_btl49_0605E628(gh_undefined4 param_1,gh_undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  
  x002_cutscene_begin();
  x002_flag_clear(0x141);
  (*(volatile u32 *)0x06023B04) = 0x9a9;
  x012_e19(-1,0x80,param_3,param_4);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* X1BTL49 0x0605E670: LIB, 2 files */
LIB(X1BTL49, 0x0605E670) int s2_btl49_0605E670(gh_undefined4 param_1,gh_undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  
  x002_cutscene_begin();
  x002_flag_clear(0x141);
  (*(volatile u32 *)0x06023B04) = 0x9a8;
  x012_e19(-1,0x80,param_3,param_4);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTL47 ---- */
extern int s2_btl47_0605E1FC(gh_undefined4 param_1,gh_undefined4 param_2,int param_3,int param_4,int param_5);
/* X1BTL47 0x0605E1FC: LIB, 2 files */
LIBSYM(X1BTL47, 0x06061F54) extern u8 s2s_btl47_06061F54[];
LIB(X1BTL47, 0x0605E1FC) int s2_btl47_0605E1FC(gh_undefined4 param_1,gh_undefined4 param_2,int param_3,int param_4,int param_5)
{
  int iVar1;
  gh_dword a1;
  int in_pr;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  a1 = ((u32)((u32)&s2s_btl47_06061F54));
  x012_path_dirs(0x14,((u32)((u32)&s2s_btl47_06061F54)),param_3,param_4);
  s1st_sound_cmd(0x20c);
  x012_cost_fill(10,a1,param_3,param_4);
  *(gh_undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTL51B ---- */
extern void s2_btl51b_0605E404(void);
/* X1BTL51B 0x0605E404: LIB, 2 files */
LIBSYM(X1BTL51B, 0x0605F344) extern u8 s2s_btl51b_0605F344[];
LIBSYM(X1BTL51B, 0x06061CAC) extern u8 s2s_btl51b_06061CAC[];
LIB(X1BTL51B, 0x0605E404) void s2_btl51b_0605E404(void)
{
  u32 pipe_frame[15];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  short sVar2;
  gh_uint uVar3;
  short sVar4;
  short *psVar5;
  
  psVar5 = ((short *)((u8 *)pipe_frame + 0x0));
  ((short *)((u8 *)pipe_frame + 0x0))[0] = 0x4002;
  ((short *)((u8 *)pipe_frame + 0x0))[1] = 0x4003;
  ((short *)((u8 *)pipe_frame + 0x0))[2] = 0x4004;
  ((short *)((u8 *)pipe_frame + 0x0))[3] = 0x4005;
  ((short *)((u8 *)pipe_frame + 0x0))[4] = 0x4006;
  ((short *)((u8 *)pipe_frame + 0x0))[5] = 0x4007;
  ((short *)((u8 *)pipe_frame + 0x0))[6] = 0x4008;
  ((short *)((u8 *)pipe_frame + 0x0))[7] = 0x4009;
  ((short *)((u8 *)pipe_frame + 0x0))[8] = 0x400a;
  ((short *)((u8 *)pipe_frame + 0x0))[9] = 0x400b;
  ((short *)((u8 *)pipe_frame + 0x0))[10] = 0x400c;
  ((short *)((u8 *)pipe_frame + 0x0))[0xb] = 0x400d;
  ((short *)((u8 *)pipe_frame + 0x0))[0xc] = 0xffff;
  uVar3 = 0;
  sVar4 = 0;
  do {
    iVar1 = ((s32 (*)())((u32)&s2s_btl51b_0605F344))((int)*psVar5);
    sVar2 = (short)((int)uVar3 >> 0x1f);
    if ((int)uVar3 < 6) {
      sVar2 = (short)uVar3 +
              ((short)((int)uVar3 / 3) + sVar2 + (gh_ushort)((uVar3 & 0x80000000) != 0)) * -3;
    }
    else {
      sVar2 = (short)uVar3 +
              ((short)((int)uVar3 / 3) + sVar2 + (gh_ushort)((uVar3 & 0x80000000) != 0)) * -3 + 3;
    }
    *(short *)(iVar1 + 0x66) = sVar2 * 0x20;
    *(short *)(iVar1 + 6) = sVar4;
    *(short *)(iVar1 + 10) = sVar4;
    sVar4 = sVar4 + 0x1555;
    uVar3 = uVar3 + 1;
    psVar5 = psVar5 + 1;
  } while ((int)uVar3 < 0xc);
  (*(volatile u16 *)((u32)((u32)&s2s_btl51b_06061CAC))) = 0xfff;
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTL52 ---- */
extern void s2_btl52_06061B78(void);
extern void s2_btl52_0606334C(int param_1);
/* X1BTL52 0x06061B78: LIB, 2 files */
LIBSYM(X1BTL52, 0x06066200) extern u8 s2s_btl52_06066200[];
LIBSYM(X1BTL52, 0x060662F0) extern u8 s2s_btl52_060662F0[];
LIB(X1BTL52, 0x06061B78) void s2_btl52_06061B78(void)
{
  short sVar1;
  short sVar2;
  gh_uint uVar3;
  gh_byte *pbVar4;
  gh_uint uVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  
  iVar7 = 0;
  uVar5 = (gh_uint)(*(volatile u16 *)((u32)((u32)&s2s_btl52_06066200)));
  iVar6 = (*(volatile u32 *)((u32)((u32)&s2s_btl52_060662F0)));
  if (uVar5 != 0) {
    do {
      iVar8 = 0;
      do {
        uVar3 = *(gh_uint *)(iVar6 + iVar8 * 4) & 0x7fffffff;
        sVar1 = (short)*(gh_undefined4 *)(uVar3 + 0xc);
        sVar2 = 0;
        if (0 < sVar1) {
          pbVar4 = (gh_byte *)(*(int *)(uVar3 + 0x10) + 1);
          do {
            sVar2 = sVar2 + 1;
            *pbVar4 = *pbVar4 | 8;
            pbVar4 = pbVar4 + 0xc;
          } while (sVar2 < sVar1);
        }
        iVar8 = (int)(short)((short)iVar8 + 1);
      } while (iVar8 < 8);
      iVar7 = (int)(short)((short)iVar7 + 1);
      iVar6 = iVar6 + 0x3c;
    } while (iVar7 < (int)uVar5);
  }
  return;
}

/* X1BTL52 0x0606334C: LIB, 2 files */
LIBSYM(X1BTL52, 0x06066BF0) extern u8 s2s_btl52_06066BF0[];
LIBSYM(X1BTL52, 0x06066CB0) extern u8 s2s_btl52_06066CB0[];
LIB(X1BTL52, 0x0606334C) void s2_btl52_0606334C(int param_1)
{
  u32 pipe_frame[13];   /* the stack locals at Ghidra's offsets */
  gh_ushort uVar1;
  short sVar2;
  int iVar3;
  gh_undefined4 *puVar4;
  int a0;
  
  a0 = 0;
  iVar3 = 0;
  puVar4 = (gh_undefined4 *)((u32)((u32)&s2s_btl52_06066BF0));
  do {
    iVar3 = iVar3 + 1;
    ((s32 (*)())0x06015620)();
    ((s32 (*)())0x0601568A)(0);
    ((s32 (*)())FN1ST(0x06009B54))(a0);
    s1st_slCalcPoint(0,param_1 << 0x10,0,(int)&(*(gh_undefined4 *)((u8 *)pipe_frame + 0x0)));
    ((s32 (*)())0x06015650)();
    a0 = (int)(short)((short)a0 + 0x1000);
    *puVar4 = (*(gh_undefined4 *)((u8 *)pipe_frame + 0x0));
    puVar4[1] = (*(gh_undefined4 *)((u8 *)pipe_frame + 0x4));
    puVar4[2] = (*(gh_undefined4 *)((u8 *)pipe_frame + 0x8));
    puVar4 = puVar4 + 3;
  } while (iVar3 < 0x10);
  iVar3 = 0;
  uVar1 = 2;
  sVar2 = 1;
  puVar4 = (gh_undefined4 *)((u32)((u32)&s2s_btl52_06066CB0));
  do {
    *puVar4 = 0;
    puVar4[1] = 0;
    puVar4[2] = 0x10000;
    *(short *)(puVar4 + 3) = (short)iVar3 * 2;
    *(short *)((int)puVar4 + 0xe) = sVar2;
    *(gh_ushort *)(puVar4 + 4) = uVar1 & 0xf;
    *(short *)((int)puVar4 + 0x12) = sVar2;
    uVar1 = uVar1 + 2;
    sVar2 = sVar2 + 2;
    iVar3 = iVar3 + 1;
    puVar4 = puVar4 + 5;
  } while (iVar3 < 8);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1CHIKA ---- */
extern int s2_chika_060615F4(void);
/* X1CHIKA 0x060615F4: LIB, 7 files */
LIBSYM(X1CHIKA, 0x06061648) extern u8 s2s_chika_06061648[];
LIBSYM(X1CHIKA, 0x06063184) extern u8 s2s_chika_06063184[];
LIBSYM(X1CHIKA, 0x06063188) extern u8 s2s_chika_06063188[];
LIB(X1CHIKA, 0x060615F4) int s2_chika_060615F4(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)((u32)((u32)&s2s_chika_06063184))) = x022_camera_obj();
  (*(volatile u32 *)((u32)((u32)&s2s_chika_06063188))) = x022_actor_get(0x14);
  x002_cutscene_end();
  iVar1 = s1st_task_add(((u32)((u32)&s2s_chika_06061648)),0x100);
  return iVar1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1DUIN2 ---- */
extern __attribute__((optimize("no-tree-switch-conversion", "no-jump-tables"))) void s2_duin2_0605E768(void);
/* X1DUIN2 0x0605E768: LIB, 3 files */
LIBSYM(X1DUIN2, 0x0606226C) extern u8 s2s_duin2_0606226C[];
LIBSYM(X1DUIN2, 0x0606226E) extern u8 s2s_duin2_0606226E[];
LIBSYM(X1DUIN2, 0x06062270) extern u8 s2s_duin2_06062270[];
LIBSYM(X1DUIN2, 0x06062272) extern u8 s2s_duin2_06062272[];
LIBSYM(X1DUIN2, 0x06062274) extern u8 s2s_duin2_06062274[];
LIBSYM(X1DUIN2, 0x06062275) extern u8 s2s_duin2_06062275[];
LIBSYM(X1DUIN2, 0x06062278) extern u8 s2s_duin2_06062278[];
LIBSYM(X1DUIN2, 0x06062279) extern u8 s2s_duin2_06062279[];
LIBSYM(X1DUIN2, 0x0606227C) extern u8 s2s_duin2_0606227C[];
LIBSYM(X1DUIN2, 0x0606227D) extern u8 s2s_duin2_0606227D[];
LIB(X1DUIN2, 0x0605E768) __attribute__((optimize("no-tree-switch-conversion", "no-jump-tables"))) void s2_duin2_0605E768(void)
{
  short sVar1;
  gh_undefined1 *puVar2;
  char cVar3;
  char *pcVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  iVar5 = 0;
  puVar2 = (gh_undefined1 *)((u32)((u32)&s2s_duin2_06062274));
  do {
    *puVar2 = 0;
    iVar5 = iVar5 + 1;
    puVar2 = puVar2 + 1;
  } while (iVar5 < 0x10);
  switch(*(gh_undefined2 *)((*(volatile u32 *)0x0602A054) + 0x12)) {
  case 1:
    puVar2 = (gh_undefined1 *)((u32)((u32)&s2s_duin2_0606227C));
    break;
  case 2:
    puVar2 = (gh_undefined1 *)((u32)((u32)&s2s_duin2_06062278));
    break;
  case 3:
    puVar2 = (gh_undefined1 *)((u32)((u32)&s2s_duin2_06062274));
    break;
  case 4:
    puVar2 = (gh_undefined1 *)((u32)((u32)&s2s_duin2_06062275));
    break;
  case 5:
    puVar2 = (gh_undefined1 *)((u32)((u32)&s2s_duin2_06062279));
    break;
  case 6:
    puVar2 = (gh_undefined1 *)((u32)((u32)&s2s_duin2_0606227D));
    break;
  default:
    iVar5 = 0;
    puVar2 = (gh_undefined1 *)((u32)((u32)&s2s_duin2_06062274));
    do {
      *puVar2 = 1;
      iVar5 = iVar5 + 1;
      puVar2 = puVar2 + 1;
    } while (iVar5 < 0x10);
    goto LAB_0605e7e0;
  }
  *puVar2 = 1;
LAB_0605e7e0:
  (*(volatile s16 *)((u32)((u32)&s2s_duin2_06062270))) = 4;
  (*(volatile s16 *)((u32)((u32)&s2s_duin2_0606226C))) = 4;
  (*(volatile s16 *)((u32)((u32)&s2s_duin2_06062272))) = -1;
  (*(volatile s16 *)((u32)((u32)&s2s_duin2_0606226E))) = -1;
  iVar5 = 0;
  do {
    iVar7 = 0;
    do {
      iVar6 = iVar5 * 4 + iVar7;
      pcVar4 = (char *)(iVar6 + ((u32)((u32)&s2s_duin2_06062274)));
      if (*pcVar4 == '\0') {
        cVar3 = -0x34;
      }
      else {
        if (iVar7 < (*(volatile s16 *)((u32)((u32)&s2s_duin2_0606226C)))) {
          (*(volatile s16 *)((u32)((u32)&s2s_duin2_0606226C))) = (short)iVar7;
        }
        if ((short)(*(volatile s16 *)((u32)((u32)&s2s_duin2_0606226E))) < iVar7) {
          (*(volatile s16 *)((u32)((u32)&s2s_duin2_0606226E))) = (short)iVar7;
        }
        if (iVar5 < (*(volatile s16 *)((u32)((u32)&s2s_duin2_06062270)))) {
          (*(volatile s16 *)((u32)((u32)&s2s_duin2_06062270))) = (short)iVar5;
        }
        if ((short)(*(volatile s16 *)((u32)((u32)&s2s_duin2_06062272))) < iVar5) {
          (*(volatile s16 *)((u32)((u32)&s2s_duin2_06062272))) = (short)iVar5;
        }
        cVar3 = (char)iVar6 * '\x04' + -0x40;
      }
      iVar7 = iVar7 + 1;
      *pcVar4 = cVar3;
    } while (iVar7 < 4);
    iVar5 = iVar5 + 1;
  } while (iVar5 < 4);
  if ((*(volatile s16 *)((u32)((u32)&s2s_duin2_0606226C))) == 4) {
    (*(volatile s16 *)((u32)((u32)&s2s_duin2_06062270))) = 0;
    (*(volatile s16 *)((u32)((u32)&s2s_duin2_0606226C))) = 0;
    (*(volatile s16 *)((u32)((u32)&s2s_duin2_06062272))) = 0x800;
    (*(volatile s16 *)((u32)((u32)&s2s_duin2_0606226E))) = 0x800;
  }
  else {
    (*(volatile s16 *)((u32)((u32)&s2s_duin2_0606226C))) = (*(volatile s16 *)((u32)((u32)&s2s_duin2_0606226C))) * 0x200;
    (*(volatile s16 *)((u32)((u32)&s2s_duin2_0606226E))) = ((*(volatile s16 *)((u32)((u32)&s2s_duin2_0606226E))) + 1) * 0x200;
    sVar1 = 3 - (*(volatile s16 *)((u32)((u32)&s2s_duin2_06062272)));
    (*(volatile s16 *)((u32)((u32)&s2s_duin2_06062272))) = (4 - (*(volatile s16 *)((u32)((u32)&s2s_duin2_06062270)))) * 0x200;
    (*(volatile s16 *)((u32)((u32)&s2s_duin2_06062270))) = sVar1 * 0x200;
    ((s32 (*)())FN1ST(0x0600CE84))(((u32)((u32)&s2s_duin2_06062274)));
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1ELBECH ---- */
extern gh_undefined4 s2_elbech_0605F158(void);
/* X1ELBECH 0x0605F158: LIB, 2 files */
LIBSYM(X1ELBECH, 0x0605FB1C) extern u8 s2s_elbech_0605FB1C[];
LIBSYM(X1ELBECH, 0x0605FB9C) extern u8 s2s_elbech_0605FB9C[];
LIBSYM(X1ELBECH, 0x06060738) extern u8 s2s_elbech_06060738[];
LIBSYM(X1ELBECH, 0x0606152C) extern u8 s2s_elbech_0606152C[];
LIBSYM(X1ELBECH, 0x06062430) extern u8 s2s_elbech_06062430[];
LIBSYM(X1ELBECH, 0x06062434) extern u8 s2s_elbech_06062434[];
LIBSYM(X1ELBECH, 0x06062438) extern u8 s2s_elbech_06062438[];
LIB(X1ELBECH, 0x0605F158) gh_undefined4 s2_elbech_0605F158(void)
{
  gh_undefined4 uVar1;
  
  (*(gh_byte *volatile *)((u32)((u32)&s2s_elbech_06062438))) = (gh_byte *)*(*(u32 *volatile *)0x00290000);
  if ((*(*(gh_byte *volatile *)((u32)((u32)&s2s_elbech_06062438))) & 2) == 0) {
    (*(volatile u32 *)((u32)((u32)&s2s_elbech_06062434))) = 0x29210c;
    (*(volatile u16 *)((u32)((u32)&s2s_elbech_06062430))) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)((u32)((u32)&s2s_elbech_06062434))) = 0x60a000c;
    (*(volatile u16 *)((u32)((u32)&s2s_elbech_06062430))) = (*(volatile s16 *)0x060A0008);
  }
  ((s32 (*)())((u32)&s2s_elbech_0605FB1C))();
  ((s32 (*)())((u32)&s2s_elbech_0605FB9C))(((u32)((u32)&s2s_elbech_0606152C)));
  uVar1 = ((s32 (*)())((u32)&s2s_elbech_06060738))();
  return uVar1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1DUIN1 ---- */
extern void s2_duin1_0605E330(void);
extern void s2_duin1_0605E370(void);
extern void s2_duin1_0605E3B0(void);
extern void s2_duin1_06061380(int param_1,gh_dword param_2);
extern void s2_duin1_06061438(gh_uint param_1,short param_2,short param_3);
extern void s2_duin1_06061624(gh_undefined4 param_1,gh_undefined4 param_2,gh_undefined4 param_3,gh_undefined4 param_4, gh_dword param_5);
extern int s2_duin1_06061724(int param_1);
/* X1DUIN1 0x0605E330: LIB, 7 files */
LIB(X1DUIN1, 0x0605E330) void s2_duin1_0605E330(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  s2_duin1_06061380(3,0xffffffff);
  x002_cutscene_end();
  return;
}

/* X1DUIN1 0x0605E370: LIB, 7 files */
LIB(X1DUIN1, 0x0605E370) void s2_duin1_0605E370(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  s2_duin1_06061380(4,0xffffffff);
  x002_cutscene_end();
  return;
}

/* X1DUIN1 0x0605E3B0: LIB, 7 files */
LIB(X1DUIN1, 0x0605E3B0) void s2_duin1_0605E3B0(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  s2_duin1_06061380(5,0xffffffff);
  x002_cutscene_end();
  return;
}

/* X1DUIN1 0x06061380: LIB, 2 files */
LIB(X1DUIN1, 0x06061380) void s2_duin1_06061380(int param_1,gh_dword param_2)
{
  gh_uint uVar1;
  int iVar2;
  
  if (param_2 == 0xffffffff) {
    uVar1 = s1st_rand16();
    iVar2 = uVar1 + ((int)uVar1 / 0xc + ((int)uVar1 >> 0x1f) + (gh_uint)((uVar1 & 0x80000000) != 0)) *
                    -0xc;
    if (iVar2 < 10) {
      param_2 = iVar2 + 0xa48;
    }
    else {
      param_2 = 0x908;
    }
  }
  x002_flag_set(param_1 + 0x2c0);
  s1st_sound_cmd(0x24e);
  x022_wait(0xc);
  (*(volatile u32 *)0x06023B04) = param_2;
  x022_say(-1,0x80);
  x002_flag_clear(param_1 + 0x2c0);
  s1st_sound_cmd(0x20e);
  x002_flag_clear(0x141);
  return;
}

/* X1DUIN1 0x06061438: LIB, 2 files */
LIB(X1DUIN1, 0x06061438) void s2_duin1_06061438(gh_uint param_1,short param_2,short param_3)
{
  gh_undefined1 uVar1;
  int a0;
  int iVar2;
  int iVar3;
  
  a0 = (int)param_2;
  uVar1 = *(gh_undefined1 *)((*(volatile u32 *)0x0602A054) + 0x100);
  iVar2 = x002_flag_test((s16)(a0));
  if (iVar2 == 0) {
    s1st_sound_cmd(0x108);
    x003_msg_arg_set((u8)((int)uVar1),1);
    x003_msg_arg_set(param_1 & 0xfff,5);
    x003_msg_window(0xa47,0xa0,0x90,1);
    iVar2 = (*(volatile u32 *)0x0602A054);
    iVar3 = *(int *)((*(volatile u32 *)0x0602A054) + 0xc) + (param_1 & 0xffff);
    *(int *)((*(volatile u32 *)0x0602A054) + 0xc) = iVar3;
    if (iVar3 < 0) {
      *(gh_undefined4 *)(iVar2 + 0xc) = 0;
    }
    if ((int)999999 < *(int *)((*(volatile u32 *)0x0602A054) + 0xc)) {
      *(gh_dword *)((*(volatile u32 *)0x0602A054) + 0xc) = 999999;
    }
    if (a0 != -1) {
      x002_flag_set(a0);
    }
  }
  else {
    x003_msg_window((int)param_3 + 0xa46,0xa0,0x90,1);
  }
  return;
}

/* X1DUIN1 0x06061624: LIB, 2 files */
LIBSYM(X1DUIN1, 0x060603C8) extern u8 s2s_duin1_060603C8[];
LIBSYM(X1DUIN1, 0x06060444) extern u8 s2s_duin1_06060444[];
LIBSYM(X1DUIN1, 0x06061F88) extern u8 s2s_duin1_06061F88[];
LIBSYM(X1DUIN1, 0x06062DB4) extern u8 s2s_duin1_06062DB4[];
LIB(X1DUIN1, 0x06061624) void s2_duin1_06061624(gh_undefined4 param_1,gh_undefined4 param_2,gh_undefined4 param_3,gh_undefined4 param_4, gh_dword param_5)
{
  gh_uint uVar1;
  int iVar2;
  
  if (param_5 == 0xffffffff) {
    uVar1 = s1st_rand16();
    iVar2 = uVar1 + ((int)uVar1 / 0xb + ((int)uVar1 >> 0x1f) + (gh_uint)((uVar1 & 0x80000000) != 0)) *
                    -0xb;
    if (iVar2 < 10) {
      param_5 = iVar2 + 0xa48;
    }
    else {
      param_5 = 0x908;
    }
  }
  (*(volatile u32 *)((u32)((u32)&s2s_duin1_06061F88))) = 0;
  s1st_task_add(((u32)((u32)&s2s_duin1_06060444)),0x100);
  (*(volatile u32 *)((u32)((u32)&s2s_duin1_06062DB4))) = param_2;
  (*(volatile u32 *)((u32)((u32)&s2s_duin1_06062DB4 + 0x4))) = param_3;
  (*(volatile u32 *)((u32)((u32)&s2s_duin1_06062DB4 + 0x8))) = param_4;
  ((s32 (*)())((u32)&s2s_duin1_060603C8))(((u32)((u32)&s2s_duin1_06062DB4)));
  s1st_sound_cmd(0x207);
  x022_wait(0xc);
  (*(volatile u32 *)0x06023B04) = param_5;
  x022_say(-1,0x80);
  (*(volatile u32 *)((u32)((u32)&s2s_duin1_06062DB4 + 0x4))) = param_4;
  (*(volatile u32 *)((u32)((u32)&s2s_duin1_06062DB4 + 0x8))) = param_3;
  ((s32 (*)())((u32)&s2s_duin1_060603C8))(((u32)((u32)&s2s_duin1_06062DB4)));
  x002_flag_clear(0x141);
  x022_wait(3);
  s1st_sound_cmd(0x216);
  s1st_task_remove(((u32)((u32)&s2s_duin1_06060444)));
  return;
}

/* X1DUIN1 0x06061724: LIB, 2 files */
LIBSYM(X1DUIN1, 0x06062DC8) extern u8 s2s_duin1_06062DC8[];
LIB(X1DUIN1, 0x06061724) int s2_duin1_06061724(int param_1)
{
  gh_uint uVar1;
  int iVar2;
  
  if (param_1 == -1) {
    uVar1 = s1st_rand16();
    param_1 = *(int *)(uVar1 * 4 +
                       ((int)uVar1 / 3 + ((int)uVar1 >> 0x1f) + (gh_uint)((uVar1 & 0x80000000) != 0)) *
                       -0xc + ((u32)((u32)&s2s_duin1_06062DC8))) + 0xa46;
  }
  (*(volatile u32 *)0x06023B04) = param_1;
  x022_say(-1,0x80);
  iVar2 = x002_flag_clear(0x141);
  return iVar2;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1ELT ---- */
extern void s2_elt_0605F1FC(int param_1);
/* X1ELT 0x0605F1FC: LIB, 2 files */
LIBSYM(X1ELT, 0x06061E34) extern u8 s2s_elt_06061E34[];
LIBSYM(X1ELT, 0x06061E38) extern u8 s2s_elt_06061E38[];
LIB(X1ELT, 0x0605F1FC) void s2_elt_0605F1FC(int param_1)
{
  int iVar1;
  gh_undefined2 *puVar2;
  
  if ((*(volatile s32 *)((u32)((u32)&s2s_elt_06061E38))) < 0xa0) {
    iVar1 = ((s32 (*)())FN1ST(0x060057E0))((int)(*(volatile s16 *)((u32)((u32)&s2s_elt_06061E34))));
    puVar2 = (gh_undefined2 *)(param_1 + 6);
    iVar1 = s1st___sdivsi3(iVar1,(*(volatile s32 *)((u32)((u32)&s2s_elt_06061E38))));
    *puVar2 = (short)iVar1;
  }
  else {
    *(gh_undefined2 *)(param_1 + 6) = 0;
  }
  (*(volatile s16 *)((u32)((u32)&s2s_elt_06061E34))) = (*(volatile s16 *)((u32)((u32)&s2s_elt_06061E34))) + 0x800;
  if ((*(volatile s16 *)((u32)((u32)&s2s_elt_06061E34))) == 0) {
    (*(volatile s32 *)((u32)((u32)&s2s_elt_06061E38))) = (*(volatile s32 *)((u32)((u32)&s2s_elt_06061E38))) + 0x10;
    if ((*(volatile s32 *)((u32)((u32)&s2s_elt_06061E38))) == 0x100) {
      (*(volatile s32 *)((u32)((u32)&s2s_elt_06061E38))) = 0x40;
    }
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1EV210 ---- */
extern void s2_ev210_0605FB94(void);
extern void s2_ev210_06062874(void);
/* X1EV210 0x0605FB94: LIB, 2 files */
LIBSYM(X1EV210, 0x0605FCE8) extern u8 s2s_ev210_0605FCE8[];
LIBSYM(X1EV210, 0x06060660) extern u8 s2s_ev210_06060660[];
LIBSYM(X1EV210, 0x060606E0) extern u8 s2s_ev210_060606E0[];
LIBSYM(X1EV210, 0x06060C28) extern u8 s2s_ev210_06060C28[];
LIBSYM(X1EV210, 0x06060D24) extern u8 s2s_ev210_06060D24[];
LIBSYM(X1EV210, 0x06061674) extern u8 s2s_ev210_06061674[];
LIBSYM(X1EV210, 0x0606313C) extern u8 s2s_ev210_0606313C[];
LIBSYM(X1EV210, 0x06063154) extern u8 s2s_ev210_06063154[];
LIBSYM(X1EV210, 0x06065400) extern u8 s2s_ev210_06065400[];
LIBSYM(X1EV210, 0x06065404) extern u8 s2s_ev210_06065404[];
LIBSYM(X1EV210, 0x06065410) extern u8 s2s_ev210_06065410[];
LIBSYM(X1EV210, 0x06065490) extern u8 s2s_ev210_06065490[];
LIBSYM(X1EV210, 0x06065494) extern u8 s2s_ev210_06065494[];
LIB(X1EV210, 0x0605FB94) void s2_ev210_0605FB94(void)
{
  gh_undefined2 *puVar1;
  int iVar2;
  
  (*(char *volatile *)((u32)((u32)&s2s_ev210_06065494))) = (char *)*(*(u32 *volatile *)0x00290000);
  if ((((int)*(*(char *volatile *)((u32)((u32)&s2s_ev210_06065494))) & 2U) == 0) || (((int)*(*(char *volatile *)((u32)((u32)&s2s_ev210_06065494))) & 0x80U) != 0)) {
    (*(volatile u32 *)((u32)((u32)&s2s_ev210_06065490))) = 0x29210c;
    (*(volatile u16 *)((u32)((u32)&s2s_ev210_06065400))) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)((u32)((u32)&s2s_ev210_06065490))) = 0x60a000c;
    (*(volatile u16 *)((u32)((u32)&s2s_ev210_06065400))) = (*(volatile s16 *)0x060A0008);
  }
  ((s32 (*)())((u32)&s2s_ev210_06060660))();
  ((s32 (*)())((u32)&s2s_ev210_060606E0))(((u32)((u32)&s2s_ev210_0606313C)));
  ((s32 (*)())((u32)&s2s_ev210_06060D24))();
  ((s32 (*)())0x06043D24)(((u32)((u32)&s2s_ev210_06063154)));
  ((s32 (*)())((u32)&s2s_ev210_06060C28))(0x41,0x200000);
  iVar2 = 0;
  puVar1 = (gh_undefined2 *)((u32)((u32)&s2s_ev210_06065410));
  do {
    *puVar1 = 0;
    iVar2 = iVar2 + 1;
    puVar1 = puVar1 + 1;
  } while (iVar2 < 0x40);
  (*(volatile u32 *)((u32)((u32)&s2s_ev210_06065404))) = s1st_vdp1_slot_find_free();
  s1st_vdp1_slot_alloc((*(volatile u32 *)((u32)((u32)&s2s_ev210_06065404))),8,8,1,((u32)((u32)&s2s_ev210_06065410)),0);
  ((s32 (*)())((u32)&s2s_ev210_0605FCE8))(0x40,0x71);
  ((s32 (*)())((u32)&s2s_ev210_0605FCE8))(0x37,0x71);
  ((s32 (*)())((u32)&s2s_ev210_0605FCE8))(0x3a,0x71);
  ((s32 (*)())((u32)&s2s_ev210_0605FCE8))(0x3d,0x71);
  ((s32 (*)())((u32)&s2s_ev210_0605FCE8))(0x43,0x71);
  ((s32 (*)())((u32)&s2s_ev210_06061674))();
  return;
}

/* X1EV210 0x06062874: LIB, 2 files */
LIBSYM(X1EV210, 0x060621C8) extern u8 s2s_ev210_060621C8[];
LIBSYM(X1EV210, 0x06062394) extern u8 s2s_ev210_06062394[];
LIBSYM(X1EV210, 0x060626E4) extern u8 s2s_ev210_060626E4[];
LIBSYM(X1EV210, 0x06063F80) extern u8 s2s_ev210_06063F80[];
LIBSYM(X1EV210, 0x06063FF8) extern u8 s2s_ev210_06063FF8[];
LIBSYM(X1EV210, 0x060640A0) extern u8 s2s_ev210_060640A0[];
LIBSYM(X1EV210, 0x060640AC) extern u8 s2s_ev210_060640AC[];
LIBSYM(X1EV210, 0x060640DC) extern u8 s2s_ev210_060640DC[];
LIBSYM(X1EV210, 0x060652C8) extern u8 s2s_ev210_060652C8[];
LIBSYM(X1EV210, 0x060653E8) extern u8 s2s_ev210_060653E8[];
LIBSYM(X1EV210, 0x060653EE) extern u8 s2s_ev210_060653EE[];
LIB(X1EV210, 0x06062874) void s2_ev210_06062874(void)
{
  gh_undefined2 uVar1;
  int iVar2;
  int iVar3;
  gh_undefined2 *puVar4;
  gh_dword dVar5;
  int iVar6;
  
  iVar6 = 0;
  puVar4 = (gh_undefined2 *)((u32)((u32)&s2s_ev210_060653E8));
  do {
    iVar2 = s1st_vdp1_slot_find_free();
    *puVar4 = (short)iVar2;
    uVar1 = *puVar4;
    puVar4 = puVar4 + 1;
    s1st_vdp1_slot_alloc((u16)((int)uVar1),0x20,0x18,1,0,0x10);
    iVar6 = iVar6 + 1;
  } while (iVar6 < 6);
  (*(volatile u16 *)((u32)((u32)&s2s_ev210_060653EE))) = 0x7d;
  iVar2 = 0;
  dVar5 = ((u32)((u32)&s2s_ev210_06063FF8));
  iVar6 = 0;
  do {
    if ((iVar2 == 0) || (iVar2 == 2)) {
      ((s32 (*)())FN1ST(0x06015174))(0x11,iVar6 + ((u32)((u32)&s2s_ev210_06063F80)),((u32)((u32)&s2s_ev210_06062394)),1);
    }
    iVar3 = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)*(gh_undefined2 *)(iVar2 * 2 + ((u32)((u32)&s2s_ev210_060653E8)))));
    *(int *)(dVar5 + 0x30) = iVar3;
    ((s32 (*)())FN1ST(0x06015174))(0x22,dVar5,0,1);
    dVar5 = dVar5 + 0x3c;
    iVar2 = iVar2 + 1;
    iVar6 = iVar6 + 0x28;
  } while (iVar2 < 3);
  (*(volatile u32 *)((u32)((u32)&s2s_ev210_060640DC))) = ((s32 (*)())FN1ST(0x06013BEC))(0x7c);
  ((s32 (*)())FN1ST(0x060152A0))(0x22,((u32)((u32)&s2s_ev210_060640AC)),0);
  (*(volatile u32 *)((u32)((u32)&s2s_ev210_060640A0))) = ((s32 (*)())FN1ST(0x06013BEC))(0x7e);
  ((s32 (*)())FN1ST(0x06015174))(0x33,((u32)((u32)&s2s_ev210_060652C8)),((u32)((u32)&s2s_ev210_060626E4)),1);
  iVar6 = 1;
  dVar5 = ((u32)((u32)&s2s_ev210_060652C8));
  do {
    *(gh_undefined4 *)(dVar5 + 0x2c) = 0;
    ((s32 (*)())FN1ST(0x060152A0))(0x33,dVar5 + 0x18,0);
    iVar6 = iVar6 + 1;
    dVar5 = dVar5 + 0x18;
  } while (iVar6 < 4);
  ((s32 (*)())((u32)&s2s_ev210_060621C8))();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1ELTIN ---- */
extern void s2_eltin_0605E948(void);
extern void s2_eltin_0605EA10(void);
extern void s2_eltin_0605EB1C(void);
/* X1ELTIN 0x0605E948: LIB, 2 files */
LIBSYM(X1ELTIN, 0x06061494) extern u8 s2s_eltin_06061494[];
LIB(X1ELTIN, 0x0605E948) void s2_eltin_0605E948(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  ((s32 (*)())((u32)&s2s_eltin_06061494))(1,0x15e,0xb96);
  x002_cutscene_end();
  return;
}

/* X1ELTIN 0x0605EA10: LIB, 2 files */
LIBSYM(X1ELTIN, 0x06061494) extern u8 s2s_eltin_06061494[];
LIB(X1ELTIN, 0x0605EA10) void s2_eltin_0605EA10(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  ((s32 (*)())((u32)&s2s_eltin_06061494))(4,0x15e,0xb97);
  x002_cutscene_end();
  return;
}

/* X1ELTIN 0x0605EB1C: LIB, 2 files */
LIBSYM(X1ELTIN, 0x0605FF38) extern u8 s2s_eltin_0605FF38[];
LIBSYM(X1ELTIN, 0x0605FFD0) extern u8 s2s_eltin_0605FFD0[];
LIBSYM(X1ELTIN, 0x06060048) extern u8 s2s_eltin_06060048[];
LIBSYM(X1ELTIN, 0x06062A44) extern u8 s2s_eltin_06062A44[];
LIB(X1ELTIN, 0x0605EB1C) void s2_eltin_0605EB1C(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x202);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    ((s32 (*)())((u32)&s2s_eltin_0605FFD0))(0x156,((u32)((u32)&s2s_eltin_06062A44)));
    ((s32 (*)())((u32)&s2s_eltin_06060048))(0x156);
    iVar1 = ((s32 (*)())((u32)&s2s_eltin_0605FF38))(0x156);
    *(gh_undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x202);
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1FED63 ---- */
extern int s2_fed63_0605EC00(void);
/* X1FED63 0x0605EC00: LIB, 2 files */
LIBSYM(X1FED63, 0x060613A0) extern u8 s2s_fed63_060613A0[];
LIB(X1FED63, 0x0605EC00) int s2_fed63_0605EC00(void)
{
  int iVar1;
  int pipe_r0;
  
  iVar1 = s1st_rand_n(100);
  if (iVar1 < (int)(gh_uint)(*(volatile u8 *)((u32)((u32)&s2s_fed63_060613A0)))) {
    pipe_r0 = ((s32 (*)())s1st_sound_cmd)(0x245);
    iVar1 = pipe_r0;
  }
  return iVar1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1FNJIN ---- */
extern int s2_fnjin_0605E0D0(void);
extern void s2_fnjin_0605E2AC(char param_1);
extern void s2_fnjin_0605E34C(void);
extern void s2_fnjin_0605E5C0(void);
extern void s2_fnjin_0605E600(void);
extern void s2_fnjin_0605E674(void);
extern int s2_fnjin_0605FC28(int param_1,int param_2);
/* X1FNJIN 0x0605E0D0: LIB, 2 files */
LIB(X1FNJIN, 0x0605E0D0) int s2_fnjin_0605E0D0(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = s1st_rand_n(3);
  (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x06023B04) + 0x975;
  x022_actor_turn_toward(0x3f,0x14);
  s1st_sound_cmd(0x243);
  x022_say(0x3f,0x80);
  x022_wait(5);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* X1FNJIN 0x0605E2AC: LIB, 5 files */
LIBSYM(X1FNJIN, 0x06060F7C) extern u8 s2s_fnjin_06060F7C[];
LIB(X1FNJIN, 0x0605E2AC) void s2_fnjin_0605E2AC(char param_1)
{
  gh_bool bVar1;
  int iVar2;
  int iVar3;
  
  x002_cutscene_begin();
  bVar1 = (*(volatile u32 *)((u32)((u32)&s2s_fnjin_06060F7C))) == -1;
  iVar3 = 0;
  if (!bVar1) {
    do {
      iVar2 = x022_actor_get(*(int *)(iVar3 * 4 + ((u32)((u32)&s2s_fnjin_06060F7C))));
      *(gh_undefined1 *)(iVar2 + 0x5c) = 0;
      iVar3 = (int)(short)((short)iVar3 + 2);
    } while (*(int *)(iVar3 * 4 + ((u32)((u32)&s2s_fnjin_06060F7C))) != -1);
    bVar1 = (*(volatile u32 *)((u32)((u32)&s2s_fnjin_06060F7C))) == -1;
  }
  iVar3 = 0;
  if (!bVar1) {
    do {
      if ((&(*(volatile u32 *)((u32)((u32)&s2s_fnjin_06060F7C + 0x4))))[iVar3] == (int)param_1) {
        iVar2 = x022_actor_get(*(int *)(iVar3 * 4 + ((u32)((u32)&s2s_fnjin_06060F7C))));
        *(gh_undefined1 *)(iVar2 + 0x5c) = 1;
      }
      iVar3 = (int)(short)((short)iVar3 + 2);
    } while (*(int *)(iVar3 * 4 + ((u32)((u32)&s2s_fnjin_06060F7C))) != -1);
  }
  x002_cutscene_end();
  return;
}

/* X1FNJIN 0x0605E34C: LIB, 4 files */
LIBSYM(X1FNJIN, 0x0605F230) extern u8 s2s_fnjin_0605F230[];
LIBSYM(X1FNJIN, 0x06062470) extern u8 s2s_fnjin_06062470[];
LIBSYM(X1FNJIN, 0x06062472) extern u8 s2s_fnjin_06062472[];
LIBSYM(X1FNJIN, 0x06062474) extern u8 s2s_fnjin_06062474[];
LIBSYM(X1FNJIN, 0x06062476) extern u8 s2s_fnjin_06062476[];
LIB(X1FNJIN, 0x0605E34C) void s2_fnjin_0605E34C(void)
{
  ((s32 (*)())0x06043E08)(1,(int)(*(volatile s16 *)((u32)((u32)&s2s_fnjin_06062470))),(int)(*(volatile s16 *)((u32)((u32)&s2s_fnjin_06062474))),(int)(*(volatile s16 *)((u32)((u32)&s2s_fnjin_06062472))),(int)(*(volatile s16 *)((u32)((u32)&s2s_fnjin_06062476))));
  ((s32 (*)())((u32)&s2s_fnjin_0605F230))(1,(int)(*(volatile s16 *)((u32)((u32)&s2s_fnjin_06062470))),(int)(*(volatile s16 *)((u32)((u32)&s2s_fnjin_06062474))),(int)(*(volatile s16 *)((u32)((u32)&s2s_fnjin_06062472))),(int)(*(volatile s16 *)((u32)((u32)&s2s_fnjin_06062476))));
  return;
}

/* X1FNJIN 0x0605E5C0: LIB, 2 files */
LIBSYM(X1FNJIN, 0x0605F3F8) extern u8 s2s_fnjin_0605F3F8[];
LIBSYM(X1FNJIN, 0x06060E48) extern u8 s2s_fnjin_06060E48[];
LIBSYM(X1FNJIN, 0x06062510) extern u8 s2s_fnjin_06062510[];
LIB(X1FNJIN, 0x0605E5C0) void s2_fnjin_0605E5C0(void)
{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 0;
  do {
    iVar2 = ((s32 (*)())((u32)&s2s_fnjin_0605F3F8))(*(gh_undefined4 *)(iVar3 * 4 + ((u32)((u32)&s2s_fnjin_06060E48))));
    iVar1 = iVar3 * 2;
    iVar3 = iVar3 + 1;
    *(gh_undefined2 *)(iVar1 + ((u32)((u32)&s2s_fnjin_06062510))) = *(gh_undefined2 *)(iVar2 + 8);
  } while (iVar3 < 6);
  return;
}

/* X1FNJIN 0x0605E600: LIB, 2 files */
LIBSYM(X1FNJIN, 0x0605F3F8) extern u8 s2s_fnjin_0605F3F8[];
LIBSYM(X1FNJIN, 0x06060E48) extern u8 s2s_fnjin_06060E48[];
LIBSYM(X1FNJIN, 0x06060E60) extern u8 s2s_fnjin_06060E60[];
LIBSYM(X1FNJIN, 0x06062510) extern u8 s2s_fnjin_06062510[];
LIB(X1FNJIN, 0x0605E600) void s2_fnjin_0605E600(void)
{
  int iVar1;
  gh_undefined4 *puVar2;
  int iVar3;
  
  iVar3 = 0;
  do {
    puVar2 = (gh_undefined4 *)(iVar3 * 4 + ((u32)((u32)&s2s_fnjin_06060E48)));
    iVar1 = ((s32 (*)())((u32)&s2s_fnjin_0605F3F8))(*puVar2);
    *(gh_undefined2 *)(iVar1 + 8) = *(gh_undefined2 *)(iVar3 * 2 + ((u32)((u32)&s2s_fnjin_06062510)));
    iVar1 = ((s32 (*)())((u32)&s2s_fnjin_0605F3F8))(*puVar2);
    *(gh_undefined1 *)(iVar1 + 0x5c) = 3;
    if (iVar3 < 10) {
      x002_flag_clear(*(int *)(iVar3 * 4 + ((u32)((u32)&s2s_fnjin_06060E60))));
    }
    iVar3 = iVar3 + 1;
  } while (iVar3 < 6);
  return;
}

/* X1FNJIN 0x0605E674: LIB, 2 files */
LIBSYM(X1FNJIN, 0x06062528) extern u8 s2s_fnjin_06062528[];
LIB(X1FNJIN, 0x0605E674) void s2_fnjin_0605E674(void)
{
  if ((*(volatile u32 *)((u32)((u32)&s2s_fnjin_06062528))) == 600) {
    s1st_sound_cmd(0x271);
    (*(volatile u32 *)((u32)((u32)&s2s_fnjin_06062528))) = 0;
  }
  (*(volatile u32 *)((u32)((u32)&s2s_fnjin_06062528))) = (*(volatile u32 *)((u32)((u32)&s2s_fnjin_06062528))) + 1;
  return;
}

/* X1FNJIN 0x0605FC28: LIB, 2 files */
LIB(X1FNJIN, 0x0605FC28) int s2_fnjin_0605FC28(int param_1,int param_2)
{
  int iVar1;
  
  x022_portrait_open(param_1,0x2c,0x34,0x80);
  bank_s2_file_load_wait(0x177,0x6078000);
  iVar1 = 0x5a;
  x003_msg_window(param_2,0x5a,0x14,0x81);
  s1st_load_wait();
  do {
    iVar1 = x033_set_class(0,iVar1);
    x003_windows_close_all();
    switch(iVar1) {
    case 1:
      x033_apply_pending_exp(param_2 + 1, 0x98c);
      break;
    case 2:
      x033_level_to(param_2 + 6,0x98c);
      break;
    case 3:
      x002_force_party_resize(0xc);
      iVar1 = bank_s2_force_list(2,0);
      if (iVar1 == 0) {
        x003_msg_window(param_2 + 0x11,0x5a,0x14,0x81);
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

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1GURABI ---- */
extern void s2_gurabi_060626A4(int param_1,gh_dword param_2);
extern void s2_gurabi_0606275C(gh_uint param_1,short param_2,short param_3);
extern void s2_gurabi_06062948(gh_undefined4 param_1,gh_undefined4 param_2,gh_undefined4 param_3,gh_undefined4 param_4, gh_dword param_5);
extern int s2_gurabi_06062A48(int param_1);
/* X1GURABI 0x060626A4: LIB, 2 files */
LIB(X1GURABI, 0x060626A4) void s2_gurabi_060626A4(int param_1,gh_dword param_2)
{
  gh_uint uVar1;
  int iVar2;
  
  if (param_2 == 0xffffffff) {
    uVar1 = s1st_rand16();
    iVar2 = uVar1 + ((int)uVar1 / 0xc + ((int)uVar1 >> 0x1f) + (gh_uint)((uVar1 & 0x80000000) != 0)) *
                    -0xc;
    if (iVar2 < 10) {
      param_2 = iVar2 + 0x9ef;
    }
    else {
      param_2 = 0x908;
    }
  }
  x002_flag_set(param_1 + 0x2c0);
  s1st_sound_cmd(0x24e);
  x022_wait(0xc);
  (*(volatile u32 *)0x06023B04) = param_2;
  x022_say(-1,0x80);
  x002_flag_clear(param_1 + 0x2c0);
  s1st_sound_cmd(0x20e);
  x002_flag_clear(0x141);
  return;
}

/* X1GURABI 0x0606275C: LIB, 2 files */
LIB(X1GURABI, 0x0606275C) void s2_gurabi_0606275C(gh_uint param_1,short param_2,short param_3)
{
  gh_undefined1 uVar1;
  int a0;
  int iVar2;
  int iVar3;
  
  a0 = (int)param_2;
  uVar1 = *(gh_undefined1 *)((*(volatile u32 *)0x0602A054) + 0x100);
  iVar2 = x002_flag_test((s16)(a0));
  if (iVar2 == 0) {
    s1st_sound_cmd(0x108);
    x003_msg_arg_set((u8)((int)uVar1),1);
    x003_msg_arg_set(param_1 & 0xfff,5);
    x003_msg_window(0x9ee,0xa0,0x90,1);
    iVar2 = (*(volatile u32 *)0x0602A054);
    iVar3 = *(int *)((*(volatile u32 *)0x0602A054) + 0xc) + (param_1 & 0xffff);
    *(int *)((*(volatile u32 *)0x0602A054) + 0xc) = iVar3;
    if (iVar3 < 0) {
      *(gh_undefined4 *)(iVar2 + 0xc) = 0;
    }
    if ((int)999999 < *(int *)((*(volatile u32 *)0x0602A054) + 0xc)) {
      *(gh_dword *)((*(volatile u32 *)0x0602A054) + 0xc) = 999999;
    }
    if (a0 != -1) {
      x002_flag_set(a0);
    }
  }
  else {
    x003_msg_window((int)param_3 + 0x9ed,0xa0,0x90,1);
  }
  return;
}

/* X1GURABI 0x06062948: LIB, 2 files */
LIBSYM(X1GURABI, 0x06060F6C) extern u8 s2s_gurabi_06060F6C[];
LIBSYM(X1GURABI, 0x06060FE8) extern u8 s2s_gurabi_06060FE8[];
LIBSYM(X1GURABI, 0x06062FA8) extern u8 s2s_gurabi_06062FA8[];
LIBSYM(X1GURABI, 0x06063F54) extern u8 s2s_gurabi_06063F54[];
LIB(X1GURABI, 0x06062948) void s2_gurabi_06062948(gh_undefined4 param_1,gh_undefined4 param_2,gh_undefined4 param_3,gh_undefined4 param_4, gh_dword param_5)
{
  gh_uint uVar1;
  int iVar2;
  
  if (param_5 == 0xffffffff) {
    uVar1 = s1st_rand16();
    iVar2 = uVar1 + ((int)uVar1 / 0xb + ((int)uVar1 >> 0x1f) + (gh_uint)((uVar1 & 0x80000000) != 0)) *
                    -0xb;
    if (iVar2 < 10) {
      param_5 = iVar2 + 0x9ef;
    }
    else {
      param_5 = 0x908;
    }
  }
  (*(volatile u32 *)((u32)((u32)&s2s_gurabi_06062FA8))) = 0;
  s1st_task_add(((u32)((u32)&s2s_gurabi_06060FE8)),0x100);
  (*(volatile u32 *)((u32)((u32)&s2s_gurabi_06063F54))) = param_2;
  (*(volatile u32 *)((u32)((u32)&s2s_gurabi_06063F54 + 0x4))) = param_3;
  (*(volatile u32 *)((u32)((u32)&s2s_gurabi_06063F54 + 0x8))) = param_4;
  ((s32 (*)())((u32)&s2s_gurabi_06060F6C))(((u32)((u32)&s2s_gurabi_06063F54)));
  s1st_sound_cmd(0x207);
  x022_wait(0xc);
  (*(volatile u32 *)0x06023B04) = param_5;
  x022_say(-1,0x80);
  (*(volatile u32 *)((u32)((u32)&s2s_gurabi_06063F54 + 0x4))) = param_4;
  (*(volatile u32 *)((u32)((u32)&s2s_gurabi_06063F54 + 0x8))) = param_3;
  ((s32 (*)())((u32)&s2s_gurabi_06060F6C))(((u32)((u32)&s2s_gurabi_06063F54)));
  x002_flag_clear(0x141);
  x022_wait(3);
  s1st_sound_cmd(0x216);
  s1st_task_remove(((u32)((u32)&s2s_gurabi_06060FE8)));
  return;
}

/* X1GURABI 0x06062A48: LIB, 2 files */
LIBSYM(X1GURABI, 0x06063F68) extern u8 s2s_gurabi_06063F68[];
LIB(X1GURABI, 0x06062A48) int s2_gurabi_06062A48(int param_1)
{
  gh_uint uVar1;
  int iVar2;
  
  if (param_1 == -1) {
    uVar1 = s1st_rand16();
    param_1 = *(int *)(uVar1 * 4 +
                       ((int)uVar1 / 3 + ((int)uVar1 >> 0x1f) + (gh_uint)((uVar1 & 0x80000000) != 0)) *
                       -0xc + ((u32)((u32)&s2s_gurabi_06063F68))) + 0x9ed;
  }
  (*(volatile u32 *)0x06023B04) = param_1;
  x022_say(-1,0x80);
  iVar2 = x002_flag_clear(0x141);
  return iVar2;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1FTIN_A ---- */
extern gh_undefined4 s2_ftin_a_0605E198(void);
/* X1FTIN_A 0x0605E198: LIB, 2 files */
LIBSYM(X1FTIN_A, 0x06061164) extern u8 s2s_ftin_a_06061164[];
LIB(X1FTIN_A, 0x0605E198) gh_undefined4 s2_ftin_a_0605E198(void)
{
  gh_undefined4 uVar1;
  
  uVar1 = ((s32 (*)())((u32)&s2s_ftin_a_06061164))(0x986);
  return uVar1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1HNSN01 ---- */
extern void s2_hnsn01_06062120(int param_1);
/* X1HNSN01 0x06062120: LIB, 2 files */
LIBSYM(X1HNSN01, 0x060621C0) extern u8 s2s_hnsn01_060621C0[];
LIB(X1HNSN01, 0x06062120) void s2_hnsn01_06062120(int param_1)
{
  u32 pipe_frame[41];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  short *psVar2;
  int a1;
  int iVar3;
  int a0;
  
  psVar2 = ((short *)((u8 *)pipe_frame + 0x0));
  a1 = -1;
  a0 = 0;
  iVar1 = bank_s2_force_list(0,((short *)((u8 *)pipe_frame + 0x0)));
  iVar3 = 0;
  if (0 < iVar1) {
    do {
      a0 = (int)*psVar2;
      a1 = ((s32 (*)())((u32)&s2s_hnsn01_060621C0))(a0,param_1);
      if (a1 != -1) break;
      iVar3 = iVar3 + 1;
      psVar2 = psVar2 + 1;
    } while (iVar3 < iVar1);
  }
  if (a1 == -1) {
    x002_depot_remove(param_1);
  }
  else {
    iVar1 = x002_get_unit_record(a0);
    if (a1 < 4) {
      x002_remove_item(a0,a1);
    }
    else {
      *(gh_undefined2 *)(a1 * 2 + iVar1 + 0x24) = 0;
    }
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1FNKA00 ---- */
extern gh_undefined4 s2_fnka00_0605E0D4(void);
/* X1FNKA00 0x0605E0D4: LIB, 3 files */
LIBSYM(X1FNKA00, 0x0606386C) extern u8 s2s_fnka00_0606386C[];
LIB(X1FNKA00, 0x0605E0D4) gh_undefined4 s2_fnka00_0605E0D4(void)
{
  gh_undefined4 uVar1;
  
  uVar1 = ((s32 (*)())((u32)&s2s_fnka00_0606386C))(0x9b3);
  return uVar1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTL219 ---- */
extern void s2_btl219_0605E9C0(void);
extern void s2_btl219_060616F4(int param_1);
extern void s2_btl219_06061730(void);
extern void s2_btl219_06061A5C(void);
extern void s2_btl219_060621CC(void);
extern int s2_btl219_06064070(void);
/* X1BTL219 0x0605E9C0: LIB, 4 files */
LIBSYM(X1BTL219, 0x06066774) extern u8 s2s_btl219_06066774[];
LIB(X1BTL219, 0x0605E9C0) void s2_btl219_0605E9C0(void)
{
  if ((*(volatile s16 *)((u32)((u32)&s2s_btl219_06066774))) < 1) {
    s1st_task_remove(((u32)(&s2_btl219_0605E9C0)));
  }
  else {
    ((s32 (*)())0x06043DC0)();
    ((s32 (*)())0x06043DB4)();
    (*(volatile s16 *)((u32)((u32)&s2s_btl219_06066774))) = (*(volatile s16 *)((u32)((u32)&s2s_btl219_06066774))) + -1;
  }
  return;
}

/* X1BTL219 0x060616F4: LIB, 3 files */
LIBSYM(X1BTL219, 0x060648BC) extern u8 s2s_btl219_060648BC[];
LIB(X1BTL219, 0x060616F4) void s2_btl219_060616F4(int param_1)
{
  int iVar1;
  
  iVar1 = ((s32 (*)())FN1ST(0x060057E0))((int)(*(volatile s16 *)((u32)((u32)&s2s_btl219_060648BC))));
  *(int *)(param_1 + 0x20) =
       (int)(iVar1 + 0x10000U + (gh_uint)((iVar1 + 0x10000U & 0x80000000) != 0)) >> 1;
  (*(volatile s16 *)((u32)((u32)&s2s_btl219_060648BC))) = (*(volatile s16 *)((u32)((u32)&s2s_btl219_060648BC))) + 0x5b;
  return;
}

/* X1BTL219 0x06061730: LIB, 6 files */
LIBSYM(X1BTL219, 0x06064878) extern u8 s2s_btl219_06064878[];
LIBSYM(X1BTL219, 0x06064EB8) extern u8 s2s_btl219_06064EB8[];
LIBSYM(X1BTL219, 0x06064EBC) extern u8 s2s_btl219_06064EBC[];
LIBSYM(X1BTL219, 0x06064EC0) extern u8 s2s_btl219_06064EC0[];
LIBSYM(X1BTL219, 0x060672C4) extern u8 s2s_btl219_060672C4[];
LIB(X1BTL219, 0x06061730) void s2_btl219_06061730(void)
{
  (*(volatile s16 *)((u32)((u32)&s2s_btl219_06064EB8))) = (*(volatile s16 *)((u32)((u32)&s2s_btl219_06064EB8))) + 1;
  ((s32 (*)())0x06043E44)
            ((int)*(short *)((*(volatile u32 *)((u32)((u32)&s2s_btl219_060672C4))) + MAPHDR_S12(0x48)) << 0x10,
             (int)*(short *)((*(volatile u32 *)((u32)((u32)&s2s_btl219_060672C4))) + MAPHDR_S12(0x46)) << 0x10,(*(volatile s32 *)((u32)((u32)&s2s_btl219_06064EC0))));
  (*(volatile s32 *)((u32)((u32)&s2s_btl219_06064EBC))) = (*(volatile s32 *)((u32)((u32)&s2s_btl219_06064EBC))) + 0x2666;
  (*(volatile s32 *)((u32)((u32)&s2s_btl219_06064EC0))) = (*(volatile s32 *)((u32)((u32)&s2s_btl219_06064EC0))) + (*(volatile s32 *)((u32)((u32)&s2s_btl219_06064878)));
  if ((int)0x1ffffff < (*(volatile s32 *)((u32)((u32)&s2s_btl219_06064EC0)))) {
    (*(volatile s32 *)((u32)((u32)&s2s_btl219_06064EC0))) = (*(volatile s32 *)((u32)((u32)&s2s_btl219_06064EC0))) + 0xfc000000;
  }
  if ((int)0x75300000 < (*(volatile s32 *)((u32)((u32)&s2s_btl219_06064EBC)))) {
    (*(volatile s32 *)((u32)((u32)&s2s_btl219_06064EBC))) = 0;
  }
  if ((int)0x75300000 < (*(volatile s32 *)((u32)((u32)&s2s_btl219_06064EC0)))) {
    (*(volatile s32 *)((u32)((u32)&s2s_btl219_06064EC0))) = 0;
  }
  return;
}

/* X1BTL219 0x06061A5C: LIB, 3 files */
LIBSYM(X1BTL219, 0x060632E4) extern u8 s2s_btl219_060632E4[];
LIB(X1BTL219, 0x06061A5C) void s2_btl219_06061A5C(void)
{
  int iVar1;
  int iVar2;
  
  iVar1 = ((s32 (*)())((u32)&s2s_btl219_060632E4))(0x1a);
  iVar2 = *(int *)(iVar1 + 0xc);
  if (iVar2 < 0) {
    iVar2 = iVar2 + 0xffff;
  }
  s1st_debug_print_dec((s16)((int)(short)((gh_uint)iVar2 >> 0x10)),0x18,4);
  iVar2 = *(int *)(iVar1 + 0x10);
  if (iVar2 < 0) {
    iVar2 = iVar2 + 0xffff;
  }
  s1st_debug_print_dec((s16)((int)(short)((gh_uint)iVar2 >> 0x10)),0x18,5);
  iVar2 = *(int *)(iVar1 + 0x14);
  if (iVar2 < 0) {
    iVar2 = iVar2 + 0xffff;
  }
  s1st_debug_print_dec((s16)((int)(short)((gh_uint)iVar2 >> 0x10)),0x18,6);
  s1st_debug_print_hex(*(int *)(iVar1 + 0x58),0x18,7);
  s1st_debug_print_dec((u8)((int)*(gh_undefined1 *)(iVar1 + 0x5c)),0x18,8);
  s1st_debug_print_dec((u8)((int)*(gh_undefined1 *)(iVar1 + 0x5d)),0x18,9);
  s1st_debug_print_dec((u8)((int)*(gh_undefined1 *)(iVar1 + 0x5e)),0x18,10);
  s1st_debug_print_dec((u8)((int)*(gh_undefined1 *)(iVar1 + 0x5f)),0x18,0xb);
  return;
}

/* X1BTL219 0x060621CC: LIB, 3 files */
LIBSYM(X1BTL219, 0x06061D80) extern u8 s2s_btl219_06061D80[];
LIBSYM(X1BTL219, 0x06064EF0) extern u8 s2s_btl219_06064EF0[];
LIBSYM(X1BTL219, 0x06067660) extern u8 s2s_btl219_06067660[];
LIBSYM(X1BTL219, 0x060676D0) extern u8 s2s_btl219_060676D0[];
LIBSYM(X1BTL219, 0x06067708) extern u8 s2s_btl219_06067708[];
LIB(X1BTL219, 0x060621CC) void s2_btl219_060621CC(void)
{
  u32 pipe_frame[17];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  int iVar3;
  gh_dword a0;
  int iVar4;
  short *psVar5;
  gh_dword dVar6;
  gh_dword a0_00;
  
  iVar1 = ((s32 (*)())0x06043DA8)();
  if (iVar1 != 0) {
    (*(volatile s8 *)((u32)((u32)&s2s_btl219_06064EF0))) = '\x01';
  }
  iVar1 = 0;
  ((s32 (*)())0x06043E8C)();
  ((gh_dword *)((u8 *)pipe_frame + 0xC))[0] = 0x10000;
  ((gh_dword *)((u8 *)pipe_frame + 0xC))[1] = 0x10000;
  ((gh_dword *)((u8 *)pipe_frame + 0xC))[2] = 0x10000;
  (*(gh_undefined2 *)((u8 *)pipe_frame + 0x18)) = 0;
  (*(gh_undefined2 *)((u8 *)pipe_frame + 0x1A)) = 0;
  (*(gh_undefined2 *)((u8 *)pipe_frame + 0x1C)) = 0;
  a0_00 = 0x2beee0;
  dVar6 = 0x2be7d8;
  psVar5 = (short *)0x2bfa98;
  do {
    if (-1 < *psVar5) {
      (*(int *)((u8 *)pipe_frame + 0x0)) = (int)psVar5[1] << 0x10;
      (*(int *)((u8 *)pipe_frame + 0x4)) = (int)psVar5[2] << 0x10;
      (*(int *)((u8 *)pipe_frame + 0x8)) = (int)psVar5[3] << 0x10;
      if ((*(int *)((u8 *)pipe_frame + 0x0)) < (int)(*(volatile s16 *)((u32)((u32)&s2s_btl219_06067708))) << 0x10) {
        iVar2 = x002_flag_test(0x234);
        if (iVar2 != 0) goto LAB_060622fe;
        a0 = ((u32)((u32)&s2s_btl219_06067660));
      }
      else {
        a0 = ((u32)((u32)&s2s_btl219_060676D0));
      }
      ((s32 (*)())FN1ST(0x0600CC60))(a0);
      iVar2 = ((s32 (*)())FN1ST(0x0600C91C))((int)&(*(int *)((u8 *)pipe_frame + 0x0)),0x500000);
      if ((*(volatile s8 *)((u32)((u32)&s2s_btl219_06064EF0))) != '\0') {
        iVar3 = (int)psVar5[3];
        if (iVar3 < 0) {
          iVar3 = iVar3 + 0x1f;
        }
        iVar4 = (int)psVar5[1];
        if (iVar4 < 0) {
          iVar4 = iVar4 + 0x1f;
        }
        iVar3 = ((s32 (*)())0x06043D90)((s16)((int)(short)(iVar4 >> 5)),(int)(short)(iVar3 >> 5));
        if (iVar3 == 0) goto LAB_060622fe;
        *(gh_undefined2 *)(dVar6 + 8) = *(gh_undefined2 *)(iVar3 + 8);
        *(gh_undefined2 *)(dVar6 + 4) = *(gh_undefined2 *)(iVar3 + 4);
        *(gh_undefined2 *)(dVar6 + 2) = *(gh_undefined2 *)(iVar3 + 2);
      }
      if (((psVar5[1] < (short)0x56a) && (-1 < iVar2)) && (*(short *)(dVar6 + 2) != 0xff)) {
        ((s32 (*)())((u32)&s2s_btl219_06061D80))(&(*(int *)((u8 *)pipe_frame + 0x0)),((gh_dword *)((u8 *)pipe_frame + 0xC)),&(*(gh_undefined2 *)((u8 *)pipe_frame + 0x18)));
        s1st_slPutPolygon(a0_00);
      }
    }
LAB_060622fe:
    a0_00 = a0_00 + 0x14;
    dVar6 = dVar6 + 0xc;
    iVar1 = iVar1 + 1;
    psVar5 = psVar5 + 4;
    if (0x95 < iVar1) {
      if ('\0' < (*(volatile s8 *)((u32)((u32)&s2s_btl219_06064EF0)))) {
        (*(volatile s8 *)((u32)((u32)&s2s_btl219_06064EF0))) = (*(volatile s8 *)((u32)((u32)&s2s_btl219_06064EF0))) + -1;
      }
      return;
    }
  } while( 1 );
}

/* X1BTL219 0x06064070: LIB, 6 files */
LIBSYM(X1BTL219, 0x0606642C) extern u8 s2s_btl219_0606642C[];
LIB(X1BTL219, 0x06064070) int s2_btl219_06064070(void)
{
  gh_uint uVar1;
  gh_uint uVar2;
  gh_uint uVar3;
  gh_ushort uVar4;
  int iVar5;
  int iVar6;
  
  iVar6 = 0;
  do {
    uVar1 = iVar6 - 0x48;
    uVar4 = 0;
    if (-1 < (int)uVar1) {
      if (((int)uVar1 < 0x32) && ((uVar1 & 4) == 0)) {
        uVar1 = iVar6 - 0x50;
      }
      uVar2 = uVar1;
      if ((int)uVar1 < 0) {
        uVar2 = uVar1 + 3;
      }
      uVar2 = ((int)uVar2 >> 2) - 8;
      if (0x1f < (int)uVar2) {
        uVar2 = 0x1f;
      }
      if ((int)uVar2 < 0) {
        uVar2 = 0;
      }
      uVar3 = uVar1;
      if ((int)uVar1 < 0) {
        uVar3 = uVar1 + 3;
      }
      iVar5 = ((int)uVar3 >> 2) + -8;
      if (0x1f < iVar5) {
        iVar5 = 0x1f;
      }
      if (iVar5 < 0) {
        iVar5 = 0;
      }
      uVar1 = (((int)(((uVar1 & 0x80000000) != 0) + uVar1) >> 1) + (uVar1 & 1)) - 8;
      if (0x1f < (int)uVar1) {
        uVar1 = 0x1f;
      }
      if ((int)uVar1 < 0) {
        uVar1 = 0;
      }
      uVar4 = (gh_ushort)((uVar2 & 0x1f) << 10) | (gh_ushort)((uVar1 & 0x1f) << 5) | (gh_ushort)iVar5 & 0x1f
              | 0x8000;
    }
    *(gh_ushort *)(iVar6 * 2 + ((u32)((u32)&s2s_btl219_0606642C))) = uVar4;
    iVar6 = iVar6 + 1;
  } while (iVar6 < 0x80);
  return iVar6;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1L_HON ---- */
extern void s2_l_hon_0606047C(int param_1,gh_dword param_2);
extern void s2_l_hon_06060534(gh_uint param_1,short param_2,short param_3);
extern void s2_l_hon_06060720(gh_undefined4 param_1,gh_undefined4 param_2,gh_undefined4 param_3,gh_undefined4 param_4, gh_dword param_5);
extern int s2_l_hon_06060820(int param_1);
/* X1L_HON 0x0606047C: LIB, 2 files */
LIB(X1L_HON, 0x0606047C) void s2_l_hon_0606047C(int param_1,gh_dword param_2)
{
  gh_uint uVar1;
  int iVar2;
  
  if (param_2 == 0xffffffff) {
    uVar1 = s1st_rand16();
    iVar2 = uVar1 + ((int)uVar1 / 0xc + ((int)uVar1 >> 0x1f) + (gh_uint)((uVar1 & 0x80000000) != 0)) *
                    -0xc;
    if (iVar2 < 10) {
      param_2 = iVar2 + 0xa4e;
    }
    else {
      param_2 = 0x908;
    }
  }
  x002_flag_set(param_1 + 0x2c0);
  s1st_sound_cmd(0x24e);
  x022_wait(0xc);
  (*(volatile u32 *)0x06023B04) = param_2;
  x022_say(-1,0x80);
  x002_flag_clear(param_1 + 0x2c0);
  s1st_sound_cmd(0x20e);
  x002_flag_clear(0x141);
  return;
}

/* X1L_HON 0x06060534: LIB, 2 files */
LIB(X1L_HON, 0x06060534) void s2_l_hon_06060534(gh_uint param_1,short param_2,short param_3)
{
  gh_undefined1 uVar1;
  int a0;
  int iVar2;
  int iVar3;
  
  a0 = (int)param_2;
  uVar1 = *(gh_undefined1 *)((*(volatile u32 *)0x0602A054) + 0x100);
  iVar2 = x002_flag_test((s16)(a0));
  if (iVar2 == 0) {
    s1st_sound_cmd(0x108);
    x003_msg_arg_set((u8)((int)uVar1),1);
    x003_msg_arg_set(param_1 & 0xfff,5);
    x003_msg_window(0xa4d,0xa0,0x90,1);
    iVar2 = (*(volatile u32 *)0x0602A054);
    iVar3 = *(int *)((*(volatile u32 *)0x0602A054) + 0xc) + (param_1 & 0xffff);
    *(int *)((*(volatile u32 *)0x0602A054) + 0xc) = iVar3;
    if (iVar3 < 0) {
      *(gh_undefined4 *)(iVar2 + 0xc) = 0;
    }
    if ((int)999999 < *(int *)((*(volatile u32 *)0x0602A054) + 0xc)) {
      *(gh_dword *)((*(volatile u32 *)0x0602A054) + 0xc) = 999999;
    }
    if (a0 != -1) {
      x002_flag_set(a0);
    }
  }
  else {
    x003_msg_window((int)param_3 + 0xa4c,0xa0,0x90,1);
  }
  return;
}

/* X1L_HON 0x06060720: LIB, 2 files */
LIBSYM(X1L_HON, 0x0605F4C4) extern u8 s2s_l_hon_0605F4C4[];
LIBSYM(X1L_HON, 0x0605F540) extern u8 s2s_l_hon_0605F540[];
LIBSYM(X1L_HON, 0x06060B18) extern u8 s2s_l_hon_06060B18[];
LIBSYM(X1L_HON, 0x06061944) extern u8 s2s_l_hon_06061944[];
LIB(X1L_HON, 0x06060720) void s2_l_hon_06060720(gh_undefined4 param_1,gh_undefined4 param_2,gh_undefined4 param_3,gh_undefined4 param_4, gh_dword param_5)
{
  gh_uint uVar1;
  int iVar2;
  
  if (param_5 == 0xffffffff) {
    uVar1 = s1st_rand16();
    iVar2 = uVar1 + ((int)uVar1 / 0xb + ((int)uVar1 >> 0x1f) + (gh_uint)((uVar1 & 0x80000000) != 0)) *
                    -0xb;
    if (iVar2 < 10) {
      param_5 = iVar2 + 0xa4e;
    }
    else {
      param_5 = 0x908;
    }
  }
  (*(volatile u32 *)((u32)((u32)&s2s_l_hon_06060B18))) = 0;
  s1st_task_add(((u32)((u32)&s2s_l_hon_0605F540)),0x100);
  (*(volatile u32 *)((u32)((u32)&s2s_l_hon_06061944))) = param_2;
  (*(volatile u32 *)((u32)((u32)&s2s_l_hon_06061944 + 0x4))) = param_3;
  (*(volatile u32 *)((u32)((u32)&s2s_l_hon_06061944 + 0x8))) = param_4;
  ((s32 (*)())((u32)&s2s_l_hon_0605F4C4))(((u32)((u32)&s2s_l_hon_06061944)));
  s1st_sound_cmd(0x207);
  x022_wait(0xc);
  (*(volatile u32 *)0x06023B04) = param_5;
  x022_say(-1,0x80);
  (*(volatile u32 *)((u32)((u32)&s2s_l_hon_06061944 + 0x4))) = param_4;
  (*(volatile u32 *)((u32)((u32)&s2s_l_hon_06061944 + 0x8))) = param_3;
  ((s32 (*)())((u32)&s2s_l_hon_0605F4C4))(((u32)((u32)&s2s_l_hon_06061944)));
  x002_flag_clear(0x141);
  x022_wait(3);
  s1st_sound_cmd(0x216);
  s1st_task_remove(((u32)((u32)&s2s_l_hon_0605F540)));
  return;
}

/* X1L_HON 0x06060820: LIB, 2 files */
LIBSYM(X1L_HON, 0x06061958) extern u8 s2s_l_hon_06061958[];
LIB(X1L_HON, 0x06060820) int s2_l_hon_06060820(int param_1)
{
  gh_uint uVar1;
  int iVar2;
  
  if (param_1 == -1) {
    uVar1 = s1st_rand16();
    param_1 = *(int *)(uVar1 * 4 +
                       ((int)uVar1 / 3 + ((int)uVar1 >> 0x1f) + (gh_uint)((uVar1 & 0x80000000) != 0)) *
                       -0xc + ((u32)((u32)&s2s_l_hon_06061958))) + 0xa4c;
  }
  (*(volatile u32 *)0x06023B04) = param_1;
  x022_say(-1,0x80);
  iVar2 = x002_flag_clear(0x141);
  return iVar2;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1MUBAR2 ---- */
extern void s2_mubar2_0605E088(void);
/* X1MUBAR2 0x0605E088: LIB, 2 files */
LIBSYM(X1MUBAR2, 0x0605EA70) extern u8 s2s_mubar2_0605EA70[];
LIBSYM(X1MUBAR2, 0x0605EAF0) extern u8 s2s_mubar2_0605EAF0[];
LIBSYM(X1MUBAR2, 0x0605F134) extern u8 s2s_mubar2_0605F134[];
LIBSYM(X1MUBAR2, 0x0605F68C) extern u8 s2s_mubar2_0605F68C[];
LIBSYM(X1MUBAR2, 0x060602D0) extern u8 s2s_mubar2_060602D0[];
LIBSYM(X1MUBAR2, 0x060602E4) extern u8 s2s_mubar2_060602E4[];
LIBSYM(X1MUBAR2, 0x060611A0) extern u8 s2s_mubar2_060611A0[];
LIBSYM(X1MUBAR2, 0x060611A4) extern u8 s2s_mubar2_060611A4[];
LIBSYM(X1MUBAR2, 0x060611A8) extern u8 s2s_mubar2_060611A8[];
LIB(X1MUBAR2, 0x0605E088) void s2_mubar2_0605E088(void)
{
  gh_undefined4 pipe_r0;
  
  (*(char *volatile *)((u32)((u32)&s2s_mubar2_060611A8))) = (char *)*(*(u32 *volatile *)0x00290000);
  if ((((int)*(*(char *volatile *)((u32)((u32)&s2s_mubar2_060611A8))) & 2U) == 0) || (((int)*(*(char *volatile *)((u32)((u32)&s2s_mubar2_060611A8))) & 0x80U) != 0)) {
    (*(volatile u32 *)((u32)((u32)&s2s_mubar2_060611A4))) = 0x29210c;
    (*(volatile u16 *)((u32)((u32)&s2s_mubar2_060611A0))) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)((u32)((u32)&s2s_mubar2_060611A4))) = 0x60a000c;
    (*(volatile u16 *)((u32)((u32)&s2s_mubar2_060611A0))) = (*(volatile s16 *)0x060A0008);
  }
  ((s32 (*)())((u32)&s2s_mubar2_0605EA70))();
  ((s32 (*)())((u32)&s2s_mubar2_0605EAF0))(((u32)((u32)&s2s_mubar2_060602D0)));
  ((s32 (*)())((u32)&s2s_mubar2_0605F134))();
  ((s32 (*)())((u32)&s2s_mubar2_0605F68C))();
  pipe_r0 = ((s32 (*)())((s32 (*)())FN1ST(0x0600CE84)))(((u32)((u32)&s2s_mubar2_060602E4)));
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1SARA21 ---- */
extern void s2_sara21_0606227C(void);
extern void s2_sara21_06062410(int *param_1,int param_2);
extern void s2_sara21_06062638(int *param_1,int param_2);
extern void s2_sara21_06062774(gh_undefined4 param_1,gh_uint param_2);
extern void s2_sara21_060629E4(void);
/* X1SARA21 0x0606227C: LIB, 7 files */
LIBSYM(X1SARA21, 0x060647CC) extern u8 s2s_sara21_060647CC[];
LIB(X1SARA21, 0x0606227C) void s2_sara21_0606227C(void)
{
  gh_uint uVar1;
  int iVar2;
  gh_ushort uVar3;
  int iVar4;
  int iVar5;
  gh_uint uVar6;
  gh_uint uVar7;
  
  iVar5 = 0;
  do {
    uVar7 = 0;
    do {
      if (iVar5 == 0) {
        uVar1 = uVar7;
        if ((int)uVar7 < 0) {
          uVar1 = uVar7 + 3;
        }
        uVar6 = ((int)uVar1 >> 2) + 9;
        if (0x1f < (int)uVar6) {
          uVar6 = 0x1f;
        }
        uVar1 = uVar7;
        if ((int)uVar7 < 0) {
          uVar1 = uVar7 + 3;
        }
        iVar4 = ((int)uVar1 >> 2) + 5;
        if (0x1f < iVar4) {
          iVar4 = 0x1f;
        }
        uVar3 = (gh_ushort)iVar4;
        uVar1 = uVar7;
        if ((int)uVar7 < 0) {
          uVar1 = uVar7 + 3;
        }
        iVar4 = (int)uVar1 >> 2;
        iVar2 = (uVar7 & 1) + 8;
LAB_060623a0:
        uVar1 = iVar4 + iVar2;
        if (0x1f < (int)uVar1) {
          uVar1 = 0x1f;
        }
        uVar3 = (gh_ushort)((uVar6 & 0x1f) << 10) | (gh_ushort)((uVar1 & 0x1f) << 5) | uVar3 & 0x1f |
                0x8000;
      }
      else if (iVar5 == 1) {
        uVar1 = uVar7 - 0x40;
        uVar3 = 0;
        if ((-1 < (int)uVar1) && ((uVar1 & 8) != 0)) {
          iVar4 = (int)(uVar1 + ((uVar1 & 0x80000000) != 0)) >> 1;
          uVar6 = iVar4 + 0x15;
          if (0x1f < (int)uVar6) {
            uVar6 = 0x1f;
          }
          iVar2 = iVar4 + 0x10;
          if (0x1f < iVar2) {
            iVar2 = 0x1f;
          }
          uVar3 = (gh_ushort)iVar2;
          iVar2 = (uVar1 & 1) + 0x13;
          goto LAB_060623a0;
        }
      }
      else {
        uVar3 = 0xffff;
        if ((uVar7 + 10 & 0x20) == 0) {
          uVar3 = 0;
        }
      }
      *(gh_ushort *)(iVar5 * 0x100 + ((u32)((u32)&s2s_sara21_060647CC)) + uVar7 * 2) = uVar3;
      uVar7 = uVar7 + 1;
    } while ((int)uVar7 < 0x80);
    iVar5 = iVar5 + 1;
    if (2 < iVar5) {
      return;
    }
  } while( 1 );
}

/* X1SARA21 0x06062410: LIB, 7 files */
LIBSYM(X1SARA21, 0x060639CC) extern u8 s2s_sara21_060639CC[];
LIB(X1SARA21, 0x06062410) void s2_sara21_06062410(int *param_1,int param_2)
{
  int iVar1;
  int iVar2;
  int iVar3;
  gh_code *pcVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int a1;
  
  iVar5 = param_1[8];
  iVar7 = param_1[9];
  if (param_2 == 0) {
    for (iVar6 = 0; iVar6 < iVar5 * iVar7; iVar6 = iVar6 + 1) {
      iVar1 = s1st_rand16();
      *(gh_ushort *)(*param_1 + iVar6 * 4) = ((gh_ushort)iVar1 & 0x3ff) - 2000;
      *(gh_undefined2 *)(*param_1 + iVar6 * 4 + 2) = 0;
    }
    if (param_1 == (int *)((u32)((u32)&s2s_sara21_060639CC))) {
      iVar6 = 0;
      if (0 < iVar5 * iVar7) {
        do {
          iVar1 = iVar6 * 4;
          *(gh_word *)(iVar1 + (*(volatile u32 *)((u32)((u32)&s2s_sara21_060639CC + 0x14)))) = 0xff;
          *(gh_word *)((*(volatile u32 *)((u32)((u32)&s2s_sara21_060639CC + 0x14))) + iVar1 + 2) = 0x200;
          if (iVar6 < iVar5) {
            *(gh_word *)(iVar1 + (*(volatile u32 *)((u32)((u32)&s2s_sara21_060639CC + 0x14)))) = 0xfa;
            *(gh_undefined2 *)((*(volatile u32 *)((u32)((u32)&s2s_sara21_060639CC + 0x14))) + iVar1 + 2) = 0x10;
          }
          if (iVar5 * (iVar7 + -1) < iVar6) {
            *(gh_word *)(iVar1 + (*(volatile u32 *)((u32)((u32)&s2s_sara21_060639CC + 0x14)))) = 200;
          }
          iVar6 = iVar6 + 1;
        } while (iVar6 < iVar5 * iVar7);
      }
    }
    else {
      iVar6 = 0;
      if (0 < iVar5 * iVar7) {
        do {
          iVar1 = iVar6 * 4;
          *(gh_word *)(iVar1 + param_1[5]) = 0xff;
          *(gh_word *)(param_1[5] + iVar1 + 2) = 0xb4;
          if ((iVar6 < iVar5) || (iVar5 * (iVar7 + -1) <= iVar6)) {
            *(gh_word *)(param_1[5] + iVar1 + 2) = 0xb4;
            *(gh_word *)(iVar1 + param_1[5]) = 0xf0;
          }
          iVar6 = iVar6 + 1;
        } while (iVar6 < iVar5 * iVar7);
      }
      *(gh_undefined2 *)param_1[5] = 0;
      *(gh_undefined2 *)(param_1[5] + 2) = 0x10;
      iVar5 = iVar5 * iVar7 * 4;
      *(gh_undefined2 *)(param_1[5] + iVar5 + -4) = 0;
      *(gh_undefined2 *)(iVar5 + param_1[5] + -2) = 0x10;
    }
  }
  else {
    iVar6 = 0;
    if (param_1 == (int *)((u32)((u32)&s2s_sara21_060639CC))) {
      do {
        iVar6 = iVar6 + 1;
        iVar7 = s1st_rand16();
        iVar1 = s1st___sdivsi3(iVar7,iVar5);
        iVar2 = s1st_rand16();
        iVar1 = (iVar7 - iVar1 * iVar5) * 4;
        *(gh_ushort *)((*(volatile u32 *)((u32)((u32)&s2s_sara21_060639CC))) + iVar1) = ((gh_ushort)iVar2 & 0x1f) * 0x40 + 0xd80;
        iVar7 = s1st_rand16();
        *(gh_ushort *)(iVar1 + (*(volatile u32 *)((u32)((u32)&s2s_sara21_060639CC))) + 2) = ((gh_ushort)iVar7 & 0x1f) * 0x80 - 0x7c0;
      } while (iVar6 < 1);
    }
    else {
      if (((*(volatile s16 *)0x060214AC) & 8) == 0) {
        pcVar4 = (gh_code *)0x6020e14;
        iVar6 = s1st___sdivsi3(0x1400,iVar5 * iVar7);
        iVar1 = (*pcVar4)(param_2,iVar6);
        if (param_2 != iVar1 * iVar6) {
          return;
        }
      }
      iVar6 = 0;
      do {
        iVar6 = iVar6 + 1;
        iVar1 = s1st_rand16();
        a1 = iVar5 * iVar7;
        iVar2 = s1st___sdivsi3(iVar1,a1);
        iVar3 = s1st_rand16();
        *(gh_ushort *)((iVar1 - iVar2 * a1) * 4 + *param_1 + 2) = ((gh_ushort)iVar3 & 0x1f) * 0x80 - 0x7c0
        ;
      } while (iVar6 < 2);
    }
  }
  return;
}

/* X1SARA21 0x06062638: LIB, 7 files */
LIB(X1SARA21, 0x06062638) void s2_sara21_06062638(int *param_1,int param_2)
{
  int iVar1;
  gh_uint uVar2;
  int a1;
  gh_code *pcVar3;
  int iVar4;
  gh_uint uVar5;
  int iVar6;
  
  uVar5 = param_1[8];
  iVar6 = param_1[9];
  if (param_2 == 0) {
    for (iVar4 = 0; iVar4 < (int)(uVar5 * iVar6); iVar4 = iVar4 + 1) {
      iVar1 = s1st_rand16();
      *(gh_ushort *)(*param_1 + iVar4 * 4) = ((gh_ushort)iVar1 & 0x3ff) - 2000;
      *(gh_undefined2 *)(*param_1 + iVar4 * 4 + 2) = 0;
    }
    iVar4 = 0;
    if (0 < (int)(uVar5 * iVar6)) {
      do {
        iVar1 = iVar4 * 4;
        iVar4 = iVar4 + 1;
        *(gh_word *)(param_1[5] + iVar1) = 0xfa;
        *(gh_word *)(param_1[5] + iVar1 + 2) = 0x17c;
      } while (iVar4 < (int)(uVar5 * iVar6));
    }
  }
  else {
    if (((*(volatile s16 *)0x060214AC) & 8) == 0) {
      pcVar3 = (gh_code *)0x6020e14;
      iVar6 = s1st___sdivsi3(0x1400,uVar5 * iVar6);
      iVar4 = (*pcVar3)(param_2,iVar6);
      if (param_2 != iVar4 * iVar6) {
        return;
      }
    }
    iVar6 = 0;
    do {
      iVar4 = s1st_rand16();
      uVar2 = uVar5;
      if ((int)uVar5 < 0) {
        uVar2 = uVar5 + 3;
      }
      a1 = (int)uVar2 >> 2;
      iVar1 = s1st___sdivsi3(iVar4,a1);
      iVar4 = iVar4 - iVar1 * a1;
      uVar2 = uVar5;
      if ((int)uVar5 < 0) {
        uVar2 = uVar5 + 3;
      }
      iVar1 = s1st_rand16();
      iVar6 = iVar6 + 1;
      *(gh_ushort *)
       ((iVar4 + ((int)(uVar5 + ((uVar5 & 0x80000000) != 0)) >> 1) +
        (((int)uVar2 >> 2) + iVar4) * uVar5) * 4 + *param_1 + 2) =
           ((gh_ushort)iVar1 & 0x1f) * 0x80 - 0x7c0;
    } while (iVar6 < 1);
  }
  return;
}

/* X1SARA21 0x06062774: LIB, 7 files */
LIBSYM(X1SARA21, 0x0606560C) extern u8 s2s_sara21_0606560C[];
LIBSYM(X1SARA21, 0x060663F4) extern u8 s2s_sara21_060663F4[];
LIBSYM(X1SARA21, 0x060663F8) extern u8 s2s_sara21_060663F8[];
LIBSYM(X1SARA21, 0x060663FA) extern u8 s2s_sara21_060663FA[];
LIB(X1SARA21, 0x06062774) void s2_sara21_06062774(gh_undefined4 param_1,gh_uint param_2)
{
  gh_uint uVar1;
  int iVar2;
  
  iVar2 = param_2 + ((int)param_2 / 0x18 + ((int)param_2 >> 0x1f) +
                    (gh_uint)((param_2 & 0x80000000) != 0)) * -0x18;
  (*(volatile u32 *)((u32)((u32)&s2s_sara21_0606560C))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s2s_sara21_060663F4)))));
  (*(volatile u32 *)((u32)((u32)&s2s_sara21_0606560C + 0x4))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s2s_sara21_060663F8)))));
  (*(volatile u32 *)((u32)((u32)&s2s_sara21_0606560C + 0x4))) = (*(volatile u32 *)((u32)((u32)&s2s_sara21_0606560C + 0x4))) + iVar2 * 0x30;
  (*(volatile u32 *)((u32)((u32)&s2s_sara21_0606560C + 0x8))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s2s_sara21_060663F8)))));
  (*(volatile u32 *)((u32)((u32)&s2s_sara21_0606560C + 0x8))) = (*(volatile u32 *)((u32)((u32)&s2s_sara21_0606560C + 0x8))) + iVar2 * 0x30;
  (*(volatile u32 *)((u32)((u32)&s2s_sara21_0606560C + 0xC))) = (0x18 - iVar2) * 0x18;
  (*(volatile u32 *)((u32)((u32)&s2s_sara21_0606560C + 0x10))) = 0;
  (*(volatile u32 *)((u32)((u32)&s2s_sara21_0606560C + 0x18))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s2s_sara21_060663F4)))));
  (*(volatile u32 *)((u32)((u32)&s2s_sara21_0606560C + 0x18))) = (0x17 - iVar2) * 0x30 + (*(volatile u32 *)((u32)((u32)&s2s_sara21_0606560C + 0x18)));
  (*(volatile u32 *)((u32)((u32)&s2s_sara21_0606560C + 0x1C))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s2s_sara21_060663F8)))));
  (*(volatile u32 *)((u32)((u32)&s2s_sara21_0606560C + 0x20))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s2s_sara21_060663F8)))));
  (*(volatile u32 *)((u32)((u32)&s2s_sara21_0606560C + 0x28))) = 0;
  (*(volatile u32 *)((u32)((u32)&s2s_sara21_0606560C + 0x24))) = iVar2 * 0x18;
  uVar1 = param_2 * 2;
  iVar2 = uVar1 + ((int)uVar1 / 0x18 + ((int)uVar1 >> 0x1f) + (gh_uint)((uVar1 & 0x80000000) != 0)) *
                  -0x18;
  (*(volatile u32 *)((u32)((u32)&s2s_sara21_0606560C + 0x30))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s2s_sara21_060663F4 + 0x2)))));
  (*(volatile u32 *)((u32)((u32)&s2s_sara21_0606560C + 0x34))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s2s_sara21_060663F8)))));
  (*(volatile u32 *)((u32)((u32)&s2s_sara21_0606560C + 0x34))) = (*(volatile u32 *)((u32)((u32)&s2s_sara21_0606560C + 0x34))) + iVar2 * 0x30;
  (*(volatile u32 *)((u32)((u32)&s2s_sara21_0606560C + 0x38))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s2s_sara21_060663FA)))));
  (*(volatile u32 *)((u32)((u32)&s2s_sara21_0606560C + 0x38))) = (*(volatile u32 *)((u32)((u32)&s2s_sara21_0606560C + 0x38))) + iVar2 * 0x30;
  (*(volatile u32 *)((u32)((u32)&s2s_sara21_0606560C + 0x3C))) = (0x18 - iVar2) * 0x18;
  (*(volatile u32 *)((u32)((u32)&s2s_sara21_0606560C + 0x40))) = 2;
  (*(volatile u32 *)((u32)((u32)&s2s_sara21_0606560C + 0x48))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s2s_sara21_060663F4 + 0x2)))));
  (*(volatile u32 *)((u32)((u32)&s2s_sara21_0606560C + 0x48))) = (0x17 - iVar2) * 0x30 + (*(volatile u32 *)((u32)((u32)&s2s_sara21_0606560C + 0x48)));
  (*(volatile u32 *)((u32)((u32)&s2s_sara21_0606560C + 0x4C))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s2s_sara21_060663F8)))));
  (*(volatile u32 *)((u32)((u32)&s2s_sara21_0606560C + 0x50))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s2s_sara21_060663FA)))));
  param_2 = param_2 * 3;
  (*(volatile u32 *)((u32)((u32)&s2s_sara21_0606560C + 0x54))) = iVar2 * 0x18;
  (*(volatile u32 *)((u32)((u32)&s2s_sara21_0606560C + 0x58))) = 2;
  iVar2 = param_2 + ((int)param_2 / 0x18 + ((int)param_2 >> 0x1f) +
                    (gh_uint)((param_2 & 0x80000000) != 0)) * -0x18;
  (*(volatile u32 *)((u32)((u32)&s2s_sara21_0606560C + 0x60))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s2s_sara21_060663FA + 0x4)))));
  (*(volatile u32 *)((u32)((u32)&s2s_sara21_0606560C + 0x64))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s2s_sara21_060663FA)))));
  (*(volatile u32 *)((u32)((u32)&s2s_sara21_0606560C + 0x64))) = (*(volatile u32 *)((u32)((u32)&s2s_sara21_0606560C + 0x64))) + iVar2 * 0x30;
  (*(volatile u32 *)((u32)((u32)&s2s_sara21_0606560C + 0x68))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s2s_sara21_060663FA)))));
  (*(volatile u32 *)((u32)((u32)&s2s_sara21_0606560C + 0x68))) = (*(volatile u32 *)((u32)((u32)&s2s_sara21_0606560C + 0x68))) + iVar2 * 0x30;
  (*(volatile u32 *)((u32)((u32)&s2s_sara21_0606560C + 0x6C))) = (0x18 - iVar2) * 0x18;
  (*(volatile u32 *)((u32)((u32)&s2s_sara21_0606560C + 0x70))) = 4;
  (*(volatile u32 *)((u32)((u32)&s2s_sara21_0606560C + 0x78))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s2s_sara21_060663FA + 0x4)))));
  (*(volatile u32 *)((u32)((u32)&s2s_sara21_0606560C + 0x78))) = (0x17 - iVar2) * 0x30 + (*(volatile u32 *)((u32)((u32)&s2s_sara21_0606560C + 0x78)));
  (*(volatile u32 *)((u32)((u32)&s2s_sara21_0606560C + 0x7C))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s2s_sara21_060663FA)))));
  (*(volatile u32 *)((u32)((u32)&s2s_sara21_0606560C + 0x80))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s2s_sara21_060663FA)))));
  (*(volatile u32 *)((u32)((u32)&s2s_sara21_0606560C + 0x84))) = iVar2 * 0x18;
  (*(volatile u32 *)((u32)((u32)&s2s_sara21_0606560C + 0x88))) = 4;
  return;
}

/* X1SARA21 0x060629E4: LIB, 7 files */
LIBSYM(X1SARA21, 0x060629DC) extern u8 s2s_sara21_060629DC[];
LIBSYM(X1SARA21, 0x0606560C) extern u8 s2s_sara21_0606560C[];
LIBSYM(X1SARA21, 0x06065624) extern u8 s2s_sara21_06065624[];
LIB(X1SARA21, 0x060629E4) void s2_sara21_060629E4(void)
{
  int a1;
  int iVar1;
  
  s1st_vdp1_slot_find_free();
  (*(volatile u32 *)((u32)((u32)&s2s_sara21_0606560C))) = ((s32 (*)())FN1ST(0x06013BEC))(0);
  (*(volatile u32 *)((u32)((u32)&s2s_sara21_0606560C + 0x4))) = ((s32 (*)())FN1ST(0x06013BEC))(0);
  (*(volatile u32 *)((u32)((u32)&s2s_sara21_0606560C + 0x8))) = ((s32 (*)())FN1ST(0x06013BEC))(0);
  (*(volatile u32 *)((u32)((u32)&s2s_sara21_0606560C + 0xC))) = 0x10000;
  (*(volatile u32 *)((u32)((u32)&s2s_sara21_0606560C + 0x10))) = 4;
  (*(volatile u32 *)((u32)((u32)&s2s_sara21_0606560C + 0x14))) = 0;
  (*(volatile u32 *)((u32)((u32)&s2s_sara21_06065624))) = ((s32 (*)())FN1ST(0x06013BEC))(0);
  (*(volatile u32 *)((u32)((u32)&s2s_sara21_06065624 + 0x4))) = ((s32 (*)())FN1ST(0x06013BEC))(0);
  (*(volatile u32 *)((u32)((u32)&s2s_sara21_06065624 + 0x8))) = ((s32 (*)())FN1ST(0x06013BEC))(0);
  (*(volatile u32 *)((u32)((u32)&s2s_sara21_06065624 + 0xC))) = 0;
  (*(volatile u32 *)((u32)((u32)&s2s_sara21_06065624 + 0x10))) = 4;
  (*(volatile u32 *)((u32)((u32)&s2s_sara21_06065624 + 0x14))) = 0;
  a1 = ((s32 (*)())FN1ST(0x06015174))(0x33,((u32)((u32)&s2s_sara21_0606560C)),0,100000);
  iVar1 = 0;
  do {
    ((s32 (*)())FN1ST(0x060152A0))(0x33,((u32)((u32)&s2s_sara21_06065624)),0);
    iVar1 = iVar1 + 1;
  } while (iVar1 < 0x1c);
  iVar1 = ((s32 (*)())FN1ST(0x060152A0))(0x33,((u32)((u32)&s2s_sara21_06065624)),0);
  ((s32 (*)())FN1ST(0x06015254))(iVar1,a1);
  iVar1 = s1st_text_cell_addr(10,10);
  ((s32 (*)())FN1ST(0x0600D298))(((u32)((u32)&s2s_sara21_060629DC)),iVar1);
  ((s32 (*)())FN1ST(0x06014E20))(a1);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1SARA22 ---- */
extern void s2_sara22_0605EB64(int param_1);
extern void s2_sara22_0605EBDC(int param_1);
extern int s2_sara22_060614E0(void);
/* X1SARA22 0x0605EB64: LIB, 2 files */
LIBSYM(X1SARA22, 0x060626BC) extern u8 s2s_sara22_060626BC[];
LIBSYM(X1SARA22, 0x060626C0) extern u8 s2s_sara22_060626C0[];
LIB(X1SARA22, 0x0605EB64) void s2_sara22_0605EB64(int param_1)
{
  int iVar1;
  
  iVar1 = ((s32 (*)())FN1ST(0x06005804))((int)(*(volatile s16 *)((u32)((u32)&s2s_sara22_060626BC))));
  iVar1 = s1st___sdivsi3(iVar1 - 0x10000,(*(volatile u32 *)((u32)((u32)&s2s_sara22_060626C0))));
  *(short *)(param_1 + 6) = (short)iVar1;
  (*(volatile s16 *)((u32)((u32)&s2s_sara22_060626BC))) = (*(volatile s16 *)((u32)((u32)&s2s_sara22_060626BC))) + 0x200;
  if ((*(volatile s16 *)((u32)((u32)&s2s_sara22_060626BC))) == 0) {
    iVar1 = s1st_rand_n(0x100);
    (*(volatile u32 *)((u32)((u32)&s2s_sara22_060626C0))) = 0x18;
    if ((iVar1 < 0xe1) && ((*(volatile u32 *)((u32)((u32)&s2s_sara22_060626C0))) = 0x40, 0xa0 < iVar1)) {
      (*(volatile u32 *)((u32)((u32)&s2s_sara22_060626C0))) = 0x30;
    }
  }
  return;
}

/* X1SARA22 0x0605EBDC: LIB, 2 files */
LIBSYM(X1SARA22, 0x060626E4) extern u8 s2s_sara22_060626E4[];
LIBSYM(X1SARA22, 0x060626E8) extern u8 s2s_sara22_060626E8[];
LIB(X1SARA22, 0x0605EBDC) void s2_sara22_0605EBDC(int param_1)
{
  int iVar1;
  
  iVar1 = ((s32 (*)())FN1ST(0x06005804))((int)(*(volatile s16 *)((u32)((u32)&s2s_sara22_060626E4))));
  iVar1 = s1st___sdivsi3(iVar1 - 0x10000,(*(volatile u32 *)((u32)((u32)&s2s_sara22_060626E8))));
  *(short *)(param_1 + 6) = (short)iVar1;
  (*(volatile s16 *)((u32)((u32)&s2s_sara22_060626E4))) = (*(volatile s16 *)((u32)((u32)&s2s_sara22_060626E4))) + 0x200;
  if ((*(volatile s16 *)((u32)((u32)&s2s_sara22_060626E4))) == 0) {
    iVar1 = s1st_rand_n(0x100);
    (*(volatile u32 *)((u32)((u32)&s2s_sara22_060626E8))) = 0x20;
    if ((iVar1 < 0xe1) && ((*(volatile u32 *)((u32)((u32)&s2s_sara22_060626E8))) = 0x40, 0xa0 < iVar1)) {
      (*(volatile u32 *)((u32)((u32)&s2s_sara22_060626E8))) = 0x30;
    }
  }
  return;
}

/* X1S2SRM2 0x0605E36C: LIB, 4 files */
LIBSYM(X1S2SRM2, 0x0606099C) extern u8 s2s_s2srm2_0606099C[];
LIB(X1S2SRM2, 0x0605E36C) void s2_s2srm2_0605E36C(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  ((s32 (*)())((u32)&s2s_s2srm2_0606099C))(6,0xffffffff);
  x002_cutscene_end();
  return;
}

/* X1S2SRM2 0x0605E3F0: LIB, 2 files */
LIBSYM(X1S2SRM2, 0x0606099C) extern u8 s2s_s2srm2_0606099C[];
LIB(X1S2SRM2, 0x0605E3F0) void s2_s2srm2_0605E3F0(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  ((s32 (*)())((u32)&s2s_s2srm2_0606099C))(8,0xffffffff);
  x002_cutscene_end();
  return;
}

/* X1S2SRM2 0x0605E6C8: LIB, 2 files */
LIBSYM(X1S2SRM2, 0x06062BD8) extern u8 s2s_s2srm2_06062BD8[];
LIBSYM(X1S2SRM2, 0x06062BDA) extern u8 s2s_s2srm2_06062BDA[];
LIBSYM(X1S2SRM2, 0x06062BDC) extern u8 s2s_s2srm2_06062BDC[];
LIBSYM(X1S2SRM2, 0x06062BDE) extern u8 s2s_s2srm2_06062BDE[];
LIBSYM(X1S2SRM2, 0x06062BE0) extern u8 s2s_s2srm2_06062BE0[];
LIBSYM(X1S2SRM2, 0x06062BE1) extern u8 s2s_s2srm2_06062BE1[];
LIBSYM(X1S2SRM2, 0x06062BE2) extern u8 s2s_s2srm2_06062BE2[];
LIBSYM(X1S2SRM2, 0x06062BE4) extern u8 s2s_s2srm2_06062BE4[];
LIBSYM(X1S2SRM2, 0x06062BE5) extern u8 s2s_s2srm2_06062BE5[];
LIBSYM(X1S2SRM2, 0x06062BE8) extern u8 s2s_s2srm2_06062BE8[];
LIBSYM(X1S2SRM2, 0x06062BEE) extern u8 s2s_s2srm2_06062BEE[];
LIB(X1S2SRM2, 0x0605E6C8) void s2_s2srm2_0605E6C8(void)
{
  short sVar1;
  gh_undefined1 *puVar2;
  char cVar3;
  char *pcVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  iVar5 = 0;
  puVar2 = (gh_undefined1 *)((u32)((u32)&s2s_s2srm2_06062BE0));
  do {
    *puVar2 = 0;
    iVar5 = iVar5 + 1;
    puVar2 = puVar2 + 1;
  } while (iVar5 < 0x10);
  switch(*(gh_undefined2 *)((*(volatile u32 *)0x0602A054) + 0x12)) {
  case 1:
    puVar2 = (gh_undefined1 *)((u32)((u32)&s2s_s2srm2_06062BE0));
    break;
  case 2:
    puVar2 = (gh_undefined1 *)((u32)((u32)&s2s_s2srm2_06062BE1));
    break;
  case 3:
    puVar2 = (gh_undefined1 *)((u32)((u32)&s2s_s2srm2_06062BE2));
    break;
  case 4:
    puVar2 = (gh_undefined1 *)((u32)((u32)&s2s_s2srm2_06062BE4));
    break;
  case 5:
    puVar2 = (gh_undefined1 *)((u32)((u32)&s2s_s2srm2_06062BE5));
    break;
  case 6:
    puVar2 = (gh_undefined1 *)((u32)((u32)&s2s_s2srm2_06062BE8));
    break;
  case 7:
  case 8:
    (*(volatile u8 *)((u32)((u32)&s2s_s2srm2_06062BE8 + 0x1))) = 1;
    (*(volatile u8 *)((u32)((u32)&s2s_s2srm2_06062BE8 + 0x2))) = 1;
    goto LAB_0605e76e;
  case 9:
    (*(volatile u8 *)((u32)((u32)&s2s_s2srm2_06062BE8 + 0x4))) = 1;
    (*(volatile u8 *)((u32)((u32)&s2s_s2srm2_06062BE8 + 0x5))) = 1;
    goto LAB_0605e76e;
  case 10:
    puVar2 = (gh_undefined1 *)((u32)((u32)&s2s_s2srm2_06062BEE));
    break;
  default:
    iVar5 = 0;
    puVar2 = (gh_undefined1 *)((u32)((u32)&s2s_s2srm2_06062BE0));
    do {
      *puVar2 = 1;
      iVar5 = iVar5 + 1;
      puVar2 = puVar2 + 1;
    } while (iVar5 < 0x10);
    goto LAB_0605e76e;
  }
  *puVar2 = 1;
LAB_0605e76e:
  (*(volatile s16 *)((u32)((u32)&s2s_s2srm2_06062BDC))) = 4;
  (*(volatile s16 *)((u32)((u32)&s2s_s2srm2_06062BD8))) = 4;
  (*(volatile s16 *)((u32)((u32)&s2s_s2srm2_06062BDE))) = -1;
  (*(volatile s16 *)((u32)((u32)&s2s_s2srm2_06062BDA))) = -1;
  iVar5 = 0;
  do {
    iVar7 = 0;
    do {
      iVar6 = iVar5 * 4 + iVar7;
      pcVar4 = (char *)(iVar6 + ((u32)((u32)&s2s_s2srm2_06062BE0)));
      if (*pcVar4 == '\0') {
        cVar3 = -0x34;
      }
      else {
        if (iVar7 < (*(volatile s16 *)((u32)((u32)&s2s_s2srm2_06062BD8)))) {
          (*(volatile s16 *)((u32)((u32)&s2s_s2srm2_06062BD8))) = (short)iVar7;
        }
        if ((short)(*(volatile s16 *)((u32)((u32)&s2s_s2srm2_06062BDA))) < iVar7) {
          (*(volatile s16 *)((u32)((u32)&s2s_s2srm2_06062BDA))) = (short)iVar7;
        }
        if (iVar5 < (*(volatile s16 *)((u32)((u32)&s2s_s2srm2_06062BDC)))) {
          (*(volatile s16 *)((u32)((u32)&s2s_s2srm2_06062BDC))) = (short)iVar5;
        }
        if ((short)(*(volatile s16 *)((u32)((u32)&s2s_s2srm2_06062BDE))) < iVar5) {
          (*(volatile s16 *)((u32)((u32)&s2s_s2srm2_06062BDE))) = (short)iVar5;
        }
        cVar3 = (char)iVar6 * '\x04' + -0x40;
      }
      iVar7 = iVar7 + 1;
      *pcVar4 = cVar3;
    } while (iVar7 < 4);
    iVar5 = iVar5 + 1;
  } while (iVar5 < 4);
  if ((*(volatile s16 *)((u32)((u32)&s2s_s2srm2_06062BD8))) == 4) {
    (*(volatile s16 *)((u32)((u32)&s2s_s2srm2_06062BDC))) = 0;
    (*(volatile s16 *)((u32)((u32)&s2s_s2srm2_06062BD8))) = 0;
    (*(volatile s16 *)((u32)((u32)&s2s_s2srm2_06062BDE))) = 0x800;
    (*(volatile s16 *)((u32)((u32)&s2s_s2srm2_06062BDA))) = 0x800;
  }
  else {
    (*(volatile s16 *)((u32)((u32)&s2s_s2srm2_06062BD8))) = (*(volatile s16 *)((u32)((u32)&s2s_s2srm2_06062BD8))) * 0x200;
    (*(volatile s16 *)((u32)((u32)&s2s_s2srm2_06062BDA))) = ((*(volatile s16 *)((u32)((u32)&s2s_s2srm2_06062BDA))) + 1) * 0x200;
    sVar1 = 3 - (*(volatile s16 *)((u32)((u32)&s2s_s2srm2_06062BDE)));
    (*(volatile s16 *)((u32)((u32)&s2s_s2srm2_06062BDE))) = (4 - (*(volatile s16 *)((u32)((u32)&s2s_s2srm2_06062BDC)))) * 0x200;
    (*(volatile s16 *)((u32)((u32)&s2s_s2srm2_06062BDC))) = sVar1 * 0x200;
    ((s32 (*)())FN1ST(0x0600CE84))(((u32)((u32)&s2s_s2srm2_06062BE0)));
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1SARA23 ---- */
extern gh_undefined4 s2_sara23_0605E1C0(int param_1);
extern gh_undefined4 s2_sara23_0605E26C(int param_1);
extern gh_undefined4 s2_sara23_0605E330(int param_1);
/* X1SARA23 0x0605E1C0: LIB, 2 files */
LIBSYM(X1SARA23, 0x060622A8) extern u8 s2s_sara23_060622A8[];
LIB(X1SARA23, 0x0605E1C0) gh_undefined4 s2_sara23_0605E1C0(int param_1)
{
  int iVar1;
  int iVar2;
  int iVar3;
  short sVar6;
  int iVar5;
  
  (*(volatile s32 *)((u32)((u32)&s2s_sara23_060622A8))) = (*(volatile s32 *)((u32)((u32)&s2s_sara23_060622A8))) + 1;
  /* x * 0x10000 / 360: mulsh by 0xB60B60B7, >>8 via the 0x06020DFC helper, and the sign-bit rounding term
     (Ghidra's register read after the helper was the dividend itself, still in r1) - a plain division */
  sVar6 = (short)(((s32)((*(volatile s32 *)((u32)((u32)&s2s_sara23_060622A8))) * 0x10000)) / 360);
  iVar5 = (int)sVar6;
  iVar1 = ((s32 (*)())FN1ST(0x060057E0))((s16)(iVar5));
  iVar2 = ((s32 (*)())FN1ST(0x060057E0))((s16)((int)(short)(sVar6 * 5)));
  iVar3 = ((s32 (*)())FN1ST(0x06005804))(iVar5);
  iVar5 = ((s32 (*)())FN1ST(0x06005804))(iVar5);
  *(int *)(param_1 + 0x3c) = *(int *)(param_1 + 0xc) + iVar1 * 0x28;
  iVar1 = iVar2 * 0x10 + (iVar3 * 0x78 - 0x900000U);
  *(int *)(param_1 + 0x10) = iVar1;
  *(int *)(param_1 + 0x40) = iVar1;
  *(int *)(param_1 + 0x44) = *(int *)(param_1 + 0x14) + iVar5 * 0x28;
  return 1;
}

/* X1SARA23 0x0605E26C: LIB, 2 files */
LIBSYM(X1SARA23, 0x060622C0) extern u8 s2s_sara23_060622C0[];
LIBSYM(X1SARA23, 0x060622C4) extern u8 s2s_sara23_060622C4[];
LIB(X1SARA23, 0x0605E26C) gh_undefined4 s2_sara23_0605E26C(int param_1)
{
  int iVar1;
  int iVar2;
  int iVar3;
  short sVar6;
  int iVar5;
  
  if ((*(volatile s32 *)((u32)((u32)&s2s_sara23_060622C4))) < 0xb) {
    (*(volatile s32 *)((u32)((u32)&s2s_sara23_060622C4))) = (*(volatile s32 *)((u32)((u32)&s2s_sara23_060622C4))) + 1;
  }
  else {
    (*(volatile s32 *)((u32)((u32)&s2s_sara23_060622C0))) = (*(volatile s32 *)((u32)((u32)&s2s_sara23_060622C0))) + 1;
      /* x * 0x10000 / 360: mulsh by 0xB60B60B7, >>8 via the 0x06020DFC helper, and the sign-bit rounding term
       (Ghidra's register read after the helper was the dividend itself, still in r1) - a plain division */
    sVar6 = (short)(((s32)((*(volatile s32 *)((u32)((u32)&s2s_sara23_060622C0))) * 0x10000)) / 360);
    iVar5 = (int)sVar6;
    iVar1 = ((s32 (*)())FN1ST(0x060057E0))((s16)(iVar5));
    iVar2 = ((s32 (*)())FN1ST(0x060057E0))((s16)((int)(short)(sVar6 * 5)));
    iVar3 = ((s32 (*)())FN1ST(0x06005804))(iVar5);
    iVar5 = ((s32 (*)())FN1ST(0x06005804))(iVar5);
    *(int *)(param_1 + 0x3c) = *(int *)(param_1 + 0xc) + iVar1 * 0x28;
    iVar1 = iVar2 * 0x10 + (iVar3 * 0x78 - 0x900000U);
    *(int *)(param_1 + 0x10) = iVar1;
    *(int *)(param_1 + 0x40) = iVar1;
    *(int *)(param_1 + 0x44) = *(int *)(param_1 + 0x14) + iVar5 * 0x28;
  }
  return 1;
}

/* X1SARA23 0x0605E330: LIB, 2 files */
LIBSYM(X1SARA23, 0x060622DC) extern u8 s2s_sara23_060622DC[];
LIBSYM(X1SARA23, 0x060622E0) extern u8 s2s_sara23_060622E0[];
LIB(X1SARA23, 0x0605E330) gh_undefined4 s2_sara23_0605E330(int param_1)
{
  int iVar1;
  int iVar2;
  int iVar3;
  short sVar6;
  int iVar5;
  
  if ((*(volatile s32 *)((u32)((u32)&s2s_sara23_060622E0))) < 0x1f) {
    (*(volatile s32 *)((u32)((u32)&s2s_sara23_060622E0))) = (*(volatile s32 *)((u32)((u32)&s2s_sara23_060622E0))) + 1;
  }
  else {
    (*(volatile s32 *)((u32)((u32)&s2s_sara23_060622DC))) = (*(volatile s32 *)((u32)((u32)&s2s_sara23_060622DC))) + 1;
      /* x * 0x10000 / 360: mulsh by 0xB60B60B7, >>8 via the 0x06020DFC helper, and the sign-bit rounding term
       (Ghidra's register read after the helper was the dividend itself, still in r1) - a plain division */
    sVar6 = (short)(((s32)((*(volatile s32 *)((u32)((u32)&s2s_sara23_060622DC))) * 0x10000)) / 360);
    iVar5 = (int)sVar6;
    iVar1 = ((s32 (*)())FN1ST(0x060057E0))((s16)(iVar5));
    iVar2 = ((s32 (*)())FN1ST(0x060057E0))((s16)((int)(short)(sVar6 * 5)));
    iVar3 = ((s32 (*)())FN1ST(0x06005804))(iVar5);
    iVar5 = ((s32 (*)())FN1ST(0x06005804))(iVar5);
    *(int *)(param_1 + 0x3c) = *(int *)(param_1 + 0xc) + iVar1 * 0x28;
    iVar1 = iVar2 * 0x10 + (iVar3 * 0x78 - 0x900000U);
    *(int *)(param_1 + 0x10) = iVar1;
    *(int *)(param_1 + 0x40) = iVar1;
    *(int *)(param_1 + 0x44) = *(int *)(param_1 + 0x14) + iVar5 * 0x28;
  }
  return 1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1S2SRM1 ---- */
extern gh_undefined4 s2_s2srm1_0605E06C(void);
extern int s2_s2srm1_0605E084(void);
extern int s2_s2srm1_0605E0FC(void);
extern void s2_s2srm1_0605E134(void);
extern void s2_s2srm1_0605E264(void);
extern void s2_s2srm1_0605E344(void);
extern void s2_s2srm1_0605E424(void);
extern void s2_s2srm1_0605E504(void);
extern void s2_s2srm1_0605E574(void);
extern void s2_s2srm1_0605E5E4(void);
extern void s2_s2srm1_0605E654(void);
extern void s2_s2srm1_0605E6C4(void);
extern void s2_s2srm1_0605E734(void);
extern void s2_s2srm1_0605E840(void);
extern void s2_s2srm1_0605E94C(void);
extern void s2_s2srm1_0605E98C(void);
extern void s2_s2srm1_06060BB8(char param_1);
extern void s2_s2srm1_06062EB0(int param_1,gh_dword param_2);
extern void s2_s2srm1_06062F68(gh_uint param_1,short param_2,short param_3);
extern void s2_s2srm1_06063154(gh_undefined4 param_1,gh_undefined4 param_2,gh_undefined4 param_3,gh_undefined4 param_4, gh_dword param_5);
extern int s2_s2srm1_06063254(int param_1);
/* X1S2SRM1 0x0605E06C: LIB, 2 files */
LIB(X1S2SRM1, 0x0605E06C) gh_undefined4 s2_s2srm1_0605E06C(void)
{
  gh_undefined4 uVar1;
  
  uVar1 = s2_s2srm1_06063254(0x9d9);
  return uVar1;
}

/* X1S2SRM1 0x0605E084: LIB, 2 files */
LIBSYM(X1S2SRM1, 0x060632C0) extern u8 s2s_s2srm1_060632C0[];
LIB(X1S2SRM1, 0x0605E084) int s2_s2srm1_0605E084(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  ((s32 (*)())((u32)&s2s_s2srm1_060632C0))(0x894);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* X1S2SRM1 0x0605E0FC: LIB, 2 files */
LIB(X1S2SRM1, 0x0605E0FC) int s2_s2srm1_0605E0FC(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  s2_s2srm1_06062EB0(2,0xffffffff);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* X1S2SRM1 0x0605E134: LIB, 2 files */
LIBSYM(X1S2SRM1, 0x06061AD4) extern u8 s2s_s2srm1_06061AD4[];
LIBSYM(X1S2SRM1, 0x06061B6C) extern u8 s2s_s2srm1_06061B6C[];
LIBSYM(X1S2SRM1, 0x06061BE4) extern u8 s2s_s2srm1_06061BE4[];
LIBSYM(X1S2SRM1, 0x060632EC) extern u8 s2s_s2srm1_060632EC[];
LIBSYM(X1S2SRM1, 0x0606331C) extern u8 s2s_s2srm1_0606331C[];
LIB(X1S2SRM1, 0x0605E134) void s2_s2srm1_0605E134(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x201);
  if (iVar1 == 0) {
    x002_cutscene_begin();
    ((s32 (*)())((u32)&s2s_s2srm1_06061B6C))(0x87,((u32)((u32)&s2s_s2srm1_0606331C)));
    ((s32 (*)())((u32)&s2s_s2srm1_06061B6C))(0x88,((u32)((u32)&s2s_s2srm1_060632EC)));
    ((s32 (*)())((u32)&s2s_s2srm1_06061BE4))(0x87);
    ((s32 (*)())((u32)&s2s_s2srm1_06061BE4))(0x88);
    iVar1 = ((s32 (*)())((u32)&s2s_s2srm1_06061AD4))(0x87);
    *(gh_undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = ((s32 (*)())((u32)&s2s_s2srm1_06061AD4))(0x88);
    *(gh_undefined1 *)(iVar1 + 0x5c) = 0;
    x002_flag_set(0x201);
    x002_cutscene_end();
  }
  return;
}

/* X1S2SRM1 0x0605E264: LIB, 2 files */
LIBSYM(X1S2SRM1, 0x06061AD4) extern u8 s2s_s2srm1_06061AD4[];
LIBSYM(X1S2SRM1, 0x06061B6C) extern u8 s2s_s2srm1_06061B6C[];
LIBSYM(X1S2SRM1, 0x06061BE4) extern u8 s2s_s2srm1_06061BE4[];
LIBSYM(X1S2SRM1, 0x0606331C) extern u8 s2s_s2srm1_0606331C[];
LIB(X1S2SRM1, 0x0605E264) void s2_s2srm1_0605E264(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x202);
  if (iVar1 == 0) {
    x002_cutscene_begin();
    ((s32 (*)())((u32)&s2s_s2srm1_06061B6C))(0x89,((u32)((u32)&s2s_s2srm1_0606331C)));
    ((s32 (*)())((u32)&s2s_s2srm1_06061BE4))(0x89);
    iVar1 = ((s32 (*)())((u32)&s2s_s2srm1_06061AD4))(0x89);
    *(gh_undefined1 *)(iVar1 + 0x5c) = 0;
    x002_flag_set(0x202);
    x002_cutscene_end();
  }
  return;
}

/* X1S2SRM1 0x0605E344: LIB, 3 files */
LIBSYM(X1S2SRM1, 0x06061AD4) extern u8 s2s_s2srm1_06061AD4[];
LIBSYM(X1S2SRM1, 0x06061B6C) extern u8 s2s_s2srm1_06061B6C[];
LIBSYM(X1S2SRM1, 0x06061BE4) extern u8 s2s_s2srm1_06061BE4[];
LIBSYM(X1S2SRM1, 0x0606331C) extern u8 s2s_s2srm1_0606331C[];
LIB(X1S2SRM1, 0x0605E344) void s2_s2srm1_0605E344(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x203);
  if (iVar1 == 0) {
    x002_cutscene_begin();
    ((s32 (*)())((u32)&s2s_s2srm1_06061B6C))(0x8b,((u32)((u32)&s2s_s2srm1_0606331C)));
    ((s32 (*)())((u32)&s2s_s2srm1_06061BE4))(0x8b);
    iVar1 = ((s32 (*)())((u32)&s2s_s2srm1_06061AD4))(0x8b);
    *(gh_undefined1 *)(iVar1 + 0x5c) = 0;
    x002_flag_set(0x203);
    x002_cutscene_end();
  }
  return;
}

/* X1S2SRM1 0x0605E424: LIB, 2 files */
LIBSYM(X1S2SRM1, 0x06061AD4) extern u8 s2s_s2srm1_06061AD4[];
LIBSYM(X1S2SRM1, 0x06061B6C) extern u8 s2s_s2srm1_06061B6C[];
LIBSYM(X1S2SRM1, 0x06061BE4) extern u8 s2s_s2srm1_06061BE4[];
LIBSYM(X1S2SRM1, 0x0606331C) extern u8 s2s_s2srm1_0606331C[];
LIB(X1S2SRM1, 0x0605E424) void s2_s2srm1_0605E424(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x204);
  if (iVar1 == 0) {
    x002_cutscene_begin();
    ((s32 (*)())((u32)&s2s_s2srm1_06061B6C))(0x8a,((u32)((u32)&s2s_s2srm1_0606331C)));
    ((s32 (*)())((u32)&s2s_s2srm1_06061BE4))(0x8a);
    iVar1 = ((s32 (*)())((u32)&s2s_s2srm1_06061AD4))(0x8a);
    *(gh_undefined1 *)(iVar1 + 0x5c) = 0;
    x002_flag_set(0x204);
    x002_cutscene_end();
  }
  return;
}

/* X1S2SRM1 0x0605E504: LIB, 2 files */
LIBSYM(X1S2SRM1, 0x06061AD4) extern u8 s2s_s2srm1_06061AD4[];
LIBSYM(X1S2SRM1, 0x06061B6C) extern u8 s2s_s2srm1_06061B6C[];
LIBSYM(X1S2SRM1, 0x06061BE4) extern u8 s2s_s2srm1_06061BE4[];
LIBSYM(X1S2SRM1, 0x060632EC) extern u8 s2s_s2srm1_060632EC[];
LIB(X1S2SRM1, 0x0605E504) void s2_s2srm1_0605E504(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x205);
  if (iVar1 == 0) {
    x002_cutscene_begin();
    ((s32 (*)())((u32)&s2s_s2srm1_06061B6C))(0x116,((u32)((u32)&s2s_s2srm1_060632EC)));
    ((s32 (*)())((u32)&s2s_s2srm1_06061BE4))(0x116);
    iVar1 = ((s32 (*)())((u32)&s2s_s2srm1_06061AD4))(0x116);
    *(gh_undefined1 *)(iVar1 + 0x5c) = 0;
    x002_flag_set(0x205);
    x002_cutscene_end();
  }
  return;
}

/* X1S2SRM1 0x0605E574: LIB, 2 files */
LIBSYM(X1S2SRM1, 0x06061AD4) extern u8 s2s_s2srm1_06061AD4[];
LIBSYM(X1S2SRM1, 0x06061B6C) extern u8 s2s_s2srm1_06061B6C[];
LIBSYM(X1S2SRM1, 0x06061BE4) extern u8 s2s_s2srm1_06061BE4[];
LIBSYM(X1S2SRM1, 0x0606331C) extern u8 s2s_s2srm1_0606331C[];
LIB(X1S2SRM1, 0x0605E574) void s2_s2srm1_0605E574(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x206);
  if (iVar1 == 0) {
    x002_cutscene_begin();
    ((s32 (*)())((u32)&s2s_s2srm1_06061B6C))(0x118,((u32)((u32)&s2s_s2srm1_0606331C)));
    ((s32 (*)())((u32)&s2s_s2srm1_06061BE4))(0x118);
    iVar1 = ((s32 (*)())((u32)&s2s_s2srm1_06061AD4))(0x118);
    *(gh_undefined1 *)(iVar1 + 0x5c) = 0;
    x002_flag_set(0x206);
    x002_cutscene_end();
  }
  return;
}

/* X1S2SRM1 0x0605E5E4: LIB, 2 files */
LIBSYM(X1S2SRM1, 0x06061AD4) extern u8 s2s_s2srm1_06061AD4[];
LIBSYM(X1S2SRM1, 0x06061B6C) extern u8 s2s_s2srm1_06061B6C[];
LIBSYM(X1S2SRM1, 0x06061BE4) extern u8 s2s_s2srm1_06061BE4[];
LIBSYM(X1S2SRM1, 0x060632EC) extern u8 s2s_s2srm1_060632EC[];
LIB(X1S2SRM1, 0x0605E5E4) void s2_s2srm1_0605E5E4(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x207);
  if (iVar1 == 0) {
    x002_cutscene_begin();
    ((s32 (*)())((u32)&s2s_s2srm1_06061B6C))(0x117,((u32)((u32)&s2s_s2srm1_060632EC)));
    ((s32 (*)())((u32)&s2s_s2srm1_06061BE4))(0x117);
    iVar1 = ((s32 (*)())((u32)&s2s_s2srm1_06061AD4))(0x117);
    *(gh_undefined1 *)(iVar1 + 0x5c) = 0;
    x002_flag_set(0x207);
    x002_cutscene_end();
  }
  return;
}

/* X1S2SRM1 0x0605E654: LIB, 2 files */
LIBSYM(X1S2SRM1, 0x06061AD4) extern u8 s2s_s2srm1_06061AD4[];
LIBSYM(X1S2SRM1, 0x06061B6C) extern u8 s2s_s2srm1_06061B6C[];
LIBSYM(X1S2SRM1, 0x06061BE4) extern u8 s2s_s2srm1_06061BE4[];
LIBSYM(X1S2SRM1, 0x060632EC) extern u8 s2s_s2srm1_060632EC[];
LIB(X1S2SRM1, 0x0605E654) void s2_s2srm1_0605E654(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x208);
  if (iVar1 == 0) {
    x002_cutscene_begin();
    ((s32 (*)())((u32)&s2s_s2srm1_06061B6C))(0x114,((u32)((u32)&s2s_s2srm1_060632EC)));
    ((s32 (*)())((u32)&s2s_s2srm1_06061BE4))(0x114);
    iVar1 = ((s32 (*)())((u32)&s2s_s2srm1_06061AD4))(0x114);
    *(gh_undefined1 *)(iVar1 + 0x5c) = 0;
    x002_flag_set(0x208);
    x002_cutscene_end();
  }
  return;
}

/* X1S2SRM1 0x0605E6C4: LIB, 2 files */
LIBSYM(X1S2SRM1, 0x06061AD4) extern u8 s2s_s2srm1_06061AD4[];
LIBSYM(X1S2SRM1, 0x06061B6C) extern u8 s2s_s2srm1_06061B6C[];
LIBSYM(X1S2SRM1, 0x06061BE4) extern u8 s2s_s2srm1_06061BE4[];
LIBSYM(X1S2SRM1, 0x0606331C) extern u8 s2s_s2srm1_0606331C[];
LIB(X1S2SRM1, 0x0605E6C4) void s2_s2srm1_0605E6C4(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x209);
  if (iVar1 == 0) {
    x002_cutscene_begin();
    ((s32 (*)())((u32)&s2s_s2srm1_06061B6C))(0x115,((u32)((u32)&s2s_s2srm1_0606331C)));
    ((s32 (*)())((u32)&s2s_s2srm1_06061BE4))(0x115);
    iVar1 = ((s32 (*)())((u32)&s2s_s2srm1_06061AD4))(0x115);
    *(gh_undefined1 *)(iVar1 + 0x5c) = 0;
    x002_flag_set(0x209);
    x002_cutscene_end();
  }
  return;
}

/* X1S2SRM1 0x0605E734: LIB, 2 files */
LIBSYM(X1S2SRM1, 0x06060CE8) extern u8 s2s_s2srm1_06060CE8[];
LIBSYM(X1S2SRM1, 0x06060D40) extern u8 s2s_s2srm1_06060D40[];
LIB(X1S2SRM1, 0x0605E734) void s2_s2srm1_0605E734(void)
{
  gh_undefined2 *puVar1;
  int iVar2;
  
  x002_cutscene_begin();
  s1st_sound_cmd(0x20c);
  (*(volatile u32 *)0x06023AF4) = 0xf;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xf);
  s1st_fade_wait();
  s1st_task_remove(((u32)((u32)&s2s_s2srm1_06060CE8)));
  ((s32 (*)())((u32)&s2s_s2srm1_06060D40))(2);
  x022_actor_set_pos(0x14,0x1100000,0x2200000);
  x022_actor_turn_to(0x14,0x4000);
  s2_s2srm1_0605E98C();
  iVar2 = x022_camera_obj();
  *(gh_undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_move(0x1100000,0xffc00000,0x2200000,0);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x8000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  return;
}

/* X1S2SRM1 0x0605E840: LIB, 2 files */
LIBSYM(X1S2SRM1, 0x06060CE8) extern u8 s2s_s2srm1_06060CE8[];
LIBSYM(X1S2SRM1, 0x06060D40) extern u8 s2s_s2srm1_06060D40[];
LIB(X1S2SRM1, 0x0605E840) void s2_s2srm1_0605E840(void)
{
  gh_undefined2 *puVar1;
  int iVar2;
  
  x002_cutscene_begin();
  s1st_sound_cmd(0x20c);
  (*(volatile u32 *)0x06023AF4) = 0xf;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xf);
  s1st_fade_wait();
  s1st_task_remove(((u32)((u32)&s2s_s2srm1_06060CE8)));
  ((s32 (*)())((u32)&s2s_s2srm1_06060D40))(1);
  x022_actor_set_pos(0x14,0x1300000,0x5e00000);
  x022_actor_turn_to(0x14,0x4000);
  s2_s2srm1_0605E98C();
  iVar2 = x022_camera_obj();
  *(gh_undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_move(0x1300000,0xffc00000,0x5e00000,0);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0xc000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  return;
}

/* X1S2SRM1 0x0605E94C: LIB, 3 files */
LIBSYM(X1S2SRM1, 0x06061AD4) extern u8 s2s_s2srm1_06061AD4[];
LIBSYM(X1S2SRM1, 0x060636AC) extern u8 s2s_s2srm1_060636AC[];
LIBSYM(X1S2SRM1, 0x06064824) extern u8 s2s_s2srm1_06064824[];
LIB(X1S2SRM1, 0x0605E94C) void s2_s2srm1_0605E94C(void)
{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 0;
  do {
    iVar2 = ((s32 (*)())((u32)&s2s_s2srm1_06061AD4))(*(gh_undefined4 *)(iVar3 * 4 + ((u32)((u32)&s2s_s2srm1_060636AC))));
    iVar1 = iVar3 * 2;
    iVar3 = iVar3 + 1;
    *(gh_undefined2 *)(iVar1 + ((u32)((u32)&s2s_s2srm1_06064824))) = *(gh_undefined2 *)(iVar2 + 8);
  } while (iVar3 < 10);
  return;
}

/* X1S2SRM1 0x0605E98C: LIB, 2 files */
LIBSYM(X1S2SRM1, 0x06061AD4) extern u8 s2s_s2srm1_06061AD4[];
LIBSYM(X1S2SRM1, 0x060636AC) extern u8 s2s_s2srm1_060636AC[];
LIBSYM(X1S2SRM1, 0x060636D4) extern u8 s2s_s2srm1_060636D4[];
LIBSYM(X1S2SRM1, 0x06064824) extern u8 s2s_s2srm1_06064824[];
LIB(X1S2SRM1, 0x0605E98C) void s2_s2srm1_0605E98C(void)
{
  int iVar1;
  gh_undefined4 *puVar2;
  int iVar3;
  
  iVar3 = 0;
  do {
    puVar2 = (gh_undefined4 *)(iVar3 * 4 + ((u32)((u32)&s2s_s2srm1_060636AC)));
    iVar1 = ((s32 (*)())((u32)&s2s_s2srm1_06061AD4))(*puVar2);
    *(gh_undefined2 *)(iVar1 + 8) = *(gh_undefined2 *)(iVar3 * 2 + ((u32)((u32)&s2s_s2srm1_06064824)));
    iVar1 = ((s32 (*)())((u32)&s2s_s2srm1_06061AD4))(*puVar2);
    *(gh_undefined1 *)(iVar1 + 0x5c) = 3;
    if (iVar3 < 9) {
      x002_flag_clear(*(int *)(iVar3 * 4 + ((u32)((u32)&s2s_s2srm1_060636D4))));
    }
    iVar3 = iVar3 + 1;
  } while (iVar3 < 10);
  return;
}

/* X1S2SRM1 0x06060BB8: LIB, 2 files */
LIBSYM(X1S2SRM1, 0x06064838) extern u8 s2s_s2srm1_06064838[];
LIBSYM(X1S2SRM1, 0x0606483A) extern u8 s2s_s2srm1_0606483A[];
LIBSYM(X1S2SRM1, 0x0606483C) extern u8 s2s_s2srm1_0606483C[];
LIBSYM(X1S2SRM1, 0x0606483E) extern u8 s2s_s2srm1_0606483E[];
LIBSYM(X1S2SRM1, 0x06064844) extern u8 s2s_s2srm1_06064844[];
LIB(X1S2SRM1, 0x06060BB8) void s2_s2srm1_06060BB8(char param_1)
{
  short sVar1;
  gh_undefined1 *puVar2;
  char cVar3;
  char *pcVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  iVar5 = 0;
  puVar2 = (gh_undefined1 *)((u32)((u32)&s2s_s2srm1_06064844));
  do {
    *puVar2 = 0;
    iVar5 = iVar5 + 1;
    puVar2 = puVar2 + 1;
  } while (iVar5 < 0x10);
  if (param_1 == '\x01') {
    (*(volatile u8 *)((u32)((u32)&s2s_s2srm1_06064844))) = 1;
    (*(volatile u8 *)((u32)((u32)&s2s_s2srm1_06064844 + 0x1))) = 1;
    (*(volatile u8 *)((u32)((u32)&s2s_s2srm1_06064844 + 0x4))) = 1;
    puVar2 = &(*(volatile u8 *)((u32)((u32)&s2s_s2srm1_06064844 + 0x5)));
  }
  else {
    (*(volatile u8 *)((u32)((u32)&s2s_s2srm1_06064844 + 0x8))) = 1;
    (*(volatile u8 *)((u32)((u32)&s2s_s2srm1_06064844 + 0x9))) = 1;
    (*(volatile u8 *)((u32)((u32)&s2s_s2srm1_06064844 + 0xC))) = 1;
    puVar2 = &(*(volatile u8 *)((u32)((u32)&s2s_s2srm1_06064844 + 0xD)));
  }
  *puVar2 = 1;
  (*(volatile s16 *)((u32)((u32)&s2s_s2srm1_0606483C))) = 4;
  (*(volatile s16 *)((u32)((u32)&s2s_s2srm1_06064838))) = 4;
  (*(volatile s16 *)((u32)((u32)&s2s_s2srm1_0606483E))) = -1;
  (*(volatile s16 *)((u32)((u32)&s2s_s2srm1_0606483A))) = -1;
  iVar5 = 0;
  do {
    iVar7 = 0;
    do {
      iVar6 = iVar5 * 4 + iVar7;
      pcVar4 = (char *)(iVar6 + ((u32)((u32)&s2s_s2srm1_06064844)));
      if (*pcVar4 == '\0') {
        cVar3 = -0x34;
      }
      else {
        if (iVar7 < (*(volatile s16 *)((u32)((u32)&s2s_s2srm1_06064838)))) {
          (*(volatile s16 *)((u32)((u32)&s2s_s2srm1_06064838))) = (short)iVar7;
        }
        if ((short)(*(volatile s16 *)((u32)((u32)&s2s_s2srm1_0606483A))) < iVar7) {
          (*(volatile s16 *)((u32)((u32)&s2s_s2srm1_0606483A))) = (short)iVar7;
        }
        if (iVar5 < (*(volatile s16 *)((u32)((u32)&s2s_s2srm1_0606483C)))) {
          (*(volatile s16 *)((u32)((u32)&s2s_s2srm1_0606483C))) = (short)iVar5;
        }
        if ((short)(*(volatile s16 *)((u32)((u32)&s2s_s2srm1_0606483E))) < iVar5) {
          (*(volatile s16 *)((u32)((u32)&s2s_s2srm1_0606483E))) = (short)iVar5;
        }
        cVar3 = (char)iVar6 * '\x04' + -0x40;
      }
      iVar7 = iVar7 + 1;
      *pcVar4 = cVar3;
    } while (iVar7 < 4);
    iVar5 = iVar5 + 1;
  } while (iVar5 < 4);
  if ((*(volatile s16 *)((u32)((u32)&s2s_s2srm1_06064838))) == 4) {
    (*(volatile s16 *)((u32)((u32)&s2s_s2srm1_0606483C))) = 0;
    (*(volatile s16 *)((u32)((u32)&s2s_s2srm1_06064838))) = 0;
    (*(volatile s16 *)((u32)((u32)&s2s_s2srm1_0606483E))) = 0x800;
    (*(volatile s16 *)((u32)((u32)&s2s_s2srm1_0606483A))) = 0x800;
  }
  else {
    (*(volatile s16 *)((u32)((u32)&s2s_s2srm1_06064838))) = (*(volatile s16 *)((u32)((u32)&s2s_s2srm1_06064838))) * 0x200;
    (*(volatile s16 *)((u32)((u32)&s2s_s2srm1_0606483A))) = ((*(volatile s16 *)((u32)((u32)&s2s_s2srm1_0606483A))) + 1) * 0x200;
    sVar1 = 3 - (*(volatile s16 *)((u32)((u32)&s2s_s2srm1_0606483E)));
    (*(volatile s16 *)((u32)((u32)&s2s_s2srm1_0606483E))) = (4 - (*(volatile s16 *)((u32)((u32)&s2s_s2srm1_0606483C)))) * 0x200;
    (*(volatile s16 *)((u32)((u32)&s2s_s2srm1_0606483C))) = sVar1 * 0x200;
    ((s32 (*)())FN1ST(0x0600CE84))(((u32)((u32)&s2s_s2srm1_06064844)));
  }
  return;
}

/* X1S2SRM1 0x06062EB0: LIB, 2 files */
LIB(X1S2SRM1, 0x06062EB0) void s2_s2srm1_06062EB0(int param_1,gh_dword param_2)
{
  gh_uint uVar1;
  int iVar2;
  
  if (param_2 == 0xffffffff) {
    uVar1 = s1st_rand16();
    iVar2 = uVar1 + ((int)uVar1 / 0xc + ((int)uVar1 >> 0x1f) + (gh_uint)((uVar1 & 0x80000000) != 0)) *
                    -0xc;
    if (iVar2 < 10) {
      param_2 = iVar2 + 0x9dc;
    }
    else {
      param_2 = 0x908;
    }
  }
  x002_flag_set(param_1 + 0x2c0);
  s1st_sound_cmd(0x24e);
  x022_wait(0xc);
  (*(volatile u32 *)0x06023B04) = param_2;
  x022_say(-1,0x80);
  x002_flag_clear(param_1 + 0x2c0);
  s1st_sound_cmd(0x20e);
  x002_flag_clear(0x141);
  return;
}

/* X1S2SRM1 0x06062F68: LIB, 2 files */
LIB(X1S2SRM1, 0x06062F68) void s2_s2srm1_06062F68(gh_uint param_1,short param_2,short param_3)
{
  gh_undefined1 uVar1;
  int a0;
  int iVar2;
  int iVar3;
  
  a0 = (int)param_2;
  uVar1 = *(gh_undefined1 *)((*(volatile u32 *)0x0602A054) + 0x100);
  iVar2 = x002_flag_test((s16)(a0));
  if (iVar2 == 0) {
    s1st_sound_cmd(0x108);
    x003_msg_arg_set((u8)((int)uVar1),1);
    x003_msg_arg_set(param_1 & 0xfff,5);
    x003_msg_window(0x9db,0xa0,0x90,1);
    iVar2 = (*(volatile u32 *)0x0602A054);
    iVar3 = *(int *)((*(volatile u32 *)0x0602A054) + 0xc) + (param_1 & 0xffff);
    *(int *)((*(volatile u32 *)0x0602A054) + 0xc) = iVar3;
    if (iVar3 < 0) {
      *(gh_undefined4 *)(iVar2 + 0xc) = 0;
    }
    if ((int)999999 < *(int *)((*(volatile u32 *)0x0602A054) + 0xc)) {
      *(gh_dword *)((*(volatile u32 *)0x0602A054) + 0xc) = 999999;
    }
    if (a0 != -1) {
      x002_flag_set(a0);
    }
  }
  else {
    x003_msg_window((int)param_3 + 0x9da,0xa0,0x90,1);
  }
  return;
}

/* X1S2SRM1 0x06063154: LIB, 2 files */
LIBSYM(X1S2SRM1, 0x06061EF8) extern u8 s2s_s2srm1_06061EF8[];
LIBSYM(X1S2SRM1, 0x06061F74) extern u8 s2s_s2srm1_06061F74[];
LIBSYM(X1S2SRM1, 0x060639D8) extern u8 s2s_s2srm1_060639D8[];
LIBSYM(X1S2SRM1, 0x06064804) extern u8 s2s_s2srm1_06064804[];
LIB(X1S2SRM1, 0x06063154) void s2_s2srm1_06063154(gh_undefined4 param_1,gh_undefined4 param_2,gh_undefined4 param_3,gh_undefined4 param_4, gh_dword param_5)
{
  gh_uint uVar1;
  int iVar2;
  
  if (param_5 == 0xffffffff) {
    uVar1 = s1st_rand16();
    iVar2 = uVar1 + ((int)uVar1 / 0xb + ((int)uVar1 >> 0x1f) + (gh_uint)((uVar1 & 0x80000000) != 0)) *
                    -0xb;
    if (iVar2 < 10) {
      param_5 = iVar2 + 0x9dc;
    }
    else {
      param_5 = 0x908;
    }
  }
  (*(volatile u32 *)((u32)((u32)&s2s_s2srm1_060639D8))) = 0;
  s1st_task_add(((u32)((u32)&s2s_s2srm1_06061F74)),0x100);
  (*(volatile u32 *)((u32)((u32)&s2s_s2srm1_06064804))) = param_2;
  (*(volatile u32 *)((u32)((u32)&s2s_s2srm1_06064804 + 0x4))) = param_3;
  (*(volatile u32 *)((u32)((u32)&s2s_s2srm1_06064804 + 0x8))) = param_4;
  ((s32 (*)())((u32)&s2s_s2srm1_06061EF8))(((u32)((u32)&s2s_s2srm1_06064804)));
  s1st_sound_cmd(0x207);
  x022_wait(0xc);
  (*(volatile u32 *)0x06023B04) = param_5;
  x022_say(-1,0x80);
  (*(volatile u32 *)((u32)((u32)&s2s_s2srm1_06064804 + 0x4))) = param_4;
  (*(volatile u32 *)((u32)((u32)&s2s_s2srm1_06064804 + 0x8))) = param_3;
  ((s32 (*)())((u32)&s2s_s2srm1_06061EF8))(((u32)((u32)&s2s_s2srm1_06064804)));
  x002_flag_clear(0x141);
  x022_wait(3);
  s1st_sound_cmd(0x216);
  s1st_task_remove(((u32)((u32)&s2s_s2srm1_06061F74)));
  return;
}

/* X1S2SRM1 0x06063254: LIB, 2 files */
LIBSYM(X1S2SRM1, 0x06064818) extern u8 s2s_s2srm1_06064818[];
LIB(X1S2SRM1, 0x06063254) int s2_s2srm1_06063254(int param_1)
{
  gh_uint uVar1;
  int iVar2;
  
  if (param_1 == -1) {
    uVar1 = s1st_rand16();
    param_1 = *(int *)(uVar1 * 4 +
                       ((int)uVar1 / 3 + ((int)uVar1 >> 0x1f) + (gh_uint)((uVar1 & 0x80000000) != 0)) *
                       -0xc + ((u32)((u32)&s2s_s2srm1_06064818))) + 0x9da;
  }
  (*(volatile u32 *)0x06023B04) = param_1;
  x022_say(-1,0x80);
  iVar2 = x002_flag_clear(0x141);
  return iVar2;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1SERM23 ---- */
extern int s2_serm23_0605E164(void);
extern int s2_serm23_0605E190(void);
extern void s2_serm23_0605E444(void);
/* X1SERM23 0x0605E164: LIB, 2 files */
LIBSYM(X1SERM23, 0x0605F954) extern u8 s2s_serm23_0605F954[];
LIB(X1SERM23, 0x0605E164) int s2_serm23_0605E164(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  ((s32 (*)())((u32)&s2s_serm23_0605F954))(7,5,0x7a1);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* X1SERM23 0x0605E190: LIB, 2 files */
LIBSYM(X1SERM23, 0x0605F7D4) extern u8 s2s_serm23_0605F7D4[];
LIB(X1SERM23, 0x0605E190) int s2_serm23_0605E190(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  ((s32 (*)())((u32)&s2s_serm23_0605F7D4))(8,0xffffffff);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* X1SERM23 0x0605E444: LIB, 2 files */
LIBSYM(X1SERM23, 0x060616EC) extern u8 s2s_serm23_060616EC[];
LIBSYM(X1SERM23, 0x060616FC) extern u8 s2s_serm23_060616FC[];
LIBSYM(X1SERM23, 0x06061978) extern u8 s2s_serm23_06061978[];
LIBSYM(X1SERM23, 0x0606197A) extern u8 s2s_serm23_0606197A[];
LIBSYM(X1SERM23, 0x0606197C) extern u8 s2s_serm23_0606197C[];
LIBSYM(X1SERM23, 0x0606197E) extern u8 s2s_serm23_0606197E[];
LIB(X1SERM23, 0x0605E444) void s2_serm23_0605E444(void)
{
  int iVar1;
  int a0;
  gh_dword a0_00;
  
  a0_00 = 0;
  (*(volatile u16 *)((u32)((u32)&s2s_serm23_06061978))) = 0;
  (*(volatile u16 *)((u32)((u32)&s2s_serm23_0606197A))) = 0;
  (*(volatile u16 *)((u32)((u32)&s2s_serm23_0606197C))) = 0x800;
  (*(volatile u16 *)((u32)((u32)&s2s_serm23_0606197E))) = 0x800;
  iVar1 = x002_flag_test(0x30d);
  if (iVar1 == 0) {
    a0 = 0x30e;
    iVar1 = x002_flag_test(0x30e);
    if (iVar1 == 0) goto LAB_0605e4b0;
    (*(volatile u16 *)((u32)((u32)&s2s_serm23_06061978))) = 0x200;
    (*(volatile u16 *)((u32)((u32)&s2s_serm23_0606197C))) = 0x3ff;
    a0_00 = ((u32)((u32)&s2s_serm23_060616FC));
  }
  else {
    (*(volatile u16 *)((u32)((u32)&s2s_serm23_06061978))) = 0;
    (*(volatile u16 *)((u32)((u32)&s2s_serm23_0606197C))) = 0x1ff;
    a0_00 = ((u32)((u32)&s2s_serm23_060616EC));
    a0 = 0x30d;
  }
  (*(volatile u16 *)((u32)((u32)&s2s_serm23_0606197E))) = 0x7ff;
  (*(volatile u16 *)((u32)((u32)&s2s_serm23_0606197A))) = 0x400;
  x002_flag_clear(a0);
LAB_0605e4b0:
  if (a0_00 != 0) {
    ((s32 (*)())FN1ST(0x0600CE84))(a0_00);
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1SERM21 ---- */
extern void s2_serm21_0605E140(void);
extern void s2_serm21_0605E17C(void);
extern int s2_serm21_0605E88C(void);
extern int s2_serm21_0605E8B8(void);
extern void s2_serm21_0605EA34(void);
extern gh_undefined4 s2_serm21_0605EB6C(void);
/* X1SERM21 0x0605E140: LIB, 2 files */
LIB(X1SERM21, 0x0605E140) void s2_serm21_0605E140(void)
{
  gh_undefined4 pipe_r0;
  
  x002_prefetch_exit(2);
  x002_flag_set(0x301);
  pipe_r0 = ((s32 (*)())s1st_sound_cmd)(0x20c);
  *(gh_undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
  return;
}

/* X1SERM21 0x0605E17C: LIB, 2 files */
LIB(X1SERM21, 0x0605E17C) void s2_serm21_0605E17C(void)
{
  gh_undefined4 pipe_r0;
  
  x002_prefetch_exit(3);
  x002_flag_set(0x300);
  pipe_r0 = ((s32 (*)())s1st_sound_cmd)(0x20c);
  *(gh_undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 3;
  return;
}

/* X1SERM21 0x0605E88C: LIB, 2 files */
LIBSYM(X1SERM21, 0x060600BC) extern u8 s2s_serm21_060600BC[];
LIB(X1SERM21, 0x0605E88C) int s2_serm21_0605E88C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  ((s32 (*)())((u32)&s2s_serm21_060600BC))(2,10,0x7a0);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* X1SERM21 0x0605E8B8: LIB, 2 files */
LIBSYM(X1SERM21, 0x0605FF3C) extern u8 s2s_serm21_0605FF3C[];
LIB(X1SERM21, 0x0605E8B8) int s2_serm21_0605E8B8(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  ((s32 (*)())((u32)&s2s_serm21_0605FF3C))(3,0xffffffff);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* X1SERM21 0x0605EA34: LIB, 2 files */
LIBSYM(X1SERM21, 0x06061420) extern u8 s2s_serm21_06061420[];
LIBSYM(X1SERM21, 0x06061430) extern u8 s2s_serm21_06061430[];
LIBSYM(X1SERM21, 0x06061440) extern u8 s2s_serm21_06061440[];
LIBSYM(X1SERM21, 0x06061450) extern u8 s2s_serm21_06061450[];
LIBSYM(X1SERM21, 0x060622B0) extern u8 s2s_serm21_060622B0[];
LIBSYM(X1SERM21, 0x060622B2) extern u8 s2s_serm21_060622B2[];
LIBSYM(X1SERM21, 0x060622B4) extern u8 s2s_serm21_060622B4[];
LIBSYM(X1SERM21, 0x060622B6) extern u8 s2s_serm21_060622B6[];
LIB(X1SERM21, 0x0605EA34) void s2_serm21_0605EA34(void)
{
  int iVar1;
  gh_dword a0;
  int a0_00;
  
  (*(volatile u16 *)((u32)((u32)&s2s_serm21_060622B0))) = 0;
  (*(volatile u16 *)((u32)((u32)&s2s_serm21_060622B2))) = 0;
  (*(volatile u16 *)((u32)((u32)&s2s_serm21_060622B4))) = 0x800;
  (*(volatile u16 *)((u32)((u32)&s2s_serm21_060622B6))) = 0x800;
  a0_00 = 0x303;
  iVar1 = x002_flag_test(0x303);
  if (iVar1 == 0) {
    a0_00 = 0x302;
    iVar1 = x002_flag_test(0x302);
    if (iVar1 == 0) {
      a0_00 = 0x301;
      iVar1 = x002_flag_test(0x301);
      if (iVar1 == 0) {
        (*(volatile u16 *)((u32)((u32)&s2s_serm21_060622B2))) = 0x600;
        (*(volatile u16 *)((u32)((u32)&s2s_serm21_060622B6))) = 0x7ff;
        a0 = ((u32)((u32)&s2s_serm21_06061420));
        a0_00 = 0x300;
      }
      else {
        (*(volatile u16 *)((u32)((u32)&s2s_serm21_060622B2))) = 0x400;
        (*(volatile u16 *)((u32)((u32)&s2s_serm21_060622B6))) = 0x5ff;
        a0 = ((u32)((u32)&s2s_serm21_06061430));
      }
    }
    else {
      (*(volatile u16 *)((u32)((u32)&s2s_serm21_060622B2))) = 0x200;
      (*(volatile u16 *)((u32)((u32)&s2s_serm21_060622B6))) = 0x3ff;
      a0 = ((u32)((u32)&s2s_serm21_06061440));
    }
  }
  else {
    (*(volatile u16 *)((u32)((u32)&s2s_serm21_060622B2))) = 0;
    (*(volatile u16 *)((u32)((u32)&s2s_serm21_060622B6))) = 0x1ff;
    a0 = ((u32)((u32)&s2s_serm21_06061450));
  }
  x002_flag_clear(a0_00);
  if (a0 != 0) {
    ((s32 (*)())FN1ST(0x0600CE84))(a0);
  }
  return;
}

/* X1SERM21 0x0605EB6C: LIB, 6 files */
LIBSYM(X1SERM21, 0x0605E9C8) extern u8 s2s_serm21_0605E9C8[];
LIBSYM(X1SERM21, 0x0605EB14) extern u8 s2s_serm21_0605EB14[];
LIBSYM(X1SERM21, 0x0605F5D4) extern u8 s2s_serm21_0605F5D4[];
LIB(X1SERM21, 0x0605EB6C) gh_undefined4 s2_serm21_0605EB6C(void)
{
  ((s32 (*)())((u32)&s2s_serm21_0605E9C8))();
  s1st_task_add(((u32)((u32)&s2s_serm21_0605F5D4)),0x100);
  s2_serm21_0605EA34();
  s1st_task_add(((u32)((u32)&s2s_serm21_0605EB14)),0x100);
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1SHASI5 ---- */
extern gh_undefined4 s2_shasi5_0605E134(void);
/* X1SHASI5 0x0605E134: LIB, 2 files */
LIBSYM(X1SHASI5, 0x0605EB3C) extern u8 s2s_shasi5_0605EB3C[];
LIBSYM(X1SHASI5, 0x0605EBBC) extern u8 s2s_shasi5_0605EBBC[];
LIBSYM(X1SHASI5, 0x0605F104) extern u8 s2s_shasi5_0605F104[];
LIBSYM(X1SHASI5, 0x0605F200) extern u8 s2s_shasi5_0605F200[];
LIBSYM(X1SHASI5, 0x0605F758) extern u8 s2s_shasi5_0605F758[];
LIBSYM(X1SHASI5, 0x060603CC) extern u8 s2s_shasi5_060603CC[];
LIBSYM(X1SHASI5, 0x060603EC) extern u8 s2s_shasi5_060603EC[];
LIBSYM(X1SHASI5, 0x060612A0) extern u8 s2s_shasi5_060612A0[];
LIBSYM(X1SHASI5, 0x060612A4) extern u8 s2s_shasi5_060612A4[];
LIBSYM(X1SHASI5, 0x060612A8) extern u8 s2s_shasi5_060612A8[];
LIB(X1SHASI5, 0x0605E134) gh_undefined4 s2_shasi5_0605E134(void)
{
  gh_undefined4 uVar1;
  
  (*(char *volatile *)((u32)((u32)&s2s_shasi5_060612A8))) = (char *)*(*(u32 *volatile *)0x00290000);
  if ((((int)*(*(char *volatile *)((u32)((u32)&s2s_shasi5_060612A8))) & 2U) == 0) || (((int)*(*(char *volatile *)((u32)((u32)&s2s_shasi5_060612A8))) & 0x80U) != 0)) {
    (*(volatile u32 *)((u32)((u32)&s2s_shasi5_060612A4))) = 0x29210c;
    (*(volatile u16 *)((u32)((u32)&s2s_shasi5_060612A0))) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)((u32)((u32)&s2s_shasi5_060612A4))) = 0x60a000c;
    (*(volatile u16 *)((u32)((u32)&s2s_shasi5_060612A0))) = (*(volatile s16 *)0x060A0008);
  }
  ((s32 (*)())((u32)&s2s_shasi5_0605EB3C))();
  ((s32 (*)())((u32)&s2s_shasi5_0605EBBC))(((u32)((u32)&s2s_shasi5_060603CC)));
  ((s32 (*)())((u32)&s2s_shasi5_0605F104))(0xc4,0xc0000);
  ((s32 (*)())0x06043D24)(((u32)((u32)&s2s_shasi5_060603EC)));
  ((s32 (*)())((u32)&s2s_shasi5_0605F200))();
  uVar1 = ((s32 (*)())((u32)&s2s_shasi5_0605F758))();
  return uVar1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1SERM22 ---- */
extern int s2_serm22_0605E1D8(void);
extern int s2_serm22_0605E200(void);
extern int s2_serm22_0605E228(void);
extern int s2_serm22_0605E254(void);
extern int s2_serm22_0605E27C(void);
extern int s2_serm22_0605E2A8(void);
extern int s2_serm22_0605E380(void);
extern void s2_serm22_0605E580(void);
extern void s2_serm22_0605FB64(int param_1,gh_dword param_2);
extern void s2_serm22_0605FC1C(gh_uint param_1,short param_2,short param_3);
extern int s2_serm22_0605FF08(int param_1);
/* X1SERM22 0x0605E1D8: LIB, 2 files */
LIB(X1SERM22, 0x0605E1D8) int s2_serm22_0605E1D8(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  s2_serm22_0605FB64(1,0xffffffff);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* X1SERM22 0x0605E200: LIB, 2 files */
LIB(X1SERM22, 0x0605E200) int s2_serm22_0605E200(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  s2_serm22_0605FB64(2,0xffffffff);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* X1SERM22 0x0605E228: LIB, 2 files */
LIBSYM(X1SERM22, 0x0605FCE4) extern u8 s2s_serm22_0605FCE4[];
LIB(X1SERM22, 0x0605E228) int s2_serm22_0605E228(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  ((s32 (*)())((u32)&s2s_serm22_0605FCE4))(3,5,0x7a2);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* X1SERM22 0x0605E254: LIB, 2 files */
LIB(X1SERM22, 0x0605E254) int s2_serm22_0605E254(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  s2_serm22_0605FB64(4,0xffffffff);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* X1SERM22 0x0605E27C: LIB, 2 files */
LIBSYM(X1SERM22, 0x0605FCE4) extern u8 s2s_serm22_0605FCE4[];
LIB(X1SERM22, 0x0605E27C) int s2_serm22_0605E27C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  ((s32 (*)())((u32)&s2s_serm22_0605FCE4))(5,10,0x7a3);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* X1SERM22 0x0605E2A8: LIB, 2 files */
LIB(X1SERM22, 0x0605E2A8) int s2_serm22_0605E2A8(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  s2_serm22_0605FB64(6,0xffffffff);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* X1SERM22 0x0605E380: LIB, 2 files */
LIB(X1SERM22, 0x0605E380) int s2_serm22_0605E380(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  s2_serm22_0605FF08(0x9a4);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* X1SERM22 0x0605E580: LIB, 2 files */
LIBSYM(X1SERM22, 0x060610F0) extern u8 s2s_serm22_060610F0[];
LIBSYM(X1SERM22, 0x06061100) extern u8 s2s_serm22_06061100[];
LIBSYM(X1SERM22, 0x06061110) extern u8 s2s_serm22_06061110[];
LIBSYM(X1SERM22, 0x06061120) extern u8 s2s_serm22_06061120[];
LIBSYM(X1SERM22, 0x06061130) extern u8 s2s_serm22_06061130[];
LIBSYM(X1SERM22, 0x06061140) extern u8 s2s_serm22_06061140[];
LIBSYM(X1SERM22, 0x06061150) extern u8 s2s_serm22_06061150[];
LIBSYM(X1SERM22, 0x06061160) extern u8 s2s_serm22_06061160[];
LIBSYM(X1SERM22, 0x06061FC0) extern u8 s2s_serm22_06061FC0[];
LIBSYM(X1SERM22, 0x06061FC2) extern u8 s2s_serm22_06061FC2[];
LIBSYM(X1SERM22, 0x06061FC4) extern u8 s2s_serm22_06061FC4[];
LIBSYM(X1SERM22, 0x06061FC6) extern u8 s2s_serm22_06061FC6[];
LIB(X1SERM22, 0x0605E580) void s2_serm22_0605E580(void)
{
  int iVar1;
  int a0;
  gh_dword a0_00;
  
  a0_00 = 0;
  (*(volatile u16 *)((u32)((u32)&s2s_serm22_06061FC0))) = 0;
  (*(volatile u16 *)((u32)((u32)&s2s_serm22_06061FC2))) = 0;
  (*(volatile u16 *)((u32)((u32)&s2s_serm22_06061FC4))) = 0x800;
  (*(volatile u16 *)((u32)((u32)&s2s_serm22_06061FC6))) = 0x800;
  iVar1 = x002_flag_test(0x304);
  if (iVar1 == 0) {
    iVar1 = x002_flag_test(0x305);
    if (iVar1 == 0) {
      iVar1 = x002_flag_test(0x306);
      if (iVar1 == 0) {
        iVar1 = x002_flag_test(0x307);
        if (iVar1 == 0) {
          iVar1 = x002_flag_test(0x308);
          if (iVar1 == 0) {
            iVar1 = x002_flag_test(0x309);
            if (iVar1 == 0) {
              iVar1 = x002_flag_test(0x30a);
              if (iVar1 == 0) {
                a0 = 0x30b;
                iVar1 = x002_flag_test(0x30b);
                if (iVar1 == 0) goto LAB_0605e70a;
                (*(volatile u16 *)((u32)((u32)&s2s_serm22_06061FC0))) = 0x200;
                (*(volatile u16 *)((u32)((u32)&s2s_serm22_06061FC4))) = 0x3ff;
                (*(volatile u16 *)((u32)((u32)&s2s_serm22_06061FC2))) = 0x200;
                (*(volatile u16 *)((u32)((u32)&s2s_serm22_06061FC6))) = 0x400;
                a0_00 = ((u32)((u32)&s2s_serm22_06061160));
              }
              else {
                (*(volatile u16 *)((u32)((u32)&s2s_serm22_06061FC0))) = 0;
                (*(volatile u16 *)((u32)((u32)&s2s_serm22_06061FC4))) = 0x1ff;
                (*(volatile u16 *)((u32)((u32)&s2s_serm22_06061FC2))) = 0x200;
                (*(volatile u16 *)((u32)((u32)&s2s_serm22_06061FC6))) = 0x400;
                a0_00 = ((u32)((u32)&s2s_serm22_06061150));
                a0 = 0x30a;
              }
            }
            else {
              (*(volatile u16 *)((u32)((u32)&s2s_serm22_06061FC0))) = 0x400;
              (*(volatile u16 *)((u32)((u32)&s2s_serm22_06061FC4))) = 0x5ff;
              (*(volatile u16 *)((u32)((u32)&s2s_serm22_06061FC2))) = 0x400;
              a0_00 = ((u32)((u32)&s2s_serm22_06061140));
              a0 = 0x309;
              (*(volatile u16 *)((u32)((u32)&s2s_serm22_06061FC6))) = 0x5ff;
            }
          }
          else {
            (*(volatile u16 *)((u32)((u32)&s2s_serm22_06061FC0))) = 0x200;
            (*(volatile u16 *)((u32)((u32)&s2s_serm22_06061FC4))) = 0x3ff;
            (*(volatile u16 *)((u32)((u32)&s2s_serm22_06061FC2))) = 0x400;
            (*(volatile u16 *)((u32)((u32)&s2s_serm22_06061FC6))) = 0x5ff;
            a0_00 = ((u32)((u32)&s2s_serm22_06061130));
            a0 = 0x308;
          }
        }
        else {
          (*(volatile u16 *)((u32)((u32)&s2s_serm22_06061FC0))) = 0;
          (*(volatile u16 *)((u32)((u32)&s2s_serm22_06061FC4))) = 0x1ff;
          (*(volatile u16 *)((u32)((u32)&s2s_serm22_06061FC2))) = 0x400;
          (*(volatile u16 *)((u32)((u32)&s2s_serm22_06061FC6))) = 0x5ff;
          a0_00 = ((u32)((u32)&s2s_serm22_06061120));
          a0 = 0x307;
        }
      }
      else {
        (*(volatile u16 *)((u32)((u32)&s2s_serm22_06061FC0))) = 0x400;
        (*(volatile u16 *)((u32)((u32)&s2s_serm22_06061FC4))) = 0x5ff;
        (*(volatile u16 *)((u32)((u32)&s2s_serm22_06061FC2))) = 0x600;
        (*(volatile u16 *)((u32)((u32)&s2s_serm22_06061FC6))) = 0x7ff;
        a0_00 = ((u32)((u32)&s2s_serm22_06061110));
        a0 = 0x306;
      }
    }
    else {
      (*(volatile u16 *)((u32)((u32)&s2s_serm22_06061FC0))) = 0x200;
      (*(volatile u16 *)((u32)((u32)&s2s_serm22_06061FC4))) = 0x3ff;
      (*(volatile u16 *)((u32)((u32)&s2s_serm22_06061FC2))) = 0x600;
      (*(volatile u16 *)((u32)((u32)&s2s_serm22_06061FC6))) = 0x7ff;
      a0_00 = ((u32)((u32)&s2s_serm22_06061100));
      a0 = 0x305;
    }
  }
  else {
    (*(volatile u16 *)((u32)((u32)&s2s_serm22_06061FC0))) = 0;
    (*(volatile u16 *)((u32)((u32)&s2s_serm22_06061FC4))) = 0x1ff;
    (*(volatile u16 *)((u32)((u32)&s2s_serm22_06061FC2))) = 0x600;
    (*(volatile u16 *)((u32)((u32)&s2s_serm22_06061FC6))) = 0x7ff;
    a0_00 = ((u32)((u32)&s2s_serm22_060610F0));
    a0 = 0x304;
  }
  x002_flag_clear(a0);
LAB_0605e70a:
  if (a0_00 != 0) {
    ((s32 (*)())FN1ST(0x0600CE84))(a0_00);
  }
  return;
}

/* X1SERM22 0x0605FB64: LIB, 2 files */
LIB(X1SERM22, 0x0605FB64) void s2_serm22_0605FB64(int param_1,gh_dword param_2)
{
  gh_uint uVar1;
  int iVar2;
  
  if (param_2 == 0xffffffff) {
    uVar1 = s1st_rand16();
    iVar2 = uVar1 + ((int)uVar1 / 0xc + ((int)uVar1 >> 0x1f) + (gh_uint)((uVar1 & 0x80000000) != 0)) *
                    -0xc;
    if (iVar2 < 10) {
      param_2 = iVar2 + 0xa60;
    }
    else {
      param_2 = 0x908;
    }
  }
  x002_flag_set(param_1 + 0x2c0);
  s1st_sound_cmd(0x24e);
  x022_wait(0xc);
  (*(volatile u32 *)0x06023B04) = param_2;
  x022_say(-1,0x80);
  x002_flag_clear(param_1 + 0x2c0);
  s1st_sound_cmd(0x20e);
  x002_flag_clear(0x141);
  return;
}

/* X1SERM22 0x0605FC1C: LIB, 2 files */
LIB(X1SERM22, 0x0605FC1C) void s2_serm22_0605FC1C(gh_uint param_1,short param_2,short param_3)
{
  gh_undefined1 uVar1;
  int a0;
  int iVar2;
  int iVar3;
  
  a0 = (int)param_2;
  uVar1 = *(gh_undefined1 *)((*(volatile u32 *)0x0602A054) + 0x100);
  iVar2 = x002_flag_test((s16)(a0));
  if (iVar2 == 0) {
    s1st_sound_cmd(0x108);
    x003_msg_arg_set((u8)((int)uVar1),1);
    x003_msg_arg_set(param_1 & 0xfff,5);
    x003_msg_window(0xa5f,0xa0,0x90,1);
    iVar2 = (*(volatile u32 *)0x0602A054);
    iVar3 = *(int *)((*(volatile u32 *)0x0602A054) + 0xc) + (param_1 & 0xffff);
    *(int *)((*(volatile u32 *)0x0602A054) + 0xc) = iVar3;
    if (iVar3 < 0) {
      *(gh_undefined4 *)(iVar2 + 0xc) = 0;
    }
    if ((int)999999 < *(int *)((*(volatile u32 *)0x0602A054) + 0xc)) {
      *(gh_dword *)((*(volatile u32 *)0x0602A054) + 0xc) = 999999;
    }
    if (a0 != -1) {
      x002_flag_set(a0);
    }
  }
  else {
    x003_msg_window((int)param_3 + 0xa5e,0xa0,0x90,1);
  }
  return;
}

/* X1SERM22 0x0605FF08: LIB, 2 files */
LIBSYM(X1SERM22, 0x06061D84) extern u8 s2s_serm22_06061D84[];
LIB(X1SERM22, 0x0605FF08) int s2_serm22_0605FF08(int param_1)
{
  gh_uint uVar1;
  int iVar2;
  
  if (param_1 == -1) {
    uVar1 = s1st_rand16();
    param_1 = *(int *)(uVar1 * 4 +
                       ((int)uVar1 / 3 + ((int)uVar1 >> 0x1f) + (gh_uint)((uVar1 & 0x80000000) != 0)) *
                       -0xc + ((u32)((u32)&s2s_serm22_06061D84))) + 0xa5e;
  }
  (*(volatile u32 *)0x06023B04) = param_1;
  x022_say(-1,0x80);
  iVar2 = x002_flag_clear(0x141);
  return iVar2;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1SO_1FA ---- */
extern gh_undefined4 s2_so_1fa_0605E164(void);
extern void s2_so_1fa_0605EF14(void);
extern void s2_so_1fa_0605F154(void);
extern void s2_so_1fa_0605F260(void);
extern void s2_so_1fa_0605F4FC(int param_1);
extern void s2_so_1fa_0605F528(int param_1);
/* X1SO_1FA 0x0605E164: LIB, 2 files */
LIBSYM(X1SO_1FA, 0x060616C8) extern u8 s2s_so_1fa_060616C8[];
LIBSYM(X1SO_1FA, 0x06061754) extern u8 s2s_so_1fa_06061754[];
LIB(X1SO_1FA, 0x0605E164) gh_undefined4 s2_so_1fa_0605E164(void)
{
  gh_uint uVar1;
  
  uVar1 = s1st_rand16();
  (*(volatile u32 *)((u32)((u32)&s2s_so_1fa_060616C8))) = ((int)uVar1 >> 4) +
                 (((int)uVar1 >> 4) / 0x2c + ((int)uVar1 >> 0x1f) +
                 (gh_uint)((uVar1 & 0x80000000) != 0)) * -0x2c + 4;
  uVar1 = s1st_rand16();
  (*(volatile u32 *)((u32)((u32)&s2s_so_1fa_06061754))) = ((int)uVar1 >> 4) +
                 (((int)uVar1 >> 4) / 0x2c + ((int)uVar1 >> 0x1f) +
                 (gh_uint)((uVar1 & 0x80000000) != 0)) * -0x2c + 4;
  return 0;
}

/* X1SO_1FA 0x0605EF14: LIB, 2 files */
LIBSYM(X1SO_1FA, 0x0605F078) extern u8 s2s_so_1fa_0605F078[];
LIBSYM(X1SO_1FA, 0x0605FE64) extern u8 s2s_so_1fa_0605FE64[];
LIBSYM(X1SO_1FA, 0x0605FEE4) extern u8 s2s_so_1fa_0605FEE4[];
LIBSYM(X1SO_1FA, 0x06060528) extern u8 s2s_so_1fa_06060528[];
LIBSYM(X1SO_1FA, 0x06060A80) extern u8 s2s_so_1fa_06060A80[];
LIBSYM(X1SO_1FA, 0x060624C0) extern u8 s2s_so_1fa_060624C0[];
LIBSYM(X1SO_1FA, 0x06064110) extern u8 s2s_so_1fa_06064110[];
LIBSYM(X1SO_1FA, 0x06064114) extern u8 s2s_so_1fa_06064114[];
LIBSYM(X1SO_1FA, 0x06064118) extern u8 s2s_so_1fa_06064118[];
LIB(X1SO_1FA, 0x0605EF14) void s2_so_1fa_0605EF14(void)
{
  gh_undefined4 uVar1;
  
  (*(char *volatile *)((u32)((u32)&s2s_so_1fa_06064118))) = (char *)*(*(u32 *volatile *)0x00290000);
  if ((((int)*(*(char *volatile *)((u32)((u32)&s2s_so_1fa_06064118))) & 2U) == 0) || (((int)*(*(char *volatile *)((u32)((u32)&s2s_so_1fa_06064118))) & 0x80U) != 0)) {
    (*(volatile u32 *)((u32)((u32)&s2s_so_1fa_06064114))) = 0x29210c;
    (*(volatile u16 *)((u32)((u32)&s2s_so_1fa_06064110))) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)((u32)((u32)&s2s_so_1fa_06064114))) = 0x60a000c;
    (*(volatile u16 *)((u32)((u32)&s2s_so_1fa_06064110))) = (*(volatile s16 *)0x060A0008);
  }
  ((s32 (*)())((u32)&s2s_so_1fa_0605FE64))();
  ((s32 (*)())((u32)&s2s_so_1fa_0605FEE4))(((u32)((u32)&s2s_so_1fa_060624C0)));
  ((s32 (*)())((u32)&s2s_so_1fa_06060528))();
  ((s32 (*)())((u32)&s2s_so_1fa_06060A80))();
  uVar1 = ((s32 (*)())((u32)&s2s_so_1fa_0605F078))(0xfffffffa,0xfffffffd,0xffffffff);
  return;
}

/* X1SO_1FA 0x0605F154: LIB, 2 files */
LIBSYM(X1SO_1FA, 0x06062524) extern u8 s2s_so_1fa_06062524[];
LIBSYM(X1SO_1FA, 0x06062544) extern u8 s2s_so_1fa_06062544[];
LIBSYM(X1SO_1FA, 0x06062564) extern u8 s2s_so_1fa_06062564[];
LIBSYM(X1SO_1FA, 0x06062FB2) extern u8 s2s_so_1fa_06062FB2[];
LIBSYM(X1SO_1FA, 0x06062FD2) extern u8 s2s_so_1fa_06062FD2[];
LIBSYM(X1SO_1FA, 0x06063E40) extern u8 s2s_so_1fa_06063E40[];
LIBSYM(X1SO_1FA, 0x06063E48) extern u8 s2s_so_1fa_06063E48[];
LIB(X1SO_1FA, 0x0605F154) void s2_so_1fa_0605F154(void)
{
  int iVar1;
  gh_undefined4 *puVar2;
  
  ((s32 (*)())FN1ST(0x0601700C))(((u32)((u32)&s2s_so_1fa_06062524)),0x25f00600,0x200);
  ((s32 (*)())FN1ST(0x06012FF8))(((u32)((u32)&s2s_so_1fa_06062564)),0x6078000);
  iVar1 = s1st_vdp1_slot_find_free();
  iVar1 = s1st_vdp1_slot_alloc(iVar1,0x60,0x60,3,0x6079800,0x10);
  (*(volatile u16 *)((u32)((u32)&s2s_so_1fa_06062FB2 + 0x8))) = (gh_undefined2)(iVar1 >> 3);
  iVar1 = s1st_vdp1_slot_find_free();
  iVar1 = s1st_vdp1_slot_alloc(iVar1,0x60,0x80,3,0x6078000,0x10);
  (*(volatile u16 *)((u32)((u32)&s2s_so_1fa_06062FD2 + 0x8))) = (gh_undefined2)(iVar1 >> 3);
  iVar1 = s1st_vdp1_slot_find_free();
  iVar1 = s1st_vdp1_slot_alloc(iVar1,8,8,3,((u32)((u32)&s2s_so_1fa_06062544)),0x10);
  (*(volatile u16 *)((u32)((u32)&s2s_so_1fa_06062FB2 + 0x6))) = (gh_undefined2)(iVar1 >> 3);
  (*(volatile u32 *)((u32)((u32)&s2s_so_1fa_06063E40))) = 0;
  iVar1 = 0;
  puVar2 = (gh_undefined4 *)((u32)((u32)&s2s_so_1fa_06063E48));
  (*(volatile u16 *)((u32)((u32)&s2s_so_1fa_06062FD2 + 0x6))) = (*(volatile u16 *)((u32)((u32)&s2s_so_1fa_06062FB2 + 0x6)));
  do {
    *puVar2 = 0;
    iVar1 = iVar1 + 1;
    puVar2 = puVar2 + 1;
  } while (iVar1 < 0x10);
  s1st_task_add(((u32)(&s2_so_1fa_0605F260)),0x100);
  return;
}

/* X1SO_1FA 0x0605F260: LIB, 2 files */
LIBSYM(X1SO_1FA, 0x06062FB2) extern u8 s2s_so_1fa_06062FB2[];
LIBSYM(X1SO_1FA, 0x06062FD2) extern u8 s2s_so_1fa_06062FD2[];
LIBSYM(X1SO_1FA, 0x06063E40) extern u8 s2s_so_1fa_06063E40[];
LIBSYM(X1SO_1FA, 0x06063E48) extern u8 s2s_so_1fa_06063E48[];
LIB(X1SO_1FA, 0x0605F260) void s2_so_1fa_0605F260(void)
{
  u32 pipe_frame[15];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  int iVar3;
  
  ((gh_dword *)((u8 *)pipe_frame + 0x0))[0] = 0;
  ((gh_dword *)((u8 *)pipe_frame + 0x0))[1] = 0;
  ((gh_dword *)((u8 *)pipe_frame + 0x0))[2] = 0;
  ((s32 (*)())0x06015676)();
  iVar3 = 0;
  s1st_slLookAt(0x6023ae0,0x6023ad0,(int)(*(volatile s16 *)0x06023A1C));
  do {
    iVar2 = *(int *)(iVar3 * 4 + ((u32)((u32)&s2s_so_1fa_06063E48)));
    if (iVar2 != 0) {
      iVar1 = ((s32 (*)())FN1ST(0x0600C91C))(iVar2 + 0xc,0xc00000);
      if (-1 < iVar1) {
        ((s32 (*)())0x06015620)();
        s1st_slTranslate(*(int *)(iVar2 + 0xc),*(int *)(iVar2 + 0x10),*(int *)(iVar2 + 0x14));
        ((s32 (*)())0x06009ADC)((int)*(short *)(iVar2 + 8));
        s1st_slScale(*(int *)(iVar2 + 0x6c),0x10000,*(int *)(iVar2 + 0x6c));
        ((gh_dword *)((u8 *)pipe_frame + 0x0))[2] = 0x100000;
        iVar2 = ((s32 (*)())FN1ST(0x0600C9F4))((int)((gh_dword *)((u8 *)pipe_frame + 0x0)),(int)((gh_undefined1 *)((u8 *)pipe_frame + 0xC)));
        ((gh_dword *)((u8 *)pipe_frame + 0x0))[0] = 0xffd00000;
        ((gh_dword *)((u8 *)pipe_frame + 0x0))[1] = 0xfff80000;
        ((gh_dword *)((u8 *)pipe_frame + 0x0))[2] = 0x5fffff;
        ((s32 (*)())FN1ST(0x0600C9F4))((int)((gh_dword *)((u8 *)pipe_frame + 0x0)),(int)((gh_undefined1 *)((u8 *)pipe_frame + 0xC)));
        (*(volatile u16 *)((u32)((u32)&s2s_so_1fa_06062FB2 + 0xC))) = (gh_undefined2)(*(u32 *)((u8 *)((gh_undefined1 *)((u8 *)pipe_frame + 0xC)) + 0));
        (*(volatile u16 *)((u32)((u32)&s2s_so_1fa_06062FB2 + 0xE))) = (gh_undefined2)(*(u32 *)((u8 *)((gh_undefined1 *)((u8 *)pipe_frame + 0xC)) + 4));
        ((gh_dword *)((u8 *)pipe_frame + 0x0))[0] = 0x2fffff;
        ((s32 (*)())FN1ST(0x0600C9F4))((int)((gh_dword *)((u8 *)pipe_frame + 0x0)),(int)((gh_undefined1 *)((u8 *)pipe_frame + 0xC)));
        (*(volatile u16 *)((u32)((u32)&s2s_so_1fa_06062FB2 + 0x10))) = (gh_undefined2)(*(u32 *)((u8 *)((gh_undefined1 *)((u8 *)pipe_frame + 0xC)) + 0));
        (*(volatile u16 *)((u32)((u32)&s2s_so_1fa_06062FB2 + 0x12))) = (gh_undefined2)(*(u32 *)((u8 *)((gh_undefined1 *)((u8 *)pipe_frame + 0xC)) + 4));
        ((gh_dword *)((u8 *)pipe_frame + 0x0))[2] = 0xfffc0000;
        ((gh_dword *)((u8 *)pipe_frame + 0x0))[1] = 0xfff00000;
        ((s32 (*)())FN1ST(0x0600C9F4))((int)((gh_dword *)((u8 *)pipe_frame + 0x0)),(int)((gh_undefined1 *)((u8 *)pipe_frame + 0xC)));
        (*(volatile u16 *)((u32)((u32)&s2s_so_1fa_06062FB2 + 0x14))) = (gh_undefined2)(*(u32 *)((u8 *)((gh_undefined1 *)((u8 *)pipe_frame + 0xC)) + 0));
        (*(volatile u16 *)((u32)((u32)&s2s_so_1fa_06062FB2 + 0x16))) = (gh_undefined2)(*(u32 *)((u8 *)((gh_undefined1 *)((u8 *)pipe_frame + 0xC)) + 4));
        ((gh_dword *)((u8 *)pipe_frame + 0x0))[0] = 0xffd00000;
        ((s32 (*)())FN1ST(0x0600C9F4))((int)((gh_dword *)((u8 *)pipe_frame + 0x0)),(int)((gh_undefined1 *)((u8 *)pipe_frame + 0xC)));
        (*(volatile u16 *)((u32)((u32)&s2s_so_1fa_06062FB2 + 0x18))) = (gh_undefined2)(*(u32 *)((u8 *)((gh_undefined1 *)((u8 *)pipe_frame + 0xC)) + 0));
        (*(volatile u16 *)((u32)((u32)&s2s_so_1fa_06062FB2 + 0x1A))) = (gh_undefined2)(*(u32 *)((u8 *)((gh_undefined1 *)((u8 *)pipe_frame + 0xC)) + 4));
        ((s32 (*)())FN1ST(0x06005544))(((u32)((u32)&s2s_so_1fa_06062FB2)),iVar2 + 0x800000);
        ((gh_dword *)((u8 *)pipe_frame + 0x0))[0] = 0;
        ((gh_dword *)((u8 *)pipe_frame + 0x0))[1] = 0;
        ((gh_dword *)((u8 *)pipe_frame + 0x0))[2] = 0xa00000;
        iVar2 = ((s32 (*)())FN1ST(0x0600C9F4))((int)((gh_dword *)((u8 *)pipe_frame + 0x0)),(int)((gh_undefined1 *)((u8 *)pipe_frame + 0xC)));
        ((gh_dword *)((u8 *)pipe_frame + 0x0))[0] = 0xffd00000;
        ((gh_dword *)((u8 *)pipe_frame + 0x0))[2] = 0xdfffff;
        ((s32 (*)())FN1ST(0x0600C9F4))((int)((gh_dword *)((u8 *)pipe_frame + 0x0)),(int)((gh_undefined1 *)((u8 *)pipe_frame + 0xC)));
        (*(volatile u16 *)((u32)((u32)&s2s_so_1fa_06062FD2 + 0xC))) = (gh_undefined2)(*(u32 *)((u8 *)((gh_undefined1 *)((u8 *)pipe_frame + 0xC)) + 0));
        (*(volatile u16 *)((u32)((u32)&s2s_so_1fa_06062FD2 + 0xE))) = (gh_undefined2)(*(u32 *)((u8 *)((gh_undefined1 *)((u8 *)pipe_frame + 0xC)) + 4));
        ((gh_dword *)((u8 *)pipe_frame + 0x0))[0] = 0x2fffff;
        ((s32 (*)())FN1ST(0x0600C9F4))((int)((gh_dword *)((u8 *)pipe_frame + 0x0)),(int)((gh_undefined1 *)((u8 *)pipe_frame + 0xC)));
        (*(volatile u16 *)((u32)((u32)&s2s_so_1fa_06062FD2 + 0x10))) = (gh_undefined2)(*(u32 *)((u8 *)((gh_undefined1 *)((u8 *)pipe_frame + 0xC)) + 0));
        (*(volatile u16 *)((u32)((u32)&s2s_so_1fa_06062FD2 + 0x12))) = (gh_undefined2)(*(u32 *)((u8 *)((gh_undefined1 *)((u8 *)pipe_frame + 0xC)) + 4));
        ((gh_dword *)((u8 *)pipe_frame + 0x0))[2] = 0x600000;
        ((gh_dword *)((u8 *)pipe_frame + 0x0))[1] = 0xfff80000;
        ((s32 (*)())FN1ST(0x0600C9F4))((int)((gh_dword *)((u8 *)pipe_frame + 0x0)),(int)((gh_undefined1 *)((u8 *)pipe_frame + 0xC)));
        (*(volatile u16 *)((u32)((u32)&s2s_so_1fa_06062FD2 + 0x14))) = (gh_undefined2)(*(u32 *)((u8 *)((gh_undefined1 *)((u8 *)pipe_frame + 0xC)) + 0));
        (*(volatile u16 *)((u32)((u32)&s2s_so_1fa_06062FD2 + 0x16))) = (gh_undefined2)(*(u32 *)((u8 *)((gh_undefined1 *)((u8 *)pipe_frame + 0xC)) + 4));
        ((gh_dword *)((u8 *)pipe_frame + 0x0))[0] = 0xffd00000;
        ((s32 (*)())FN1ST(0x0600C9F4))((int)((gh_dword *)((u8 *)pipe_frame + 0x0)),(int)((gh_undefined1 *)((u8 *)pipe_frame + 0xC)));
        (*(volatile u16 *)((u32)((u32)&s2s_so_1fa_06062FD2 + 0x18))) = (gh_undefined2)(*(u32 *)((u8 *)((gh_undefined1 *)((u8 *)pipe_frame + 0xC)) + 0));
        (*(volatile u16 *)((u32)((u32)&s2s_so_1fa_06062FD2 + 0x1A))) = (gh_undefined2)(*(u32 *)((u8 *)((gh_undefined1 *)((u8 *)pipe_frame + 0xC)) + 4));
        ((s32 (*)())FN1ST(0x06005544))(((u32)((u32)&s2s_so_1fa_06062FD2)),iVar2 + 0x800000);
        ((s32 (*)())0x06015650)();
      }
    }
    iVar3 = iVar3 + 1;
  } while (iVar3 < 0x10);
  ((s32 (*)())0x06015650)();
  (*(volatile u32 *)((u32)((u32)&s2s_so_1fa_06063E40))) = (*(volatile u32 *)((u32)((u32)&s2s_so_1fa_06063E40))) ^ 1;
  if ((*(volatile u32 *)((u32)((u32)&s2s_so_1fa_06063E40))) == 0) {
    s1st_set_sys_byte(-5,0xc);
    s1st_set_sys_byte(-6,0x10);
    s1st_set_sys_byte(-3,0x14);
    s1st_set_sys_byte(-4,0x18);
    s1st_set_sys_byte(-1,0x1c);
    iVar3 = 0x1f;
  }
  else {
    s1st_set_sys_byte(-5,8);
    s1st_set_sys_byte(-6,0xc);
    s1st_set_sys_byte(-3,0x10);
    s1st_set_sys_byte(-4,0x14);
    s1st_set_sys_byte(-1,0x18);
    iVar3 = 0x1c;
  }
  s1st_set_sys_byte(-2,iVar3);
  return;
}

/* X1SO_1FA 0x0605F4FC: LIB, 2 files */
LIBSYM(X1SO_1FA, 0x06063E48) extern u8 s2s_so_1fa_06063E48[];
LIB(X1SO_1FA, 0x0605F4FC) void s2_so_1fa_0605F4FC(int param_1)
{
  int *piVar1;
  int iVar2;
  
  iVar2 = 0;
  piVar1 = (int *)((u32)((u32)&s2s_so_1fa_06063E48));
  do {
    iVar2 = iVar2 + 1;
    if (*piVar1 == 0) {
      *piVar1 = param_1;
      *(gh_dword *)(param_1 + 0x6c) = 0x10000;
      return;
    }
    piVar1 = piVar1 + 1;
  } while (iVar2 < 0x10);
  return;
}

/* X1SO_1FA 0x0605F528: LIB, 2 files */
LIBSYM(X1SO_1FA, 0x06063E48) extern u8 s2s_so_1fa_06063E48[];
LIB(X1SO_1FA, 0x0605F528) void s2_so_1fa_0605F528(int param_1)
{
  int *piVar1;
  int iVar2;
  
  iVar2 = 0;
  piVar1 = (int *)((u32)((u32)&s2s_so_1fa_06063E48));
  do {
    iVar2 = iVar2 + 1;
    if (*piVar1 == param_1) {
      *piVar1 = 0;
      return;
    }
    piVar1 = piVar1 + 1;
  } while (iVar2 < 0x10);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1ST2 ---- */
extern gh_undefined1 s2_st2_0605E280(void);
/* X1ST2 0x0605E280: LIB, 2 files */
LIB(X1ST2, 0x0605E280) gh_undefined1 s2_st2_0605E280(void)
{
  int iVar1;
  int a0;
  
  a0 = 0x423;
  do {
    iVar1 = x002_flag_test(a0);
    if (iVar1 == 0) {
      return 1;
    }
    a0 = (int)(short)((short)a0 + 1);
  } while (a0 < 0x428);
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1ST2IN2 ---- */
extern gh_undefined4 s2_st2in2_0605E870(void);
/* X1ST2IN2 0x0605E870: LIB, 2 files */
LIBSYM(X1ST2IN2, 0x06061CC4) extern u8 s2s_st2in2_06061CC4[];
LIB(X1ST2IN2, 0x0605E870) gh_undefined4 s2_st2in2_0605E870(void)
{
  gh_undefined4 uVar1;
  
  uVar1 = ((s32 (*)())((u32)&s2s_st2in2_06061CC4))(0x9b2);
  return uVar1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1STAMP ---- */
extern void s2_stamp_0605E410(void);
extern void s2_stamp_0605E4D4(void);
extern void s2_stamp_0605F450(void);
extern void s2_stamp_0605F508(void);
extern void s2_stamp_0605F5C0(void);
extern void s2_stamp_0605F6A0(void);
extern void s2_stamp_0605FACC(void);
extern gh_undefined4 s2_stamp_0605FB5C(void);
/* X1STAMP 0x0605E410: LIB, 2 files */
LIBSYM(X1STAMP, 0x060608EC) extern u8 s2s_stamp_060608EC[];
LIBSYM(X1STAMP, 0x06060964) extern u8 s2s_stamp_06060964[];
LIBSYM(X1STAMP, 0x06063158) extern u8 s2s_stamp_06063158[];
LIB(X1STAMP, 0x0605E410) void s2_stamp_0605E410(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(2);
  *(gh_word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  ((s32 (*)())((u32)&s2s_stamp_060608EC))(0xa3,((u32)((u32)&s2s_stamp_06063158)));
  ((s32 (*)())((u32)&s2s_stamp_06060964))(0xa3);
  x022_wait(10);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x1f00000,0x4e80000);
  x022_wait(10);
  *(gh_undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
  x002_cutscene_end();
  return;
}

/* X1STAMP 0x0605E4D4: LIB, 2 files */
LIBSYM(X1STAMP, 0x060608EC) extern u8 s2s_stamp_060608EC[];
LIBSYM(X1STAMP, 0x06060964) extern u8 s2s_stamp_06060964[];
LIBSYM(X1STAMP, 0x06063158) extern u8 s2s_stamp_06063158[];
LIBSYM(X1STAMP, 0x060631B8) extern u8 s2s_stamp_060631B8[];
LIB(X1STAMP, 0x0605E4D4) void s2_stamp_0605E4D4(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(3);
  *(gh_word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xb000;
  ((s32 (*)())((u32)&s2s_stamp_060608EC))(0xa4,((u32)((u32)&s2s_stamp_060631B8)));
  ((s32 (*)())((u32)&s2s_stamp_060608EC))(0xa5,((u32)((u32)&s2s_stamp_06063158)));
  ((s32 (*)())((u32)&s2s_stamp_06060964))(0xa4);
  x022_wait(10);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x1f50000,0x3070000);
  x022_wait(10);
  *(gh_undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 3;
  x002_cutscene_end();
  return;
}

/* X1STAMP 0x0605F450: LIB, 2 files */
LIBSYM(X1STAMP, 0x06060854) extern u8 s2s_stamp_06060854[];
LIBSYM(X1STAMP, 0x060621CC) extern u8 s2s_stamp_060621CC[];
LIB(X1STAMP, 0x0605F450) void s2_stamp_0605F450(void)
{
  u32 pipe_frame[14];   /* the stack locals at Ghidra's offsets */
  short sVar1;
  int iVar2;
  int a0;
  int iVar3;
  int iVar4;
  short *psVar5;
  short sVar6;
  gh_bool bVar7;
  
  psVar5 = ((short *)((u8 *)pipe_frame + 0x0));
  ((short *)((u8 *)pipe_frame + 0x0))[0] = 0xac;
  ((short *)((u8 *)pipe_frame + 0x0))[1] = 0xad;
  ((short *)((u8 *)pipe_frame + 0x0))[2] = 0xae;
  ((short *)((u8 *)pipe_frame + 0x0))[3] = 0xaf;
  ((short *)((u8 *)pipe_frame + 0x0))[4] = 0xffff;
  iVar4 = 0;
  sVar6 = 0;
  bVar7 = 0;
  do {
    iVar3 = 4;
    if (!bVar7) {
      iVar3 = iVar4;
    }
    sVar1 = *psVar5;
    psVar5 = psVar5 + 1;
    iVar2 = ((s32 (*)())((u32)&s2s_stamp_06060854))((int)sVar1);
    a0 = ((s32 (*)())FN1ST(0x060057E0))((s16)((int)(short)((*(volatile s16 *)((u32)((u32)&s2s_stamp_060621CC))) + sVar6)));
    (*(gh_undefined2 * *)((u8 *)pipe_frame + 0xC)) = (gh_undefined2 *)(iVar2 + 10);
    iVar3 = s1st___sdivsi3(a0,iVar3 * 0x20 + 0x80);
    *(gh_undefined2 *)(iVar2 + 10) = (short)iVar3;
    iVar4 = iVar4 + 1;
    bVar7 = 3 < iVar4;
    sVar6 = sVar6 + 0x2000;
  } while (!bVar7);
  (*(volatile s16 *)((u32)((u32)&s2s_stamp_060621CC))) = (*(volatile s16 *)((u32)((u32)&s2s_stamp_060621CC))) + 0x16c;
  return;
}

/* X1STAMP 0x0605F508: LIB, 2 files */
LIBSYM(X1STAMP, 0x06060854) extern u8 s2s_stamp_06060854[];
LIBSYM(X1STAMP, 0x060621CE) extern u8 s2s_stamp_060621CE[];
LIB(X1STAMP, 0x0605F508) void s2_stamp_0605F508(void)
{
  u32 pipe_frame[14];   /* the stack locals at Ghidra's offsets */
  short sVar1;
  int iVar2;
  int a0;
  int iVar3;
  int iVar4;
  short *psVar5;
  short sVar6;
  gh_bool bVar7;
  
  psVar5 = ((short *)((u8 *)pipe_frame + 0x0));
  ((short *)((u8 *)pipe_frame + 0x0))[0] = 0xa8;
  ((short *)((u8 *)pipe_frame + 0x0))[1] = 0xa9;
  ((short *)((u8 *)pipe_frame + 0x0))[2] = 0xaa;
  ((short *)((u8 *)pipe_frame + 0x0))[3] = 0xab;
  ((short *)((u8 *)pipe_frame + 0x0))[4] = 0xffff;
  iVar4 = 0;
  sVar6 = 0;
  bVar7 = 0;
  do {
    iVar3 = 4;
    if (!bVar7) {
      iVar3 = iVar4;
    }
    sVar1 = *psVar5;
    psVar5 = psVar5 + 1;
    iVar2 = ((s32 (*)())((u32)&s2s_stamp_06060854))((int)sVar1);
    a0 = ((s32 (*)())FN1ST(0x060057E0))((s16)((int)(short)((*(volatile s16 *)((u32)((u32)&s2s_stamp_060621CE))) + sVar6)));
    (*(gh_undefined2 * *)((u8 *)pipe_frame + 0xC)) = (gh_undefined2 *)(iVar2 + 10);
    iVar3 = s1st___sdivsi3(a0,iVar3 * 0x20 + 0x80);
    *(gh_undefined2 *)(iVar2 + 10) = (short)iVar3;
    iVar4 = iVar4 + 1;
    bVar7 = 3 < iVar4;
    sVar6 = sVar6 + 0x2000;
  } while (!bVar7);
  (*(volatile s16 *)((u32)((u32)&s2s_stamp_060621CE))) = (*(volatile s16 *)((u32)((u32)&s2s_stamp_060621CE))) + 0x2d8;
  return;
}

/* X1STAMP 0x0605F5C0: LIB, 2 files */
LIBSYM(X1STAMP, 0x06060854) extern u8 s2s_stamp_06060854[];
LIBSYM(X1STAMP, 0x060621E0) extern u8 s2s_stamp_060621E0[];
LIB(X1STAMP, 0x0605F5C0) void s2_stamp_0605F5C0(void)
{
  u32 pipe_frame[14];   /* the stack locals at Ghidra's offsets */
  short sVar1;
  int iVar2;
  int a0;
  int iVar3;
  int iVar4;
  short *psVar5;
  short sVar6;
  gh_bool bVar7;
  
  psVar5 = ((short *)((u8 *)pipe_frame + 0x0));
  ((short *)((u8 *)pipe_frame + 0x0))[0] = 0xbf;
  ((short *)((u8 *)pipe_frame + 0x0))[1] = 0xbe;
  ((short *)((u8 *)pipe_frame + 0x0))[2] = 0xbd;
  ((short *)((u8 *)pipe_frame + 0x0))[3] = 0xbc;
  ((short *)((u8 *)pipe_frame + 0x0))[4] = 0xffff;
  iVar4 = 0;
  sVar6 = 0;
  bVar7 = 0;
  do {
    iVar3 = 4;
    if (!bVar7) {
      iVar3 = iVar4;
    }
    sVar1 = *psVar5;
    psVar5 = psVar5 + 1;
    iVar2 = ((s32 (*)())((u32)&s2s_stamp_06060854))((int)sVar1);
    a0 = ((s32 (*)())FN1ST(0x060057E0))((s16)((int)(short)((*(volatile s16 *)((u32)((u32)&s2s_stamp_060621E0))) + sVar6)));
    (*(gh_undefined2 * *)((u8 *)pipe_frame + 0xC)) = (gh_undefined2 *)(iVar2 + 10);
    iVar3 = s1st___sdivsi3(a0,iVar3 * 0x20 + 0x80);
    *(gh_undefined2 *)(iVar2 + 10) = (short)iVar3;
    iVar4 = iVar4 + 1;
    bVar7 = 3 < iVar4;
    sVar6 = sVar6 + 0x2000;
  } while (!bVar7);
  (*(volatile s16 *)((u32)((u32)&s2s_stamp_060621E0))) = (*(volatile s16 *)((u32)((u32)&s2s_stamp_060621E0))) + 0x2d8;
  return;
}

/* X1STAMP 0x0605F6A0: LIB, 3 files */
LIBSYM(X1STAMP, 0x06060854) extern u8 s2s_stamp_06060854[];
LIBSYM(X1STAMP, 0x060638E4) extern u8 s2s_stamp_060638E4[];
LIB(X1STAMP, 0x0605F6A0) void s2_stamp_0605F6A0(void)
{
  u32 pipe_frame[15];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  short sVar2;
  gh_uint uVar3;
  short sVar4;
  short *psVar5;
  
  psVar5 = ((short *)((u8 *)pipe_frame + 0x0));
  ((short *)((u8 *)pipe_frame + 0x0))[0] = 0x4000;
  ((short *)((u8 *)pipe_frame + 0x0))[1] = 0x4001;
  ((short *)((u8 *)pipe_frame + 0x0))[2] = 0x4002;
  ((short *)((u8 *)pipe_frame + 0x0))[3] = 0x4003;
  ((short *)((u8 *)pipe_frame + 0x0))[4] = 0x4004;
  ((short *)((u8 *)pipe_frame + 0x0))[5] = 0x4005;
  ((short *)((u8 *)pipe_frame + 0x0))[6] = 0x4006;
  ((short *)((u8 *)pipe_frame + 0x0))[7] = 0x4007;
  ((short *)((u8 *)pipe_frame + 0x0))[8] = 0x4008;
  ((short *)((u8 *)pipe_frame + 0x0))[9] = 0x4009;
  ((short *)((u8 *)pipe_frame + 0x0))[10] = 0x400a;
  ((short *)((u8 *)pipe_frame + 0x0))[0xb] = 0x400b;
  ((short *)((u8 *)pipe_frame + 0x0))[0xc] = 0xffff;
  uVar3 = 0;
  sVar4 = 0;
  do {
    iVar1 = ((s32 (*)())((u32)&s2s_stamp_06060854))((int)*psVar5);
    sVar2 = (short)((int)uVar3 >> 0x1f);
    if ((int)uVar3 < 6) {
      sVar2 = (short)uVar3 +
              ((short)((int)uVar3 / 3) + sVar2 + (gh_ushort)((uVar3 & 0x80000000) != 0)) * -3;
    }
    else {
      sVar2 = (short)uVar3 +
              ((short)((int)uVar3 / 3) + sVar2 + (gh_ushort)((uVar3 & 0x80000000) != 0)) * -3 + 3;
    }
    *(short *)(iVar1 + 0x66) = sVar2 * 0x20;
    *(short *)(iVar1 + 6) = sVar4;
    *(short *)(iVar1 + 10) = sVar4;
    sVar4 = sVar4 + 0x1555;
    uVar3 = uVar3 + 1;
    psVar5 = psVar5 + 1;
  } while ((int)uVar3 < 0xc);
  (*(volatile u16 *)((u32)((u32)&s2s_stamp_060638E4))) = 0xfff;
  return;
}

/* X1STAMP 0x0605FACC: LIB, 4 files */
LIBSYM(X1STAMP, 0x060604C0) extern u8 s2s_stamp_060604C0[];
LIBSYM(X1STAMP, 0x06060540) extern u8 s2s_stamp_06060540[];
LIBSYM(X1STAMP, 0x06060B84) extern u8 s2s_stamp_06060B84[];
LIBSYM(X1STAMP, 0x060610DC) extern u8 s2s_stamp_060610DC[];
LIBSYM(X1STAMP, 0x0606244C) extern u8 s2s_stamp_0606244C[];
LIBSYM(X1STAMP, 0x060636D0) extern u8 s2s_stamp_060636D0[];
LIBSYM(X1STAMP, 0x060636D4) extern u8 s2s_stamp_060636D4[];
LIBSYM(X1STAMP, 0x060638E0) extern u8 s2s_stamp_060638E0[];
LIB(X1STAMP, 0x0605FACC) void s2_stamp_0605FACC(void)
{
  gh_undefined4 uVar1;
  
  (*(char *volatile *)((u32)((u32)&s2s_stamp_060638E0))) = (char *)*(*(u32 *volatile *)0x00290000);
  if ((((int)*(*(char *volatile *)((u32)((u32)&s2s_stamp_060638E0))) & 2U) == 0) || (((int)*(*(char *volatile *)((u32)((u32)&s2s_stamp_060638E0))) & 0x80U) != 0)) {
    (*(volatile u32 *)((u32)((u32)&s2s_stamp_060636D4))) = 0x29210c;
    (*(volatile u16 *)((u32)((u32)&s2s_stamp_060636D0))) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)((u32)((u32)&s2s_stamp_060636D4))) = 0x60a000c;
    (*(volatile u16 *)((u32)((u32)&s2s_stamp_060636D0))) = (*(volatile s16 *)0x060A0008);
  }
  ((s32 (*)())((u32)&s2s_stamp_060604C0))();
  ((s32 (*)())((u32)&s2s_stamp_06060540))(((u32)((u32)&s2s_stamp_0606244C)));
  ((s32 (*)())((u32)&s2s_stamp_06060B84))();
  ((s32 (*)())((u32)&s2s_stamp_060610DC))();
  s2_stamp_0605F6A0();
  return;
}

/* X1STAMP 0x0605FB5C: LIB, 3 files */
LIBSYM(X1STAMP, 0x0605F678) extern u8 s2s_stamp_0605F678[];
extern gh_undefined4 s2_stamp_0605F7C0(void);
LIBSYM(X1STAMP, 0x060605CC) extern u8 s2s_stamp_060605CC[];
LIBSYM(X1STAMP, 0x06061128) extern u8 s2s_stamp_06061128[];
LIB(X1STAMP, 0x0605FB5C) gh_undefined4 s2_stamp_0605FB5C(void)
{
  s2_stamp_0605FACC();
  s1st_task_add(((u32)((u32)&s2s_stamp_060605CC)),0x100);
  s1st_task_add(((u32)((u32)&s2s_stamp_06061128)),0x100);
  s1st_task_add(((u32)((u32)&s2s_stamp_0605F678)),0x100);
  s1st_task_add(((u32)((u32)&s2_stamp_0605F7C0)),0x100);
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1STAIN ---- */
extern void s2_stain_0605E454(void);
/* X1STAIN 0x0605E454: LIB, 3 files */
LIBSYM(X1STAIN, 0x06061FCC) extern u8 s2s_stain_06061FCC[];
LIB(X1STAIN, 0x0605E454) void s2_stain_0605E454(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  ((s32 (*)())((u32)&s2s_stain_06061FCC))(7,0xffffffff);
  x002_cutscene_end();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1SHOP_T ---- */
extern gh_undefined4 s2_shop_t_06060214(int param_1);
extern gh_undefined4 s2_shop_t_0606025C(int param_1);
extern void s2_shop_t_0606028C(int param_1);
extern gh_undefined4 s2_shop_t_06060A80(int param_1,int param_2);
extern gh_undefined4 s2_shop_t_06060B44(int param_1,int param_2);
extern void s2_shop_t_06060C7C(gh_undefined4 param_1,gh_undefined4 param_2);
extern void s2_shop_t_06060D68(int param_1);
extern void s2_shop_t_06060E8C(void);
extern void s2_shop_t_06060EDC(int param_1);
extern void s2_shop_t_06061300(void);
extern void s2_shop_t_06061380(int param_1);
extern void s2_shop_t_060618A0(int param_1);
extern gh_undefined4 s2_shop_t_060618FC(int param_1,gh_undefined4 param_2);
extern gh_undefined4 s2_shop_t_06061930(gh_uint param_1,int param_2,int param_3);
extern gh_undefined1 s2_shop_t_06061CC4(int param_1);
extern gh_undefined4 s2_shop_t_060620AC(int param_1);
extern gh_undefined1 s2_shop_t_06062104(int param_1);
extern void s2_shop_t_06063414(void);
extern int s2_shop_t_06063698(int param_1,int param_2,gh_undefined4 *param_3);
extern int s2_shop_t_06063B9C(int param_1,int param_2,gh_undefined4 param_3,gh_undefined4 *param_4);
extern gh_undefined4 s2_shop_t_060640A8(int param_1);
/* X1SHOP_T 0x06060214: LIB, 3 files */
LIB(X1SHOP_T, 0x06060214) gh_undefined4 s2_shop_t_06060214(int param_1)
{
  int iVar1;
  gh_undefined4 uVar2;
  
  iVar1 = x002_get_unit_record(param_1);
  uVar2 = 1;
  if (*(short *)(iVar1 + 0x30) == 0) {
    iVar1 = x002_get_unit_record(param_1);
    uVar2 = 1;
    if (*(short *)(iVar1 + 0x2c) == 0) {
      iVar1 = x002_get_unit_record(param_1);
      uVar2 = 1;
      if (*(short *)(iVar1 + 0x2e) == 0) {
        uVar2 = 0;
      }
    }
  }
  return uVar2;
}

/* X1SHOP_T 0x0606025C: LIB, 3 files */
LIB(X1SHOP_T, 0x0606025C) gh_undefined4 s2_shop_t_0606025C(int param_1)
{
  int iVar1;
  gh_undefined4 uVar2;
  
  iVar1 = x002_get_unit_record(param_1);
  uVar2 = 1;
  if ((*(char *)(iVar1 + 0xa6) < '\x01') && (uVar2 = 1, *(char *)(iVar1 + 0xa3) == '\0')) {
    uVar2 = 0;
  }
  return uVar2;
}

/* X1SHOP_T 0x0606028C: LIB, 3 files */
LIB(X1SHOP_T, 0x0606028C) void s2_shop_t_0606028C(int param_1)
{
  int iVar1;
  int a0;
  
  iVar1 = x002_get_unit_record(param_1);
  x003_text_style_reset();
  a0 = 3;
  if (*(short *)(iVar1 + 0x82) != 0) {
    iVar1 = s2_shop_t_0606025C(param_1);
    a0 = 5;
    if (iVar1 == 0) {
      return;
    }
  }
  x003_text_colour(a0);
  return;
}

/* X1SHOP_T 0x06060A80: LIB, 3 files */
LIBSYM(X1SHOP_T, 0x06065C80) extern u8 s2s_shop_t_06065C80[];
LIB(X1SHOP_T, 0x06060A80) gh_undefined4 s2_shop_t_06060A80(int param_1,int param_2)
{
  int iVar1;
  gh_byte *pbVar2;
  
  iVar1 = x002_get_unit_record((int)*(short *)(param_2 * 2 + ((u32)((u32)&s2s_shop_t_06065C80))));
  x003_window_remove_rect(param_1,0,0,(int)*(short *)(param_1 + 8),(int)*(short *)(param_1 + 10));
  pbVar2 = (gh_byte *)(iVar1 + 0x78);
  x003_print_msg(CLS_P78(pbVar2) + 0x19f,param_1,8,9);
  if ((CLS_LE31(CLS_P78(pbVar2))) && (9 < *(gh_byte *)(iVar1 + 0x13))) {
    ((s32 (*)())0x06054578)(param_1,3,0x20,0x27,5);
    x003_print_msg(CLS_PROMO1(CLS_P78(pbVar2)) + 0x19f,param_1,8,0x36);
  }
  else {
    x003_print_msg(0x6a,param_1,8,0x36);
  }
  return 0;
}

/* X1SHOP_T 0x06060B44: LIB, 3 files */
LIBSYM(X1SHOP_T, 0x0606440C) extern u8 s2s_shop_t_0606440C[];
LIBSYM(X1SHOP_T, 0x06064410) extern u8 s2s_shop_t_06064410[];
LIBSYM(X1SHOP_T, 0x06065C80) extern u8 s2s_shop_t_06065C80[];
LIBSYM(X1SHOP_T, 0x06065D2C) extern u8 s2s_shop_t_06065D2C[];
LIB(X1SHOP_T, 0x06060B44) gh_undefined4 s2_shop_t_06060B44(int param_1,int param_2)
{
  short *psVar1;
  int iVar2;
  
  x003_window_clear(param_1);
  iVar2 = 0;
  do {
    if ((*(volatile s16 *)((u32)((u32)&s2s_shop_t_06065D2C))) <= iVar2) break;
    psVar1 = (short *)((iVar2 + param_2) * 2 + ((u32)((u32)&s2s_shop_t_06065C80)));
    s2_shop_t_0606028C((int)*psVar1);
    x003_msg_arg_set((int)*psVar1,1);
    x003_print_msg(0x137,param_1,6,(s16)((int)(short)((short)iVar2 * 0xf + 2)));
    iVar2 = (int)(short)((short)iVar2 + 1);
  } while (iVar2 < 5);
  x003_text_style_reset();
  if (param_2 + 5 < (int)(*(volatile s16 *)((u32)((u32)&s2s_shop_t_06065D2C)))) {
    if ((*(volatile u32 *)((u32)((u32)&s2s_shop_t_06064410))) == 0) {
      (*(volatile u32 *)((u32)((u32)&s2s_shop_t_06064410))) = x003_cursor_new(param_1,1,0x4000,0);
      ((s32 (*)())0x0603698C)((*(volatile u32 *)((u32)((u32)&s2s_shop_t_06064410))),-0x2a,0x21,6);
    }
  }
  else if ((*(volatile u32 *)((u32)((u32)&s2s_shop_t_06064410))) != 0) {
    ((s32 (*)())0x06036998)((*(volatile u32 *)((u32)((u32)&s2s_shop_t_06064410))));
    (*(volatile u32 *)((u32)((u32)&s2s_shop_t_06064410))) = 0;
  }
  if (param_2 < 1) {
    if ((*(volatile u32 *)((u32)((u32)&s2s_shop_t_0606440C))) != 0) {
      ((s32 (*)())0x06036998)((*(volatile u32 *)((u32)((u32)&s2s_shop_t_0606440C))));
      (*(volatile u32 *)((u32)((u32)&s2s_shop_t_0606440C))) = 0;
    }
  }
  else if ((*(volatile u32 *)((u32)((u32)&s2s_shop_t_0606440C))) == 0) {
    (*(volatile u32 *)((u32)((u32)&s2s_shop_t_0606440C))) = x003_cursor_new(param_1,1,0xc000,0);
    ((s32 (*)())0x0603698C)((*(volatile u32 *)((u32)((u32)&s2s_shop_t_0606440C))),-0x2a,-0x21,6);
  }
  return 0;
}

/* X1SHOP_T 0x06060C7C: LIB, 3 files */
LIBSYM(X1SHOP_T, 0x06065B40) extern u8 s2s_shop_t_06065B40[];
LIBSYM(X1SHOP_T, 0x06065D4C) extern u8 s2s_shop_t_06065D4C[];
LIB(X1SHOP_T, 0x06060C7C) void s2_shop_t_06060C7C(gh_undefined4 param_1,gh_undefined4 param_2)
{
  (*(volatile u32 *)((u32)((u32)&s2s_shop_t_06065D4C))) = param_2;
  (*(volatile u32 *)((u32)((u32)&s2s_shop_t_06065B40))) = param_1;
  return;
}

/* X1SHOP_T 0x06060D68: LIB, 3 files */
LIBSYM(X1SHOP_T, 0x060643EC) extern u8 s2s_shop_t_060643EC[];
LIBSYM(X1SHOP_T, 0x060643F0) extern u8 s2s_shop_t_060643F0[];
LIBSYM(X1SHOP_T, 0x060643F4) extern u8 s2s_shop_t_060643F4[];
LIBSYM(X1SHOP_T, 0x06064404) extern u8 s2s_shop_t_06064404[];
LIBSYM(X1SHOP_T, 0x0606440C) extern u8 s2s_shop_t_0606440C[];
LIBSYM(X1SHOP_T, 0x06064410) extern u8 s2s_shop_t_06064410[];
LIBSYM(X1SHOP_T, 0x06065B50) extern u8 s2s_shop_t_06065B50[];
LIBSYM(X1SHOP_T, 0x06065D90) extern u8 s2s_shop_t_06065D90[];
LIBSYM(X1SHOP_T, 0x06065E84) extern u8 s2s_shop_t_06065E84[];
LIB(X1SHOP_T, 0x06060D68) void s2_shop_t_06060D68(int param_1)
{
  int a0;
  int iVar1;
  int *piVar2;
  int iVar3;
  
  if ((*(volatile u32 *)((u32)((u32)&s2s_shop_t_06064404))) != 0) {
    ((s32 (*)())0x06036998)((*(volatile u32 *)((u32)((u32)&s2s_shop_t_06064404))));
    (*(volatile u32 *)((u32)((u32)&s2s_shop_t_06064404))) = 0;
  }
  if ((*(volatile u32 *)((u32)((u32)&s2s_shop_t_06064410))) != 0) {
    ((s32 (*)())0x06036998)((*(volatile u32 *)((u32)((u32)&s2s_shop_t_06064410))));
    (*(volatile u32 *)((u32)((u32)&s2s_shop_t_06064410))) = 0;
  }
  if ((*(volatile u32 *)((u32)((u32)&s2s_shop_t_0606440C))) != 0) {
    ((s32 (*)())0x06036998)((*(volatile u32 *)((u32)((u32)&s2s_shop_t_0606440C))));
    (*(volatile u32 *)((u32)((u32)&s2s_shop_t_0606440C))) = 0;
  }
  if ((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643EC))) != 0) {
    x003_window_close_se((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643EC))));
    (*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643EC))) = 0;
  }
  if ((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F4))) != 0) {
    x003_window_close_se((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F4))));
    (*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F4))) = 0;
  }
  iVar1 = 0;
  ((s32 (*)())0x06054590)();
  do {
    piVar2 = (int *)(iVar1 * 4 + ((u32)((u32)&s2s_shop_t_06065B50)));
    if (*piVar2 != 0) {
      iVar3 = (short)iVar1 * 0x1c;
      a0 = *(int *)(iVar3 + ((u32)((u32)&s2s_shop_t_06065D90 + 0x4)));
      if (a0 != -1) {
        ((s32 (*)())FN1ST(0x060139F8))(a0);
        *(gh_undefined4 *)(iVar3 + ((u32)((u32)&s2s_shop_t_06065D90 + 0x4))) = 0xffffffff;
      }
      *piVar2 = 0;
    }
    iVar1 = (int)(short)((short)iVar1 + 1);
  } while (iVar1 < 7);
  if (param_1 != 0) {
    if ((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F0))) != 0) {
      x003_window_close_se((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F0))));
      s1st_load_wait();
      (*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F0))) = 0;
      if ((*(volatile u32 *)((u32)((u32)&s2s_shop_t_06065E84))) != -1) {
        ((s32 (*)())FN1ST(0x060139F8))((*(volatile u32 *)((u32)((u32)&s2s_shop_t_06065E84))));
      }
      (*(volatile u32 *)((u32)((u32)&s2s_shop_t_06065E84))) = -1;
    }
  }
  return;
}

/* X1SHOP_T 0x06060E8C: LIB, 3 files */
LIBSYM(X1SHOP_T, 0x060643E0) extern u8 s2s_shop_t_060643E0[];
LIBSYM(X1SHOP_T, 0x060643E4) extern u8 s2s_shop_t_060643E4[];
LIBSYM(X1SHOP_T, 0x060643E8) extern u8 s2s_shop_t_060643E8[];
LIB(X1SHOP_T, 0x06060E8C) void s2_shop_t_06060E8C(void)
{
  if ((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643E0))) != 0) {
    x003_window_close_se((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643E0))));
    (*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643E0))) = 0;
  }
  if ((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643E4))) != 0) {
    x003_window_close_se((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643E4))));
    (*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643E4))) = 0;
  }
  if ((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643E8))) != 0) {
    x003_window_close_se((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643E8))));
    (*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643E8))) = 0;
  }
  return;
}

/* X1SHOP_T 0x06060EDC: LIB, 3 files */
LIBSYM(X1SHOP_T, 0x060643E0) extern u8 s2s_shop_t_060643E0[];
LIBSYM(X1SHOP_T, 0x060643E4) extern u8 s2s_shop_t_060643E4[];
LIBSYM(X1SHOP_T, 0x060643E8) extern u8 s2s_shop_t_060643E8[];
LIB(X1SHOP_T, 0x06060EDC) void s2_shop_t_06060EDC(int param_1)
{
  gh_word wVar1;
  
  wVar1 = 0x70;
  if (param_1 != 0) {
    wVar1 = 0x9b;
  }
  if ((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643E0))) != 0) {
    *(gh_word *)((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643E0))) + 0xe) = wVar1;
  }
  if ((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643E4))) != 0) {
    *(gh_word *)((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643E4))) + 0xe) = wVar1;
  }
  if ((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643E8))) != 0) {
    *(gh_word *)((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643E8))) + 0xe) = wVar1;
    return;
  }
  return;
}

/* X1SHOP_T 0x06061300: LIB, 3 files */
LIBSYM(X1SHOP_T, 0x06064404) extern u8 s2s_shop_t_06064404[];
LIBSYM(X1SHOP_T, 0x06065B50) extern u8 s2s_shop_t_06065B50[];
LIBSYM(X1SHOP_T, 0x06065D90) extern u8 s2s_shop_t_06065D90[];
LIB(X1SHOP_T, 0x06061300) void s2_shop_t_06061300(void)
{
  int a0;
  int iVar1;
  int *piVar2;
  int iVar3;
  
  iVar1 = 0;
  do {
    piVar2 = (int *)(iVar1 * 4 + ((u32)((u32)&s2s_shop_t_06065B50)));
    if (*piVar2 != 0) {
      iVar3 = (short)iVar1 * 0x1c;
      a0 = *(int *)(iVar3 + ((u32)((u32)&s2s_shop_t_06065D90 + 0x4)));
      if (a0 != -1) {
        ((s32 (*)())FN1ST(0x060139F8))(a0);
        *(gh_undefined4 *)(iVar3 + ((u32)((u32)&s2s_shop_t_06065D90 + 0x4))) = 0xffffffff;
      }
      *piVar2 = 0;
    }
    iVar1 = (int)(short)((short)iVar1 + 1);
  } while (iVar1 < 7);
  if ((*(volatile u32 *)((u32)((u32)&s2s_shop_t_06064404))) != 0) {
    ((s32 (*)())0x06036998)((*(volatile u32 *)((u32)((u32)&s2s_shop_t_06064404))));
    (*(volatile u32 *)((u32)((u32)&s2s_shop_t_06064404))) = 0;
  }
  return;
}

/* X1SHOP_T 0x06061380: LIB, 3 files */
LIBSYM(X1SHOP_T, 0x060643F0) extern u8 s2s_shop_t_060643F0[];
LIBSYM(X1SHOP_T, 0x060643F8) extern u8 s2s_shop_t_060643F8[];
LIBSYM(X1SHOP_T, 0x060643FC) extern u8 s2s_shop_t_060643FC[];
LIBSYM(X1SHOP_T, 0x06064400) extern u8 s2s_shop_t_06064400[];
LIBSYM(X1SHOP_T, 0x06064404) extern u8 s2s_shop_t_06064404[];
LIBSYM(X1SHOP_T, 0x06065E84) extern u8 s2s_shop_t_06065E84[];
LIB(X1SHOP_T, 0x06061380) void s2_shop_t_06061380(int param_1)
{
  if ((param_1 != 0) && ((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F0))) != 0)) {
    s1st_load_wait();
    x003_window_close_se((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F0))));
    (*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F0))) = 0;
    ((s32 (*)())FN1ST(0x060139F8))((*(volatile u32 *)((u32)((u32)&s2s_shop_t_06065E84))));
    (*(volatile u32 *)((u32)((u32)&s2s_shop_t_06065E84))) = -1;
  }
  if ((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643FC))) != 0) {
    x003_window_close_se((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643FC))));
    (*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643FC))) = 0;
  }
  if ((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F8))) != 0) {
    if ((*(volatile u32 *)((u32)((u32)&s2s_shop_t_06064404))) != 0) {
      ((s32 (*)())0x06036998)((*(volatile u32 *)((u32)((u32)&s2s_shop_t_06064404))));
      (*(volatile u32 *)((u32)((u32)&s2s_shop_t_06064404))) = 0;
    }
    x003_window_close_se((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F8))));
    (*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F8))) = 0;
  }
  if ((*(volatile u32 *)((u32)((u32)&s2s_shop_t_06064400))) != 0) {
    x003_window_close_se((*(volatile u32 *)((u32)((u32)&s2s_shop_t_06064400))));
    (*(volatile u32 *)((u32)((u32)&s2s_shop_t_06064400))) = 0;
  }
  return;
}

/* X1SHOP_T 0x060618A0: LIB, 3 files */
LIBSYM(X1SHOP_T, 0x06065BB0) extern u8 s2s_shop_t_06065BB0[];
LIBSYM(X1SHOP_T, 0x06065D90) extern u8 s2s_shop_t_06065D90[];
LIB(X1SHOP_T, 0x060618A0) void s2_shop_t_060618A0(int param_1)
{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  if (0 < param_1) {
    iVar1 = 0;
    do {
      ((s32 (*)())FN1ST(0x060139F8))(*(int *)(iVar1 + ((u32)((u32)&s2s_shop_t_06065D90 + 0x4))));
      ((s32 (*)())FN1ST(0x060139F8))(*(int *)(iVar1 + ((u32)((u32)&s2s_shop_t_06065BB0 + 0x4))));
      *(gh_undefined4 *)(iVar1 + ((u32)((u32)&s2s_shop_t_06065D90 + 0x4))) = 0xffffffff;
      *(gh_undefined4 *)(iVar1 + ((u32)((u32)&s2s_shop_t_06065BB0 + 0x4))) = 0xffffffff;
      iVar2 = iVar2 + 1;
      iVar1 = iVar1 + 0x1c;
    } while (iVar2 < param_1);
  }
  return;
}

/* X1SHOP_T 0x060618FC: LIB, 3 files */
LIB(X1SHOP_T, 0x060618FC) gh_undefined4 s2_shop_t_060618FC(int param_1,gh_undefined4 param_2)
{
  gh_undefined4 uVar1;
  
  x003_msg_window(param_1,0x57,0x14,0x81);
  uVar1 = (*(gh_code *)0x60680a8)(1,param_2);
  x003_windows_close_all();
  return uVar1;
}

/* X1SHOP_T 0x06061930: LIB, 3 files */
LIB(X1SHOP_T, 0x06061930) gh_undefined4 s2_shop_t_06061930(gh_uint param_1,int param_2,int param_3)
{
  short *psVar1;
  gh_code *pcVar2;
  gh_undefined4 uVar3;
  
  psVar1 = (short *)x002_item_data(param_1 & 0x1ff);
  if (param_3 == 1) {
    if (((*(gh_byte *)((int)psVar1 + 3) & 1) != 0) && (param_2 < 2)) {
      return 0;
    }
    if (((*(gh_byte *)((int)psVar1 + 3) & 8) != 0) && (param_2 < 2)) {
      return 0;
    }
    if (*psVar1 == 0) {
      return 0;
    }
    return 1;
  }
  if (param_3 == 2) {
    if ((param_1 & 0x4000) != 0) {
      if (((*(gh_byte *)((int)psVar1 + 3) & 8) != 0) && (param_2 < 2)) {
        return 0;
      }
      return 1;
    }
LAB_060619be:
    uVar3 = 0;
  }
  else {
    if (param_3 == 4) {
      pcVar2 = (gh_code *)((u32)(&s2_shop_t_060620AC));
    }
    else {
      if (param_3 != 5) goto LAB_060619be;
      pcVar2 = (gh_code *)((u32)(&s2_shop_t_06062104));
    }
    uVar3 = (*pcVar2)(param_1 & 0x1ff);
  }
  return uVar3;
}

/* X1SHOP_T 0x06061CC4: LIB, 3 files */
LIB(X1SHOP_T, 0x06061CC4) gh_undefined1 s2_shop_t_06061CC4(int param_1)
{
  if (param_1 == 0) {
    return 0;
  }
  if (0 < param_1) {
    return 1;
  }
  return 2;
}

/* X1SHOP_T 0x060620AC: LIB, 3 files */
LIBSYM(X1SHOP_T, 0x0606441C) extern u8 s2s_shop_t_0606441C[];
LIBSYM(X1SHOP_T, 0x06064420) extern u8 s2s_shop_t_06064420[];
LIBSYM(X1SHOP_T, 0x06064970) extern u8 s2s_shop_t_06064970[];
LIB(X1SHOP_T, 0x060620AC) gh_undefined4 s2_shop_t_060620AC(int param_1)
{
  short sVar1;
  short *psVar2;
  int iVar3;
  
  psVar2 = (short *)((u32)((u32)&s2s_shop_t_06064420));
  iVar3 = 0;
  sVar1 = (*(volatile s16 *)((u32)((u32)&s2s_shop_t_06064420)));
  while (sVar1 != -1) {
    sVar1 = *psVar2;
    psVar2 = psVar2 + 0x14;
    if (sVar1 == param_1) {
      (*(volatile u32 *)((u32)((u32)&s2s_shop_t_0606441C))) = iVar3;
      return 2;
    }
    iVar3 = iVar3 + 1;
    sVar1 = *psVar2;
  }
  psVar2 = (short *)((u32)((u32)&s2s_shop_t_06064970));
  iVar3 = 0;
  sVar1 = (*(volatile s16 *)((u32)((u32)&s2s_shop_t_06064970)));
  while( 1 ) {
    if (sVar1 == -1) {
      return 0;
    }
    sVar1 = *psVar2;
    psVar2 = psVar2 + 6;
    if (sVar1 == param_1) break;
    sVar1 = *psVar2;
    iVar3 = iVar3 + 1;
  }
  (*(volatile u32 *)((u32)((u32)&s2s_shop_t_0606441C))) = iVar3;
  return 3;
}

/* X1SHOP_T 0x06062104: LIB, 3 files */
LIBSYM(X1SHOP_T, 0x06064970) extern u8 s2s_shop_t_06064970[];
LIBSYM(X1SHOP_T, 0x0606497C) extern u8 s2s_shop_t_0606497C[];
LIBSYM(X1SHOP_T, 0x06064980) extern u8 s2s_shop_t_06064980[];
LIB(X1SHOP_T, 0x06062104) gh_undefined1 s2_shop_t_06062104(int param_1)
{
  short sVar1;
  int iVar2;
  short *psVar3;
  
  psVar3 = (short *)((u32)((u32)&s2s_shop_t_06064970));
  iVar2 = 0;
  sVar1 = (*(volatile s16 *)((u32)((u32)&s2s_shop_t_06064970)));
  while( 1 ) {
    if (sVar1 == -1) {
      return 0;
    }
    if ((*psVar3 == (*(volatile u32 *)((u32)((u32)&s2s_shop_t_0606497C)))) && (psVar3[1] == param_1)) break;
    sVar1 = *(short *)((int)&(*(volatile u32 *)((u32)((u32)&s2s_shop_t_0606497C))) + iVar2);
    psVar3 = psVar3 + 6;
    iVar2 = iVar2 + 0xc;
  }
  (*(volatile u32 *)((u32)((u32)&s2s_shop_t_06064980))) = *(gh_undefined4 *)(psVar3 + 4);
  return 1;
}

/* X1SHOP_T 0x06063414: LIB, 3 files */
LIB(X1SHOP_T, 0x06063414) void s2_shop_t_06063414(void)
{
  s1st_sound_cmd(0x250);
  s1st_wait_frames(7);
  s1st_sound_cmd(0x250);
  s1st_wait_frames(0x15);
  s1st_sound_cmd(0x251);
  s1st_wait_frames(7);
  s1st_sound_cmd(0x250);
  s1st_wait_frames(7);
  s1st_sound_cmd(0x251);
  s1st_wait_frames(0x28);
  s1st_sound_cmd(0x219);
  s1st_wait_frames(9);
  s1st_sound_cmd(0x219);
  s1st_wait_frames(9);
  s1st_sound_cmd(0x219);
  s1st_wait_frames(10);
  s1st_sound_cmd(0x219);
  s1st_wait_frames(0xf);
  s1st_sound_cmd(0x219);
  s1st_wait_frames(0x28);
  s1st_sound_cmd(0x215);
  s1st_wait_frames(0x1e);
  return;
}

/* X1SHOP_T 0x06063698: LIB, 3 files */
LIBSYM(X1SHOP_T, 0x06063648) extern u8 s2s_shop_t_06063648[];
LIBSYM(X1SHOP_T, 0x06063654) extern u8 s2s_shop_t_06063654[];
LIBSYM(X1SHOP_T, 0x06063660) extern u8 s2s_shop_t_06063660[];
LIBSYM(X1SHOP_T, 0x0606366C) extern u8 s2s_shop_t_0606366C[];
LIBSYM(X1SHOP_T, 0x06063678) extern u8 s2s_shop_t_06063678[];
LIBSYM(X1SHOP_T, 0x06063684) extern u8 s2s_shop_t_06063684[];
LIBSYM(X1SHOP_T, 0x06063690) extern u8 s2s_shop_t_06063690[];
LIBSYM(X1SHOP_T, 0x0606441C) extern u8 s2s_shop_t_0606441C[];
LIBSYM(X1SHOP_T, 0x06064EB8) extern u8 s2s_shop_t_06064EB8[];
LIBSYM(X1SHOP_T, 0x06064EBA) extern u8 s2s_shop_t_06064EBA[];
LIBSYM(X1SHOP_T, 0x06064EBC) extern u8 s2s_shop_t_06064EBC[];
LIB(X1SHOP_T, 0x06063698) int s2_shop_t_06063698(int param_1,int param_2,gh_undefined4 *param_3)
{
  u32 pipe_frame[35];   /* the stack locals at Ghidra's offsets */
  gh_byte bVar1;
  short sVar2;
  gh_bool bVar3;
  gh_bool bVar4;
  gh_bool bVar5;
  int iVar6;
  int iVar7;
  short *psVar8;
  short *psVar9;
  gh_uint *puVar10;
  int iVar11;
  int iVar12;
  
  puVar10 = ((gh_uint *)((u8 *)pipe_frame + 0x0));
  (*(int *)((u8 *)pipe_frame + 0x58)) = 0;
  bVar4 = 0;
  (*(int *)((u8 *)pipe_frame + 0x5C)) = 0;
  ((gh_uint *)((u8 *)pipe_frame + 0x44))[2] = param_1;
  ((gh_uint *)((u8 *)pipe_frame + 0x44))[3] = param_2;
  (*(gh_undefined4 * *)((u8 *)pipe_frame + 0x54)) = param_3;
  (*(int *)((u8 *)pipe_frame + 0x60)) = x002_get_unit_record(param_2);
  s2_shop_t_060640A8(((gh_uint *)((u8 *)pipe_frame + 0x44))[2]);
  iVar6 = x002_flag_test(0x128);
  if (iVar6 != 0) {
    s1st_debug_print_dec((*(volatile u32 *)((u32)((u32)&s2s_shop_t_0606441C))),0xf,10);
    s1st_debug_print_dec(((gh_uint *)((u8 *)pipe_frame + 0x44))[2],0xf,0xb);
  }
  iVar6 = x002_item_data((int)(short)(*(gh_ushort *)((*(int *)((u8 *)pipe_frame + 0x60)) + 0x2c) & 0x1ff));
  ((gh_uint *)((u8 *)pipe_frame + 0x44))[0] = (gh_uint)*(gh_byte *)(iVar6 + 2);
  iVar6 = x002_item_data((int)(short)(*(gh_ushort *)((*(int *)((u8 *)pipe_frame + 0x60)) + 0x2e) & 0x1ff));
  iVar12 = 0;
  ((gh_uint *)((u8 *)pipe_frame + 0x44))[1] = (gh_uint)*(gh_byte *)(iVar6 + 2);
  do {
    *puVar10 = (gh_uint)*(gh_byte *)((*(int *)((u8 *)pipe_frame + 0x60)) + iVar12 + 0x5a);
    iVar6 = x002_flag_test(0x128);
    if (iVar6 != 0) {
      s1st_debug_print_dec(*puVar10,0,iVar12 + 0xf);
    }
    iVar12 = iVar12 + 1;
    puVar10 = puVar10 + 1;
  } while (iVar12 < 8);
  (*(gh_undefined4 *)((u8 *)pipe_frame + 0x20)) = 0x81;
  iVar6 = x002_flag_test(0x128);
  if (iVar6 != 0) {
    s1st_debug_print_dec((int)*(short *)((*(volatile u32 *)((u32)((u32)&s2s_shop_t_0606441C))) * 0x28 + ((u32)((u32)&s2s_shop_t_06064EB8))),0,7);
    s1st_debug_print_dec((*(volatile u32 *)((u32)((u32)&s2s_shop_t_0606441C))),0,9);
    s1st_debug_print_dec(((gh_uint *)((u8 *)pipe_frame + 0x44))[2],0,10);
    s1st_debug_print_dec(((gh_uint *)((u8 *)pipe_frame + 0x44))[3],0,0xb);
    s1st_debug_print_dec(((gh_uint *)((u8 *)pipe_frame + 0x44))[0],0,0xc);
    s1st_debug_print_dec(((gh_uint *)((u8 *)pipe_frame + 0x44))[1],0,0xd);
  }
  psVar8 = (short *)((*(volatile u32 *)((u32)((u32)&s2s_shop_t_0606441C))) * 0x28 + ((u32)((u32)&s2s_shop_t_06064EB8)));
  iVar12 = 0;
  iVar6 = (*(volatile u32 *)((u32)((u32)&s2s_shop_t_0606441C)));
  if ((int)*psVar8 == ((gh_uint *)((u8 *)pipe_frame + 0x44))[2]) {
    do {
      iVar7 = x002_flag_test(0x128);
      if (iVar7 != 0) {
        s1st_debug_print_dec(iVar6,10,iVar12 + 0xf);
      }
      bVar3 = psVar8[1] == 0x81;
      iVar7 = 0;
      puVar10 = ((gh_uint *)((u8 *)pipe_frame + 0x0));
      if (bVar3) {
        s1st_debug_print(((u32)((u32)&s2s_shop_t_06063648)),0xf,5);
        bVar5 = !bVar3;
        bVar4 = bVar3;
      }
      else {
        do {
          iVar7 = iVar7 + 1;
          if ((int)psVar8[1] == *(int *)((int)puVar10 + 0x44)) {
            s1st_debug_print(((u32)((u32)&s2s_shop_t_06063654)),0xf,5);
            bVar5 = 0;
            bVar4 = 1;
            goto LAB_06063886;
          }
          puVar10 = (gh_uint *)((int)puVar10 + 4);
        } while (iVar7 < 2);
        bVar5 = !bVar4;
      }
LAB_06063886:
      psVar8 = psVar8 + 0x14;
      if (!bVar5) {
        ((s32 (*)())FN1ST(0x060146C4))();
        s1st_wait_frames(1);
        s1st_debug_print(((u32)((u32)&s2s_shop_t_06063654)),0xf,5);
        break;
      }
      iVar6 = iVar6 + 1;
      iVar12 = iVar12 + 1;
    } while ((int)*psVar8 == ((gh_uint *)((u8 *)pipe_frame + 0x44))[2]);
  }
  if (!bVar4) {
    s1st_debug_print(((u32)((u32)&s2s_shop_t_06063660)),0xf,5);
    s1st_debug_print_dec((int)*(short *)(((u8 *)((u32)((u32)&s2s_shop_t_06064EBA))) + (*(volatile u32 *)((u32)((u32)&s2s_shop_t_0606441C))) * 0x28),0x14,0xd);
    iVar7 = (*(volatile u32 *)((u32)((u32)&s2s_shop_t_0606441C))) * 0x28;
    iVar12 = (*(volatile u32 *)((u32)((u32)&s2s_shop_t_0606441C)));
    iVar6 = (*(int *)((u8 *)pipe_frame + 0x5C));
    if ((int)*(short *)(iVar7 + ((u32)((u32)&s2s_shop_t_06064EB8))) == ((gh_uint *)((u8 *)pipe_frame + 0x44))[2]) {
      do {
        iVar6 = x002_flag_test(0x128);
        if (iVar6 != 0) {
          s1st_debug_print_dec((int)*(short *)(iVar7 + ((u32)((u32)&s2s_shop_t_06064EBA))),0x14,0xd);
        }
        iVar6 = 0;
        puVar10 = ((gh_uint *)((u8 *)pipe_frame + 0x0));
        do {
          iVar11 = x002_flag_test(0x128);
          if (iVar11 != 0) {
            s1st_debug_print_dec(iVar6,0x19,6);
            s1st_debug_print_dec(*puVar10,0x19,7);
            s1st_wait_frames(0x1e);
            s1st_debug_print(((u32)((u32)&s2s_shop_t_0606366C)),0x19,6);
            s1st_debug_print(((u32)((u32)&s2s_shop_t_0606366C)),0x19,7);
          }
          if ((int)*(short *)(iVar7 + ((u32)((u32)&s2s_shop_t_06064EBA))) == *puVar10) {
            (*(int *)((u8 *)pipe_frame + 0x5C)) = iVar12;
            s1st_debug_print(((u32)((u32)&s2s_shop_t_06063678)),0xf,5);
            bVar4 = 1;
            break;
          }
          iVar6 = iVar6 + 1;
          puVar10 = puVar10 + 1;
        } while (iVar6 < 9);
        iVar6 = (*(int *)((u8 *)pipe_frame + 0x5C));
        if (bVar4) break;
        psVar8 = (short *)((int)&(*(volatile s16 *)((u32)((u32)&s2s_shop_t_06064EBC + 0x24))) + iVar7);
        iVar12 = iVar12 + 1;
        iVar7 = iVar7 + 0x28;
      } while ((int)*psVar8 == ((gh_uint *)((u8 *)pipe_frame + 0x44))[2]);
    }
  }
  (*(int *)((u8 *)pipe_frame + 0x5C)) = iVar6;
  s1st_debug_print_dec((*(int *)((u8 *)pipe_frame + 0x5C)),0x1c,0xf);
  s1st_debug_print_dec((int)*(short *)((*(int *)((u8 *)pipe_frame + 0x5C)) * 0x28 + ((u32)((u32)&s2s_shop_t_06064EBA))),0x1c,0x10);
  iVar6 = 0;
  do {
    s1st_debug_print_dec((int)*(short *)(iVar6 * 4 + (*(int *)((u8 *)pipe_frame + 0x5C)) * 0x28 + ((u32)((u32)&s2s_shop_t_06064EBC))),0x1c,iVar6 + 0x12)
    ;
    iVar6 = iVar6 + 1;
  } while (iVar6 < 8);
  if (!bVar4) {
LAB_06063ac8:
    s1st_debug_print(((u32)((u32)&s2s_shop_t_06063684)),0xf,6);
    *(*(gh_undefined4 * *)((u8 *)pipe_frame + 0x54)) = 0;
    return 0;
  }
  do {
    iVar12 = 0;
    iVar6 = 0;
    psVar8 = ((short *)((u8 *)pipe_frame + 0x24));
    do {
      iVar7 = iVar6 * 4 + (*(int *)((u8 *)pipe_frame + 0x5C)) * 0x28;
      iVar11 = (int)*(short *)(((u8 *)((u32)((u32)&s2s_shop_t_06064EBC))) + iVar7);
      if (iVar11 == 0) break;
      iVar11 = x002_can_equip(((gh_uint *)((u8 *)pipe_frame + 0x44))[3],iVar11);
      s1st_debug_print_dec(iVar11,0x14,iVar6 + 0x12);
      if (iVar11 == 0) {
        sVar2 = *(short *)(((u8 *)((u32)((u32)&s2s_shop_t_06064EBC))) + iVar7);
        *psVar8 = sVar2;
        s1st_debug_print_dec((s16)((int)sVar2),0x19,iVar6 + 3);
        psVar9 = psVar8 + 1;
        psVar8 = psVar8 + 2;
        iVar12 = iVar12 + 1;
        *psVar9 = *(short *)(((u8 *)((u32)((u32)&s2s_shop_t_06064EBC + 0x2))) + iVar7);
      }
      iVar6 = iVar6 + 1;
    } while (iVar6 < 8);
    if (iVar12 != 0) break;
    if ((*(int *)((u8 *)pipe_frame + 0x58)) != 0) goto LAB_06063ac8;
    bVar1 = *(gh_byte *)((*(int *)((u8 *)pipe_frame + 0x60)) + 0x78);
    if (WIDE_SEL(CLASSES, 0x1f < bVar1, CLS_GT31(CLS_REC(((u8 *)(*(int *)((u8 *)pipe_frame + 0x60))))))) break;
    (*(int *)((u8 *)pipe_frame + 0x58)) = 1;
    WIDE_SEL(CLASSES, (void)(*(gh_byte *)((*(int *)((u8 *)pipe_frame + 0x60)) + 0x78) = bVar1 + 0x20), (void)CLS_TRY(((u8 *)(*(int *)((u8 *)pipe_frame + 0x60)))));
  } while( 1 );
  if ((*(int *)((u8 *)pipe_frame + 0x58)) != 0) {
    WIDE_SEL(CLASSES, (void)(*(char *)((*(int *)((u8 *)pipe_frame + 0x60)) + 0x78) = *(char *)((*(int *)((u8 *)pipe_frame + 0x60)) + 0x78) + -0x20), (void)CLS_UNDO(((u8 *)(*(int *)((u8 *)pipe_frame + 0x60)))));
  }
  iVar6 = 0;
  iVar7 = 0;
  *(*(gh_undefined4 * *)((u8 *)pipe_frame + 0x54)) = *(gh_undefined4 *)(((u8 *)((u32)((u32)&s2s_shop_t_06064EBC + 0x20))) + (*(int *)((u8 *)pipe_frame + 0x5C)) * 0x28);
  if (0 < iVar12) {
    psVar8 = ((short *)((u8 *)pipe_frame + 0x24));
    do {
      psVar9 = psVar8 + 1;
      psVar8 = psVar8 + 2;
      iVar7 = iVar7 + 1;
      iVar6 = iVar6 + *psVar9;
    } while (iVar7 < iVar12);
  }
  iVar7 = 0;
  iVar6 = s1st_rand_n(iVar6);
  if (0 < iVar12) {
    psVar8 = ((short *)((u8 *)pipe_frame + 0x24));
    do {
      bVar4 = iVar6 <= psVar8[1];
      iVar6 = iVar6 - psVar8[1];
      if (bVar4) break;
      iVar7 = iVar7 + 1;
      psVar8 = psVar8 + 2;
    } while (iVar7 < iVar12);
  }
  sVar2 = ((short *)((u8 *)pipe_frame + 0x24))[iVar7 * 2];
  s1st_debug_print_dec((int)sVar2,0xf,0x14);
  s1st_debug_print(((u32)((u32)&s2s_shop_t_06063690)),0xc,0x14);
  return (int)sVar2;
}

/* X1SHOP_T 0x06063B9C: LIB, 3 files */
LIBSYM(X1SHOP_T, 0x0606441C) extern u8 s2s_shop_t_0606441C[];
LIBSYM(X1SHOP_T, 0x06065408) extern u8 s2s_shop_t_06065408[];
LIB(X1SHOP_T, 0x06063B9C) int s2_shop_t_06063B9C(int param_1,int param_2,gh_undefined4 param_3,gh_undefined4 *param_4)
{
  short sVar1;
  gh_bool bVar2;
  short *psVar3;
  short *psVar4;
  
  psVar3 = (short *)((*(volatile u32 *)((u32)((u32)&s2s_shop_t_0606441C))) * 0xc + ((u32)((u32)&s2s_shop_t_06065408)));
  sVar1 = *psVar3;
  bVar2 = 0;
  do {
    psVar4 = (short *)((u32)((u32)&s2s_shop_t_06065408));
    if (sVar1 != param_1) {
LAB_06063bcc:
      if (bVar2) {
        *param_4 = *(gh_undefined4 *)(psVar4 + 4);
        return (int)psVar4[2];
      }
      return 0;
    }
    if (psVar3[1] == param_2) {
      bVar2 = 1;
      psVar4 = psVar3;
      goto LAB_06063bcc;
    }
    psVar3 = psVar3 + 6;
    sVar1 = *psVar3;
  } while( 1 );
}

/* X1SHOP_T 0x060640A8: LIB, 3 files */
LIBSYM(X1SHOP_T, 0x0606441C) extern u8 s2s_shop_t_0606441C[];
LIBSYM(X1SHOP_T, 0x06064EB8) extern u8 s2s_shop_t_06064EB8[];
LIB(X1SHOP_T, 0x060640A8) gh_undefined4 s2_shop_t_060640A8(int param_1)
{
  short sVar1;
  int iVar2;
  short *psVar3;
  
  s1st_debug_print_dec(param_1,0x14,10);
  psVar3 = (short *)((u32)((u32)&s2s_shop_t_06064EB8));
  s1st_debug_print_dec((int)(*(volatile s16 *)((u32)((u32)&s2s_shop_t_06064EB8))),0x14,0xb);
  iVar2 = 0;
  sVar1 = (*(volatile s16 *)((u32)((u32)&s2s_shop_t_06064EB8)));
  while( 1 ) {
    if (sVar1 == -1) {
      return 0;
    }
    sVar1 = *psVar3;
    psVar3 = psVar3 + 0x14;
    if (sVar1 == param_1) break;
    sVar1 = *psVar3;
    iVar2 = iVar2 + 1;
  }
  (*(volatile u32 *)((u32)((u32)&s2s_shop_t_0606441C))) = iVar2;
  return 2;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1TEST01 ---- */
extern void s2_test01_0605F5D4(int *param_1,int param_2);
/* X1TEST01 0x0605F5D4: LIB, 2 files */
LIB(X1TEST01, 0x0605F5D4) void s2_test01_0605F5D4(int *param_1,int param_2)
{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int a1;
  
  iVar5 = param_1[8];
  iVar6 = param_1[9];
  if (param_2 == 0) {
    for (iVar3 = 0; iVar3 < iVar5 * iVar6; iVar3 = iVar3 + 1) {
      iVar2 = s1st_rand16();
      *(gh_ushort *)(*param_1 + iVar3 * 4) = ((gh_ushort)iVar2 & 0x3ff) - 0x200;
      *(gh_undefined2 *)(*param_1 + iVar3 * 4 + 2) = 0;
    }
    iVar3 = 0;
    if (0 < iVar5 * iVar6) {
      do {
        iVar2 = iVar3 * 4;
        *(gh_word *)(iVar2 + param_1[5]) = 0xff;
        *(gh_undefined2 *)(param_1[5] + iVar2 + 2) = 0x50;
        if ((iVar3 < iVar5) || (iVar5 * (iVar6 + -1) <= iVar3)) {
          *(gh_word *)(param_1[5] + iVar2 + 2) = 0xb4;
          *(gh_word *)(iVar2 + param_1[5]) = 0xf0;
        }
        iVar3 = iVar3 + 1;
      } while (iVar3 < iVar5 * iVar6);
    }
    *(gh_undefined2 *)param_1[5] = 0;
    *(gh_undefined2 *)(param_1[5] + 2) = 0x10;
    iVar5 = iVar5 * iVar6 * 4;
    *(gh_undefined2 *)(param_1[5] + iVar5 + -4) = 0;
    *(gh_undefined2 *)(iVar5 + param_1[5] + -2) = 0x10;
  }
  else {
    iVar3 = s1st___sdivsi3(0x1400,iVar5 * iVar6);
    iVar2 = s1st___sdivsi3(param_2,iVar3);
    iVar4 = 0;
    if (param_2 == iVar2 * iVar3) {
      do {
        iVar4 = iVar4 + 1;
        iVar3 = s1st_rand16();
        a1 = iVar5 * iVar6;
        iVar2 = s1st___sdivsi3(iVar3,a1);
        iVar1 = s1st_rand16();
        *(gh_ushort *)((iVar3 - iVar2 * a1) * 4 + *param_1 + 2) = ((gh_ushort)iVar1 & 0x1f) * 0x80 - 0x7c0
        ;
        s1st_rand16();
      } while (iVar4 < 2);
    }
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1LINE_C ---- */
extern void s2_line_c_0605E234(int param_1);
extern void s2_line_c_0605E2D8(int param_1,int param_2);
/* X1LINE_C 0x0605E234: LIB, 3 files */
LIBSYM(X1LINE_C, 0x06060B8C) extern u8 s2s_line_c_06060B8C[];
LIB(X1LINE_C, 0x0605E234) void s2_line_c_0605E234(int param_1)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x833);
  if (iVar1 != 0) {
    iVar1 = x022_actor_get(0x14);
    if (iVar1 != 0) {
      x022_actor_set_pos(param_1,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
    }
    x022_actor_run_script_tgt(param_1,0x14,((u32)((u32)&s2s_line_c_06060B8C)));
    x022_actor_set_speed(param_1,0x80000,0x40000);
  }
  return;
}

/* X1LINE_C 0x0605E2D8: LIB, 2 files */
LIBSYM(X1LINE_C, 0x06060820) extern u8 s2s_line_c_06060820[];
LIB(X1LINE_C, 0x0605E2D8) void s2_line_c_0605E2D8(int param_1,int param_2)
{
  if ((*(volatile u32 *)((u32)((u32)&s2s_line_c_06060820))) != 0) {
    x003_window_close_se((*(volatile u32 *)((u32)((u32)&s2s_line_c_06060820))));
    (*(volatile u32 *)((u32)((u32)&s2s_line_c_06060820))) = 0;
  }
  (*(volatile u32 *)((u32)((u32)&s2s_line_c_06060820))) = x003_window_open_se(param_1,param_2,0x54,0x1c,0);
  x003_print_msg(0x99a,(*(volatile u32 *)((u32)((u32)&s2s_line_c_06060820))),0,-1);
  x003_print_msg(0x99b,(*(volatile u32 *)((u32)((u32)&s2s_line_c_06060820))),0x48,0xf);
  x003_print_number(*(int *)((*(volatile u32 *)0x0602A054) + 0xc),6,(*(volatile u32 *)((u32)((u32)&s2s_line_c_06060820))),8,0xf);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X12BALCH ---- */
extern gh_undefined4 s2_2balch_0605E424(void);
extern gh_undefined4 s2_2balch_0605E994(void);
extern gh_undefined4 s2_2balch_0605ECA8(void);
/* X12BALCH 0x0605E424: LIB, 15 files */
LIBSYM(X12BALCH, 0x0605E164) extern u8 s2s_2balch_0605E164[];
LIBSYM(X12BALCH, 0x0605E190) extern u8 s2s_2balch_0605E190[];
LIBSYM(X12BALCH, 0x0605E218) extern u8 s2s_2balch_0605E218[];
LIBSYM(X12BALCH, 0x0606138C) extern u8 s2s_2balch_0606138C[];
LIBSYM(X12BALCH, 0x06061398) extern u8 s2s_2balch_06061398[];
LIB(X12BALCH, 0x0605E424) gh_undefined4 s2_2balch_0605E424(void)
{
  u32 pipe_frame[44];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  gh_uint a0;
  short *psVar3;
  gh_bool bVar4;
  
  psVar3 = ((short *)((u8 *)pipe_frame + 0x0));
  x003_msg_window((*(volatile u32 *)((u32)((u32)&s2s_2balch_0606138C))) + 1,0x57,0x14,0x81);
  (*(int *)((u8 *)pipe_frame + 0x80)) = bank_s2_force_list(0,((short *)((u8 *)pipe_frame + 0x0)));
  (*(int *)((u8 *)pipe_frame + 0x7C)) = 0;
  bVar4 = 0;
  if (0 < (*(int *)((u8 *)pipe_frame + 0x80))) {
    do {
      iVar1 = x002_get_unit_record((int)*psVar3);
      (*(short * *)((u8 *)pipe_frame + 0x84)) = (short *)(iVar1 + 0x82);
      if (*(*(short * *)((u8 *)pipe_frame + 0x84)) == 0) {
        bVar4 = 1;
        iVar2 = 0;
        if (CLS_GT31(CLS_REC((u8 *)iVar1))) {
          iVar2 = 10;
        }
        a0 = ((gh_uint)*(gh_byte *)(iVar1 + 0x13) + iVar2) * 0x14;
        if (9999 < a0) {
          a0 = 9999;
        }
        x003_msg_arg_set((int)*psVar3,1);
        x003_msg_window((*(volatile u32 *)((u32)((u32)&s2s_2balch_06061398))),0x57,0x14,0x81);
        x003_msg_arg_set((int)*psVar3,1);
        x003_msg_arg_set(a0,5);
        ((s32 (*)())((u32)&s2s_2balch_0605E190))(0xf0,0x98);
        iVar2 = (*(gh_code *)0x28c030)((*(volatile u32 *)((u32)((u32)&s2s_2balch_06061398))) + 1,100);
        if (iVar2 == 0) {
          x003_windows_close_all();
          if (*(int *)((*(volatile u32 *)0x0602A054) + 0xc) < (int)a0) {
            iVar1 = (*(volatile u32 *)((u32)((u32)&s2s_2balch_06061398))) + 2;
            goto LAB_0605e5ec;
          }
          ((s32 (*)())((u32)&s2s_2balch_0605E164))(-a0);
          *(*(short * *)((u8 *)pipe_frame + 0x84)) = *(short *)(iVar1 + 0x10);
          *(gh_undefined1 *)(iVar1 + 0x84) = *(gh_undefined1 *)(iVar1 + 0x12);
          *(gh_undefined1 *)(iVar1 + 0xa3) = 0;
          *(gh_undefined1 *)(iVar1 + 0xa6) = 0;
          x002_unit_recalc((int)*psVar3);
          s1st_sound_cmd(0x100);
          s1st_wait_frames(2);
          s1st_jingle_wait();
          ((s32 (*)())((u32)&s2s_2balch_0605E190))(0xf0,0x98);
          x003_msg_arg_set((int)*psVar3,1);
          x003_msg_window((*(volatile u32 *)((u32)((u32)&s2s_2balch_06061398))) + 3,0x57,0x14,0x81);
        }
        else {
          x003_windows_close_all();
          iVar1 = (*(volatile u32 *)((u32)((u32)&s2s_2balch_0606138C))) + 3;
LAB_0605e5ec:
          x003_msg_window(iVar1,0x57,0x14,0x81);
        }
        ((s32 (*)())((u32)&s2s_2balch_0605E218))();
      }
      (*(int *)((u8 *)pipe_frame + 0x7C)) = (*(int *)((u8 *)pipe_frame + 0x7C)) + 1;
      psVar3 = psVar3 + 1;
    } while ((*(int *)((u8 *)pipe_frame + 0x7C)) < (*(int *)((u8 *)pipe_frame + 0x80)));
  }
  if (!bVar4) {
    x003_msg_arg_set((int)((short *)((u8 *)pipe_frame + 0x0))[0],1);
    x003_msg_window((*(volatile u32 *)((u32)((u32)&s2s_2balch_0606138C))) + 2,0x57,0x14,0x81);
  }
  return 0;
}

/* X12BALCH 0x0605E994: LIB, 15 files */
LIBSYM(X12BALCH, 0x0605E164) extern u8 s2s_2balch_0605E164[];
LIBSYM(X12BALCH, 0x0605E190) extern u8 s2s_2balch_0605E190[];
LIBSYM(X12BALCH, 0x0605E218) extern u8 s2s_2balch_0605E218[];
LIBSYM(X12BALCH, 0x0605E664) extern u8 s2s_2balch_0605E664[];
LIBSYM(X12BALCH, 0x0605E91C) extern u8 s2s_2balch_0605E91C[];
LIBSYM(X12BALCH, 0x0606138C) extern u8 s2s_2balch_0606138C[];
LIBSYM(X12BALCH, 0x06061394) extern u8 s2s_2balch_06061394[];
LIBSYM(X12BALCH, 0x060613A4) extern u8 s2s_2balch_060613A4[];
LIB(X12BALCH, 0x0605E994) gh_undefined4 s2_2balch_0605E994(void)
{
  u32 pipe_frame[42];   /* the stack locals at Ghidra's offsets */
  gh_bool bVar1;
  int iVar2;
  int iVar3;
  short *psVar4;
  short *psVar5;
  int iVar6;
  
  psVar4 = ((short *)((u8 *)pipe_frame + 0x0));
  psVar5 = ((short *)((u8 *)pipe_frame + 0x0));
  bVar1 = 0;
  x003_msg_window((*(volatile u32 *)((u32)((u32)&s2s_2balch_0606138C))) + 1,0x57,0x14,0x81);
  (*(int *)((u8 *)pipe_frame + 0x7C)) = bank_s2_force_list(0,((short *)((u8 *)pipe_frame + 0x0)));
  iVar6 = 0;
  if (0 < (*(int *)((u8 *)pipe_frame + 0x7C))) {
    do {
      iVar2 = x002_get_unit_record((int)*psVar4);
      if (('\0' < *(char *)(iVar2 + 0xa6)) && (*(short *)(iVar2 + 0x82) != 0)) {
        bVar1 = 1;
        iVar2 = ((s32 (*)())((u32)&s2s_2balch_0605E91C))((int)*psVar4);
        x003_msg_arg_set((int)*psVar4,1);
        x003_msg_arg_set((int)*psVar4,1);
        x003_msg_window((*(volatile u32 *)((u32)((u32)&s2s_2balch_060613A4))),0x57,0x14,0x81);
        x003_msg_arg_set((int)*psVar4,1);
        x003_msg_arg_set(iVar2,5);
        ((s32 (*)())((u32)&s2s_2balch_0605E190))(0xf0,0x98);
        iVar3 = (*(gh_code *)0x28c030)((*(volatile u32 *)((u32)((u32)&s2s_2balch_060613A4))) + 1,100);
        if (iVar3 == 0) {
          x003_windows_close_all();
          if (*(int *)((*(volatile u32 *)0x0602A054) + 0xc) < iVar2) {
            iVar2 = (*(volatile u32 *)((u32)((u32)&s2s_2balch_060613A4))) + 2;
            goto LAB_0605eaae;
          }
          ((s32 (*)())((u32)&s2s_2balch_0605E664))((int)*psVar4);
        }
        else {
          x003_windows_close_all();
          iVar2 = (*(volatile u32 *)((u32)((u32)&s2s_2balch_0606138C))) + 3;
LAB_0605eaae:
          x003_msg_window(iVar2,0x57,0x14,0x81);
        }
        ((s32 (*)())((u32)&s2s_2balch_0605E218))();
      }
      iVar6 = iVar6 + 1;
      psVar4 = psVar4 + 1;
    } while (iVar6 < (*(int *)((u8 *)pipe_frame + 0x7C)));
  }
  iVar6 = 0;
  if (0 < (*(int *)((u8 *)pipe_frame + 0x7C))) {
    do {
      iVar2 = x002_get_unit_record((int)*psVar5);
      if ((*(char *)(iVar2 + 0xa3) != '\0') && (*(short *)(iVar2 + 0x82) != 0)) {
        bVar1 = 1;
        x003_msg_arg_set((int)*psVar5,1);
        x003_msg_arg_set((int)*psVar5,1);
        x003_msg_window((*(volatile u32 *)((u32)((u32)&s2s_2balch_06061394))),0x57,0x14,0x81);
        ((s32 (*)())((u32)&s2s_2balch_0605E190))(0xf0,0x98);
        x003_msg_arg_set((int)*psVar5,1);
        x003_msg_arg_set(10,5);
        iVar3 = (*(gh_code *)0x28c030)((*(volatile u32 *)((u32)((u32)&s2s_2balch_06061394))) + 1,100);
        if (iVar3 == 0) {
          x003_windows_close_all();
          if (*(int *)((*(volatile u32 *)0x0602A054) + 0xc) < 10) {
            iVar2 = (*(volatile u32 *)((u32)((u32)&s2s_2balch_06061394))) + 2;
            goto LAB_0605ebac;
          }
          s1st_sound_cmd(0x101);
          *(char *)(iVar2 + 0xa3) = '\0';
          ((s32 (*)())((u32)&s2s_2balch_0605E164))(0xfffffff6);
          ((s32 (*)())((u32)&s2s_2balch_0605E190))(0xf0,0x98);
          x003_msg_arg_set((int)*psVar5,1);
          s1st_jingle_wait();
          x003_msg_window((*(volatile u32 *)((u32)((u32)&s2s_2balch_06061394))) + 3,0x57,0x14,0x81);
        }
        else {
          x003_windows_close_all();
          iVar2 = (*(volatile u32 *)((u32)((u32)&s2s_2balch_0606138C))) + 3;
LAB_0605ebac:
          x003_msg_window(iVar2,0x57,0x14,0x81);
        }
        ((s32 (*)())((u32)&s2s_2balch_0605E218))();
      }
      iVar6 = iVar6 + 1;
      psVar5 = psVar5 + 1;
    } while (iVar6 < (*(int *)((u8 *)pipe_frame + 0x7C)));
  }
  if (!bVar1) {
    x003_msg_arg_set((int)((short *)((u8 *)pipe_frame + 0x0))[0],1);
    x003_msg_window((*(volatile u32 *)((u32)((u32)&s2s_2balch_0606138C))) + 2,0x57,0x14,0x81);
  }
  return 0;
}

/* X12BALCH 0x0605ECA8: LIB, 15 files */
LIBSYM(X12BALCH, 0x0605F0A8) extern u8 s2s_2balch_0605F0A8[];
LIBSYM(X12BALCH, 0x060613A0) extern u8 s2s_2balch_060613A0[];
LIB(X12BALCH, 0x0605ECA8) gh_undefined4 s2_2balch_0605ECA8(void)
{
  u32 pipe_frame[42];   /* the stack locals at Ghidra's offsets */
  gh_bool bVar1;
  int iVar2;
  gh_byte *pbVar3;
  gh_uint a0;
  int iVar4;
  
  iVar4 = 0;
  (*(int *)((u8 *)pipe_frame + 0x7C)) = x002_flag_test(0x22e);
  iVar2 = ((s32 (*)())(&s2_2balch_0605EC3C))(((short *)((u8 *)pipe_frame + 0x0)));
  if (iVar2 == 0) {
    x003_msg_window((*(volatile u32 *)((u32)((u32)&s2s_2balch_060613A0))),0x57,0x14,0x81);
    return 0;
  }
  bank_s2_force_list(0,((short *)((u8 *)pipe_frame + 0x0)));
  x002_flag_set(0x22e);
  (*(gh_code *)0x28c00c)(1);
LAB_0605ed02:
  iVar2 = ((s32 (*)())(&s2_2balch_0605EC3C))(((short *)((u8 *)pipe_frame + 0x0)));
  if (iVar2 == 0) {
LAB_0605eeac:
    (*(gh_code *)0x28c024)(1);
    if ((*(int *)((u8 *)pipe_frame + 0x7C)) != 0) {
      return 0;
    }
    x002_flag_clear(0x22e);
    return 0;
  }
  x003_msg_window((*(volatile u32 *)((u32)((u32)&s2s_2balch_060613A0))) + 1,0x57,0x14,0x81);
  do {
    iVar4 = (*(gh_code *)0x28c018)(6,iVar4,0);
    x003_windows_close_all();
    if (iVar4 == -1) goto LAB_0605eeac;
    (*(gh_code *)0x28c024)(0);
    a0 = (gh_uint)((short *)((u8 *)pipe_frame + 0x0))[iVar4];
    iVar2 = x002_get_unit_record(a0);
    pbVar3 = (gh_byte *)(iVar2 + 0x78);
    if (CLS_GT31(CLS_P78(pbVar3))) {
      x003_msg_arg_set(a0,(gh_uint)(CLS_GT31(CLS_P78(pbVar3))));
      iVar2 = (*(volatile u32 *)((u32)((u32)&s2s_2balch_060613A0))) + 2;
    }
    else if (*(gh_byte *)(iVar2 + 0x13) < 10) {
      x003_msg_arg_set(a0,1);
      iVar2 = (*(volatile u32 *)((u32)((u32)&s2s_2balch_060613A0))) + 3;
    }
    else {
      bVar1 = *(short *)(iVar2 + 0x82) == 0;
      if (!bVar1) break;
      x003_msg_arg_set(a0,(gh_uint)bVar1);
      iVar2 = (*(volatile u32 *)((u32)((u32)&s2s_2balch_060613A0))) + 4;
    }
    x003_msg_window(iVar2,0x57,0x14,0x81);
    ((s32 (*)())0x06054590)();
  } while( 1 );
  ((s32 (*)())0x06054584)();
  (*(gh_code *)0x28c03c)(iVar4,CLS_PROMO1(CLS_P78(pbVar3)));
  x003_msg_arg_set(a0,1);
  x003_msg_arg_set(CLS_PROMO1(CLS_P78(pbVar3)),3);
  iVar2 = (*(gh_code *)0x28c030)((*(volatile u32 *)((u32)((u32)&s2s_2balch_060613A0))) + 5,0x69);
  if (iVar2 == 0) {
    (*(gh_code *)0x28c024)(1);
    x003_msg_arg_set(a0,1);
    x003_msg_arg_set(CLS_P78(pbVar3),3);
    x003_msg_arg_set(CLS_PROMO1(CLS_P78(pbVar3)),3);
    x003_msg_window((*(volatile u32 *)((u32)((u32)&s2s_2balch_060613A0))) + 6,0x57,0x14,0x81);
    x003_msg_arg_set(a0,1);
    x003_msg_arg_set(CLS_PROMO1(CLS_P78(pbVar3)),3);
    s1st_sound_cmd(0x106);
    x033_set_class(a0,CLS_PROMO1(CLS_P78(pbVar3)));
    if (a0 == *(gh_byte *)((*(volatile u32 *)0x0602A054) + 0x100)) {
      ((s32 (*)())((u32)&s2s_2balch_0605F0A8))();
    }
    s1st_jingle_wait();
    x003_windows_close_all();
    x003_msg_window((*(volatile u32 *)((u32)((u32)&s2s_2balch_060613A0))) + 7,0x57,0x14,0x81);
  }
  (*(gh_code *)0x28c024)(0);
  ((s32 (*)())0x06054590)();
  goto LAB_0605ed02;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTL206 ---- */
extern __attribute__((optimize("no-tree-switch-conversion", "no-jump-tables"))) void s2_btl206_0605F234(void);
/* X1BTL206 0x0605F234: LIB, 2 files */
LIBSYM(X1BTL206, 0x06063838) extern u8 s2s_btl206_06063838[];
LIBSYM(X1BTL206, 0x060650B0) extern u8 s2s_btl206_060650B0[];
LIBSYM(X1BTL206, 0x0606597C) extern u8 s2s_btl206_0606597C[];
LIBSYM(X1BTL206, 0x06065980) extern u8 s2s_btl206_06065980[];
LIBSYM(X1BTL206, 0x06065984) extern u8 s2s_btl206_06065984[];
/* pairs of words: a variable of its own (in X1HNSN00 not 0x40 past s2s_btl206_060659C0) */
LIBSYM(X1BTL206, 0x06065A00) extern u8 s2s_btl206_06065A00[];
LIB(X1BTL206, 0x0605F234) __attribute__((optimize("no-tree-switch-conversion", "no-jump-tables"))) void s2_btl206_0605F234(void)
{
  u32 pipe_frame[24];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  gh_uint uVar2;
  int iVar3;
  gh_word wVar4;
  char *pcVar5;
  int *piVar6;
  int iVar7;
  int iVar8;
  
  if ((*(volatile s8 *)((u32)((u32)&s2s_btl206_06065984))) != -1) {
    (*(int *)((u8 *)pipe_frame + 0x2C)) = 0;
    piVar6 = (int *)((u32)((u32)&s2s_btl206_060650B0));
    do {
      if ((*(char *)(piVar6 + 6) == -1) && (iVar7 = s1st_rand_n(100), iVar7 < (*(volatile s8 *)((u32)((u32)&s2s_btl206_0606597C))) + 1)) {
        *piVar6 = (*(volatile u32 *)((u32)((u32)&s2s_btl206_06065980))) << 0x10;
        piVar6[1] = (*(volatile s32 *)((u32)((u32)&s2s_btl206_060659C0 + 0x34))) * -0x10000;
        piVar6[2] = (*(volatile u32 *)((u32)((u32)&s2s_btl206_060659C0 + 0x30))) << 0x10;
        uVar2 = s1st_rand16();
        piVar6[3] = (10 - (uVar2 + ((int)uVar2 / 0x14 + ((int)uVar2 >> 0x1f) +
                                   (gh_uint)((uVar2 & 0x80000000) != 0)) * -0x14)) * 0x10000;
        uVar2 = s1st_rand16();
        piVar6[4] = (uVar2 + ((int)uVar2 / 5 + ((int)uVar2 >> 0x1f) +
                             (gh_uint)((uVar2 & 0x80000000) != 0)) * -5 + 10) * -0x10000;
        uVar2 = s1st_rand16();
        piVar6[5] = (10 - (uVar2 + ((int)uVar2 / 0x14 + ((int)uVar2 >> 0x1f) +
                                   (gh_uint)((uVar2 & 0x80000000) != 0)) * -0x14)) * 0x10000;
        uVar2 = s1st_rand16();
        *(char *)(piVar6 + 6) =
             (char)uVar2 +
             ((char)((int)uVar2 / 0x3c) + (char)((int)uVar2 >> 0x1f) + ((uVar2 & 0x80000000) != 0))
             * -0x3c + '\x1e';
        uVar2 = s1st_rand16();
        switch(uVar2 + ((int)uVar2 / 5 + ((int)uVar2 >> 0x1f) + (gh_uint)((uVar2 & 0x80000000) != 0)) *
                       -5) {
        case 0:
          wVar4 = 0x8000;
          break;
        case 1:
          wVar4 = 0x8003;
          break;
        case 2:
          wVar4 = 0x8060;
          break;
        case 3:
          wVar4 = 0x8ca5;
          break;
        case 4:
          wVar4 = 0x80aa;
          break;
        default:
          goto switchD_0605f35e_default;
        }
        *(gh_word *)((int)piVar6 + 0x1a) = wVar4;
switchD_0605f35e_default:
        if ('\0' < (*(volatile s8 *)((u32)((u32)&s2s_btl206_0606597C)))) {
          (*(volatile s8 *)((u32)((u32)&s2s_btl206_0606597C))) = (*(volatile s8 *)((u32)((u32)&s2s_btl206_0606597C))) + -1;
        }
        if ((*(volatile s8 *)((u32)((u32)&s2s_btl206_0606597C))) < '\0') {
          (*(volatile s8 *)((u32)((u32)&s2s_btl206_0606597C))) = '\0';
        }
      }
      piVar6 = piVar6 + 7;
      (*(int *)((u8 *)pipe_frame + 0x2C)) = (*(int *)((u8 *)pipe_frame + 0x2C)) + 1;
    } while ((*(int *)((u8 *)pipe_frame + 0x2C)) < 0x50);
  }
  (*(int *)((u8 *)pipe_frame + 0x2C)) = 0;
  (*(int *)((u8 *)pipe_frame + 0x30)) = 0;
  do {
    if (-1 < (char)(&(*(volatile s8 *)((u32)((u32)&s2s_btl206_060650B0 + 0x18))))[(*(int *)((u8 *)pipe_frame + 0x30))]) {
      *(int *)((*(int *)((u8 *)pipe_frame + 0x30)) + ((u32)((u32)&s2s_btl206_060650B0))) =
           *(int *)((*(int *)((u8 *)pipe_frame + 0x30)) + ((u32)((u32)&s2s_btl206_060650B0))) + *(int *)((*(int *)((u8 *)pipe_frame + 0x30)) + ((u32)((u32)&s2s_btl206_060650B0 + 0xC)));
      *(int *)((*(int *)((u8 *)pipe_frame + 0x30)) + ((u32)((u32)&s2s_btl206_060650B0 + 0x4))) =
           *(int *)((*(int *)((u8 *)pipe_frame + 0x30)) + ((u32)((u32)&s2s_btl206_060650B0 + 0x4))) + *(int *)((*(int *)((u8 *)pipe_frame + 0x30)) + ((u32)((u32)&s2s_btl206_060650B0 + 0x10)));
      *(int *)((*(int *)((u8 *)pipe_frame + 0x30)) + ((u32)((u32)&s2s_btl206_060650B0 + 0x8))) =
           *(int *)((*(int *)((u8 *)pipe_frame + 0x30)) + ((u32)((u32)&s2s_btl206_060650B0 + 0x8))) + *(int *)((*(int *)((u8 *)pipe_frame + 0x30)) + ((u32)((u32)&s2s_btl206_060650B0 + 0x14)));
      *(gh_dword *)((*(int *)((u8 *)pipe_frame + 0x30)) + ((u32)((u32)&s2s_btl206_060650B0 + 0x10))) = *(int *)((*(int *)((u8 *)pipe_frame + 0x30)) + ((u32)((u32)&s2s_btl206_060650B0 + 0x10))) + 0x10000;
      ((s32 (*)())0x06015676)();
      iVar8 = 0;
      s1st_slLookAt(0x6023ae0,0x6023ad0,(int)(*(volatile s16 *)0x06023A1C));
      iVar7 = 0;
      (*(gh_undefined1 * *)((u8 *)pipe_frame + 0x34)) = ((gh_undefined1 *)((u8 *)pipe_frame + 0x0));
      do {
        iVar8 = iVar8 + 1;
        ((s32 (*)())0x06015676)();
        iVar1 = (*(int *)((u8 *)pipe_frame + 0x30));
        s1st_slTranslate(*(int *)((*(int *)((u8 *)pipe_frame + 0x30)) + ((u32)((u32)&s2s_btl206_060650B0))),*(int *)((*(int *)((u8 *)pipe_frame + 0x30)) + ((u32)((u32)&s2s_btl206_060650B0 + 0x4))),
                         *(int *)((*(int *)((u8 *)pipe_frame + 0x30)) + ((u32)((u32)&s2s_btl206_060650B0 + 0x8))));
        iVar3 = s1st_rand16();
        ((s32 (*)())0x06009A64)((s16)((int)(short)iVar3));
        iVar3 = s1st_rand16();
        ((s32 (*)())0x06009ADC)((s16)((int)(short)iVar3));
        s1st_slCalcPoint(*(int *)(iVar7 + ((u32)((u32)&s2s_btl206_06065A00))),0,*(int *)(((u8 *)((u32)((u32)&s2s_btl206_06065A00 + 0x4))) + iVar7),
                         (int)((gh_undefined1 *)((u8 *)pipe_frame + 0x20)));
        iVar7 = iVar7 + 8;
        ((s32 (*)())0x06015650)();
        iVar3 = ((s32 (*)())FN1ST(0x0600C9F4))((int)((gh_undefined1 *)((u8 *)pipe_frame + 0x20)),(int)(*(gh_undefined1 * *)((u8 *)pipe_frame + 0x34)));
        (*(gh_undefined1 * *)((u8 *)pipe_frame + 0x34)) = (*(gh_undefined1 * *)((u8 *)pipe_frame + 0x34)) + 8;
      } while (iVar8 < 4);
      ((s32 (*)())0x06015650)();
      (*(volatile u16 *)((u32)((u32)&s2s_btl206_06063838 + 0xC))) = (gh_undefined2)(*(u32 *)((u8 *)((gh_undefined1 *)((u8 *)pipe_frame + 0x0)) + 0));
      (*(volatile u16 *)((u32)((u32)&s2s_btl206_06063838 + 0xE))) = (gh_undefined2)(*(u32 *)((u8 *)((gh_undefined1 *)((u8 *)pipe_frame + 0x0)) + 4));
      (*(volatile u16 *)((u32)((u32)&s2s_btl206_06063838 + 0x10))) = (gh_undefined2)(*(u32 *)((u8 *)((gh_undefined1 *)((u8 *)pipe_frame + 0x0)) + 8));
      (*(volatile u16 *)((u32)((u32)&s2s_btl206_06063838 + 0x12))) = (gh_undefined2)(*(u32 *)((u8 *)((gh_undefined1 *)((u8 *)pipe_frame + 0x0)) + 12));
      (*(volatile u16 *)((u32)((u32)&s2s_btl206_06063838 + 0x14))) = (gh_undefined2)(*(u32 *)((u8 *)((gh_undefined1 *)((u8 *)pipe_frame + 0x0)) + 16));
      (*(volatile u16 *)((u32)((u32)&s2s_btl206_06063838 + 0x16))) = (gh_undefined2)(*(u32 *)((u8 *)((gh_undefined1 *)((u8 *)pipe_frame + 0x0)) + 20));
      (*(volatile u16 *)((u32)((u32)&s2s_btl206_06063838 + 0x18))) = (gh_undefined2)(*(u32 *)((u8 *)((gh_undefined1 *)((u8 *)pipe_frame + 0x0)) + 24));
      (*(volatile u16 *)((u32)((u32)&s2s_btl206_06063838 + 0x1A))) = (gh_undefined2)(*(u32 *)((u8 *)((gh_undefined1 *)((u8 *)pipe_frame + 0x0)) + 28));
      (*(volatile u16 *)((u32)((u32)&s2s_btl206_06063838 + 0x6))) = *(gh_undefined2 *)(iVar1 + ((u32)((u32)&s2s_btl206_060650B0 + 0x1A)));
      ((s32 (*)())FN1ST(0x06005544))(((u32)((u32)&s2s_btl206_06063838)),iVar3 + 0x800000);
      if ((*(volatile s8 *)((u32)((u32)&s2s_btl206_06065984))) == -1) {
        (*(volatile s8 *)((u32)((u32)&s2s_btl206_06065984))) = -2;
      }
      if ((*(volatile s32 *)((u32)((u32)&s2s_btl206_060659C0 + 0x34))) * -0x10000 < *(int *)(iVar1 + ((u32)((u32)&s2s_btl206_060650B0 + 0x4)))) {
        (&(*(volatile s8 *)((u32)((u32)&s2s_btl206_060650B0 + 0x18))))[iVar1] = 0xff;
      }
      pcVar5 = &(*(volatile s8 *)((u32)((u32)&s2s_btl206_060650B0 + 0x18))) + iVar1;
      if (-1 < *pcVar5) {
        *pcVar5 = *pcVar5 + -1;
      }
      if (((*(volatile s8 *)((u32)((u32)&s2s_btl206_06065984))) == -2) && (*pcVar5 == -1)) {
        (*(volatile s8 *)((u32)((u32)&s2s_btl206_06065984))) = -1;
      }
    }
    (*(int *)((u8 *)pipe_frame + 0x30)) = (*(int *)((u8 *)pipe_frame + 0x30)) + 0x1c;
    (*(int *)((u8 *)pipe_frame + 0x2C)) = (*(int *)((u8 *)pipe_frame + 0x2C)) + 1;
  } while ((*(int *)((u8 *)pipe_frame + 0x2C)) < 0x50);
  if ((*(volatile s8 *)((u32)((u32)&s2s_btl206_06065984))) == -1) {
    s1st_task_remove(((u32)(&s2_btl206_0605F234)));
  }
  if ((*(volatile s8 *)((u32)((u32)&s2s_btl206_06065984))) == -2) {
    (*(volatile s8 *)((u32)((u32)&s2s_btl206_06065984))) = -1;
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTL219 ---- */
extern void s2_btl219_060617D0(void);
extern gh_undefined4 s2_btl219_06061B08(void);
/* X1BTL219 0x060617D0: LIB, 3 files */
LIBSYM(X1BTL219, 0x060617B8) extern u8 s2s_btl219_060617B8[];
LIBSYM(X1BTL219, 0x06062F50) extern u8 s2s_btl219_06062F50[];
LIBSYM(X1BTL219, 0x06062FD0) extern u8 s2s_btl219_06062FD0[];
LIBSYM(X1BTL219, 0x0606311C) extern u8 s2s_btl219_0606311C[];
LIBSYM(X1BTL219, 0x060642C8) extern u8 s2s_btl219_060642C8[];
LIBSYM(X1BTL219, 0x06064D8C) extern u8 s2s_btl219_06064D8C[];
LIBSYM(X1BTL219, 0x060670B0) extern u8 s2s_btl219_060670B0[];
LIBSYM(X1BTL219, 0x060672C0) extern u8 s2s_btl219_060672C0[];
LIB(X1BTL219, 0x060617D0) void s2_btl219_060617D0(void)
{
  int iVar1;
  
  (*(char *volatile *)((u32)((u32)&s2s_btl219_060672C4))) = (char *)*(*(u32 *volatile *)0x00290000);
  if ((((int)*(*(char *volatile *)((u32)((u32)&s2s_btl219_060672C4))) & 2U) == 0) || (((int)*(*(char *volatile *)((u32)((u32)&s2s_btl219_060672C4))) & 0x80U) != 0)) {
    (*(volatile u32 *)((u32)((u32)&s2s_btl219_060672C0))) = 0x29210c;
    (*(volatile u16 *)((u32)((u32)&s2s_btl219_060670B0))) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)((u32)((u32)&s2s_btl219_060672C0))) = 0x60a000c;
    (*(volatile u16 *)((u32)((u32)&s2s_btl219_060670B0))) = (*(volatile s16 *)0x060A0008);
  }
  ((s32 (*)())((u32)&s2s_btl219_06062F50))();
  ((s32 (*)())((u32)&s2s_btl219_06062FD0))(((u32)((u32)&s2s_btl219_06064D8C)));
  ((s32 (*)())0x06043D24)(((u32)((u32)&s2s_btl219_06064EC0 + 0x4)));
  iVar1 = x005_obj_alloc();
  (*(volatile u32 *)((u32)((u32)&s2s_btl219_060676D0 + 0x30))) = iVar1;
  if (iVar1 == 0) {
    s1st_debug_print(((u32)((u32)&s2s_btl219_060617B8)),0x18,0x18);
  }
  else {
    *(gh_undefined4 *)(iVar1 + 0x58) = 0;
    *(gh_undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = (*(volatile u32 *)((u32)((u32)&s2s_btl219_060676D0 + 0x30)));
    *(gh_dword *)((*(volatile u32 *)((u32)((u32)&s2s_btl219_060676D0 + 0x30))) + 0xc) = 0xd00000;
    *(gh_dword *)(iVar1 + 0x10) = 0x400000;
    *(gh_dword *)(iVar1 + 0x14) = 0x6ce0000;
    *(gh_dword *)(iVar1 + 0x3c) = 0x80000000;
    *(gh_dword *)(iVar1 + 0x40) = 0x80000000;
    *(gh_dword *)(iVar1 + 0x3c) = 0x80000000;
    *(gh_undefined4 *)(iVar1 + 0x28) = 0;
    *(gh_undefined4 *)(iVar1 + 0x2c) = 0;
    *(gh_undefined4 *)(iVar1 + 0x30) = 0;
    *(gh_dword *)(iVar1 + 0x1c) = 0x10000;
    *(gh_dword *)(iVar1 + 0x20) = 0x10000;
    *(gh_dword *)(iVar1 + 0x24) = 0x10000;
    x005_obj_set_script(iVar1,((u32)((u32)&s2s_btl219_060642C8)));
  }
  iVar1 = x005_obj_alloc();
  (*(volatile u32 *)((u32)((u32)&s2s_btl219_06067660 + 0x64))) = iVar1;
  if (iVar1 == 0) {
    s1st_debug_print(((u32)((u32)&s2s_btl219_060617B8)),0x18,0x18);
  }
  else {
    *(gh_undefined4 *)(iVar1 + 0x58) = 0;
    *(gh_undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = (*(volatile u32 *)((u32)((u32)&s2s_btl219_06067660 + 0x64)));
    *(gh_dword *)((*(volatile u32 *)((u32)((u32)&s2s_btl219_06067660 + 0x64))) + 0xc) = 0x3900000;
    *(gh_dword *)(iVar1 + 0x10) = 0x400000;
    *(gh_dword *)(iVar1 + 0x14) = 0x3a80000;
    *(gh_dword *)(iVar1 + 0x3c) = 0x80000000;
    *(gh_dword *)(iVar1 + 0x40) = 0x80000000;
    *(gh_dword *)(iVar1 + 0x3c) = 0x80000000;
    *(gh_undefined4 *)(iVar1 + 0x28) = 0;
    *(gh_undefined4 *)(iVar1 + 0x2c) = 0;
    *(gh_undefined4 *)(iVar1 + 0x30) = 0;
    *(gh_dword *)(iVar1 + 0x1c) = 0x10000;
    *(gh_dword *)(iVar1 + 0x20) = 0x10000;
    *(gh_dword *)(iVar1 + 0x24) = 0x10000;
    x005_obj_set_script(iVar1,((u32)((u32)&s2s_btl219_060642C8)));
  }
  iVar1 = x005_obj_alloc();
  (*(volatile u32 *)((u32)((u32)&s2s_btl219_060676D0 + 0x34))) = iVar1;
  if (iVar1 == 0) {
    s1st_debug_print(((u32)((u32)&s2s_btl219_060617B8)),0x18,0x18);
  }
  else {
    *(gh_undefined4 *)(iVar1 + 0x58) = 0;
    *(gh_undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = (*(volatile u32 *)((u32)((u32)&s2s_btl219_060676D0 + 0x34)));
    *(gh_undefined4 *)((*(volatile u32 *)((u32)((u32)&s2s_btl219_060676D0 + 0x34))) + 0xc) = 0;
    *(gh_undefined4 *)(iVar1 + 0x10) = 0;
    *(gh_undefined4 *)(iVar1 + 0x14) = 0;
    *(gh_dword *)(iVar1 + 0x3c) = 0x80000000;
    *(gh_dword *)(iVar1 + 0x40) = 0x80000000;
    *(gh_dword *)(iVar1 + 0x3c) = 0x80000000;
    *(gh_undefined4 *)(iVar1 + 0x28) = 0;
    *(gh_undefined4 *)(iVar1 + 0x2c) = 0;
    *(gh_undefined4 *)(iVar1 + 0x30) = 0;
    *(gh_dword *)(iVar1 + 0x1c) = 0x10000;
    *(gh_dword *)(iVar1 + 0x20) = 0x10000;
    *(gh_dword *)(iVar1 + 0x24) = 0x10000;
    x005_obj_set_script(iVar1,((u32)((u32)&s2s_btl219_060642C8)));
  }
  iVar1 = x005_obj_alloc();
  (*(volatile u32 *)((u32)((u32)&s2s_btl219_06067660 + 0x60))) = iVar1;
  if (iVar1 == 0) {
    s1st_debug_print(((u32)((u32)&s2s_btl219_060617B8)),0x18,0x18);
  }
  else {
    *(gh_undefined4 *)(iVar1 + 0x58) = 0;
    *(gh_undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = (*(volatile u32 *)((u32)((u32)&s2s_btl219_06067660 + 0x60)));
    *(gh_undefined4 *)((*(volatile u32 *)((u32)((u32)&s2s_btl219_06067660 + 0x60))) + 0xc) = 0;
    *(gh_undefined4 *)(iVar1 + 0x10) = 0;
    *(gh_undefined4 *)(iVar1 + 0x14) = 0;
    *(gh_dword *)(iVar1 + 0x3c) = 0x80000000;
    *(gh_dword *)(iVar1 + 0x40) = 0x80000000;
    *(gh_dword *)(iVar1 + 0x3c) = 0x80000000;
    *(gh_undefined4 *)(iVar1 + 0x28) = 0;
    *(gh_undefined4 *)(iVar1 + 0x2c) = 0;
    *(gh_undefined4 *)(iVar1 + 0x30) = 0;
    *(gh_dword *)(iVar1 + 0x1c) = 0x10000;
    *(gh_dword *)(iVar1 + 0x20) = 0x10000;
    *(gh_dword *)(iVar1 + 0x24) = 0x10000;
    x005_obj_set_script(iVar1,((u32)((u32)&s2s_btl219_060642C8)));
  }
  (*(volatile u16 *)((u32)((u32)&s2s_btl219_06067708))) = 0x1a4;
  ((s32 (*)())0x06043E08)(1,-0x88,-1000,0x569,3000);
  ((s32 (*)())((u32)&s2s_btl219_0606311C))(1,0xffffff78,0xfffffc18,0x569,3000);
  ((s32 (*)())FN1ST(0x0600DEC0))(1);
  ((s32 (*)())0x06043D48)(4);
  return;
}

/* X1BTL219 0x06061B08: LIB, 6 files */
LIBSYM(X1BTL219, 0x06061B8C) extern u8 s2s_btl219_06061B8C[];
LIBSYM(X1BTL219, 0x06061CB8) extern u8 s2s_btl219_06061CB8[];
LIBSYM(X1BTL219, 0x0606305C) extern u8 s2s_btl219_0606305C[];
LIBSYM(X1BTL219, 0x0606311C) extern u8 s2s_btl219_0606311C[];
LIBSYM(X1BTL219, 0x060641BC) extern u8 s2s_btl219_060641BC[];
LIB(X1BTL219, 0x06061B08) gh_undefined4 s2_btl219_06061B08(void)
{
  s2_btl219_060617D0();
  s1st_task_add(((u32)((u32)&s2s_btl219_0606305C)),0x100);
  ((s32 (*)())0x06043E08)(1,0,0,0x660,0x7c0);
  ((s32 (*)())((u32)&s2s_btl219_0606311C))(1,0,0,0x660,0x7c0);
  s1st_task_add(((u32)((u32)&s2s_btl219_06061B8C)),0x100);
  s1st_task_add(((u32)((u32)&s2s_btl219_06061CB8)),10);
  ((s32 (*)())((u32)&s2s_btl219_060641BC))();
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTL212 ---- */
extern void s2_btl212_0605EB34(int param_1);
extern void s2_btl212_0605ECEC(int param_1);
/* X1BTL212 0x0605EB34: LIB, 2 files */
LIB(X1BTL212, 0x0605EB34) void s2_btl212_0605EB34(int param_1)
{
  int iVar1;
  
  iVar1 = ((s32 (*)())FN1ST(0x060057E0))((int)(*(volatile s16 *)((u32)((u32)&s2s_btl212_06063FE2))));
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0x3f;
  }
  iVar1 = (s32)(iVar1) >> 6;
  *(gh_dword *)(param_1 + 0x1c) = iVar1 + 0x10000;
  iVar1 = ((s32 (*)())FN1ST(0x06005804))((int)(*(volatile s16 *)((u32)((u32)&s2s_btl212_06063FE2))));
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0x3f;
  }
  iVar1 = (s32)(iVar1) >> 6;
  *(gh_dword *)(param_1 + 0x24) = iVar1 + 0x10000;
  return;
}

/* X1BTL212 0x0605ECEC: LIB, 2 files */
LIB(X1BTL212, 0x0605ECEC) void s2_btl212_0605ECEC(int param_1)
{
  int iVar1;
  
  iVar1 = ((s32 (*)())FN1ST(0x060057E0))((int)(*(volatile s16 *)((u32)((u32)&s2s_btl212_06063FE4))));
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0x3f;
  }
  iVar1 = (s32)(iVar1) >> 6;
  *(gh_dword *)(param_1 + 0x1c) = iVar1 + 0x20000;
  iVar1 = ((s32 (*)())FN1ST(0x06005804))((int)(*(volatile s16 *)((u32)((u32)&s2s_btl212_06063FE4))));
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0x3f;
  }
  iVar1 = (s32)(iVar1) >> 6;
  *(gh_dword *)(param_1 + 0x24) = iVar1 + 0x20000;
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTL211 ---- */
extern void s2_btl211_0605EBDC(int param_1);
/* X1BTL211 0x0605EBDC: LIB, 3 files */
LIB(X1BTL211, 0x0605EBDC) void s2_btl211_0605EBDC(int param_1)
{
  int iVar1;
  
  iVar1 = ((s32 (*)())FN1ST(0x060057E0))((int)(*(volatile s16 *)((u32)((u32)&s2s_btl211_06060D5C + 0x2))));
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0x3f;
  }
  iVar1 = (s32)(iVar1) >> 6;
  *(gh_dword *)(param_1 + 0x1c) = iVar1 + 0x10000;
  iVar1 = ((s32 (*)())FN1ST(0x06005804))((int)(*(volatile s16 *)((u32)((u32)&s2s_btl211_06060D5C + 0x2))));
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0x3f;
  }
  iVar1 = (s32)(iVar1) >> 6;
  *(gh_dword *)(param_1 + 0x24) = iVar1 + 0x10000;
  (*(volatile s16 *)((u32)((u32)&s2s_btl211_06060D5C + 0x2))) = (*(volatile s16 *)((u32)((u32)&s2s_btl211_06060D5C + 0x2))) + 0x5b0;
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTL215 ---- */
extern void s2_btl215_06060218(int param_1);
extern void s2_btl215_060633A8(int param_1,int param_2);
/* X1BTL215 0x06060218: LIB, 2 files */
LIBSYM(X1BTL215, 0x06066930) extern u8 s2s_btl215_06066930[];
LIB(X1BTL215, 0x06060218) void s2_btl215_06060218(int param_1)
{
  int iVar1;



  
  iVar1 = ((s32 (*)())FN1ST(0x060057E0))((int)(*(volatile s16 *)((u32)((u32)&s2s_btl215_06066930))));
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0xff;
  }
  iVar1 = (s32)(iVar1) >> 8;
  *(int *)(param_1 + 0x1c) = (*(volatile s32 *)((u32)((u32)&s2s_btl215_06066C14))) + iVar1;
  iVar1 = ((s32 (*)())FN1ST(0x060057E0))((int)(*(volatile s16 *)((u32)((u32)&s2s_btl215_06066930))));
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0xff;
  }
  iVar1 = (s32)(iVar1) >> 8;
  *(int *)(param_1 + 0x20) = (*(volatile s32 *)((u32)((u32)&s2s_btl215_06066C44))) - iVar1;
  iVar1 = ((s32 (*)())FN1ST(0x06005804))((int)(*(volatile s16 *)((u32)((u32)&s2s_btl215_06066930))));
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0xff;
  }
  iVar1 = (s32)(iVar1) >> 8;
  *(int *)(param_1 + 0x24) = (*(volatile s32 *)((u32)((u32)&s2s_btl215_06066C40))) + iVar1;
  (*(volatile s16 *)((u32)((u32)&s2s_btl215_06066930))) = (*(volatile s16 *)((u32)((u32)&s2s_btl215_06066930))) + 0x2d8;
  return;
}

/* X1BTL215 0x060633A8: LIB, 13 files */
LIBSYM(X1BTL215, 0x0606325C) extern u8 s2s_btl215_0606325C[];
LIBSYM(X1BTL215, 0x06063324) extern u8 s2s_btl215_06063324[];
LIBSYM(X1BTL215, 0x0606334C) extern u8 s2s_btl215_0606334C[];
LIBSYM(X1BTL215, 0x06063374) extern u8 s2s_btl215_06063374[];
LIBSYM(X1BTL215, 0x0606338C) extern u8 s2s_btl215_0606338C[];
LIBSYM(X1BTL215, 0x06063620) extern u8 s2s_btl215_06063620[];
LIBSYM(X1BTL215, 0x060669A8) extern u8 s2s_btl215_060669A8[];
LIBSYM(X1BTL215, 0x060669C8) extern u8 s2s_btl215_060669C8[];
LIB(X1BTL215, 0x060633A8) void s2_btl215_060633A8(int param_1,int param_2)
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
      s1st_debug_print(((u32)((u32)&s2s_btl215_06063374)),10,10);
    }
    else {
      bank_s2_file_load_part_wait(0x146,iVar2,0,0x1200);
    }
  }
  s1st_wait_frames(1);
  if (iVar1 == 0) {
    s1st_debug_print(((u32)((u32)&s2s_btl215_0606338C)),10,0xb);
  }
  else {
    bank_s2_file_load_part_wait(0x146,iVar1,param_1 * 0xd800, 0xd800);
  }
  s1st_fade_wait();
  if (param_2 != 0) {
    ((s32 (*)())((u32)&s2s_btl215_0606325C))(((u32)((u32)&s2s_btl215_060669C8)),0,0x40,0x30,0x30,iVar2,0);
    s1st_task_add(((u32)((u32)&s2s_btl215_0606334C)),0x100);
  }
  ((s32 (*)())((u32)&s2s_btl215_0606325C))(((u32)((u32)&s2s_btl215_060669A8)),0,0xfffffff0,0x120,0x60,iVar1,0);
  s1st_task_add(((u32)((u32)&s2s_btl215_06063324)),0x100);
  x002_flag_set(0x113);
  x002_flag_set(0x10f);
  ((s32 (*)())((u32)&s2s_btl215_06063620))();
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
  s1st_task_remove(((u32)((u32)&s2s_btl215_06063324)));
  s1st_task_remove(((u32)((u32)&s2s_btl215_0606334C)));
  ((s32 (*)())FN1ST(0x060139F8))(a0);
  ((s32 (*)())FN1ST(0x060139F8))(a0_00);
  x002_flag_clear(0x113);
  x002_flag_clear(0x10f);
  ((s32 (*)())0x06043E68)();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: X1BTL201 ---- */
extern void s2_btl201_0605E1EC(gh_uint param_1);
extern void s2_btl201_0605E444(void);
/* X1BTL201 0x0605E1EC: LIB, 3 files */
LIB(X1BTL201, 0x0605E1EC) void s2_btl201_0605E1EC(gh_uint param_1)
{
  int unaff_gbr = (int)(__builtin_thread_pointer());
  
  *(gh_uint *)(unaff_gbr + 0x168) = param_1 >> 1 | 0x80000000;
  return;
}

/* X1BTL201 0x0605E444: LIB, 2 files */
LIBSYM(X1BTL201, 0x0605E1F8) extern u8 s2s_btl201_0605E1F8[];
LIBSYM(X1BTL201, 0x0605EF94) extern u8 s2s_btl201_0605EF94[];
LIBSYM(X1BTL201, 0x0605F014) extern u8 s2s_btl201_0605F014[];
LIBSYM(X1BTL201, 0x0605F55C) extern u8 s2s_btl201_0605F55C[];
LIBSYM(X1BTL201, 0x0605FA5C) extern u8 s2s_btl201_0605FA5C[];
LIBSYM(X1BTL201, 0x06060DA4) extern u8 s2s_btl201_06060DA4[];
LIBSYM(X1BTL201, 0x06060DC4) extern u8 s2s_btl201_06060DC4[];
LIBSYM(X1BTL201, 0x060626B0) extern u8 s2s_btl201_060626B0[];
LIBSYM(X1BTL201, 0x060626B4) extern u8 s2s_btl201_060626B4[];
LIB(X1BTL201, 0x0605E444) void s2_btl201_0605E444(void)
{
  gh_word wVar1;
  int iVar2;
  gh_word *pwVar3;
  
  (*(gh_byte *volatile *)((u32)((u32)&s2s_btl201_060626B4))) = (gh_byte *)*(*(u32 *volatile *)0x00290000);
  if ((*(*(gh_byte *volatile *)((u32)((u32)&s2s_btl201_060626B4))) & 2) == 0) {
    (*(volatile u32 *)((u32)((u32)&s2s_btl201_060626B0))) = 0x29210c;
    (*(volatile u16 *)((u32)((u32)&s2s_btl201_060623CC + 0xD4))) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)((u32)((u32)&s2s_btl201_060626B0))) = 0x60a000c;
    (*(volatile u16 *)((u32)((u32)&s2s_btl201_060623CC + 0xD4))) = (*(volatile s16 *)0x060A0008);
  }
  ((s32 (*)())((u32)&s2s_btl201_0605EF94))();
  ((s32 (*)())((u32)&s2s_btl201_0605F014))(((u32)((u32)&s2s_btl201_06060DA4)));
  ((s32 (*)())((u32)&s2s_btl201_0605FA5C))();
  ((s32 (*)())((u32)&s2s_btl201_0605F55C))(0xc4,0xc0000);
  ((s32 (*)())0x06043D24)(((u32)((u32)&s2s_btl201_06060DC4)));
  pwVar3 = (gh_word *)0x25e59c00;
  s2_btl201_0605E1EC(0x25e59c00);
  ((s32 (*)())((u32)&s2s_btl201_0605E1F8))(0x10);
  s1st_set_sys_byte(5,0xf);
  iVar2 = 0;
  wVar1 = 0x300;
  do {
    *pwVar3 = wVar1;
    pwVar3 = pwVar3 + 1;
    iVar2 = iVar2 + 1;
    wVar1 = wVar1 + 1;
  } while (0xff >= iVar2);
  ((s32 (*)())FN1ST(0x0600DEC0))(((s32)(0xff < iVar2)));
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: X1BTL230 ---- */
extern void s2_btl230_0605E360(int param_1,int param_2,int param_3,int param_4);
extern gh_undefined4 s2_btl230_0605E67C(gh_undefined4 param_1,gh_undefined4 param_2,int param_3,int param_4);
/* X1BTL230 0x0605E360: LIB, 7 files */
LIBSYM(X1BTL230, 0x06062030) extern u8 s2s_btl230_06062030[];
LIB(X1BTL230, 0x0605E360) void s2_btl230_0605E360(int param_1,int param_2,int param_3,int param_4)
{
  int iVar1;
  gh_dword dVar2;
  int iVar3;
  gh_dword a3;


  int a5;
  
  x002_cutscene_begin();
  iVar1 = x012_occ_build();
  *(gh_undefined1 *)(iVar1 + 0x5d) = 0;
  ((s32 (*)())0x0603CAB0)(0x40000,1);
  s1st_sound_cmd(0x21f);
  x012_ai_follow_order(0x30000,0x18000);
  dVar2 = 0xd00000;
  iVar3 = 1;
  x012_ai_return_home_ex(0xd00000,0xff800000,0xd00000,1);
  iVar1 = 0x50;
  x012_cell_taken(0x2d0000,0x50);
  x012_cost_fill(0x50);
  x012_occ_clear();
  a3 = 0x200000;
  dVar2 = 0x900000;
  a5 = 0x3c;
  iVar1 = 0x6666;
  ((s32 (*)())((u32)&s2s_btl230_06062030))(0x900000,0xff920000, 0x900000, 0x200000);
  ((s32 (*)())((u32)&s2s_btl230_06061030))(((u32)((u32)&s2s_btl230_060622AC)));
  s1st_sound_cmd(0x24b);
  (*(volatile u32 *)0x06023AF4) = 0x14;
  ((s32 (*)())FN1ST(0x06014284))((*(volatile u32 *)0x06023AF0),0x14);
  s1st_fade_wait();
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  iVar3 = 0;
  ((s32 (*)())0x0603CAB0)(0,0);
  s1st_sound_cmd(0x220);
  x012_cost_fill(0x14,iVar3,dVar2,a3,iVar1,a5);
  x002_cutscene_end();
  return;
}

/* X1BTL230 0x0605E67C: LIB, 8 files */
LIB(X1BTL230, 0x0605E67C) gh_undefined4 s2_btl230_0605E67C(gh_undefined4 param_1,gh_undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  
  iVar1 = s1st_rand_n(3);
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = iVar1 + 0x990;
  x012_e19(0x3c,0x80);
  x002_cutscene_end();
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: X1BTL47 ---- */
extern void s2_btl47_0605E078(gh_undefined4 param_1,gh_undefined4 param_2,int param_3,int param_4);
extern void s2_btl47_0605E11C(gh_undefined4 param_1,gh_undefined4 param_2,int param_3,int param_4);
extern void s2_btl47_0605E18C(gh_undefined4 param_1,gh_undefined4 param_2,int param_3,int param_4);
/* X1BTL47 0x0605E078: LIB, 2 files */
LIB(X1BTL47, 0x0605E078) void s2_btl47_0605E078(gh_undefined4 param_1,gh_undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  int iVar2;


  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x985;
  x012_e19(0x815,0x80);
  iVar2 = 2;
  x012_e36(0x14,2);
  iVar1 = x012_unit_path_to(0x14);
  iVar1 = *(int *)(iVar1 + 0x14);
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0xffff;
  }
  iVar2 = x012_unit_path_to(0x14);
  iVar2 = *(int *)(iVar2 + 0xc);
  if (iVar2 < 0) {
    iVar2 = iVar2 + 0xffff;
  }
  x012_AI(0x14,(int)(short)((gh_uint)iVar2 >> 0x10) << 0x10,
          ((short)((gh_uint)iVar1 >> 0x10) + 0x20) * 0x10000);
  x012_unit_slot_flags(0x14);
  x012_e36(0x14,1);
  x002_cutscene_end();
  return;
}

/* X1BTL47 0x0605E11C: LIB, 2 files */
LIB(X1BTL47, 0x0605E11C) void s2_btl47_0605E11C(gh_undefined4 param_1,gh_undefined4 param_2,int param_3,int param_4)
{

  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x985;
  x012_e19(0x815,0x80);
  x012_e36(0x14,2);
  x012_AI(0x14,0x2d00000,0x4f00000);
  x012_unit_slot_flags(0x14);
  x012_e36(0x14,1);
  x002_cutscene_end();
  return;
}

/* X1BTL47 0x0605E18C: LIB, 2 files */
LIB(X1BTL47, 0x0605E18C) void s2_btl47_0605E18C(gh_undefined4 param_1,gh_undefined4 param_2,int param_3,int param_4)
{

  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x985;
  x012_e19(0x815,0x80);
  x012_e36(0x14,2);
  x012_AI(0x14,0x3920000,0x2530000);
  x012_unit_slot_flags(0x14);
  x012_e36(0x14,1);
  x002_cutscene_end();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: X1BTL219 ---- */
extern gh_undefined4 s2_btl219_060635F8(void);
/* X1BTL219 0x060635F8: LIB, 2 files */
LIBSYM(X1BTL219, 0x06063654) extern u8 s2s_btl219_06063654[];
LIBSYM(X1BTL219, 0x06063730) extern u8 s2s_btl219_06063730[];
LIB(X1BTL219, 0x060635F8) gh_undefined4 s2_btl219_060635F8(void)
{
  int iVar1;
  gh_undefined1 uVar2;
  
  ((s32 (*)())((u32)&s2s_btl219_06063654))();
  iVar1 = x002_get_unit_record(0x20);
  uVar2 = ((s32 (*)())((u32)&s2s_btl219_06063730))();
  *(gh_undefined1 *)(iVar1 + 0x47) = uVar2;
  return 1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: X1BTL218 ---- */
extern void s2_btl218_06060420(void);
/* X1BTL218 0x06060420: LIB, 2 files */
LIB(X1BTL218, 0x06060420) void s2_btl218_06060420(void)
{
  int iVar1;
  gh_uint uVar2;
  char cVar3;
  char cVar4;
  int iVar5;
  char cVar6;
  short sVar7;
  int iVar8;
  gh_ushort *puVar9;
  gh_ushort *puVar10;
  
  iVar1 = ((s32 (*)())FN1ST(0x060057E0))((int)(*(volatile s16 *)((u32)((u32)&s2s_btl218_060631E2 + 0x2))));
  iVar1 = (iVar1 + 0x10000U) * 3;
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0xffff;
  }
  cVar3 = '\f' - (char)((gh_uint)iVar1 >> 0x10);
  (*(volatile s16 *)((u32)((u32)&s2s_btl218_060631E2 + 0x2))) = (*(volatile s16 *)((u32)((u32)&s2s_btl218_060631E2 + 0x2))) + 0xb6;
  iVar1 = ((s32 (*)())FN1ST(0x060057E0))((int)(*(volatile s16 *)((u32)((u32)&s2s_btl218_060631E2 + 0x4))));
  iVar1 = (iVar1 + 0x10000U) * 3;
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0xffff;
  }
  iVar8 = (int)(char)('\f' - (char)((gh_uint)iVar1 >> 0x10));
  (*(volatile s16 *)((u32)((u32)&s2s_btl218_060631E2 + 0x4))) = (*(volatile s16 *)((u32)((u32)&s2s_btl218_060631E2 + 0x4))) + 0x7f;
  iVar1 = ((s32 (*)())FN1ST(0x060057E0))((int)(*(volatile s16 *)((u32)((u32)&s2s_btl218_060631E2 + 0x2))));
  cVar6 = (char)((iVar1 + 0x10000) / 0x8000);
  iVar1 = ((s32 (*)())FN1ST(0x060057E0))((int)(*(volatile s16 *)((u32)((u32)&s2s_btl218_06065728 + 0x2))));
  iVar5 = ((s32 (*)())FN1ST(0x06005804))((int)(*(volatile s16 *)((u32)((u32)&s2s_btl218_06065728 + 0x2))));
  iVar1 = (int)(iVar1 + iVar5 + (gh_uint)((iVar1 + iVar5 & 0x80000000U) != 0)) >> 1;
  iVar5 = iVar1 * 3;
  iVar1 = iVar1 * 6;
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0xffff;
  }
  cVar4 = (char)((gh_uint)iVar1 >> 0x10);
  iVar1 = (int)cVar4;
  if (iVar5 < 0) {
    iVar5 = iVar5 + 0xffff;
  }
  iVar5 = (int)(char)((gh_uint)iVar5 >> 0x10);
  (*(volatile u16 *)((u32)((u32)&s2s_btl218_06067910))) =
       (gh_ushort)((iVar8 + iVar1 & 0x1fU) << 10) | (gh_ushort)((iVar1 + 0xcU & 0x1f) << 5) |
       (short)cVar3 + (short)cVar4 & 0x1fU;
  (*(volatile u16 *)((u32)((u32)&s2s_btl218_06067910 + 0x2))) =
       (gh_ushort)((iVar8 - iVar1 & 0x1fU) << 10) | (gh_ushort)((0xcU - iVar1 & 0x1f) << 5) |
       (short)cVar3 - (short)cVar4 & 0x1fU;
  (*(volatile u16 *)((u32)((u32)&s2s_btl218_06067910 + 0x8))) =
       (gh_ushort)((iVar8 + iVar1 + 2 & 0x1fU) << 10) | (gh_ushort)((iVar1 + 0x10U & 0x1f) << 5) |
       (short)cVar3 + (short)(iVar1 + 2) & 0x1fU;
  (*(volatile u16 *)((u32)((u32)&s2s_btl218_06067910 + 0xA))) =
       (gh_ushort)((iVar8 - (iVar1 + -2) & 0x1fU) << 10) | (gh_ushort)((0x10U - iVar1 & 0x1f) << 5) |
       (short)cVar3 - (short)(iVar1 + -2) & 0x1fU;
  puVar10 = (gh_ushort *)&(*(volatile s16 *)((u32)((u32)&s2s_btl218_06067910 + 0x1A)));
  puVar9 = (gh_ushort *)&(*(volatile u16 *)((u32)((u32)&s2s_btl218_06067910 + 0x1C)));
  sVar7 = 0;
  (*(volatile s16 *)((u32)((u32)&s2s_btl218_06065728 + 0x2))) = (*(volatile s16 *)((u32)((u32)&s2s_btl218_06065728 + 0x2))) + 0x444;
  uVar2 = iVar5 + 9U & 0x1f;
  (*(volatile u16 *)((u32)((u32)&s2s_btl218_06067910 + 0x10))) = (gh_ushort)((iVar8 + iVar5 + 1 & 0x1fU) << 10) | (gh_ushort)(uVar2 << 5) | (gh_ushort)uVar2
  ;
  (*(volatile u16 *)((u32)((u32)&s2s_btl218_06067910 + 0x12))) = 0x318c;
  (*(volatile u16 *)((u32)((u32)&s2s_btl218_06067910 + 0x14))) = 0x318c;
  iVar1 = 0;
  (*(volatile u16 *)((u32)((u32)&s2s_btl218_06067910 + 0x4))) = (*(volatile u16 *)((u32)((u32)&s2s_btl218_06067910)));
  (*(volatile u16 *)((u32)((u32)&s2s_btl218_06067910 + 0x6))) = (*(volatile u16 *)((u32)((u32)&s2s_btl218_06067910 + 0x2)));
  (*(volatile u16 *)((u32)((u32)&s2s_btl218_06067910 + 0xC))) = (*(volatile u16 *)((u32)((u32)&s2s_btl218_06067910 + 0x8)));
  (*(volatile u16 *)((u32)((u32)&s2s_btl218_06067910 + 0xE))) = (*(volatile u16 *)((u32)((u32)&s2s_btl218_06067910 + 0xA)));
  (*(volatile u16 *)((u32)((u32)&s2s_btl218_06067910 + 0x16))) = (*(volatile u16 *)((u32)((u32)&s2s_btl218_06067910 + 0x10)));
  do {
    iVar5 = ((s32 (*)())FN1ST(0x060057E0))((int)(short)((*(volatile s16 *)((u32)((u32)&s2s_btl218_060631E2 + 0x6))) + sVar7));
    iVar8 = ((s32 (*)())FN1ST(0x06005804))((s16)((int)(short)((*(volatile s16 *)((u32)((u32)&s2s_btl218_060631E2 + 0x6))) + sVar7)));
    iVar5 = (int)(iVar5 + iVar8 + (gh_uint)((iVar5 + iVar8 & 0x80000000U) != 0)) >> 1;
    if (iVar1 < 2) {
      iVar5 = iVar5 * 3;
      if (iVar5 < 0) {
        iVar5 = iVar5 + 0xffff;
      }
      cVar3 = (char)((gh_uint)iVar5 >> 0x10) + -4;
    }
    else if (iVar1 < 4) {
      cVar3 = (char)(iVar5 / 0x4000);
      cVar3 = cVar3 + -2;
    }
    else {
      cVar3 = (char)(iVar5 / 0x4000);
    }
    *puVar10 = (gh_ushort)(((int)(char)('\f' - cVar6) + (int)cVar3 & 0x1fU) << 10) |
               (gh_ushort)(((int)cVar3 + 0x10U & 0x1f) << 5) | (short)cVar3 + 10U & 0x1f;
    *(gh_word *)(iVar1 * 8 + ((u32)((u32)&s2s_btl218_06067910 + 0x18))) = 0x314a;
    *(gh_word *)(iVar1 * 8 + ((u32)((u32)&s2s_btl218_06067910 + 0x1E))) = 0x314a;
    iVar1 = iVar1 + 1;
    *puVar9 = *puVar10;
    puVar9 = puVar9 + 4;
    sVar7 = sVar7 + 0x4000;
    puVar10 = puVar10 + 4;
  } while (iVar1 < 3);
  (*(volatile s16 *)((u32)((u32)&s2s_btl218_060631E2 + 0x6))) = (*(volatile s16 *)((u32)((u32)&s2s_btl218_060631E2 + 0x6))) + 0xb60;
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: X1SHOP_T ---- */
extern int s2_shop_t_060602DC(gh_undefined4 param_1,int param_2,gh_undefined4 param_3);
extern __attribute__((optimize("no-tree-switch-conversion", "no-jump-tables", "no-bit-tests"))) gh_undefined4 s2_shop_t_060605D8(gh_undefined4 param_1,gh_undefined4 param_2,gh_undefined4 param_3,gh_undefined4 param_4, gh_undefined4 param_5);
extern int s2_shop_t_0606062C(int param_1,int param_2,int param_3,gh_undefined4 param_4,gh_undefined4 param_5);
extern gh_undefined4 s2_shop_t_06060958(int param_1,int param_2,gh_undefined4 param_3,int param_4,int param_5);
extern void s2_shop_t_06060C90(int param_1, int param_2, int param_3, int param_4);
extern void s2_shop_t_06060F1C(gh_undefined4 param_1);
extern void s2_shop_t_060611D0(int param_1);
extern void s2_shop_t_06061260(int param_1);
extern int s2_shop_t_06061428(int param_1,gh_undefined4 param_2);
extern int s2_shop_t_060619E4(gh_undefined4 param_1,gh_uint *param_2,int param_3,gh_uint param_4,int param_5,int param_6);
extern gh_undefined4 s2_shop_t_06061CEC(int param_1);
extern gh_undefined4 s2_shop_t_06062F6C(gh_undefined4 param_1);
/* X1SHOP_T 0x060602DC: LIB, 3 files */
LIB(X1SHOP_T, 0x060602DC) int s2_shop_t_060602DC(gh_undefined4 param_1,int param_2,gh_undefined4 param_3)
{
  /* funcdiff: --steps 2000000 --set 06065B40=0000098a,06067210=0000098a,06067660=0000098a --per-frame 060214B4=0000/2000/2000/1000/ffff */
  /* the pad (060214B4) is fed per frame: none, down, down, up, then every button, so that the input loop returns and its work is compared; the shop text base set as for the other print functions */
  /* the original never returns in the grid (engine waits, junk pointers): both stop at a step limit mid-loop, so a 500000 cut shows the C's different speed as RAM bytes (a text/counter gh_byte); at 2,000,000 both agree and every call matches */
  gh_bool bVar1;
  
  bVar1 = 0;
  ((s32 (*)())0x06054584)();
  if (param_2 == 0) {
    (*(volatile u32 *)((u32)((u32)&s2s_shop_t_06064410 + 0x8))) = 0;
    (*(volatile u32 *)((u32)((u32)&s2s_shop_t_06064410 + 0x4))) = 0;
  }
  (*(gh_code *)0x6088048)();
  if ((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F4))) == 0) {
    (*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F4))) = x003_window_open(0xf3,0xb4,0x80,0x50,0);
    if ((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F4))) == 0) goto LAB_06060558;
    s2_shop_t_060605D8((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F4))),param_1,param_2,param_3,0);
  }
  if ((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F0))) == 0) {
    (*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F0))) = x003_window_open(0x2a,0xac,0x40,0x40,2);
    if ((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F0))) == 0) goto LAB_06060558;
    (*(gh_code *)0x6088054)
                  ((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F0))),((u32)((u32)&s2s_shop_t_06065D90 + 0xF0)),(int)*(short *)(param_2 * 2 + ((u32)((u32)&s2s_shop_t_06065C80))),0x20,0x20,0);
  }
  if (((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643EC))) != 0) ||
     ((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643EC))) = x003_window_open(0x7e,0xb4,0x4f,0x50,0), (*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643EC))) != 0)) {
    if ((*(volatile u32 *)((u32)((u32)&s2s_shop_t_06064404))) == 0) {
      (*(volatile u32 *)((u32)((u32)&s2s_shop_t_06064404))) = x003_cursor_new((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643EC))),0,0x4e,0xf);
    }
    ((s32 (*)())(&s2_shop_t_06060B44))((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643EC))),(*(volatile u32 *)((u32)((u32)&s2s_shop_t_06064410 + 0x8))));
    ((s32 (*)())0x0603698C)((*(volatile u32 *)((u32)((u32)&s2s_shop_t_06064404))),0,(*(volatile u32 *)((u32)((u32)&s2s_shop_t_06064410 + 0x4))) * 0xf + 4,6);
    while( 1 ) {
      s1st_wait_frames(1);
      ((s32 (*)())FN1ST(0x06011560))();
      if ((*(gh_ushort *)((*(volatile u32 *)0x0602A054) + 0x106) & (*(volatile u16 *)0x060214B4)) != 0) break;
      if ((*(gh_ushort *)((*(volatile u32 *)0x0602A054) + 0x104) & (*(volatile u16 *)0x060214B4)) != 0) {
        s1st_load_wait();
        s1st_sound_cmd(0x201);
        goto LAB_06060558;
      }
      if ((((*(volatile u16 *)0x060214B4) & 0x1000) != 0) && (s1st_sound_cmd(0x200), param_2 != 0)) {
        param_2 = param_2 + -1;
        bVar1 = 1;
        (*(volatile u32 *)((u32)((u32)&s2s_shop_t_06064410 + 0x4))) = (*(volatile u32 *)((u32)((u32)&s2s_shop_t_06064410 + 0x4))) + -1;
      }
      if ((((*(volatile u16 *)0x060214B4) & 0x2000) != 0) && (s1st_sound_cmd(0x200), param_2 < (*(volatile s16 *)((u32)((u32)&s2s_shop_t_06065D2C))) + -1)) {
        param_2 = param_2 + 1;
        bVar1 = 1;
        (*(volatile u32 *)((u32)((u32)&s2s_shop_t_06064410 + 0x4))) = (*(volatile u32 *)((u32)((u32)&s2s_shop_t_06064410 + 0x4))) + 1;
      }
      if (bVar1) {
        if ((*(volatile u32 *)((u32)((u32)&s2s_shop_t_06064410 + 0x4))) == -1) {
          (*(volatile u32 *)((u32)((u32)&s2s_shop_t_06064410 + 0x8))) = (*(volatile u32 *)((u32)((u32)&s2s_shop_t_06064410 + 0x8))) + -1;
          (*(volatile u32 *)((u32)((u32)&s2s_shop_t_06064410 + 0x4))) = 0;
        }
        else if ((*(volatile u32 *)((u32)((u32)&s2s_shop_t_06064410 + 0x4))) == 5) {
          (*(volatile u32 *)((u32)((u32)&s2s_shop_t_06064410 + 0x8))) = (*(volatile u32 *)((u32)((u32)&s2s_shop_t_06064410 + 0x8))) + 1;
          (*(volatile u32 *)((u32)((u32)&s2s_shop_t_06064410 + 0x4))) = 4;
        }
        ((s32 (*)())(&s2_shop_t_06060B44))((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643EC))),(*(volatile u32 *)((u32)((u32)&s2s_shop_t_06064410 + 0x8))));
        s2_shop_t_060605D8((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F4))),param_1,param_2,param_3,1);
        (*(gh_code *)0x6088054)
                  ((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F0))),((u32)((u32)&s2s_shop_t_06065D90 + 0xF0)),(int)*(short *)(param_2 * 2 + ((u32)((u32)&s2s_shop_t_06065C80))),0x20,0x20,1);
        s1st_wait_frames(2);
        ((s32 (*)())0x0603698C)((*(volatile u32 *)((u32)((u32)&s2s_shop_t_06064404))),0,(*(volatile u32 *)((u32)((u32)&s2s_shop_t_06064410 + 0x4))) * 0xf + 4,6);
        bVar1 = 0;
      }
    }
    param_2 = -1;
    s1st_load_wait();
    s1st_sound_cmd(0x201);
  }
LAB_06060558:
  if ((*(volatile u32 *)((u32)((u32)&s2s_shop_t_0606440C))) != 0) {
    ((s32 (*)())0x06036998)((*(volatile u32 *)((u32)((u32)&s2s_shop_t_0606440C))));
    (*(volatile u32 *)((u32)((u32)&s2s_shop_t_0606440C))) = 0;
  }
  if ((*(volatile u32 *)((u32)((u32)&s2s_shop_t_06064410))) != 0) {
    ((s32 (*)())0x06036998)((*(volatile u32 *)((u32)((u32)&s2s_shop_t_06064410))));
    (*(volatile u32 *)((u32)((u32)&s2s_shop_t_06064410))) = 0;
  }
  return param_2;
}

/* X1SHOP_T 0x060605D8: LIB, 3 files */
LIB(X1SHOP_T, 0x060605D8) __attribute__((optimize("no-tree-switch-conversion", "no-jump-tables", "no-bit-tests"))) gh_undefined4 s2_shop_t_060605D8(gh_undefined4 param_1,gh_undefined4 param_2,gh_undefined4 param_3,gh_undefined4 param_4, gh_undefined4 param_5)
{
  gh_code *pcVar1;
  
  switch(param_2) {
  case 0:
  case 3:
    pcVar1 = (gh_code *)((u32)(&s2_shop_t_0606062C));
    break;
  case 1:
  case 2:
  case 4:
  case 5:
  case 7:
    pcVar1 = (gh_code *)((u32)(&s2_shop_t_06060958));
    break;
  case 6:
    pcVar1 = (gh_code *)((u32)(&s2_shop_t_06060A80));
    break;
  default:
    goto switchD_060605f0_default;
  }
  (*pcVar1)(param_1,param_3,param_4,param_5,param_2);
switchD_060605f0_default:
  return 0;
}

/* X1SHOP_T 0x0606062C: LIB, 3 files */
LIB(X1SHOP_T, 0x0606062C) int s2_shop_t_0606062C(int param_1,int param_2,int param_3,gh_undefined4 param_4,gh_undefined4 param_5)
{
  /* funcdiff: --steps 2000000 --set 06065B40=0000098a,06067210=0000098a,06067660=0000098a */
  /* the shop text base (X1SHOP_T 06065B40, X1STIN 06067210, X1S_RM51 06067660: each file's own address, the others poke unrelated RAM in it) is set as the shop entry does (e.g. 98A); the grid's junk there made the engine's print loop on a junk message id and the two versions stopped mid-loop at different points; with a valid base they return and every call is compared */
  gh_byte bVar1;
  gh_undefined1 uVar2;
  gh_byte bVar3;
  gh_byte bVar4;
  gh_byte bVar5;
  gh_undefined2 uVar6;
  int iVar7;
  int iVar8;
  gh_undefined2 *puVar9;
  short *psVar10;
  gh_dword a0;
  gh_byte *pbVar11;
  gh_undefined2 uStack_4a;
  int iStack_48;
  
  iVar7 = x002_item_equip_kind(param_3);
  psVar10 = (short *)(param_2 * 2 + ((u32)((u32)&s2s_shop_t_06065C80)));
  iVar8 = x002_get_unit_record((int)*psVar10);
  iStack_48 = x002_can_equip((int)*psVar10,param_3);
  if ((iStack_48 == 0) && (iVar7 != -1)) {
    x003_window_remove_rect(param_1,0,0,(int)*(short *)(param_1 + 8),(int)*(short *)(param_1 + 10));
    x003_text_style_reset();
    x003_print_msg(0x9d,param_1,10,2);
    x003_print_msg(0x9e,param_1,10,0x11);
    x003_print_msg(0x9f,param_1,10,0x20);
    x003_print_msg(0xa2,param_1,10,0x2f);
    x003_print_msg(0xa0,param_1,10,0x3e);
    ((s32 (*)())0x06036950)(8);
    x003_print_number((u8)((int)*(gh_undefined1 *)(iVar8 + 0x85)),3,param_1,0x32,2);
    x003_print_number((u8)((int)*(gh_byte *)(iVar8 + 0x86)),3,param_1,0x32,0x11);
    x003_print_number((u8)((int)*(gh_byte *)(iVar8 + 0x87)),3,param_1,0x32,0x20);
    x003_print_number((u8)((int)*(gh_byte *)(iVar8 + 0x89)),3,param_1,0x32,0x2f);
    x003_print_number((u8)((int)*(gh_byte *)(iVar8 + 0x88)),3,param_1,0x32,0x3e);
    bVar1 = *(gh_byte *)(iVar8 + 0x86);
    uVar2 = *(gh_undefined1 *)(iVar8 + 0x85);
    bVar3 = *(gh_byte *)(iVar8 + 0x87);
    bVar4 = *(gh_byte *)(iVar8 + 0x89);
    bVar5 = *(gh_byte *)(iVar8 + 0x88);
    puVar9 = (gh_undefined2 *)(iVar7 * 2 + iVar8 + 0x2c);
    uVar6 = *puVar9;
    uStack_4a = (gh_undefined2)param_3;
    *puVar9 = uStack_4a;
    x002_unit_recalc((int)*psVar10);
    iVar8 = x002_get_unit_record((int)*psVar10);
    ((s32 (*)())0x0605456C)(param_1,(u8)((int)*(gh_undefined1 *)(iVar8 + 0x85)),(u8)((int)uVar2),0,1,2);
    ((s32 (*)())0x0605456C)(param_1,(u8)((int)*(gh_undefined1 *)(iVar8 + 0x86)),(gh_uint)bVar1,1,1,2);
    ((s32 (*)())0x0605456C)(param_1,(u8)((int)*(gh_undefined1 *)(iVar8 + 0x87)),(gh_uint)bVar3,2,1,2);
    ((s32 (*)())0x0605456C)(param_1,(u8)((int)*(gh_undefined1 *)(iVar8 + 0x89)),(gh_uint)bVar4,3,1,2);
    ((s32 (*)())0x0605456C)(param_1,(u8)((int)*(gh_undefined1 *)(iVar8 + 0x88)),(gh_uint)bVar5,4,1,2);
    x003_text_style_reset();
    *(gh_undefined2 *)(iVar7 * 2 + iVar8 + 0x2c) = uVar6;
    x002_unit_recalc((int)*psVar10);
    goto LAB_06060920;
  }
  if (iStack_48 == -1) {
    s2_shop_t_06060958(param_1,param_2,param_3,param_4,param_5);
    iVar7 = ((s32 (*)())0x060545D8)((int)*(short *)(param_2 * 2 + ((u32)((u32)&s2s_shop_t_06065C80))),param_3);
    x003_text_style_reset();
    if (iVar7 == 0) {
      a0 = 0x8a5;
      iVar7 = 0x3e;
    }
    else {
      x003_msg_arg_set(iVar7,5);
      a0 = 0x8a4;
      iVar7 = 0x3e;
    }
  }
  else {
    x003_window_remove_rect(param_1,0,0,(int)*(short *)(param_1 + 8),(int)*(short *)(param_1 + 10));
    x003_text_style_reset();
    pbVar11 = (gh_byte *)(iVar8 + 0x78);
    if (CLS_LE31(CLS_P78(pbVar11))) {
      CLS_TRY(pbVar11 - 0x78);
      iStack_48 = x002_can_equip((int)*(short *)(param_2 * 2 + ((u32)((u32)&s2s_shop_t_06065C80))),param_3);
      CLS_UNDO(pbVar11 - 0x78);
      if (iStack_48 != 0) goto LAB_06060914;
      a0 = 0x8b6;
    }
    else {
LAB_06060914:
      a0 = 0x8ae;
    }
    iVar7 = 0x20;
  }
  x003_print_msg(a0,param_1,10,iVar7);
LAB_06060920:
  x003_text_style_reset();
  return iStack_48;
}

/* X1SHOP_T 0x06060958: LIB, 3 files */
LIB(X1SHOP_T, 0x06060958) gh_undefined4 s2_shop_t_06060958(int param_1,int param_2,gh_undefined4 param_3,int param_4,int param_5)
{
  /* funcdiff: --steps 2000000 --set 06065B40=0000098a,06067210=0000098a,06067660=0000098a */
  /* the shop text base (X1SHOP_T 06065B40, X1STIN 06067210, X1S_RM51 06067660: each file's own address, the others poke unrelated RAM in it) is set by the shop entry s2_shop_t_06062F6C (e.g. 98A); the grid's junk there made the engine's print loop on a junk message id and the two versions stopped mid-loop at different points; with a valid base they return and every call is compared. --steps 2000000 for the copy whose base address the list cannot name */
  int iVar1;
  int iVar2;
  gh_uint *puVar3;
  int iVar4;
  
  iVar2 = 0;
  iVar1 = x002_get_unit_record((int)*(short *)(param_2 * 2 + ((u32)((u32)&s2s_shop_t_06065C80))));
  iVar4 = 0;
  do {
    puVar3 = (gh_uint *)(iVar2 * 4 + ((u32)((u32)&s2s_shop_t_06065B50)));
    if ((*puVar3 & 0x1ff) != 0) {
      if (*(int *)(iVar4 + ((u32)((u32)&s2s_shop_t_06065D90 + 0x4))) != -1) {
        ((s32 (*)())FN1ST(0x060139F8))(*(int *)(iVar4 + ((u32)((u32)&s2s_shop_t_06065D90 + 0x4))));
        *(gh_undefined4 *)(iVar4 + ((u32)((u32)&s2s_shop_t_06065D90 + 0x4))) = 0xffffffff;
      }
      *puVar3 = 0;
    }
    iVar2 = iVar2 + 1;
    iVar4 = iVar4 + 0x1c;
  } while (iVar2 < 7);
  x003_window_remove_rect(param_1,0,0x10,(int)*(short *)(param_1 + 8),(int)*(short *)(param_1 + 10))
  ;
  (*(volatile u32 *)((u32)((u32)&s2s_shop_t_06065B50))) = (int)*(short *)(iVar1 + 0x2c);
  (*(volatile u32 *)((u32)((u32)&s2s_shop_t_06065B50 + 0x4))) = (int)*(short *)(iVar1 + 0x2e);
  (*(volatile u32 *)((u32)((u32)&s2s_shop_t_06065B50 + 0x8))) = (int)*(short *)(iVar1 + 0x30);
  (*(volatile u32 *)((u32)((u32)&s2s_shop_t_06065B50 + 0xC))) = (int)*(short *)(iVar1 + 0x32);
  (*(volatile u32 *)((u32)((u32)&s2s_shop_t_06065B50 + 0x10))) = (int)*(short *)(iVar1 + 0x34);
  (*(volatile u32 *)((u32)((u32)&s2s_shop_t_06065B50 + 0x14))) = (int)*(short *)(iVar1 + 0x36);
  (*(volatile u32 *)((u32)((u32)&s2s_shop_t_06065B50 + 0x18))) = 0;
  if (param_4 == 0) {
    x003_print_msg((*(volatile u32 *)((u32)((u32)&s2s_shop_t_06065B40))) + 5,param_1,8,-1);
    x003_print_msg((*(volatile u32 *)((u32)((u32)&s2s_shop_t_06065B40))) + 6,param_1,0x36,-1);
  }
  s2_shop_t_060619E4(param_1,((u32)((u32)&s2s_shop_t_06065B50)),0,0,6,param_5 + 9);
  return 0;
}

/* X1SHOP_T 0x06060C90: LIB, 3 files */
/* the portrait to open: a variable of its own (in X1STIN and X1S_RM51 not past s2s_shop_t_06065B50) */
LIBSYM(X1SHOP_T, 0x06065B6C) extern u8 s2s_shop_t_06065B6C[];
LIB(X1SHOP_T, 0x06060C90) void s2_shop_t_06060C90(int param_1, int param_2, int param_3, int param_4)
{
  short sVar1;
  int iVar2;
  int iVar3;
  
  (*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643E0))) = 0;
  (*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643E4))) = 0;
  (*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643E8))) = 0;
  if (param_1 == 0) {
    x022_portrait_open((*(volatile u32 *)((u32)((u32)&s2s_shop_t_06065B6C))),0x2a,0x34,0x880);
    param_3 = 0x34;
    param_4 = 0x880;
  }
  (*(volatile u16 *)((u32)((u32)&s2s_shop_t_06065D2C))) = bank_s2_force_list(0,((u32)((u32)&s2s_shop_t_06065C80)),param_3,param_4);
  (*(gh_code *)0x6088048)();
  iVar2 = 0;
  iVar3 = 0;
  do {
    *(gh_undefined4 *)(iVar3 + ((u32)((u32)&s2s_shop_t_06065D90 + 0x4))) = 0xffffffff;
    *(gh_undefined4 *)(iVar2 * 4 + ((u32)((u32)&s2s_shop_t_06065B50))) = 0;
    sVar1 = (short)iVar2 + 1;
    iVar2 = (int)sVar1;
    iVar3 = sVar1 * 0x1c;
  } while (iVar2 < 7);
  (*(volatile u32 *)((u32)((u32)&s2s_shop_t_06065D90 + 0xF4))) = 0xffffffff;
  (*(volatile u32 *)((u32)((u32)&s2s_shop_t_06064404))) = 0;
  (*(volatile u32 *)((u32)((u32)&s2s_shop_t_06064410))) = 0;
  (*(volatile u32 *)((u32)((u32)&s2s_shop_t_0606440C))) = 0;
  (*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643EC))) = 0;
  (*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F4))) = 0;
  (*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F8))) = 0;
  (*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F0))) = 0;
  return;
}

/* X1SHOP_T 0x06060F1C: LIB, 3 files */
extern void s2_shop_t_06060F40(gh_uint param_1,int param_2,int param_3,gh_undefined4 param_4);
LIB(X1SHOP_T, 0x06060F1C) void s2_shop_t_06060F1C(gh_undefined4 param_1)
{
  /* funcdiff: --steps 2000000 --set 06065B40=0000098a,06067210=0000098a,06067660=0000098a --stub 060390B0=0 */
  /* the shop text base (X1SHOP_T 06065B40, X1STIN 06067210, X1S_RM51 06067660: each file's own address, the others poke unrelated RAM in it) is set by the shop entry s2_shop_t_06062F6C (e.g. 98A); the grid's junk there made the engine's print loop on a junk message id and the two versions stopped mid-loop at different points; with a valid base they return and every call is compared. --steps 2000000 for the copy whose base address the list cannot name */
  gh_undefined4 uVar1;
  
  ((s32 (*)())((u32)&s2_shop_t_06060F40))(param_1,1,0,2);
  ((s32 (*)())s2_shop_t_06061260)(0,0);
  return;
}

/* X1SHOP_T 0x060611D0: LIB, 3 files */
LIB(X1SHOP_T, 0x060611D0) void s2_shop_t_060611D0(int param_1)
{
  /* funcdiff: --steps 2000000 --set 06065B40=0000098a,06067210=0000098a,06067660=0000098a */
  /* the shop text base (X1SHOP_T 06065B40, X1STIN 06067210, X1S_RM51 06067660: each file's own address, the others poke unrelated RAM in it) is set by the shop entry s2_shop_t_06062F6C (e.g. 98A); the grid's junk there made the engine's print loop on a junk message id and the two versions stopped mid-loop at different points; with a valid base they return and every call is compared. --steps 2000000 for the copy whose base address the list cannot name */
  if ((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643E4))) == 0) {
    (*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643E4))) = x003_window_open(0xaa,0x9a,0x3c,0x1e,0);
    if ((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643E4))) == 0) {
      return;
    }
  }
  else {
    x003_window_clear((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643E4))));
  }
  x003_print_msg((*(volatile u32 *)((u32)((u32)&s2s_shop_t_06065B40))) + 1,(*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643E4))),0,0);
  x003_print_msg((*(volatile u32 *)((u32)((u32)&s2s_shop_t_06065B40))) + 2,(*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643E4))),0x28,0xf);
  x003_print_number(param_1,2,(*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643E4))),10,0xf);
  return;
}

/* X1SHOP_T 0x06061260: LIB, 3 files */
LIB(X1SHOP_T, 0x06061260) void s2_shop_t_06061260(int param_1)
{
  /* funcdiff: --steps 2000000 --set 06065B40=0000098a,06067210=0000098a,06067660=0000098a */
  /* the shop text base (X1SHOP_T 06065B40, X1STIN 06067210, X1S_RM51 06067660: each file's own address, the others poke unrelated RAM in it) is set by the shop entry s2_shop_t_06062F6C (e.g. 98A); the grid's junk there made the engine's print loop on a junk message id and the two versions stopped mid-loop at different points; with a valid base they return and every call is compared. --steps 2000000 for the copy whose base address the list cannot name */
  int iVar1;
  
  iVar1 = *(int *)((*(volatile u32 *)0x0602A054) + 0xc);
  if ((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643E8))) == 0) {
    (*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643E8))) = x003_window_open(0xdd,0x9b,0x54,0x1e,0);
    if ((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643E8))) == 0) {
      return;
    }
  }
  else {
    x003_window_clear((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643E8))));
  }
  x003_print_msg((*(volatile u32 *)((u32)((u32)&s2s_shop_t_06065B40))) + 3,(*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643E8))),0,-1);
  x003_print_msg((*(volatile u32 *)((u32)((u32)&s2s_shop_t_06065B40))) + 4,(*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643E8))),0x48,0xf);
  x003_print_number(iVar1 - param_1,6,(*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643E8))),8,0xf);
  return;
}

/* X1SHOP_T 0x06061428: LIB, 3 files */
extern void s2_shop_t_06060F40(gh_uint param_1,int param_2,int param_3,gh_undefined4 param_4);
LIB(X1SHOP_T, 0x06061428) int s2_shop_t_06061428(int param_1,gh_undefined4 param_2)
{
  /* funcdiff: --steps 2000000 --set 06065B40=0000098a,06067210=0000098a,06067660=0000098a --stub 060390B0=0 --per-frame 060214AE=0000/8000/8000/4000/0000,060214B0=0000/0000/0000/0000/0000/ffff */
  /* the pad (060214AE pressed, 060214B0 held) is fed per frame: down, down, up, then every button, so that the input loop returns and its work is compared instead of a cut mid-loop; print_msg (060390B0) stubbed, the junk messages of the unloaded text made it loop */
  /* the shop text base (X1SHOP_T 06065B40, X1STIN 06067210, X1S_RM51 06067660: each file's own address, the others poke unrelated RAM in it) is set by the shop entry s2_shop_t_06062F6C (e.g. 98A); the grid's junk there made the engine's print loop on a junk message id and the two versions stopped mid-loop at different points; with a valid base they return and every call is compared. --steps 2000000 for the copy whose base address the list cannot name */
  gh_bool bVar1;
  gh_bool bVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  gh_uint uVar6;
  int *piVar7;
  short *psVar8;
  gh_uint *puVar9;
  
  bVar1 = 1;
  psVar8 = (short *)(param_1 * 2 + ((u32)((u32)&s2s_shop_t_06065C80)));
  iVar3 = x002_get_unit_record((int)*psVar8);
  if ((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F0))) == 0) {
    (*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F0))) = x003_window_open(0x2a,0xac,0x40,0x40,2);
    if ((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F0))) == 0) {
      return -1;
    }
    (*(gh_code *)0x6088054)((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F0))),((u32)((u32)&s2s_shop_t_06065D90 + 0xF0)),(int)*psVar8,0x20,0x20,0);
  }
  if ((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F8))) == 0) {
    (*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F8))) = x003_window_open(0x7d,0xc5,0x4d,0x1c,0);
    if ((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F8))) == 0) {
      return -1;
    }
  }
  else {
    x003_window_remove_rect
              ((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F8))),0,0,(int)*(short *)((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F8))) + 8),(int)*(short *)((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F8))) + 10)
              );
  }
  if ((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643FC))) == 0) {
    (*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643FC))) = x003_window_open(0xf3,0xc5,0x84,0x1c,0);
    if ((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643FC))) == 0) {
      return -1;
    }
  }
  else {
    x003_window_remove_rect
              ((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643FC))),0,0,(int)*(short *)((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643FC))) + 8),(int)*(short *)((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643FC))) + 10)
              );
  }
  if ((*(volatile u32 *)((u32)((u32)&s2s_shop_t_06064400))) == 0) {
    (*(volatile u32 *)((u32)((u32)&s2s_shop_t_06064400))) = x003_window_open(0xa0,0x77,300,0x10,0);
    if ((*(volatile u32 *)((u32)((u32)&s2s_shop_t_06064400))) == 0) {
      return -1;
    }
  }
  else {
    x003_window_remove_rect
              ((*(volatile u32 *)((u32)((u32)&s2s_shop_t_06064400))),0,0,(int)*(short *)((*(volatile u32 *)((u32)((u32)&s2s_shop_t_06064400))) + 8),(int)*(short *)((*(volatile u32 *)((u32)((u32)&s2s_shop_t_06064400))) + 10)
              );
  }
  (*(volatile u32 *)((u32)((u32)&s2s_shop_t_06065B50))) = (int)*(short *)(iVar3 + 0x2c);
  (*(volatile u32 *)((u32)((u32)&s2s_shop_t_06065B50 + 0x4))) = (int)*(short *)(iVar3 + 0x2e);
  (*(volatile u32 *)((u32)((u32)&s2s_shop_t_06065B50 + 0x8))) = (int)*(short *)(iVar3 + 0x30);
  (*(volatile u32 *)((u32)((u32)&s2s_shop_t_06065B50 + 0xC))) = (int)*(short *)(iVar3 + 0x32);
  (*(volatile u32 *)((u32)((u32)&s2s_shop_t_06065B50 + 0x10))) = (int)*(short *)(iVar3 + 0x34);
  (*(volatile u32 *)((u32)((u32)&s2s_shop_t_06065B50 + 0x14))) = (int)*(short *)(iVar3 + 0x36);
  (*(volatile u32 *)((u32)((u32)&s2s_shop_t_06065B50 + 0x18))) = 0;
  iVar4 = s2_shop_t_060619E4((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F8))),((u32)((u32)&s2s_shop_t_06065B50)),0,0,2,param_2);
  iVar5 = s2_shop_t_060619E4((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643FC))),&(*(volatile u32 *)((u32)((u32)&s2s_shop_t_06065B50 + 0x8))),0,2,4,param_2);
  iVar3 = iVar4;
  if (iVar4 == 0) {
    x003_print_msg(0x8ad,(*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F8))),0,8);
    iVar3 = 0;
  }
  if (iVar5 == 0) {
    x003_print_msg(0x8a5,(*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643FC))),10,8);
  }
  else {
    iVar3 = 2;
  }
  if (iVar5 + iVar4 != 0) {
    if ((*(volatile u32 *)((u32)((u32)&s2s_shop_t_06064404))) == 0) {
      (*(volatile u32 *)((u32)((u32)&s2s_shop_t_06064404))) = x003_cursor_new((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F8))),0,0x1c,0x1c);
    }
    piVar7 = (int *)(iVar3 * 4 + ((u32)((u32)&s2s_shop_t_06065B50)));
    iVar4 = *piVar7;
    while (iVar4 == 0) {
      iVar3 = iVar3 + 1;
      piVar7 = piVar7 + 1;
      if (5 < iVar3) {
        iVar3 = 0;
        piVar7 = (int *)((u32)((u32)&s2s_shop_t_06065B50));
      }
      iVar4 = *piVar7;
    }
    ((s32 (*)())((u32)&s2_shop_t_06060F40))(*(gh_uint *)(iVar3 * 4 + ((u32)((u32)&s2s_shop_t_06065B50))) & 0x1ff,1,param_2,2);
    s1st_wait_frames(1);
    bVar2 = 0;
    while( 1 ) {
      if (!bVar2) {
        x003_window_clear((*(volatile u32 *)((u32)((u32)&s2s_shop_t_06064400))));
        puVar9 = (gh_uint *)(iVar3 * 4 + ((u32)((u32)&s2s_shop_t_06065B50)));
        ((s32 (*)())((u32)&s2_shop_t_06060F40))(*puVar9,1,param_2,iVar3);
        x003_print_msg((*puVar9 & 0x1ff) + 0x3be,(*(volatile u32 *)((u32)((u32)&s2s_shop_t_06064400))),0,-1);
        iVar4 = 4;
        if (1 < iVar3) {
          iVar4 = 0x1e;
        }
        if ((*(volatile u32 *)((u32)((u32)&s2s_shop_t_06064404))) != 0) {
          ((s32 (*)())0x0603698C)((*(volatile u32 *)((u32)((u32)&s2s_shop_t_06064404))),iVar3 * 0x1e + iVar4,0,6);
        }
        bVar1 = 0;
      }
      s1st_wait_frames(1);
      ((s32 (*)())FN1ST(0x06011560))();
      iVar4 = iVar3;
      if ((((int)(short)(*(volatile s16 *)0x060214AE) & 0x8000U) != 0) && (iVar3 != -1)) {
        iVar4 = iVar3 + 1;
        s1st_sound_cmd(0x200);
        puVar9 = (gh_uint *)(iVar4 * 4 + ((u32)((u32)&s2s_shop_t_06065B50)));
        if ((*puVar9 & 0x1ff) == 0) {
          iVar3 = iVar3 + 2;
          do {
            puVar9 = puVar9 + 1;
            iVar4 = iVar3;
            if (5 < iVar3) {
              iVar4 = 0;
              puVar9 = (gh_uint *)((u32)((u32)&s2s_shop_t_06065B50));
            }
            iVar3 = iVar4 + 1;
          } while ((*puVar9 & 0x1ff) == 0);
        }
        bVar1 = 1;
      }
      if ((((*(volatile s16 *)0x060214AE) & 0x4000) != 0) && (iVar4 != -1)) {
        iVar4 = iVar4 + -1;
        s1st_sound_cmd(0x200);
        if (iVar4 < 0) {
          iVar4 = 5;
        }
        uVar6 = *(gh_uint *)(iVar4 * 4 + ((u32)((u32)&s2s_shop_t_06065B50)));
        while (iVar3 = iVar4 + -1, (uVar6 & 0x1ff) == 0) {
          if (iVar3 < 0) {
            iVar3 = 5;
          }
          iVar4 = iVar3;
          uVar6 = *(gh_uint *)(iVar3 * 4 + ((u32)((u32)&s2s_shop_t_06065B50)));
        }
        bVar1 = 1;
      }
      if ((*(gh_ushort *)((*(volatile u32 *)0x0602A054) + 0x104) & (*(volatile u16 *)0x060214B0)) != 0) break;
      bVar2 = !bVar1;
      iVar3 = iVar4;
      if ((*(gh_ushort *)((*(volatile u32 *)0x0602A054) + 0x106) & (*(volatile u16 *)0x060214B0)) != 0) {
        s1st_sound_cmd(0x201);
        return -1;
      }
    }
    s1st_sound_cmd(0x201);
    return iVar4;
  }
  ((s32 (*)())((u32)&s2_shop_t_06060F40))(0xffffffff,1,param_2,2);
  do {
    s1st_wait_frames(1);
    ((s32 (*)())FN1ST(0x06011560))();
    if ((*(gh_ushort *)((*(volatile u32 *)0x0602A054) + 0x104) & (*(volatile u16 *)0x060214B0)) != 0) break;
  } while ((*(gh_ushort *)((*(volatile u32 *)0x0602A054) + 0x106) & (*(volatile u16 *)0x060214B0)) == 0);
  s1st_sound_cmd(0x201);
  return -1;
}

/* X1SHOP_T 0x060619E4: LIB, 3 files */
LIBSYM(X1SHOP_T, 0x06062514) extern u8 s2s_shop_t_06062514[];
LIBSYM(X1SHOP_T, 0x060625FC) extern u8 s2s_shop_t_060625FC[];
LIB(X1SHOP_T, 0x060619E4) int s2_shop_t_060619E4(gh_undefined4 param_1,gh_uint *param_2,int param_3,gh_uint param_4,int param_5,int param_6)
{
  /* funcdiff: --steps 2000000 --args 0,0x60b4400,0,0,0,0;0,0x60b4400,0,0,3,0;0x603bec0,0x60b4400,8,1,6,9;0,0x60b4400,0,2,2,3;0,0x60b4400,0,0,12,4 */
  /* the grid's fifth and sixth arguments are stack words (junk): a count in the millions made the drawing loop run past the step limit and stop in different phases; with small counts the function returns and every call is compared */
  /* the original never returns in the grid (engine waits, junk pointers): both stop at a step limit mid-loop, so a 500000 cut shows the C's different speed as RAM bytes (a text/counter gh_byte); at 2,000,000 both agree and every call matches */
  u32 pipe_frame[197];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  char *pcVar3;
  char *pcVar4;
  gh_uint uVar5;
  gh_uint *puVar6;
  int *piVar7;
  gh_uint uVar8;
  
  (*(int *)((u8 *)pipe_frame + 0x2D8)) = param_6;
  if (8 < param_6) {
    param_6 = param_6 + -9;
  }
  (*(gh_undefined4 *)((u8 *)pipe_frame + 0x2C8)) = param_1;
  (*(gh_uint * *)((u8 *)pipe_frame + 0x2CC)) = param_2;
  (*(int *)((u8 *)pipe_frame + 0x2D0)) = param_3;
  (*(gh_uint *)((u8 *)pipe_frame + 0x2D4)) = param_4;
  ((s32 (*)())FN1ST(0x06012FF8))((*(volatile u32 *)0x06068024),(int)((char *)((u8 *)pipe_frame + 0x0)));
  (*(int *)((u8 *)pipe_frame + 0x2DC)) = 0;
  if ((int)(*(gh_uint *)((u8 *)pipe_frame + 0x2D4)) < (int)(param_5 + (*(gh_uint *)((u8 *)pipe_frame + 0x2D4)))) {
    (*(char * *)((u8 *)pipe_frame + 0x2E0)) = ((char *)((u8 *)pipe_frame + 0x84));
    piVar7 = (int *)((*(gh_uint *)((u8 *)pipe_frame + 0x2D4)) * 0x1c + ((u32)((u32)&s2s_shop_t_06065D90)));
    uVar5 = (*(gh_uint *)((u8 *)pipe_frame + 0x2D4));
    do {
      puVar6 = (*(gh_uint * *)((u8 *)pipe_frame + 0x2CC)) + 1;
      uVar8 = *(*(gh_uint * *)((u8 *)pipe_frame + 0x2CC));
      (*(gh_uint * *)((u8 *)pipe_frame + 0x2CC)) = puVar6;
      if ((uVar8 & 0x1ff) != 0) {
        if ((*(int *)((u8 *)pipe_frame + 0x2D8)) < 9) {
          piVar7[3] = (uVar5 - (*(gh_uint *)((u8 *)pipe_frame + 0x2D4))) * 0x1e + (*(int *)((u8 *)pipe_frame + 0x2D0)) + 0x10;
          iVar1 = 0xe;
        }
        else {
          iVar1 = 10;
          if (1 < (int)uVar5) {
            iVar1 = 0x18;
          }
          piVar7[3] = ((int)((uVar5 - (*(gh_uint *)((u8 *)pipe_frame + 0x2D4))) + (gh_uint)((uVar5 - (*(gh_uint *)((u8 *)pipe_frame + 0x2D4)) & 0x80000000) != 0)) >> 1
                      ) * 0x1e + (*(int *)((u8 *)pipe_frame + 0x2D0)) + iVar1 + 8;
          iVar1 = (uVar5 + ((int)(((uVar5 & 0x80000000) != 0) + uVar5) >> 1) * -2) * 0x19 + 0x1b;
        }
        piVar7[4] = iVar1;
        piVar7[5] = 0x18;
        piVar7[6] = 0x18;
        ((s32 (*)())FN1ST(0x06012FF8))(*(int *)((*(volatile u32 *)0x0606803C) + (uVar8 & 0x1ff) * 4) + 0x2d0000,(int)(*(char * *)((u8 *)pipe_frame + 0x2E0)));
        pcVar4 = (*(char * *)((u8 *)pipe_frame + 0x2E0));
        (*(char * *)((u8 *)pipe_frame + 0x2E8)) = ((char *)((u8 *)pipe_frame + 0x40));
        (*(char * *)((u8 *)pipe_frame + 0x2E4)) = ((char *)((u8 *)pipe_frame + 0x0));
        if ((((int)uVar5 < 2) &&
            ((*(char * *)((u8 *)pipe_frame + 0x2E4)) = ((char *)((u8 *)pipe_frame + 0x0)), iVar1 = ((s32 (*)())(&s2_shop_t_06061930))(uVar8,uVar5,param_6), iVar1 != 0)) &&
           ((*(int *)((u8 *)pipe_frame + 0x2D8)) < 9)) {
          iVar1 = 0;
          do {
            iVar2 = 0;
            do {
              pcVar3 = pcVar4;
              if (*(*(char * *)((u8 *)pipe_frame + 0x2E4)) != '\0') {
                *pcVar3 = *(*(char * *)((u8 *)pipe_frame + 0x2E4));
              }
              iVar2 = iVar2 + 1;
              (*(char * *)((u8 *)pipe_frame + 0x2E4)) = (*(char * *)((u8 *)pipe_frame + 0x2E4)) + 1;
              pcVar4 = pcVar3 + 1;
            } while (iVar2 < 8);
            iVar1 = iVar1 + 1;
            pcVar4 = pcVar3 + 0x11;
          } while (iVar1 < 8);
        }
        pcVar4 = (*(char * *)((u8 *)pipe_frame + 0x2E0)) + 0x180;
        if (((uVar8 & 0x4000) != 0) && (iVar1 = ((s32 (*)())(&s2_shop_t_06061930))(uVar8,uVar5,param_6), iVar1 != 0)) {
          iVar1 = 0;
          do {
            pcVar4 = pcVar4 + 0x10;
            iVar2 = 0;
            do {
              if (*(*(char * *)((u8 *)pipe_frame + 0x2E8)) != '\0') {
                *pcVar4 = *(*(char * *)((u8 *)pipe_frame + 0x2E8));
              }
              pcVar4 = pcVar4 + 1;
              iVar2 = iVar2 + 1;
              (*(char * *)((u8 *)pipe_frame + 0x2E8)) = (*(char * *)((u8 *)pipe_frame + 0x2E8)) + 1;
            } while (iVar2 < 8);
            iVar1 = iVar1 + 1;
          } while (iVar1 < 8);
        }
        if (piVar7[1] == -1) {
          ((s32 (*)())((u32)&s2s_shop_t_06062514))((*(gh_undefined4 *)((u8 *)pipe_frame + 0x2C8)),piVar7,((char *)((u8 *)pipe_frame + 0x84)),0,0x10000);
        }
        else {
          ((s32 (*)())((u32)&s2s_shop_t_060625FC))(piVar7,((char *)((u8 *)pipe_frame + 0x84)),0x10000,0);
        }
        iVar1 = ((s32 (*)())(&s2_shop_t_06061930))(uVar8,uVar5,param_6);
        if (iVar1 == 0) {
          *(int *)(*piVar7 + 0xc) = *(int *)(*piVar7 + 0xc) + -0x8000;
        }
        (*(int *)((u8 *)pipe_frame + 0x2DC)) = (*(int *)((u8 *)pipe_frame + 0x2DC)) + 1;
      }
      uVar5 = uVar5 + 1;
      piVar7 = piVar7 + 7;
    } while ((int)uVar5 < (int)(param_5 + (*(gh_uint *)((u8 *)pipe_frame + 0x2D4))));
  }
  return (*(int *)((u8 *)pipe_frame + 0x2DC));
}

/* X1SHOP_T 0x06061CEC: LIB, 3 files */
LIBSYM(X1SHOP_T, 0x06061CDC) extern u8 s2s_shop_t_06061CDC[];
LIBSYM(X1SHOP_T, 0x06061CE4) extern u8 s2s_shop_t_06061CE4[];
LIB(X1SHOP_T, 0x06061CEC) gh_undefined4 s2_shop_t_06061CEC(int param_1)
{
  /* funcdiff: --stub 0607803C=0x060C0000 --nargs 0607803C=2 --steps 2000000 --set 06065B40=0000098a,06067210=0000098a,06067660=0000098a */
  /* x033_promotion_preview (X033 at 0x06078000) is not loaded in the test: junk ran there, ending differently in each version; stubbed to answer a RAM pointer, so that the rest of the function runs and the call is compared with both its arguments */
  int iVar1;
  int iVar2;
  int iVar3;
  short *psVar4;
  
  psVar4 = (short *)(param_1 * 2 + ((u32)((u32)&s2s_shop_t_06065C80)));
  iVar1 = x002_get_unit_record((int)*psVar4);
  iVar2 = x033_promotion_preview((int)*psVar4,CLS_PROMO1(CLS_REC((u8 *)iVar1)));
  if (iVar2 != 0) {
    iVar3 = x002_flag_test(0x128);
    if (iVar3 != 0) {
      s1st_debug_print_dec((int)*psVar4,0xf,0xd);
      s1st_debug_print_hex((int)*(short *)(iVar2 + 4),0xf,0xf);
      s1st_debug_print_hex((int)*(short *)(iVar2 + 6),0xf,0x10);
      s1st_debug_print_hex((int)*(short *)(iVar2 + 8),0xf,0x11);
      s1st_debug_print_hex((int)*(short *)(iVar2 + 10),0xf,0x12);
      s1st_debug_print_hex((int)*(short *)(iVar2 + 0xc),0xf,0x13);
    }
    if ((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F0))) == 0) {
      (*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F0))) = x003_window_open(0x2a,0xac,0x40,0x40,2);
      if ((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F0))) == 0) {
        return 0;
      }
      (*(gh_code *)0x6088054)((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F0))),((u32)((u32)&s2s_shop_t_06065D90 + 0xF0)),(int)*psVar4,0x20,0x20,0);
    }
    if (((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F4))) != 0) ||
       ((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F4))) = x003_window_open(0xc5,0xb4,0xdc,0x50,0), (*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F4))) != 0)) {
      psVar4 = (short *)(param_1 * 2 + ((u32)((u32)&s2s_shop_t_06065C80)));
      ((s32 (*)())(&s2_shop_t_0606028C))((int)*psVar4);
      x003_msg_arg_set((int)*psVar4,1);
      x003_print_msg(0x137,(*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F4))),4,2);
      x003_text_style_reset();
      x003_print_msg(CLS_REC((u8 *)iVar1) + 0x19f,(*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F4))),8,0x18);
      ((s32 (*)())0x06054578)((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F4))),3,0x1e,0x30,5);
      x003_print_msg(CLS_PROMO1(CLS_REC((u8 *)iVar1)) + 0x19f,(*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F4))),8,0x36);
      x003_text_style_reset();
      x003_print_string(((u32)((u32)&s2s_shop_t_06061CDC)),(*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F4))),0x5f,2);
      x003_print_string(((u32)((u32)&s2s_shop_t_06061CE4)),(*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F4))),0x5f,0x11);
      x003_print_msg(0x9d,(*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F4))),0x5f,0x20);
      x003_print_msg(0x9e,(*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F4))),0x5f,0x2f);
      x003_print_msg(0x9f,(*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F4))),0x5f,0x3e);
      ((s32 (*)())0x06036950)(8);
      x003_print_number((int)*(short *)(iVar1 + 0x10),3,(*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F4))),0x87,2);
      x003_print_number((u8)((int)*(gh_byte *)(iVar1 + 0x12)),3,(*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F4))),0x87,0x11);
      x003_print_number((u8)((int)*(gh_byte *)(iVar1 + 0x85)),3,(*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F4))),0x87,0x20);
      x003_print_number((u8)((int)*(gh_byte *)(iVar1 + 0x86)),3,(*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F4))),0x87,0x2f);
      x003_print_number((u8)((int)*(gh_byte *)(iVar1 + 0x87)),3,(*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F4))),0x87,0x3e);
      iVar3 = ((s32 (*)())(&s2_shop_t_06061CC4))((int)*(short *)(iVar2 + 4));
      ((s32 (*)())0x06054578)((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F4))),iVar3,0xb5,10,0);
      iVar3 = ((s32 (*)())(&s2_shop_t_06061CC4))((int)*(short *)(iVar2 + 6));
      ((s32 (*)())0x06054578)((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F4))),iVar3,0xb5,0x19,1);
      iVar3 = ((s32 (*)())(&s2_shop_t_06061CC4))((int)*(short *)(iVar2 + 8));
      ((s32 (*)())0x06054578)((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F4))),iVar3,0xb5,0x28,2);
      iVar3 = ((s32 (*)())(&s2_shop_t_06061CC4))((int)*(short *)(iVar2 + 10));
      ((s32 (*)())0x06054578)((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F4))),iVar3,0xb5,0x37,3);
      iVar3 = ((s32 (*)())(&s2_shop_t_06061CC4))((int)*(short *)(iVar2 + 0xc));
      ((s32 (*)())0x06054578)((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F4))),iVar3,0xb5,0x46,4);
      x003_print_number((int)*(short *)(iVar1 + 0x10) + (int)*(short *)(iVar2 + 4),3,(*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F4))),
                        0xaf,2);
      x003_print_number((gh_uint)*(gh_byte *)(iVar1 + 0x12) + (int)*(short *)(iVar2 + 6),3,(*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F4))),
                        0xaf,0x11);
      x003_print_number((gh_uint)*(gh_byte *)(iVar1 + 0x85) + (int)*(short *)(iVar2 + 8),3,(*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F4))),
                        0xaf,0x20);
      x003_print_number((gh_uint)*(gh_byte *)(iVar1 + 0x86) + (int)*(short *)(iVar2 + 10),3,(*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F4))),
                        0xaf,0x2f);
      x003_print_number((gh_uint)*(gh_byte *)(iVar1 + 0x87) + (int)*(short *)(iVar2 + 0xc),3,(*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F4))),
                        0xaf,0x3e);
      x003_text_style_reset();
    }
  }
  return 0;
}

/* X1SHOP_T 0x06062F6C: LIB, 3 files */
LIBSYM(X1SHOP_T, 0x06063160) extern u8 s2s_shop_t_06063160[];
LIBSYM(X1SHOP_T, 0x060633F4) extern u8 s2s_shop_t_060633F4[];
LIBSYM(X1SHOP_T, 0x060634A0) extern u8 s2s_shop_t_060634A0[];
LIB(X1SHOP_T, 0x06062F6C) gh_undefined4 s2_shop_t_06062F6C(gh_undefined4 param_1)
{
  int iVar1;
  
  ((s32 (*)())FN1ST(0x060146C4))();
  s1st_wait_frames(2);
  (*(volatile u32 *)((u32)((u32)&s2s_shop_t_0606441C))) = 0;
  (*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F4))) = 0;
  (*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643F0))) = 0;
  (*(volatile u32 *)((u32)((u32)&s2s_shop_t_06065B40))) = param_1;
  s2_shop_t_06060C90(1, 0, 0, 0);
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x11c) == '\0') {
    iVar1 = ((s32 (*)())((u32)&s2s_shop_t_060634A0))();
    if (iVar1 != 0) {
      x002_flag_set(0x310);
      x002_flag_set(0x210);
    }
  }
  else {
    iVar1 = x002_flag_test(0x210);
    if (iVar1 == 0) {
      ((s32 (*)())((u32)&s2s_shop_t_06063160))();
    }
    else {
      ((s32 (*)())((u32)&s2s_shop_t_060633F4))();
    }
  }
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: X1BTL226 ---- */
extern void s2_btl226_0605E920(void);
extern void s2_btl226_0605EA74(void);
/* X1BTL226 0x0605E920: LIB, 2 files */
extern void s2_btl226_06060130(short *param_1);
LIBSYM(X1BTL226, 0x06060E98) extern u8 s2s_btl226_06060E98[];
LIBSYM(X1BTL226, 0x06062812) extern u8 s2s_btl226_06062812[];
LIBSYM(X1BTL226, 0x0606281C) extern u8 s2s_btl226_0606281C[];
LIBSYM(X1BTL226, 0x06062826) extern u8 s2s_btl226_06062826[];
LIBSYM(X1BTL226, 0x06062844) extern u8 s2s_btl226_06062844[];
LIBSYM(X1BTL226, 0x06062846) extern u8 s2s_btl226_06062846[];
LIBSYM(X1BTL226, 0x06062848) extern u8 s2s_btl226_06062848[];
LIBSYM(X1BTL226, 0x0606284A) extern u8 s2s_btl226_0606284A[];
LIBSYM(X1BTL226, 0x0606284C) extern u8 s2s_btl226_0606284C[];
LIB(X1BTL226, 0x0605E920) void s2_btl226_0605E920(void)
{
  short sVar1;
  int iVar2;
  int iVar3;
  short *psVar4;
  int iVar5;
  
  iVar5 = 0;
  do {
    iVar3 = iVar5 * 2;
    iVar2 = ((s32 (*)())((u32)&s2s_btl226_06060E98))((int)*(short *)(iVar3 + ((u32)((u32)&s2s_btl226_06062812))));
    *(gh_undefined1 *)(iVar2 + 0x5c) = 0;
    iVar2 = ((s32 (*)())((u32)&s2s_btl226_06060E98))((int)*(short *)(iVar3 + ((u32)((u32)&s2s_btl226_0606281C))));
    *(gh_undefined1 *)(iVar2 + 0x5c) = 0;
    iVar3 = ((s32 (*)())((u32)&s2s_btl226_06060E98))((int)*(short *)(iVar3 + ((u32)((u32)&s2s_btl226_06062826))));
    *(gh_undefined1 *)(iVar3 + 0x5c) = 3;
    sVar1 = (*(volatile s16 *)((u32)((u32)&s2s_btl226_06062844)));
    iVar5 = iVar5 + 1;
  } while (iVar5 < 5);
  psVar4 = (short *)((u32)((u32)&s2s_btl226_0606270C + 0x10));
  iVar5 = 0;
  do {
    if (*psVar4 == -1) break;
    *psVar4 = sVar1;
    iVar5 = iVar5 + 1;
    psVar4 = psVar4 + 3;
  } while (iVar5 < 0xc);
  sVar1 = (*(volatile s16 *)((u32)((u32)&s2s_btl226_06062846)));
  psVar4 = (short *)((u32)((u32)&s2s_btl226_0606270C + 0x46));
  iVar5 = 0;
  do {
    if (*psVar4 == -1) break;
    *psVar4 = sVar1;
    iVar5 = iVar5 + 1;
    psVar4 = psVar4 + 3;
  } while (iVar5 < 0xc);
  sVar1 = (*(volatile s16 *)((u32)((u32)&s2s_btl226_06062848)));
  psVar4 = (short *)((u32)((u32)&s2s_btl226_0606270C + 0x64));
  iVar5 = 0;
  do {
    if (*psVar4 == -1) break;
    *psVar4 = sVar1;
    iVar5 = iVar5 + 1;
    psVar4 = psVar4 + 3;
  } while (iVar5 < 0xc);
  sVar1 = (*(volatile s16 *)((u32)((u32)&s2s_btl226_0606284A)));
  psVar4 = (short *)((u32)((u32)&s2s_btl226_0606270C + 0xB2));
  iVar5 = 0;
  do {
    if (*psVar4 == -1) break;
    *psVar4 = sVar1;
    iVar5 = iVar5 + 1;
    psVar4 = psVar4 + 3;
  } while (iVar5 < 0xc);
  sVar1 = (*(volatile s16 *)((u32)((u32)&s2s_btl226_0606284C)));
  psVar4 = (short *)((u32)((u32)&s2s_btl226_0606270C + 0xE8));
  iVar5 = 0;
  do {
    if (*psVar4 == -1) break;
    *psVar4 = sVar1;
    iVar5 = iVar5 + 1;
    psVar4 = psVar4 + 3;
  } while (iVar5 < 0xc);
  ((s32 (*)())((u32)&s2_btl226_06060130))(((u32)((u32)&s2s_btl226_0606270C + 0x10)));
  ((s32 (*)())((u32)&s2_btl226_06060130))(((u32)((u32)&s2s_btl226_0606270C + 0x46)));
  ((s32 (*)())((u32)&s2_btl226_06060130))(((u32)((u32)&s2s_btl226_0606270C + 0x64)));
  ((s32 (*)())((u32)&s2_btl226_06060130))(((u32)((u32)&s2s_btl226_0606270C + 0xB2)));
  ((s32 (*)())((u32)&s2_btl226_06060130))(((u32)((u32)&s2s_btl226_0606270C + 0xE8)));
  ((s32 (*)())0x06043D48)(4);
  ((s32 (*)())0x06043DC0)();
  ((s32 (*)())0x06043DB4)();
  return;
}

/* X1BTL226 0x0605EA74: LIB, 2 files */
extern void s2_btl226_06060130(short *param_1);
LIBSYM(X1BTL226, 0x06060E98) extern u8 s2s_btl226_06060E98[];
LIBSYM(X1BTL226, 0x06062812) extern u8 s2s_btl226_06062812[];
LIBSYM(X1BTL226, 0x0606281C) extern u8 s2s_btl226_0606281C[];
LIBSYM(X1BTL226, 0x06062826) extern u8 s2s_btl226_06062826[];
LIBSYM(X1BTL226, 0x06062830) extern u8 s2s_btl226_06062830[];
LIBSYM(X1BTL226, 0x06062832) extern u8 s2s_btl226_06062832[];
LIBSYM(X1BTL226, 0x06062834) extern u8 s2s_btl226_06062834[];
LIBSYM(X1BTL226, 0x06062836) extern u8 s2s_btl226_06062836[];
LIBSYM(X1BTL226, 0x06062838) extern u8 s2s_btl226_06062838[];
LIB(X1BTL226, 0x0605EA74) void s2_btl226_0605EA74(void)
{
  short sVar1;
  int iVar2;
  int iVar3;
  short *psVar4;
  int iVar5;
  
  iVar5 = 0;
  do {
    iVar3 = iVar5 * 2;
    iVar2 = ((s32 (*)())((u32)&s2s_btl226_06060E98))((int)*(short *)(iVar3 + ((u32)((u32)&s2s_btl226_06062812))));
    *(gh_undefined1 *)(iVar2 + 0x5c) = 3;
    iVar2 = ((s32 (*)())((u32)&s2s_btl226_06060E98))((int)*(short *)(iVar3 + ((u32)((u32)&s2s_btl226_0606281C))));
    *(gh_undefined1 *)(iVar2 + 0x5c) = 0;
    iVar3 = ((s32 (*)())((u32)&s2s_btl226_06060E98))((int)*(short *)(iVar3 + ((u32)((u32)&s2s_btl226_06062826))));
    *(gh_undefined1 *)(iVar3 + 0x5c) = 0;
    sVar1 = (*(volatile s16 *)((u32)((u32)&s2s_btl226_06062830)));
    iVar5 = iVar5 + 1;
  } while (iVar5 < 5);
  psVar4 = (short *)((u32)((u32)&s2s_btl226_0606270C + 0x10));
  iVar5 = 0;
  do {
    if (*psVar4 == -1) break;
    *psVar4 = sVar1;
    iVar5 = iVar5 + 1;
    psVar4 = psVar4 + 3;
  } while (iVar5 < 0xc);
  sVar1 = (*(volatile s16 *)((u32)((u32)&s2s_btl226_06062832)));
  psVar4 = (short *)((u32)((u32)&s2s_btl226_0606270C + 0x46));
  iVar5 = 0;
  do {
    if (*psVar4 == -1) break;
    *psVar4 = sVar1;
    iVar5 = iVar5 + 1;
    psVar4 = psVar4 + 3;
  } while (iVar5 < 0xc);
  sVar1 = (*(volatile s16 *)((u32)((u32)&s2s_btl226_06062834)));
  psVar4 = (short *)((u32)((u32)&s2s_btl226_0606270C + 0x64));
  iVar5 = 0;
  do {
    if (*psVar4 == -1) break;
    *psVar4 = sVar1;
    iVar5 = iVar5 + 1;
    psVar4 = psVar4 + 3;
  } while (iVar5 < 0xc);
  sVar1 = (*(volatile s16 *)((u32)((u32)&s2s_btl226_06062836)));
  psVar4 = (short *)((u32)((u32)&s2s_btl226_0606270C + 0xB2));
  iVar5 = 0;
  do {
    if (*psVar4 == -1) break;
    *psVar4 = sVar1;
    iVar5 = iVar5 + 1;
    psVar4 = psVar4 + 3;
  } while (iVar5 < 0xc);
  sVar1 = (*(volatile s16 *)((u32)((u32)&s2s_btl226_06062838)));
  psVar4 = (short *)((u32)((u32)&s2s_btl226_0606270C + 0xE8));
  iVar5 = 0;
  do {
    if (*psVar4 == -1) break;
    *psVar4 = sVar1;
    iVar5 = iVar5 + 1;
    psVar4 = psVar4 + 3;
  } while (iVar5 < 0xc);
  ((s32 (*)())((u32)&s2_btl226_06060130))(((u32)((u32)&s2s_btl226_0606270C + 0x10)));
  ((s32 (*)())((u32)&s2_btl226_06060130))(((u32)((u32)&s2s_btl226_0606270C + 0x46)));
  ((s32 (*)())((u32)&s2_btl226_06060130))(((u32)((u32)&s2s_btl226_0606270C + 0x64)));
  ((s32 (*)())((u32)&s2_btl226_06060130))(((u32)((u32)&s2s_btl226_0606270C + 0xB2)));
  ((s32 (*)())((u32)&s2_btl226_06060130))(((u32)((u32)&s2s_btl226_0606270C + 0xE8)));
  ((s32 (*)())0x06043D48)(4);
  ((s32 (*)())0x06043DC0)();
  ((s32 (*)())0x06043DB4)();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: X1BTL206 ---- */
extern void s2_btl206_0605F5E4(void);
/* X1BTL206 0x0605F5E4: LIB, 2 files */
LIBSYM(X1BTL206, 0x0606277C) extern u8 s2s_btl206_0606277C[];
LIBSYM(X1BTL206, 0x060629AC) extern u8 s2s_btl206_060629AC[];
LIB(X1BTL206, 0x0605F5E4) void s2_btl206_0605F5E4(void)
{
  int uVar1;
  int iVar3;
  int a1;
  int a0;
  int *piVar5;
  int iVar6;
  int iVar7;
  int local_24;
  int t;

  local_24 = 0;
  iVar6 = 0xc;
  piVar5 = (int *)((u32)((u32)&s2s_btl206_0606277C));
  iVar7 = 0;
  do {
    uVar1 = s1st_rand16();
    t = (iVar7 + uVar1 % 0x24) << 16;
    a0 = (s16)(t / 360);
    uVar1 = s1st_rand16();
    a1 = (uVar1 % 0x19 + 0x19) << 16;
    iVar3 = ((s32 (*)())FN1ST(0x06005804))((s16)(a0));
    iVar3 = s1st_slMulFX(iVar3,a1);
    *piVar5 = iVar3;
    iVar3 = ((s32 (*)())FN1ST(0x060057E0))((s16)(a0));
    iVar3 = s1st_slMulFX(iVar3,a1);
    piVar5[1] = iVar3;
    iVar3 = ((s32 (*)())FN1ST(0x06005804))((s16)(a0));
    iVar3 = s1st_slMulFX(iVar3,0x640000);
    *(int *)(iVar6 + ((u32)((u32)&s2s_btl206_0606277C))) = iVar3;
    iVar3 = ((s32 (*)())FN1ST(0x060057E0))((s16)(a0));
    iVar3 = s1st_slMulFX(iVar3,0x640000);
    *(int *)((int)&(*(volatile u32 *)((u32)((u32)&s2s_btl206_0606277C + 0x4))) + iVar6) = iVar3;
    iVar6 = iVar6 + 0x18;
    piVar5 = piVar5 + 6;
    iVar7 = iVar7 + 0x24;
    local_24 = local_24 + 2;
  } while (local_24 < 0x14);
  ((s32 (*)())0x0601568A)(0);
  ((s32 (*)())FN1ST(0x060170DC))(((u32)((u32)&s2s_btl206_060629AC)));
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: X1BTL209 ---- */
extern void s2_btl209_0605FD98(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6);
extern void s2_btl209_060619C8(void);
/* X1BTL209 0x0605FD98: LIB, 10 files */
LIBSYM(X1BTL209, 0x06062484) extern u8 s2s_btl209_06062484[];
LIB(X1BTL209, 0x0605FD98) void s2_btl209_0605FD98(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6)
{
  int pt[3];
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 0;
  iVar2 = param_5;
  if (0 < param_6) {
    do {
      while( 1 ) {
        iVar1 = s1st_rand16();
        if (iVar1 < iVar2) {
          ((s32 (*)())0x06015676)();
          s1st_slTranslate(param_1,param_2,param_3);
          iVar1 = s1st_rand16();
          ((s32 (*)())0x06009ADC)((s16)((int)(short)iVar1));
          iVar1 = s1st_rand16();
          ((s32 (*)())0x06009A64)((s16)((int)(short)iVar1));
          iVar1 = s1st_rand16();
          iVar1 = s1st_slMulFX(iVar1,param_4);
          s1st_slCalcPoint(0,0,iVar1,(int)pt);
          ((s32 (*)())0x06015650)();
          iVar1 = x005_obj_create(0x1186,pt[0],pt[1],pt[2]);
          if (iVar1 != 0) {
            x005_obj_set_script(iVar1,((u32)((u32)&s2s_btl209_06062484)));
            *(gh_undefined1 *)(iVar1 + 0x5d) = 0;
            s1st_sound_cmd(0x223);
          }
        }
        if (iVar2 < (int)0x10000) break;
        iVar2 = iVar2 - 0x10000;
      }
      s1st_wait_frames(1);
      iVar3 = iVar3 + 1;
      iVar2 = param_5;
    } while (iVar3 < param_6);
  }
  return;
}

/* X1BTL209 0x060619C8: LIB, 2 files */
LIBSYM(X1BTL209, 0x0605E000) extern u8 s2s_btl209_0605E000[];
LIBSYM(X1BTL209, 0x0605E0C0) extern u8 s2s_btl209_0605E0C0[];
LIBSYM(X1BTL209, 0x06066930) extern u8 s2s_btl209_06066930[];
LIB(X1BTL209, 0x060619C8) void s2_btl209_060619C8(void)
{
  u8 *p;
  int iVar1;

  p = (u8 *)(*(volatile u32 *)0x0602A054);
  if (p[0x101] == 4) {
    p[0x101] = p[0x102];
    ((s32 (*)())0x0602A03C)();
    x002_scene_load_files(1);
    s1st_fade_to_black(0x73,0x1e);
    s1st_wait_frames(0x1e);
    ((s32 (*)())FN1ST(0x06010BA8))();
    x002_scene_load_files(2);
    ((s32 (*)())FN1ST(0x06013814))(-1);
    x005_sprite_table_reset();
    x005_init();
    ((s32 (*)())0x06054620)();
    x003_text_init(0);
    s1st_load_wait();
    ((s32 (*)())0x06043D00)();
    ((void (*)(void))((u32)((u32)&s2s_btl209_0605E000)))();
    ((s32 (*)())0x06043D48)(2);
    iVar1 = x005_obj_create(0x4000,0,0,0);
    (*(volatile u32 *)((u32)((u32)&s2s_btl209_06066930))) = iVar1;
    *(gh_dword *)(iVar1 + 0x34) = 0x100000;
    *(gh_dword *)(iVar1 + 0x38) = 0x80000;
    *(int *)(iVar1 + 0x6c) = iVar1;
    *(gh_undefined1 *)(iVar1 + 0x5d) = 0x10;
    x005_obj_script_follow((*(volatile u32 *)((u32)((u32)&s2s_btl209_06066930))));
    x005_camera_set_target((*(volatile u32 *)((u32)((u32)&s2s_btl209_06066930))));
    ((s32 (*)())((s32 (*)())((u32)&s2s_btl209_0605E0C0)))(0);
    asm volatile("");
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-08: X1BTL212 ---- */
extern void s2_btl212_0605E93C(void);
extern void s2_btl212_0605EA10(void);
extern void s2_btl212_0605EAE4(void);
extern gh_undefined4 s2_btl212_06061688(void);
/* X1BTL212 0x0605E93C: LIB, 2 files */
LIBSYM(X1BTL212, 0x0606197C) extern u8 s2s_btl212_0606197C[];
LIB(X1BTL212, 0x0605E93C) void s2_btl212_0605E93C(void)
{
  u32 pipe_frame[4];   /* 16 bytes: five halfwords at 0, a dead pointer store at 12 */
  short *ids = (short *)pipe_frame;
  int i;
  int div = 0x60;
  s16 ang = 0;
  u8 *p;
  int c;

  ids[0] = 199;
  ids[1] = 200;
  ids[2] = 0xc9;
  ids[3] = 0xca;
  ids[4] = -1;
  for (i = 0; i < 4; i++) {
    p = (u8 *)s2s_btl212_0605FB3C(ids[i]);
    c = ((s32 (*)())FN1ST(0x060057E0))((s16)(*(volatile s16 *)((u32)((u32)&s2s_btl212_0606197C)) + ang));
    p = p + 10;
    *(volatile u32 *)((u8 *)pipe_frame + 0xC) = (u32)p;
    *(s16 *)p = s1st___sdivsi3(c, div);
    p = (u8 *)s2s_btl212_0605FB3C(ids[i]);
    c = ((s32 (*)())FN1ST(0x060057E0))(*(volatile s16 *)((u32)((u32)&s2s_btl212_0606197C)));
    if (c < 0) {
      c = c + 0xff;
    }
    *(s16 *)(p + 6) = c / 256;
    div += 0x18;
    ang += 0xc00;
  }
  *(volatile s16 *)((u32)((u32)&s2s_btl212_0606197C)) += 0x2d8;
}

/* X1BTL212 0x0605EA10: LIB, 2 files */
LIBSYM(X1BTL212, 0x0606197E) extern u8 s2s_btl212_0606197E[];
LIB(X1BTL212, 0x0605EA10) void s2_btl212_0605EA10(void)
{
  u32 pipe_frame[4];   /* 16 bytes: five halfwords at 0, a dead pointer store at 12 */
  short *ids = (short *)pipe_frame;
  int i;
  int div = 0x40;
  s16 ang = 0;
  u8 *p;
  int c;

  ids[0] = BANK_ITEM_S2(ITEM_S2_RUIN_MAP_3);
  ids[1] = BANK_ITEM_S2(ITEM_S2_RUIN_MAP_4);
  ids[2] = BANK_ITEM_S2(ITEM_S2_RUIN_MAP_5);
  ids[3] = BANK_ITEM_S2(ITEM_S2_RUIN_MAP_6);
  ids[4] = -1;
  for (i = 0; i < 4; i++) {
    p = (u8 *)s2s_btl212_0605FB3C(ids[i]);
    c = ((s32 (*)())FN1ST(0x060057E0))((s16)(*(volatile s16 *)((u32)((u32)&s2s_btl212_0606197E)) + ang));
    p = p + 10;
    *(volatile u32 *)((u8 *)pipe_frame + 0xC) = (u32)p;
    *(s16 *)p = s1st___sdivsi3(c, div);
    p = (u8 *)s2s_btl212_0605FB3C(ids[i]);
    c = ((s32 (*)())FN1ST(0x060057E0))(*(volatile s16 *)((u32)((u32)&s2s_btl212_0606197E)));
    if (c < 0) {
      c = c + 0xff;
    }
    *(s16 *)(p + 6) = c / 256;
    div += 0x18;
    ang += 0xc00;
  }
  *(volatile s16 *)((u32)((u32)&s2s_btl212_0606197E)) += 0x2d8;
}

/* X1BTL212 0x0605EAE4: LIB, 3 files */
LIB(X1BTL212, 0x0605EAE4) void s2_btl212_0605EAE4(void)
{
  s2_btl212_0605E93C();
  s2_btl212_0605EA10();
  asm volatile("");
}

/* X1BTL212 0x06061688: LIB, 2 files */
LIBSYM(X1BTL212, 0x06061620) extern u8 s2s_btl212_06061620[];
LIBSYM(X1BTL212, 0x06064980) extern u8 s2s_btl212_06064980[];
LIBSYM(X1BTL212, 0x06064988) extern u8 s2s_btl212_06064988[];
LIBSYM(X1BTL212, 0x0606498A) extern u8 s2s_btl212_0606498A[];
LIB(X1BTL212, 0x06061688) gh_undefined4 s2_btl212_06061688(void)
{
  /* funcdiff: --nargs 06017104=2 */  /* the 1ST slice-test function reads r4 and r5 only; the original leaves r6 and r7 as the previous call left them */
  u32 pipe_frame[16];   /* the stack locals at Ghidra's offsets */
  short sVar1;
  short sVar2;
  gh_ushort uVar3;
  int iVar4;
  gh_uint uVar5;
  gh_undefined4 pipe_r0;
  gh_undefined4 uVar6;
  short sVar7;
  char *pcVar8;
  int iVar9;
  short sVar10;
  short *psVar11;
  int iVar12;
  short *psVar13;
  short *psVar14;
  gh_ushort *puVar15;
  
  (*(gh_uint *)((u8 *)pipe_frame + 0x24)) = (gh_uint)((*(volatile s8 *)((u32)((u32)&s2s_btl212_060649C0 + 0x8))) == '\x01');
  iVar4 = x002_flag_test(0x2f8);
  if (iVar4 == 1) {
    uVar6 = 1;
  }
  else {
    (*(int *)((u8 *)pipe_frame + 0x20)) = *(short *)((*(volatile u32 *)((u32)((u32)&s2s_btl212_06064858))) + 0x10) * 0x20000;
    iVar12 = 0;
    ((s32 (*)())0x060170F0)();
    iVar4 = s1st_slAtan((*(volatile u32 *)0x06023AE8) - (*(volatile u32 *)0x06023AD8),(*(volatile u32 *)0x06023AE0) - (*(volatile u32 *)0x06023AD0));
    (*(int *)((u8 *)pipe_frame + 0x1C)) = (int)(short)iVar4;
    sVar10 = 0;
    sVar1 = *(short *)((*(volatile u32 *)((u32)((u32)&s2s_btl212_06064858))) + 0x32);
    sVar2 = *(short *)((*(volatile u32 *)((u32)((u32)&s2s_btl212_06064858))) + 0x34);
    pcVar8 = ((char *)((u8 *)pipe_frame + 0x14));
    do {
      sVar7 = sVar10 - (short)(*(int *)((u8 *)pipe_frame + 0x1C));
      if ((sVar7 < sVar1) || (sVar2 < sVar7)) {
        *pcVar8 = '\0';
      }
      else {
        *pcVar8 = '\x01';
      }
      sVar10 = sVar10 + 0x2000;
      iVar12 = iVar12 + 1;
      pcVar8 = pcVar8 + 1;
    } while (iVar12 < 8);
    ((s32 (*)())0x06015620)();
    ((s32 (*)())0x0601568A)(0);
    s1st_slLookAt(0x6023ae0,0x6023ad0,(int)(*(volatile s16 *)0x06023A1C));
    ((s32 (*)())0x06009ADC)((int)*(short *)((*(volatile u32 *)((u32)((u32)&s2s_btl212_06064858))) + 0x30));
    psVar11 = (*(volatile u32 *)((u32)((u32)&s2s_btl212_060640D0)));
    if ((*(volatile u32 *)((u32)((u32)&s2s_btl212_060640D0))) < 0x6000000) {
      psVar11 = (short *)((gh_uint)(*(volatile u32 *)((u32)((u32)&s2s_btl212_060640D0))) | 0x20000000);
    }
    iVar4 = (int)(*(volatile s16 *)((u32)((u32)&s2s_btl212_06063FE0)));
    if (iVar4 != 0) {
      (*(short * *)((u8 *)pipe_frame + 0x28)) = &(*(short *)((u8 *)pipe_frame + 0xC));
      (*(short * *)((u8 *)pipe_frame + 0x2C)) = &(*(short *)((u8 *)pipe_frame + 0xE));
      (*(short * *)((u8 *)pipe_frame + 0x30)) = psVar11 + 0x15;
      (*(short * *)((u8 *)pipe_frame + 0x34)) = psVar11 + 0x14;
      (*(short * *)((u8 *)pipe_frame + 0x38)) = psVar11 + 0x13;
      puVar15 = (gh_ushort *)(psVar11 + 0x1d);
      psVar14 = psVar11 + 0x11;
      psVar13 = psVar11 + 0x12;
      (*(short * *)((u8 *)pipe_frame + 0x3C)) = psVar11 + 0x10;
      do {
        iVar12 = (int)*(*(short * *)((u8 *)pipe_frame + 0x3C));
        if ((((*(gh_uint *)((u8 *)pipe_frame + 0x24)) == 0) || ((iVar12 <= (*(volatile s16 *)((u32)((u32)&s2s_btl212_06064988))) && ((*(volatile s16 *)((u32)((u32)&s2s_btl212_06064980))) <= iVar12)))) &&
           ((iVar9 = (int)*psVar13, (*(gh_uint *)((u8 *)pipe_frame + 0x24)) == 0 ||
            ((iVar9 <= (*(volatile s16 *)((u32)((u32)&s2s_btl212_0606498A))) && ((*(volatile s16 *)((u32)((u32)&s2s_btl212_060649C0 + 0x4))) <= iVar9)))))) {
          (*(int *)((u8 *)pipe_frame + 0x0)) = iVar12 << 0x10;
          (*(int *)((u8 *)pipe_frame + 0x4)) = (int)*psVar14 << 0x10;
          (*(int *)((u8 *)pipe_frame + 0x8)) = iVar9 << 0x10;
          uVar5 = ((s32 (*)())0x06017104)((int)&(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x20)));
          if ((-1 < (int)uVar5) && (0 < *psVar11)) {
            uVar3 = *puVar15;
            if (((uVar3 & 0x10) == 0) || (((char *)((u8 *)pipe_frame + 0x14))[uVar3 & 7] != '\0')) {
              *(*(short * *)((u8 *)pipe_frame + 0x28)) = *(*(short * *)((u8 *)pipe_frame + 0x38));
              sVar1 = *(*(short * *)((u8 *)pipe_frame + 0x34));
              *(*(short * *)((u8 *)pipe_frame + 0x2C)) = sVar1;
              (*(short *)((u8 *)pipe_frame + 0x10)) = *(*(short * *)((u8 *)pipe_frame + 0x30));
              uVar5 = uVar5 >> 0x17;
              if (7 < uVar5) {
                uVar5 = 7;
              }
              if ((uVar3 & 8) != 0) {
                *(*(short * *)((u8 *)pipe_frame + 0x2C)) = (short)(*(int *)((u8 *)pipe_frame + 0x1C)) + sVar1;
              }
              ((s32 (*)())0x06015620)();
              ((s32 (*)())((u32)&s2s_btl212_06061620))(&(*(int *)((u8 *)pipe_frame + 0x0)),psVar11 + 0x16,(*(short * *)((u8 *)pipe_frame + 0x28)));
              s1st_slPutPolygon(*(int *)(psVar11 + uVar5 * 2));
              ((s32 (*)())0x06015650)();
            }
          }
        }
        iVar4 = iVar4 + -1;
        puVar15 = puVar15 + 0x1e;
        psVar14 = psVar14 + 0x1e;
        (*(short * *)((u8 *)pipe_frame + 0x30)) = (*(short * *)((u8 *)pipe_frame + 0x30)) + 0x1e;
        psVar13 = psVar13 + 0x1e;
        (*(short * *)((u8 *)pipe_frame + 0x34)) = (*(short * *)((u8 *)pipe_frame + 0x34)) + 0x1e;
        psVar11 = psVar11 + 0x1e;
        (*(short * *)((u8 *)pipe_frame + 0x38)) = (*(short * *)((u8 *)pipe_frame + 0x38)) + 0x1e;
        (*(short * *)((u8 *)pipe_frame + 0x3C)) = (*(short * *)((u8 *)pipe_frame + 0x3C)) + 0x1e;
      } while (iVar4 != 0);
    }
    pipe_r0 = ((s32 (*)())((s32 (*)())0x06015650))();
    uVar6 = pipe_r0;
  }
  return uVar6;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-08: X1BTL227 ---- */
extern void s2_btl227_0605F0C4(void);
extern void s2_btl227_06061108(int param_1,gh_undefined4 param_2,int param_3,int param_4);
/* X1BTL227 0x0605F0C4: LIB, 2 files */
/* halfwords: a variable of its own (in X1CHIKA not 0x10 past s2s_btl227_060652F0) */
LIBSYM(X1BTL227, 0x06065300) extern u8 s2s_btl227_06065300[];
LIB(X1BTL227, 0x0605F0C4) void s2_btl227_0605F0C4(void)
{
  u32 pipe_frame[19];   /* 76 bytes, as the prologue sets it */
  int iVar1;
  int iVar2;
  char *pcVar3;
  short sVar4;
  gh_dword a0;
  int *piVar5;
  gh_ushort *puVar6;
  int *piVar7;
  short *psVar8;
  
  ((s32 (*)())(&s2_btl227_0605F640))();
  (*(int *)((u8 *)pipe_frame + 0x20)) = *(short *)((*(volatile u32 *)((u32)((u32)&s2s_btl227_060650A8))) + 0x10) * 0x20000;
  iVar1 = s1st_slAtan((*(volatile u32 *)0x06023AE8) - (*(volatile u32 *)0x06023AD8),(*(volatile u32 *)0x06023AE0) - (*(volatile u32 *)0x06023AD0));
  (*(int *)((u8 *)pipe_frame + 0x1C)) = (int)(short)iVar1;
  iVar1 = 0;
  pcVar3 = ((char *)((u8 *)pipe_frame + 0x14));
  sVar4 = 0;
  do {
    *pcVar3 = (gh_ushort)((sVar4 - (short)(*(int *)((u8 *)pipe_frame + 0x1C))) + 0x4cccU) < 0x9999;
    sVar4 = sVar4 + 0x2000;
    iVar1 = iVar1 + 1;
    pcVar3 = pcVar3 + 1;
  } while (iVar1 < 8);
  ((s32 (*)())0x06015620)();
  ((s32 (*)())0x06009ADC)((int)*(short *)((*(volatile u32 *)((u32)((u32)&s2s_btl227_060650A8))) + 0x30));
  piVar5 = (*(volatile u32 *)((u32)((u32)&s2s_btl227_060650A4)));
  if ((*(volatile u32 *)((u32)((u32)&s2s_btl227_060650A4))) < 0x6000000) {
    piVar5 = (int *)((gh_uint)(*(volatile u32 *)((u32)((u32)&s2s_btl227_060650A4))) | 0x20000000);
  }
  (*(int *)((u8 *)pipe_frame + 0x24)) = (*(volatile s16 *)((u32)((u32)&s2s_btl227_06065300))) * -0x10000;
  (*(int *)((u8 *)pipe_frame + 0x28)) = (*(volatile s16 *)((u32)((u32)&s2s_btl227_06065300 + 0x44))) * -0x10000;
  (*(int *)((u8 *)pipe_frame + 0x2C)) = (*(volatile s16 *)((u32)((u32)&s2s_btl227_06065300 + 0x8))) * -0x10000;
  (*(int *)((u8 *)pipe_frame + 0x30)) = (*(volatile s16 *)((u32)((u32)&s2s_btl227_06065300 + 0xA))) * -0x10000;
  iVar1 = (int)(*(volatile s16 *)((u32)((u32)&s2s_btl227_060650A0)));
  if (iVar1 != 0) {
    (*(short * *)((u8 *)pipe_frame + 0x34)) = &(*(short *)((u8 *)pipe_frame + 0xE));
    puVar6 = (gh_ushort *)((int)piVar5 + 0x3a);
    (*(gh_undefined2 * *)((u8 *)pipe_frame + 0x38)) = (gh_undefined2 *)((int)piVar5 + 0x2a);
    (*(int * *)((u8 *)pipe_frame + 0x3C)) = piVar5 + 10;
    (*(gh_undefined2 * *)((u8 *)pipe_frame + 0x40)) = (gh_undefined2 *)((int)piVar5 + 0x26);
    psVar8 = (short *)((int)piVar5 + 0x22);
    piVar7 = piVar5 + 9;
    (*(int * *)((u8 *)pipe_frame + 0x44)) = piVar5 + 8;
    do {
      (*(int *)((u8 *)pipe_frame + 0x0)) = (int)*(short *)(*(int * *)((u8 *)pipe_frame + 0x44)) << 0x10;
      (*(int *)((u8 *)pipe_frame + 0x4)) = (int)*psVar8 << 0x10;
      (*(int *)((u8 *)pipe_frame + 0x8)) = (int)*(short *)piVar7 << 0x10;
      if ((0 < *piVar5) &&
         (((*(volatile s8 *)((u32)((u32)&s2s_btl227_06065300 + 0x48))) != '\x01' ||
          (((((*(int *)((u8 *)pipe_frame + 0x0)) <= (*(int *)((u8 *)pipe_frame + 0x24)) && ((*(int *)((u8 *)pipe_frame + 0x8)) <= (*(int *)((u8 *)pipe_frame + 0x28)))) && ((*(int *)((u8 *)pipe_frame + 0x2C)) <= (*(int *)((u8 *)pipe_frame + 0x0)))) &&
           ((*(int *)((u8 *)pipe_frame + 0x30)) <= (*(int *)((u8 *)pipe_frame + 0x8)))))))) {
        (*(gh_undefined2 *)((u8 *)pipe_frame + 0xC)) = *(*(gh_undefined2 * *)((u8 *)pipe_frame + 0x40));
        *(*(short * *)((u8 *)pipe_frame + 0x34)) = *(short *)(*(int * *)((u8 *)pipe_frame + 0x3C));
        (*(gh_undefined2 *)((u8 *)pipe_frame + 0x10)) = *(*(gh_undefined2 * *)((u8 *)pipe_frame + 0x38));
        if ((*(int *)((u8 *)pipe_frame + 0x8)) < (*(volatile s16 *)((u32)((u32)&s2s_btl227_060652F0))) * -0x10000) {
          a0 = ((u32)((u32)&s2s_btl227_06065280));
        }
        else {
          a0 = ((u32)((u32)&s2s_btl227_060652B0));
        }
        ((s32 (*)())FN1ST(0x0600CC60))(a0);
        ((s32 (*)())0x06009ADC)((int)*(short *)((*(volatile u32 *)((u32)((u32)&s2s_btl227_060650A8))) + 0x30));
        iVar2 = ((s32 (*)())FN1ST(0x0600C91C))((int)&(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x20)));
        if (-1 < iVar2) {
          if ((*puVar6 & 8) != 0) {
            *(*(short * *)((u8 *)pipe_frame + 0x34)) = *(*(short * *)((u8 *)pipe_frame + 0x34)) + (short)(*(int *)((u8 *)pipe_frame + 0x1C));
          }
          (*(int *)((u8 *)pipe_frame + 0x48)) = iVar2;
          ((s32 (*)())((u32)&s2s_btl227_0605F05C))(&(*(int *)((u8 *)pipe_frame + 0x0)),piVar5 + 0xb,&(*(gh_undefined2 *)((u8 *)pipe_frame + 0xC)));
          iVar2 = (*(int *)((u8 *)pipe_frame + 0x48));
          iVar2 = iVar2 >> 23;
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
      psVar8 = psVar8 + 0x1e;
      piVar7 = piVar7 + 0xf;
      (*(gh_undefined2 * *)((u8 *)pipe_frame + 0x38)) = (*(gh_undefined2 * *)((u8 *)pipe_frame + 0x38)) + 0x1e;
      (*(int * *)((u8 *)pipe_frame + 0x3C)) = (*(int * *)((u8 *)pipe_frame + 0x3C)) + 0xf;
      piVar5 = piVar5 + 0xf;
      (*(gh_undefined2 * *)((u8 *)pipe_frame + 0x40)) = (*(gh_undefined2 * *)((u8 *)pipe_frame + 0x40)) + 0x1e;
      (*(int * *)((u8 *)pipe_frame + 0x44)) = (*(int * *)((u8 *)pipe_frame + 0x44)) + 0xf;
    } while (iVar1 != 0);
  }
  ((s32 (*)())0x06015650)();
  return;
}

/* X1BTL227 0x06061108: LIB, 10 files */
LIBSYM(X1BTL227, 0x06060BB4) extern u8 s2s_btl227_06060BB4[];
LIB(X1BTL227, 0x06061108) void s2_btl227_06061108(int param_1,gh_undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  int iVar2;

  iVar1 = ((s32 (*)())((u32)&s2s_btl227_06060BB4))(param_1);
  iVar2 = s1st_rand_n(2);
  iVar2 = iVar1 * 2 + iVar2;
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x012_monster(param_1,(u8)*(u8 *)((*(volatile u32 *)0x0602A054) + 0x100));
  (*(volatile u32 *)0x06023B04) = iVar2 + 0x988;
  x012_e19(param_1,0x80);
  x002_cutscene_end();
  asm volatile("");
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-08: X1AT_BTL ---- */
extern gh_undefined4 s2_at_btl_0605F7D8(void);
extern void s2_at_btl_06060928(void);
/* X1AT_BTL 0x0605F7D8: LIB, 2 files */
LIBSYM(X1AT_BTL, 0x0605F7C0) extern u8 s2s_at_btl_0605F7C0[];
LIBSYM(X1AT_BTL, 0x06062878) extern u8 s2s_at_btl_06062878[];
LIBSYM(X1AT_BTL, 0x06062A44) extern u8 s2s_at_btl_06062A44[];
LIBSYM(X1AT_BTL, 0x06062B34) extern u8 s2s_at_btl_06062B34[];
LIBSYM(X1AT_BTL, 0x060637C0) extern u8 s2s_at_btl_060637C0[];
LIB(X1AT_BTL, 0x0605F7D8) gh_undefined4 s2_at_btl_0605F7D8(void)
{
  int iVar1;
  gh_undefined4 uVar2;
  
  (*(char *volatile *)((u32)((u32)&s2s_at_btl_06064110))) = (char *)*(*(u32 *volatile *)0x00290000);
  if ((((int)*(*(char *volatile *)((u32)((u32)&s2s_at_btl_06064110))) & 2U) == 0) || (((int)*(*(char *volatile *)((u32)((u32)&s2s_at_btl_06064110))) & 0x80U) != 0)) {
    (*(volatile u32 *)((u32)((u32)&s2s_at_btl_06063A70))) = 0x29210c;
    (*(volatile u16 *)((u32)((u32)&s2s_at_btl_060637C0))) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)((u32)((u32)&s2s_at_btl_06063A70))) = 0x60a000c;
    (*(volatile u16 *)((u32)((u32)&s2s_at_btl_060637C0))) = (*(volatile s16 *)0x060A0008);
  }
  s2s_at_btl_0606025C();
  iVar1 = x005_obj_alloc();
  (*(volatile u32 *)((u32)((u32)&s2s_at_btl_060641E0))) = iVar1;
  if (iVar1 == 0) {
    s1st_debug_print(((u32)((u32)&s2s_at_btl_0605F7C0)),0x18,0x18);
  }
  else {
    *(gh_undefined4 *)(iVar1 + 0x58) = 0;
    *(gh_undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = (*(volatile u32 *)((u32)((u32)&s2s_at_btl_060641E0)));
    *(gh_dword *)((*(volatile u32 *)((u32)((u32)&s2s_at_btl_060641E0))) + 0xc) = 0x4c00000;
    *(gh_undefined4 *)(iVar1 + 0x10) = 0;
    *(gh_dword *)(iVar1 + 0x14) = 0xc80000;
    *(gh_dword *)(iVar1 + 0x3c) = 0x80000000;
    *(gh_dword *)(iVar1 + 0x40) = 0x80000000;
    *(gh_dword *)(iVar1 + 0x3c) = 0x80000000;
    *(gh_undefined4 *)(iVar1 + 0x28) = 0;
    *(gh_undefined4 *)(iVar1 + 0x2c) = 0;
    *(gh_undefined4 *)(iVar1 + 0x30) = 0;
    *(gh_dword *)(iVar1 + 0x1c) = 0x10000;
    *(gh_dword *)(iVar1 + 0x20) = 0x10000;
    *(gh_dword *)(iVar1 + 0x24) = 0x10000;
    x005_obj_set_script(iVar1,((u32)((u32)&s2s_at_btl_06062B58 + 0xC)));
  }
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x04') {
    ((s32 (*)())(&s2_at_btl_060602DC))(((u32)((u32)&s2s_at_btl_06062A44)));
    uVar2 = ((s32 (*)())((s32 (*)())0x06043D24))(((u32)((u32)&s2s_at_btl_06062B34)));
    iVar1 = (*(volatile u32 *)((u32)((u32)&s2s_at_btl_060641E0)));
    (*(volatile u16 *)((u32)((u32)&s2s_at_btl_060641EC))) = 0xec78;
    (*(volatile u32 *)((u32)((u32)&s2s_at_btl_060641E4))) = 0;
    *(gh_undefined4 *)((*(volatile u32 *)((u32)((u32)&s2s_at_btl_060641E0))) + 0xc) = 0;
    *(gh_undefined4 *)(iVar1 + 0x14) = 0;
  }
  else {
    ((s32 (*)())(&s2_at_btl_060602DC))(((u32)((u32)&s2s_at_btl_06062878)));
    uVar2 = ((s32 (*)())((s32 (*)())0x06043D24))(((u32)((u32)&s2s_at_btl_06062B34)));
    (*(volatile u16 *)((u32)((u32)&s2s_at_btl_060641EC))) = 0x2a8;
    (*(volatile u32 *)((u32)((u32)&s2s_at_btl_060641E4))) = 0;
  }
  return uVar2;
}

/* X1AT_BTL 0x06060928: LIB, 2 files */
LIBSYM(X1AT_BTL, 0x060637C0) extern u8 s2s_at_btl_060637C0[];
LIB(X1AT_BTL, 0x06060928) void s2_at_btl_06060928(void)
{
  u32 pipe_frame[18];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  char *pcVar3;
  short sVar4;
  gh_dword a0;
  int *piVar5;
  gh_ushort *puVar6;
  int *piVar7;
  int *piVar8;
  short *psVar9;
  
  ((s32 (*)())(&s2_at_btl_06060E70))();
  (*(int *)((u8 *)pipe_frame + 0x20)) = *(short *)((*(volatile u32 *)((u32)((u32)&s2s_at_btl_06064110))) + 0x10) * 0x20000;
  iVar1 = s1st_slAtan((*(volatile u32 *)0x06023AE8) - (*(volatile u32 *)0x06023AD8),(*(volatile u32 *)0x06023AE0) - (*(volatile u32 *)0x06023AD0));
  (*(int *)((u8 *)pipe_frame + 0x1C)) = (int)(short)iVar1;
  iVar1 = 0;
  pcVar3 = ((char *)((u8 *)pipe_frame + 0x14));
  sVar4 = 0;
  do {
    *pcVar3 = (gh_ushort)((sVar4 - (short)(*(int *)((u8 *)pipe_frame + 0x1C))) + 0x4cccU) < 0x9999;
    sVar4 = sVar4 + 0x2000;
    iVar1 = iVar1 + 1;
    pcVar3 = pcVar3 + 1;
  } while (iVar1 < 8);
  ((s32 (*)())0x06015620)();
  ((s32 (*)())0x06009ADC)((int)*(short *)((*(volatile u32 *)((u32)((u32)&s2s_at_btl_06064110))) + 0x30));
  piVar5 = (*(volatile u32 *)((u32)((u32)&s2s_at_btl_06063A70)));
  if ((*(volatile u32 *)((u32)((u32)&s2s_at_btl_06063A70))) < 0x6000000) {
    piVar5 = (int *)((gh_uint)(*(volatile u32 *)((u32)((u32)&s2s_at_btl_06063A70))) | 0x20000000);
  }
  (*(int *)((u8 *)pipe_frame + 0x24)) = (*(volatile s16 *)((u32)((u32)&s2s_at_btl_06064120 + 0x4))) * -0x10000;
  (*(int *)((u8 *)pipe_frame + 0x28)) = (*(volatile s16 *)((u32)((u32)&s2s_at_btl_06064160 + 0x4))) * -0x10000;
  (*(int *)((u8 *)pipe_frame + 0x2C)) = (*(volatile s16 *)((u32)((u32)&s2s_at_btl_06064120 + 0xC))) * -0x10000;
  (*(int *)((u8 *)pipe_frame + 0x30)) = (*(volatile s16 *)((u32)((u32)&s2s_at_btl_06064120 + 0xE))) * -0x10000;
  iVar1 = (int)(*(volatile s16 *)((u32)((u32)&s2s_at_btl_060637C0)));
  if (iVar1 != 0) {
    (*(short * *)((u8 *)pipe_frame + 0x34)) = &(*(short *)((u8 *)pipe_frame + 0xE));
    puVar6 = (gh_ushort *)((int)piVar5 + 0x3a);
    (*(gh_undefined2 * *)((u8 *)pipe_frame + 0x38)) = (gh_undefined2 *)((int)piVar5 + 0x2a);
    (*(int * *)((u8 *)pipe_frame + 0x3C)) = piVar5 + 10;
    (*(gh_undefined2 * *)((u8 *)pipe_frame + 0x40)) = (gh_undefined2 *)((int)piVar5 + 0x26);
    psVar9 = (short *)((int)piVar5 + 0x22);
    piVar8 = piVar5 + 9;
    piVar7 = piVar5 + 8;
    do {
      (*(int *)((u8 *)pipe_frame + 0x0)) = (int)*(short *)piVar7 << 0x10;
      (*(int *)((u8 *)pipe_frame + 0x4)) = (int)*psVar9 << 0x10;
      (*(int *)((u8 *)pipe_frame + 0x8)) = (int)*(short *)piVar8 << 0x10;
      if ((0 < *piVar5) &&
         (((*(volatile s8 *)((u32)((u32)&s2s_at_btl_06064168))) != '\x01' ||
          (((((*(int *)((u8 *)pipe_frame + 0x0)) <= (*(int *)((u8 *)pipe_frame + 0x24)) && ((*(int *)((u8 *)pipe_frame + 0x8)) <= (*(int *)((u8 *)pipe_frame + 0x28)))) && ((*(int *)((u8 *)pipe_frame + 0x2C)) <= (*(int *)((u8 *)pipe_frame + 0x0)))) &&
           ((*(int *)((u8 *)pipe_frame + 0x30)) <= (*(int *)((u8 *)pipe_frame + 0x8)))))))) {
        (*(gh_undefined2 *)((u8 *)pipe_frame + 0xC)) = *(*(gh_undefined2 * *)((u8 *)pipe_frame + 0x40));
        *(*(short * *)((u8 *)pipe_frame + 0x34)) = *(short *)(*(int * *)((u8 *)pipe_frame + 0x3C));
        (*(gh_undefined2 *)((u8 *)pipe_frame + 0x10)) = *(*(gh_undefined2 * *)((u8 *)pipe_frame + 0x38));
        if ((*(volatile s16 *)((u32)((u32)&s2s_at_btl_060641EC))) * -0x10000 < (*(int *)((u8 *)pipe_frame + 0x0))) {
          a0 = ((u32)((u32)&s2s_at_btl_06064180));
        }
        else {
          a0 = ((u32)((u32)&s2s_at_btl_060641B0));
        }
        ((s32 (*)())FN1ST(0x0600CC60))(a0);
        ((s32 (*)())0x06009ADC)((int)*(short *)((*(volatile u32 *)((u32)((u32)&s2s_at_btl_06064110))) + 0x30));
        iVar2 = ((s32 (*)())FN1ST(0x0600C91C))((int)&(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x20)));
        if (-1 < iVar2) {
          if ((*puVar6 & 8) != 0) {
            *(*(short * *)((u8 *)pipe_frame + 0x34)) = *(*(short * *)((u8 *)pipe_frame + 0x34)) + (short)(*(int *)((u8 *)pipe_frame + 0x1C));
          }
          (*(int *)((u8 *)pipe_frame + 0x44)) = iVar2;
          ((s32 (*)())((u32)&s2s_at_btl_060608C0))(&(*(int *)((u8 *)pipe_frame + 0x0)),piVar5 + 0xb,&(*(gh_undefined2 *)((u8 *)pipe_frame + 0xC)));
          iVar2 = (*(int *)((u8 *)pipe_frame + 0x44));
          iVar2 = iVar2 / 0x800000;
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
      piVar5 = piVar5 + 0xf;
      (*(gh_undefined2 * *)((u8 *)pipe_frame + 0x38)) = (*(gh_undefined2 * *)((u8 *)pipe_frame + 0x38)) + 0x1e;
      (*(int * *)((u8 *)pipe_frame + 0x3C)) = (*(int * *)((u8 *)pipe_frame + 0x3C)) + 0xf;
      (*(gh_undefined2 * *)((u8 *)pipe_frame + 0x40)) = (*(gh_undefined2 * *)((u8 *)pipe_frame + 0x40)) + 0x1e;
    } while (iVar1 != 0);
  }
  ((s32 (*)())0x06015650)();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: X1BTL208 ---- */
extern void s2_btl208_0605E624(void);
extern void s2_btl208_0605E82C(void);
extern void s2_btl208_0606199C(void);
extern void s2_btl208_06061C0C(void);
/* X1BTL208 0x0605E624: LIB, 2 files */
LIBSYM(X1BTL208, 0x0605F5AC) extern u8 s2s_btl208_0605F5AC[];
LIBSYM(X1BTL208, 0x0605F62C) extern u8 s2s_btl208_0605F62C[];
LIBSYM(X1BTL208, 0x0605FC70) extern u8 s2s_btl208_0605FC70[];
LIBSYM(X1BTL208, 0x06060074) extern u8 s2s_btl208_06060074[];
LIBSYM(X1BTL208, 0x06061D70) extern u8 s2s_btl208_06061D70[];
LIBSYM(X1BTL208, 0x06061D84) extern u8 s2s_btl208_06061D84[];
LIBSYM(X1BTL208, 0x06065370) extern u8 s2s_btl208_06065370[];
LIBSYM(X1BTL208, 0x06065374) extern u8 s2s_btl208_06065374[];
LIBSYM(X1BTL208, 0x06065378) extern u8 s2s_btl208_06065378[];
LIB(X1BTL208, 0x0605E624) void s2_btl208_0605E624(void)
{
  gh_undefined4 uVar1;
  
  (*(char *volatile *)((u32)((u32)&s2s_btl208_06065378))) = (char *)*(*(u32 *volatile *)0x00290000);
  if ((((int)*(*(char *volatile *)((u32)((u32)&s2s_btl208_06065378))) & 2U) == 0) || (((int)*(*(char *volatile *)((u32)((u32)&s2s_btl208_06065378))) & 0x80U) != 0)) {
    (*(volatile u32 *)((u32)((u32)&s2s_btl208_06065374))) = 0x29210c;
    (*(volatile u16 *)((u32)((u32)&s2s_btl208_06065370))) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)((u32)((u32)&s2s_btl208_06065374))) = 0x60a000c;
    (*(volatile u16 *)((u32)((u32)&s2s_btl208_06065370))) = (*(volatile s16 *)0x060A0008);
  }
  ((s32 (*)())((u32)&s2s_btl208_0605F5AC))();
  ((s32 (*)())((u32)&s2s_btl208_0605F62C))(((u32)((u32)&s2s_btl208_06061D70)));
  ((s32 (*)())((u32)&s2s_btl208_0605FC70))();
  ((s32 (*)())((u32)&s2s_btl208_06060074))();
  ((s32 (*)())0x06043D24)(((u32)((u32)&s2s_btl208_06061D84)));
  uVar1 = ((s32 (*)())(&s2_btl208_0605EAD0))();
  return;
}

/* X1BTL208 0x0605E82C: LIB, 2 files */
LIBSYM(X1BTL208, 0x0605E708) extern u8 s2s_btl208_0605E708[];
LIBSYM(X1BTL208, 0x0605E7C4) extern u8 s2s_btl208_0605E7C4[];
LIBSYM(X1BTL208, 0x06061D94) extern u8 s2s_btl208_06061D94[];
LIBSYM(X1BTL208, 0x06065370) extern u8 s2s_btl208_06065370[];
LIBSYM(X1BTL208, 0x06065374) extern u8 s2s_btl208_06065374[];
LIBSYM(X1BTL208, 0x06065378) extern u8 s2s_btl208_06065378[];
LIB(X1BTL208, 0x0605E82C) void s2_btl208_0605E82C(void)
{
  u32 pipe_frame[13];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  char *pcVar3;
  short sVar4;
  int *piVar5;
  gh_ushort *puVar6;
  int *piVar7;
  int *piVar8;
  short *psVar9;
  
  (*(int *)((u8 *)pipe_frame + 0x20)) = *(short *)((*(volatile u32 *)((u32)((u32)&s2s_btl208_06065378))) + 0x10) * 0x20000;
  iVar1 = s1st_slAtan((*(volatile u32 *)0x06023AE8) - (*(volatile u32 *)0x06023AD8),(*(volatile u32 *)0x06023AE0) - (*(volatile u32 *)0x06023AD0));
  (*(int *)((u8 *)pipe_frame + 0x1C)) = (int)(short)iVar1;
  iVar1 = 0;
  pcVar3 = ((char *)((u8 *)pipe_frame + 0x14));
  sVar4 = 0;
  do {
    *pcVar3 = (gh_ushort)((sVar4 - (short)(*(int *)((u8 *)pipe_frame + 0x1C))) + 0x4cccU) < 0x9999;
    sVar4 = sVar4 + 0x2000;
    iVar1 = iVar1 + 1;
    pcVar3 = pcVar3 + 1;
  } while (iVar1 < 8);
  ((s32 (*)())0x06015620)();
  ((s32 (*)())0x0601568A)(0);
  s1st_slLookAt(0x6023ae0,0x6023ad0,(int)(*(volatile s16 *)0x06023A1C));
  ((s32 (*)())FN1ST(0x0600A274))(((u32)((u32)&s2s_btl208_06065638 + 0x8)));
  ((s32 (*)())0x06015650)();
  ((s32 (*)())0x06015620)();
  ((s32 (*)())0x06009ADC)((int)*(short *)((*(volatile u32 *)((u32)((u32)&s2s_btl208_06065378))) + 0x30));
  piVar5 = (*(volatile u32 *)((u32)((u32)&s2s_btl208_06065374)));
  if ((*(volatile u32 *)((u32)((u32)&s2s_btl208_06065374))) < 0x6000000) {
    piVar5 = (int *)((gh_uint)(*(volatile u32 *)((u32)((u32)&s2s_btl208_06065374))) | 0x20000000);
  }
  iVar1 = (int)(*(volatile s16 *)((u32)((u32)&s2s_btl208_06065370)));
  if (iVar1 != 0) {
    (*(short * *)((u8 *)pipe_frame + 0x24)) = &(*(short *)((u8 *)pipe_frame + 0xE));
    puVar6 = (gh_ushort *)((int)piVar5 + 0x3a);
    (*(gh_undefined2 * *)((u8 *)pipe_frame + 0x28)) = (gh_undefined2 *)((int)piVar5 + 0x2a);
    (*(int * *)((u8 *)pipe_frame + 0x2C)) = piVar5 + 10;
    (*(gh_undefined2 * *)((u8 *)pipe_frame + 0x30)) = (gh_undefined2 *)((int)piVar5 + 0x26);
    psVar9 = (short *)((int)piVar5 + 0x22);
    piVar8 = piVar5 + 9;
    piVar7 = piVar5 + 8;
    do {
      (*(int *)((u8 *)pipe_frame + 0x0)) = (int)*(short *)piVar7 << 0x10;
      (*(int *)((u8 *)pipe_frame + 0x4)) = (int)*psVar9 << 0x10;
      (*(int *)((u8 *)pipe_frame + 0x8)) = (int)*(short *)piVar8 << 0x10;
      if (0 < *piVar5) {
        (*(gh_undefined2 *)((u8 *)pipe_frame + 0xC)) = *(*(gh_undefined2 * *)((u8 *)pipe_frame + 0x30));
        *(*(short * *)((u8 *)pipe_frame + 0x24)) = *(short *)(*(int * *)((u8 *)pipe_frame + 0x2C));
        (*(gh_undefined2 *)((u8 *)pipe_frame + 0x10)) = *(*(gh_undefined2 * *)((u8 *)pipe_frame + 0x28));
        ((s32 (*)())FN1ST(0x0600CC60))(((u32)((u32)&s2s_btl208_06065638 + 0x8)));
        iVar2 = ((s32 (*)())((u32)&s2s_btl208_0605E708))((s16)((int)(short)((*(volatile s16 *)((u32)((u32)&s2s_btl208_06065370))) - (short)iVar1)),((u32)((u32)&s2s_btl208_06061D94)));
        if (iVar2 == 1) {
          iVar2 = (*(volatile s32 *)((u32)((u32)&s2s_btl208_06065670)));
          if ((*(volatile s32 *)((u32)((u32)&s2s_btl208_06065670))) < 0) {
            iVar2 = (*(volatile s32 *)((u32)((u32)&s2s_btl208_06065670))) + 7;
          }
          ((s32 (*)())0x06016CE6)(iVar2 >> 3);
        }
        else {
          ((s32 (*)())0x06016D00)();
        }
        ((s32 (*)())0x06009ADC)((int)*(short *)((*(volatile u32 *)((u32)((u32)&s2s_btl208_06065378))) + 0x30));
        iVar2 = ((s32 (*)())FN1ST(0x0600C91C))((int)&(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x20)));
        if (-1 < iVar2) {
          if ((*puVar6 & 8) != 0) {
            *(*(short * *)((u8 *)pipe_frame + 0x24)) = *(*(short * *)((u8 *)pipe_frame + 0x24)) + (short)(*(int *)((u8 *)pipe_frame + 0x1C));
          }
          ((s32 (*)())((u32)&s2s_btl208_0605E7C4))(&(*(int *)((u8 *)pipe_frame + 0x0)),piVar5 + 0xb,&(*(gh_undefined2 *)((u8 *)pipe_frame + 0xC)));
          iVar2 = iVar2 >> 23;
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
      (*(gh_undefined2 * *)((u8 *)pipe_frame + 0x28)) = (*(gh_undefined2 * *)((u8 *)pipe_frame + 0x28)) + 0x1e;
      piVar5 = piVar5 + 0xf;
      (*(int * *)((u8 *)pipe_frame + 0x2C)) = (*(int * *)((u8 *)pipe_frame + 0x2C)) + 0xf;
      (*(gh_undefined2 * *)((u8 *)pipe_frame + 0x30)) = (*(gh_undefined2 * *)((u8 *)pipe_frame + 0x30)) + 0x1e;
    } while (iVar1 != 0);
  }
  ((s32 (*)())0x06015650)();
  return;
}

/* X1BTL208 0x0606199C: LIB, 2 files */
LIBSYM(X1BTL208, 0x06065304) extern u8 s2s_btl208_06065304[];
LIBSYM(X1BTL208, 0x06066960) extern u8 s2s_btl208_06066960[];
LIB(X1BTL208, 0x0606199C) void s2_btl208_0606199C(void)
{
  int iVar1;
  gh_uint uVar2;
  int iVar3;
  int iVar4;
  
  iVar1 = s1st_slAtan((*(volatile u32 *)0x06023AE0) - (*(volatile u32 *)0x06023AD0),(*(volatile u32 *)0x06023AE8) - (*(volatile u32 *)0x06023AD8));
  uVar2 = -iVar1 & 0xffff;
  iVar1 = (int)uVar2 / 0x80;
  iVar3 = iVar1;
  if (iVar3 < 0) {
    iVar3 = iVar3 + 0x3f;
  }
  iVar1 = iVar1 - (iVar3 / 0x40) * 0x40;
  iVar4 = 0x20;
  if (iVar1 < 0x21) {
    iVar3 = 0;
  }
  else {
    iVar4 = 0x40 - iVar1;
    iVar3 = 0x20 - iVar4;
  }
  (*(volatile u32 *)((u32)((u32)&s2s_btl208_06065304 + 0x4))) = ((s32 (*)())FN1ST(0x06013BEC))(0x1f);
  (*(volatile u32 *)((u32)((u32)&s2s_btl208_06065304))) = ((s32 (*)())FN1ST(0x06013BEC))(0x1e);
  (*(volatile u32 *)((u32)((u32)&s2s_btl208_06065304))) = iVar1 * 0x40 + (*(volatile u32 *)((u32)((u32)&s2s_btl208_06065304)));
  (*(volatile u32 *)((u32)((u32)&s2s_btl208_06065304 + 0x8))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s2s_btl208_06066960)))));
  (*(volatile u32 *)((u32)((u32)&s2s_btl208_06065304 + 0xC))) = iVar4 * 0x20;
  (*(volatile u32 *)((u32)((u32)&s2s_btl208_06065304 + 0x14))) = 0;
  (*(volatile u32 *)((u32)((u32)&s2s_btl208_06065304 + 0x10))) = 1;
  (*(volatile u32 *)((u32)((u32)&s2s_btl208_06065304 + 0x1C))) = ((s32 (*)())FN1ST(0x06013BEC))(0x1f);
  (*(volatile u32 *)((u32)((u32)&s2s_btl208_06065304 + 0x1C))) = (*(volatile u32 *)((u32)((u32)&s2s_btl208_06065304 + 0x1C))) + iVar4 * 0x40;
  (*(volatile u32 *)((u32)((u32)&s2s_btl208_06065304 + 0x18))) = ((s32 (*)())FN1ST(0x06013BEC))(0x1e);
  (*(volatile u32 *)((u32)((u32)&s2s_btl208_06065304 + 0x20))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s2s_btl208_06066960)))));
  (*(volatile u32 *)((u32)((u32)&s2s_btl208_06065304 + 0x20))) = (*(volatile u32 *)((u32)((u32)&s2s_btl208_06065304 + 0x20))) + iVar4 * 0x40;
  (*(volatile u32 *)((u32)((u32)&s2s_btl208_06065304 + 0x24))) = iVar3 * 0x20;
  (*(volatile u32 *)((u32)((u32)&s2s_btl208_06065304 + 0x2C))) = 0;
  (*(volatile u32 *)((u32)((u32)&s2s_btl208_06065304 + 0x28))) = 1;
  uVar2 = s1st_slAtan((*(volatile u32 *)0x06023AE0) - (*(volatile u32 *)0x06023AD0),(*(volatile u32 *)0x06023AE8) - (*(volatile u32 *)0x06023AD8));
  uVar2 = uVar2 & 0xffff;
  iVar1 = (int)uVar2 / 0x100;
  iVar3 = iVar1;
  if (iVar3 < 0) {
    iVar3 = iVar3 + 0x3f;
  }
  iVar4 = 0x20;
  iVar1 = iVar1 - (iVar3 / 0x40) * 0x40;
  iVar3 = 0x20;
  if (iVar4 < iVar1) {
    iVar3 = 0x40 - iVar1;
    iVar4 = 0x20 - iVar3;
  }
  else {
    iVar4 = 0;
  }
  (*(volatile u32 *)((u32)((u32)&s2s_btl208_06065304 + 0x30))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s2s_btl208_06066960)))));
  (*(volatile u32 *)((u32)((u32)&s2s_btl208_06065304 + 0x34))) = ((s32 (*)())FN1ST(0x06013BEC))(0x1e);
  (*(volatile u32 *)((u32)((u32)&s2s_btl208_06065304 + 0x34))) = iVar1 * 0x40 + (*(volatile u32 *)((u32)((u32)&s2s_btl208_06065304 + 0x34)));
  (*(volatile u32 *)((u32)((u32)&s2s_btl208_06065304 + 0x38))) = ((s32 (*)())FN1ST(0x06013BEC))(0x1d);
  (*(volatile u32 *)((u32)((u32)&s2s_btl208_06065304 + 0x3C))) = iVar3 * 0x20;
  (*(volatile u32 *)((u32)((u32)&s2s_btl208_06065304 + 0x40))) = 2;
  (*(volatile u32 *)((u32)((u32)&s2s_btl208_06065304 + 0x44))) = 0;
  (*(volatile u32 *)((u32)((u32)&s2s_btl208_06065304 + 0x48))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s2s_btl208_06066960)))));
  (*(volatile u32 *)((u32)((u32)&s2s_btl208_06065304 + 0x48))) = (*(volatile u32 *)((u32)((u32)&s2s_btl208_06065304 + 0x48))) + iVar3 * 0x40;
  (*(volatile u32 *)((u32)((u32)&s2s_btl208_06065304 + 0x4C))) = ((s32 (*)())FN1ST(0x06013BEC))(0x1e);
  iVar1 = ((s32 (*)())FN1ST(0x06013BEC))(0x1d);
  (*(volatile u32 *)((u32)((u32)&s2s_btl208_06065304 + 0x50))) = iVar1 + iVar3 * 0x40;
  (*(volatile u32 *)((u32)((u32)&s2s_btl208_06065304 + 0x54))) = iVar4 * 0x20;
  (*(volatile u32 *)((u32)((u32)&s2s_btl208_06065304 + 0x58))) = 2;
  (*(volatile u32 *)((u32)((u32)&s2s_btl208_06065304 + 0x5C))) = 0;
  return;
}

/* X1BTL208 0x06061C0C: LIB, 2 files */
LIBSYM(X1BTL208, 0x06061870) extern u8 s2s_btl208_06061870[];
LIBSYM(X1BTL208, 0x06063FB8) extern u8 s2s_btl208_06063FB8[];
LIBSYM(X1BTL208, 0x06063FE0) extern u8 s2s_btl208_06063FE0[];
LIBSYM(X1BTL208, 0x06065304) extern u8 s2s_btl208_06065304[];
LIBSYM(X1BTL208, 0x06066960) extern u8 s2s_btl208_06066960[];
LIB(X1BTL208, 0x06061C0C) void s2_btl208_06061C0C(void)
{
  gh_dword a2;
  gh_dword a1;
  int iVar1;
  gh_uint uVar2;
  
  (*(volatile u32 *)((u32)((u32)&s2s_btl208_06063FE0 + 0x30))) = ((s32 (*)())FN1ST(0x06013BEC))(0x21);
  (*(volatile u32 *)((u32)((u32)&s2s_btl208_060641A4))) = ((s32 (*)())FN1ST(0x06013BEC))(0x22);
  ((s32 (*)())FN1ST(0x06015174))(0x11,((u32)((u32)&s2s_btl208_06063FB8)),((u32)((u32)&s2s_btl208_06061870)),1);
  ((s32 (*)())FN1ST(0x060152A0))(0x22,((u32)((u32)&s2s_btl208_06063FE0)),0);
  uVar2 = 0;
  a1 = ((u32)((u32)&s2s_btl208_060651E4));
  do {
    a2 = 0;
    if (uVar2 == 0) {
      a2 = ((u32)(&s2_btl208_06061B6C));
    }
    ((s32 (*)())FN1ST(0x060152A0))(0x33,a1,a2);
    uVar2 = uVar2 + 1;
    a1 = a1 + 0x18;
  } while (uVar2 < 3);
  ((s32 (*)())FN1ST(0x06015174))(0x33,((u32)((u32)&s2s_btl208_06065304)),((u32)(&s2_btl208_0606199C)),2);
  uVar2 = 1;
  iVar1 = 0x18;
  do {
    ((s32 (*)())FN1ST(0x060152A0))(0x33,iVar1 + ((u32)((u32)&s2s_btl208_06065304)),0);
    uVar2 = uVar2 + 1;
    iVar1 = iVar1 + 0x18;
  } while (uVar2 < 4);
  uVar2 = s1st_vdp1_slot_find_free();
  (*(volatile u16 *)((u32)((u32)&s2s_btl208_06066960))) = (gh_undefined2)uVar2;
  s1st_vdp1_slot_alloc((u16)(uVar2 & 0xffff),0x20,0x20,1,0,0x10);
  ((s32 (*)())(&s2_btl208_060616D8))();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: X1BTL220 ---- */
extern void s2_btl220_0605F45C(void);
/* X1BTL220 0x0605F45C: LIB, 2 files */
LIBSYM(X1BTL220, 0x0605F444) extern u8 s2s_btl220_0605F444[];
LIBSYM(X1BTL220, 0x06060808) extern u8 s2s_btl220_06060808[];
LIBSYM(X1BTL220, 0x06060888) extern u8 s2s_btl220_06060888[];
LIBSYM(X1BTL220, 0x06062634) extern u8 s2s_btl220_06062634[];
LIBSYM(X1BTL220, 0x0606276C) extern u8 s2s_btl220_0606276C[];
LIBSYM(X1BTL220, 0x06064EF0) extern u8 s2s_btl220_06064EF0[];
LIBSYM(X1BTL220, 0x060650C0) extern u8 s2s_btl220_060650C0[];
LIBSYM(X1BTL220, 0x06065570) extern u8 s2s_btl220_06065570[];
LIBSYM(X1BTL220, 0x06065574) extern u8 s2s_btl220_06065574[];
LIB(X1BTL220, 0x0605F45C) void s2_btl220_0605F45C(void)
{
  int iVar1;
  gh_undefined4 pipe_r0;
  
  (*(char *volatile *)((u32)((u32)&s2s_btl220_060650C0))) = (char *)*(*(u32 *volatile *)0x00290000);
  if ((((int)*(*(char *volatile *)((u32)((u32)&s2s_btl220_060650C0))) & 2U) == 0) || (((int)*(*(char *volatile *)((u32)((u32)&s2s_btl220_060650C0))) & 0x80U) != 0)) {
    (*(volatile u32 *)((u32)((u32)&s2s_btl220_06064EF0))) = 0x29210c;
    (*(volatile u16 *)((u32)((u32)&s2s_btl220_06064BAC + 0x54))) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)((u32)((u32)&s2s_btl220_06064EF0))) = 0x60a000c;
    (*(volatile u16 *)((u32)((u32)&s2s_btl220_06064BAC + 0x54))) = (*(volatile s16 *)0x060A0008);
  }
  ((s32 (*)())((u32)&s2s_btl220_06060808))();
  ((s32 (*)())((u32)&s2s_btl220_06060888))(((u32)((u32)&s2s_btl220_06062634)));
  ((s32 (*)())0x06043D24)(((u32)((u32)&s2s_btl220_0606276C)));
  iVar1 = x005_obj_alloc();
  (*(volatile u32 *)((u32)((u32)&s2s_btl220_06065570))) = iVar1;
  if (iVar1 == 0) {
    s1st_debug_print(((u32)((u32)&s2s_btl220_0605F444)),0x18,0x18);
  }
  else {
    *(gh_undefined4 *)(iVar1 + 0x58) = 0;
    *(gh_undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = (*(volatile u32 *)((u32)((u32)&s2s_btl220_06065570)));
    *(gh_dword *)((*(volatile u32 *)((u32)((u32)&s2s_btl220_06065570))) + 0xc) = 0xd00000;
    *(gh_dword *)(iVar1 + 0x10) = 0x400000;
    *(gh_dword *)(iVar1 + 0x14) = 0x6ce0000;
    *(gh_dword *)(iVar1 + 0x3c) = 0x80000000;
    *(gh_dword *)(iVar1 + 0x40) = 0x80000000;
    *(gh_dword *)(iVar1 + 0x3c) = 0x80000000;
    *(gh_undefined4 *)(iVar1 + 0x28) = 0;
    *(gh_undefined4 *)(iVar1 + 0x2c) = 0;
    *(gh_undefined4 *)(iVar1 + 0x30) = 0;
    *(gh_dword *)(iVar1 + 0x1c) = 0x10000;
    *(gh_dword *)(iVar1 + 0x20) = 0x10000;
    *(gh_dword *)(iVar1 + 0x24) = 0x10000;
    x005_obj_set_script(iVar1,((u32)((u32)&s2s_btl220_06063C18 + 0x3C)));
  }
  (*(volatile u16 *)((u32)((u32)&s2s_btl220_06065574))) = 2000;
  ((s32 (*)())FN1ST(0x0600DEC0))(1);
  pipe_r0 = ((s32 (*)())((s32 (*)())0x06043D48))(4);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: X1BTL222 ---- */
extern void s2_btl222_06061C78(void);
/* X1BTL222 0x06061C78: LIB, 2 files */
LIBSYM(X1BTL222, 0x06064844) extern u8 s2s_btl222_06064844[];
LIB(X1BTL222, 0x06061C78) void s2_btl222_06061C78(void)
{
  gh_uint uVar1;
  int iVar2;
  gh_dword dVar3;
  int iVar4;
  int iVar5;
  u32 *p;
  
  iVar4 = 0;
  do {
    uVar1 = s1st_vdp1_slot_find_free();
    *(short *)(iVar4 * 2 + ((u32)((u32)&s2s_btl222_06067574))) = (short)uVar1;
    s1st_vdp1_slot_alloc((u16)(uVar1 & 0xffff),0x20,0x20,1,0,0x10);
    iVar4 = iVar4 + 1;
  } while (iVar4 < 6);
  iVar4 = 0;
  dVar3 = ((u32)((u32)&s2s_btl222_06064738 + 0x28));
  iVar5 = 0;
  do {
    ((s32 (*)())FN1ST(0x06015174))(0x11,iVar5 + ((u32)((u32)&s2s_btl222_060646A0 + 0x48)),((u32)(&s2_btl222_06061828)),1);
    iVar2 = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)*(gh_undefined2 *)(iVar4 * 2 + ((u32)((u32)&s2s_btl222_06067574)))));
    *(int *)(dVar3 + 0x30) = iVar2;
    ((s32 (*)())FN1ST(0x060152A0))(0x22,dVar3,0);
    dVar3 = dVar3 + 0x3c;
    iVar4 = iVar4 + 1;
    iVar5 = iVar5 + 0x28;
  } while (iVar4 < 3);
  (*(volatile u32 *)((u32)((u32)&s2s_btl222_06064844))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s2s_btl222_06067574 + 0xA)))));
  ((s32 (*)())FN1ST(0x060152A0))(0x22,((u32)((u32)&s2s_btl222_06064738 + 0xDC)),0);
  p = (u32 *)((u32)((u32)&s2s_btl222_0606743C));
  ((s32 (*)())FN1ST(0x06015174))(0x33,((u32)((u32)&s2s_btl222_0606743C)),((u32)(&s2_btl222_06061A1C)),1);
  p[36] = ((s32 (*)())FN1ST(0x06013BEC))(0x54);
  p[37] = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s2s_btl222_06067574)))));
  p[38] = ((s32 (*)())FN1ST(0x06013BEC))(0x52);
  p[39] = 0x400;
  p[40] = 2;
  p[41] = 0;
  p[42] = ((s32 (*)())FN1ST(0x06013BEC))(0x55);
  p[43] = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s2s_btl222_06067574)))));
  p[44] = ((s32 (*)())FN1ST(0x06013BEC))(0x53);
  p[45] = 0x400;
  p[46] = 2;
  p[47] = 0;
  iVar4 = 1;
  dVar3 = ((u32)((u32)&s2s_btl222_0606743C));
  do {
    *(gh_undefined4 *)(dVar3 + 0x2c) = 0;
    ((s32 (*)())FN1ST(0x060152A0))(0x33,dVar3 + 0x18,0);
    iVar4 = iVar4 + 1;
    dVar3 = dVar3 + 0x18;
  } while (iVar4 < 8);
  ((s32 (*)())(&s2_btl222_06061694))();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: X1BTL207 ---- */
extern void s2_btl207_06060FD0(int *param_1,int param_2);
extern void s2_btl207_060611F4(int *param_1,int param_2);
extern void s2_btl207_060614B0(void);
/* X1BTL207 0x06060FD0: LIB, 5 files */
LIBSYM(X1BTL207, 0x06062F14) extern u8 s2s_btl207_06062F14[];
LIB(X1BTL207, 0x06060FD0) void s2_btl207_06060FD0(int *param_1,int param_2)
{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  gh_code *pcVar5;
  int iVar6;
  int iVar7;
  int a1;
  
  iVar6 = param_1[8];
  iVar7 = param_1[9];
  if (param_2 == 0) {
    for (iVar1 = 0; iVar1 < iVar6 * iVar7; iVar1 = iVar1 + 1) {
      iVar2 = s1st_rand16();
      *(gh_ushort *)(*param_1 + iVar1 * 4) = ((gh_ushort)iVar2 & 0x3ff) - 2000;
      *(gh_undefined2 *)(*param_1 + iVar1 * 4 + 2) = 0;
    }
    if (param_1 == (int *)((u32)((u32)&s2s_btl207_06062F14))) {
      iVar1 = 0;
      if (0 < iVar6 * iVar7) {
        do {
          iVar2 = iVar1 * 4;
          *(gh_word *)(iVar2 + param_1[5]) = 0xff;
          *(gh_word *)(param_1[5] + iVar2 + 2) = 0x200;
          if (iVar1 < iVar6) {
            *(gh_word *)(iVar2 + param_1[5]) = 0xfa;
            *(gh_undefined2 *)(param_1[5] + iVar2 + 2) = 0x10;
          }
          if (iVar6 * (iVar7 + -1) < iVar1) {
            *(gh_word *)(iVar2 + param_1[5]) = 200;
          }
          iVar1 = iVar1 + 1;
        } while (iVar1 < iVar6 * iVar7);
      }
    }
    else {
      iVar1 = 0;
      if (0 < iVar6 * iVar7) {
        do {
          iVar2 = iVar1 * 4;
          *(gh_word *)(iVar2 + param_1[5]) = 0xff;
          *(gh_undefined2 *)(param_1[5] + iVar2 + 2) = 100;
          if ((iVar1 < iVar6) || (iVar6 * (iVar7 + -1) <= iVar1)) {
            *(gh_word *)(param_1[5] + iVar2 + 2) = 0xb4;
            *(gh_word *)(iVar2 + param_1[5]) = 0xf0;
          }
          iVar1 = iVar1 + 1;
        } while (iVar1 < iVar6 * iVar7);
      }
      *(gh_undefined2 *)param_1[5] = 0;
      *(gh_undefined2 *)(param_1[5] + 2) = 0x10;
      iVar6 = iVar6 * iVar7 * 4;
      *(gh_undefined2 *)(param_1[5] + iVar6 + -4) = 0;
      *(gh_undefined2 *)(iVar6 + param_1[5] + -2) = 0x10;
    }
  }
  else if (param_1 == (int *)((u32)((u32)&s2s_btl207_06062F14))) {
    iVar7 = 0;
    do {
      iVar7 = iVar7 + 1;
      iVar1 = s1st_rand16();
      iVar2 = s1st___sdivsi3(iVar1,iVar6);
      iVar3 = s1st_rand16();
      iVar2 = (iVar1 - iVar2 * iVar6) * 4;
      *(gh_ushort *)(*param_1 + iVar2) = ((gh_ushort)iVar3 & 0x1f) * 0x40 + 0xd80;
      iVar1 = s1st_rand16();
      *(gh_ushort *)(iVar2 + *param_1 + 2) = ((gh_ushort)iVar1 & 0x1f) * 0x80 - 0x7c0;
    } while (iVar7 < 2);
  }
  else {
    pcVar5 = (gh_code *)0x6020e14;
    iVar1 = s1st___sdivsi3(0x1400,iVar6 * iVar7);
    iVar2 = (*pcVar5)(param_2,iVar1);
    iVar3 = 0;
    if (param_2 == iVar2 * iVar1) {
      do {
        iVar3 = iVar3 + 1;
        iVar1 = s1st_rand16();
        a1 = iVar6 * iVar7;
        iVar2 = s1st___sdivsi3(iVar1,a1);
        iVar4 = s1st_rand16();
        *(gh_ushort *)((iVar1 - iVar2 * a1) * 4 + *param_1 + 2) = ((gh_ushort)iVar4 & 0x1f) * 0x80 - 0x7c0
        ;
      } while (iVar3 < 2);
    }
  }
  return;
}

/* X1BTL207 0x060611F4: LIB, 5 files */
LIB(X1BTL207, 0x060611F4) void s2_btl207_060611F4(int *param_1,int param_2)
{
  /* funcdiff: --args 0x60B4400,0,0,0;0x60B4400,320,0,0;0x60B4400,1,0,0 --set 060B4400=060B5000,060B4414=060B6000,060B4420=0000000400000004 */
  /* the grid's junk pointer gives width and height far too large for a bounded run: a valid 4 by 4 grid object (vertex array, colour array, size) with the deltas for the initial pass, for a multiple of 320 and for a non-multiple */
  int iVar1;
  int iVar4;
  int w;
  int h;
  int d;
  int x;

  w = param_1[8];
  h = param_1[9];
  if (param_2 == 0) {
    for (iVar4 = 0; iVar4 < w * h; iVar4 = iVar4 + 1) {
      iVar1 = s1st_rand16();
      *(gh_ushort *)(*param_1 + iVar4 * 4) = ((gh_ushort)iVar1 & 0x3ff) - 2000;
      *(gh_undefined2 *)(*param_1 + iVar4 * 4 + 2) = 0;
    }
    iVar4 = 0;
    if (0 < w * h) {
      do {
        iVar1 = iVar4 * 4;
        iVar4 = iVar4 + 1;
        *(gh_word *)(param_1[5] + iVar1) = 0xfa;
        *(gh_word *)(param_1[5] + iVar1 + 2) = 0x17c;
      } while (iVar4 < w * h);
    }
  }
  else {
    d = s1st___sdivsi3(0x1400,w * h);
    if (param_2 - s1st___sdivsi3(param_2,d) * d == 0) {
      iVar4 = 0;
      do {
        iVar4 = iVar4 + 1;
        x = s1st_rand16();
        x = x - s1st___sdivsi3(x,w / 4) * (w / 4);
        iVar1 = x + w / 2 + (w / 4 + x) * w;
        *(gh_ushort *)(iVar1 * 4 + *param_1 + 2) = ((gh_ushort)s1st_rand16() & 0x1f) * 0x80 - 0x7c0;
      } while (iVar4 < 1);
    }
  }
  return;
}

/* X1BTL207 0x060614B0: LIB, 3 files */
LIBSYM(X1BTL207, 0x06062EC4) extern u8 s2s_btl207_06062EC4[];
LIBSYM(X1BTL207, 0x06062F3C) extern u8 s2s_btl207_06062F3C[];
LIBSYM(X1BTL207, 0x06062FE4) extern u8 s2s_btl207_06062FE4[];
LIBSYM(X1BTL207, 0x06062FF0) extern u8 s2s_btl207_06062FF0[];
LIBSYM(X1BTL207, 0x06063020) extern u8 s2s_btl207_06063020[];
LIB(X1BTL207, 0x060614B0) void s2_btl207_060614B0(void)
{
  gh_undefined2 uVar1;
  int iVar2;
  int iVar3;
  gh_undefined2 *puVar4;
  gh_dword dVar5;
  int iVar6;
  
  iVar6 = 0;
  puVar4 = (gh_undefined2 *)((u32)((u32)&s2s_btl207_06064EBC));
  do {
    iVar2 = s1st_vdp1_slot_find_free();
    *puVar4 = (short)iVar2;
    uVar1 = *puVar4;
    puVar4 = puVar4 + 1;
    s1st_vdp1_slot_alloc((u16)((int)uVar1),0x20,0x18,1,0,0x10);
    iVar6 = iVar6 + 1;
  } while (iVar6 < 6);
  (*(volatile u16 *)((u32)((u32)&s2s_btl207_06064EC0 + 0x2))) = 0x8d;
  iVar2 = 0;
  dVar5 = ((u32)((u32)&s2s_btl207_06062F3C));
  iVar6 = 0;
  do {
    if ((iVar2 == 0) || (iVar2 == 2)) {
      ((s32 (*)())FN1ST(0x06015174))(0x11,iVar6 + ((u32)((u32)&s2s_btl207_06062EC4)),((u32)(&s2_btl207_06060FD0)),1);
    }
    iVar3 = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)*(gh_undefined2 *)(iVar2 * 2 + ((u32)((u32)&s2s_btl207_06064EBC)))));
    *(int *)(dVar5 + 0x30) = iVar3;
    ((s32 (*)())FN1ST(0x06015174))(0x22,dVar5,0,1);
    dVar5 = dVar5 + 0x3c;
    iVar2 = iVar2 + 1;
    iVar6 = iVar6 + 0x28;
  } while (iVar2 < 3);
  iVar6 = 1;
  (*(volatile u32 *)((u32)((u32)&s2s_btl207_06063020))) = ((s32 (*)())FN1ST(0x06013BEC))(0x8c);
  ((s32 (*)())FN1ST(0x060152A0))(0x22,((u32)((u32)&s2s_btl207_06062FF0)),0);
  (*(volatile u32 *)((u32)((u32)&s2s_btl207_06062FE4))) = ((s32 (*)())FN1ST(0x06013BEC))(0x8e);
  ((s32 (*)())FN1ST(0x06015174))(0x33,((u32)((u32)&s2s_btl207_06064D9C)),((u32)(&s2_btl207_06061320)),1);
  dVar5 = ((u32)((u32)&s2s_btl207_06064D9C));
  do {
    *(gh_undefined4 *)(dVar5 + 0x2c) = 0;
    ((s32 (*)())FN1ST(0x060152A0))(0x33,dVar5 + 0x18,0);
    iVar6 = iVar6 + 1;
    dVar5 = dVar5 + 0x18;
  } while (iVar6 < 4);
  ((s32 (*)())(&s2_btl207_06060E04))();
  asm volatile("");
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: X1BTL214 ---- */
extern int s2_btl214_06061554(void);
/* X1BTL214 0x06061554: LIB, 6 files */
LIBSYM(X1BTL214, 0x06061608) extern u8 s2s_btl214_06061608[];
LIB(X1BTL214, 0x06061554) int s2_btl214_06061554(void)
{
  struct {
    s16 ids[74];
    u16 vals[74];
  } pipe_frame;
  gh_word wVar1;
  short sVar4;
  int iVar2;
  int iVar3;
  gh_ushort uVar5;
  int iVar6;
  int iVar7;

  sVar4 = bank_s2_force_list(1,pipe_frame.ids);
  iVar7 = (int)sVar4;
  iVar2 = s1st_rand_n(2);
  iVar6 = 0;
  if (0 < iVar7) {
    do {
      iVar3 = x002_get_unit_record((int)pipe_frame.ids[iVar6]);
      uVar5 = 0;
      if (0 < *(short *)(iVar3 + 0x82)) {
        if ((short)iVar2 == 0) {
          wVar1 = 0x85;
        }
        else {
          wVar1 = 0x86;
        }
        uVar5 = (gh_ushort)*(gh_byte *)((short)wVar1 + iVar3);
      }
      pipe_frame.vals[iVar6] = uVar5;
      iVar6 = (int)(short)((short)iVar6 + 1);
    } while (iVar6 < iVar7);
  }
  ((s32 (*)())((u32)&s2s_btl214_06061608))((s16)(iVar7),pipe_frame.ids,0,pipe_frame.vals,0);
  return (int)pipe_frame.ids[0];
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: X1BTL230 ---- */
extern gh_undefined4 s2_btl230_0605E49C(void);
extern void s2_btl230_0605E568(void);
/* X1BTL230 0x0605E49C: LIB, 7 files */
extern int s2_btl230_0605E4EC(void);
LIB(X1BTL230, 0x0605E49C) gh_undefined4 s2_btl230_0605E49C(void)
{
  /* funcdiff: --stub 0605E4EC=0 */  /* child cutscene stubbed, so only its call is compared */
  s32 (*fn)();

  if ((*(volatile s8 *)((u32)((u32)&s2s_btl230_06063A35))) == 0) {
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x18) == 0x4d) {
      x002_cutscene_begin();
      *(gh_undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
      fn = x002_cutscene_end;
    }
    else {
      fn = (s32 (*)())((s32 (*)())((u32)&s2_btl230_0605E4EC));
    }
    fn();
  }
  return 0;
}

/* X1BTL230 0x0605E568: LIB, 7 files */
LIB(X1BTL230, 0x0605E568) void s2_btl230_0605E568(void)
{
  /* funcdiff: --stub 0607018C=0,0607024C=0,06070000=0,060701B0=0,060701E0=0,0607015C=0,060701BC=0 --nargs 0607018C=3,0607024C=2,06070000=1,060701B0=2,060701E0=2,0607015C=3,060701BC=1 */  /* cutscene waits and X012 exports answered, so the grid runs the whole sequence */
  u16 *cam;

  ((s32 (*)())((u32)&s2s_btl230_06061030))(((u32)((u32)&s2s_btl230_060622AC)));
  x002_prefetch_exit(1);
  x012_ai_strategy_magic(0x14,0);
  cam = (*(u16 *volatile *)0x0603CA80);
  cam[1] = 0xd000;
  *(*(u16 *volatile *)0x0603CA20) = *cam;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x012_cost_fill(0x1e);
  x012_e36(0x14,3);
  x012_unit_set_ai_mode(0x14);
  x012_cost_fill(0x14);
  x012_unit_has_held_triggers(0x14, 0x1);
  x012_cost_fill(10);
  x012_unit_path_to_partial(0x14,0x20000,0x10000);
  x012_e36(0x14,2);
  x012_AI(0x14,0x1100000,0x900000);
  x012_cost_fill(0x1e);
  s1st_sound_cmd(0x20c);
  *(gh_undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: X1STAMP ---- */
extern gh_undefined4 s2_stamp_0605F7C0(void);
/* X1STAMP 0x0605F7C0: LIB, 2 files */
LIBSYM(X1STAMP, ((u32)((u32)&s2s_stamp_06060854))) extern u8 s2s_stamp_06060854[];
LIBSYM(X1STAMP, ((u32)((u32)&s2s_stamp_060638E4))) extern u8 s2s_stamp_060638E4[];
LIB(X1STAMP, 0x0605F7C0) gh_undefined4 s2_stamp_0605F7C0(void)
{
  /* funcdiff: --stub 06015650=0 --nargs 06015650=0 --stub-captured */
  /* one captured call (frame 225 of the stamp scene) comes with GBR 060FFE1C and a matrix stack count of -1, so the pop at the end traps and the crash dump prints the compiler's registers; the pop reads no arguments */
  u32 pipe_frame[25];   /* the original's 100-gh_byte frame, same offsets */   /* the stack locals at Ghidra's offsets */
  short sVar1;
  int iVar2;
  gh_undefined4 pipe_r0;
  gh_uint uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar9;
  gh_undefined4 uVar8;
  int a1;
  
  ((short *)((u8 *)pipe_frame + 0x0))[0] = 0x4000;
  ((short *)((u8 *)pipe_frame + 0x0))[1] = 0x4001;
  ((short *)((u8 *)pipe_frame + 0x0))[2] = 0x4002;
  ((short *)((u8 *)pipe_frame + 0x0))[3] = 0x4003;
  ((short *)((u8 *)pipe_frame + 0x0))[4] = 0x4004;
  ((short *)((u8 *)pipe_frame + 0x0))[5] = 0x4005;
  ((short *)((u8 *)pipe_frame + 0x0))[6] = 0x4006;
  ((short *)((u8 *)pipe_frame + 0x0))[7] = 0x4007;
  ((short *)((u8 *)pipe_frame + 0x0))[8] = 0x4008;
  ((short *)((u8 *)pipe_frame + 0x0))[9] = 0x4009;
  ((short *)((u8 *)pipe_frame + 0x0))[10] = 0x400a;
  ((short *)((u8 *)pipe_frame + 0x0))[0xb] = 0x400b;
  ((short *)((u8 *)pipe_frame + 0x0))[0xc] = 0xffff;
  iVar2 = ((s32 (*)())0x0605450C)(0x14);
  pipe_r0 = ((s32 (*)())s1st_debug_print_hex)(iVar2,10,7);
  uVar8 = pipe_r0;
  if (iVar2 != 0) {
    a1 = 0;
    ((s32 (*)())0x06015620)();
    ((s32 (*)())0x0601568A)(0);
    s1st_slTranslate(*(int *)(iVar2 + 0xc),*(int *)(iVar2 + 0x10),*(int *)(iVar2 + 0x14));
    ((s32 (*)())FN1ST(0x0600A274))((int)((gh_undefined1 *)((u8 *)pipe_frame + 0x28)));
    (*(int * *)((u8 *)pipe_frame + 0x58)) = ((int *)((u8 *)pipe_frame + 0x1C));
    (*(gh_undefined4 *)((u8 *)pipe_frame + 0x5C)) = 0;
    (*(short * *)((u8 *)pipe_frame + 0x60)) = ((short *)((u8 *)pipe_frame + 0x0));
    do {
      iVar2 = ((s32 (*)())((u32)&s2s_stamp_06060854))((int)*(*(short * *)((u8 *)pipe_frame + 0x60)));
      uVar3 = s1st_rand16();
      *(int *)(iVar2 + 0x4c) = (int)uVar3 / 0x14;
      *(short *)(iVar2 + 6) = *(short *)(iVar2 + 6) + (((gh_ushort)a1 & 1) + 1) * 0x2d8;
      *(short *)(iVar2 + 10) = *(short *)(iVar2 + 10) + (((gh_ushort)a1 & 4) + 1) * 0xb6;
      if ((0 < *(int *)(iVar2 + 0x10)) && (*(short *)(iVar2 + 0x66) == 0)) {
        *(gh_dword *)(iVar2 + 0x10) = 0xfe800000;
        *(gh_dword *)(iVar2 + 0x40) = 0xfe800000;
        *(gh_undefined4 *)(iVar2 + 0x2c) = 0;
        ((s32 (*)())FN1ST(0x0600CC60))((int)((gh_undefined1 *)((u8 *)pipe_frame + 0x28)));
        sVar1 = *(short *)((u8 *)pipe_frame + 0x5E);
        if (5 < a1) {
          sVar1 = *(short *)((u8 *)pipe_frame + 0x5E) + 0x1555;
        }
        ((s32 (*)())0x06009ADC)((int)sVar1);
        uVar3 = ((s32 (*)())0x06020D3C)((u16)((int)(*(volatile u16 *)((u32)&s2s_stamp_060638E4))),a1);
        if ((uVar3 & 1) == 0) {
          iVar4 = s1st_rand16();
          iVar5 = s1st_rand16();
          s1st_slCalcPoint((iVar4 + iVar5) * 0x180 + 0x800000,0xfff00000,0,(int)(*(int * *)((u8 *)pipe_frame + 0x58)));
          *(gh_dword *)(iVar2 + 0xc) = ((int *)((u8 *)pipe_frame + 0x1C))[0] + 0xfd000000;
          iVar4 = (*(int *)((u8 *)pipe_frame + 0x24)) + 0x3000000;
        }
        else {
          iVar4 = s1st_rand16();
          iVar5 = s1st_rand16();
          s1st_slCalcPoint((iVar4 + iVar5) * 0x40 + 0x800000,0xfff00000,0,(int)(*(int * *)((u8 *)pipe_frame + 0x58)));
          iVar4 = ((s32 (*)())0x06020C6C)(1,a1);
          (*(volatile u16 *)((u32)&s2s_stamp_060638E4)) = (*(volatile u16 *)((u32)&s2s_stamp_060638E4)) & ~(gh_ushort)iVar4;
          *(gh_dword *)(iVar2 + 0x10) = 0xff000000;
          *(gh_dword *)(iVar2 + 0x40) = 0xff000000;
          *(int *)(iVar2 + 0xc) = ((int *)((u8 *)pipe_frame + 0x1C))[0];
          iVar4 = (*(int *)((u8 *)pipe_frame + 0x24));
        }
        *(int *)(iVar2 + 0x14) = iVar4;
        iVar4 = s1st_rand16();
        iVar5 = s1st_rand16();
        iVar4 = (iVar4 + iVar5) * 3 / 2 + 0x18000;
        *(int *)(iVar2 + 0x34) = iVar4;
        *(int *)(iVar2 + 0x38) = iVar4;
        iVar4 = s1st_rand16();
        iVar5 = s1st_rand16();
        iVar9 = *(int *)(iVar2 + 0x14) - ((iVar4 + iVar5) * 0x100 + 0x4000000U);
        iVar6 = s1st_rand16();
        iVar7 = s1st_rand16();
        x005_obj_move_to(iVar2,*(int *)(iVar2 + 0xc) + (iVar6 + iVar7) * 0x100 + 0x4000000U,*(int *)(iVar2 + 0x10),iVar9);
      }
      a1 = a1 + 1;
      (*(gh_undefined4 *)((u8 *)pipe_frame + 0x5C)) = (*(gh_undefined4 *)((u8 *)pipe_frame + 0x5C)) + 0x2aaa;
      (*(short * *)((u8 *)pipe_frame + 0x60)) = (*(short * *)((u8 *)pipe_frame + 0x60)) + 1;
    } while (a1 < 0xc);
    uVar8 = ((s32 (*)())0x06015650)();
  }
  return uVar8;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: X1ANA ---- */
extern void s2_ana_0605F184(void);
/* X1ANA 0x0605F184: LIB, 2 files */
LIBSYM(X1ANA, 0x0605F060) extern u8 s2s_ana_0605F060[];
LIBSYM(X1ANA, 0x0605F11C) extern u8 s2s_ana_0605F11C[];
LIB(X1ANA, 0x0605F184) void s2_ana_0605F184(void)
{
  u32 pipe_frame[11];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  char *pcVar2;
  short sVar3;
  gh_dword dVar4;
  int iVar5;
  int iVar6;
  int *piVar7;
  
  ((s32 (*)())(&s2_ana_0605F504))();
  (*(int *)((u8 *)pipe_frame + 0x20)) = *(short *)((*(volatile u32 *)((u32)((u32)&s2s_ana_06065068))) + 0x10) * 0x20000;
  iVar1 = s1st_slAtan((*(volatile u32 *)0x06023AE8) - (*(volatile u32 *)0x06023AD8),(*(volatile u32 *)0x06023AE0) - (*(volatile u32 *)0x06023AD0));
  (*(int *)((u8 *)pipe_frame + 0x1C)) = (int)(short)iVar1;
  iVar1 = 0;
  pcVar2 = ((char *)((u8 *)pipe_frame + 0x14));
  sVar3 = 0;
  do {
    *pcVar2 = (gh_ushort)((sVar3 - (short)(*(int *)((u8 *)pipe_frame + 0x1C))) + 0x4cccU) < 0x9999;
    sVar3 = sVar3 + 0x2000;
    iVar1 = iVar1 + 1;
    pcVar2 = pcVar2 + 1;
  } while (iVar1 < 8);
  ((s32 (*)())0x06015620)();
  ((s32 (*)())0x06009ADC)((int)*(short *)((*(volatile u32 *)((u32)((u32)&s2s_ana_06065068))) + 0x30));
  piVar7 = (*(volatile u32 *)((u32)((u32)&s2s_ana_06065064)));
  if ((*(volatile u32 *)((u32)((u32)&s2s_ana_06065064))) < 0x6000000) {
    piVar7 = (int *)((gh_uint)(*(volatile u32 *)((u32)((u32)&s2s_ana_06065064))) | 0x20000000);
  }
  iVar1 = (int)(*(volatile s16 *)((u32)((u32)&s2s_ana_06065060)));
  if (iVar1 != 0) {
    (*(gh_ushort * *)((u8 *)pipe_frame + 0x28)) = (gh_ushort *)((int)piVar7 + 0x3a);
    do {
      iVar6 = (int)*(short *)(piVar7 + 8);
      iVar5 = (int)*(short *)(piVar7 + 9);
      (*(int *)((u8 *)pipe_frame + 0x0)) = iVar6 << 0x10;
      (*(int *)((u8 *)pipe_frame + 0x4)) = (int)*(short *)((int)piVar7 + 0x22) << 0x10;
      (*(int *)((u8 *)pipe_frame + 0x8)) = iVar5 << 0x10;
      (*(int *)((u8 *)pipe_frame + 0x24)) = iVar5;
      if (0 < *piVar7) {
        (*(gh_undefined2 *)((u8 *)pipe_frame + 0xC)) = *(gh_undefined2 *)((int)piVar7 + 0x26);
        (*(short *)((u8 *)pipe_frame + 0xE)) = *(short *)(piVar7 + 10);
        (*(gh_undefined2 *)((u8 *)pipe_frame + 0x10)) = *(gh_undefined2 *)((int)piVar7 + 0x2a);
        ((s32 (*)())FN1ST(0x0600CC60))(((u32)((u32)&s2s_ana_06065330)));
        sVar3 = (short)iVar1;
        if (iVar6 < -799) {
          if (-0x635 < iVar5) {
            if (iVar5 < -0x357) {
              if (iVar6 < -0x631) {
                iVar5 = ((s32 (*)())((u32)&s2s_ana_0605F060))((int)(short)((*(volatile s16 *)((u32)((u32)&s2s_ana_06065060))) - sVar3),((u32)((u32)&s2s_ana_06061FC4 + 0x22)));
                if (iVar5 != 1) {
                  dVar4 = ((u32)((u32)&s2s_ana_06061FC4 + 0x48));
                  goto LAB_0605f42e;
                }
                dVar4 = ((u32)((u32)&s2s_ana_060652D0));
              }
              else if (((iVar6 + 0x583U & 0xffff) < 0xc5) && (((*(int *)((u8 *)pipe_frame + 0x24)) + 0x5dfU & 0xffff) < 0x101)
                      ) {
                dVar4 = ((u32)((u32)&s2s_ana_06065360));
              }
              else {
                iVar5 = ((s32 (*)())((u32)&s2s_ana_0605F060))((int)(short)((*(volatile s16 *)((u32)((u32)&s2s_ana_06065060))) - sVar3),((u32)((u32)&s2s_ana_06061FC4 + 0x1A)));
                if (iVar5 == 1) {
                  dVar4 = ((u32)((u32)&s2s_ana_06065230));
                }
                else {
                  iVar5 = ((s32 (*)())((u32)&s2s_ana_0605F060))((int)(short)((*(volatile s16 *)((u32)((u32)&s2s_ana_06065060))) - sVar3),((u32)((u32)&s2s_ana_06061FC4 + 0x36)));
                  if (iVar5 != 1) goto LAB_0605f43e;
                  dVar4 = ((u32)((u32)&s2s_ana_06065270));
                }
              }
            }
            else if (iVar6 < -0x527) {
              iVar5 = ((s32 (*)())((u32)&s2s_ana_0605F060))((int)(short)((*(volatile s16 *)((u32)((u32)&s2s_ana_06065060))) - sVar3),((u32)((u32)&s2s_ana_06061FC4 + 0x50)));
              if (iVar5 == 1) {
                dVar4 = ((u32)((u32)&s2s_ana_06065230));
              }
              else {
                iVar5 = ((s32 (*)())((u32)&s2s_ana_0605F060))((int)(short)((*(volatile s16 *)((u32)((u32)&s2s_ana_06065060))) - sVar3),((u32)((u32)&s2s_ana_06061FC4 + 0x64)));
                if (iVar5 == 1) goto LAB_0605f438;
                iVar5 = ((s32 (*)())((u32)&s2s_ana_0605F060))((int)(short)((*(volatile s16 *)((u32)((u32)&s2s_ana_06065060))) - sVar3),((u32)((u32)&s2s_ana_06061FC4 + 0x5C)));
                if (iVar5 != 1) goto LAB_0605f43e;
                dVar4 = ((u32)((u32)&s2s_ana_060652A0));
              }
            }
            else {
              iVar5 = ((s32 (*)())((u32)&s2s_ana_0605F060))((int)(short)((*(volatile s16 *)((u32)((u32)&s2s_ana_06065060))) - sVar3),((u32)((u32)&s2s_ana_06061FC4 + 0x6C)));
              if (iVar5 != 1) goto LAB_0605f43e;
              dVar4 = ((u32)((u32)&s2s_ana_06065270));
            }
            goto LAB_0605f43a;
          }
          dVar4 = ((u32)((u32)&s2s_ana_06061FC4 + 0x8));
LAB_0605f42e:
          iVar5 = ((s32 (*)())((u32)&s2s_ana_0605F060))((int)(short)((*(volatile s16 *)((u32)((u32)&s2s_ana_06065060))) - sVar3),dVar4);
          if (iVar5 == 1) {
LAB_0605f438:
            dVar4 = ((u32)((u32)&s2s_ana_06065300));
            goto LAB_0605f43a;
          }
        }
        else {
          iVar5 = ((s32 (*)())((u32)&s2s_ana_0605F060))((int)(short)((*(volatile s16 *)((u32)((u32)&s2s_ana_06065060))) - sVar3),((u32)((u32)&s2s_ana_06061FC4 + 0x90)));
          if (iVar5 == 1) {
            dVar4 = ((u32)((u32)&s2s_ana_06065270));
          }
          else {
            iVar5 = ((s32 (*)())((u32)&s2s_ana_0605F060))((int)(short)((*(volatile s16 *)((u32)((u32)&s2s_ana_06065060))) - sVar3),((u32)((u32)&s2s_ana_06061FC4 + 0x7E)));
            if (iVar5 != 1) goto LAB_0605f43e;
            dVar4 = ((u32)((u32)&s2s_ana_060652A0));
          }
LAB_0605f43a:
          ((s32 (*)())FN1ST(0x0600CC60))(dVar4);
        }
LAB_0605f43e:
        ((s32 (*)())0x06009ADC)((int)*(short *)((*(volatile u32 *)((u32)((u32)&s2s_ana_06065068))) + 0x30));
        iVar5 = ((s32 (*)())FN1ST(0x0600C91C))((int)&(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x20)));
        if (-1 < iVar5) {
          if ((*(*(gh_ushort * *)((u8 *)pipe_frame + 0x28)) & 8) != 0) {
            (*(short *)((u8 *)pipe_frame + 0xE)) = (*(short *)((u8 *)pipe_frame + 0xE)) + (short)(*(int *)((u8 *)pipe_frame + 0x1C));
          }
          ((s32 (*)())((u32)&s2s_ana_0605F11C))(&(*(int *)((u8 *)pipe_frame + 0x0)),piVar7 + 0xb,&(*(gh_undefined2 *)((u8 *)pipe_frame + 0xC)));
          iVar5 = iVar5 >> 23;
          if (7 < iVar5) {
            iVar5 = 7;
          }
          if ((((int)(short)*(*(gh_ushort * *)((u8 *)pipe_frame + 0x28)) & 0x10U) == 0) ||
             (((char *)((u8 *)pipe_frame + 0x14))[(int)(short)*(*(gh_ushort * *)((u8 *)pipe_frame + 0x28)) & 7] != '\0')) {
            s1st_slPutPolygon(piVar7[iVar5]);
          }
        }
      }
      iVar1 = iVar1 + -1;
      piVar7 = piVar7 + 0xf;
      (*(gh_ushort * *)((u8 *)pipe_frame + 0x28)) = (*(gh_ushort * *)((u8 *)pipe_frame + 0x28)) + 0x1e;
    } while (iVar1 != 0);
  }
  ((s32 (*)())0x06015650)();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: X1BTL204 ---- */
extern void s2_btl204_0605EE14(int param_1);
/* X1BTL204 0x0605EE14: LIB, 2 files */
LIB(X1BTL204, 0x0605EE14) void s2_btl204_0605EE14(int param_1)
{
  int iVar1;
  int iVar2;
  int iVar3;


  
  iVar3 = 6;
  do {
    iVar1 = x012_unit_path_to(param_1);
    *(gh_undefined1 *)(iVar1 + 0x5c) = 1;
    iVar1 = 0;
    do {
      s1st_wait_frames(1);
      iVar1 = iVar1 + 1;
    } while (iVar1 < 2);
    iVar1 = x012_unit_path_to(param_1);
    iVar2 = 0;
    *(gh_undefined1 *)(iVar1 + 0x5c) = 0;
    if (0 < iVar3) {
      do {
        s1st_wait_frames(1);
        iVar2 = iVar2 + 1;
      } while (iVar2 < iVar3);
    }
    iVar3 = iVar3 + -1;
    iVar1 = 0;
  } while (1 < iVar3);
  do {
    iVar3 = x012_unit_path_to(param_1);
    *(gh_undefined1 *)(iVar3 + 0x5c) = 1;
    s1st_wait_frames(1);
    iVar3 = x012_unit_path_to(param_1);
    *(gh_undefined1 *)(iVar3 + 0x5c) = 0;
    s1st_wait_frames(1);
    iVar1 = iVar1 + 1;
  } while (iVar1 < 0xc);
  x012_ai_strategy_item(param_1,0x10000000,0x10000000);
  s1st_wait_frames(1);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: X1BTL47 ---- */
extern gh_undefined4 s2_btl47_0605E25C(void);
extern void s2_btl47_0605E320(void);
/* X1BTL47 0x0605E25C: LIB, 2 files */
LIBSYM(X1BTL47, 0x060600A8) extern u8 s2s_btl47_060600A8[];
LIBSYM(X1BTL47, 0x06061408) extern u8 s2s_btl47_06061408[];
LIB(X1BTL47, 0x0605E25C) gh_undefined4 s2_btl47_0605E25C(void)
{
  /* funcdiff: --stub 060701A4=0,06070060=0,06070084=0,06014090=0,06014260=0,0601423C=0,0605E320=0 --nargs 060701A4=3,06014260=2,06014090=0,0601423C=2,0605E320=0 --stub-captured */
  /* scene cutscene: x022 exports and the fade functions stubbed, the child cutscene tested on its own */
  x002_cutscene_begin();
  if (x002_flag_test(0x810) == 0) {
    /* (17 Dec 2026, sycl2) the Synchronology (the owner's SYC7 "A)": the games' own chapter start cards left out inside its
     * chapters, as their end cards are): no S2 "Chapter 2" card here (S2 X1OP202, scene 96, after S2's left-out chapter 1
     * end; X1BTL47 has the same code), inside the Synchronology's chapter 3 */
    if (!bank_sync_on()) ((s32 (*)())((u32)&s2s_btl47_06061408))(2, 0);
    ((s32 (*)())s2_btl47_0605E320)();
  }
  else {
    x022_actor_set_pos(0x3d, 0x10000000, 0x10000000);
    x022_actor_set_pos(0x3e, 0x10000000, 0x10000000);
    x022_actor_set_pos(0x3f, 0x10000000, 0x10000000);
    x022_actor_set_pos(0x40, 0x10000000, 0x10000000);
    x022_actor_set_pos(0x41, 0x10000000, 0x10000000);
    x022_actor_set_pos(0x42, 0x10000000, 0x10000000);
    x022_actor_set_pos(0x15, 0x10000000, 0x10000000);
    x022_actor_set_pos(0x16, 0x10000000, 0x10000000);
    x022_actor_set_pos(0x17, 0x10000000, 0x10000000);
    if (x002_flag_test(0x3af) == 1) {
      ((s32 (*)())((u32)&s2s_btl47_060600A8))(0x8a, 0x10000000, 0x10000000);
    }
  }
  x002_cutscene_end();
  return 0;
}

/* X1BTL47 0x0605E320: LIB, 2 files */
LIBSYM(X1BTL47, 0x06061E90) extern u8 s2s_btl47_06061E90[];
LIBSYM(X1BTL47, 0x06061EC4) extern u8 s2s_btl47_06061EC4[];
LIB(X1BTL47, 0x0605E320) void s2_btl47_0605E320(void)
{
  /* funcdiff: --stub 060701E0=0,06070150=0x060E0000,060701D4=0,06070168=0,060701B0=0,060701A4=0,0607015C=0,06070210=0,060701F8=0,060701BC=0,06070198=0,0607018C=0,0607024C=0,0607027C=0,06070294=0x060E0000,060702A0=0,06070264=0,06070288=0,060700E4=0,06070000=0,06070060=0,06070084=0,06014090=0,06014260=0,0601423C=0 --nargs 060701E0=2,06070150=1,060701D4=2,06070168=2,060701B0=2,060701A4=3,0607015C=3,06070210=2,060701F8=2,060701BC=1,06070198=1,0607018C=3,0607024C=2,0607027C=4,06070294=0,060702A0=4,06070264=2,06070288=0,060700E4=2,06070000=1,06014260=2,06014090=0,0601423C=2 --stub-captured */
  /* scene cutscene: x022 exports and the fade functions stubbed, nargs are the real counts */
  int iVar1;
  int iVar2;
  short sVar3;
  u16 *a3;

  (*(volatile u32 *)0x06023B04) = 0x966;
  iVar1 = x022_actor_get(0x41);
  *(int *)(iVar1 + 0x1c) = *(int *)(iVar1 + 0x1c) - 0xcccc;
  iVar1 = x022_actor_get(0x41);
  *(int *)(iVar1 + 0x20) = *(int *)(iVar1 + 0x20) - 0xcccc;
  iVar1 = x022_actor_get(0x41);
  *(u8 *)(iVar1 + 0x5c) = 0;
  x022_actor_set_speed(0x41,0x30000,0x10000);
  x022_actor_set_pos(0x14,0x3300000,0x1b00000);
  x022_actor_turn_to(0x14, -0x4000);
  iVar1 = x022_camera_obj();
  *(u8 *)(iVar1 + 0x5d) = 0;
  x022_camera_move(0x3b00000,0xff380000,0x3b00000,0);
  a3 = *(u16 **)0x0603CA80;
  a3[1] = 0xf000;
  (*(u16 **)0x0603CA20)[0] = a3[0];
  (*(u16 **)0x0603CA20)[1] = (*(u16 **)0x0603CA80)[1];
  x022_camera_set_speed(0x60000,0x30000);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  (*(u16 **)0x0603CA80)[1] = 0xf000;
  x022_camera_rotate(0, 0x1680000, 0x104, 0);
  x022_camera_move(0x4100000,0xff380000,0x2700000,1);
  x022_camera_wait();
  x022_camera_move(0x3300000,0xff380000,0x1b00000,1);
  x022_camera_wait();
  x022_camera_move(0x2f00000,0xff380000,0x1b00000,1);
  x022_camera_wait();
  x022_wait(0xa0);
  x022_camera_move(0x3300000,0xff380000,0x1b00000,1);
  x022_camera_wait();
  x022_say(0x14,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x15,0x14);
  x022_wait(10);
  x022_actor_boing(0x15, 0x1);
  x022_wait(10);
  x022_actor_set_speed(0x15,0x20000,0x10000);
  x022_actor_set_anim(0x15,2);
  x022_actor_walk_to(0x15,0x2f00000,0x1b00000);
  x022_actor_wait_move(0x15);
  x022_actor_set_anim(0x15,1);
  x022_wait(10);
  x022_actor_set_anim(0x15,3);
  x022_actor_wait_anim(0x15);
  x022_wait(0x14);
  x022_say(-1,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x15,0x14);
  x022_wait(10);
  x022_actor_set_anim(0x15,4);
  x022_actor_wait_anim(0x15);
  x022_say(0x15,0x80);
  x022_wait(10);
  x022_say(0x17,0x80);
  x022_wait(10);
  x022_actor_turn_to(0x14, -0x3000);
  x022_actor_turn_to(0x42, -0x3000);
  x022_actor_turn_to(0x15, -0x3000);
  x022_wait(10);
  x022_camera_move(0x2900000,0xff380000,0x2100000,1);
  x022_camera_wait();
  x022_wait(0x14);
  x022_actor_turn_toward(0x17,0x14);
  x022_wait(10);
  x022_actor_turn_toward(0x16,0x14);
  x022_say(0x17,0x80);
  x022_wait(10);
  x022_actor_boing(0x42, 0x2);
  x022_camera_rotate(0, 0x1680000, 0x104, 0);
  x022_camera_move(0x2f00000,0xff380000,0x1b00000,1);
  x022_camera_move(0x2f00000,0xff380000,0x1b00000,1);
  x022_wait(0xfa);
  x022_say(0x42,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x42,0x3d);
  x022_wait(10);
  x022_say(0x42,0x80);
  x022_wait(10);
  x022_camera_set_speed(0x40000,0x20000);
  x022_camera_move(0x2d00000,0xff380000,0x1b00000,1);
  x022_camera_wait();
  x022_wait(0x14);
  x022_camera_move(0x3300000,0xff380000,0x1d00000,1);
  x022_camera_wait();
  x022_wait(0x14);
  x022_camera_set_speed(0xa0000,0x50000);
  x022_actor_turn_toward(0x42,0x3e);
  x022_wait(10);
  x022_say(0x42,0x80);
  x022_wait(10);
  x022_camera_move(0x2900000,0xff380000,0x2100000,1);
  x022_camera_wait();
  x022_wait(0x14);
  x022_camera_move(0x3300000,0xff380000,0x1d00000,1);
  x022_camera_wait();
  x022_wait(0x14);
  x022_actor_turn_toward(0x42,0x3f);
  x022_wait(10);
  x022_say(0x42,0x80);
  x022_wait(10);
  x022_camera_move(0x2700000,0xff380000,0x1900000,1);
  x022_camera_wait();
  x022_wait(0x14);
  x022_camera_move(0x3300000,0xff380000,0x1d00000,1);
  x022_camera_wait();
  x022_wait(0x14);
  x022_actor_turn_toward(0x42,0x40);
  x022_wait(10);
  x022_say(0x42,0x80);
  x022_wait(10);
  x022_camera_move(0x3700000,0xff380000,0x2100000,1);
  x022_camera_wait();
  x022_wait(0x14);
  x022_camera_move(0x3300000,0xff380000,0x1d00000,1);
  x022_camera_wait();
  x022_wait(0x14);
  x022_actor_turn_toward(0x15,0x14);
  x022_actor_turn_toward(0x14,0x15);
  x022_wait(0x14);
  x022_actor_turn_toward(0x15,0x42);
  x022_actor_turn_toward(0x14,0x42);
  x022_wait(0x14);
  x022_actor_boing(0x15, 0x2);
  x022_wait(10);
  x022_say(0x15,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x16,0x41);
  x022_wait(10);
  x022_camera_move(0x3300000,0xff380000,0x1700000,1);
  x022_camera_wait();
  s1st_sound_cmd(0x22f);
  x022_actor_hop(0x16,2);
  x022_wait(10);
  x022_say(0x16,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x14,0x41);
  x022_actor_turn_toward(0x15,0x41);
  x022_actor_turn_toward(0x42,0x41);
  x022_actor_turn_toward(0x17,0x41);
  x022_wait(10);
  x022_camera_set_speed(0x60000,0x30000);
  x022_camera_move(0x2d00000,0xff380000,0xd00000,1);
  (*(u16 **)0x0603CA80)[1] = 0x9000;
  iVar1 = x022_actor_get(0x41);
  *(u8 *)(iVar1 + 0x5c) = 1;
  x022_actor_run_script(0x41,((u32)((u32)&s2s_btl47_06061E90)));
  x022_actor_set_anim(0x41,2);
  x022_actor_walk_to(0x41,0x2d00000,0x1100000);
  x022_actor_wait_move(0x41);
  x022_actor_set_anim(0x41,1);
  x022_wait(10);
  x022_actor_boing(0x41, 0x2);
  x022_wait(10);
  x022_say(0x41,0x80);
  x022_wait(10);
  x022_camera_set_speed(0x40000,0x20000);
  x022_camera_move(0x3100000,0xff380000,0x1700000,1);
  x022_actor_run_script(0x41,((u32)((u32)&s2s_btl47_06061EC4)));
  x022_actor_set_speed(0x41,0x20000,0x10000);
  (*(u16 **)0x0603CA80)[1] = 0x3000;
  x022_actor_set_anim(0x41,2);
  x022_actor_walk_to(0x41,0x2f00000,0x1300000);
  x022_actor_wait_move(0x41);
  x022_actor_set_anim(0x41,1);
  x022_wait(0x14);
  x022_actor_boing(0x41, 0x2);
  x022_wait(10);
  x022_say(0x41,0x80);
  x022_wait(10);
  x022_actor_run_script(0x41,((u32)((u32)&s2s_btl47_06061EC4)));
  x022_actor_set_speed(0x41,0x20000,0x10000);
  x022_actor_set_anim(0x41,2);
  x022_actor_walk_to(0x41,0x3100000,0x1500000);
  x022_actor_wait_move(0x41);
  x022_actor_set_anim(0x41,1);
  x022_actor_boing(0x41, 0x2);
  x022_wait(10);
  x022_say(0x41,0x80);
  x022_wait(10);
  x022_actor_boing(0x41, 0x2);
  x022_wait(10);
  x022_actor_boing(0x41, 0x2);
  x022_wait(10);
  x022_say(0x41,0x80);
  sVar3 = 0;
  s1st_sound_cmd(0x246);
  do {
    iVar2 = x022_actor_get(0x41);
    *(u8 *)(iVar2 + 0x5c) = 0;
    x022_wait(2);
    iVar2 = x022_actor_get(0x41);
    *(u8 *)(iVar2 + 0x5c) = 1;
    x022_wait(2);
    sVar3 = sVar3 + 1;
  } while (sVar3 < 10);
  x022_actor_set_pos(0x41,0x10000000,0x10000000);
  x022_wait(10);
  x022_actor_turn_toward(0x16,0x14);
  x022_wait(10);
  x022_camera_set_speed(0x60000,0x30000);
  x022_camera_move(0x3300000,0xff380000,0x1900000,1);
  (*(u16 **)0x0603CA80)[1] = 0xd000;
  x022_camera_wait();
  x022_wait(0x20);
  x022_actor_turn_toward(0x15,0x14);
  x022_actor_turn_toward(0x17,0x14);
  x022_actor_turn_toward(0x14,0x42);
  x022_actor_turn_toward(0x42,0x14);
  x022_wait(10);
  x022_actor_boing(0x42, 0x2);
  x022_wait(10);
  x022_say(0x42,0x80);
  x022_wait(10);
  x022_actor_boing(0x14, 0x2);
  x022_wait(10);
  x022_actor_turn_toward(0x14,0x15);
  x022_wait(10);
  x022_actor_boing(0x15, 0x2);
  x022_wait(10);
  x022_say(0x15,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x14,0x17);
  x022_wait(10);
  x022_actor_set_anim(0x17,4);
  x022_actor_wait_anim(0x17);
  x022_say(0x17,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x14,4);
  x022_actor_wait_anim(0x14);
  x022_wait(10);
  x022_actor_turn_toward(0x14,0x16);
  x022_wait(10);
  x022_actor_boing(0x16, 0x2);
  x022_wait(10);
  x022_actor_set_anim(0x16,3);
  x022_actor_wait_anim(0x16);
  x022_wait(10);
  x022_say(0x16,0x80);
  x022_wait(10);
  x022_actor_boing(0x17, 0x2);
  x022_wait(10);
  x022_actor_turn_toward(0x16,0x17);
  x022_wait(10);
  x022_actor_set_anim(0x16,3);
  x022_actor_wait_anim(0x16);
  x022_wait(10);
  x022_actor_set_speed(0x16,0x40000,0x20000);
  x022_actor_set_anim(0x16,2);
  x022_actor_walk_to(0x16,0x3300000,0x1900000);
  x022_actor_wait_move(0x16);
  x022_actor_set_anim(0x16,1);
  x022_actor_turn_toward(0x16,0x14);
  x022_actor_boing(0x17, 0x2);
  x022_wait(10);
  x022_actor_set_speed(0x17,0x80000,0x40000);
  x022_actor_set_anim(0x17,2);
  x022_actor_walk_to(0x17,0x3500000,0x1f00000);
  x022_actor_wait_move(0x17);
  x022_actor_set_anim(0x17,1);
  x022_actor_set_anim(0x17,2);
  x022_actor_walk_to(0x17,0x3500000,0x1900000);
  x022_actor_wait_move(0x17);
  x022_actor_set_anim(0x17,1);
  x022_actor_turn_toward(0x17,0x14);
  x022_wait(10);
  x022_actor_turn_toward(0x15,0x16);
  x022_wait(10);
  x022_actor_boing(0x15, 0x2);
  x022_wait(10);
  x022_actor_set_anim(0x15,4);
  x022_actor_wait_anim(0x15);
  x022_say(0x15,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x16,0x15);
  x022_wait(10);
  x022_actor_set_anim(0x16,4);
  x022_actor_wait_anim(0x16);
  x022_say(0x16,0x80);
  x022_wait(10);
  x022_actor_boing(0x14, 0x2);
  x022_actor_boing(0x15, 0x2);
  x022_actor_boing(0x42, 0x2);
  x022_actor_boing(0x17, 0x2);
  x022_wait(10);
  x022_actor_turn_toward(0x42,0x14);
  x022_actor_turn_toward(0x14,0x42);
  x022_wait(10);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_say(0x14,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x14,0x16);
  x022_wait(10);
  x022_actor_turn_toward(0x16,0x14);
  x022_wait(10);
  x022_actor_set_anim(0x16,3);
  x022_actor_wait_anim(0x16);
  x022_say(0x16,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x14,0x42);
  x022_actor_turn_toward(0x42,0x14);
  x022_actor_turn_toward(0x15,0x17);
  x022_actor_turn_toward(0x17,0x15);
  x022_wait(10);
  x022_actor_turn_toward(0x17,0x16);
  x022_wait(10);
  x022_actor_set_anim(0x17,3);
  x022_actor_wait_anim(0x17);
  x022_say(0x17,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x15,0x14);
  x022_wait(10);
  x022_actor_set_anim(0x15,3);
  x022_actor_wait_anim(0x15);
  x022_wait(10);
  x022_say(0x15,0x80);
  x022_wait(10);
  x022_actor_boing(0x42, 0x2);
  x022_wait(10);
  x022_actor_turn_toward(0x42,0x15);
  x022_wait(10);
  x022_actor_set_anim(0x42,3);
  x022_actor_wait_anim(0x42);
  x022_say(0x42,0x80);
  x022_wait(10);
  x022_camera_set_speed(0x40000,0x20000);
  x022_camera_move(0x3300000,0xff380000,0x1b00000,1);
  x022_actor_set_anim(0x15,2);
  x022_actor_walk_to(0x15,0x3100000,0x1b00000);
  x022_camera_wait();
  *(u32 *)((u8 *)(*(u16 **)0x0603CA80) + 4) = 0xfeaaaaab;
  s1st_sound_cmd(0x1f);
  x022_wait(0x14);
  x022_actor_turn_to(0x14, 0x3000);
  x022_say(0x14,0x80);
  x022_wait(10);
  x022_actor_turn_to(0x42, 0x3000);
  x022_actor_turn_to(0x15, 0x3000);
  x022_actor_turn_to(0x16, 0x3000);
  x022_actor_turn_to(0x17, 0x3000);
  x022_wait(10);
  x022_actor_boing(0x15, 0x2);
  x022_wait(10);
  x022_actor_set_anim(0x15,3);
  x022_actor_wait_anim(0x15);
  x022_say(0x15,0x80);
  x022_wait(10);
  x022_actor_boing(0x42, 0x2);
  x022_wait(10);
  x022_actor_set_anim(0x42,3);
  x022_actor_wait_anim(0x42);
  x022_say(0x42,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x15,2);
  x022_actor_walk_to(0x15,0x3300000,0x1b00000);
  x022_actor_wait_move(0x15);
  x022_actor_set_anim(0x15,1);
  x022_actor_set_pos(0x15,0x10000000,0x10000000);
  x022_actor_set_anim(0x42,2);
  x022_actor_walk_to(0x42,0x3300000,0x1b00000);
  x022_actor_wait_move(0x42);
  x022_actor_set_anim(0x42,1);
  x022_actor_set_pos(0x42,0x10000000,0x10000000);
  x022_wait(0x14);
  x022_actor_turn_toward(0x16,0x17);
  x022_wait(10);
  x022_actor_boing(0x16, 0x2);
  x022_wait(10);
  x022_actor_turn_toward(0x17,0x16);
  x022_wait(10);
  x022_say(0x16,0x80);
  x022_wait(10);
  x022_actor_boing(0x14, 0x2);
  x022_wait(10);
  x022_actor_turn_toward(0x14,0x16);
  x022_wait(10);
  x022_actor_turn_toward(0x16,0x14);
  x022_actor_turn_toward(0x17,0x14);
  x022_wait(10);
  x022_actor_turn_toward(0x16,0x17);
  x022_actor_turn_toward(0x17,0x16);
  x022_wait(10);
  x022_actor_turn_toward(0x16,0x14);
  x022_actor_turn_toward(0x17,0x14);
  x022_wait(10);
  x022_actor_set_anim(0x16,3);
  x022_actor_set_anim(0x17,3);
  x022_wait(0x14);
  x022_actor_set_speed(0x17,0x40000,0x20000);
  x022_actor_set_anim(0x17,2);
  x022_actor_walk_to(0x17,0x3300000,0x1b00000);
  x022_actor_wait_move(0x17);
  x022_actor_set_anim(0x17,1);
  x022_actor_set_pos(0x17,0x10000000,0x10000000);
  x022_actor_boing(0x16, 0x2);
  x022_wait(10);
  x022_actor_set_anim(0x16,2);
  x022_actor_walk_to(0x16,0x3300000,0x1b00000);
  x022_actor_wait_move(0x16);
  x022_actor_set_anim(0x16,1);
  x022_actor_set_pos(0x16,0x10000000,0x10000000);
  x022_wait(10);
  *(u32 *)((u8 *)(*(u16 **)0x0603CA80) + 4) = 0xfe000000;
  x002_prefetch_exit(1);
  x022_actor_set_speed(0x14,0x40000,0x20000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x4300000,0x2500000);
  x022_wait(0x20);
  x022_camera_follow(0x14, 1);
  (*(u16 **)0x0603CA80)[1] = 0x1000;
  x022_wait(0x3c);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_flag_set(0x810);
  s1st_sound_cmd(0x20c);
  *(gh_undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: X1ENDIN2 ---- */
extern gh_undefined4 s2_endin2_0605EE48(void);
/* X1ENDIN2 0x0605EE48: LIB, 2 files */
LIBSYM(X1ENDIN2, 0x0605E078) extern u8 s2s_endin2_0605E078[];
LIB(X1ENDIN2, 0x0605EE48) gh_undefined4 s2_endin2_0605EE48(void)
{
  /* funcdiff: --stub 0605E078=0 --nargs 0605E078=0 --stub-captured */  /* the cutscene it starts is tested on its own */
  ((s32 (*)())FN1ST(0x060146C4))();
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 2) {
    ((s32 (*)())((u32)&s2s_endin2_0605E078))();
  }
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: X12BAL_1 ---- */
extern void s2_2bal_1_0605F76C(gh_undefined4 param_1,gh_undefined4 param_2,gh_undefined4 param_3,gh_undefined4 param_4, gh_dword param_5);
/* X12BAL_1 0x0605F76C: LIB, 6 files */
LIBSYM(X12BAL_1, 0x0605F360) extern u8 s2s_2bal_1_0605F360[];
LIBSYM(X12BAL_1, 0x0605F3DC) extern u8 s2s_2bal_1_0605F3DC[];
LIBSYM(X12BAL_1, 0x060605F4) extern u8 s2s_2bal_1_060605F4[];
LIBSYM(X12BAL_1, 0x0606060C) extern u8 s2s_2bal_1_0606060C[];
LIB(X12BAL_1, 0x0605F76C) void s2_2bal_1_0605F76C(gh_undefined4 param_1,gh_undefined4 param_2,gh_undefined4 param_3,gh_undefined4 param_4, gh_dword param_5)
{
  gh_uint uVar1;
  int iVar2;
  
  if (param_5 == 0xffffffff) {
    uVar1 = s1st_rand16();
    iVar2 = uVar1 + ((int)uVar1 / 0xb + ((int)uVar1 >> 0x1f) + (gh_uint)((uVar1 & 0x80000000) != 0)) *
                    -0xb;
    if (iVar2 < 10) {
      param_5 = iVar2 + 0x9cd;
    }
    else {
      param_5 = 0x908;
    }
  }
  (*(volatile u32 *)((u32)((u32)&s2s_2bal_1_060605F4))) = 0;
  s1st_task_add(((u32)((u32)&s2s_2bal_1_0605F3DC)),0x100);
  (*(volatile u32 *)((u32)((u32)&s2s_2bal_1_0606060C))) = param_2;
  (*(volatile u32 *)((u32)((u32)&s2s_2bal_1_0606060C + 0x4))) = param_3;
  (*(volatile u32 *)((u32)((u32)&s2s_2bal_1_0606060C + 0x8))) = param_4;
  ((s32 (*)())((u32)&s2s_2bal_1_0605F360))(((u32)((u32)&s2s_2bal_1_0606060C)));
  s1st_sound_cmd(0x207);
  x022_wait(0xc);
  (*(volatile u32 *)0x06023B04) = param_5;
  x022_say(-1,0x80);
  (*(volatile u32 *)((u32)((u32)&s2s_2bal_1_0606060C + 0x4))) = param_4;
  (*(volatile u32 *)((u32)((u32)&s2s_2bal_1_0606060C + 0x8))) = param_3;
  ((s32 (*)())((u32)&s2s_2bal_1_0605F360))(((u32)((u32)&s2s_2bal_1_0606060C)));
  x002_flag_clear(0x141);
  x022_wait(3);
  s1st_sound_cmd(0x216);
  s1st_task_remove(((u32)((u32)&s2s_2bal_1_0605F3DC)));
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: X1BTL219 ---- */
extern void s2_btl219_06061DE8(void);
extern void s2_btl219_060620A8(void);
extern void s2_btl219_0606237C(void);
/* X1BTL219 0x06061DE8: LIB, 3 files */
LIB(X1BTL219, 0x06061DE8) void s2_btl219_06061DE8(void)
{
  /* funcdiff: --set 060E1000=00000000000001230456078900012345000234560003456700000000000100000001000000010000,06067700=060E1000,060676C4=060E1000,06067704=060E1000,060676C0=060E1000,060641D0=060E1000,06064194=060E1000,060641D4=060E1000,06064190=060E1000,060665B0=060E1000,06066574=060E1000,060665B4=060E1000,06066570=060E1000,060E3000=060e4000060e4000060e4000060e4000060e4000060e4000060e4000060e400000100020003001000200030000000000000000000000000000000000060e4000060e4000060e4000060e4000060e4000060e4000060e4000060e400000100020003001000200030000000000000000000000000000000013,060E3800=00000000000000000000000000000000000400000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000,06063D90=060E3000,06063D94=060E3800,06063B80=00020000 --set-captured */
  /* in X1S_DECK the cells this reads (the object pointer, the list pointer and the list's count) sit in the file's own image and held junk (a count of 32768 ran the original to the step limit, the C to another point there): they now hold a two-entry list and an object at scratch addresses, in the captured calls too; the other copies' cells are real state or past the image. The first call, the camera function, reads four model-object pointers that are null or point into the file's gh_code in the test states: set to one filled object, at the addresses of each copy */
  u32 pipe_frame[18];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  char *pcVar3;
  short sVar4;
  gh_dword a0;
  int *piVar5;
  gh_ushort *puVar6;
  int *piVar7;
  int *piVar8;
  short *psVar9;
  
  s2_btl219_0606237C();
  (*(int *)((u8 *)pipe_frame + 0x20)) = *(short *)((*(volatile u32 *)((u32)((u32)&s2s_btl219_060672C4))) + 0x10) * 0x20000;
  iVar1 = s1st_slAtan((*(volatile u32 *)0x06023AE8) - (*(volatile u32 *)0x06023AD8),(*(volatile u32 *)0x06023AE0) - (*(volatile u32 *)0x06023AD0));
  (*(int *)((u8 *)pipe_frame + 0x1C)) = (int)(short)iVar1;
  iVar1 = 0;
  pcVar3 = ((char *)((u8 *)pipe_frame + 0x14));
  sVar4 = 0;
  do {
    *pcVar3 = (gh_ushort)((sVar4 - (short)(*(int *)((u8 *)pipe_frame + 0x1C))) + 0x4cccU) < 0x9999;
    sVar4 = sVar4 + 0x2000;
    iVar1 = iVar1 + 1;
    pcVar3 = pcVar3 + 1;
  } while (iVar1 < 8);
  ((s32 (*)())0x06015620)();
  ((s32 (*)())0x06009ADC)((int)*(short *)((*(volatile u32 *)((u32)((u32)&s2s_btl219_060672C4))) + 0x30));
  piVar5 = (*(volatile u32 *)((u32)((u32)&s2s_btl219_060672C0)));
  if ((*(volatile u32 *)((u32)((u32)&s2s_btl219_060672C0))) < 0x6000000) {
    piVar5 = (int *)((gh_uint)(*(volatile u32 *)((u32)((u32)&s2s_btl219_060672C0))) | 0x20000000);
  }
  (*(int *)((u8 *)pipe_frame + 0x24)) = (*(volatile s16 *)((u32)((u32)&s2s_btl219_06067708 + 0x8))) * -0x10000;
  (*(int *)((u8 *)pipe_frame + 0x28)) = (*(volatile s16 *)((u32)((u32)&s2s_btl219_06067708 + 0x4C))) * -0x10000;
  (*(int *)((u8 *)pipe_frame + 0x2C)) = (*(volatile s16 *)((u32)((u32)&s2s_btl219_06067708 + 0x10))) * -0x10000;
  (*(int *)((u8 *)pipe_frame + 0x30)) = (*(volatile s16 *)((u32)((u32)&s2s_btl219_06067708 + 0x12))) * -0x10000;
  iVar1 = (int)(*(volatile s16 *)((u32)((u32)&s2s_btl219_060670B0)));
  if (iVar1 != 0) {
    (*(short * *)((u8 *)pipe_frame + 0x34)) = &(*(short *)((u8 *)pipe_frame + 0xE));
    puVar6 = (gh_ushort *)((int)piVar5 + 0x3a);
    (*(gh_undefined2 * *)((u8 *)pipe_frame + 0x38)) = (gh_undefined2 *)((int)piVar5 + 0x2a);
    (*(int * *)((u8 *)pipe_frame + 0x3C)) = piVar5 + 10;
    (*(gh_undefined2 * *)((u8 *)pipe_frame + 0x40)) = (gh_undefined2 *)((int)piVar5 + 0x26);
    psVar9 = (short *)((int)piVar5 + 0x22);
    piVar8 = piVar5 + 9;
    piVar7 = piVar5 + 8;
    do {
      (*(int *)((u8 *)pipe_frame + 0x0)) = (int)*(short *)piVar7 << 0x10;
      (*(int *)((u8 *)pipe_frame + 0x4)) = (int)*psVar9 << 0x10;
      (*(int *)((u8 *)pipe_frame + 0x8)) = (int)*(short *)piVar8 << 0x10;
      if ((0 < *piVar5) &&
         (((*(volatile s8 *)((u32)((u32)&s2s_btl219_06067708 + 0x50))) != '\x01' ||
          (((((*(int *)((u8 *)pipe_frame + 0x0)) <= (*(int *)((u8 *)pipe_frame + 0x24)) && ((*(int *)((u8 *)pipe_frame + 0x8)) <= (*(int *)((u8 *)pipe_frame + 0x28)))) && ((*(int *)((u8 *)pipe_frame + 0x2C)) <= (*(int *)((u8 *)pipe_frame + 0x0)))) &&
           ((*(int *)((u8 *)pipe_frame + 0x30)) <= (*(int *)((u8 *)pipe_frame + 0x8)))))))) {
        (*(gh_undefined2 *)((u8 *)pipe_frame + 0xC)) = *(*(gh_undefined2 * *)((u8 *)pipe_frame + 0x40));
        *(*(short * *)((u8 *)pipe_frame + 0x34)) = *(short *)(*(int * *)((u8 *)pipe_frame + 0x3C));
        (*(gh_undefined2 *)((u8 *)pipe_frame + 0x10)) = *(*(gh_undefined2 * *)((u8 *)pipe_frame + 0x38));
        if ((*(volatile s16 *)((u32)((u32)&s2s_btl219_06067708))) * -0x10000 < (*(int *)((u8 *)pipe_frame + 0x0))) {
          iVar2 = x002_flag_test(0x234);
          if (iVar2 != 0) goto LAB_0606203e;
          a0 = ((u32)((u32)&s2s_btl219_06067660));
        }
        else {
          a0 = ((u32)((u32)&s2s_btl219_06067660 + 0x30));
        }
        ((s32 (*)())FN1ST(0x0600CC60))(a0);
        ((s32 (*)())0x06009ADC)((int)*(short *)((*(volatile u32 *)((u32)((u32)&s2s_btl219_060672C4))) + 0x30));
        iVar2 = ((s32 (*)())FN1ST(0x0600C91C))((int)&(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x20)));
        if (-1 < iVar2) {
          if ((*puVar6 & 8) != 0) {
            *(*(short * *)((u8 *)pipe_frame + 0x34)) = *(*(short * *)((u8 *)pipe_frame + 0x34)) + (short)(*(int *)((u8 *)pipe_frame + 0x1C));
          }
          (*(int *)((u8 *)pipe_frame + 0x44)) = iVar2;
          ((s32 (*)())((u32)&s2s_btl219_06061D80))(&(*(int *)((u8 *)pipe_frame + 0x0)),piVar5 + 0xb,&(*(gh_undefined2 *)((u8 *)pipe_frame + 0xC)));
          iVar2 = (*(int *)((u8 *)pipe_frame + 0x44)) >> 23;
          if (7 < iVar2) {
            iVar2 = 7;
          }
          if ((((int)(short)*puVar6 & 0x10U) == 0) || (((char *)((u8 *)pipe_frame + 0x14))[(int)(short)*puVar6 & 7] != '\0')) {
            s1st_slPutPolygon(piVar5[iVar2]);
          }
        }
      }
LAB_0606203e:
      iVar1 = iVar1 + -1;
      puVar6 = puVar6 + 0x1e;
      psVar9 = psVar9 + 0x1e;
      piVar8 = piVar8 + 0xf;
      piVar7 = piVar7 + 0xf;
      piVar5 = piVar5 + 0xf;
      (*(gh_undefined2 * *)((u8 *)pipe_frame + 0x38)) = (*(gh_undefined2 * *)((u8 *)pipe_frame + 0x38)) + 0x1e;
      (*(int * *)((u8 *)pipe_frame + 0x3C)) = (*(int * *)((u8 *)pipe_frame + 0x3C)) + 0xf;
      (*(gh_undefined2 * *)((u8 *)pipe_frame + 0x40)) = (*(gh_undefined2 * *)((u8 *)pipe_frame + 0x40)) + 0x1e;
    } while (iVar1 != 0);
  }
  ((s32 (*)())0x06015650)();
  return;
}

/* X1BTL219 0x060620A8: LIB, 3 files */
LIB(X1BTL219, 0x060620A8) void s2_btl219_060620A8(void)
{
  /* funcdiff: --set 060E1000=00000000000001230456078900012345000234560003456700000000000100000001000000010000,06067700=060E1000,060676C4=060E1000,06067704=060E1000,060676C0=060E1000,060641D0=060E1000,06064194=060E1000,060641D4=060E1000,06064190=060E1000,060665B0=060E1000,06066574=060E1000,060665B4=060E1000,06066570=060E1000 --set-captured */
  /* the scene's four model-object pointers, at the addresses of each of the three copies of this gh_code (X1BTL219, X1S_DECK, X1HNSN00; the others' cells lie in this file's gh_code or past it and are not read here): the test states hold null pointers or ones into the file's own gh_code, which the C build rewrites, so the function read low memory or its gh_code; they now point at one filled object, in the captured calls too */
  u32 pipe_frame[11];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  gh_dword a0;
  short *psVar3;
  gh_dword a0_00;
  
  s2_btl219_0606237C();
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
  a0_00 = X006_WIN_MODELS;
  psVar3 = (short *)X006_WIN_PLACES;
  do {
    if (-1 < *psVar3) {
      ((int *)((u8 *)pipe_frame + 0x0))[0] = (int)psVar3[1] << 0x10;
      (*(int *)((u8 *)pipe_frame + 0x24)) = (int)psVar3[2] << 0x10;
      ((int *)((u8 *)pipe_frame + 0x0))[2] = (int)psVar3[3] << 0x10;
      ((int *)((u8 *)pipe_frame + 0x0))[1] = 0;
      (*(int *)((u8 *)pipe_frame + 0x20)) = ((int *)((u8 *)pipe_frame + 0x0))[0];
      (*(int *)((u8 *)pipe_frame + 0x28)) = ((int *)((u8 *)pipe_frame + 0x0))[2];
      if (((int *)((u8 *)pipe_frame + 0x0))[0] < (int)(*(volatile s16 *)((u32)((u32)&s2s_btl219_06067708))) << 0x10) {
        iVar2 = x002_flag_test(0x234);
        if (iVar2 != 0) goto LAB_06062170;
        a0 = ((u32)((u32)&s2s_btl219_06067660));
      }
      else {
        a0 = ((u32)((u32)&s2s_btl219_060676D0));
      }
      ((s32 (*)())FN1ST(0x0600CC60))(a0);
      if ((psVar3[1] < (short)0x56a) && (iVar2 = ((s32 (*)())FN1ST(0x0600C91C))((int)&(*(int *)((u8 *)pipe_frame + 0x20)),0xb40000), -1 < iVar2)) {
        ((s32 (*)())((u32)&s2s_btl219_06061D80))(((int *)((u8 *)pipe_frame + 0x0)),((gh_dword *)((u8 *)pipe_frame + 0xC)),&(*(gh_undefined2 *)((u8 *)pipe_frame + 0x18)));
        s1st_slPutPolygon(a0_00);
      }
    }
LAB_06062170:
    a0_00 = a0_00 + 0x14;
    iVar1 = iVar1 + 1;
    psVar3 = psVar3 + 5;
    if (X006_NLAST < iVar1) {
      return;
    }
  } while( 1 );
}

/* X1BTL219 0x0606237C: LIB, 3 files */
LIB(X1BTL219, 0x0606237C) void s2_btl219_0606237C(void)
{
  /* funcdiff: --set 060E1000=00000000000001230456078900012345000234560003456700000000000100000001000000010000,06067700=060E1000,060676C4=060E1000,06067704=060E1000,060676C0=060E1000,060641D0=060E1000,06064194=060E1000,060641D4=060E1000,06064190=060E1000,060665B0=060E1000,06066574=060E1000,060665B4=060E1000,06066570=060E1000 --set-captured */
  /* the scene's four model-object pointers, at the addresses of each of the three copies of this gh_code (X1BTL219, X1S_DECK, X1HNSN00; the others' cells lie in this file's gh_code or past it and are not read here): the test states hold null pointers or ones into the file's own gh_code, which the C build rewrites, so the function read low memory or its gh_code; they now point at one filled object, in the captured calls too */
  int iVar1;
  int iVar2;
  int iVar3;
  
  ((s32 (*)())0x06043E5C)();
  ((s32 (*)())0x06015620)();
  iVar2 = (*(volatile u32 *)((u32)((u32)&s2s_btl219_060676D0 + 0x30)));
  ((s32 (*)())0x0601568A)(0);
  s1st_slLookAt(0x6023ae0,0x6023ad0,(int)(*(volatile s16 *)0x06023A1C));
  s1st_slTranslate(*(int *)(iVar2 + 0xc),-*(int *)(iVar2 + 0x10),*(int *)(iVar2 + 0x14));
  iVar1 = ((s32 (*)())FN1ST(0x060057E0))((int)(*(volatile s16 *)((u32)((u32)&s2s_btl219_06064EF0 + 0x2))));
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0xff;
  }
  iVar1 = (s32)(iVar1) >> 8;
  ((s32 (*)())FN1ST(0x06009B54))((s16)((int)(short)(*(short *)(iVar2 + 10) + (short)iVar1)));
  ((s32 (*)())0x06009ADC)((int)*(short *)(iVar2 + 8));
  ((s32 (*)())0x06009A64)((int)*(short *)(iVar2 + 6));
  s1st_slScale(*(int *)(iVar2 + 0x1c),*(int *)(iVar2 + 0x20),*(int *)(iVar2 + 0x24));
  s1st_slTranslate(-*(int *)(iVar2 + 0xc),*(int *)(iVar2 + 0x10),-*(int *)(iVar2 + 0x14));
  iVar2 = ((s32 (*)())FN1ST(0x06005804))((int)(*(volatile s16 *)((u32)((u32)&s2s_btl219_06064EC0 + 0x2E))));
  iVar2 = s1st_slMulFX(iVar2,0x18000);
  iVar1 = ((s32 (*)())FN1ST(0x06005804))((int)(*(volatile s16 *)((u32)((u32)&s2s_btl219_06064EC0 + 0x2C))));
  iVar1 = s1st_slMulFX(iVar1,0x19999);
  s1st_slTranslate(0,iVar1,iVar2);
  ((s32 (*)())FN1ST(0x0600A274))(((u32)((u32)&s2s_btl219_06067660)));
  iVar2 = (*(volatile u32 *)((u32)((u32)&s2s_btl219_06067660 + 0x64)));
  ((s32 (*)())0x0601568A)(0);
  s1st_slLookAt(0x6023ae0,0x6023ad0,(int)(*(volatile s16 *)0x06023A1C));
  s1st_slTranslate(*(int *)(iVar2 + 0xc),-*(int *)(iVar2 + 0x10),*(int *)(iVar2 + 0x14));
  iVar1 = ((s32 (*)())FN1ST(0x060057E0))((s16)((int)(short)((*(volatile s16 *)((u32)((u32)&s2s_btl219_06064EF0 + 0x2))) + 0x4000)));
  if (iVar1 < 0) {
    iVar1 = iVar1 + 0xff;
  }
  iVar1 = (s32)(iVar1) >> 8;
  ((s32 (*)())FN1ST(0x06009B54))((s16)((int)(short)(*(short *)(iVar2 + 10) + (short)iVar1)));
  ((s32 (*)())FN1ST(0x06009B54))((s16)((int)(short)(*(volatile u32 *)((u32)((u32)&s2s_btl219_06066774 + 0x4)))));
  ((s32 (*)())0x06009ADC)((int)*(short *)(iVar2 + 8));
  ((s32 (*)())0x06009A64)((int)*(short *)(iVar2 + 6));
  s1st_slScale(*(int *)(iVar2 + 0x1c),*(int *)(iVar2 + 0x20),*(int *)(iVar2 + 0x24));
  s1st_slTranslate(-*(int *)(iVar2 + 0xc),*(int *)(iVar2 + 0x10),-*(int *)(iVar2 + 0x14));
  ((s32 (*)())0x06015620)();
  iVar2 = ((s32 (*)())FN1ST(0x06005804))((s16)((int)(short)((*(volatile s16 *)((u32)((u32)&s2s_btl219_06064EC0 + 0x2E))) + 0x4000)));
  iVar2 = s1st_slMulFX(iVar2,0x18000);
  iVar3 = *(int *)((*(volatile u32 *)((u32)((u32)&s2s_btl219_060676D0 + 0x34))) + 0x14);
  iVar1 = ((s32 (*)())FN1ST(0x06005804))((s16)((int)(short)((*(volatile s16 *)((u32)((u32)&s2s_btl219_06064EC0 + 0x2C))) + 0x4000)));
  iVar1 = s1st_slMulFX(iVar1,0x19999);
  s1st_slTranslate(*(int *)((*(volatile u32 *)((u32)((u32)&s2s_btl219_060676D0 + 0x34))) + 0xc),*(int *)((*(volatile u32 *)((u32)((u32)&s2s_btl219_060676D0 + 0x34))) + 0x10) + iVar1,
                   iVar2 - iVar3);
  ((s32 (*)())FN1ST(0x0600A274))(((u32)((u32)&s2s_btl219_06067660 + 0x30)));
  ((s32 (*)())0x06015650)();
  iVar2 = ((s32 (*)())FN1ST(0x06005804))((s16)((int)(short)((*(volatile s16 *)((u32)((u32)&s2s_btl219_06064EC0 + 0x2E))) + 0x4000)));
  iVar2 = s1st_slMulFX(iVar2,0x18000);
  iVar3 = *(int *)((*(volatile u32 *)((u32)((u32)&s2s_btl219_06067660 + 0x60))) + 0x14);
  iVar1 = ((s32 (*)())FN1ST(0x06005804))((s16)((int)(short)((*(volatile s16 *)((u32)((u32)&s2s_btl219_06064EC0 + 0x2C))) + 0x4000)));
  iVar1 = s1st_slMulFX(iVar1,0x19999);
  s1st_slTranslate(*(int *)((*(volatile u32 *)((u32)((u32)&s2s_btl219_06067660 + 0x60))) + 0xc),*(int *)((*(volatile u32 *)((u32)((u32)&s2s_btl219_06067660 + 0x60))) + 0x10) + iVar1,
                   iVar2 - iVar3);
  ((s32 (*)())FN1ST(0x0600A274))(((u32)((u32)&s2s_btl219_060676D0)));
  ((s32 (*)())0x06015650)();
  (*(volatile s16 *)((u32)((u32)&s2s_btl219_06064EC0 + 0x2C))) = (*(volatile s16 *)((u32)((u32)&s2s_btl219_06064EC0 + 0x2C))) + 0x2d8;
  (*(volatile s16 *)((u32)((u32)&s2s_btl219_06064EC0 + 0x2E))) = (*(volatile s16 *)((u32)((u32)&s2s_btl219_06064EC0 + 0x2E))) + 0x2d8;
  (*(volatile s16 *)((u32)((u32)&s2s_btl219_06064EF0 + 0x2))) = (*(volatile s16 *)((u32)((u32)&s2s_btl219_06064EF0 + 0x2))) + 0x1b4;
  return;
}
LIBSYM(X1BTL226, 0x06061138) extern u8 s2s_btl226_06061138[];   /* sc_wave_scroll there */
/* ---- tools/decomp/scene_pipe.py, 2026-11-10: X1BTL226 ---- */
extern void s2_btl226_0605FFBC(void);
extern void s2_btl226_06060130(short *param_1);
/* X1BTL226 0x0605FFBC: LIB, 2 files */
LIB(X1BTL226, 0x0605FFBC) void s2_btl226_0605FFBC(void)
{
  (*(volatile s16 *)((u32)((u32)&s2s_btl226_060626EC + 0x14))) = (*(volatile s16 *)((u32)((u32)&s2s_btl226_060626EC + 0x14))) + 1;
  ((s32 (*)())0x06043E44)((*(volatile s32 *)((u32)((u32)&s2s_btl226_060626EC + 0x1C))),(int)*(short *)((*(volatile u32 *)((u32)((u32)&s2s_btl226_06066638))) + MAPHDR_S12(0x46)) << 0x10,(*(volatile s32 *)((u32)((u32)&s2s_btl226_060626EC + 0x18))));
  {
    s32 a = (*(volatile s32 *)((u32)((u32)&s2s_btl226_060626EC + 0x18)));
    s32 b;
    (*(volatile s32 *)((u32)((u32)&s2s_btl226_060626EC + 0x18))) = a;
    b = (*(volatile s32 *)((u32)((u32)&s2s_btl226_060626EC + 0x1C))) + 0x1999;
    (*(volatile s32 *)((u32)((u32)&s2s_btl226_060626EC + 0x1C))) = b;
    if ((int)0x75300000 < a) {
      (*(volatile s32 *)((u32)((u32)&s2s_btl226_060626EC + 0x18))) = 0;
    }
    if ((int)0x75300000 < b) {
      (*(volatile s32 *)((u32)((u32)&s2s_btl226_060626EC + 0x1C))) = 0;
    }
  }
  ((s32 (*)())((u32)&s2s_btl226_06061138))(0x4ccc);
  return;
}

/* X1BTL226 0x06060130: LIB, 2 files */
LIB(X1BTL226, 0x06060130) void s2_btl226_06060130(short *param_1)
{
  /* funcdiff: --load 060B4400=WORK/decomp_build/S2/scenes/testdata/X1BTL226_06060130_table.bin */  /* a valid record list (value, x, y; -1 ends) where the grid points: the junk list the state holds there writes into the scene file's own gh_code, whose bytes differ between the builds */
  short sVar1;
  gh_uint uVar2;
  gh_undefined1 *puVar3;
  int iVar4;
  volatile gh_ushort *puVar5;
  short *psVar6;
  short *psVar7;
  int iVar8;

  iVar8 = 0;
  if ((*(*(s8 *volatile *)((u32)((u32)&s2s_btl226_06066638))) & 2) != 0) {
    psVar6 = param_1 + 1;
    psVar7 = param_1 + 2;
    do {
      uVar2 = (gh_uint)*param_1;
      if (uVar2 == 0xffffffff) {
        return;
      }
      puVar5 = (volatile gh_ushort *)(((int)*psVar6 + (0x3f - *psVar7) * 0x40) * 2 + 0x60b6000);
      *puVar5 = (gh_ushort)(((int)(uVar2 + ((uVar2 & 0x80000000) != 0)) >> 1 & 0xffffU) << 8) |
                *puVar5 & 0xff;
      sVar1 = *param_1;
      iVar4 = 0;
      puVar3 = (gh_undefined1 *)(((0x3f - *psVar7) * 0x40 + (int)*psVar6) * 4 + 0x60b2000);
      do {
        *puVar3 = (char)((int)sVar1 + (gh_uint)(((int)sVar1 & 0x80000000U) != 0) >> 1);
        iVar4 = iVar4 + 1;
        puVar3 = puVar3 + 1;
      } while (iVar4 < 4);
      psVar6 = psVar6 + 3;
      psVar7 = psVar7 + 3;
      iVar8 = iVar8 + 1;
      param_1 = param_1 + 3;
    } while (iVar8 < 0x1000);
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-10: X1BTL215 ---- */
extern gh_undefined4 s2_btl215_060602AC(void);
/* X1BTL215 0x060602AC: LIB, 2 files */
LIBSYM(X1BTL215, 0x06060668) extern u8 s2s_btl215_06060668[];
LIBSYM(X1BTL215, 0x06061090) extern u8 s2s_btl215_06061090[];
LIBSYM(X1BTL215, 0x06061110) extern u8 s2s_btl215_06061110[];
LIBSYM(X1BTL215, 0x060637FC) extern u8 s2s_btl215_060637FC[];
LIBSYM(X1BTL215, 0x06064668) extern u8 s2s_btl215_06064668[];
LIBSYM(X1BTL215, 0x060646A4) extern u8 s2s_btl215_060646A4[];
LIBSYM(X1BTL215, 0x06066C10) extern u8 s2s_btl215_06066C10[];
LIB(X1BTL215, 0x060602AC) gh_undefined4 s2_btl215_060602AC(void)
{
  /* funcdiff: --stub 060613E8=0,0605F32C=0 --stub-captured */
  /* the callee (scenery attribute writer) is void: its leftover r0 is what this function returns, and it differs between the two builds of that library function */
  int iVar1;
  gh_uint uVar2;
  gh_undefined4 uVar3;
  
  (*(char *volatile *)((u32)((u32)&s2s_btl215_06066C44 + 0x4))) = (char *)*(*(u32 *volatile *)0x00290000);
  if ((((int)*(*(char *volatile *)((u32)((u32)&s2s_btl215_06066C44 + 0x4))) & 2U) == 0) || (((int)*(*(char *volatile *)((u32)((u32)&s2s_btl215_06066C44 + 0x4))) & 0x80U) != 0)) {
    (*(volatile u32 *)((u32)((u32)&s2s_btl215_06066C14 + 0x4))) = 0x29210c;
    (*(volatile u16 *)((u32)((u32)&s2s_btl215_06066C10))) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)((u32)((u32)&s2s_btl215_06066C14 + 0x4))) = 0x60a000c;
    (*(volatile u16 *)((u32)((u32)&s2s_btl215_06066C10))) = (*(volatile s16 *)0x060A0008);
  }
  ((s32 (*)())((u32)&s2s_btl215_06061090))();
  ((s32 (*)())((u32)&s2s_btl215_06061110))(((u32)((u32)&s2s_btl215_06064668)));
  ((s32 (*)())0x06043D24)(((u32)((u32)&s2s_btl215_060646A4)));
  ((s32 (*)())((u32)&s2s_btl215_060637FC))();
  ((s32 (*)())((u32)&s2s_btl215_06060668))(3,1,1);
  iVar1 = ((s32 (*)())((u32)&s2s_btl215_06061424))(0x36);
  *(gh_undefined1 *)(iVar1 + 0x5c) = 0;
  uVar2 = ((s32 (*)())0x06043D30)();
  uVar3 = ((s32 (*)())((u32)&s2s_btl215_060613E8))(0,0,3,(u16)(uVar2 & 0xffff));
  return uVar3;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-10: X1LINE_C ---- */
extern gh_undefined4 s2_line_c_0605E7AC(int param_1);
/* X1LINE_C 0x0605E7AC: LIB, 2 files */
LIBSYM(X1LINE_C, 0x0605E2AC) extern u8 s2s_line_c_0605E2AC[];
LIBSYM(X1LINE_C, 0x0605E384) extern u8 s2s_line_c_0605E384[];
LIBSYM(X1LINE_C, 0x06061510) extern u8 s2s_line_c_06061510[];
LIB(X1LINE_C, 0x0605E7AC) gh_undefined4 s2_line_c_0605E7AC(int param_1)
{
  /* funcdiff: --stub 0028C00C=0,0028C048=0,0028C018=-1,0028C024=0,060368A8=0,060369D4=0,06036914=0,0601276C=0,02431230=1 --nargs 0028C00C=1,0028C048=2,0028C018=3,0028C024=1,060368A8=4,060369D4=0,06036914=2,0601276C=0,02431230=2 */
  /* X024 church menu is not loaded in the test state (answers -1: cancel); message windows, jingle wait and the party list loader stubbed */
  struct { short list[62]; int price; int found; } fr;   /* the original's 0x88-gh_byte frame */
  gh_ushort uVar1;
  gh_ushort uVar2;
  short sVar3;
  int iVar5;
  int iVar6;
  gh_ushort *puVar7;
  short *psVar8;
  int iVar9;
  int a1;
  
  psVar8 = fr.list;
  fr.found = 0;
  (*(gh_code *)0x28c00c)(1);
  (*(gh_code *)0x28c048)(0x997,0x997);
  iVar5 = bank_s2_force_list(0,fr.list);
  iVar9 = 0;
  if (0 < iVar5) {
    do {
      iVar6 = x002_get_unit_record((int)*psVar8);
      iVar9 = iVar9 + 1;
      if (*(short *)(iVar6 + 0x36) == 0) {
        fr.found = 1;
        break;
      }
      psVar8 = psVar8 + 1;
    } while (iVar9 < iVar5);
  }
  ((s32 (*)())((u32)&s2s_line_c_0605E384))(1);
  iVar5 = 0;
  do {
    iVar9 = x002_get_unit_record(param_1);
    uVar1 = *(gh_ushort *)(iVar9 + iVar5 * 2 + 0x2c);
    a1 = (int)(short)uVar1;
    iVar6 = (int)(short)(uVar1 & 0x1ff);
    puVar7 = (gh_ushort *)x002_item_data(iVar6);
    uVar2 = *puVar7;
    iVar9 = x002_item_data(iVar6);
    fr.price = uVar2 >> 2;
    if ((*(gh_byte *)(iVar9 + 3) & 1) != 0) {
      iVar9 = x002_give_item(param_1,a1);
      if (iVar9 == -1) {
        if (!fr.found) {
          x003_msg_window((*(volatile u32 *)((u32)((u32)&s2s_line_c_06061510))) + 4,0x57,0x14,0x81);
          x003_msg_arg_set(iVar6,2);
          x003_msg_window((*(volatile u32 *)((u32)((u32)&s2s_line_c_06061510))) + 7,0x57,0x14,0x81);
          iVar9 = x002_get_unit_record(param_1);
          *(gh_undefined2 *)(iVar9 + iVar5 * 2 + 0x2c) = 0;
          x002_depot_add(a1);
          ((s32 (*)())((u32)&s2s_line_c_0605E2AC))(-fr.price);
          break;
        }
        x003_msg_window((*(volatile u32 *)((u32)((u32)&s2s_line_c_06061510))) + 4,0x57,0x14,0x81);
        x003_msg_arg_set(iVar6,2);
        x003_msg_window((*(volatile u32 *)((u32)((u32)&s2s_line_c_06061510))) + 5,0x57,0x14,0x81);
        while( 1 ) {
          iVar9 = (*(gh_code *)0x28c018)(1,0,uVar1 & 0x1ff);
          x003_windows_close_all();
          if (iVar9 == -1) {
            (*(gh_code *)0x28c024)(1);
            x003_msg_window((*(volatile u32 *)((u32)((u32)&s2s_line_c_06061510))) + 6,0x57,0x14,0x81);
            x003_windows_close_all();
            return -1;
          }
          sVar3 = fr.list[iVar9];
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
      ((s32 (*)())((u32)&s2s_line_c_0605E2AC))(-fr.price);
    }
    iVar5 = iVar5 + 1;
  } while (iVar5 < 2);
  iVar5 = x002_get_unit_record(param_1);
  *(gh_undefined1 *)(iVar5 + 0xa6) = 0;
  x002_unit_recalc(param_1);
  s1st_sound_cmd(0x101);
  ((s32 (*)())(&s2_line_c_0605E2D8))(0xf0,0x98);
  x003_msg_arg_set(param_1,1);
  s1st_jingle_wait();
  x003_msg_window((*(volatile u32 *)((u32)((u32)&s2s_line_c_06061510))) + 3,0x57,0x14,0x81);
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-10: X1SARA21 ---- */
extern int s2_sara21_06062AB8(void);
/* X1SARA21 0x06062AB8: LIB, 3 files */
LIBSYM(X1SARA21, 0x0606397C) extern u8 s2s_sara21_0606397C[];
LIBSYM(X1SARA21, 0x06063AD8) extern u8 s2s_sara21_06063AD8[];
LIBSYM(X1SARA21, 0x06063AE4) extern u8 s2s_sara21_06063AE4[];
LIBSYM(X1SARA21, 0x06063B0C) extern u8 s2s_sara21_06063B0C[];
LIBSYM(X1SARA21, 0x060663C4) extern u8 s2s_sara21_060663C4[];
LIB(X1SARA21, 0x06062AB8) int s2_sara21_06062AB8(void)
{
  int iVar1;
  int iVar2;
  int iVar3;
  gh_undefined2 *puVar4;
  gh_dword a1;
  
  if ((DEBUG_ONLY((*(volatile s8 *)0x06023A1E)) == '\0') || (iVar1 = x002_flag_test(0x151), iVar1 == 0)) {
    iVar1 = 0;
    if ((DEBUG_ONLY((*(volatile s8 *)0x06023A1E)) == '\0') || (iVar2 = x002_flag_test(0x154), iVar2 == 0)) {
      puVar4 = (gh_undefined2 *)((u32)((u32)&s2s_sara21_060663F4));
      do {
        iVar2 = s1st_vdp1_slot_find_free();
        *puVar4 = (short)iVar2;
        if (iVar1 < 3) {
LAB_06062b22:
          iVar2 = 0x18;
          iVar3 = 0x18;
        }
        else if (iVar1 == 4) {
          iVar2 = 0x28;
          iVar3 = 0x28;
        }
        else {
          iVar2 = 0;
          if (iVar1 == 5) goto LAB_06062b22;
          iVar3 = 0;
        }
        if (iVar2 != 0) {
          s1st_vdp1_slot_alloc((u16)((int)*puVar4),iVar2,iVar3,1,0,0x10);
        }
        iVar1 = iVar1 + 1;
        puVar4 = puVar4 + 1;
      } while (iVar1 < 6);
      (*(volatile u16 *)((u32)((u32)&s2s_sara21_060663FA))) = 0x56;
      iVar1 = 0;
      a1 = ((u32)((u32)&s2s_sara21_060639CC + 0x28));
      iVar2 = 0;
      do {
        ((s32 (*)())FN1ST(0x06015174))(0x11,iVar2 + ((u32)((u32)&s2s_sara21_0606397C)),((u32)(&s2_sara21_06062410)),1);
        iVar3 = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)*(gh_undefined2 *)(iVar1 * 2 + ((u32)((u32)&s2s_sara21_060663F4)))));
        *(int *)(a1 + 0x30) = iVar3;
        ((s32 (*)())FN1ST(0x06015174))(0x22,a1,0,1);
        a1 = a1 + 0x3c;
        iVar1 = iVar1 + 1;
        iVar2 = iVar2 + 0x28;
      } while (iVar1 < 3);
      (*(volatile u32 *)((u32)((u32)&s2s_sara21_06063AD8))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s2s_sara21_060663FA + 0x4)))));
      ((s32 (*)())FN1ST(0x060152A0))(0x22,((u32)((u32)&s2s_sara21_060639CC + 0xDC)),0);
      (*(volatile u32 *)((u32)((u32)&s2s_sara21_060639CC + 0xD0))) = ((s32 (*)())FN1ST(0x06013BEC))(4);
      ((s32 (*)())FN1ST(0x06015174))(0x33,((u32)((u32)&s2s_sara21_0606560C)),((u32)(&s2_sara21_06062774)),1);
      iVar1 = 1;
      iVar2 = 0x18;
      do {
        ((s32 (*)())FN1ST(0x060152A0))(0x33,iVar2 + ((u32)((u32)&s2s_sara21_0606560C)),0);
        iVar1 = iVar1 + 1;
        iVar2 = iVar2 + 0x18;
      } while (iVar1 < 6);
      ((s32 (*)())(&s2_sara21_0606227C))();
      ((s32 (*)())FN1ST(0x06015174))(0x11,((u32)((u32)&s2s_sara21_06063AE4)),((u32)(&s2_sara21_06062638)),1);
      (*(volatile u32 *)((u32)((u32)&s2s_sara21_06063B0C + 0x30))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s2s_sara21_060663FA + 0x2)))));
      ((s32 (*)())FN1ST(0x060152A0))(0x22,((u32)((u32)&s2s_sara21_06063B0C)),0);
      (*(volatile u32 *)((u32)((u32)&s2s_sara21_060663C4))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s2s_sara21_060663FA + 0x2)))));
      (*(volatile u32 *)((u32)((u32)&s2s_sara21_060663C4 + 0x4))) = (*(volatile u32 *)((u32)((u32)&s2s_sara21_060663C4)));
      (*(volatile u32 *)((u32)((u32)&s2s_sara21_060663C4 + 0x8))) = ((s32 (*)())FN1ST(0x06013BEC))(0x1e);
      (*(volatile u32 *)((u32)((u32)&s2s_sara21_060663C4 + 0xC))) = 0x640;
      (*(volatile u32 *)((u32)((u32)&s2s_sara21_060663C4 + 0x10))) = 2;
      (*(volatile u32 *)((u32)((u32)&s2s_sara21_060663C4 + 0x14))) = 1;
      ((s32 (*)())FN1ST(0x060152A0))(0x33,((u32)((u32)&s2s_sara21_060663C4)),0);
      (*(volatile u32 *)((u32)((u32)&s2s_sara21_060663C4 + 0x18))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s2s_sara21_060663FA + 0x2)))));
      (*(volatile u32 *)((u32)((u32)&s2s_sara21_060663C4 + 0x18))) = (*(volatile u32 *)((u32)((u32)&s2s_sara21_060663C4 + 0x18))) + 0x820;
      (*(volatile u32 *)((u32)((u32)&s2s_sara21_060663C4 + 0x1C))) = (*(volatile u32 *)((u32)((u32)&s2s_sara21_060663C4 + 0x18)));
      (*(volatile u32 *)((u32)((u32)&s2s_sara21_060663C4 + 0x20))) = ((s32 (*)())FN1ST(0x06013BEC))(0x1d);
      (*(volatile u32 *)((u32)((u32)&s2s_sara21_060663C4 + 0x20))) = (*(volatile u32 *)((u32)((u32)&s2s_sara21_060663C4 + 0x20))) + 800;
      (*(volatile u32 *)((u32)((u32)&s2s_sara21_060663C4 + 0x24))) = 0x230;
      (*(volatile u32 *)((u32)((u32)&s2s_sara21_060663C4 + 0x28))) = 2;
      (*(volatile u32 *)((u32)((u32)&s2s_sara21_060663C4 + 0x2C))) = 1;
      iVar2 = ((s32 (*)())FN1ST(0x060152A0))(0x33,((u32)((u32)&s2s_sara21_060663C4 + 0x18)),0);
    }
  }
  else {
    iVar2 = ((s32 (*)())(&s2_sara21_060629E4))();
  }
  return iVar2;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-10: X1SARA22 ---- */
extern int s2_sara22_060614E0(void);
/* X1SARA22 0x060614E0: LIB, 2 files */
LIBSYM(X1SARA22, 0x06060CA4) extern u8 s2s_sara22_06060CA4[];
LIBSYM(X1SARA22, 0x06060E38) extern u8 s2s_sara22_06060E38[];
LIBSYM(X1SARA22, 0x06061060) extern u8 s2s_sara22_06061060[];
LIBSYM(X1SARA22, 0x0606119C) extern u8 s2s_sara22_0606119C[];
LIBSYM(X1SARA22, 0x0606140C) extern u8 s2s_sara22_0606140C[];
LIBSYM(X1SARA22, 0x06062CE4) extern u8 s2s_sara22_06062CE4[];
LIBSYM(X1SARA22, 0x06062D5C) extern u8 s2s_sara22_06062D5C[];
LIBSYM(X1SARA22, 0x06062E04) extern u8 s2s_sara22_06062E04[];
LIBSYM(X1SARA22, 0x06062E10) extern u8 s2s_sara22_06062E10[];
LIBSYM(X1SARA22, 0x06062E40) extern u8 s2s_sara22_06062E40[];
LIBSYM(X1SARA22, 0x06062E4C) extern u8 s2s_sara22_06062E4C[];
LIBSYM(X1SARA22, 0x06062E74) extern u8 s2s_sara22_06062E74[];
LIBSYM(X1SARA22, 0x06063D90) extern u8 s2s_sara22_06063D90[];
LIBSYM(X1SARA22, 0x06064B48) extern u8 s2s_sara22_06064B48[];
LIBSYM(X1SARA22, 0x06064B78) extern u8 s2s_sara22_06064B78[];
LIBSYM(X1SARA22, 0x06064B7E) extern u8 s2s_sara22_06064B7E[];
LIBSYM(X1SARA22, 0x06064B80) extern u8 s2s_sara22_06064B80[];
LIB(X1SARA22, 0x060614E0) int s2_sara22_060614E0(void)
{
  int iVar1;
  int iVar2;
  int iVar3;
  gh_undefined2 *puVar4;
  gh_dword a1;
  
  if ((DEBUG_ONLY((*(volatile s8 *)0x06023A1E)) == '\0') || (iVar1 = x002_flag_test(0x151), iVar1 == 0)) {
    iVar1 = 0;
    if ((DEBUG_ONLY((*(volatile s8 *)0x06023A1E)) == '\0') || (iVar2 = x002_flag_test(0x154), iVar2 == 0)) {
      puVar4 = (gh_undefined2 *)((u32)((u32)&s2s_sara22_06064B78));
      do {
        iVar2 = s1st_vdp1_slot_find_free();
        *puVar4 = (short)iVar2;
        if (iVar1 < 3) {
LAB_0606154a:
          iVar2 = 0x18;
          iVar3 = 0x18;
        }
        else if (iVar1 == 4) {
          iVar2 = 0x28;
          iVar3 = 0x28;
        }
        else {
          iVar2 = 0;
          if (iVar1 == 5) goto LAB_0606154a;
          iVar3 = 0;
        }
        if (iVar2 != 0) {
          s1st_vdp1_slot_alloc((u16)((int)*puVar4),iVar2,iVar3,1,0,0x10);
        }
        iVar1 = iVar1 + 1;
        puVar4 = puVar4 + 1;
      } while (iVar1 < 6);
      (*(volatile u16 *)((u32)((u32)&s2s_sara22_06064B7E))) = 100;
      iVar1 = 0;
      a1 = ((u32)((u32)&s2s_sara22_06062D5C));
      iVar2 = 0;
      do {
        ((s32 (*)())FN1ST(0x06015174))(0x11,iVar2 + ((u32)((u32)&s2s_sara22_06062CE4)),((u32)((u32)&s2s_sara22_06060E38)),1);
        iVar3 = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)*(gh_undefined2 *)(iVar1 * 2 + ((u32)((u32)&s2s_sara22_06064B78)))));
        *(int *)(a1 + 0x30) = iVar3;
        ((s32 (*)())FN1ST(0x06015174))(0x22,a1,0,1);
        a1 = a1 + 0x3c;
        iVar1 = iVar1 + 1;
        iVar2 = iVar2 + 0x28;
      } while (iVar1 < 3);
      (*(volatile u32 *)((u32)((u32)&s2s_sara22_06062E40))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s2s_sara22_06064B80 + 0x2)))));
      ((s32 (*)())FN1ST(0x060152A0))(0x22,((u32)((u32)&s2s_sara22_06062E10)),0);
      (*(volatile u32 *)((u32)((u32)&s2s_sara22_06062E04))) = ((s32 (*)())FN1ST(0x06013BEC))(6);
      ((s32 (*)())FN1ST(0x06015174))(0x33,((u32)((u32)&s2s_sara22_06063D90)),((u32)((u32)&s2s_sara22_0606119C)),1);
      iVar1 = 1;
      iVar2 = 0x18;
      do {
        ((s32 (*)())FN1ST(0x060152A0))(0x33,iVar2 + ((u32)((u32)&s2s_sara22_06063D90)),0);
        iVar1 = iVar1 + 1;
        iVar2 = iVar2 + 0x18;
      } while (iVar1 < 6);
      ((s32 (*)())((u32)&s2s_sara22_06060CA4))();
      ((s32 (*)())FN1ST(0x06015174))(0x11,((u32)((u32)&s2s_sara22_06062E4C)),((u32)((u32)&s2s_sara22_06061060)),1);
      (*(volatile u32 *)((u32)((u32)&s2s_sara22_06062E74 + 0x30))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s2s_sara22_06064B80)))));
      ((s32 (*)())FN1ST(0x060152A0))(0x22,((u32)((u32)&s2s_sara22_06062E74)),0);
      (*(volatile u32 *)((u32)((u32)&s2s_sara22_06064B48))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s2s_sara22_06064B80)))));
      (*(volatile u32 *)((u32)((u32)&s2s_sara22_06064B48 + 0x4))) = (*(volatile u32 *)((u32)((u32)&s2s_sara22_06064B48)));
      (*(volatile u32 *)((u32)((u32)&s2s_sara22_06064B48 + 0x8))) = ((s32 (*)())FN1ST(0x06013BEC))(0x2a);
      (*(volatile u32 *)((u32)((u32)&s2s_sara22_06064B48 + 0xC))) = 0x640;
      (*(volatile u32 *)((u32)((u32)&s2s_sara22_06064B48 + 0x10))) = 2;
      (*(volatile u32 *)((u32)((u32)&s2s_sara22_06064B48 + 0x14))) = 1;
      ((s32 (*)())FN1ST(0x060152A0))(0x33,((u32)((u32)&s2s_sara22_06064B48)),0);
      (*(volatile u32 *)((u32)((u32)&s2s_sara22_06064B48 + 0x18))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s2s_sara22_06064B80)))));
      (*(volatile u32 *)((u32)((u32)&s2s_sara22_06064B48 + 0x18))) = (*(volatile u32 *)((u32)((u32)&s2s_sara22_06064B48 + 0x18))) + 0x820;
      (*(volatile u32 *)((u32)((u32)&s2s_sara22_06064B48 + 0x1C))) = (*(volatile u32 *)((u32)((u32)&s2s_sara22_06064B48 + 0x18)));
      (*(volatile u32 *)((u32)((u32)&s2s_sara22_06064B48 + 0x20))) = ((s32 (*)())FN1ST(0x06013BEC))(0x29);
      (*(volatile u32 *)((u32)((u32)&s2s_sara22_06064B48 + 0x20))) = (*(volatile u32 *)((u32)((u32)&s2s_sara22_06064B48 + 0x20))) + 800;
      (*(volatile u32 *)((u32)((u32)&s2s_sara22_06064B48 + 0x24))) = 0x230;
      (*(volatile u32 *)((u32)((u32)&s2s_sara22_06064B48 + 0x28))) = 2;
      (*(volatile u32 *)((u32)((u32)&s2s_sara22_06064B48 + 0x2C))) = 1;
      iVar2 = ((s32 (*)())FN1ST(0x060152A0))(0x33,((u32)((u32)&s2s_sara22_06064B48 + 0x18)),0);
    }
  }
  else {
    iVar2 = ((s32 (*)())((u32)&s2s_sara22_0606140C))();
  }
  return iVar2;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-10: X1SARA23 ---- */
extern int s2_sara23_0606076C(void);
/* X1SARA23 0x0606076C: LIB, 2 files */
LIBSYM(X1SARA23, 0x0605FF30) extern u8 s2s_sara23_0605FF30[];
LIBSYM(X1SARA23, 0x060600C4) extern u8 s2s_sara23_060600C4[];
LIBSYM(X1SARA23, 0x060602EC) extern u8 s2s_sara23_060602EC[];
LIBSYM(X1SARA23, 0x06060428) extern u8 s2s_sara23_06060428[];
LIBSYM(X1SARA23, 0x06060698) extern u8 s2s_sara23_06060698[];
LIBSYM(X1SARA23, 0x060628B4) extern u8 s2s_sara23_060628B4[];
LIBSYM(X1SARA23, 0x0606292C) extern u8 s2s_sara23_0606292C[];
LIBSYM(X1SARA23, 0x060629D4) extern u8 s2s_sara23_060629D4[];
LIBSYM(X1SARA23, 0x060629E0) extern u8 s2s_sara23_060629E0[];
LIBSYM(X1SARA23, 0x06062A10) extern u8 s2s_sara23_06062A10[];
LIBSYM(X1SARA23, 0x06062A1C) extern u8 s2s_sara23_06062A1C[];
LIBSYM(X1SARA23, 0x06062A44) extern u8 s2s_sara23_06062A44[];
LIBSYM(X1SARA23, 0x06063B7C) extern u8 s2s_sara23_06063B7C[];
LIBSYM(X1SARA23, 0x06064934) extern u8 s2s_sara23_06064934[];
LIBSYM(X1SARA23, 0x06064964) extern u8 s2s_sara23_06064964[];
LIBSYM(X1SARA23, 0x0606496A) extern u8 s2s_sara23_0606496A[];
LIBSYM(X1SARA23, 0x0606496C) extern u8 s2s_sara23_0606496C[];
LIB(X1SARA23, 0x0606076C) int s2_sara23_0606076C(void)
{
  int iVar1;
  int iVar2;
  int iVar3;
  gh_undefined2 *puVar4;
  gh_dword a1;
  
  if ((DEBUG_ONLY((*(volatile s8 *)0x06023A1E)) == '\0') || (iVar1 = x002_flag_test(0x151), iVar1 == 0)) {
    iVar1 = 0;
    if ((DEBUG_ONLY((*(volatile s8 *)0x06023A1E)) == '\0') || (iVar2 = x002_flag_test(0x154), iVar2 == 0)) {
      puVar4 = (gh_undefined2 *)((u32)((u32)&s2s_sara23_06064964));
      do {
        iVar2 = s1st_vdp1_slot_find_free();
        *puVar4 = (short)iVar2;
        if (iVar1 < 3) {
LAB_060607d6:
          iVar2 = 0x18;
          iVar3 = 0x18;
        }
        else if (iVar1 == 4) {
          iVar2 = 0x28;
          iVar3 = 0x28;
        }
        else {
          iVar2 = 0;
          if (iVar1 == 5) goto LAB_060607d6;
          iVar3 = 0;
        }
        if (iVar2 != 0) {
          s1st_vdp1_slot_alloc((u16)((int)*puVar4),iVar2,iVar3,1,0,0x10);
        }
        iVar1 = iVar1 + 1;
        puVar4 = puVar4 + 1;
      } while (iVar1 < 6);
      (*(volatile u16 *)((u32)((u32)&s2s_sara23_0606496A))) = 0x4e;
      iVar1 = 0;
      a1 = ((u32)((u32)&s2s_sara23_0606292C));
      iVar2 = 0;
      do {
        ((s32 (*)())FN1ST(0x06015174))(0x11,iVar2 + ((u32)((u32)&s2s_sara23_060628B4)),((u32)((u32)&s2s_sara23_060600C4)),1);
        iVar3 = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)*(gh_undefined2 *)(iVar1 * 2 + ((u32)((u32)&s2s_sara23_06064964)))));
        *(int *)(a1 + 0x30) = iVar3;
        ((s32 (*)())FN1ST(0x06015174))(0x22,a1,0,1);
        a1 = a1 + 0x3c;
        iVar1 = iVar1 + 1;
        iVar2 = iVar2 + 0x28;
      } while (iVar1 < 3);
      (*(volatile u32 *)((u32)((u32)&s2s_sara23_06062A10))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s2s_sara23_0606496C + 0x2)))));
      ((s32 (*)())FN1ST(0x060152A0))(0x22,((u32)((u32)&s2s_sara23_060629E0)),0);
      (*(volatile u32 *)((u32)((u32)&s2s_sara23_060629D4))) = ((s32 (*)())FN1ST(0x06013BEC))(4);
      ((s32 (*)())FN1ST(0x06015174))(0x33,((u32)((u32)&s2s_sara23_06063B7C)),((u32)((u32)&s2s_sara23_06060428)),1);
      iVar1 = 1;
      iVar2 = 0x18;
      do {
        ((s32 (*)())FN1ST(0x060152A0))(0x33,iVar2 + ((u32)((u32)&s2s_sara23_06063B7C)),0);
        iVar1 = iVar1 + 1;
        iVar2 = iVar2 + 0x18;
      } while (iVar1 < 6);
      ((s32 (*)())((u32)&s2s_sara23_0605FF30))();
      ((s32 (*)())FN1ST(0x06015174))(0x11,((u32)((u32)&s2s_sara23_06062A1C)),((u32)((u32)&s2s_sara23_060602EC)),1);
      (*(volatile u32 *)((u32)((u32)&s2s_sara23_06062A44 + 0x30))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s2s_sara23_0606496C)))));
      ((s32 (*)())FN1ST(0x060152A0))(0x22,((u32)((u32)&s2s_sara23_06062A44)),0);
      (*(volatile u32 *)((u32)((u32)&s2s_sara23_06064934))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s2s_sara23_0606496C)))));
      (*(volatile u32 *)((u32)((u32)&s2s_sara23_06064934 + 0x4))) = (*(volatile u32 *)((u32)((u32)&s2s_sara23_06064934)));
      (*(volatile u32 *)((u32)((u32)&s2s_sara23_06064934 + 0x8))) = ((s32 (*)())FN1ST(0x06013BEC))(0x22);
      (*(volatile u32 *)((u32)((u32)&s2s_sara23_06064934 + 0xC))) = 0x640;
      (*(volatile u32 *)((u32)((u32)&s2s_sara23_06064934 + 0x10))) = 2;
      (*(volatile u32 *)((u32)((u32)&s2s_sara23_06064934 + 0x14))) = 1;
      ((s32 (*)())FN1ST(0x060152A0))(0x33,((u32)((u32)&s2s_sara23_06064934)),0);
      (*(volatile u32 *)((u32)((u32)&s2s_sara23_06064934 + 0x18))) = ((s32 (*)())FN1ST(0x06013BEC))((u16)((int)(*(volatile u16 *)((u32)((u32)&s2s_sara23_0606496C)))));
      (*(volatile u32 *)((u32)((u32)&s2s_sara23_06064934 + 0x18))) = (*(volatile u32 *)((u32)((u32)&s2s_sara23_06064934 + 0x18))) + 0x820;
      (*(volatile u32 *)((u32)((u32)&s2s_sara23_06064934 + 0x1C))) = (*(volatile u32 *)((u32)((u32)&s2s_sara23_06064934 + 0x18)));
      (*(volatile u32 *)((u32)((u32)&s2s_sara23_06064934 + 0x20))) = ((s32 (*)())FN1ST(0x06013BEC))(0x21);
      (*(volatile u32 *)((u32)((u32)&s2s_sara23_06064934 + 0x20))) = (*(volatile u32 *)((u32)((u32)&s2s_sara23_06064934 + 0x20))) + 800;
      (*(volatile u32 *)((u32)((u32)&s2s_sara23_06064934 + 0x24))) = 0x230;
      (*(volatile u32 *)((u32)((u32)&s2s_sara23_06064934 + 0x28))) = 2;
      (*(volatile u32 *)((u32)((u32)&s2s_sara23_06064934 + 0x2C))) = 1;
      iVar2 = ((s32 (*)())FN1ST(0x060152A0))(0x33,((u32)((u32)&s2s_sara23_06064934 + 0x18)),0);
    }
  }
  else {
    iVar2 = ((s32 (*)())((u32)&s2s_sara23_06060698))();
  }
  return iVar2;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-10: X1SERM22 ---- */
extern void s2_serm22_0605FE08(gh_undefined4 param_1,gh_undefined4 param_2,gh_undefined4 param_3,gh_undefined4 param_4, gh_dword param_5);
/* X1SERM22 0x0605FE08: LIB, 2 files */
LIBSYM(X1SERM22, 0x0605F8A8) extern u8 s2s_serm22_0605F8A8[];
LIBSYM(X1SERM22, 0x0605F924) extern u8 s2s_serm22_0605F924[];
LIBSYM(X1SERM22, 0x06061D70) extern u8 s2s_serm22_06061D70[];
LIB(X1SERM22, 0x0605FE08) void s2_serm22_0605FE08(gh_undefined4 param_1,gh_undefined4 param_2,gh_undefined4 param_3,gh_undefined4 param_4, gh_dword param_5)
{
  gh_uint uVar1;
  int iVar2;
  
  if (param_5 == 0xffffffff) {
    uVar1 = s1st_rand16();
    iVar2 = uVar1 + ((int)uVar1 / 0xb + ((int)uVar1 >> 0x1f) + (gh_uint)((uVar1 & 0x80000000) != 0)) *
                    -0xb;
    if (iVar2 < 10) {
      param_5 = iVar2 + 0xa60;
    }
    else {
      param_5 = 0x908;
    }
  }
  (*(volatile u32 *)((u32)((u32)&s2s_serm22_06061160 + 0x14))) = 0;
  s1st_task_add(((u32)((u32)&s2s_serm22_0605F924)),0x100);
  (*(volatile u32 *)((u32)((u32)&s2s_serm22_06061D70))) = param_2;
  (*(volatile u32 *)((u32)((u32)&s2s_serm22_06061D70 + 0x4))) = param_3;
  (*(volatile u32 *)((u32)((u32)&s2s_serm22_06061D70 + 0x8))) = param_4;
  ((s32 (*)())((u32)&s2s_serm22_0605F8A8))(((u32)((u32)&s2s_serm22_06061D70)));
  s1st_sound_cmd(0x207);
  x022_wait(0xc);
  (*(volatile u32 *)0x06023B04) = param_5;
  x022_say(-1,0x80);
  (*(volatile u32 *)((u32)((u32)&s2s_serm22_06061D70 + 0x4))) = param_4;
  (*(volatile u32 *)((u32)((u32)&s2s_serm22_06061D70 + 0x8))) = param_3;
  ((s32 (*)())((u32)&s2s_serm22_0605F8A8))(((u32)((u32)&s2s_serm22_06061D70)));
  x002_flag_clear(0x141);
  x022_wait(3);
  s1st_sound_cmd(0x216);
  s1st_task_remove(((u32)((u32)&s2s_serm22_0605F924)));
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-10: X1SO_1FA ---- */
extern gh_undefined4 s2_so_1fa_0605E06C(int param_1);
/* X1SO_1FA 0x0605E06C: LIB, 2 files */
LIBSYM(X1SO_1FA, 0x06063E10) extern u8 s2s_so_1fa_06063E10[];
LIB(X1SO_1FA, 0x0605E06C) gh_undefined4 s2_so_1fa_0605E06C(int param_1)
{
  int iVar1;
  gh_dword dVar2;
  gh_dword dVar3;
  short sVar4;
  int iVar5;
  int iVar6;
  gh_dword dVar7;
  
  iVar1 = ((s32 (*)())0x0605450C)(0x14);
  dVar7 = 0x600000;
  iVar5 = *(int *)(param_1 + 0xc);
  sVar4 = (short)((int)*(short *)(param_1 + 8) >> 12);
  iVar6 = *(int *)(param_1 + 0x14);
  if (sVar4 == 4) {
    dVar2 = s1st_slMulFX(0x1000000,*(int *)(param_1 + 0x6c));
    iVar5 = *(int *)(param_1 + 0xc);
  }
  else {
    if (sVar4 == -8) {
      dVar3 = s1st_slMulFX(0x1000000,*(int *)(param_1 + 0x6c));
      iVar5 = iVar5 - 0x300000;
      iVar6 = *(int *)(param_1 + 0x14) - dVar3;
      goto LAB_0605e10a;
    }
    if (sVar4 == -4) {
      dVar2 = s1st_slMulFX(0x1000000,*(int *)(param_1 + 0x6c));
      iVar5 = *(int *)(param_1 + 0xc) - dVar2;
    }
    else {
      if (sVar4 == 0) {
        dVar3 = s1st_slMulFX(0x1000000,*(int *)(param_1 + 0x6c));
        iVar6 = *(int *)(param_1 + 0x14);
        iVar5 = iVar5 - 0x300000;
        goto LAB_0605e10a;
      }
      iVar5 = iVar5 - 0x300000;
      dVar2 = dVar7;
    }
  }
  iVar6 = iVar6 - 0x300000;
  dVar3 = dVar7;
  dVar7 = dVar2;
LAB_0605e10a:
  if ((((iVar5 < *(int *)(iVar1 + 0xc)) && (*(int *)(iVar1 + 0xc) < (int)(iVar5 + dVar7))) &&
      (iVar6 < *(int *)(iVar1 + 0x14))) && (*(int *)(iVar1 + 0x14) < (int)(iVar6 + dVar3))) {
    (*(volatile u32 *)((u32)((u32)&s2s_so_1fa_06063E10))) = param_1;
    *(*(u32 *volatile *)0x0602A06C) = 0x11;
  }
  return 1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-10: X1BTL201 ---- */
extern char s2_btl201_060609D0(int pa,int pb,int pc);
/* X1BTL201 0x060609D0: LIB, 22 files */
LIB(X1BTL201, 0x060609D0) char s2_btl201_060609D0(int pa,int pb,int pc)
{
  /* funcdiff: --nargs 060701EC=1,060718FC=1 */  /* x012 export 41 (unit trigger mask getter) reads r4 only; the original leaves the callee's r5-r7 there */
  u32 pipe_frame[75];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  gh_ushort uVar3;
  char cVar4;
  int a1;
  int a0;
  
  short param_2 = (s16)pb;
  a0 = (int)(s16)pa;
  a1 = (int)(s16)pc;
  iVar1 = ((s32 (*)())(&s2_btl201_06060884))((s16)(a0));
  if (iVar1 == 0) {
    cVar4 = '\0';
  }
  else {
    iVar2 = x012_e41((s16)(a0));
    uVar3 = (gh_ushort)iVar2;
    cVar4 = '\0';
    (*(short *)((u8 *)pipe_frame + 0x128)) = 0;
    ((short *)((u8 *)pipe_frame + 0x12A))[0] = 0;
    iVar2 = x012_AI((int)*(char *)(a1 * 4 + iVar1 + 0x13) & 0x7f,(int)((short *)((u8 *)pipe_frame + 0x0)),(int)&(*(short *)((u8 *)pipe_frame + 0x128)),
                    (int)((short *)((u8 *)pipe_frame + 0x94)),(int)((short *)((u8 *)pipe_frame + 0x12A)));
    if ((short)iVar2 == 1) {
      iVar2 = 0;
      if (0 < (*(short *)((u8 *)pipe_frame + 0x128))) {
        do {
          if (((short *)((u8 *)pipe_frame + 0x0))[iVar2] == param_2) {
            cVar4 = '\x01';
            break;
          }
          iVar2 = (int)(short)((short)iVar2 + 1);
        } while (iVar2 < (*(short *)((u8 *)pipe_frame + 0x128)));
      }
    }
    if (cVar4 == '\0') {
      iVar2 = 0;
      if (0 < ((short *)((u8 *)pipe_frame + 0x12A))[0]) {
        do {
          if (((short *)((u8 *)pipe_frame + 0x94))[iVar2] == param_2) {
            cVar4 = '\x01';
            break;
          }
          iVar2 = (int)(short)((short)iVar2 + 1);
        } while (iVar2 < ((short *)((u8 *)pipe_frame + 0x12A))[0]);
      }
    }
    if (cVar4 == '\x01') {
      iVar1 = ((s32 (*)())0x06020C6C)(1,a1);
      uVar3 = uVar3 | (gh_ushort)iVar1;
    }
    else if (((int)*(char *)(a1 * 4 + iVar1 + 0x13) & 0x80U) != 0) {
      iVar1 = ((s32 (*)())0x06020C6C)(1,a1);
      uVar3 = ~(gh_ushort)iVar1 & uVar3;
    }
    x012_unit_set_trigger_mask((s16)(a0),(s16)((int)(short)uVar3));
  }
  return cVar4;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-10: X1BTL230 ---- */
extern int s2_btl230_0605E4EC(void);
/* X1BTL230 0x0605E4EC: LIB, 8 files */
LIB(X1BTL230, 0x0605E4EC) int s2_btl230_0605E4EC(void)
{
  /* funcdiff: --stub 06070030=0,06070060=0,06070468=0,0605E568=0 --nargs 06070030=2,06070060=1,06070468=0 */  /* cutscene child stubbed, so only its call is compared */
  u32 tbl1;
  u32 tbl2;
  int iVar1;

  bank_s2_file_load(0x173,0);
  s1st_fade_to_black(0x73,0x1e);
  s1st_fade_wait();
  x002_cutscene_begin();
  ((s32 (*)())0x06070468)();
  tbl1 = ((u32)((u32)&s2s_btl230_060622AC + 0x48));
  x012_range_from_cost(tbl1,0x2d0000);
  tbl2 = tbl1 - 0x30;   /* the second table is 0x30 below the first */
  x012_battle_deploy(tbl2);  ((s32 (*)())(&s2_btl230_0605E568))();
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-10: X1SHOP_T ---- */
extern void s2_shop_t_06060F40(gh_uint param_1,int param_2,int param_3,gh_undefined4 param_4);
/* X1SHOP_T 0x06060F40: LIB, 3 files */
LIB(X1SHOP_T, 0x06060F40) void s2_shop_t_06060F40(gh_uint param_1,int param_2,int param_3,gh_undefined4 param_4)
{
  /* funcdiff: --steps 2000000 --set 06065B40=0000098a,06067210=0000098a,06067660=0000098a,060643E0=00000000,060656C0=00000000,06065AF4=00000000 --stub 060368D8=0,060368E4=0 --nargs 060368D8=4,060368E4=4 */
  /* X003's print_msg and print_number stubbed, so their calls are compared by their arguments: in X1STIN's state 13 of the 18 grid runs never left X003's printing in the original either, and two stopped at other points of it (10 Nov 2026; with the two stubbed all 18 return and agree). The item window (X1SHOP_T 060643E0, X1STIN 060656C0, X1S_RM51 06065AF4) none yet, so the function opens its own, as when the shop starts. The shop text base (X1SHOP_T 06065B40, X1STIN 06067210, X1S_RM51 06067660: each file's own address, the others poke unrelated RAM in it) is set by the shop entry ((s32 (*)())(&s2_shop_t_06062F6C)) (e.g. 98A); the grid's junk there made the engine's print loop on a junk message id and the two versions stopped mid-loop at different points; with a valid base they return and every call is compared. --steps 2000000 for the copy whose base address the list cannot name */
  gh_byte bVar1;
  gh_ushort *puVar2;
  gh_ushort uVar3;
  int iVar4;
  gh_byte *pbVar5;
  
  switch(param_3) {
  default:
    puVar2 = (gh_ushort *)x002_item_data(param_1 & 0x1ff);
    uVar3 = *puVar2;
    iVar4 = 0x58;
    goto LAB_06061002;
  case 1:
    puVar2 = (gh_ushort *)x002_item_data(param_1 & 0x1ff);
    param_2 = (gh_uint)*puVar2 * param_2 * 3;
    if (param_2 < 0) {
      param_2 = param_2 + 3;
    }
    param_2 = param_2 >> 2;
    break;
  case 2:
    puVar2 = (gh_ushort *)x002_item_data(param_1 & 0x1ff);
    param_2 = (gh_uint)*puVar2 * param_2;
    if (param_2 < 0) {
      param_2 = param_2 + 3;
    }
    param_2 = param_2 >> 2;
    break;
  case 4:
    puVar2 = (gh_ushort *)x002_item_data(param_1 & 0x1ff);
    uVar3 = *puVar2;
    iVar4 = 0xa5;
LAB_06061002:
    param_2 = (gh_uint)uVar3 * param_2;
    goto LAB_06061006;
  case 5:
  case 7:
    ((s32 (*)())(&s2_shop_t_06062104))(param_1 & 0x1ff);
    param_2 = (*(volatile u32 *)((u32)((u32)&s2s_shop_t_06064980)));
  }
  iVar4 = 0xa5;
LAB_06061006:
  if ((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643E0))) == 0) {
    (*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643E0))) = x003_window_open(iVar4,0x9b,0x9c,0x1e,0);
    if ((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643E0))) == 0) {
      return;
    }
  }
  else {
    x003_window_clear((*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643E0))));
  }
  if (param_1 == 0xffffffff) {
    return;
  }
  x003_print_msg((param_1 & 0x1ff) + 0x4fb,(*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643E0))),0,0);
  iVar4 = ((s32 (*)())(&s2_shop_t_06061930))(param_1,param_4,param_3);
  if (iVar4 == 0) {
    if (param_3 == 1) {
      x003_print_msg((*(volatile u32 *)((u32)((u32)&s2s_shop_t_06065B40))) + 7,(*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643E0))),6,0x10);
      return;
    }
    if (param_3 == 2) {
      x003_print_msg((*(volatile u32 *)((u32)((u32)&s2s_shop_t_06065B40))) + 8,(*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643E0))),6,0x10);
      return;
    }
    if ((param_3 - 4U < 2) || (param_3 == 7)) {
      x003_print_msg((*(volatile u32 *)((u32)((u32)&s2s_shop_t_06065B40))) + 9,(*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643E0))),8,0x10);
      return;
    }
  }
  else {
    if (iVar4 == 2) {
      x003_print_msg((*(volatile u32 *)((u32)((u32)&s2s_shop_t_06065B40))) + 10,(*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643E0))),8,0x10);
      return;
    }
    if (iVar4 == 3) {
      x003_print_msg((*(volatile u32 *)((u32)((u32)&s2s_shop_t_06065B40))) + 0xb,(*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643E0))),8,0x10);
      return;
    }
  }
  x003_print_msg((*(volatile u32 *)((u32)((u32)&s2s_shop_t_06065B40))),(*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643E0))),0x46,0x10);
  x003_print_number(param_2,7,(*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643E0))),0x48,0x10);
  x003_print_msg((*(volatile u32 *)((u32)((u32)&s2s_shop_t_06065B40))) + 4,(*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643E0))),0x90,0x10);
  iVar4 = x002_item_data(param_1);
  if ((gh_byte)(*(char *)(iVar4 + 2) - 10U) < 0x5a) {
    x003_print_msg(0xbc,(*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643E0))),0,0x10);
    pbVar5 = (gh_byte *)(iVar4 + 5);
    bVar1 = *pbVar5;
    x003_print_number((int)(char)bVar1 & 0xfU,1,(*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643E0))),0x18,0x10);
    if (((int)(char)bVar1 & 0xfU) != (gh_uint)(*pbVar5 >> 4)) {
      x003_print_msg(0xbd,(*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643E0))),0x2b,0x10);
      x003_print_number((gh_uint)(*pbVar5 >> 4),1,(*(volatile u32 *)((u32)((u32)&s2s_shop_t_060643E0))),0x2c,0x10);
    }
  }
  return;
}

/* ---- 10 Nov 2026, by hand: sc_view_rect_task (lib_town3.c) as 6 of S2's rooms (X1SERM21-23, X1S_RM51-53) have it ---- */
/* Their rectangle is x0, z0, x1, z1, where S3's (and the disc's other rooms') is x0, x1, z0, z1: lib_town3.c's
 * block, whose copy this is by its instructions, would bind its sc_view_rect at three addresses there and stays
 * original, as this one does in the other rooms; each copy links to the block that binds its names once */
LIBSYM(X1S_RM53, 0x0605F2B4) extern void sc_view_set(s32 on, s32 a, s32 b, s32 c, s32 d);
LIBSYM(X1S_RM53, 0x06061C9C) extern s16 s2s_view_rect_xz[4];     /* x0, z0, x1, z1 */
LIB(X1S_RM53, 0x0605E734) void s2_view_rect_task_xz(void)
{
    x006_map_set_visible_rect(1, s2s_view_rect_xz[0], s2s_view_rect_xz[1], s2s_view_rect_xz[2], s2s_view_rect_xz[3]);
    sc_view_set(1, s2s_view_rect_xz[0], s2s_view_rect_xz[1], s2s_view_rect_xz[2], s2s_view_rect_xz[3]);
}

#pragma GCC diagnostic pop   /* scene_pipe.py adds its blocks above this line */
