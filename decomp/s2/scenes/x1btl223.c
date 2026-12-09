/* X1BTL223.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#include "rogan_joins.h"    /* OPT_ROGAN_JOINS: ROGAN_ABSENT (the joined flag hides him as flag 0x518 clear does) */

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_06060880 ((s32 (*)())FN(0x06060880))
undefined4 f_0605E1FC(undefined4 param_1,int param_2,int param_3,int param_4,int param_5,int param_6, int param_7,int param_8,int param_9);
undefined4 f_0605E290(void);
undefined4 f_0605E2B4(void);
undefined4 f_0605E324(void);
undefined4 f_06060678(void);

ORIG(0x0605E1FC) undefined4 f_0605E1FC(undefined4 param_1,int param_2,int param_3,int param_4,int param_5,int param_6, int param_7,int param_8,int param_9)
{
  int iVar1;
  undefined4 uVar2;
  int unaff_r8;
  int in_pr;
  
  iVar1 = f_06060880();
  uVar2 = 0;
  if (iVar1 == 0) {
    iVar1 = x002_get_unit_record(0x93);
    uVar2 = 0;
    if (*(short *)(iVar1 + 0x82) == 0) {
      x002_cutscene_begin();
      x012_ai_move_and_act
                (0x93,param_2,param_3,param_4,in_pr,unaff_r8,param_5,param_6,param_7,param_8,param_9
                );
      x002_force_nibble_set(0x6c,0);
      x002_cutscene_end();
      x002_flag_set(0x901);
      uVar2 = 2;
    }
  }
  return uVar2;
}

ORIG(0x0605E290) undefined4 f_0605E290(void)
{
  x002_force_nibble_set(0x6c,0);
  x002_flag_clear(0x94f);
  return 0;
}

ORIG(0x0605E2B4) undefined4 f_0605E2B4(void)
{
  x002_force_nibble_set(0x6c,0);
  x002_flag_clear(0x94f);
  return 0;
}

ORIG(0x0605E324) undefined4 f_0605E324(void)
{
  u32 pipe_frame[82];   /* the stack locals at Ghidra's offsets */
  bool bVar1;
  short sVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  sVar2 = bank_s2_force_list(1,((short *)((u8 *)pipe_frame + 0x0)));
  iVar6 = (int)sVar2;
  iVar4 = 0;
  iVar5 = 0;
  if (0 < iVar6) {
    do {
      bVar1 = false;
      iVar3 = 0;
      do {
        if (((short *)((u8 *)pipe_frame + 0x0))[iVar4] == *(short *)(iVar3 * 2 + 0x6060dd8)) {
          bVar1 = true;
          break;
        }
        iVar3 = (int)(short)((short)iVar3 + 1);
      } while (iVar3 < 6);
      if (!bVar1) {
        ((short *)((u8 *)pipe_frame + 0x92))[iVar5 + 1] = ((short *)((u8 *)pipe_frame + 0x0))[iVar4];
        iVar5 = (int)(short)((short)iVar5 + 1);
      }
      iVar4 = (int)(short)((short)iVar4 + 1);
    } while (iVar4 < iVar6);
  }
  iVar4 = 0;
  do {
    iVar3 = x002_flag_test(0x412);
    if (iVar3 == 0) {
      bVar1 = *(short *)(iVar4 * 2 + 0x6060dd8) == 0x25;
    }
    else {
      bVar1 = *(short *)(iVar4 * 2 + 0x6060dd8) == 0x24;
    }
    if (!bVar1) {
      bVar1 = false;
      iVar3 = 0;
      if (0 < iVar6) {
        do {
          if (((short *)((u8 *)pipe_frame + 0x0))[iVar3] == *(short *)(iVar4 * 2 + 0x6060dd8)) {
            bVar1 = true;
          }
          iVar3 = (int)(short)((short)iVar3 + 1);
        } while (iVar3 < iVar6);
      }
      if ((!bVar1) && (0 < iVar5)) {
        x002_force_bench((int)((short *)((u8 *)pipe_frame + 0x92))[iVar5]);
        x002_force_nibble_set
                  ((int)*(short *)(iVar4 * 2 + 0x6060dd8) << 2,
                   (u8)((int)*(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x102)));
        iVar5 = (int)(short)((short)iVar5 + -1);
      }
    }
    iVar4 = (int)(short)((short)iVar4 + 1);
  } while (iVar4 < 6);
  return 0;
}

ORIG(0x06060678) undefined4 f_06060678(void)
{
  u32 pipe_frame[47];   /* the stack locals at Ghidra's offsets */
  short sVar2;
  int iVar1;
  undefined1 uVar3;
  undefined2 *puVar4;
  int iVar5;
  int iVar6;
  
  sVar2 = bank_s2_force_list(1,((short *)((u8 *)pipe_frame + 0x0)));
  iVar5 = 0;
  iVar6 = 5;
  if (0 < sVar2) {
    do {
      iVar1 = x002_get_unit_record((int)((short *)((u8 *)pipe_frame + 0x0))[iVar5]);
      *(undefined1 *)(iVar1 + 0x98) = 2;
      switch(((short *)((u8 *)pipe_frame + 0x0))[iVar5]) {
      case 0x14:
        *(char *)(iVar1 + 0x7c) = (char)(*(volatile s16 *)0x06062194);
        uVar3 = (undefined1)(*(volatile s16 *)0x06062196);
        goto LAB_06060714;
      case 0x15:
        puVar4 = (undefined2 *)0x60621a0;
        break;
      case 0x16:
        *(char *)(iVar1 + 0x7c) = (char)(*(volatile s16 *)0x06062198);
        uVar3 = (undefined1)(*(volatile s16 *)0x0606219A);
LAB_06060714:
        *(undefined1 *)(iVar1 + 0x7e) = uVar3;
        goto LAB_06060756;
      case 0x17:
        puVar4 = (undefined2 *)0x606219c;
        break;
      default:
        *(char *)(iVar1 + 0x7c) = (char)*(undefined2 *)(iVar6 * 4 + 0x6062194);
        *(char *)(iVar1 + 0x7e) = (char)(&(*(volatile s16 *)0x06062196))[iVar6 * 2];
        iVar6 = (int)(short)((short)iVar6 + 1);
        goto LAB_06060756;
      case 0x24:
      case 0x25:
        puVar4 = (undefined2 *)0x60621a4;
      }
      *(char *)(iVar1 + 0x7c) = (char)*puVar4;
      *(char *)(iVar1 + 0x7e) = (char)puVar4[1];
LAB_06060756:
      iVar5 = (int)(short)((short)iVar5 + 1);
    } while (iVar5 < sVar2);
  }
  iVar5 = x002_flag_test(0x412);
  if (iVar5 == 0) {
    iVar5 = x002_get_unit_record(0x80);
    *(undefined2 *)(iVar5 + 0x82) = 0;
    *(undefined1 *)(iVar5 + 0x98) = 0;
    *(undefined1 *)(iVar5 + 0x99) = 0;
    iVar5 = x002_get_unit_record(0x9a);
    *(undefined1 *)(iVar5 + 0x98) = 2;
    *(undefined1 *)(iVar5 + 0x99) = 1;
    x012_unit_set_ai_mode(0x81,1);
    x012_unit_set_ai_mode(0x82,1);
  }
  else {
    iVar5 = x002_get_unit_record(0x9a);
    *(undefined1 *)(iVar5 + 0x98) = 0;
    *(undefined1 *)(iVar5 + 0x99) = 0;
    *(undefined2 *)(iVar5 + 0x82) = 0;
  }
  iVar5 = x002_flag_test(0x518);
  ROGAN_ABSENT(iVar5);
  if (iVar5 == 0) {
    iVar5 = x002_get_unit_record(0x94);
    *(undefined2 *)(iVar5 + 0x82) = 0;
    *(undefined1 *)(iVar5 + 0x99) = 0;
  }
  iVar5 = x002_get_unit_record(0x1b);
  *(undefined1 *)(iVar5 + 0x96) = 0;
  x002_force_nibble_set(0x6c,2);
  return 1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
undefined4 f_0605E2E0(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
void f_0605E464(undefined4 param_1,undefined4 param_2,int param_3,int param_4);

ORIG(0x0605E2E0) undefined4 f_0605E2E0(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x9a2;
  x012_e19(0x3c,0x80);
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E464) void f_0605E464(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;

  
  iVar1 = x002_flag_test(0x94f);
  if (iVar1 == 0) {
    x002_cutscene_begin();
    (*(volatile u32 *)0x06023B04) = 0x9a3;
    iVar1 = 1;
    x012_unit_has_held_triggers(0x9a, 0x1);
    x012_ai_return_home(0x9a);
    x012_unit_set_trigger_mask(0x9a,0x24);
    x012_e19(0x9a,0x80);
    x012_e19(0x24,0x80);
    x012_e19(0x9a,0x80);
    x012_e19(0x24,0x80);
    x012_e19(0x9a,0x80);
    x012_e19(0x24,0x80);
    x012_e19(0x9a,0x80);
    x002_cutscene_end();
    x002_flag_set(0x94f);
  }
  return;
}

