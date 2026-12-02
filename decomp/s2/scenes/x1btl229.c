/* X1BTL229.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#include "wide_classes.h"   /* the tier tests and CLS_REC (the PC's 16-bit classes; wfix, 2 Dec 2026) */

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_print_hex ((s32 (*)())FN1ST(0x0600D2B4))
#define x007_unit_obj ((s32 (*)())0x0605450C)
#define f_0605E858 ((s32 (*)())FN(0x0605E858))
#define f_0605EA3C ((s32 (*)())FN(0x0605EA3C))
#define f_0605EAC0 ((s32 (*)())FN(0x0605EAC0))
#define f_0605EC0C ((s32 (*)())FN(0x0605EC0C))
#define f_0605EC58 ((s32 (*)())FN(0x0605EC58))
#define f_060617A8 ((s32 (*)())FN(0x060617A8))
undefined4 f_0605E1F0(void);
undefined4 f_0605E220(void);
void f_0605E2A0(int param_1,undefined4 param_2,int param_3,int param_4);
undefined4 f_0605E300(int param_1);
undefined4 f_0605E4FC(void);
undefined4 f_0605E528(void);
undefined4 f_0605E5C0(void);
undefined1 f_0605E6B8(int param_1);
byte f_0605E6F0(uint param_1);
void f_0605E714(void);
void f_0605E7CC(void);
undefined1 f_0606139C(short param_1,undefined4 param_2,undefined4 param_3,undefined2 *param_4, undefined2 *param_5);
undefined4 f_06061628(void);
void f_06061668(void);
void f_06061850(void);
uint f_06061A10(short param_1);

ORIG(0x0605E1F0) undefined4 f_0605E1F0(void)
{
  int iVar1;
  
  iVar1 = x002_get_unit_record(0x8b);
  *(undefined1 *)(iVar1 + 0xa5) = 1;
  iVar1 = x002_get_unit_record(0x81);
  *(undefined1 *)(iVar1 + 0xa5) = 1;
  return 0;
}

ORIG(0x0605E220) undefined4 f_0605E220(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x2d0);
  if (iVar1 == 0) {
    iVar1 = x002_flag_test(0x210);
    if ((iVar1 == 0) && (iVar1 = x002_flag_test(0x212), iVar1 == 0)) {
      iVar1 = x002_get_unit_record(0x8b);
      *(undefined1 *)(iVar1 + 0xa5) = 1;
      iVar1 = x002_get_unit_record(0x81);
      *(undefined1 *)(iVar1 + 0xa5) = 1;
    }
    else {
      ((s32 (*)())f_0605E858)();
      iVar1 = x002_get_unit_record(0x81);
      *(undefined1 *)(iVar1 + 0xa5) = 0;
      iVar1 = x002_get_unit_record(0x81);
      *(undefined1 *)(iVar1 + 0x97) = 1;
    }
  }
  return 0;
}

ORIG(0x0605E2A0) void f_0605E2A0(int param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  
  iVar1 = x002_get_unit_record(param_1);
  if ((*(short *)(iVar1 + 0x82) == 0) && (*(char *)(iVar1 + 0x99) != '\0')) {
    x002_cutscene_begin();
    (*(volatile u32 *)0x06023B04) = param_2;
    x012_e19(param_1,0x80,param_3,param_4);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E300) undefined4 f_0605E300(int param_1)
{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar1 = x002_get_unit_record(9);
  iVar2 = x002_get_unit_record(0x80);
  if (((param_1 == 9) && (*(char *)(iVar1 + 0x97) != '\0')) &&
     (iVar3 = x002_flag_test(0x970), iVar3 != 0)) {
    iVar3 = (uint)*(byte *)(iVar1 + 0x7c) - (uint)*(byte *)(iVar2 + 0x7c);
    if (iVar3 < 0) {
      iVar3 = (uint)*(byte *)(iVar2 + 0x7c) - (uint)*(byte *)(iVar1 + 0x7c);
    }
    iVar4 = (uint)*(byte *)(iVar1 + 0x7e) - (uint)*(byte *)(iVar2 + 0x7e);
    if (iVar4 < 0) {
      iVar4 = (uint)*(byte *)(iVar2 + 0x7e) - (uint)*(byte *)(iVar1 + 0x7e);
    }
    if (iVar3 + iVar4 == 1) {
      ((s32 (*)())f_0605EA3C)();
      x002_flag_set(0x2d1);
    }
  }
  iVar1 = x002_get_unit_record(9);
  if ((*(short *)(iVar1 + 0x82) == 0) && (*(char *)(iVar1 + 0x99) != '\0')) {
    if (*(char *)(iVar1 + 0x97) == '\0') {
      ((s32 (*)())f_0605EAC0)();
    }
    else {
      ((s32 (*)())f_0605E2A0)(9,0xa98);
    }
  }
  iVar1 = x002_get_unit_record(0x80);
  if ((*(short *)(iVar1 + 0x82) == 0) && (*(char *)(iVar1 + 0x99) != '\0')) {
    *(char *)(iVar1 + 0x99) = '\0';
    iVar1 = x002_get_unit_record(0x13);
    if (*(short *)(iVar1 + 0x82) != 0) {
      ((s32 (*)())f_0605EC0C)();
    }
  }
  iVar1 = x002_get_unit_record(0x13);
  if ((*(short *)(iVar1 + 0x82) == 0) && (*(char *)(iVar1 + 0x99) != '\0')) {
    *(char *)(iVar1 + 0x99) = '\0';
    ((s32 (*)())f_0605EC58)();
  }
  ((s32 (*)())f_0605E2A0)(2,0xa89);
  ((s32 (*)())f_0605E2A0)(3,0xa8a);
  ((s32 (*)())f_0605E2A0)(4,0xa8b);
  ((s32 (*)())f_0605E2A0)(5,0xa8c);
  ((s32 (*)())f_0605E2A0)(6,0xa8d);
  ((s32 (*)())f_0605E2A0)(8,0xa8e);
  ((s32 (*)())f_0605E2A0)(10,0xa8f);
  ((s32 (*)())f_0605E2A0)(0xb,0xa90);
  ((s32 (*)())f_0605E2A0)(0xc,0xa91);
  ((s32 (*)())f_0605E2A0)(0xd,0xa92);
  ((s32 (*)())f_0605E2A0)(0xe,0xa93);
  ((s32 (*)())f_0605E2A0)(0xf,0xa94);
  ((s32 (*)())f_0605E2A0)(0x10,0xa95);
  ((s32 (*)())f_0605E2A0)(0x11,0xa96);
  ((s32 (*)())f_0605E2A0)(0x12,0xa97);
  return 0;
}

ORIG(0x0605E4FC) undefined4 f_0605E4FC(void)
{
  f_0605E7CC();
  x002_flag_clear(0x970);
  x002_flag_clear(0x971);
  return 0;
}

ORIG(0x0605E528) undefined4 f_0605E528(void)
{
  f_0605E7CC();
  x002_flag_clear(0x970);
  x002_flag_clear(0x971);
  return 0;
}

ORIG(0x0605E5C0) undefined4 f_0605E5C0(void)
{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar1 = x002_get_unit_record(0x80);
  iVar2 = x007_unit_obj(0x80);
  iVar3 = x007_unit_obj(0x3d);
  if ((*(short *)(iVar1 + 0x82) == 0) && (iVar3 != 0)) {
    *(undefined4 *)(iVar3 + 0x28) = 0;
    *(undefined4 *)(iVar3 + 0x2c) = 0;
    *(undefined4 *)(iVar3 + 0x30) = 0;
    *(uint *)(iVar3 + 0xc) = ((uint)*(byte *)(iVar1 + 0x7c) * 0x20 + 0x10) * 0x10000;
    *(undefined4 *)(iVar3 + 0x10) = 0;
    *(uint *)(iVar3 + 0x14) = ((uint)*(byte *)(iVar1 + 0x7e) * 0x20 + 0x10) * 0x10000;
    *(dword *)(iVar3 + 0x3c) = 0x80000000;
    *(dword *)(iVar3 + 0x40) = 0x80000000;
    *(dword *)(iVar3 + 0x3c) = 0x80000000;
    *(undefined2 *)(iVar3 + 8) = *(undefined2 *)(iVar1 + 0x80);
    if (iVar2 != 0) {
      *(undefined4 *)(iVar2 + 0x28) = 0;
      *(undefined4 *)(iVar2 + 0x2c) = 0;
      *(undefined4 *)(iVar2 + 0x30) = 0;
      *(dword *)(iVar2 + 0xc) = 0x10000000;
      *(undefined4 *)(iVar2 + 0x10) = 0;
      *(dword *)(iVar2 + 0x14) = 0x10000000;
      *(dword *)(iVar2 + 0x3c) = 0x80000000;
      *(dword *)(iVar2 + 0x40) = 0x80000000;
      *(dword *)(iVar2 + 0x3c) = 0x80000000;
    }
  }
  iVar1 = x002_flag_test(0x2d0);
  if ((iVar1 == 0) && (iVar1 = x007_unit_obj(0x8b), iVar1 != 0)) {
    x005_obj_set_anim(iVar1,2);
  }
  return 0;
}

ORIG(0x0605E6B8) undefined1 f_0605E6B8(int param_1)
{
  int iVar1;
  ushort *puVar2;
  int iVar3;
  undefined1 *puVar4;
  undefined1 uVar5;
  ushort uVar6;
  
  iVar1 = x002_get_unit_record(param_1);
  puVar4 = (undefined1 *)(iVar1 + 0x62);
  uVar6 = 0;
  uVar5 = 0;
  iVar3 = 0;
  puVar2 = (ushort *)(iVar1 + 100);
  do {
    if (uVar6 < *puVar2) {
      uVar5 = *puVar4;
      uVar6 = *puVar2;
    }
    iVar3 = iVar3 + 1;
    puVar2 = puVar2 + 2;
    puVar4 = puVar4 + 4;
  } while (iVar3 < 4);
  return uVar5;
}

ORIG(0x0605E6F0) byte f_0605E6F0(uint param_1)
{
  byte *pbVar1;
  
  pbVar1 = (byte *)0x606224c;
  while( true ) {
    if (*pbVar1 == 0xff) {
      return 0;
    }
    if (*pbVar1 == param_1) break;
    pbVar1 = pbVar1 + 2;
  }
  return pbVar1[1];
}

ORIG(0x0605E714) void f_0605E714(void)
{
  int iVar1;
  int iVar2;
  int a0;
  int iVar3;
  int iVar4;
  undefined2 uVar5;
  int iVar6;
  int iVar7;
  
  iVar6 = 0;
  iVar1 = x002_get_unit_record(0x99);
  f_06061850();
  iVar2 = x002_flagbyte_get(0x280);
  iVar7 = 0;
  if (0 < iVar2) {
    do {
      a0 = x002_flagbyte_get(iVar7 + 0x288);
      s1st_debug_print_dec(a0,0x14,iVar6 + 10);
      iVar3 = x002_get_unit_record(a0);
      *(undefined2 *)(iVar1 + 0x2c) = *(undefined2 *)(iVar3 + 0x2c);
      iVar4 = f_0605E6B8(a0);
      if (iVar4 != 0) {
        uVar5 = f_0605E6F0(iVar4);
        *(undefined2 *)(iVar3 + 0x2c) = uVar5;
        x002_unit_recalc(a0);
      }
      iVar7 = iVar7 + 8;
      iVar6 = iVar6 + 1;
      iVar1 = iVar1 + 0xb0;
    } while (iVar6 < iVar2);
  }
  return;
}

ORIG(0x0605E7CC) void f_0605E7CC(void)
{
  int iVar1;
  int iVar2;
  int a0;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar4 = 0;
  iVar1 = x002_get_unit_record(0x99);
  f_06061850();
  iVar2 = x002_flagbyte_get(0x280);
  if (0 < iVar2) {
    iVar5 = 0;
    do {
      a0 = x002_flagbyte_get(iVar5 + 0x288);
      iVar3 = x002_get_unit_record(a0);
      *(undefined2 *)(iVar3 + 0x2c) = *(undefined2 *)(iVar1 + 0x2c);
      x002_unit_recalc(a0);
      iVar5 = iVar5 + 8;
      iVar4 = iVar4 + 1;
      iVar1 = iVar1 + 0xb0;
    } while (iVar4 < iVar2);
  }
  return;
}

ORIG(0x0606139C) undefined1 f_0606139C(short param_1,undefined4 param_2,undefined4 param_3,undefined2 *param_4, undefined2 *param_5)
{
  u32 pipe_frame[45];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  short sVar3;
  int iVar2;
  int iVar4;
  bool bVar5;
  
  iVar4 = (int)param_1;
  if ((iVar4 - 0x80U & 0xffff) < 4) {
    iVar1 = x002_flag_test(0x2d0);
    if (iVar1 == 0) {
      *param_4 = 99;
      param_4[3] = 0;
      param_4[4] = 0xffff;
      *param_5 = 0xffff;
      param_5[1] = 0xffff;
      return 1;
    }
    if ((iVar4 != 0x80) &&
       ((iVar1 = x002_flag_test(0x971), iVar1 != 0 || (iVar1 = x002_flag_test(0x972), iVar1 != 0))))
    {
      x012_unit_set_ai_mode(iVar4,1);
    }
  }
  sVar3 = f_06061A10(iVar4);
  iVar1 = (int)sVar3;
  if ((iVar4 == 0x84) || (iVar1 == 0x84)) {
    bVar5 = *(char *)((*(volatile u32 *)0x0602A054) + 0x11f) == '\x01';
  }
  else if ((iVar4 == 0x85) || (iVar1 == 0x85)) {
    bVar5 = *(char *)((*(volatile u32 *)0x0602A054) + 0x11f) == '\x02';
  }
  else if ((iVar4 == 0x86) || (iVar1 == 0x86)) {
    bVar5 = *(char *)((*(volatile u32 *)0x0602A054) + 0x11f) == '\x03';
  }
  else if ((iVar4 == 0x87) || (iVar1 == 0x87)) {
    bVar5 = *(char *)((*(volatile u32 *)0x0602A054) + 0x11f) == '\x04';
  }
  else if ((iVar4 == 0x88) || (iVar1 == 0x88)) {
    bVar5 = *(char *)((*(volatile u32 *)0x0602A054) + 0x11f) == '\x05';
  }
  else if ((iVar4 == 0x89) || (iVar1 == 0x89)) {
    bVar5 = *(char *)((*(volatile u32 *)0x0602A054) + 0x11f) == '\x06';
  }
  else {
    if ((iVar4 != 0x8a) && (iVar1 != 0x8a)) goto LAB_060614f8;
    bVar5 = *(char *)((*(volatile u32 *)0x0602A054) + 0x11f) == '\a';
  }
  if (bVar5 != false) {
    x012_unit_set_ai_mode(iVar4,(uint)bVar5);
  }
LAB_060614f8:
  if ((((iVar4 - 0x86U & 0xffff) < 4) || ((iVar1 - 0x86U & 0xffff) < 4)) &&
     (iVar2 = x012_AI(3,(int)((short *)((u8 *)pipe_frame + 0x0)),(int)((undefined1 *)((u8 *)pipe_frame + 0x94)),0,0), (short)iVar2 != 0)) {
    x012_unit_set_ai_mode(iVar4,3);
    iVar2 = x002_get_unit_record((int)((short *)((u8 *)pipe_frame + 0x0))[0]);
    x012_ai_set_point(1,(u8)((uint)*(byte *)(iVar2 + 0x7c)),(u8)((uint)*(byte *)(iVar2 + 0x7e)));
  }
  if ((((iVar4 - 0x84U & 0xffff) < 7) || ((iVar1 - 0x84U & 0xffff) < 7)) &&
     ((0x13 < *(byte *)((*(volatile u32 *)0x0602A054) + 0x11f) && (iVar1 = x002_flag_test(0x970), iVar1 == 0)))) {
    x012_unit_set_ai_mode(iVar4,0xf);
  }
  if ((iVar4 == 9) && (iVar4 = x002_flag_test(0x970), iVar4 != 0)) {
    x012_unit_set_ai_mode(9,3);
  }
  return 0;
}

/* S2's own code (12 Nov 2026: the patch wizard's "Sc1 Character Stats in Sc2 Fix", a routine it appended at 0x060646A0
 * that recomputed units 2-18 first, taken out of the port) */
ORIG(0x06061628) undefined4 f_06061628(void)
{
  int iVar1;

  f_06061668();
  iVar1 = x002_get_unit_record(0x81);
  *(undefined1 *)(iVar1 + 0x97) = 9;
  return 1;
}

ORIG(0x06061668) void f_06061668(void)
{
  int iVar1;
  int iVar2;
  int iVar3;
  int a0;
  int iVar4;
  undefined4 local_28;
  
  local_28 = 4;
  iVar1 = x002_flagbyte_get(0x280);
  iVar4 = 1;
  if (1 < (short)iVar1) {
    do {
      a0 = iVar4 * 8 + 0x288;
      iVar2 = x002_flagbyte_get(a0);
      iVar2 = x002_get_unit_record((s16)((int)(short)iVar2));
      iVar3 = x002_get_unit_record(local_28 + 0x80);
      *(undefined1 *)(iVar2 + 0x7c) = *(undefined1 *)(iVar3 + 0x7c);
      *(undefined1 *)(iVar2 + 0x7e) = *(undefined1 *)(iVar3 + 0x7e);
      *(undefined1 *)(iVar2 + 0x7d) = 0;
      *(undefined4 *)(iVar2 + 0x74) = *(undefined4 *)(iVar3 + 0x74);
      *(undefined1 *)(iVar2 + 0x45) = *(undefined1 *)(iVar3 + 0x45);
      *(undefined1 *)(iVar2 + 0x46) = *(undefined1 *)(iVar3 + 0x46);
      *(undefined1 *)(iVar2 + 0x47) = *(undefined1 *)(iVar3 + 0x47);
      *(undefined1 *)(iVar2 + 0x52) = *(undefined1 *)(iVar3 + 0x52);
      *(undefined1 *)(iVar2 + 0x98) = *(undefined1 *)(iVar3 + 0x98);
      *(undefined1 *)(iVar2 + 0x99) = *(undefined1 *)(iVar3 + 0x99);
      *(undefined1 *)(iVar2 + 0x97) = *(undefined1 *)(iVar3 + 0x97);
      *(undefined1 *)(iVar2 + 0xa5) = 0;
      *(undefined2 *)(iVar2 + 0x80) = *(undefined2 *)(iVar3 + 0x80);
      *(undefined1 *)(iVar2 + 0x96) = 1;
      f_060617A8(iVar2);
      iVar2 = x002_flagbyte_get(a0);
      *(char *)(iVar3 + 8) = (char)iVar2;
      /* option FIX_S1_STATS_IN_S2: f_060617A8 above sets the guest's current HP and stats (+0x82..+0x94) from its base
       * stats, with no weapon or accessory; the stats stay so until the unit's first turn recomputes them. Recompute
       * them now, as the weapon swap (f_0605E714, at battle start) had before f_060617A8 undid it. The list's first
       * entry (i = 0) isn't passed through this loop, so its stats keep the swap's recompute */
      if (OPT_FIX_S1_STATS_IN_S2)
        x002_unit_recalc(iVar2);
      *(undefined1 *)(iVar3 + 0x98) = 0;
      *(undefined1 *)(iVar3 + 0x99) = 0;
      local_28 = (int)(short)((short)local_28 + 1);
      iVar4 = (int)(short)((short)iVar4 + 1);
    } while (iVar4 < (short)iVar1);
  }
  return;
}

#if OPT_SCENARIO_BANKS
/* Definitive S2 (S2 on S3's engine, the unified roster), the guest choice by the user's decision (16 Nov 2026: "S2's
 * rule, A, up to the maximum placement of 8, lowest level first, with fallback generic units as per S2 to fill any
 * gaps"): S2's test (force 1's benched characters 0-19 but 1) and S2's eight places. 19 is first, as in S2: table 2's
 * guest entry is his and fields him, and hook 27 (f_06061668) puts the list on the stand-ins from its second entry on.
 * Eldar (9) comes next when he is in the reserve, as in S2 (the user, 17 Nov 2026: "Keep priority for Eldar"). The
 * others are taken lowest level first, a promoted character's (class +0x78 above 31, X002 export 37's rule) counted
 * as its level (+0x13) + 11, a twice-promoted one's (class above 71, the Innovator tier) + 32 (the user, 17 Nov 2026:
 * "Count promotion as a +11"; 19 Nov 2026: "It should be 32, Innovator requires level 20 to promote."); a tie goes by id,
 * as S2's order. A
 * stand-in no one takes fights as the monster it is (S2's). The list is made once a battle: S3's engine gives any
 * character EXP, so a guest's level can change during the battle, and the end slots' weapon restore (f_0605E7CC)
 * calls this again to find whose weapon each saved one is. Flag byte 0x280 is cleared when the battle's scene starts (X002's area flags; kept for a
 * resumed battle, as is the list), so a count there is this battle's list. S2_BATTLE_RULES.md section 8 */
ORIG(0x06061850) void f_06061850(void)
{
  short key[20];
  u8 *rec;
  int n;
  int i;
  int j;
  int k;
  int id;

  if (x002_flagbyte_get(0x280) != 0) return;
  n = 0;
  for (i = 0; i < 0x13; i++) {                       /* 0-18; 19 below */
    k = x002_force_nibble_get(i << 2);
    if (((k & 8) == 0) || ((k & 7) != 1) || (i == 1)) continue;
    rec = (u8 *)x002_get_unit_record(i);
    /* key: the level (+ 11 promoted, + 32 twice promoted) << 6, + id + 1; Eldar's 0, first */
    k = (i == 9) ? 0 : ((rec[0x13] + (CLS_GT71(CLS_REC(rec)) ? 32 : (CLS_GT31(CLS_REC(rec)) ? 11 : 0))) << 6) + i + 1;
    for (j = n; (j > 0) && (key[j - 1] > k); j--) key[j] = key[j - 1];
    key[j] = (short)k;
    n++;
  }
  k = 0;
  i = x002_force_nibble_get(0x13 << 2);
  if (((i & 8) != 0) && ((i & 7) == 1)) {
    x002_flagbyte_set(0x288,0x13);
    k = 1;
  }
  for (j = 0; (j < n) && (k < 8); j++) {
    id = key[j] & 0x3f;
    id = (id == 0) ? 9 : id - 1;
    if (id == 9) x002_flag_set(0x972);
    x002_flagbyte_set(k * 8 + 0x288,(u8)id);
    k++;
  }
  x002_flagbyte_set(0x280,(u8)k);
  if (x002_flag_test(0x11e) != 0) {
    s1st_print_hex(k,s1st_text_cell_addr(10,0xc));
    s1st_wait_frames(10);
  }
}
#else
ORIG(0x06061850) void f_06061850(void)
{
  u32 pipe_frame[45];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  short *psVar3;
  uint uVar4;
  int iVar5;
  
  uVar4 = 0;
  iVar5 = 0;
  iVar2 = 0;
  do {
    iVar1 = x002_force_nibble_get(iVar2 << 2);
    /* S2's own test: force 1 benched (nibble 9: S2 imported S1's force as its reserves). 12 Nov 2026: SF3X's port
     * patch (force 1, active or benched) taken out */
    if (((ushort)iVar1 & 8) != 0 && ((ushort)iVar1 & 7) == 1) {
      ((short *)((u8 *)pipe_frame + 0x0))[iVar5] = (short)iVar2;
      iVar5 = (int)(short)((short)iVar5 + 1);
    }
    iVar2 = (int)(short)((short)iVar2 + 1);
  } while (iVar2 < 0x14);
  iVar2 = 0;
  if (0 < iVar5) {
    do {
      if (((short *)((u8 *)pipe_frame + 0x0))[iVar2] == 0x13) {
        x002_flagbyte_set(uVar4 * 8 + 0x288,0x13);
        uVar4 = (uint)(short)((short)uVar4 + 1);
      }
      iVar2 = (int)(short)((short)iVar2 + 1);
    } while (iVar2 < iVar5);
  }
  iVar2 = 0;
  if (0 < iVar5) {
    do {
      if (((short *)((u8 *)pipe_frame + 0x0))[iVar2] == 9) {
        x002_flag_set(0x972);
        x002_flagbyte_set(uVar4 * 8 + 0x288,9);
        uVar4 = (uint)(short)((short)uVar4 + 1);
      }
      iVar2 = (int)(short)((short)iVar2 + 1);
    } while (iVar2 < iVar5);
  }
  iVar2 = 0;
  if (0 < iVar5) {
    do {
      iVar1 = x002_flag_test(0x972);
      if ((iVar1 == 0) || (((short *)((u8 *)pipe_frame + 0x0))[iVar2] != 9)) {
        psVar3 = ((short *)((u8 *)pipe_frame + 0x0)) + iVar2;
        if ((*psVar3 != 0x13) && (*psVar3 != 1)) {
          iVar1 = x002_flag_test(0x11e);
          if (iVar1 != 0) {
            iVar1 = s1st_text_cell_addr(10,10);
            s1st_print_hex((int)*psVar3,iVar1);
            s1st_wait_frames(10);
          }
          x002_flagbyte_set(uVar4 * 8 + 0x288,(u8)((int)*psVar3));
          uVar4 = (uint)(short)((short)uVar4 + 1);
          if (7 < (int)uVar4) break;
        }
      }
      iVar2 = (int)(short)((short)iVar2 + 1);
    } while (iVar2 < iVar5);
  }
  x002_flagbyte_set(0x280,uVar4 & 0xff);
  iVar2 = x002_flag_test(0x11e);
  if (iVar2 != 0) {
    iVar2 = s1st_text_cell_addr(10,0xc);
    iVar5 = x002_flagbyte_get(0x280);
    s1st_print_hex(iVar5,iVar2);
    s1st_wait_frames(10);
  }
  return;
}
#endif

ORIG(0x06061A10) uint f_06061A10(short param_1)
{
  int iVar1;
  uint a0;
  uint a0_00;
  
  a0_00 = (uint)param_1;
  iVar1 = x002_get_unit_record((s16)(a0_00));
  if ((*(char *)(iVar1 + 0x97) == '\0') || ((int)a0_00 < 0x80)) {
    a0 = 0x84;
    do {
      iVar1 = x002_get_unit_record(a0);
      if ((uint)*(byte *)(iVar1 + 8) == (a0_00 & 0xff)) {
        return a0;
      }
      a0 = (uint)(short)((short)a0 + 1);
    } while ((int)a0 < 0x8b);
  }
  return a0_00;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x007_unit_obj_free ((s32 (*)())0x060545D8)
#define FUN_06070480 ((s32 (*)())0x06070480)
#undef f_0605E858
#undef f_0605EAC0
void f_0605E858(undefined4 param_1,int param_2,int param_3,int param_4);
void f_0605EAC0(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
int f_0605EAF8(undefined4 param_1,undefined4 param_2,int param_3,int param_4);

ORIG(0x0605E858) void f_0605E858(undefined4 param_1,int param_2,int param_3,int param_4)
{
  int iVar1;
  int iVar2;
  int a1;


  
  a1 = 0x80;
  iVar2 = a1;
  iVar1 = x007_unit_obj(0x80);
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0xa5a;
  if (iVar1 != 0) {
    iVar2 = x012_occ_build();
    *(undefined1 *)(iVar2 + 0x5d) = 0;
    param_3 = *(int *)(iVar1 + 0x14);
    iVar2 = *(int *)(iVar1 + 0x10);
    param_4 = 1;
    x012_ai_return_home_ex(*(int *)(iVar1 + 0xc),iVar2,param_3,1);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x6400;
    x012_cost_fill(0x1e);
    x012_occ_clear();
  }
  x012_e19(0x80,0x80);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x80, 0x1);
  x012_cost_fill(10);
  iVar2 = 0x8b;
  x012_unit_set_trigger_mask(0x80,0x8b);
  x012_cost_fill(10);
  iVar2 = a1;
  x012_unit_set_trigger_mask(0x8b,0x80);
  x012_cost_fill(10);
  iVar2 = 2;
  x012_unit_has_held_triggers(0x8b, 0x2);
  x012_cost_fill(0x14);
  s1st_sound_cmd(0x25b);
  x012_e36(0x8b,1);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x8b, 0x1);
  x012_cost_fill(0x1e);
  x012_e19(0x8b,0x80);
  iVar2 = x012_unit_path_to(0x8b);
  if (iVar2 != 0) {
    param_3 = *(int *)(iVar2 + 0x14);
    x012_ai_strategy_item(0x81,*(int *)(iVar2 + 0xc),param_3);
  }
  x007_unit_obj_free(0x8b);
  iVar2 = x002_get_unit_record(0x8b);
  *(undefined1 *)(iVar2 + 0x99) = 0;
  iVar2 = x002_get_unit_record(0x8b);
  *(undefined1 *)(iVar2 + 0x98) = 0;
  FUN_06070480(0x81);
  x012_e19(0x3c,0x80);
  x012_e19(0x14,0x80);
  x012_e19(0x3c,0x80);
  x002_flag_set(0x2d0);
  x002_cutscene_end();
  return;
}

ORIG(0x0605EAC0) void f_0605EAC0(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0xa67;
  x012_e19(9,0x80);
  iVar1 = x002_cutscene_end();
  return;
}

ORIG(0x0605EAF8) int f_0605EAF8(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0xa68;
  x012_e19(0x81,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x006_invalidate_stream ((s32 (*)())0x06043DC0)
#define x006_rebuild_blocks ((s32 (*)())0x06043DB4)
#define FUN_060703e4 ((s32 (*)())0x060703E4)
#define FUN_06070468 ((s32 (*)())0x06070468)
#define f_0605ECA4 ((s32 (*)())FN(0x0605ECA4))
#undef f_0605EA3C
#undef f_0605EC0C
#undef f_0605EC58
undefined4 f_0605E55C(void);
void f_0605E9D4(void);
void f_0605EA3C(void);
void f_0605EB34(void);
void f_0605EB7C(void);
void f_0605EC0C(void);
void f_0605EC58(void);
void f_0605ED54(void);

ORIG(0x0605E55C) undefined4 f_0605E55C(void)
{
  int iVar1;
  dword dVar2;
  s32 (*ft)() = x002_flag_test;

  dVar2 = 0xa87;
  iVar1 = ft(0x210);
  if ((iVar1 != 0) || (iVar1 = ft(0x2d1), iVar1 != 0)) {
    dVar2 += 1;
  }
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = dVar2;
  x012_e19(0x3c,0x80);
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E9D4) void f_0605E9D4(void)
{
  
  x002_cutscene_begin();
  x012_monster(9,0x1b);
  (*(volatile u32 *)0x06023B04) = 0xa5f;
  x012_e19(9,0x80);
  x012_e19(0x1b,0x80);
  x012_e19(9,0x80);
  x002_flag_set(0x970);
  x002_cutscene_end();
  return;
}

ORIG(0x0605EA3C) void f_0605EA3C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x012_monster(0x80,9);
  (*(volatile u32 *)0x06023B04) = 0xa62;
  x012_e19(0x80,0x80);
  x012_e19(9,0x80);
  x012_e19(0x80,0x80);
  x012_e19(9,0x80);
  x012_e19(0x80,0x80);
  iVar1 = x002_get_unit_record(9);
  *(undefined1 *)(iVar1 + 0x97) = 0;
  x002_flag_set(0x971);
  x002_cutscene_end();
  return;
}

ORIG(0x0605EB34) void f_0605EB34(void)
{
  int iVar1;
  int iVar2;

  iVar1 = x007_unit_obj(0x13);
  if (iVar1 != 0) {
    iVar2 = x012_occ_build();   /* r4/r5 are left as they are: the callee reads them */
    *(undefined1 *)(iVar2 + 0x5d) = 0;
    x012_ai_return_home_ex
              (*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x10),*(int *)(iVar1 + 0x14),1)
    ;
    x012_occ_clear();
  }
  return;
}

ORIG(0x0605EB7C) void f_0605EB7C(void)
{
  /* funcdiff: --stub 06070000=0 --nargs 06070000=1 */
  /* the cost_fill wait of a cutscene is answered with 0, so the grid runs the whole sequence */
  int a0;

  a0 = x012_unit_path_to(0x13);
  x012_unit_has_held_triggers(0x13, 0x1);
  (*(volatile u32 *)0x06023B04) = 0xa6a;
  x012_e19(0x13,0x80);
  x012_e19(0x14,0x80);
  x012_unit_has_held_triggers(0x13, 0x1);
  x012_ai_return_home(0x13);
  x012_cost_fill(10);
  *(undefined1 *)(a0 + 0x5d) = 0;
  x005_obj_move_to(a0,*(int *)(a0 + 0xc),*(int *)(a0 + 0x10) + 0xfc000000,*(int *)(a0 + 0x14));
  x012_cost_fill(0x3c);
  return;
}

ORIG(0x0605EC0C) void f_0605EC0C(void)
{
  /* funcdiff: --stub 06070000=0 --nargs 06070000=1 */
  /* the cost_fill wait of the called cutscene part is answered with 0, so the grid runs the whole sequence */
  x002_cutscene_begin();
  ((s32 (*)())f_0605EB34)();
  (*(volatile u32 *)0x06023B04) = 0xa69;
  x012_e19(0x13,0x80);
  ((s32 (*)())f_0605EB7C)();
  x002_cutscene_end();
  return;
}

ORIG(0x0605EC58) void f_0605EC58(void)
{
  /* funcdiff: --stub 06070000=0 --nargs 06070000=1 */
  /* the cost_fill wait of the called cutscene part is answered with 0, so the grid runs the whole sequence */
  x002_cutscene_begin();
  ((s32 (*)())f_0605EB34)();
  (*(volatile u32 *)0x06023B04) = 0xa80;
  x012_e19(0x13,0x80);
  ((s32 (*)())f_0605EB7C)();
  x002_cutscene_end();
  return;
}

ORIG(0x0605ED54) void f_0605ED54(void)
{
  /* funcdiff: --stub 06070150=0x060E0000,060111C0=0,06070000=0,060700E4=0,060701E0=0,06070180=0,060703E4=0,0607027C=0,06070288=0,060701B0=0,060701BC=0,0607018C=0,06070198=0,060701F8=0,06070204=0,06070174=0,06070168=0,060701A4=0,0607024C=0,06070030=0,06070060=0,06070468=0 --nargs 06070150=1,060111C0=1,06070000=1,060700E4=2,060701E0=2,06070180=1,060703E4=3,0607027C=4,06070288=0,060701B0=2,060701BC=1,0607018C=3,06070198=1,060701F8=2,06070204=2,06070174=1,06070168=2,060701A4=3,0607024C=2,06070030=2,06070060=1,06070468=0 */
  /* a battle cutscene: the X012 exports and the 1ST frame wait are answered with 0 (unit_path_to with a scratch address) and given their real argument counts, so the grid runs the whole sequence and compares every call and its arguments */
  u16 pipe_list[5];   /* two (unit, 1) pairs and the -1 end mark: the list the sprite loader reads */
  int iVar1;
  s16 *a3;

  pipe_list[0] = 0x14;
  pipe_list[1] = 1;
  pipe_list[2] = 0x15;
  pipe_list[3] = 1;
  pipe_list[4] = 0xffff;
  s1st_sound_cmd(0xf0);
  bank_s2_file_load(0x173,0);
  s1st_fade_to_black(0x73,0x1e);
  s1st_fade_wait();
  x002_cutscene_begin();
  FUN_06070468();
  bank_s2_file_load_wait(0x486,0x210000);
  x005_sprite_register_sheet(0x210000);
  x012_range_from_cost(pipe_list, 0x2d0000);
  x012_battle_deploy(0x6062280);
  a3 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x9000;
  *(*(u16 *volatile *)0x0603CA20) = *a3;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  iVar1 = x002_force_nibble_get(0x54);
  if (iVar1 == 10) {
    x012_ai_strategy_item(0x15, 0x5900000, 0x6700000);
  }
  x012_cost_fill(2);
  x012_ai_return_home_ex(0x4ca0000, -1, 0x3000000, 0);
  x006_invalidate_stream();
  x006_rebuild_blocks();
  x012_cost_fill(2);
  x012_ai_strategy_magic(0x14, 0);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x012_cost_fill(0x1e);
  iVar1 = x002_force_nibble_get(0x54);
  if (iVar1 == 10) {
    (*(volatile u32 *)0x06023B04) = 0xa6c;
    x012_e19(0x15, 0x80);
    x012_unit_has_held_triggers(0x14, 0x1);
    x012_unit_has_held_triggers(0x3d, 0x1);
    x012_ai_return_home(0x3d);
    FUN_060703e4(0x3d, 0x10015, 0x6063dc8);
    FUN_060703e4(0x14, 0x10015, 0x6063dc8);
    x012_ai_return_home_ex(0x5900000, -1, 0x6700000, 1);
    (*(s16 *volatile *)0x0603CA80)[1] = 0x3000;
    x012_occ_clear();
    x012_e19(0x3d, 0x80);
    x012_e36(0x15, 3);
    x012_unit_set_ai_mode(0x15);
    x012_cost_fill(10);
    x012_ai_return_home_ex(0x5700000, -1, 0x5f00000, 1);
    (*(s16 *volatile *)0x0603CA80)[1] = 0x9000;
    x012_e36(0x15, 2);
    x012_AI(0x15, 0x5900000, 0x5f00000);
    x012_unit_slot_flags(0x15);
    x012_e36(0x15, 1);
    x012_unit_set_trigger_mask(0x15, 0x14);
    x012_e36(0x15, 3);
    x012_unit_set_ai_mode(0x15);
    x012_e19(0x15, 0x80);
    x012_e36(0x14, 3);
    x012_unit_set_ai_mode(0x14);
  }
  FUN_060703e4(0x15, 0x1003e, 0x6063dc8);
  FUN_060703e4(0x3d, 0x1003e, 0x6063dc8);
  FUN_060703e4(0x14, 0x1003e, 0x6063dc8);
  x012_cost_fill(0x1e);
  x012_path_xy(0x15);
  x012_path_xy(0x3d);
  x012_path_xy(0x14);
  (*(volatile u32 *)0x06023B04) = 0xa6f;
  x012_unit_has_held_triggers(0x3e, 0x1);
  x012_ai_return_home(0x3e);
  x012_e19(0x3e, 0x80);
  x012_unit_has_held_triggers(0x15, 0x1);
  x012_e19(0x15, 0x80);
  x012_unit_has_held_triggers(0x3e, 0x2);
  x012_ai_return_home(0x3e);
  x012_e19(0x3e, 0x80);
  x012_unit_set_trigger_mask(0x14, 0x15);
  x012_cost_fill(0xe);
  x012_unit_set_trigger_mask(0x14, 0x3e);
  x012_unit_set_trigger_mask(0x15, 0x3e);
  x012_e36(0x3d, 4);
  x012_unit_set_ai_mode(0x3d);
  x012_e19(0x3d, 0x80);
  x012_unit_has_held_triggers(0x3e, 0x2);
  x012_ai_return_home(0x3e);
  x012_e19(0x3e, 0x80);
  x012_unit_has_held_triggers(0x3e, 0x2);
  x012_ai_return_home(0x3e);
  x012_e36(0x15, 4);
  x012_unit_set_ai_mode(0x15);
  x012_e19(0x15, 0x80);
  x012_monster(0x15, 0x14);
  x012_e36(0x15, 3);
  x012_e36(0x14, 3);
  x012_unit_set_ai_mode(0x14);
  x012_unit_set_trigger_mask(0x14, 0x3e);
  x012_unit_set_trigger_mask(0x15, 0x3e);
  x012_e36(0x3d, 4);
  x012_unit_set_ai_mode(0x3d);
  x012_e19(0x3d, 0x80);
  x012_unit_has_held_triggers(0x3e, 0x2);
  x012_ai_return_home(0x3e);
  x012_e19(0x3e, 0x80);
  f_0605ECA4(0x3e);
  x012_cost_fill(0x1e);
  x012_monster(0x3d, 0x14);
  x012_unit_has_held_triggers(0x3d, 0x1);
  x012_unit_has_held_triggers(0x14, 0x1);
  x012_ai_return_home(0x14);
  x012_e19(0x3d, 0x80);
  x012_unit_set_trigger_mask(0x15, 0x14);
  x012_e36(0x15, 4);
  x012_unit_set_ai_mode(0x15);
  x012_e19(0x3f, 0x80);
  x012_unit_has_held_triggers(0x3d, 0x1);
  x012_unit_has_held_triggers(0x14, 0x1);
  x012_unit_has_held_triggers(0x15, 0x1);
  x012_ai_return_home(0x15);
  FUN_060703e4(0x3d, 0x1003f, 0x6063dc8);
  FUN_060703e4(0x14, 0x1003f, 0x6063dc8);
  FUN_060703e4(0x15, 0x1003f, 0x6063dc8);
  x012_cost_fill(10);
  x012_path_dirs(0x3f, 0x6062328);
  x012_cost_fill(5);
  x012_path_dirs(0x40, 0x6062378);
  x012_ai_return_home_ex(0x5700000, -1, 0x6300000, 1);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x3000;
  x012_occ_clear();
  x012_ai_return_home(0x3f);
  x012_unit_set_trigger_mask(0x3f, 0x14);
  x012_ai_return_home(0x40);
  x012_unit_set_trigger_mask(0x40, 0x14);
  x012_e36(0x3f, 3);
  x012_unit_set_ai_mode(0x3f);
  x012_e19(0x3f, 0x80);
  x012_unit_set_trigger_mask(0x40, 0x3f);
  x012_e36(0x40, 3);
  x012_unit_set_ai_mode(0x40);
  x012_cost_fill(10);
  x012_unit_set_trigger_mask(0x40, 0x14);
  x012_e19(0x40, 0x80);
  x012_e19(0x14, 0x80);
  x012_e36(0x3f, 3);
  x012_unit_set_ai_mode(0x3f);
  x012_e19(0x3f, 0x80);
  x012_unit_has_held_triggers(0x15, 0x1);
  x012_ai_return_home(0x15);
  x012_e36(0x15, 4);
  x012_unit_set_ai_mode(0x15);
  x012_e19(0x15, 0x80);
  x012_unit_has_held_triggers(0x40, 0x1);
  x012_ai_return_home(0x40);
  x012_e19(0x40, 0x80);
  x012_unit_set_trigger_mask(0x3f, 0x40);
  x012_e36(0x3f, 4);
  x012_unit_set_ai_mode(0x3f);
  x012_cost_fill(10);
  x012_unit_set_trigger_mask(0x3f, 0x14);
  x012_e19(0x3f, 0x80);
  x012_unit_has_held_triggers(0x3d, 0x1);
  x012_unit_has_held_triggers(0x14, 0x1);
  x012_unit_has_held_triggers(0x15, 0x1);
  x012_ai_return_home(0x15);
  x012_monster(0x3d, 0x15);
  x012_cost_fill(0x14);
  x012_e36(0x3d, 3);
  x012_e36(0x15, 3);
  x012_e36(0x14, 3);
  x012_unit_set_ai_mode(0x14);
  x012_cost_fill(10);
  x012_path_xy(0x15);
  x012_path_xy(0x3d);
  x012_path_xy(0x14);
  x012_path_dirs(0x40, 0x60623c8);
  x012_cost_fill(5);
  x012_path_dirs(0x3f, 0x60623c8);
  x012_cost_fill(10);
  x012_path_dirs(0x14, 0x60623c8);
  x012_cost_fill(5);
  x012_path_dirs(0x15, 0x60623c8);
  x012_cost_fill(2);
  x012_path_dirs(0x3d, 0x60623c8);
  x012_cost_fill(10);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  return;
}

