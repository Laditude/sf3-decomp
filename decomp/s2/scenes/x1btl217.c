/* X1BTL217.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_05544 ((s32 (*)())FN1ST(0x06005544))
#define s1st_09A64 ((s32 (*)())0x06009A64)
#define s1st_09ADC ((s32 (*)())0x06009ADC)
#define s1st_15650 ((s32 (*)())0x06015650)
#define s1st_15676 ((s32 (*)())0x06015676)
#define s1st_C9F4 ((s32 (*)())FN1ST(0x0600C9F4))
#define s1st_fade_white ((s32 (*)())FN1ST(0x06014284))
#define s1st_print_hex ((s32 (*)())FN1ST(0x0600D2B4))
#define x007_unit_obj ((s32 (*)())0x0605450C)
#define x007_unit_vanish ((s32 (*)())0x060545C0)
#define f_0605E1EC ((s32 (*)())FN(0x0605E1EC))
#define f_0605E290 ((s32 (*)())FN(0x0605E290))
#define f_0605E3A4 ((s32 (*)())FN(0x0605E3A4))
#define f_0605E450 ((s32 (*)())FN(0x0605E450))
#define f_0605F130 ((s32 (*)())FN(0x0605F130))
#define f_0605FEF0 ((s32 (*)())FN(0x0605FEF0))
#define f_06060CCC ((s32 (*)())FN(0x06060CCC))
#define f_06060E4C ((s32 (*)())FN(0x06060E4C))
#define f_060611CC ((s32 (*)())FN(0x060611CC))
#define f_060614C0 ((s32 (*)())FN(0x060614C0))
#define f_060614F4 ((s32 (*)())FN(0x060614F4))
#define f_0606166C ((s32 (*)())FN(0x0606166C))
#define f_060617A0 ((s32 (*)())FN(0x060617A0))
undefined4 f_0605E534(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
undefined4 f_0605E600(int param_1);
undefined4 f_0605E714(void);
undefined4 f_0605E730(void);
undefined4 f_0605E76C(void);
int f_0605E7EC(uint param_1,undefined4 param_2,int param_3,int param_4);
void f_0605E858(void);
void f_0605ED50(int param_1,int param_2,undefined4 param_3);
void f_0605EDD0(short *param_1);
void f_0605EE3C(void);
void f_0605EEB8(void);
void f_0605EEDC(void);
void f_0605F09C(void);
undefined4 f_0606047C(short param_1,undefined4 param_2,undefined4 param_3,undefined2 *param_4, undefined2 *param_5);
int f_06060794(short param_1,int param_2,int param_3,int param_4,short param_5,int param_6,int param_7,int param_8);
void f_06060870(short param_1,int param_2,short param_3);
int f_060609B8(short param_1,short param_2,short param_3,short param_4,short param_5,int param_6, int param_7);
int f_06060A88(short param_1,int param_2,undefined4 param_3);
int f_06060B38(short param_1,int param_2,undefined4 param_3);
int f_06060B6C(short param_1,int param_2,undefined4 param_3);
int f_06060BE8(short param_1,int param_2,undefined4 param_3);
void f_060612D8(void);
int f_06061528(int *param_1,int *param_2,int param_3,int param_4);
void f_060617E0(void);

ORIG(0x0605E534) undefined4 f_0605E534(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x81d);
  if (iVar1 == 0) {
    iVar1 = x002_get_unit_record(0x22);
    *(undefined1 *)(iVar1 + 0xa5) = 1;
  }
  f_0605EEDC();
  if ((*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x02') && (iVar1 = x002_flag_test(0x81f), iVar1 != 0)) {
    iVar1 = x002_flag_test(0x81e);
    if ((iVar1 == 0) && (iVar1 = x002_flag_test(0x300), iVar1 != 0)) {
      x002_cutscene_begin();
      (*(volatile u32 *)0x06023B04) = 0x9fe;
      x012_e19(-1,0x80,param_3,param_4);
      x002_flag_set(0x81e);
      ((s32 (*)())f_0605E858)(0);
      x002_cutscene_end();
    }
  }
  return 0;
}

ORIG(0x0605E600) undefined4 f_0605E600(int param_1)
{
  int iVar1;
  undefined1 uVar2;
  
  f_0605F130();
  iVar1 = f_0605E1EC(param_1);
  if (iVar1 != 0) {
    uVar2 = 4;
    if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x04') {
      uVar2 = *(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x102);
    }
    iVar1 = x012_unit_move_to_group((s16)((int)(short)param_1),(u8)((int)uVar2),(s16)((int)(short)iVar1));
    x007_unit_vanish(param_1);
    if ((short)iVar1 == 1) {
      iVar1 = x002_flag_test(0x22d);
      if (iVar1 == 0) {
        s1st_debug_print(0x605e5f4,0x18,0x18);
        x002_flag_set(0x22d);
        x002_flag_set(0x27e);
        x002_flag_set(0x932);
      }
    }
    else {
      iVar1 = x002_get_unit_record(param_1);
      *(undefined2 *)(iVar1 + 0x82) = 0;
      *(undefined1 *)(iVar1 + 0x99) = 0;
    }
  }
  if (((*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x04') && (iVar1 = x002_flag_test(0x81e), iVar1 == 0))
     && (iVar1 = f_0605E290(), iVar1 == 0)) {
    f_0605F09C();
    x002_flag_set(0x300);
  }
  f_0605E450();
  return 0;
}

ORIG(0x0605E714) undefined4 f_0605E714(void)
{
  f_06060CCC();
  x002_force_party_resize(0xc);
  return 0;
}

ORIG(0x0605E730) undefined4 f_0605E730(void)
{
  int iVar1;
  
  f_06060CCC();
  iVar1 = x002_flag_test(0x81f);
  if (iVar1 != 0) {
    x002_flag_set(0x81e);
  }
  x002_force_party_resize(0xc);
  return 0;
}

ORIG(0x0605E76C) undefined4 f_0605E76C(void)
{
  int iVar1;
  
  f_06060CCC();
  iVar1 = x002_flag_test(0x81f);
  if (iVar1 != 0) {
    x002_flag_set(0x81e);
  }
  x002_force_party_resize(0xc);
  return 0;
}

ORIG(0x0605E7EC) int f_0605E7EC(uint param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  int iVar2;
  
  iVar1 = f_0605E1EC();
  if (param_1 == *(byte *)((*(volatile u32 *)0x0602A054) + 0x100)) {
    iVar2 = 0;
    if (iVar1 != 0) {
      x002_cutscene_begin();
      (*(volatile u32 *)0x06023B04) = 0x9fd;
      x012_e19(0x3c,0x80,param_3,param_4);
      x002_cutscene_end();
      iVar2 = iVar1;
    }
  }
  else {
    iVar2 = 0;
  }
  return iVar2;
}

ORIG(0x0605E858) void f_0605E858(void)
{
  int iVar1;
  
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x02') {
    iVar1 = x002_flag_test(0x81f);
    if (iVar1 == 0) {
      (*(volatile u8 *)0x060B866C) = 0x3a;
    }
    else {
      f_0605E3A4(0x2c,0x19);
      iVar1 = f_0605FEF0(0x87);
      *(undefined1 *)(iVar1 + 0x5c) = 0;
      x002_flag_set(0x932);
    }
    x002_flag_set(0x2ff);
    f_0605EEB8();
  }
  else {
    iVar1 = x002_flag_test(0x281);
    if (iVar1 == 0) {
      (*(volatile u8 *)0x060B672D) = 0;
      (*(volatile u8 *)0x060B672F) = 0;
      (*(volatile u8 *)0x060B6731) = 0;
    }
    iVar1 = x002_flag_test(0x282);
    if (iVar1 == 0) {
      (*(volatile u8 *)0x060B69AD) = 0;
      (*(volatile u8 *)0x060B69AF) = 0;
      (*(volatile u8 *)0x060B69B1) = 0;
    }
    x002_flag_clear(0x2ff);
    (*(volatile u8 *)0x060B642F) = 2;
    (*(volatile u8 *)0x060B64AF) = 2;
    (*(volatile u8 *)0x060B8217) = 0x6a;
    (*(volatile u8 *)0x060B8257) = 0x6a;
    (*(volatile u8 *)0x060B80DB) = 0x62;
    (*(volatile u8 *)0x060B80DC) = 0x62;
    (*(volatile u8 *)0x060B868B) = 99;
    (*(volatile u8 *)0x060B85C9) = 100;
    iVar1 = x002_flag_test(0x81d);
    if ((iVar1 == 0) && (iVar1 = x007_unit_obj(0x22), iVar1 != 0)) {
      x005_obj_set_anim(iVar1,5);
    }
  }
  return;
}

ORIG(0x0605ED50) void f_0605ED50(int param_1,int param_2,undefined4 param_3)
{
  u32 pipe_frame[13];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  
  iVar1 = x007_unit_obj(param_1);
  iVar2 = x007_unit_obj(param_2);
  if ((iVar1 != 0) && (iVar2 != 0)) {
    (*(undefined4 *)((u8 *)pipe_frame + 0x0)) = *(undefined4 *)(iVar1 + 0xc);
    (*(int *)((u8 *)pipe_frame + 0x4)) = *(int *)(iVar1 + 0x10) - 0x700000;
    (*(undefined4 *)((u8 *)pipe_frame + 0x8)) = *(undefined4 *)(iVar1 + 0x14);
    (*(undefined4 *)((u8 *)pipe_frame + 0xC)) = *(undefined4 *)(iVar2 + 0xc);
    (*(int *)((u8 *)pipe_frame + 0x10)) = *(int *)(iVar2 + 0x10) - 0x700000;
    (*(undefined4 *)((u8 *)pipe_frame + 0x14)) = *(undefined4 *)(iVar2 + 0x14);
    f_06061528(&(*(undefined4 *)((u8 *)pipe_frame + 0x0)),&(*(undefined4 *)((u8 *)pipe_frame + 0xC)),param_3,0x20);
    f_06061528(&(*(undefined4 *)((u8 *)pipe_frame + 0x0)),&(*(undefined4 *)((u8 *)pipe_frame + 0xC)),param_3,0x20);
    f_06061528(&(*(undefined4 *)((u8 *)pipe_frame + 0x0)),&(*(undefined4 *)((u8 *)pipe_frame + 0xC)),param_3,0x20);
  }
  return;
}

ORIG(0x0605EDD0) void f_0605EDD0(short *param_1)
{
  u32 pipe_frame[65];   /* the stack locals at Ghidra's offsets */
  int *piVar1;
  int iVar2;
  short *psVar3;
  int iVar4;
  
  piVar1 = ((int *)((u8 *)pipe_frame + 0x0));
  iVar4 = (int)*param_1;
  iVar2 = 0;
  if (0 < iVar4) {
    do {
      psVar3 = param_1 + 1;
      param_1 = param_1 + 2;
      *piVar1 = (*psVar3 * 0x20 + 0x10) * 0x10000;
      piVar1[1] = 0xff900000;
      iVar2 = iVar2 + 1;
      piVar1[2] = (*param_1 * 0x20 + 0x10) * 0x10000;
      piVar1 = piVar1 + 3;
    } while (iVar2 < iVar4);
  }
  f_0606166C(((int *)((u8 *)pipe_frame + 0x0)),iVar4 + -1,0x20);
  f_0606166C(((int *)((u8 *)pipe_frame + 0x0)),iVar4 + -1,0x20);
  return;
}

ORIG(0x0605EE3C) void f_0605EE3C(void)
{
  byte bVar1;
  
  bVar1 = *(byte *)((*(volatile u32 *)0x0602A054) + 0x11f);
  if (bVar1 != 0) {
    if ((bVar1 & 1) == 0) {
      f_0605ED50(0x94,0x91,8);
      if (2 < bVar1) {
        f_0605ED50(0x93,0x92,5);
      }
    }
    else {
      f_0605EDD0(0x6062418);
      if (2 < bVar1) {
        f_0605EDD0(0x6062436);
        f_0605EDD0(0x6062458);
      }
    }
  }
  return;
}

ORIG(0x0605EEB8) void f_0605EEB8(void)
{
  undefined4 uVar1;
  
  (*(volatile u32 *)0x06064EA0) = 1;
  f_060611CC();
  uVar1 = ((s32 (*)())f_0605EE3C)();
  return;
}

ORIG(0x0605EEDC) void f_0605EEDC(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x114);
  if ((iVar1 != 0) && (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) != '\x04')) {
    if ((*(volatile u32 *)0x06064EA0) != 0) {
      f_060617A0();
      (*(volatile u32 *)0x06064EA0) = 0;
    }
    s1st_fade_white(0x73,5);
    s1st_wait_frames(5);
    s1st_sound_cmd(0x248);
    f_0605EEB8();
    s1st_fade_in(0x73,0x1e);
    s1st_wait_frames(0x1e);
  }
  return;
}

ORIG(0x0605F09C) void f_0605F09C(void)
{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  do {
    iVar1 = x002_get_unit_record(iVar2);
    if ((*(char *)(iVar1 + 0x98) == '\x04') && (0 < *(short *)(iVar1 + 0x82))) {
      x012_unit_move_to_group((int)(short)iVar2,(u8)((int)*(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x102)),10);
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0x3c);
  iVar2 = 0x80;
  do {
    iVar1 = x002_get_unit_record(iVar2);
    if ((*(char *)(iVar1 + 0x98) == '\x04') && (0 < *(short *)(iVar1 + 0x82))) {
      *(short *)(iVar1 + 0x82) = 0;
      *(undefined1 *)(iVar1 + 0x99) = 0;
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0xbc);
  return;
}

ORIG(0x0606047C) undefined4 f_0606047C(short param_1,undefined4 param_2,undefined4 param_3,undefined2 *param_4, undefined2 *param_5)
{
  /* funcdiff: --stub 060111C0=0,0607000C=0,06070024=0,06070288=0,06070294=0x60e0000,060702A0=0 --nargs 060111C0=1,0607000C=1,06070024=3,06070288=0,06070294=2,060702A0=2 --stub-captured */
  /* scene_test's automatic stubs with X012's register counts: an AI target picker (battle code, X012 at 0x06070000)
   * whose only wait is a debug print's, so the automatic rule took X022's (11 Nov 2026: occ_get compared r6/r7) */
  int iVar1;
  undefined1 uVar4;
  undefined4 uVar2;
  undefined2 uVar3;
  char cVar5;
  int iVar6;
  
  iVar6 = (int)param_1;
  if (iVar6 == 0x20) {
    iVar1 = x002_get_unit_record(0x20);
    iVar1 = x002_get_unit_record((u8)((int)*(undefined1 *)(iVar1 + 0x47)));
    if (*(short *)(iVar1 + 0x82) < 1) {
      iVar1 = x002_get_unit_record(0x20);
      uVar4 = f_06060E4C();
      *(undefined1 *)(iVar1 + 0x47) = uVar4;
    }
  }
  switch(iVar6) {
  case 0x89:
  case 0x8a:
    cVar5 = *(char *)((*(volatile u32 *)0x0602A054) + 0x11f);
    goto LAB_0606050c;
  default:
    return 0;
  case 0x8f:
    if ((*(byte *)((*(volatile u32 *)0x0602A054) + 0x11f) & 1) != 1) {
      return 0;
    }
    uVar3 = f_06060A88((s16)(iVar6),param_4 + 4,0);
    param_4[3] = uVar3;
    *param_4 = 1;
    param_4[1] = 0x3c;
    param_4[2] = 1;
    goto LAB_0606065a;
  case 0x90:
  case 0x93:
    goto LAB_0606066a;
  case 0x91:
    if (*(byte *)((*(volatile u32 *)0x0602A054) + 0x11f) < 2) {
      return 0;
    }
    if ((*(byte *)((*(volatile u32 *)0x0602A054) + 0x11f) & 1) != 0) {
      return 0;
    }
    uVar3 = f_06060B38((s16)(iVar6),param_4 + 4,0);
    param_4[3] = uVar3;
    *param_4 = 1;
    param_4[1] = 0x3c;
    uVar3 = 2;
    break;
  case 0x92:
    if (*(byte *)((*(volatile u32 *)0x0602A054) + 0x11f) < 4) {
      return 0;
    }
    if ((*(byte *)((*(volatile u32 *)0x0602A054) + 0x11f) & 1) != 0) {
      return 0;
    }
    uVar3 = f_06060BE8((s16)(iVar6),param_4 + 4,0);
    param_4[3] = uVar3;
    *param_4 = 1;
    param_4[1] = 0x3c;
    uVar3 = 4;
    break;
  case 0x94:
    if (*(byte *)((*(volatile u32 *)0x0602A054) + 0x11f) < 3) {
      return 0;
    }
    if ((*(byte *)((*(volatile u32 *)0x0602A054) + 0x11f) & 1) != 1) {
      return 0;
    }
    uVar3 = f_06060B6C((s16)(iVar6),param_4 + 4,0);
    param_4[3] = uVar3;
    *param_4 = 1;
    param_4[1] = 0x3c;
    uVar3 = 3;
    break;
  case 0x95:
  case 0x96:
  case 0x97:
  case 0x98:
    iVar6 = x002_get_unit_record((s16)(iVar6));
    cVar5 = *(char *)(iVar6 + 1);
LAB_0606050c:
    if (cVar5 == '\x01') {
LAB_0606066a:
      *param_4 = 99;
      param_4[3] = 0;
      param_4[4] = 0xffff;
      *param_5 = 0xffff;
      param_5[1] = 0xffff;
      uVar2 = 1;
    }
    else {
      uVar2 = 0;
    }
    return uVar2;
  case 0x99:
  case 0x9a:
    x002_flag_set(0x932);
    return 0;
  }
  param_4[2] = uVar3;
LAB_0606065a:
  *param_5 = 0xffff;
  param_5[1] = 0xffff;
  return 1;
}

ORIG(0x06060794) __attribute__((optimize("no-tree-switch-conversion,no-jump-tables"))) int f_06060794(short param_1,int param_2,int param_3,int param_4,short param_5,int param_6,int param_7,int param_8)
{
  /* funcdiff: --stub 060111C0=0,0607000C=0,06070024=0,06070288=0,06070294=0x60e0000,060702A0=0 --nargs 060111C0=1,0607000C=1,06070024=3,06070288=0,06070294=2,060702A0=2 --stub-captured */
  /* scene_test's automatic stubs with X012's register counts: an AI target picker (battle code, X012 at 0x06070000)
   * whose only wait is a debug print's, so the automatic rule took X022's (11 Nov 2026: occ_get compared r6/r7) */
  code *pcVar1;
  short sVar2;
  
  if (param_5 == 5) {
    pcVar1 = (code *)FN(0x06060A88);
  }
  else if (param_5 == 6) {
    pcVar1 = (code *)FN(0x06060B38);
  }
  else if (param_5 == 7) {
    pcVar1 = (code *)FN(0x06060B6C);
  }
  else {
    if (param_5 != 8) {
      return -1;
    }
    pcVar1 = (code *)FN(0x06060BE8);
  }
  sVar2 = (*pcVar1)((int)param_1,param_7,param_8);
  return (int)sVar2;
}

ORIG(0x06060870) void f_06060870(short param_1,int param_2,short param_3)
{
  int iVar1;
  ushort *puVar2;
  short sVar3;
  short sVar4;
  
  if (((ushort)(param_1 - 0x8dU) < 2) && (iVar1 = x002_flag_test(0x211), iVar1 == 0)) {
    sVar4 = 0;
    if (param_3 == 1) {
      sVar3 = 0;
      do {
        do {
          puVar2 = (ushort *)((short)(sVar3 * 0x40 + sVar4) * 2 + param_2);
          *puVar2 = *puVar2 | 0x80;
          sVar3 = sVar3 + 1;
        } while (sVar3 < 0x40);
        sVar4 = sVar4 + 1;
        sVar3 = 0;
      } while (sVar4 < 0x40);
      sVar3 = 0x26;
      sVar4 = 0x23;
      do {
        do {
          puVar2 = (ushort *)((short)(sVar4 * 0x40 + sVar3) * 2 + param_2);
          *puVar2 = *puVar2 & 0xff7f;
          sVar4 = sVar4 + 1;
        } while (sVar4 < 0x26);
        sVar3 = sVar3 + 1;
        sVar4 = 0x23;
      } while (sVar3 < 0x2a);
      sVar4 = 0x27;
      do {
        puVar2 = (ushort *)((short)(sVar4 + 0x880) * 2 + param_2);
        *puVar2 = *puVar2 & 0xff7f;
        sVar4 = sVar4 + 1;
      } while (sVar4 < 0x2a);
      sVar3 = 0x28;
      sVar4 = 0x26;
      do {
        do {
          puVar2 = (ushort *)((short)(sVar4 * 0x40 + sVar3) * 2 + param_2);
          *puVar2 = *puVar2 & 0xff7f;
          sVar4 = sVar4 + 1;
        } while (sVar4 < 0x28);
        sVar3 = sVar3 + 1;
        sVar4 = 0x26;
      } while (sVar3 < 0x2a);
    }
    else {
      sVar3 = 0;
      do {
        do {
          puVar2 = (ushort *)((short)(sVar3 * 0x40 + sVar4) * 2 + param_2);
          *puVar2 = *puVar2 & 0xff7f;
          sVar3 = sVar3 + 1;
        } while (sVar3 < 0x40);
        sVar4 = sVar4 + 1;
        sVar3 = 0;
      } while (sVar4 < 0x40);
    }
  }
  return;
}

ORIG(0x060609B8) int f_060609B8(short param_1,short param_2,short param_3,short param_4,short param_5,int param_6, int param_7)
{
  int iVar1;
  int iVar2;
  int a1;
  int a0;
  int iVar3;
  int iVar4;
  short pipe_r0;
  
  iVar2 = (int)param_2;
  iVar4 = (int)param_3;
  iVar3 = 0;
  if (param_7 != 0) {
    x012_range_clear(param_7);
  }
  x012_occ_clear();
  pipe_r0 = ((s32 (*)())x012_occ_build)((s16)((int)param_1),3);
  a1 = iVar4;
  a0 = iVar2;
  if (iVar2 < param_4 + iVar2) {
    do {
      for (; a1 < iVar4 + param_5; a1 = (int)(short)((short)a1 + 1)) {
        iVar1 = x012_occ_get(a0,a1);
        pipe_r0 = (short)iVar1;
        if ((pipe_r0 != 0xff) && ((int)pipe_r0 != (int)param_1)) {
          *(short *)(iVar3 * 2 + param_6) = pipe_r0;
          iVar3 = (int)(short)((short)iVar3 + 1);
        }
        if (param_7 != 0) {
          x012_range_cell_set(param_7,a0,(s16)(a1));
        }
      }
      a0 = (int)(short)((short)a0 + 1);
      a1 = iVar4;
    } while (a0 < iVar2 + param_4);
  }
  return iVar3;
}

ORIG(0x06060A88) int f_06060A88(short param_1,int param_2,undefined4 param_3)
{
  /* funcdiff: --stub 060111C0=0,0607000C=0,06070024=0,06070288=0,06070294=0x60e0000,060702A0=0 --nargs 060111C0=1,0607000C=1,06070024=3,06070288=0,06070294=2,060702A0=2 --stub-captured */
  /* scene_test's automatic stubs with X012's register counts: an AI target picker (battle code, X012 at 0x06070000)
   * whose only wait is a debug print's, so the automatic rule took X022's (11 Nov 2026: occ_get compared r6/r7) */
  short sVar1;
  int iVar2;
  int a0;
  
  a0 = 0;
  iVar2 = 0;
  do {
    sVar1 = f_060609B8((s16)((int)param_1),(int)*(short *)(iVar2 * 8 + 0x60648ec),
                       (int)(short)(&(*(volatile s16 *)0x060648EE))[iVar2 * 4],(int)(short)(&(*(volatile s16 *)0x060648F0))[iVar2 * 4]
                       ,(int)(short)(&(*(volatile s16 *)0x060648F2))[iVar2 * 4],a0 * 2 + param_2,param_3);
    a0 = (int)(short)((short)a0 + sVar1);
    iVar2 = (int)(short)((short)iVar2 + 1);
  } while (iVar2 < 5);
  *(undefined2 *)(param_2 + a0 * 2) = 0xffff;
  iVar2 = x002_flag_test(0x11e);
  if (iVar2 != 0) {
    iVar2 = s1st_text_cell_addr(10,10);
    s1st_print_hex((s16)(a0),iVar2);
    s1st_wait_frames(0x1e);
  }
  return a0;
}

ORIG(0x06060B38) int f_06060B38(short param_1,int param_2,undefined4 param_3)
{
  short sVar1;
  
  sVar1 = f_060609B8((s16)((int)param_1),0x18,0x1e,0x11,3,param_2,param_3);
  *(undefined2 *)(param_2 + sVar1 * 2) = 0xffff;
  return (int)sVar1;
}

ORIG(0x06060B6C) int f_06060B6C(short param_1,int param_2,undefined4 param_3)
{
  short sVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 0;
  iVar2 = 0;
  do {
    sVar1 = f_060609B8((s16)((int)param_1),(int)*(short *)(iVar2 * 8 + 0x6064914),
                       (int)(short)(&(*(volatile s16 *)0x06064916))[iVar2 * 4],(int)(short)(&(*(volatile s16 *)0x06064918))[iVar2 * 4]
                       ,(int)(short)(&(*(volatile s16 *)0x0606491A))[iVar2 * 4],iVar3 * 2 + param_2,param_3);
    iVar3 = (int)(short)((short)iVar3 + sVar1);
    iVar2 = (int)(short)((short)iVar2 + 1);
  } while (iVar2 < 0xd);
  *(undefined2 *)(param_2 + iVar3 * 2) = 0xffff;
  return iVar3;
}

ORIG(0x06060BE8) int f_06060BE8(short param_1,int param_2,undefined4 param_3)
{
  short sVar1;
  
  sVar1 = f_060609B8((s16)((int)param_1),0x1c,0x28,9,3,param_2,param_3);
  *(undefined2 *)(param_2 + sVar1 * 2) = 0xffff;
  return (int)sVar1;
}

ORIG(0x060612D8) void f_060612D8(void)
{
  u32 pipe_frame[12];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  int *piVar5;
  uint *puVar6;
  
  (*(volatile u16 *)0x06064E14) = (undefined2)((*(volatile s32 *)0x060672D4) >> 3);
  (*(volatile u16 *)0x06064E12) = 0x28;
  (*(volatile u16 *)0x06064E28) = (undefined2)((*(volatile s32 *)0x060676E0) >> 3);
  if ((*(volatile s8 *)0x060667C0) == -1) {
    iVar1 = s1st_rand_n(100);
    if (iVar1 < 5) {
      (*(volatile s8 *)0x060667C0) = '\0';
    }
  }
  else {
    (*(volatile s8 *)0x060667C0) = (*(volatile s8 *)0x060667C0) + '\x01';
    if ((*(volatile u32 *)0x060676F8) < (uint)(int)(*(volatile s8 *)0x060667C0)) {
      (*(volatile s8 *)0x060667C0) = -1;
    }
  }
  iVar1 = 0;
  s1st_15676();
  s1st_slLookAt(0x6023ae0,0x6023ad0,(int)(*(volatile s16 *)0x06023A1C));
  piVar5 = (int *)0x60667d0;
  puVar6 = (uint *)&(*(volatile s32 *)0x060667E0);
  do {
    if (*piVar5 != 0) {
      s1st_15676();
      s1st_slTranslate(*piVar5,piVar5[1],piVar5[2]);
      iVar2 = s1st_rand16();
      s1st_09A64((s16)((int)(short)iVar2));
      iVar2 = s1st_rand16();
      s1st_09ADC((s16)((int)(short)iVar2));
      s1st_slCalcPoint(0,0,piVar5[3],(int)((undefined1 *)((u8 *)pipe_frame + 0x0)));
      s1st_15650();
      (*(int *)((u8 *)pipe_frame + 0x4)) = (*(int *)((u8 *)pipe_frame + 0x4)) - ((int)(*puVar6 + (uint)((*puVar6 & 0x80000000) != 0)) >> 1);
      iVar2 = s1st_C9F4((int)((undefined1 *)((u8 *)pipe_frame + 0x0)),(int)(piVar5 + 5));
      piVar5[9] = iVar2;
      (*(int *)((u8 *)pipe_frame + 0x4)) = (*(int *)((u8 *)pipe_frame + 0x4)) + *puVar6;
      s1st_C9F4((int)((undefined1 *)((u8 *)pipe_frame + 0x0)),(int)(piVar5 + 7));
    }
    iVar1 = iVar1 + 1;
    puVar6 = puVar6 + 0xb;
    piVar5 = piVar5 + 0xb;
  } while (iVar1 < 0x40);
  iVar1 = 0;
  s1st_15650();
  piVar5 = (int *)0x60672e0;
  do {
    iVar2 = *piVar5;
    if ((((iVar2 != 0) && (0 < *(int *)(iVar2 + 0x24))) && (iVar3 = piVar5[1], iVar3 != 0)) &&
       (0 < *(int *)(iVar3 + 0x24))) {
      (*(volatile u16 *)0x06064E18) = (undefined2)*(undefined4 *)(iVar2 + 0x14);
      (*(volatile u16 *)0x06064E1A) = (undefined2)*(undefined4 *)(iVar2 + 0x18);
      (*(volatile u16 *)0x06064E1C) = (undefined2)*(undefined4 *)(iVar3 + 0x14);
      (*(volatile u16 *)0x06064E1E) = (undefined2)*(undefined4 *)(iVar3 + 0x18);
      (*(volatile u16 *)0x06064E20) = (undefined2)*(undefined4 *)(iVar3 + 0x1c);
      (*(volatile u16 *)0x06064E22) = (undefined2)*(undefined4 *)(iVar3 + 0x20);
      (*(volatile u16 *)0x06064E24) = (undefined2)*(undefined4 *)(iVar2 + 0x1c);
      (*(volatile u16 *)0x06064E26) = (undefined2)*(undefined4 *)(iVar2 + 0x20);
      uVar4 = *(int *)(iVar2 + 0x24) + *(int *)(iVar3 + 0x24);
      s1st_05544(0x6064e0c,((int)(uVar4 + ((uVar4 & 0x80000000) != 0)) >> 1) + 0x800000);
    }
    iVar1 = iVar1 + 1;
    piVar5 = piVar5 + 4;
  } while (iVar1 < 0x40);
  return;
}

ORIG(0x06061528) int f_06061528(int *param_1,int *param_2,int param_3,int param_4)
{
  int *piVar1;
  int iVar2;
  undefined4 *puVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int *piVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  
  if (param_3 < 2) {
    iVar12 = 0;
  }
  else {
    (*(volatile s32 *)0x06064E08) = (*(volatile s32 *)0x06064E08) + 1;
    if (200 < (*(volatile s32 *)0x06064E08)) {
      (*(volatile s32 *)0x06064E08) = 0;
    }
    iVar7 = *param_2;
    iVar4 = *param_1;
    iVar8 = param_2[1];
    iVar5 = param_1[1];
    iVar9 = param_2[2];
    iVar6 = param_1[2];
    iVar11 = 0;
    iVar12 = (*(volatile s32 *)0x06064E08);
    (*(volatile u32 *)0x060676F8) = param_3;
    if (0 < param_3 + 1) {
      iVar13 = 0;
      piVar10 = (int *)0x0;
      do {
        piVar1 = (int *)f_060614C0();
        iVar12 = iVar13 + param_3 * -0x80;
        iVar12 = s1st___sdivsi3((iVar12 * iVar12 + param_3 * param_3 * -0x4000) * param_4 * 4,
                                param_3 * param_3);
        piVar1[3] = iVar12;
        iVar12 = param_3;
        iVar2 = s1st___sdivsi3((iVar7 - iVar4) * iVar11,param_3);
        *piVar1 = *param_1 + iVar2;
        iVar2 = s1st___sdivsi3((iVar8 - iVar5) * iVar11,iVar12);
        piVar1[1] = (param_1[1] + iVar2) - piVar1[3];
        iVar12 = s1st___sdivsi3((iVar9 - iVar6) * iVar11,iVar12);
        piVar1[2] = param_1[2] + iVar12;
        piVar1[4] = 0x40000;
        if ((iVar11 == 0) || (iVar11 == param_3)) {
          piVar1[10] = -10;
        }
        else {
          piVar1[10] = iVar11;
        }
        if (((piVar10 != (int *)0x0) && (piVar1 != (int *)0x0)) &&
           (puVar3 = (undefined4 *)f_060614F4(), puVar3 != (undefined4 *)0x0)) {
          *puVar3 = piVar10;
          puVar3[1] = piVar1;
          puVar3[3] = (*(volatile s32 *)0x06064E08);
          puVar3[2] = 6000;
        }
        iVar13 = iVar13 + 0x100;
        iVar11 = iVar11 + 1;
        iVar12 = (*(volatile s32 *)0x06064E08);
        piVar10 = piVar1;
      } while (iVar11 < param_3 + 1);
    }
  }
  return iVar12;
}

ORIG(0x060617E0) void f_060617E0(void)
{
  short sVar1;
  int iVar2;
  int iVar3;
  
  if ((*(volatile s8 *)0x060FFC13) == '\0') {
    if (3 < (*(volatile u8 *)0x060676F4)) {
      (*(volatile u8 *)0x060676F4) = 0;
      iVar2 = s1st_rand16();
      iVar3 = iVar2;
      if (iVar2 < 0) {
        iVar3 = iVar2 + 0x1f;
      }
      sVar1 = (short)iVar2 + (short)(iVar3 >> 5) * -0x20;
      (*(volatile u16 *)0x060676E8) = sVar1 * 0x400 | sVar1 * 0x20 | 0x8000U | 0x1f;
      iVar2 = s1st_rand16();
      iVar3 = iVar2;
      if (iVar2 < 0) {
        iVar3 = iVar2 + 0x1f;
      }
      sVar1 = (short)iVar2 + (short)(iVar3 >> 5) * -0x20;
      (*(volatile u16 *)0x060676EA) = sVar1 * 0x400 | sVar1 * 0x20 | 0x8000U | 0x1f;
      iVar2 = s1st_rand16();
      iVar3 = iVar2;
      if (iVar2 < 0) {
        iVar3 = iVar2 + 0x1f;
      }
      sVar1 = (short)iVar2 + (short)(iVar3 >> 5) * -0x20;
      (*(volatile u16 *)0x060676EC) = sVar1 * 0x400 | sVar1 * 0x20 | 0x8000U | 0x1f;
      iVar2 = s1st_rand16();
      iVar3 = iVar2;
      if (iVar2 < 0) {
        iVar3 = iVar2 + 0x1f;
      }
      sVar1 = (short)iVar2 + (short)(iVar3 >> 5) * -0x20;
      (*(volatile u16 *)0x060676EE) = sVar1 * 0x400 | sVar1 * 0x20 | 0x8000U | 0x1f;
      s1st_dma_copy((*(volatile u32 *)0x060676E0),0x60676e8,8);
    }
    (*(volatile u8 *)0x060676F4) = (*(volatile u8 *)0x060676F4) + 1;
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605EC04(undefined4 param_1,int param_2,int param_3,int param_4);

ORIG(0x0605EC04) void f_0605EC04(undefined4 param_1,int param_2,int param_3,int param_4)
{
  int iVar1;
  int a1;


  
  x002_cutscene_begin();
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x1000;
  x012_cost_fill(0x3c);
  iVar1 = 6;
  x012_e36(0x22,6);
  s1st_sound_cmd(0x21d);
  x012_cost_fill(10);
  s1st_sound_cmd(0x27d);
  x012_cost_fill(0x1e);
  x012_e36(0x22,1);
  (*(volatile u32 *)0x06023B04) = 0x9f1;
  a1 = 0x80;
  x012_e19(0x22,0x80);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x22, 0x2);
  x012_ai_return_home(0x22);
  x012_list_spell_targets(0x22,0x80);
  x012_cost_fill(0x14);
  iVar1 = -0x5000;
  x012_unit_slot_param(0x22, -0x5000);
  x012_cost_fill(0x1e);
  iVar1 = 0x5000;
  x012_unit_slot_param(0x22, 0x5000);
  x012_cost_fill(0x28);
  iVar1 = -0x8000;
  x012_unit_slot_param(0x22, -0x8000);
  x012_cost_fill(0x28);
  x012_e19(0x22,0x80);
  iVar1 = 0x101;
  x012_map_terrain(0x22,0x101);
  x012_cost_fill(0x1e);
  iVar1 = x002_get_unit_record(0x22);
  *(undefined1 *)(iVar1 + 0x97) = 0;
  iVar1 = x002_get_unit_record(0x22);
  *(undefined1 *)(iVar1 + 0xa5) = 0;
  x002_flag_set(0x81d);
  x002_flag_set(0x140);
  x002_force_nibble_set(0x88,(u8)((uint)*(byte *)((*(volatile u32 *)0x0602A054) + 0x102)));
  x002_cutscene_end();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_clear_words ((s32 (*)())FN1ST(0x0601706C))
#define s1st_decompress ((s32 (*)())FN1ST(0x06012FF8))
#define x005_camera_shake ((s32 (*)())0x0603CAB0)
#define f_0605F034 ((s32 (*)())FN(0x0605F034))
#define f_06060C2C ((s32 (*)())FN(0x06060C2C))
#define f_06060D08 ((s32 (*)())FN(0x06060D08))
#define f_0606208C ((s32 (*)())FN(0x0606208C))
#undef f_060611CC
undefined4 f_0605E7B0(void);
void f_0605E9A4(void);
void f_0605EAD4(void);
void f_0605EF64(int param_1);
undefined4 f_060606E8(void);
__attribute__((optimize("no-tree-switch-conversion,no-jump-tables"))) int f_060607F0(int param_1,int param_2,int param_3);
void f_060611CC(void);

ORIG(0x0605E7B0) undefined4 f_0605E7B0(void)
{
  u32 v = 0x9fb;
  x002_cutscene_begin();
  ((u32 *)0x06023AF0)[5] = v;
  x012_e19(0x3c,0x80);
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E9A4) void f_0605E9A4(void)
{
  /* funcdiff: --stub 06070000=0,0607027C=0,06070288=0 --nargs 06070000=1,0607027C=4,06070288=0 */
  /* cutscene wait calls (cost_fill, ai_return_home_ex, occ_clear) stubbed so the grid runs the whole sequence; their arguments are still compared */
  s16 list[10];
  u16 v;

  list[0] = 2; list[1] = 0x16; list[2] = 14; list[3] = 2; list[4] = 0x17;
  list[5] = 14; list[6] = 2; list[7] = 0x18; list[8] = 14; list[9] = -1;
  x002_cutscene_begin();
  *(u16 *)((*(volatile u32 *)0x0603CA80) + 2) = 0xf000;
  f_0606208C(list);
  x012_cost_fill(0x3c);
  s1st_sound_cmd(0x21f);
  x005_camera_shake(0x30000,0x3c);
  x012_cost_fill(0x3c);
  s1st_sound_cmd(0x220);
  x005_camera_shake(0,0x3c);
  x012_cost_fill(0x78);
  x002_flag_set(0x281);
  v = 0x7000;
  *(u16 *)((*(volatile u32 *)0x0603CA80) + 2) = v;
  x012_ai_return_home_ex(0x2ef0000,-1,0x2200000,1);
  x012_occ_clear();
  x012_cost_fill(0x1e);
  *(u16 *)((*(volatile u32 *)0x0603CA80) + 0x14) = 0x1000;
  *(u16 *)((*(volatile u32 *)0x0603CA80) + 2) = v;
  x012_cost_fill(0x5a);
  x002_cutscene_end();
  (*(volatile u8 *)0x060B672D) = 2;
  (*(volatile u8 *)0x060B672F) = 2;
  (*(volatile u8 *)0x060B6731) = 2;
}

ORIG(0x0605EAD4) void f_0605EAD4(void)
{
  /* funcdiff: --stub 06070000=0,0607027C=0,06070288=0 --nargs 06070000=1,0607027C=4,06070288=0 */
  /* cutscene wait calls (cost_fill, ai_return_home_ex, occ_clear) stubbed so the grid runs the whole sequence; their arguments are still compared */
  s16 list[10];
  u16 v;

  list[0] = 2; list[1] = 0x16; list[2] = 19; list[3] = 2; list[4] = 0x17;
  list[5] = 19; list[6] = 2; list[7] = 0x18; list[8] = 19; list[9] = -1;
  x002_cutscene_begin();
  *(u16 *)((*(volatile u32 *)0x0603CA80) + 2) = 0x9000;
  f_0606208C(list);
  x012_cost_fill(0x3c);
  s1st_sound_cmd(0x21f);
  x005_camera_shake(0x30000,0x3c);
  x012_cost_fill(0x3c);
  s1st_sound_cmd(0x220);
  x005_camera_shake(0,0x3c);
  x012_cost_fill(0x3c);
  x002_flag_set(0x282);
  v = 0x7000;
  *(u16 *)((*(volatile u32 *)0x0603CA80) + 2) = v;
  x012_ai_return_home_ex(0x2ef0000,-1,0x2200000,1);
  x012_occ_clear();
  x012_cost_fill(0x1e);
  *(u16 *)((*(volatile u32 *)0x0603CA80) + 0x14) = 0x1000;
  *(u16 *)((*(volatile u32 *)0x0603CA80) + 2) = v;
  x012_cost_fill(0x5a);
  x002_cutscene_end();
  (*(volatile u8 *)0x060B69AD) = 2;
  (*(volatile u8 *)0x060B69AF) = 2;
  (*(volatile u8 *)0x060B69B1) = 2;
}

ORIG(0x0605EF64) void f_0605EF64(int param_1)
{
  int iVar1;
  u32 v = 0x9ff;
  u32 a = 0x80;
  u32 *base = (u32 *)0x06023AF0;

  x002_cutscene_begin();
  x003_msg_arg_set(param_1,1);
  base[5] = v;
  x012_e19(-1,a);
  iVar1 = f_0605F034(BANK_ITEM_S2(ITEM_S2_RUIN_MAP_4));
  if (iVar1 == 0) {
    base[5] = v + 1;
    x012_e19(-1,a);
  }
  else {
    s1st_sound_cmd(0x222);
    iVar1 = f_0605FEF0(0x87);
    *(u8 *)(iVar1 + 0x5c) = 0;
    x012_cost_fill(0x1e);
    base[5] = v - 3;
    x012_e19(0x3c,a);
    x002_flag_set(0x932);
    x002_flag_set(0x81f);
    ((s32 (*)())f_0605E858)(0);
  }
  x002_cutscene_end();
}

ORIG(0x060606E8) undefined4 f_060606E8(void)
{
  int iVar1;
  u8 uVar3;
  uint uVar2;

  f_06060C2C();
  iVar1 = x002_get_unit_record(0x20);
  uVar3 = f_06060E4C();
  *(u8 *)(iVar1 + 0x47) = uVar3;
  f_06060D08(BANK_ITEM_S2(ITEM_S2_RUIN_MAP_4),0x9d1);
  uVar2 = x002_force_nibble_get(0x88);
  if ((uVar2 & 7) == 2) {
    iVar1 = x002_get_unit_record(0x22);
    *(u8 *)(iVar1 + 0x97) = 0;
    *(u8 *)(iVar1 + 0x7c) = 0x1e;
    *(u8 *)(iVar1 + 0x7e) = 0x13;
    *(u16 *)(iVar1 + 0x80) = 0;
    *(u8 *)(iVar1 + 0x98) = 2;
    x002_force_nibble_set(0x88,*(u8 *)((*(volatile u32 *)0x0602A054) + 0x102));
  }
  return 1;
}

ORIG(0x060607F0) __attribute__((optimize("no-tree-switch-conversion,no-jump-tables"))) int f_060607F0(int param_1,int param_2,int param_3)
{
  /* funcdiff: --stub 060111C0=0,0607000C=0,06070024=0,06070288=0,06070294=0x60e0000,060702A0=0 --nargs 060111C0=1,0607000C=1,06070024=3,06070288=0,06070294=2,060702A0=2 --stub-captured */
  /* scene_test's automatic stubs with X012's register counts: an AI target picker (battle code, X012 at 0x06070000)
   * whose only wait is a debug print's, so the automatic rule took X022's (11 Nov 2026: occ_get compared r6/r7) */
  s32 (*pcVar1)();
  u32 uVar3;
  int kind = (s16)param_2;

  s1st_wait_frames(1);
  if (kind == 5) {
    uVar3 = 0x8f;
    pcVar1 = (s32 (*)())FN(0x06060A88);
  }
  else if (kind == 6) {
    uVar3 = 0x91;
    pcVar1 = (s32 (*)())FN(0x06060B38);
  }
  else if (kind == 7) {
    uVar3 = 0x94;
    pcVar1 = (s32 (*)())FN(0x06060B6C);
  }
  else {
    if (kind != 8) {
      return -1;
    }
    uVar3 = 0x92;
    pcVar1 = (s32 (*)())FN(0x06060BE8);
  }
  return (s16)pcVar1(uVar3,param_3,0);
}

ORIG(0x060611CC) void f_060611CC(void)
{
  u32 slot;

  s1st_clear_words(0x60667d0,0x2c0);
  s1st_clear_words(0x60672e0,0x100);
  (*(volatile u16 *)0x060676E8) = 0x801f;
  (*(volatile u16 *)0x060676EC) = 0x801f;
  (*(volatile u16 *)0x060676EE) = 0x801f;
  (*(volatile u16 *)0x060676F0) = 0x801f;
  (*(volatile u32 *)0x06064E00) = 0;
  (*(volatile u32 *)0x06064E04) = 0;
  (*(volatile u32 *)0x06064E08) = 0;
  (*(volatile u32 *)0x060672D0) = s1st_vdp1_slot_find_free();
  s1st_decompress(0x6064ce4,0x60b0000);
  (*(volatile u32 *)0x060672D4) = s1st_vdp1_slot_alloc((*(volatile u32 *)0x060672D0),0x40,0x20,1,0x60b0000,-1);
  slot = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x060676F0) = slot;
  (*(volatile u32 *)0x060676E0) = s1st_vdp1_slot_alloc(slot,8,8,2,0x60676e8,-1);
  (*(volatile u8 *)0x060676F4) = 0;
  (*(volatile u32 *)0x060676F8) = 0;
  s1st_task_add(FN(0x060617E0),0);
  s1st_task_add(FN(0x060612D8),0x100);
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-10: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#undef f_0606166C
int f_0606166C(undefined4 *param_1,int param_2,int param_3);

ORIG(0x0606166C) int f_0606166C(undefined4 *param_1,int param_2,int param_3)
{
  /* funcdiff: --args 0x60E0000,5,0x10000;0x60E0000,2,-0x2000;0x60E0000,7,0x4000 */  /* a point list in scratch RAM and small counts: the grid's junk count (0x60b4400 points) loops to the step limit in both versions and ends apart, a loop that never returns */
  undefined4 *puVar1;
  undefined4 *puVar2;
  int iVar3;
  undefined4 *puVar4;
  int iVar5;
  int iVar6;
  
  if (param_2 < 2) {
    iVar3 = 0;
  }
  else {
    (*(volatile s32 *)0x06064E08) = (*(volatile s32 *)0x06064E08) + 1;
    if (200 < (*(volatile s32 *)0x06064E08)) {
      (*(volatile s32 *)0x06064E08) = 0;
    }
    iVar5 = 0;
    iVar6 = 0;
    iVar3 = (*(volatile s32 *)0x06064E08);
    puVar4 = (undefined4 *)0x0;
    (*(volatile u32 *)0x060676F8) = param_2;
    if (0 < param_2 + 1) {
      do {
        puVar1 = (undefined4 *)f_060614C0();
        iVar3 = iVar6 + param_2 * -0x80;
        iVar3 = s1st___sdivsi3((iVar3 * iVar3 + param_2 * param_2 * -0x4000) * param_3 * 4,
                               param_2 * param_2);
        puVar1[3] = iVar3;
        *puVar1 = *param_1;
        puVar2 = param_1 + 2;
        puVar1[1] = param_1[1] - puVar1[3];
        param_1 = param_1 + 3;
        puVar1[2] = *puVar2;
        puVar1[4] = 0x40000;
        if ((iVar5 == 0) || (iVar5 == param_2)) {
          puVar1[10] = 0xfffffff6;
        }
        else {
          puVar1[10] = iVar5;
        }
        if (((puVar4 != (undefined4 *)0x0) && (puVar1 != (undefined4 *)0x0)) &&
           (puVar2 = (undefined4 *)f_060614F4(), puVar2 != (undefined4 *)0x0)) {
          *puVar2 = puVar4;
          puVar2[1] = puVar1;
          puVar2[3] = (*(volatile s32 *)0x06064E08);
          puVar2[2] = 6000;
        }
        iVar6 = iVar6 + 0x100;
        iVar5 = iVar5 + 1;
        iVar3 = (*(volatile s32 *)0x06064E08);
        puVar4 = puVar1;
      } while (iVar5 < param_2 + 1);
    }
  }
  return iVar3;
}

