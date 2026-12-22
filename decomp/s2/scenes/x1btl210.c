/* X1BTL210.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#include "split.h"         /* (BANK_SYNC) the Synchronology's split battles: split_arm */
#include "sync_fall.h"     /* (BANK_SYNC) the waterfall's retry: sync_fall_retry */

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605E680 ((s32 (*)())FN(0x0605E680))
undefined4 f_0605E1F4(void);
undefined4 f_0605E2F4(void);
undefined4 f_0605E384(void);
undefined4 f_0605E3A8(void);
undefined4 f_0605E3CC(void);
undefined4 f_0605E44C(void);
undefined4 f_0605E67C(void);
undefined4 f_060606D8(short param_1);
undefined4 f_06060788(undefined2 param_1,short param_2,short param_3);

ORIG(0x0605E1F4) undefined4 f_0605E1F4(void)
{
  int iVar1;
  
  if (((*(volatile s8 *)0x060610EC) == -1) && (iVar1 = x002_flag_test(0x855), iVar1 != 0)) {
    (*(volatile s8 *)0x060610EC) = *(char *)((*(volatile u32 *)0x0602A054) + 0x11f);
  }
  iVar1 = x002_flag_test(0x213);
  if ((iVar1 == 0) || (iVar1 = x002_flag_test(0x855), iVar1 != 0)) {
    iVar1 = x002_flag_test(0x217);
    if (iVar1 == 0) {
      return 0;
    }
    iVar1 = x002_flag_test(0x856);
    if (iVar1 != 0) {
      return 0;
    }
    if ((int)(*(volatile s8 *)0x060610EC) == (uint)*(byte *)((*(volatile u32 *)0x0602A054) + 0x11f)) {
      return 0;
    }
    iVar1 = x002_get_unit_record(0x80);
    *(undefined1 *)(iVar1 + 0x9a) = 0;
    x002_flag_set(0x10b);
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 999;
  }
  else {
    x002_flag_set(0x854);
    iVar1 = x002_get_unit_record(0x80);
    *(undefined1 *)(iVar1 + 0x9a) = 0xb;
    x002_flag_set(0x10b);
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 999;
  }
  iVar1 = (*(volatile u32 *)0x0602A054);
  *(undefined2 *)((*(volatile u32 *)0x0602A054) + 0x10) = 0x66;
  *(undefined2 *)(iVar1 + 0x12) = 1;
  return 0x3d;
}

ORIG(0x0605E2F4) undefined4 f_0605E2F4(void)
{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  
  iVar1 = x002_get_unit_record(0x80);
  f_0605E680();
  iVar2 = x002_flag_test(0x856);
  uVar3 = 0;
  if ((iVar2 == 0) && (uVar3 = 0, *(short *)(iVar1 + 0x82) == 1)) {
    iVar1 = x002_get_unit_record(0x80);
    *(undefined1 *)(iVar1 + 0x9a) = 0;
    x002_flag_set(0x10b);
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 999;
    iVar1 = (*(volatile u32 *)0x0602A054);
    uVar3 = 0x3d;
    *(undefined2 *)((*(volatile u32 *)0x0602A054) + 0x10) = 0x66;
    *(undefined2 *)(iVar1 + 0x12) = 1;
  }
  return uVar3;
}

ORIG(0x0605E384) undefined4 f_0605E384(void)
{
  x002_flag_set(0x855);
  x002_flag_set(0x856);
  return 0;
}

ORIG(0x0605E3A8) undefined4 f_0605E3A8(void)
{
  x002_flag_clear(0x855);
  x002_flag_clear(0x856);
  /* (BANK_SYNC, 27 Nov 2026: the waterfall's retry, sync_fall.h) battle B10 lost while Synbios's battle B15 waits in its
   * record: the whole waterfall again from the first switch (the user, round 45 "b)"), Synbios's force (1) healed, and the
   * retry switch armed: this defeat's exit (16 -> 93) goes to S1's battle B15, fresh. (22 Dec 2026, wfp1: the owner's new
   * order) B15 waits only between switch W4 (SYNC_FALL_BOTH) and an end (SYNC_FALL_END1): with phase 1's order (no
   * alternation) B10 is fought after B15 has ended, so a B10 lost there is the game's own defeat (Rhineside Church).
   * (22 Dec 2026, wfp3: WO3 "B)") lost while both battles are on: both start again from the alternation's start (sync_fall.h:
   * B15 from the restart copy, this battle from its start, both forces healed at B15's set-up); the retry switch takes S2's
   * defeat exit to S1 at once, S2 held at 16.0 */
  if (bank_done(SYNC_FALL_BOTH) && !bank_done(SYNC_FALL_END1)) {
    sync_fall_retry(1);
    sync_fall_arm();
  }
  return 0;
}

ORIG(0x0605E3CC) undefined4 f_0605E3CC(void)
{
  x002_flag_clear(0x855);
  x002_flag_clear(0x856);
  return 0;
}

/* slot 16, the map set up again (X007's x007_map_return and export 17; the original's does nothing). (BANK_SYNC, 22 Dec 2026,
 * wfp3: WO9 "A)") a save of the old orders made in this battle: its done bits read in this order (sync_fall.h sync_old_s2) */
ORIG(0x0605E44C) undefined4 f_0605E44C(void)
{
#if BANK_SYNC
  sync_old_s2();
#endif
  return 0;
}

/* slot 18, a fresh start (X007: flag 0x109 clear and no waiting record; the original's does nothing). (BANK_SYNC, 22 Dec 2026,
 * wfp3: WO4r "A)", WO6 "A)") parts B and C play again when their triggers are reached: their flags 0x855 / 0x856 cleared, as
 * the original's defeat and Egress hooks (slots 10, 11) clear them; in the Synchronology B10 also starts fresh after a fall
 * on Synbios's side (the restart, sync_fall.h), while S2's flags waited in its slot. The original never starts it fresh
 * with them set (its win sets them, and the battle is not entered again) */
ORIG(0x0605E67C) undefined4 f_0605E67C(void)
{
#if BANK_SYNC
  if (bank_sync_on()) {
    x002_flag_clear(0x855);
    x002_flag_clear(0x856);
  }
#endif
  return 0;
}

ORIG(0x060606D8) undefined4 f_060606D8(short param_1)
{
  bool bVar1;
  undefined4 uVar2;
  int iVar3;
  
  iVar3 = (int)param_1;
  switch(iVar3) {
  case 0x88:
  case 0x89:
    iVar3 = x002_get_unit_record(iVar3);
    if (*(byte *)(iVar3 + 0x98) < 0x80) {
      return 0;
    }
    iVar3 = x002_flag_test(0x215);
    bVar1 = iVar3 == 0;
    break;
  default:
    goto switchD_060606f6_caseD_8a;
  case 0x93:
  case 0x94:
    iVar3 = x002_get_unit_record(iVar3);
    if (*(byte *)(iVar3 + 0x98) < 0x80) {
      return 0;
    }
    iVar3 = x002_get_unit_record(0x91);
    if (0 < *(short *)(iVar3 + 0x82)) {
      return 0;
    }
    iVar3 = x002_get_unit_record(0x92);
    bVar1 = 0 < *(short *)(iVar3 + 0x82);
  }
  uVar2 = 5;
  if (bVar1) {
switchD_060606f6_caseD_8a:
    uVar2 = 0;
  }
  return uVar2;
}

ORIG(0x06060788) undefined4 f_06060788(undefined2 param_1,short param_2,short param_3)
{
  bool bVar1;
  int iVar2;
  
  iVar2 = (int)param_3;
  switch(param_1) {
  case 0x88:
    if ((param_2 == 0x16) && (iVar2 == 0x13)) {
      return 0;
    }
    if ((param_2 == 0x16) && (iVar2 == 0x12)) {
      return 0;
    }
    if ((param_2 == 0x18) && (iVar2 == 0x13)) {
      return 0;
    }
    if ((param_2 == 0x18) && (iVar2 == 0x12)) {
      return 0;
    }
    if (param_2 != 0x15) {
      return 1;
    }
    bVar1 = 4 < (iVar2 - 0x14U & 0xffff);
    break;
  case 0x89:
    if ((param_2 == 0x18) && (iVar2 == 0xf)) {
      return 0;
    }
    if ((param_2 == 0x18) && (iVar2 == 0x10)) {
      return 0;
    }
    if ((param_2 == 0x16) && (iVar2 == 0xf)) {
      return 0;
    }
    if ((param_2 == 0x16) && (iVar2 == 0x10)) {
      return 0;
    }
    if (param_2 != 0x15) {
      return 1;
    }
    bVar1 = 0xe < iVar2;
    break;
  default:
    goto switchD_060607a6_caseD_8a;
  case 0x93:
    if ((param_2 == 6) && (iVar2 == 9)) {
      return 0;
    }
    if ((param_2 == 7) && (iVar2 == 9)) {
      return 0;
    }
    if ((param_2 == 6) && (iVar2 == 0xb)) {
      return 0;
    }
    if ((param_2 == 7) && (iVar2 == 0xb)) {
      return 0;
    }
    if ((iVar2 == 8) && (param_2 < 6)) {
      return 0;
    }
    if (iVar2 != 0xc) {
      return 1;
    }
    bVar1 = 5 < param_2;
    break;
  case 0x94:
    if ((param_2 == 5) && (iVar2 == 0xe)) {
      return 0;
    }
    if ((param_2 == 6) && (iVar2 == 0xe)) {
      return 0;
    }
    if ((param_2 == 5) && (iVar2 == 0x10)) {
      return 0;
    }
    if ((param_2 == 6) && (iVar2 == 0x10)) {
      return 0;
    }
    if ((iVar2 == 0xd) && (param_2 < 6)) {
      return 0;
    }
    if (iVar2 != 0x11) {
      return 1;
    }
    bVar1 = 5 < param_2;
  }
  if (!bVar1) {
    return 0;
  }
switchD_060607a6_caseD_8a:
  return 1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
undefined4 f_0605E3F8(undefined4 param_1,undefined4 param_2,int param_3,int param_4);

ORIG(0x0605E3F8) undefined4 f_0605E3F8(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  dword dVar2;
  
  iVar1 = x002_flag_test(0x855);
  dVar2 = 0x9ab;
  if (iVar1 != 0) {
    dVar2 = 0x9ac;
  }
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = dVar2;
  x012_e19(0x3c,0x80);
  x002_cutscene_end();
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
undefined4 f_0605E450(int param_1,undefined4 param_2,undefined4 param_3,int param_4);

ORIG(0x0605E450) undefined4 f_0605E450(int param_1,undefined4 param_2,undefined4 param_3,int param_4)
{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  int iVar5;
  int iVar6;
  undefined4 uVar7;
  int a5;
  int a3;
  int *piVar8;
  int *piVar9;
  uint uVar10;
  
  uVar10 = param_1 - 1;
  if (uVar10 < 2) {
    a5 = uVar10 * 2 + 1;
    x002_cutscene_begin();
    piVar8 = (int *)(uVar10 * 8 + 0x6061114);
    iVar5 = x002_get_unit_record(*piVar8 + 0x80);
    bVar1 = *(byte *)(iVar5 + 0x7c);
    iVar5 = x002_get_unit_record(*piVar8 + 0x80);
    bVar2 = *(byte *)(iVar5 + 0x7e);
    iVar5 = a5 * 4;
    piVar9 = (int *)(iVar5 + 0x6061114);
    iVar6 = x002_get_unit_record(*piVar9 + 0x80);
    bVar3 = *(byte *)(iVar6 + 0x7c);
    iVar6 = x002_get_unit_record(*piVar9 + 0x80);
    bVar4 = *(byte *)(iVar6 + 0x7e);
    iVar6 = (*(int *)(uVar10 * 0x10 + 0x60610f4) * 0x20 + 0x10) * 0x10000;
    x012_ai_strategy_item
              (*piVar8 + 0x80,(*(int *)(uVar10 * 0x10 + 0x60610f0) * 0x20 + 0x10) * 0x10000,iVar6,
               param_4,param_1);
    x012_ai_strategy_magic(*piVar8 + 0x80,1,iVar6,param_4,param_1,a5);
    *(short *)((*(volatile u32 *)0x0603CA80) + 2) = (short)*(undefined4 *)(uVar10 * 8 + 0x6061128);
    x012_occ_clear();
    iVar6 = ((uint)bVar2 * 0x20 + 0x10) * 0x10000;
    x012_AI(*piVar8 + 0x80,((uint)bVar1 * 0x20 + 0x10) * 0x10000,iVar6,param_4,param_1);
    x012_ai_approach_attack(*piVar8 + 0x80,3,iVar6,param_4,param_1,a5);
    x003_msg_arg_set(*piVar8 + 0x80,1);
    a3 = 1;
    x003_msg_window(0x97c,0xa0,0x90,1);
    iVar6 = (*(int *)(a5 * 8 + 0x60610f4) * 0x20 + 0x10) * 0x10000;
    x012_ai_strategy_item
              (*piVar9 + 0x80,(*(int *)(a5 * 8 + 0x60610f0) * 0x20 + 0x10) * 0x10000,iVar6,a3,
               param_1);
    x012_ai_strategy_magic(*piVar9 + 0x80,1,iVar6,a3,param_1,a5);
    *(short *)((*(volatile u32 *)0x0603CA80) + 2) = (short)*(undefined4 *)(iVar5 + 0x6061128);
    x012_occ_clear();
    iVar5 = ((uint)bVar4 * 0x20 + 0x10) * 0x10000;
    x012_AI(*piVar9 + 0x80,((uint)bVar3 * 0x20 + 0x10) * 0x10000,iVar5,a3,param_1);
    if (param_1 == 1) {
      iVar6 = 1;
    }
    else {
      iVar6 = 3;
    }
    x012_ai_approach_attack(*piVar9 + 0x80,iVar6,iVar5,a3,param_1,a5);
    x003_msg_arg_set(*(int *)(a5 * 4 + 0x6061114) + 0x80,1);
    x003_msg_window(0x97c,0xa0,0x90,1);
    x002_cutscene_end();
    uVar7 = 1;
  }
  else {
    uVar7 = 0;
  }
  return uVar7;
}

