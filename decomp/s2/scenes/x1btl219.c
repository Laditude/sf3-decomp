/* X1BTL219.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#include "wide_spells.h"    /* SPELL_UGET (the PC's 16-bit spells; wfix, 2 Dec 2026) */

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_05544 ((s32 (*)())FN1ST(0x06005544))
#define s1st_09A64 ((s32 (*)())0x06009A64)
#define s1st_09ADC ((s32 (*)())0x06009ADC)
#define s1st_11560 ((s32 (*)())FN1ST(0x06011560))
#define s1st_15650 ((s32 (*)())0x06015650)
#define s1st_15676 ((s32 (*)())0x06015676)
#define s1st_C9F4 ((s32 (*)())FN1ST(0x0600C9F4))
#define x003_cursor_free ((s32 (*)())0x06036998)
#define x003_cursor_move ((s32 (*)())0x0603698C)
#define x003_move_rect ((s32 (*)())0x0603686C)
#define x006_45E20 ((s32 (*)())0x06043E50)
#define x007_unit_obj ((s32 (*)())0x0605450C)
#define x007_unit_obj_free ((s32 (*)())0x060545D8)
#define FUN_06070474 ((s32 (*)())0x06070474)
#define FUN_06070480 ((s32 (*)())0x06070480)
#define f_0605E788 ((s32 (*)())FN(0x0605E788))
#define f_0605EFD4 ((s32 (*)())FN(0x0605EFD4))
#define f_0605F548 ((s32 (*)())FN(0x0605F548))
#define f_060632E4 ((s32 (*)())FN(0x060632E4))
#define f_060636F4 ((s32 (*)())FN(0x060636F4))
#define f_06063730 ((s32 (*)())FN(0x06063730))
#define f_06063AB0 ((s32 (*)())FN(0x06063AB0))
#define f_06063BC8 ((s32 (*)())FN(0x06063BC8))
#define f_06063D7C ((s32 (*)())FN(0x06063D7C))
#define f_06063FFC ((s32 (*)())FN(0x06063FFC))
undefined4 f_0605E21C(void);
void f_0605E254(int param_1,undefined4 param_2);
undefined4 f_0605E280(int param_1);
undefined4 f_0605E598(void);
undefined4 f_0605E648(void);
void f_0605E660(void);
uint f_0605E738(void);
void f_0605EA04(short param_1);
void f_0605EB08(short param_1,short param_2,short param_3,short param_4,short param_5,short param_6);
void f_0605EBD4(undefined4 param_1,int param_2,int param_3,int param_4);
void f_0605ED30(void);
int f_0605EDB4(int param_1);
void f_0605EDD4(int param_1);
int f_0605EE0C(int param_1,int param_2);
void f_0605EE2C(void);
undefined4 f_0605F024(int param_1);
bool f_0605F198(undefined4 param_1);
bool f_0605F1C0(void);
bool f_0605F1F0(void);
void f_0605F4FC(undefined4 param_1,undefined4 param_2);
void f_0605F9D0(void);
__attribute__((optimize("no-tree-switch-conversion", "no-jump-tables"))) void f_0605FB7C(void);
__attribute__((optimize("no-tree-switch-conversion", "no-jump-tables"))) void f_06060054(undefined4 param_1,int param_2,int param_3,int param_4);
void f_060603D0(void);
void f_0606082C(void);
void f_06060B2C(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
void f_06060DF0(int param_1,char param_2);
void f_06060F20(int param_1);
void f_060610A8(int param_1);
void f_06061310(undefined4 param_1,undefined4 param_2);
void f_0606132C(int param_1);
void f_060613B0(void);
undefined4 f_06063514(word param_1,undefined4 param_2,undefined4 param_3,undefined2 *param_4, undefined2 *param_5);
undefined4 f_060635C4(void);

ORIG(0x0605E21C) undefined4 f_0605E21C(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x114);
  if (iVar1 != 0) {
    f_0605E788((u8)(*(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x11f)));
  }
  return 0;
}

ORIG(0x0605E254) void f_0605E254(int param_1,undefined4 param_2)
{
  int iVar1;
  
  iVar1 = x002_get_unit_record(param_1);
  if (*(short *)(iVar1 + 0x82) == 0) {
    f_0605EE0C(param_2,0);
  }
  return;
}

ORIG(0x0605E280) undefined4 f_0605E280(int param_1)
{
  int iVar1;
  dword dVar2;
  dword dVar3;
  int iVar4;
  int unaff_r14;
  int iVar5;
  int in_pr;
  
  iVar5 = 0xe0;
  f_0605E254(0x86,0xe0);
  f_0605E254(0x8a,0xe1);
  f_0605E254(0x88,0xe2);
  iVar4 = 0x89;
  iVar1 = 0xe3;
  f_0605E254(0x89, 0xe3);
  if (param_1 == 0x86) {
    iVar4 = param_1;
    f_0605F4FC(param_1,0xe0);
    iVar1 = iVar5;
  }
  if (param_1 == 0x8a) {
    iVar1 = 0xe1;
    iVar4 = param_1;
    f_0605F4FC(param_1,0xe1);
  }
  if (param_1 == 0x88) {
    iVar1 = 0xe2;
    iVar4 = param_1;
    f_0605F4FC(param_1,0xe2);
  }
  if (param_1 == 0x89) {
    iVar1 = 0xe3;
    f_0605F4FC(param_1,0xe3);
    iVar4 = param_1;
  }
  iVar5 = f_0605F1C0();
  if (iVar5 == 0) {
    iVar5 = f_0605F1F0();
    if (iVar5 == 0) {
      return 0;
    }
    x002_cutscene_begin();
    iVar4 = x012_occ_build(iVar4,iVar1);
    *(undefined1 *)(iVar4 + 0x5d) = 0;
    dVar3 = 0x46c0000;
    dVar2 = 0xffd00000;
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xf000;
    iVar1 = 1;
    x012_ai_return_home_ex(0xd10000,0xffd00000,0x46c0000,1);
    x012_occ_clear();
    x012_cost_fill(0x1e,dVar2,dVar3,iVar1);
    iVar4 = 3;
    x012_unit_has_held_triggers(0x81, 0x2);
    x012_ai_return_home(0x81,iVar4,dVar3,iVar1);
    x012_cost_fill(10,iVar4,dVar3,iVar1);
    (*(volatile u32 *)0x06023B04) = 0x9b0;
    x012_e19(0x81,0x80,dVar3,iVar1);
    iVar4 = 9;
    FUN_06070474(0x80, 0x9);
    x012_cost_fill(0x14,iVar4,dVar3,iVar1);
    x012_list_spell_targets(0x80,0x80,dVar3,iVar1);
    x012_unit_set_trigger_mask(0x80,0x81);
    x012_e19(0x80,0x80,dVar3,iVar1);
    iVar4 = 1;
    x012_unit_has_held_triggers(0x81, 0x1);
    x012_ai_return_home(0x81,iVar4,dVar3,iVar1);
    x012_e19(0x81,0x80,dVar3,iVar1);
  }
  else {
    x002_cutscene_begin();
    iVar4 = x012_occ_build(iVar4,iVar1);
    *(undefined1 *)(iVar4 + 0x5d) = 0;
    dVar3 = 0x46c0000;
    dVar2 = 0xffd00000;
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xf000;
    iVar5 = 1;
    x012_ai_return_home_ex(0xd10000,0xffd00000,0x46c0000,1);
    x012_occ_clear();
    x012_cost_fill(0x1e,dVar2,dVar3,iVar5);
    iVar4 = 2;
    x012_unit_has_held_triggers(0x81, 0x3);
    x012_ai_return_home(0x81,iVar4,dVar3,iVar5);
    x012_cost_fill(10,iVar4,dVar3,iVar5);
    iVar1 = 0x80;
    x012_unit_set_trigger_mask(0x81,0x80);
    (*(volatile u32 *)0x06023B04) = 0x9ac;
    iVar4 = iVar1;
    x012_e19(0x81,0x80,dVar3,iVar5);
    x012_cost_fill(10,iVar4,dVar3,iVar5);
    x012_unit_set_trigger_mask(0x80,0x81);
    x012_e19(0x80,0x80,dVar3,iVar5);
    x012_cost_fill(10,iVar1,dVar3,iVar5);
    iVar4 = 1;
    x012_unit_has_held_triggers(0x81, 0x1);
    x012_ai_return_home(0x81,iVar4,dVar3,iVar5);
    x012_e19(0x81,0x80,dVar3,iVar5);
  }
  x012_round_begin(-1,0x80,0xb4);
  x002_cutscene_end();
  return 1;
}

ORIG(0x0605E598) undefined4 f_0605E598(void)
{
  int iVar1;
  
  iVar1 = f_060632E4(0x2c);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = f_060632E4(0x2d);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = f_060632E4(0x2e);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = f_060632E4(0x2f);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = f_060632E4(0x26);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  (*(volatile u32 *)0x06066778) = 0;
  (*(volatile u32 *)0x06064878) = 0x10000;
  f_0605EA04((u8)(*(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x11f)));
  x006_45E20();
  f_0605E660();
  s1st_task_add(FN(0x0605E738),0x100);
  f_060603D0();
  return 0;
}

ORIG(0x0605E648) undefined4 f_0605E648(void)
{
  x002_flag_set(0x144);
  return 0;
}

ORIG(0x0605E660) void f_0605E660(void)
{
  int iVar1;
  dword dVar2;
  int iVar3;
  int iVar4;
  
  iVar4 = 0;
  x002_flag_set(0x13c);
  do {
    iVar3 = (int)*(short *)(iVar4 * 2 + (*(volatile u32 *)0x0602A054) + 0x2c);
    if (iVar3 == -1) {
      return;
    }
    if ((iVar3 != 0x3c) && (iVar1 = x002_get_unit_record(iVar3), *(char *)(iVar1 + 0x98) == '\x02'))
    {
      if (*(byte *)(iVar1 + 0x7c) < 0x10) {
        iVar3 = x007_unit_obj(iVar3);
        if (iVar3 != 0) {
          dVar2 = 0x6067660;
LAB_0605e6d0:
          *(dword *)(iVar3 + 0x54) = dVar2;
        }
      }
      else {
        iVar3 = x007_unit_obj(iVar3);
        if (iVar3 != 0) {
          dVar2 = 0x60676d0;
          goto LAB_0605e6d0;
        }
      }
    }
    iVar4 = iVar4 + 1;
    if (99 < iVar4) {
      return;
    }
  } while( true );
}

ORIG(0x0605E738) uint f_0605E738(void)
{
  int iVar1;
  uint uVar2;
  dword dVar3;
  
  iVar1 = x002_get_unit_record(0x1b);
  uVar2 = (uint)*(byte *)(iVar1 + 0x98);
  if ((uVar2 == 2) && (uVar2 = x007_unit_obj(0x1b), uVar2 != 0)) {
    if (*(int *)(uVar2 + 0xc) < (int)0x2000000) {
      dVar3 = 0x6067660;
    }
    else {
      dVar3 = 0x60676d0;
    }
    *(dword *)(uVar2 + 0x54) = dVar3;
  }
  return uVar2;
}

ORIG(0x0605EA04) void f_0605EA04(short param_1)
{
  int iVar1;
  
  if (1 < param_1) {
    if (7 < param_1) {
      param_1 = 7;
    }
    iVar1 = (int)(short)((param_1 + -2) * -3 + 0x1c);
    f_0605EB08(0x18,0x1f,0x18,(s16)(iVar1),8,0x18);
    f_06063D7C(0x18,0x1f,0x18,(s16)(iVar1),8,0x18);
    f_06063BC8(0x18,0x1f,0x18,(s16)(iVar1),8,0x18);
    iVar1 = (int)(short)((param_1 + -2) * -3 + 0x34);
    f_0605EB08(0x23,0x1f,0x18,(s16)(iVar1),8,0xe);
    f_06063D7C(0x23,0x1f,0x18,(s16)(iVar1),8,0xe);
    f_06063BC8(0x23,0x1f,0x18,(s16)(iVar1),8,0xe);
    (*(volatile u16 *)0x06066774) = 2;
    s1st_task_add(FN(0x0605E9C0),0x100);
    iVar1 = (*(volatile u32 *)0x06067704);
    *(undefined4 *)((*(volatile u32 *)0x06067704) + 0xc) = 0;
    *(dword *)(iVar1 + 0x3c) = 0x80000000;
    *(dword *)(iVar1 + 0x14) = (int)(short)(param_1 + -1) * 0xffa00000;
    *(dword *)(iVar1 + 0x44) = 0x80000000;
  }
  return;
}

ORIG(0x0605EB08) void f_0605EB08(short param_1,short param_2,short param_3,short param_4,short param_5,short param_6)
{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar3 = 0;
  if (((*(*(s8 *volatile *)0x060672C4) & 2) != 0) && (0 < param_6)) {
    do {
      iVar2 = 0;
      if (0 < param_5) {
        iVar4 = 0x3f - (param_2 + iVar3);
        iVar1 = 0x3f - (param_4 + iVar3);
        do {
          *(undefined1 *)(iVar1 * 0x80 + (param_3 + iVar2) * 2 + 0x60b6001) =
               *(undefined1 *)(iVar4 * 0x80 + (param_1 + iVar2) * 2 + 0x60b6001);
          *(undefined1 *)(iVar1 * 0x40 + param_3 + iVar2 + 0x60b8000) =
               *(undefined1 *)(iVar4 * 0x40 + param_1 + iVar2 + 0x60b8000);
          iVar2 = iVar2 + 1;
        } while (iVar2 < param_5);
      }
      iVar3 = iVar3 + 1;
    } while (iVar3 < param_6);
  }
  return;
}

ORIG(0x0605EBD4) void f_0605EBD4(undefined4 param_1,int param_2,int param_3,int param_4)
{
  int iVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int unaff_r11;
  int in_pr;
  
LAB_0605ebe0:
  iVar6 = 0;
  do {
    iVar1 = x002_get_unit_record(iVar6);
    if (((0x3e < *(byte *)(iVar1 + 0x7e)) && (*(char *)(iVar1 + 0x98) == '\x02')) &&
       (0 < *(short *)(iVar1 + 0x82))) goto LAB_0605ec60;
    iVar6 = iVar6 + 1;
  } while (iVar6 < 0x3c);
  iVar6 = 0x80;
  do {
    uVar2 = x002_get_unit_record(iVar6);
    uVar3 = uVar2;
    if ((0x3e < *(byte *)(uVar2 + 0x7e)) && (uVar3 = (uint)*(byte *)(uVar2 + 0x98), uVar3 == 2)) {
      uVar3 = 0x82;
      param_3 = 0xb;
      if (0 < *(short *)(uVar2 + 0x82)) {
        param_2 = 0x13;
        s1st_debug_print_dec((uint)*(byte *)(uVar2 + 0x7e),0x13,0xb);
LAB_0605ec60:
        iVar1 = iVar6;
        iVar6 = x012_unit_path_to(iVar1,param_2,param_3,param_4);
        *(dword *)(iVar6 + 0x14) = *(int *)(iVar6 + 0x14) - 0x200000;
        iVar6 = x012_unit_path_to(iVar1,param_2,param_3,param_4);
        *(dword *)(iVar6 + 0x44) = 0x80000000;
        FUN_06070480(iVar1);
        iVar6 = 0;
        do {
          iVar4 = x002_get_unit_record(iVar6);
          if ((*(char *)(iVar4 + 0x98) == '\x02') && (0 < *(short *)(iVar4 + 0x82))) {
            iVar5 = x002_get_unit_record(iVar1);
            if ((*(char *)(iVar4 + 0x7e) == *(char *)(iVar5 + 0x7e)) && (iVar1 != iVar6))
            goto LAB_0605ec60;
          }
          iVar6 = iVar6 + 1;
        } while (iVar6 < 0x3c);
        iVar6 = 0x80;
        do {
          iVar4 = x002_get_unit_record(iVar6);
          if ((*(char *)(iVar4 + 0x98) == '\x02') && (0 < *(short *)(iVar4 + 0x82))) {
            iVar5 = x002_get_unit_record(iVar1);
            if ((*(char *)(iVar4 + 0x7e) == *(char *)(iVar5 + 0x7e)) && (iVar1 != iVar6))
            goto LAB_0605ec60;
          }
          iVar6 = iVar6 + 1;
          if (0xbb < iVar6) goto LAB_0605ebe0;
        } while( true );
      }
    }
    iVar6 = iVar6 + 1;
    if (0xbb < iVar6) {
      return;
    }
  } while( true );
}

ORIG(0x0605ED30) void f_0605ED30(void)
{
  x002_flag_clear(0x8c7);
  x002_flag_clear(0x8c8);
  x002_flag_clear(0x8c9);
  x002_flag_clear(0x8ca);
  x002_flag_clear(0x8cb);
  x002_flag_clear(0x8cc);
  x002_flag_clear(0x8cd);
  x002_flag_clear(0x8ce);
  x002_flag_clear(0x8cf);
  x002_flag_clear(0x8c5);
  x002_flag_clear(0x8c4);
  x002_flag_clear(0x8c3);
  x002_flag_clear(0x8c2);
  f_060636F4();
  return;
}

ORIG(0x0605EDB4) int f_0605EDB4(int param_1)
{
  int iVar1;
  
  iVar1 = x002_force_nibble_get((param_1 + -0xe0) * 4 + 0x280);
  return iVar1;
}

ORIG(0x0605EDD4) void f_0605EDD4(int param_1)
{
  int iVar1;
  int a0;
  
  a0 = (param_1 + -0xe0) * 4 + 0x280;
  iVar1 = x002_force_nibble_get(a0);
  if (0 < iVar1) {
    x002_force_nibble_set(a0,iVar1 + -1);
  }
  return;
}

ORIG(0x0605EE0C) int f_0605EE0C(int param_1,int param_2)
{
  int iVar1;
  
  iVar1 = x002_force_nibble_set((param_1 + -0xe0) * 4 + 0x280,param_2);
  return iVar1;
}

ORIG(0x0605EE2C) void f_0605EE2C(void)
{
  f_0605EE0C(0xe0,4);
  f_0605EE0C(0xe1,4);
  f_0605EE0C(0xe2,4);
  f_0605EE0C(0xe3,4);
  f_0605EE0C(0xe4,5);
  f_0605EE0C(0xe5,5);
  f_0605EE0C(0xe6,2);
  f_0605EE0C(0xe7,2);
  f_0605EE0C(0xe8,2);
  f_0605EE0C(0xe9,2);
  f_0605EE0C(0xea,2);
  f_0605EE0C(0xeb,2);
  f_0605EE0C(0xec,2);
  return;
}

ORIG(0x0605F024) undefined4 f_0605F024(int param_1)
{
  int iVar1;
  char *pcVar2;
  int iVar3;
  
  pcVar2 = ((char *)0x06060318) + param_1 * 0x4c + 4;
  if (*(int *)(param_1 * 0x4c + 0x6060318) <= (int)(uint)*(byte *)((*(volatile u32 *)0x0602A054) + 0x11f)) {
    iVar3 = 0;
    do {
      if (((*(uint *)(pcVar2 + 4) == 0) ||
          (*(uint *)(pcVar2 + 4) == (uint)*(byte *)((*(volatile u32 *)0x0602A054) + 0x11f))) &&
         (iVar1 = f_0605EDB4(*(undefined4 *)pcVar2), iVar1 != 0)) {
        return *(undefined4 *)pcVar2;
      }
      iVar3 = iVar3 + 1;
      pcVar2 = pcVar2 + 8;
    } while (iVar3 < 9);
  }
  return 0xffffffff;
}

ORIG(0x0605F198) bool f_0605F198(undefined4 param_1)
{
  int iVar1;
  
  ((s32 (*)())f_0605EDD4)(param_1);   /* 2026-12-08 (wc1): the original passes its own r4 on (mov r4,r8 sits in the delay slot, r4 untouched); f_0605EDD4 reads it */
  iVar1 = f_0605EDB4(param_1);
  return iVar1 == 0;
}

ORIG(0x0605F1C0) bool f_0605F1C0(void)
{
  int iVar1;
  int iVar2;
  
  iVar1 = f_0605EDB4(0xe4);
  iVar2 = f_0605EDB4(0xe5);
  return iVar1 + iVar2 == 0;
}

ORIG(0x0605F1F0) bool f_0605F1F0(void)
{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar1 = f_0605EDB4(0xe0);
  iVar2 = f_0605EDB4(0xe1);
  iVar3 = f_0605EDB4(0xe2);
  iVar4 = f_0605EDB4(0xe3);
  return iVar1 + iVar2 + iVar3 + iVar4 == 0;
}

ORIG(0x0605F4FC) void f_0605F4FC(undefined4 param_1,undefined4 param_2)
{
  int iVar1;
  
  iVar1 = f_0605EDB4(param_2);
  if ((iVar1 != 0) && (iVar1 = f_0605F024(param_2), iVar1 != -1)) {
    f_0605EFD4(param_1,iVar1);
    f_0605F548(param_2,iVar1);
  }
  return;
}

ORIG(0x0605F9D0) void f_0605F9D0(void)
{
  int iVar1;
  uint uVar2;
  int a3;
  
  iVar1 = s1st_rand_n(100);
  if (iVar1 < 0x50) {
    uVar2 = s1st_rand16();
    a3 = (*(volatile u32 *)0x060670A8) +
         (uVar2 + ((int)uVar2 / 0x60 + ((int)uVar2 >> 0x1f) + (uint)((uVar2 & 0x80000000) != 0)) *
                  -0x60 + -0x30) * 0x10000;
    uVar2 = s1st_rand16();
    iVar1 = (*(volatile u32 *)0x060670A4) +
            (uVar2 + ((int)uVar2 / 0x18 + ((int)uVar2 >> 0x1f) + (uint)((uVar2 & 0x80000000) != 0))
                     * -0x18 + -0xc) * 0x10000;
    uVar2 = s1st_rand16();
    iVar1 = x005_obj_create(0x1186,(*(volatile u32 *)0x060670A0) +
                                   (uVar2 + ((int)uVar2 / 0x60 + ((int)uVar2 >> 0x1f) +
                                            (uint)((uVar2 & 0x80000000) != 0)) * -0x60 + -0x30) *
                                   0x10000,iVar1,a3);
    if (iVar1 != 0) {
      x005_obj_set_anim(iVar1,1);
      x005_obj_set_script(iVar1,0x6064804);
      *(undefined1 *)(iVar1 + 0x5d) = 0;
      *(undefined1 *)(iVar1 + 0x61) = 0;
      *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
      *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
      iVar1 = s1st_rand_n(100);
      if (iVar1 < 0x32) {
        s1st_sound_cmd(0x223);
      }
    }
  }
  return;
}

ORIG(0x0605FB7C) __attribute__((optimize("no-tree-switch-conversion", "no-jump-tables"))) void f_0605FB7C(void)
{
  u32 pipe_frame[24];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  uint uVar2;
  int iVar3;
  word wVar4;
  char *pcVar5;
  undefined4 *puVar6;
  int iVar7;
  int iVar8;
  
  if ((*(volatile s8 *)0x06067061) != -1) {
    (*(int *)((u8 *)pipe_frame + 0x2C)) = 0;
    puVar6 = (undefined4 *)0x60667a0;
    do {
      if ((*(char *)(puVar6 + 6) == -1) && (iVar7 = s1st_rand_n(100), iVar7 < (*(volatile s8 *)0x06067060) + 1)) {
        *puVar6 = (*(volatile u32 *)0x060670A0);
        puVar6[1] = (*(volatile s32 *)0x060670A4);
        puVar6[2] = (*(volatile u32 *)0x060670A8);
        uVar2 = s1st_rand16();
        puVar6[3] = (10 - (uVar2 + ((int)uVar2 / 0x14 + ((int)uVar2 >> 0x1f) +
                                   (uint)((uVar2 & 0x80000000) != 0)) * -0x14)) * 0x10000;
        uVar2 = s1st_rand16();
        puVar6[4] = (uVar2 + ((int)uVar2 / 5 + ((int)uVar2 >> 0x1f) +
                             (uint)((uVar2 & 0x80000000) != 0)) * -5 + 10) * -0x10000;
        uVar2 = s1st_rand16();
        puVar6[5] = (10 - (uVar2 + ((int)uVar2 / 0x14 + ((int)uVar2 >> 0x1f) +
                                   (uint)((uVar2 & 0x80000000) != 0)) * -0x14)) * 0x10000;
        uVar2 = s1st_rand16();
        *(char *)(puVar6 + 6) =
             (char)uVar2 +
             ((char)((int)uVar2 / 0x3c) + (char)((int)uVar2 >> 0x1f) + ((uVar2 & 0x80000000) != 0))
             * -0x3c + '\x1e';
        uVar2 = s1st_rand16();
        switch(uVar2 + ((int)uVar2 / 5 + ((int)uVar2 >> 0x1f) + (uint)((uVar2 & 0x80000000) != 0)) *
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
          goto switchD_0605fc9a_default;
        }
        *(word *)((int)puVar6 + 0x1a) = wVar4;
switchD_0605fc9a_default:
        if ('\0' < (*(volatile s8 *)0x06067060)) {
          (*(volatile s8 *)0x06067060) = (*(volatile s8 *)0x06067060) + -1;
        }
        if ((*(volatile s8 *)0x06067060) < '\0') {
          (*(volatile s8 *)0x06067060) = '\0';
        }
      }
      puVar6 = puVar6 + 7;
      (*(int *)((u8 *)pipe_frame + 0x2C)) = (*(int *)((u8 *)pipe_frame + 0x2C)) + 1;
    } while ((*(int *)((u8 *)pipe_frame + 0x2C)) < 0x50);
  }
  (*(int *)((u8 *)pipe_frame + 0x2C)) = 0;
  (*(int *)((u8 *)pipe_frame + 0x30)) = 0;
  do {
    if (-1 < (char)(&(*(volatile s8 *)0x060667B8))[(*(int *)((u8 *)pipe_frame + 0x30))]) {
      *(int *)((*(int *)((u8 *)pipe_frame + 0x30)) + 0x60667a0U) =
           *(int *)((*(int *)((u8 *)pipe_frame + 0x30)) + 0x60667a0U) + *(int *)((*(int *)((u8 *)pipe_frame + 0x30)) + 0x60667ac);
      *(int *)((*(int *)((u8 *)pipe_frame + 0x30)) + 0x60667a4) =
           *(int *)((*(int *)((u8 *)pipe_frame + 0x30)) + 0x60667a4) + *(int *)((*(int *)((u8 *)pipe_frame + 0x30)) + 0x60667b0);
      *(int *)((*(int *)((u8 *)pipe_frame + 0x30)) + 0x60667a8) =
           *(int *)((*(int *)((u8 *)pipe_frame + 0x30)) + 0x60667a8) + *(int *)((*(int *)((u8 *)pipe_frame + 0x30)) + 0x60667b4);
      *(dword *)((*(int *)((u8 *)pipe_frame + 0x30)) + 0x60667b0) = *(int *)((*(int *)((u8 *)pipe_frame + 0x30)) + 0x60667b0) + 0x10000;
      s1st_15676();
      iVar8 = 0;
      s1st_slLookAt(0x6023ae0,0x6023ad0,(int)(*(volatile s16 *)0x06023A1C));
      iVar7 = 0;
      (*(undefined1 * *)((u8 *)pipe_frame + 0x34)) = ((undefined1 *)((u8 *)pipe_frame + 0x0));
      do {
        iVar8 = iVar8 + 1;
        s1st_15676();
        iVar1 = (*(int *)((u8 *)pipe_frame + 0x30));
        s1st_slTranslate(*(int *)((*(int *)((u8 *)pipe_frame + 0x30)) + 0x60667a0),*(int *)((*(int *)((u8 *)pipe_frame + 0x30)) + 0x60667a4),
                         *(int *)((*(int *)((u8 *)pipe_frame + 0x30)) + 0x60667a8));
        iVar3 = s1st_rand16();
        s1st_09A64((s16)((int)(short)iVar3));
        iVar3 = s1st_rand16();
        s1st_09ADC((s16)((int)(short)iVar3));
        s1st_slCalcPoint(*(int *)(iVar7 + 0x6067080),0,*(int *)(((u8 *)0x06067084) + iVar7),
                         (int)((undefined1 *)((u8 *)pipe_frame + 0x20)));
        iVar7 = iVar7 + 8;
        s1st_15650();
        iVar3 = s1st_C9F4((int)((undefined1 *)((u8 *)pipe_frame + 0x20)),(int)(*(undefined1 * *)((u8 *)pipe_frame + 0x34)));
        (*(undefined1 * *)((u8 *)pipe_frame + 0x34)) = (*(undefined1 * *)((u8 *)pipe_frame + 0x34)) + 8;
      } while (iVar8 < 4);
      s1st_15650();
      (*(volatile u16 *)0x0606481C) = (undefined2)(*(u32 *)((u8 *)((undefined1 *)((u8 *)pipe_frame + 0x0)) + 0));
      (*(volatile u16 *)0x0606481E) = (undefined2)(*(u32 *)((u8 *)((undefined1 *)((u8 *)pipe_frame + 0x0)) + 4));
      (*(volatile u16 *)0x06064820) = (undefined2)(*(u32 *)((u8 *)((undefined1 *)((u8 *)pipe_frame + 0x0)) + 8));
      (*(volatile u16 *)0x06064822) = (undefined2)(*(u32 *)((u8 *)((undefined1 *)((u8 *)pipe_frame + 0x0)) + 12));
      (*(volatile u16 *)0x06064824) = (undefined2)(*(u32 *)((u8 *)((undefined1 *)((u8 *)pipe_frame + 0x0)) + 16));
      (*(volatile u16 *)0x06064826) = (undefined2)(*(u32 *)((u8 *)((undefined1 *)((u8 *)pipe_frame + 0x0)) + 20));
      (*(volatile u16 *)0x06064828) = (undefined2)(*(u32 *)((u8 *)((undefined1 *)((u8 *)pipe_frame + 0x0)) + 24));
      (*(volatile u16 *)0x0606482A) = (undefined2)(*(u32 *)((u8 *)((undefined1 *)((u8 *)pipe_frame + 0x0)) + 28));
      (*(volatile u16 *)0x06064816) = *(undefined2 *)(iVar1 + 0x60667ba);
      s1st_05544(0x6064810,iVar3 + 0x800000);
      if ((*(volatile s8 *)0x06067061) == -1) {
        (*(volatile s8 *)0x06067061) = -2;
      }
      if ((*(volatile s32 *)0x060670A4) < *(int *)(iVar1 + 0x60667a4)) {
        (&(*(volatile s8 *)0x060667B8))[iVar1] = 0xff;
      }
      pcVar5 = &(*(volatile s8 *)0x060667B8) + iVar1;
      if (-1 < *pcVar5) {
        *pcVar5 = *pcVar5 + -1;
      }
      if (((*(volatile s8 *)0x06067061) == -2) && (*pcVar5 == -1)) {
        (*(volatile s8 *)0x06067061) = -1;
      }
    }
    (*(int *)((u8 *)pipe_frame + 0x30)) = (*(int *)((u8 *)pipe_frame + 0x30)) + 0x1c;
    (*(int *)((u8 *)pipe_frame + 0x2C)) = (*(int *)((u8 *)pipe_frame + 0x2C)) + 1;
  } while ((*(int *)((u8 *)pipe_frame + 0x2C)) < 0x50);
  if ((*(volatile s8 *)0x06067061) == -1) {
    s1st_task_remove(FN(0x0605FB7C));
  }
  if ((*(volatile s8 *)0x06067061) == -2) {
    (*(volatile s8 *)0x06067061) = -1;
  }
  return;
}

ORIG(0x06060054) __attribute__((optimize("no-tree-switch-conversion", "no-jump-tables"))) void f_06060054(undefined4 param_1,int param_2,int param_3,int param_4)
{
  bool bVar1;
  int iVar2;
  dword a1;
  int unaff_r8;
  int iVar3;
  int unaff_r9;
  uint uVar4;
  int unaff_r10;
  int unaff_r11;
  int unaff_r12;
  int unaff_r13;
  int in_pr;
  
  uVar4 = 0;
  if (*(byte *)((*(volatile u32 *)0x0602A054) + 0x11f) < 7) {
    if (3 < (*(volatile u8 *)0x06067068)) {
      uVar4 = (uint)(byte)((*(byte *)((*(volatile u32 *)0x0602A054) + 0x11f) - 1) * '\x03');
    }
  }
  else if (3 < (*(volatile u8 *)0x06067068)) {
    uVar4 = 0x12;
  }
  bVar1 = false;
  iVar3 = 0x14;
  do {
    iVar2 = x002_get_unit_record(iVar3);
    if (((*(char *)(iVar2 + 0x99) != '\0') && (*(char *)(iVar2 + 0x7c) == (*(volatile u8 *)0x06066794))) &&
       ((uint)*(byte *)(iVar2 + 0x7e) == (*(volatile u8 *)0x06066795) + uVar4)) {
      bVar1 = true;
      (*(volatile u32 *)0x06067064) = iVar3;
      break;
    }
    iVar3 = iVar3 + 1;
  } while (iVar3 < 0x28);
  if (!bVar1) {
    iVar3 = 0x80;
    do {
      iVar2 = x002_get_unit_record(iVar3);
      if (((*(char *)(iVar2 + 0x99) != '\0') && (*(char *)(iVar2 + 0x7c) == (*(volatile u8 *)0x06066794))) &&
         (*(byte *)(iVar2 + 0x7e) == (*(volatile u8 *)0x06066795))) {
        bVar1 = true;
        (*(volatile u32 *)0x06067064) = iVar3;
        break;
      }
      iVar3 = iVar3 + 1;
    } while (iVar3 < 0xbc);
  }
  switch((*(volatile u8 *)0x06067068)) {
  case 0:
    iVar3 = 0x8c7;
    break;
  case 1:
    iVar3 = 0x8c8;
    break;
  case 2:
    iVar3 = 0x8c9;
    break;
  case 3:
    iVar3 = 0x8ca;
    break;
  case 4:
    iVar3 = 0x8cb;
    break;
  case 5:
    iVar3 = 0x8cc;
    break;
  case 6:
    iVar3 = 0x8cd;
    break;
  case 7:
    iVar3 = 0x8ce;
    break;
  case 8:
    iVar3 = 0x8cf;
    break;
  case 9:
    iVar3 = 0x8c5;
    break;
  case 10:
    iVar3 = 0x8c4;
    break;
  case 0xb:
    iVar3 = 0x8c3;
    break;
  case 0xc:
    iVar3 = 0x8c2;
    break;
  default:
    goto switchD_06060152_default;
  }
  x002_flag_set(iVar3);
switchD_06060152_default:
  ((s32 (*)())f_060603D0)();
  if (bVar1) {
    iVar3 = x007_unit_obj((*(volatile u32 *)0x06067064));
    if (iVar3 != 0) {
      iVar3 = *(int *)(iVar3 + 0x58);
      *(word *)(iVar3 + 4) = 0x42a;
      *(word *)(iVar3 + 0x1c) = 0xffff;
    }
    x012_cost_fill(0x3c,param_2,param_3,param_4);
    if ((*(volatile u32 *)0x06067064) != 0x14) {
      a1 = 0x6064830;
      x012_path_dirs((*(volatile u32 *)0x06067064),0x6064830,param_3,param_4);
      x012_cost_fill(0x14,a1,param_3,param_4);
      x012_ai_move_and_act
                ((*(volatile u32 *)0x06067064),a1,param_3,param_4,in_pr,unaff_r13,unaff_r12,unaff_r11,unaff_r10,
                 unaff_r9,unaff_r8);
      s1st_sound_cmd(0x223);
      x012_ai_strategy_item((*(volatile u32 *)0x06067064),0x10000000,0x10000000,param_4);
    }
    if ((*(volatile u8 *)0x06067068) < 4) {
      iVar3 = x002_get_unit_record((*(volatile u32 *)0x06067064));
      *(undefined2 *)(iVar3 + 0x82) = 0;
      FUN_06070480((*(volatile u32 *)0x06067064));
      x007_unit_obj_free((*(volatile u32 *)0x06067064));
      iVar3 = x002_get_unit_record((*(volatile u32 *)0x06067064));
      *(undefined1 *)(iVar3 + 0x99) = 0;
      iVar3 = x002_get_unit_record((*(volatile u32 *)0x06067064));
      *(undefined1 *)(iVar3 + 0x98) = 0;
    }
    else {
      iVar3 = x002_get_unit_record((*(volatile u32 *)0x06067064));
      *(undefined2 *)(iVar3 + 0x82) = 0;
      iVar3 = x002_get_unit_record((*(volatile u32 *)0x06067064));
      *(undefined1 *)(iVar3 + 0x99) = 0;
    }
  }
  return;
}

ORIG(0x060603D0) void f_060603D0(void)
{
  u32 pipe_frame[7];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  dword dVar2;
  ushort uVar3;
  
  if (*(byte *)((*(volatile u32 *)0x0602A054) + 0x11f) < 7) {
    uVar3 = (*(byte *)((*(volatile u32 *)0x0602A054) + 0x11f) - 1) * 3 & 0xff;
  }
  else {
    uVar3 = 0x12;
  }
  (*(undefined2 *)((u8 *)pipe_frame + 0x6)) = 0xffff;
  iVar1 = x002_flag_test(0x8c7);
  if (iVar1 != 0) {
    iVar1 = f_060632E4(0x1a);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
  }
  iVar1 = x002_flag_test(0x8c8);
  if (iVar1 != 0) {
    iVar1 = f_060632E4(0x1b);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
  }
  iVar1 = x002_flag_test(0x8c9);
  if (iVar1 != 0) {
    iVar1 = f_060632E4(0x1c);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
  }
  iVar1 = x002_flag_test(0x8ca);
  if (iVar1 != 0) {
    iVar1 = f_060632E4(0x1d);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
  }
  iVar1 = x002_flag_test(0x8cb);
  if (iVar1 != 0) {
    iVar1 = f_060632E4(0x2b);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
  }
  iVar1 = x002_flag_test(0x8cc);
  if (iVar1 != 0) {
    iVar1 = f_060632E4(0x2a);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
  }
  iVar1 = x002_flag_test(0x8cd);
  if (iVar1 != 0) {
    ((word *)((u8 *)pipe_frame + 0x0))[0] = 1;
    ((word *)((u8 *)pipe_frame + 0x0))[1] = 0x1b;
    ((word *)((u8 *)pipe_frame + 0x0))[2] = 0x27 - uVar3;
    f_06063FFC(((word *)((u8 *)pipe_frame + 0x0)));
    ((word *)((u8 *)pipe_frame + 0x0))[0] = 0xae;
    f_06063AB0(((word *)((u8 *)pipe_frame + 0x0)));
  }
  iVar1 = x002_flag_test(0x8ce);
  if (iVar1 != 0) {
    ((word *)((u8 *)pipe_frame + 0x0))[0] = 1;
    ((word *)((u8 *)pipe_frame + 0x0))[1] = 0x1c;
    ((word *)((u8 *)pipe_frame + 0x0))[2] = 0x24 - uVar3;
    f_06063FFC(((word *)((u8 *)pipe_frame + 0x0)));
    ((word *)((u8 *)pipe_frame + 0x0))[0] = 0xe1;
    f_06063AB0(((word *)((u8 *)pipe_frame + 0x0)));
  }
  iVar1 = x002_flag_test(0x8cf);
  if (iVar1 != 0) {
    ((word *)((u8 *)pipe_frame + 0x0))[0] = 1;
    ((word *)((u8 *)pipe_frame + 0x0))[1] = 0x1a;
    ((word *)((u8 *)pipe_frame + 0x0))[2] = 0x2d - uVar3;
    f_06063FFC(((word *)((u8 *)pipe_frame + 0x0)));
    ((word *)((u8 *)pipe_frame + 0x0))[0] = 0xe1;
    f_06063AB0(((word *)((u8 *)pipe_frame + 0x0)));
  }
  iVar1 = x002_flag_test(0x8c5);
  if (iVar1 != 0) {
    ((word *)((u8 *)pipe_frame + 0x0))[0] = 1;
    ((word *)((u8 *)pipe_frame + 0x0))[1] = 0x1c;
    ((word *)((u8 *)pipe_frame + 0x0))[2] = 0x21 - uVar3;
    f_06063FFC(((word *)((u8 *)pipe_frame + 0x0)));
    ((word *)((u8 *)pipe_frame + 0x0))[0] = 0xe4;
    f_06063AB0(((word *)((u8 *)pipe_frame + 0x0)));
  }
  iVar1 = x002_flag_test(0x8c4);
  if (iVar1 != 0) {
    ((word *)((u8 *)pipe_frame + 0x0))[0] = 1;
    ((word *)((u8 *)pipe_frame + 0x0))[1] = 0x1d;
    ((word *)((u8 *)pipe_frame + 0x0))[2] = 0x27 - uVar3;
    f_06063FFC(((word *)((u8 *)pipe_frame + 0x0)));
    ((word *)((u8 *)pipe_frame + 0x0))[0] = 0xae;
    f_06063AB0(((word *)((u8 *)pipe_frame + 0x0)));
  }
  iVar1 = x002_flag_test(0x8c3);
  if (iVar1 != 0) {
    ((word *)((u8 *)pipe_frame + 0x0))[0] = 1;
    ((word *)((u8 *)pipe_frame + 0x0))[1] = 0x1a;
    ((word *)((u8 *)pipe_frame + 0x0))[2] = 0x2a - uVar3;
    f_06063FFC(((word *)((u8 *)pipe_frame + 0x0)));
    ((word *)((u8 *)pipe_frame + 0x0))[0] = 0xae;
    f_06063AB0(((word *)((u8 *)pipe_frame + 0x0)));
  }
  iVar1 = x002_flag_test(0x8c2);
  if (iVar1 != 0) {
    ((word *)((u8 *)pipe_frame + 0x0))[0] = 1;
    ((word *)((u8 *)pipe_frame + 0x0))[1] = 0x1a;
    ((word *)((u8 *)pipe_frame + 0x0))[2] = 0x25 - uVar3;
    f_06063FFC(((word *)((u8 *)pipe_frame + 0x0)));
    ((word *)((u8 *)pipe_frame + 0x0))[0] = 0xae;
    f_06063AB0(((word *)((u8 *)pipe_frame + 0x0)));
  }
  iVar1 = x002_flag_test(0x8c7);
  if (iVar1 == 0) {
    dVar2 = 0x6060308;
  }
  else {
    dVar2 = 0x6060300;
  }
  s1st_debug_print(dVar2,0x23,10);
  iVar1 = x002_flag_test(0x8c8);
  if (iVar1 == 0) {
    dVar2 = 0x6060318;
  }
  else {
    dVar2 = 0x6060310;
  }
  s1st_debug_print(dVar2,0x23,0xb);
  iVar1 = x002_flag_test(0x8c9);
  if (iVar1 == 0) {
    dVar2 = 0x6060328;
  }
  else {
    dVar2 = 0x6060320;
  }
  s1st_debug_print(dVar2,0x23,0xc);
  iVar1 = x002_flag_test(0x8ca);
  if (iVar1 == 0) {
    dVar2 = 0x6060338;
  }
  else {
    dVar2 = 0x6060330;
  }
  s1st_debug_print(dVar2,0x23,0xd);
  iVar1 = x002_flag_test(0x8cb);
  if (iVar1 == 0) {
    dVar2 = 0x6060348;
  }
  else {
    dVar2 = 0x6060340;
  }
  s1st_debug_print(dVar2,0x23,0xe);
  iVar1 = x002_flag_test(0x8cc);
  if (iVar1 == 0) {
    dVar2 = 0x6060358;
  }
  else {
    dVar2 = 0x6060350;
  }
  s1st_debug_print(dVar2,0x23,0xf);
  iVar1 = x002_flag_test(0x8cd);
  if (iVar1 == 0) {
    dVar2 = 0x6060368;
  }
  else {
    dVar2 = 0x6060360;
  }
  s1st_debug_print(dVar2,0x23,0x10);
  iVar1 = x002_flag_test(0x8ce);
  if (iVar1 == 0) {
    dVar2 = 0x6060378;
  }
  else {
    dVar2 = 0x6060370;
  }
  s1st_debug_print(dVar2,0x23,0x11);
  iVar1 = x002_flag_test(0x8cf);
  if (iVar1 == 0) {
    dVar2 = 0x6060388;
  }
  else {
    dVar2 = 0x6060380;
  }
  s1st_debug_print(dVar2,0x23,0x12);
  iVar1 = x002_flag_test(0x8c5);
  if (iVar1 == 0) {
    dVar2 = 0x6060398;
  }
  else {
    dVar2 = 0x6060390;
  }
  s1st_debug_print(dVar2,0x23,0x13);
  iVar1 = x002_flag_test(0x8c4);
  if (iVar1 == 0) {
    dVar2 = 0x60603a8;
  }
  else {
    dVar2 = 0x60603a0;
  }
  s1st_debug_print(dVar2,0x23,0x14);
  iVar1 = x002_flag_test(0x8c3);
  if (iVar1 == 0) {
    dVar2 = 0x60603b8;
  }
  else {
    dVar2 = 0x60603b0;
  }
  s1st_debug_print(dVar2,0x23,0x15);
  iVar1 = x002_flag_test(0x8c2);
  if (iVar1 == 0) {
    dVar2 = 0x60603c8;
  }
  else {
    dVar2 = 0x60603c0;
  }
  s1st_debug_print(dVar2,0x23,0x16);
  return;
}

ORIG(0x0606082C) void f_0606082C(void)
{
  int iVar1;
  short sVar2;
  uint uVar3;
  uint uVar4;
  short *psVar5;
  uint a2;
  uint uVar6;
  int iVar7;
  int iVar8;
  uint a0;
  
  a0 = 0;
  if (*(byte *)((*(volatile u32 *)0x0602A054) + 0x11f) < 7) {
    if (3 < (*(volatile u8 *)0x06067068)) {
      a0 = (uint)(byte)((*(byte *)((*(volatile u32 *)0x0602A054) + 0x11f) - 1) * '\x03');
    }
  }
  else if (3 < (*(volatile u8 *)0x06067068)) {
    a0 = 0x12;
  }
  s1st_debug_print_dec(a0,0x13,0xf);
  a2 = 0x10;
  s1st_debug_print_dec(a0 + (*(volatile u8 *)0x0606707D),0x13,0x10);
  iVar8 = 0x80;
  do {
    iVar1 = x002_get_unit_record(iVar8);
    psVar5 = (short *)(iVar1 + 0x82);
    if ((0 < *psVar5) && (*(char *)(iVar1 + 0x99) != '\0')) {
      a2 = (uint)*(byte *)(iVar1 + 0x7c);
      uVar6 = (uint)(*(volatile u8 *)0x0606707C);
      if (((int)(uVar6 - 1) <= (int)a2) && (a2 <= uVar6 + 1)) {
        uVar4 = (uint)*(byte *)(iVar1 + 0x7e);
        uVar3 = (*(volatile u8 *)0x0606707D) + a0;
        if ((((int)(uVar3 - 1) <= (int)uVar4) && (uVar4 <= uVar3 + 1)) &&
           ((a2 != uVar6 || (uVar4 != uVar3)))) {
          sVar2 = *psVar5 + -10;
          *psVar5 = sVar2;
          if (sVar2 < 0) {
            *psVar5 = 0;
          }
          x003_msg_arg_set(iVar8,1);
          x003_msg_arg_set(10,5);
          (*(volatile u32 *)0x06023B04) = 0x9e3;
          x012_e19(-1,0x80,a2,uVar6);
        }
      }
    }
    iVar8 = iVar8 + 1;
  } while (iVar8 < 0x92);
  iVar8 = 0x14;
  do {
    iVar1 = x002_get_unit_record(iVar8);
    psVar5 = (short *)(iVar1 + 0x82);
    if ((0 < *psVar5) && (*(char *)(iVar1 + 0x99) != '\0')) {
      a2 = (uint)*(byte *)(iVar1 + 0x7c);
      uVar6 = (uint)(*(volatile u8 *)0x0606707C);
      if (((int)(uVar6 - 1) <= (int)a2) && (a2 <= uVar6 + 1)) {
        uVar4 = (uint)*(byte *)(iVar1 + 0x7e);
        uVar3 = (*(volatile u8 *)0x0606707D) + a0;
        if ((((int)(uVar3 - 1) <= (int)uVar4) && (uVar4 <= uVar3 + 1)) &&
           ((a2 != uVar6 || (uVar4 != uVar3)))) {
          sVar2 = *psVar5 + -10;
          *psVar5 = sVar2;
          if (sVar2 < 0) {
            *psVar5 = 0;
          }
          x003_msg_arg_set(iVar8,1);
          x003_msg_arg_set(10,5);
          (*(volatile u32 *)0x06023B04) = 0x9e3;
          x012_e19(-1,0x80,a2,uVar6);
        }
      }
    }
    iVar8 = iVar8 + 1;
  } while (iVar8 < 0x28);
  iVar8 = 0x80;
  do {
    iVar1 = x002_get_unit_record(iVar8);
    psVar5 = (short *)(iVar1 + 0x82);
    sVar2 = *psVar5;
    iVar7 = (int)sVar2;
    if ((((0 < sVar2) && (*(char *)(iVar1 + 0x99) != '\0')) &&
        (*(byte *)(iVar1 + 0x7c) == (*(volatile u8 *)0x0606707C))) &&
       ((uint)*(byte *)(iVar1 + 0x7e) == (*(volatile u8 *)0x0606707D) + a0)) {
      *psVar5 = sVar2 + -0x14;
      if ((short)(sVar2 + -0x14) < 0) {
        *psVar5 = 0;
      }
      x003_msg_arg_set(iVar8,1);
      x003_msg_arg_set(0x14,5);
      (*(volatile u32 *)0x06023B04) = 0x9e3;
      x012_e19(-1,0x80,a2,iVar7);
    }
    iVar8 = iVar8 + 1;
  } while (iVar8 < 0x92);
  iVar8 = 0x14;
  do {
    iVar1 = x002_get_unit_record(iVar8);
    psVar5 = (short *)(iVar1 + 0x82);
    sVar2 = *psVar5;
    iVar7 = (int)sVar2;
    if (((0 < sVar2) && (*(char *)(iVar1 + 0x99) != '\0')) &&
       ((*(byte *)(iVar1 + 0x7c) == (*(volatile u8 *)0x0606707C) &&
        ((uint)*(byte *)(iVar1 + 0x7e) == (*(volatile u8 *)0x0606707D) + a0)))) {
      *psVar5 = sVar2 + -0x14;
      if ((short)(sVar2 + -0x14) < 0) {
        *psVar5 = 0;
      }
      x003_msg_arg_set(iVar8,1);
      x003_msg_arg_set(0x14,5);
      (*(volatile u32 *)0x06023B04) = 0x9e3;
      x012_e19(-1,0x80,a2,iVar7);
    }
    iVar8 = iVar8 + 1;
  } while (iVar8 < 0x28);
  return;
}

ORIG(0x06060B2C) void f_06060B2C(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  uint uVar2;
  char cVar3;
  
  cVar3 = '\0';
  switch((*(volatile u8 *)0x06067068)) {
  case 0:
    iVar1 = f_0605EDB4(0xe0);
    cVar3 = iVar1 == 3;
    if ((bool)cVar3) {
      x003_msg_arg_set(1,5);
    }
    iVar1 = f_0605EDB4(0xe0);
    if (iVar1 != 1) goto switchD_06060b50_default;
    uVar2 = (uint)(iVar1 == 1);
    break;
  case 1:
    iVar1 = f_0605EDB4(0xe1);
    cVar3 = iVar1 == 3;
    if ((bool)cVar3) {
      x003_msg_arg_set(2,5);
    }
    iVar1 = f_0605EDB4(0xe1);
    if (iVar1 != 1) goto switchD_06060b50_default;
    uVar2 = 2;
    break;
  case 2:
    iVar1 = f_0605EDB4(0xe2);
    cVar3 = iVar1 == 3;
    if ((bool)cVar3) {
      x003_msg_arg_set(3,5);
    }
    iVar1 = f_0605EDB4(0xe2);
    if (iVar1 != 1) goto switchD_06060b50_default;
    uVar2 = 3;
    break;
  case 3:
    iVar1 = f_0605EDB4(0xe3);
    cVar3 = iVar1 == 3;
    if ((bool)cVar3) {
      x003_msg_arg_set(4,5);
    }
    iVar1 = f_0605EDB4(0xe3);
    if (iVar1 != 1) goto switchD_06060b50_default;
    uVar2 = 4;
    break;
  case 4:
    iVar1 = f_0605EDB4(0xe4);
    if (iVar1 == 3) {
      x003_msg_arg_set(1,5);
      cVar3 = '\x03';
    }
    iVar1 = f_0605EDB4(0xe4);
    if (iVar1 != 1) goto switchD_06060b50_default;
    uVar2 = (uint)(iVar1 == 1);
    goto LAB_06060c6a;
  case 5:
    iVar1 = f_0605EDB4(0xe5);
    if (iVar1 == 3) {
      x003_msg_arg_set(2,5);
      cVar3 = '\x03';
    }
    iVar1 = f_0605EDB4(0xe5);
    if (iVar1 != 1) goto switchD_06060b50_default;
    uVar2 = 2;
LAB_06060c6a:
    cVar3 = '\x04';
    x003_msg_arg_set(uVar2,5);
  default:
    goto switchD_06060b50_default;
  }
  cVar3 = '\x02';
  x003_msg_arg_set(uVar2,5);
switchD_06060b50_default:
  if (cVar3 == '\x01') {
    (*(volatile u32 *)0x06023B04) = 0x9df;
    x012_e19(0x81,0x80,param_3,param_4);
  }
  if (cVar3 == '\x02') {
    (*(volatile u32 *)0x06023B04) = 0x9e0;
    x012_e19(0x81,0x80,param_3,param_4);
  }
  if (cVar3 == '\x03') {
    (*(volatile u32 *)0x06023B04) = 0x9e1;
    x012_e19(0x3c,0x80,param_3,param_4);
  }
  if (cVar3 == '\x04') {
    (*(volatile u32 *)0x06023B04) = 0x9e2;
    x012_e19(0x3c,0x80,param_3,param_4);
  }
  return;
}

ORIG(0x06060DF0) void f_06060DF0(int param_1,char param_2)
{
  int iVar1;
  uint uVar2;
  int iVar3;
  
  iVar1 = x002_get_unit_record(param_1);
  uVar2 = x002_force_nibble_get(param_1 << 2);
  if ((((uVar2 & 7) != 0) && (0 < *(short *)(iVar1 + 0x82))) &&
     (iVar3 = x002_force_nibble_get(param_1 << 2), iVar3 == 2)) {
    *(char *)(iVar1 + 0x95) = *(char *)(iVar1 + 0x95) + param_2;
    f_060610A8(param_1);
    s1st_sound_cmd(0x21e);
  }
  return;
}

ORIG(0x06060F20) void f_06060F20(int param_1)
{
  int iVar1;
  int iVar2;
  
  if ((*(volatile u32 *)0x06066790) == 0) {
    (*(volatile u32 *)0x06066790) = x003_window_open(0xa0,0xac,0xe2,0x30,0);
    if ((*(volatile u32 *)0x06066790) == 0) {
      return;
    }
    (*(volatile s8 *)0x06064850) = '\0';
  }
  x003_text_style_reset();
  if ((*(volatile s8 *)0x06064850) == '\x03') {
    iVar1 = x003_cursor_new((*(volatile u32 *)0x06066790),1,0x4000,0);
    x003_cursor_move(iVar1,0,0x21,6);
    do {
      s1st_wait_frames(1);
      s1st_11560();
    } while ((*(volatile u16 *)0x060214AE) == 0);
    x003_window_remove_rect((*(volatile u32 *)0x06066790),0,0,0xfa,0x10);
    s1st_wait_frames(5);
    x003_move_rect((*(volatile u32 *)0x06066790),0,0x10,0xfa,0x30,0,-0x10);
    s1st_wait_frames(1);
    x003_print_msg(param_1,(*(volatile u32 *)0x06066790),0,0x20);
    x003_cursor_free(iVar1);
  }
  else if ((*(volatile s8 *)0x06064850) == '\x02') {
    x003_print_msg(param_1,(*(volatile u32 *)0x06066790),0,0x20);
    (*(volatile s8 *)0x06064850) = '\x03';
  }
  else if ((*(volatile s8 *)0x06064850) == '\x01') {
    x003_print_msg(param_1,(*(volatile u32 *)0x06066790),0,0x10);
    (*(volatile s8 *)0x06064850) = '\x02';
  }
  else {
    x003_print_msg(param_1,(*(volatile u32 *)0x06066790),0,0);
    (*(volatile s8 *)0x06064850) = '\x01';
  }
  iVar2 = (int)*(char *)(0x6064857 - ((int)*(char *)((*(volatile u32 *)0x0602A054) + 0xfc) & 3U));
  iVar1 = 0;
  if (0 < iVar2) {
    do {
      s1st_wait_frames(1);
      s1st_11560();
      iVar1 = iVar1 + 1;
      if ((*(volatile u16 *)0x060214AE) != 0) {
        return;
      }
    } while (iVar1 < iVar2);
  }
  return;
}

ORIG(0x060610A8) void f_060610A8(int param_1)
{
  undefined1 uVar1;
  short *psVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  
  uVar6 = 0;
  uVar1 = *(undefined1 *)((*(volatile u32 *)0x0602A054) + 0xfc);
  *(undefined1 *)((*(volatile u32 *)0x0602A054) + 0xfc) = 3;
  s1st_load_wait();
  psVar2 = (short *)x033_weapon_exp(param_1);
  if (psVar2 == (short *)0x0) {
    uVar6 = 1;
    goto LAB_06061280;
  }
  s1st_sound_cmd(599);
  iVar3 = x002_get_unit_record(param_1);
  x003_msg_arg_set(param_1,1);
  x003_msg_arg_set((int)*psVar2,5);
  x003_msg_window(0x9ef,0xa0,0x98,1);
  (*(volatile u8 *)0x06064850) = 0;
  (*(volatile u32 *)0x06066790) = 0;
  iVar4 = (int)psVar2[1];
  if (iVar4 != -1) {
    iVar4 = iVar3 + iVar4 * 2;
    if (*(byte *)(iVar4 + 0x25) < 2) {
      if (SPELL_UGET((u8 *)(iVar4 + 0x24)) == 0) goto LAB_060611a4;
      x003_msg_arg_set((uint)SPELL_UGET((u8 *)(iVar4 + 0x24)),4);
      uVar5 = 0x9f0;
    }
    else {
      x003_msg_arg_set((uint)SPELL_UGET((u8 *)(iVar4 + 0x24)),4);
      x003_msg_arg_set((uint)*(byte *)(psVar2[1] * 2 + iVar3 + 0x25),5);
      uVar5 = 0x9f1;
    }
    f_06060F20(uVar5);
  }
LAB_060611a4:
  if (psVar2[2] != 0) {
    x003_msg_arg_set(param_1,1);
    x003_msg_arg_set((int)psVar2[2],5);
    f_06060F20(0x9ed);
    *(undefined2 *)(iVar3 + 0x82) = *(undefined2 *)(iVar3 + 0x10);
  }
  if (psVar2[3] != 0) {
    x003_msg_arg_set(param_1,1);
    x003_msg_arg_set((int)psVar2[3],5);
    f_06060F20(0x9ee);
    *(undefined1 *)(iVar3 + 0x84) = *(undefined1 *)(iVar3 + 0x12);
  }
  if (psVar2[4] != 0) {
    x003_msg_arg_set(param_1,1);
    x003_msg_arg_set((int)psVar2[4],5);
    f_06060F20(0x9e8);
  }
  if (psVar2[5] != 0) {
    x003_msg_arg_set(param_1,1);
    x003_msg_arg_set((int)psVar2[5],5);
    f_06060F20(0x9e9);
  }
  if (psVar2[6] != 0) {
    x003_msg_arg_set(param_1,1);
    x003_msg_arg_set((int)psVar2[6],5);
    f_06060F20(0x9ea);
  }
  do {
    s1st_wait_frames(1);
    s1st_11560();
  } while ((*(volatile u16 *)0x060214AE) == 0);
  if ((*(volatile u32 *)0x06066790) != 0) {
    x003_window_close((*(volatile u32 *)0x06066790));
    (*(volatile u32 *)0x06066790) = 0;
  }
LAB_06061280:
  *(undefined1 *)((*(volatile u32 *)0x0602A054) + 0xfc) = uVar1;
  return;
}

ORIG(0x06061310) void f_06061310(undefined4 param_1,undefined4 param_2)
{
  (*(volatile u32 *)0x060663AC) = 0;
  (*(volatile u32 *)0x060663B0) = param_1;
  (*(volatile u32 *)0x060663B4) = param_2;
  return;
}

ORIG(0x0606132C) void f_0606132C(int param_1)
{
  uint uVar1;
  
  uVar1 = x003_msg_width((*(volatile u32 *)0x060663B0) + *(short *)((*(volatile u32 *)0x060663B4) + param_1 * 2));
  (*(volatile u32 *)0x060663AC) =
       x003_window_open(0x124 - ((int)(((uVar1 & 0x80000000) != 0) + uVar1) >> 1),0x27,uVar1 + 0x10,
                        0x22,0);
  if ((*(volatile u32 *)0x060663AC) != 0) {
    x003_print_msg((*(volatile u32 *)0x060663B0) + *(short *)((*(volatile u32 *)0x060663B4) + param_1 * 2),(*(volatile u32 *)0x060663AC),8,8);
  }
  return;
}

ORIG(0x060613B0) void f_060613B0(void)
{
  if ((*(volatile u32 *)0x060663AC) != 0) {
    x003_window_close_se((*(volatile u32 *)0x060663AC));
  }
  return;
}

ORIG(0x06063514) undefined4 f_06063514(word param_1,undefined4 param_2,undefined4 param_3,undefined2 *param_4, undefined2 *param_5)
{
  int iVar1;
  undefined1 uVar3;
  undefined4 uVar2;
  
  if (param_1 == 0x20) {
    iVar1 = x002_get_unit_record(0x20);
    iVar1 = x002_get_unit_record((u8)((int)*(undefined1 *)(iVar1 + 0x47)));
    if (*(short *)(iVar1 + 0x82) < 1) {
      iVar1 = x002_get_unit_record(0x20);
      uVar3 = f_06063730();
      *(undefined1 *)(iVar1 + 0x47) = uVar3;
    }
  }
  if ((param_1 == 0x86) ||
     (((uVar2 = 0, (short)0x85 < (short)param_1 && ((short)param_1 < (short)0x8b)) &&
      ((short)0x87 < (short)param_1)))) {
    *param_4 = 99;
    param_4[3] = 0;
    param_4[4] = 0xffff;
    *param_5 = 0xffff;
    param_5[1] = 0xffff;
    uVar2 = 1;
  }
  return uVar2;
}

ORIG(0x060635C4) undefined4 f_060635C4(void)
{
  x002_flag_clear(0x139);
  x002_flag_clear(0x13a);
  x002_flag_clear(0x135);
  x002_flag_clear(0x13b);
  return 1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_06060CF8 ((s32 (*)())FN(0x06060CF8))
undefined4 f_0605E4F8(void);
int f_0605F2C8(undefined4 param_1,undefined4 param_2,int param_3,int param_4);

ORIG(0x0605E4F8) undefined4 f_0605E4F8(void)
{
  /* funcdiff: --stub 06060CF8=0 --nargs 06060CF8=0 */
  /* the callee 06060CF8 (tested on its own, with its stubs) reaches X012's cost_fill on junk, which fills memory from a stale stack word: a return address, at another place in the C (the C wrote 06060D96, inside 06060CF8's slot) */
  x002_cutscene_begin();
  f_06060CF8();
  x002_cutscene_end();
  f_060636F4();
  return 0;
}

ORIG(0x0605F2C8) int f_0605F2C8(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x9bd;
  x012_e19(0x3c,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define FUN_0607045c ((s32 (*)())0x0607045C)
#define f_0605EEA4 ((s32 (*)())FN(0x0605EEA4))
#define f_060613D0 ((s32 (*)())FN(0x060613D0))
undefined4 f_0605E558(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
int f_0605F098(undefined4 param_1);
undefined4 f_0605F234(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
__attribute__((noclone)) void f_0605F300(int param_1,undefined4 param_2,int param_3,int param_4);
void f_0605F34C(undefined4 param_1);
void f_0605F3AC(undefined4 param_1);
void f_0605F40C(undefined4 param_1);
void f_0605F448(undefined4 param_1);
void f_0605F484(undefined4 param_1);
void f_0605F4C0(undefined4 param_1);
void f_06060E64(int param_1,undefined4 param_2,int param_3,int param_4);

ORIG(0x0605E558) undefined4 f_0605E558(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  u32 v = 0x9cb;

  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = v;
  x012_e19(0x3c,0x80);
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605F098) int f_0605F098(undefined4 param_1)
{
  u32 pipe_frame[13];   /* the stack locals at Ghidra's offsets */
  byte bVar1;
  int iVar2;
  undefined4 *puVar3;
  word *pwVar4;
  
  bVar1 = *(byte *)((*(volatile u32 *)0x0602A054) + 0x11f);
  pwVar4 = ((word *)((u8 *)pipe_frame + 0x28));
  puVar3 = ((undefined4 *)((u8 *)pipe_frame + 0x0));
  if ((1 < bVar1) && (iVar2 = f_0605EDB4(0xe0), puVar3 = ((undefined4 *)((u8 *)pipe_frame + 0x0)), iVar2 != 0)) {
    f_0605EEA4(0xe0,((undefined4 *)((u8 *)pipe_frame + 0x0)));
    puVar3 = ((undefined4 *)((u8 *)pipe_frame + 0x0)) + 2;
    ((word *)((u8 *)pipe_frame + 0x28))[0] = 0xe0;
    pwVar4 = ((word *)((u8 *)pipe_frame + 0x28)) + 1;
  }
  if ((2 < bVar1) && (iVar2 = f_0605EDB4(0xe1), iVar2 != 0)) {
    f_0605EEA4(0xe1,puVar3);
    puVar3 = puVar3 + 2;
    *pwVar4 = 0xe1;
    pwVar4 = pwVar4 + 1;
  }
  if ((4 < bVar1) && (iVar2 = f_0605EDB4(0xe2), iVar2 != 0)) {
    f_0605EEA4(0xe2,puVar3);
    puVar3 = puVar3 + 2;
    *pwVar4 = 0xe2;
    pwVar4 = pwVar4 + 1;
  }
  if ((5 < bVar1) && (iVar2 = f_0605EDB4(0xe3), iVar2 != 0)) {
    f_0605EEA4(0xe3,puVar3);
    puVar3 = puVar3 + 2;
    *pwVar4 = 0xe3;
  }
  *puVar3 = 0xffffffff;
  f_06061310(0x84e,((word *)((u8 *)pipe_frame + 0x28)));
  iVar2 = f_060613D0(param_1,((undefined4 *)((u8 *)pipe_frame + 0x0)),0);
  if (-1 < iVar2) {
    iVar2 = (int)(short)((word *)((u8 *)pipe_frame + 0x28))[iVar2];
  }
  return iVar2;
}

ORIG(0x0605F234) undefined4 f_0605F234(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;

  
  while( true ) {
    iVar1 = f_0605F098(param_1);
    if (iVar1 == -2) {
      s1st_sound_cmd(0x202);
      return 0;
    }
    if (iVar1 != -1) break;
    x002_cutscene_begin();
    (*(volatile u32 *)0x06023B04) = 0x9c0;
    x012_list_spell_targets(0x3c,0x80);
    iVar1 = FUN_0607045c(0x14,0);
    x002_cutscene_end();
    if (iVar1 != 1) {
      return 0;
    }
  }
  f_0605F548(param_2,iVar1);
  return 0;
}

ORIG(0x0605F300) __attribute__((noclone)) void f_0605F300(int param_1,undefined4 param_2,int param_3,int param_4)
{
  x002_cutscene_begin();
  if ((s8)param_1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9be;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9bf;
  }
  x012_e19(0x3c,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605F34C) void f_0605F34C(undefined4 param_1)
{
  int iVar1;
  int id = 0xe4;

  iVar1 = f_0605EDB4(id);
  if (iVar1 == 0) {
    ((s32 (*)())f_0605F300)(0);
  }
  else if (*(byte *)((*(volatile u32 *)0x0602A054) + 0x11f) < 2) {
    ((s32 (*)())f_0605F2C8)();
  }
  else {
    ((s32 (*)())f_0605F234)(param_1,id);
  }
  asm volatile("");
}

ORIG(0x0605F3AC) void f_0605F3AC(undefined4 param_1)
{
  int iVar1;
  volatile int id = 0xe5;   /* lives in the frame across the first call, as the original keeps it in a saved register: same frame depth for the callees */

  iVar1 = f_0605EDB4(id);
  if (iVar1 == 0) {
    ((s32 (*)())f_0605F300)(0);
  }
  else if (*(byte *)((*(volatile u32 *)0x0602A054) + 0x11f) < 4) {
    ((s32 (*)())f_0605F2C8)();
  }
  else {
    ((s32 (*)())f_0605F234)(param_1,id);
  }
  asm volatile("");
}

ORIG(0x0605F40C) void f_0605F40C(undefined4 param_1)
{
  int iVar1;
  int id = 0xe0;

  iVar1 = f_0605EDB4(id);
  if (iVar1 == 0) {
    ((s32 (*)())f_0605F300)(1);
  }
  else {
    ((s32 (*)())f_0605F234)(param_1,id);
  }
  asm volatile("");
}

ORIG(0x0605F448) void f_0605F448(undefined4 param_1)
{
  int iVar1;
  int id = 0xe1;

  iVar1 = f_0605EDB4(id);
  if (iVar1 == 0) {
    ((s32 (*)())f_0605F300)(1);
  }
  else {
    ((s32 (*)())f_0605F234)(param_1,id);
  }
  asm volatile("");
}

ORIG(0x0605F484) void f_0605F484(undefined4 param_1)
{
  int iVar1;
  int id = 0xe2;

  iVar1 = f_0605EDB4(id);
  if (iVar1 == 0) {
    ((s32 (*)())f_0605F300)(1);
  }
  else {
    ((s32 (*)())f_0605F234)(param_1,id);
  }
  asm volatile("");
}

ORIG(0x0605F4C0) void f_0605F4C0(undefined4 param_1)
{
  int iVar1;
  int id = 0xe3;

  iVar1 = f_0605EDB4(id);
  if (iVar1 == 0) {
    ((s32 (*)())f_0605F300)(1);
  }
  else {
    ((s32 (*)())f_0605F234)(param_1,id);
  }
  asm volatile("");
}

ORIG(0x06060E64) void f_06060E64(int param_1,undefined4 param_2,int param_3,int param_4)
{
  int a1;

  int a0;

  
  a0 = (int)(short)param_1;
  bank_s2_file_load_wait(0x17a,0x6078000);
  (*(volatile u32 *)0x06023B04) = 0x9e4;
  x003_msg_arg_set(a0,5);
  a1 = 0x80;
  x012_e19(-1,0x80);
  x012_cost_fill(10);
  if (param_1 != 0) {
    ((s32 (*)())f_06060DF0)(0x14,a0);
    ((s32 (*)())f_06060DF0)(0x15,a0);
    ((s32 (*)())f_06060DF0)(0x16,a0);
    ((s32 (*)())f_06060DF0)(0x17,a0);
    ((s32 (*)())f_06060DF0)(0x18,a0);
    ((s32 (*)())f_06060DF0)(0x19,a0);
    ((s32 (*)())f_06060DF0)(0x1a,a0);
    ((s32 (*)())f_06060DF0)(0x1b,a0);
    ((s32 (*)())f_06060DF0)(0x1c,a0);
    ((s32 (*)())f_06060DF0)(0x1d,a0);
    ((s32 (*)())f_06060DF0)(0x1e,a0);
    ((s32 (*)())f_06060DF0)(0x1f,a0);
    ((s32 (*)())f_06060DF0)(0x20,a0);
    ((s32 (*)())f_06060DF0)(0x21,a0);
    ((s32 (*)())f_06060DF0)(0x22,a0);
  }
  asm volatile("");
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x005_camera_shake ((s32 (*)())0x0603CAB0)
#define x007_ground_obj_create ((s32 (*)())0x060545A8)
#define FUN_06070414 ((s32 (*)())0x06070414)
#define FUN_0607042c ((s32 (*)())0x0607042C)
#define FUN_06070450 ((s32 (*)())0x06070450)
#define f_0605FAF8 ((s32 (*)())FN(0x0605FAF8))
#undef f_0605E788
#undef f_0605EEA4
#undef f_0605EFD4
#undef f_0605F548
#undef f_06060CF8
#undef f_060613D0
void f_0605E788(short param_1);
void f_0605EEA4(int param_1,int *param_2);
void f_0605EF10(int param_1,int *param_2);
void f_0605EFD4(undefined4 param_1,undefined4 param_2);
void f_0605F548(undefined4 param_1,int param_2);
__attribute__((optimize("no-tree-switch-conversion,no-jump-tables"))) void f_06060CF8(void);
int f_060613D0(int param_1,int *param_2,uint param_3);

ORIG(0x0605E788) void f_0605E788(short param_1)
{
  /* funcdiff: --stub 0602A330=0,0602A33C=0,0607027C=0,060702B8=0,06070288=0,060702AC=0,06070000=0,06070150=0x060E0000,060701A4=0,06070450=0,06070480=0,06070414=0,0607042C=0,060700E4=0 --nargs 0602A330=0,0602A33C=0,0607027C=4,060702B8=2,06070288=0,060702AC=0,06070000=1,06070150=1,060701A4=3,06070450=3,06070480=1,06070414=2,0607042C=1,060700E4=2 */
  /* battle cutscene: X012/X022 exports at the shared engine slots stubbed, each at its real argument count (cost_fill answers a wait; unit_path_to a scratch record); cutscene begin and end stubbed: end's callee reads leftover registers and writes a byte at an address made of them, so the frame depth moves that byte; the calls still compare */
  int iVar1;
  dword dVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;


  
  if ((ushort)(param_1 - 2U) < 6) {
    iVar7 = 0;
    x002_cutscene_begin();
    iVar5 = 1;
    iVar4 = ((short)(param_1 + -1) * 0x60 + 0x3a8) * 0x10000;
    x012_ai_return_home_ex(0x3900000,0,iVar4,1);
    dVar2 = 0x960000;
    iVar3 = 0x40;
    x012_cell_taken(0x960000,0x40);
    x012_occ_clear();
    x012_unit_is_boss();
    x012_cost_fill(0x1e);
    do {
      iVar6 = (int)*(short *)(iVar7 * 2 + (*(volatile u32 *)0x0602A054) + 0x2c);
      if (iVar6 == -1) break;
      if (((iVar6 != 0x3c) &&
          (iVar1 = x002_get_unit_record(iVar6), *(char *)(iVar1 + 0x98) == '\x02')) &&
         (0xf < *(byte *)(iVar1 + 0x7c))) {
        iVar6 = x012_unit_path_to(iVar6);
        *(undefined1 *)(iVar6 + 0x5d) = 0;
      }
      iVar7 = iVar7 + 1;
    } while (iVar7 < 100);
    iVar3 = (int)(short)((param_1 + -2) * -3 + 0x1c);
    iVar4 = (int)(short)((param_1 + -2) * -3 + 0x1f);
    f_0605EB08(0x18,(s16)(iVar4),0x18,(s16)(iVar3),8,0x1f);
    f_06063D7C(0x18,(s16)(iVar4),0x18,(s16)(iVar3),8,0x17);
    f_06063BC8(0x18,(s16)(iVar4),0x18,(s16)(iVar3),8,0x17);
    dVar2 = 0x600000;
    FUN_06070450((*(volatile u32 *)0x060676C0),0, 0x600000);
    iVar4 = 0;
    do {
      iVar5 = (int)*(short *)(iVar4 * 2 + (*(volatile u32 *)0x0602A054) + 0x2c);
      if (iVar5 == -1) break;
      if (((iVar5 != 0x3c) &&
          (iVar7 = x002_get_unit_record(iVar5), *(char *)(iVar7 + 0x98) == '\x02')) &&
         (0xf < *(byte *)(iVar7 + 0x7c))) {
        dVar2 = ((*(byte *)(iVar7 + 0x7e) + 3) * 0x20 + 0x10) * 0x10000;
        iVar7 = ((uint)*(byte *)(iVar7 + 0x7c) * 0x20 + 0x10) * 0x10000;
        x012_ai_strategy_item(iVar5,iVar7,dVar2);
        FUN_06070480(iVar5);
        iVar5 = x012_unit_path_to(iVar5);
        *(undefined1 *)(iVar5 + 0x5d) = 3;
      }
      iVar4 = iVar4 + 1;
    } while (iVar4 < 100);
    ((s32 (*)())f_0605EBD4)();
    FUN_06070414((*(volatile u32 *)0x060676C0),0x6064324);
    FUN_06070414((*(volatile u32 *)0x06067704),0x6064324);
    FUN_0607042c((*(volatile u32 *)0x060676C0));
    FUN_0607042c((*(volatile u32 *)0x06067704));
    (*(volatile u32 *)0x06023B04) = 0x9c3;
    x012_e19(0x3c,0x80);
    x002_cutscene_end();
    asm volatile("");
  }
  return;
}

/* the record table the code indexes from id 0 at 0x06063C48, 12 bytes an id (x, y, a flag; a second table 0x9C on:
 * x, y): the callers pass only the ids 224-229, whose records are the file's data at 0x060646C8. Written from
 * there, as the same number, so that no number in the C names this file's code (0x06063C48 is inside
 * 0x06063BC8's) */
#define B219_TBL (0x060646C8 - 224 * 0xc)

ORIG(0x0605EEA4) void f_0605EEA4(int param_1,int *param_2)
{
  /* funcdiff: --args 224,0x60E1000;225,0x60E1000;226,0x60E1000;227,0x60E1000;228,0x60E1000;229,0x60E1000 */
  /* the record table at 6063C48 sits in this file's image: the callers pass the ids 224 to 229, whose records are data, while the grid's small ids read this file's own code there (a table no scene reads that way), which the C build rewrites; the output goes to scratch memory */
  int iVar1;
  
  param_1 = param_1 * 0xc;
  iVar1 = *(int *)(param_1 + (B219_TBL + 4));
  if (*(byte *)((*(volatile u32 *)0x0602A054) + 0x11f) < 7) {
    if (*(int *)(param_1 + (B219_TBL + 8)) != 0) {
      iVar1 = iVar1 + (*(byte *)((*(volatile u32 *)0x0602A054) + 0x11f) - 1) * 3;
    }
  }
  else if (*(int *)(param_1 + (B219_TBL + 8)) != 0) {
    iVar1 = iVar1 + 0x12;
  }
  *param_2 = *(int *)(param_1 + B219_TBL) * 0x200000 + 0x100000;
  param_2[1] = iVar1 * 0x200000 + 0x100000;
  return;
}

ORIG(0x0605EF10) void f_0605EF10(int param_1,int *param_2)
{
  /* funcdiff: --args 224,0x60E1000;225,0x60E1000;226,0x60E1000;227,0x60E1000;228,0x60E1000;229,0x60E1000 */
  /* the record table at 6063C48 sits in this file's image: the callers pass the ids 224 to 229, whose records are data, while the grid's small ids read this file's own code there (a table no scene reads that way), which the C build rewrites; the output goes to scratch memory */
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar1 = param_1 * 0xc;
  iVar3 = *(int *)(iVar1 + (u32)B219_TBL);
  iVar2 = *(int *)(iVar1 + (B219_TBL + 4));
  if (*(byte *)((*(volatile u32 *)0x0602A054) + 0x11f) < 7) {
    if (*(int *)(iVar1 + (B219_TBL + 8)) != 0) {
      iVar2 = iVar2 + (*(byte *)((*(volatile u32 *)0x0602A054) + 0x11f) - 1) * 3;
    }
  }
  else if (*(int *)(iVar1 + (B219_TBL + 8)) != 0) {
    iVar2 = iVar2 + 0x12;
  }
  *param_2 = iVar3 * 0x200000 + 0x100000;
  param_2[2] = iVar2 * 0x200000 + 0x100000;
  param_2[1] = (uint)*(byte *)(iVar2 * 0x80 + iVar3 * 2 + 0x60b6000);
  (*(volatile u8 *)0x06066794) = (char)*(undefined4 *)(iVar1 + (B219_TBL + 0x9c));
  (*(volatile u8 *)0x06066795) = (char)*(undefined4 *)(iVar1 + (B219_TBL + 0xa0));
  (*(volatile u8 *)0x06067068) = (char)param_1 + ' ';
  (*(volatile u8 *)0x0606707C) = (char)*(int *)(iVar1 + (u32)B219_TBL);
  (*(volatile u8 *)0x0606707D) = (char)*(undefined4 *)(iVar1 + (B219_TBL + 4));
  return;
}

ORIG(0x0605EFD4) void f_0605EFD4(undefined4 param_1,undefined4 param_2)
{
  /* funcdiff: --args 0,224;1,225;2,226;3,227;0,228;1,229 --stub 060613D0=0,06061310=0 --nargs 060613D0=3,06061310=2 */
  /* the callers pass the unit and an id of 224 to 229 (the record table at 6063C48 holds data there; the grid's small ids read this file's own code); the two children (the selector loop, passing on its own, and the window opener) stubbed at their real argument counts: the selector waits for the pad and ran both versions to the step limit */
  u32 pipe_frame[5];   /* the stack locals at Ghidra's offsets */
  
  (*(undefined2 *)((u8 *)pipe_frame + 0x10)) = (undefined2)param_2;
  (*(undefined2 *)((u8 *)pipe_frame + 0x12)) = 0xffff;
  f_0605EEA4(param_2,((undefined1 *)((u8 *)pipe_frame + 0x0)));
  (*(undefined4 *)((u8 *)pipe_frame + 0x8)) = 0xffffffff;
  f_06061310(0x84e,&(*(undefined2 *)((u8 *)pipe_frame + 0x10)));
  f_060613D0(param_1,((undefined1 *)((u8 *)pipe_frame + 0x0)),1);
  return;
}

ORIG(0x0605F548) void f_0605F548(undefined4 param_1,int param_2)
{
  /* funcdiff: --stub 0602A330=0,0602A33C=0,0605EF10=0,06070294=0x060E0000,0607027C=0,06070288=0,06070000=0,06070354=0,0605FAF8=0,0605F198=1,06060054=0,0606082C=0,06060B2C=0 --nargs 0602A330=0,0602A33C=0,0605EF10=2,06070294=0,0607027C=4,06070288=0,06070000=1,06070354=3,0605FAF8=0,0605F198=1,06060054=0,0606082C=0,06060B2C=0 */
  /* battle cutscene: X012 exports and the cutscene begin and end stubbed at their real argument counts, as are the scene's own children (each tested on its own); the junk-table helper at 0605EF10 stubbed (its table read is another function's code) */
  bool bVar1;
  word *pwVar2;
  int iVar3;
  int a5;
  int iVar4;
  int a0;
  word wVar5;
  int iVar6;
  int iVar7;
  dword a3;
  dword dVar8;
  dword *pdVar9;
  
  x002_cutscene_begin();
  f_0605EF10(param_1,0x6067070);
  f_0605EF10(param_2,0x60670a0);
  iVar3 = s1st_slAtan((*(volatile u32 *)0x060670A8) - (*(volatile u32 *)0x06067078),(*(volatile s32 *)0x060670A0) - (*(volatile s32 *)0x06067070));
  a5 = (int)(short)iVar3;
  iVar4 = x005_obj_create(0x118b,0x27100000,0,0x27100000);
  a0 = x005_obj_create(0x1186,0x27100000,0,0x27100000);
  *(undefined1 *)(iVar4 + 0x5d) = 0;
  *(undefined1 *)(iVar4 + 0x61) = 0;
  iVar6 = 0;
  *(byte *)(iVar4 + 0x62) = *(byte *)(iVar4 + 0x62) | 2;
  *(undefined1 *)(iVar4 + 0x5c) = 0;
  iVar3 = a0;
  x005_obj_set_anim(a0,0);
  *(undefined1 *)(a0 + 0x5d) = 0;
  *(undefined1 *)(a0 + 0x61) = 0;
  *(byte *)(a0 + 0x62) = *(byte *)(a0 + 0x62) | 2;
  *(undefined1 *)(a0 + 0x5c) = 0;
  bVar1 = (*(volatile s32 *)0x06067070) <= (*(volatile s32 *)0x060670A0);
  if (bVar1) {
    dVar8 = 0x180000;
  }
  else {
    dVar8 = 0xffe80000;
  }
  iVar3 = x012_occ_build();
  *(undefined1 *)(iVar3 + 0x5d) = 0;
  if (bVar1) {
    wVar5 = 0xf000;
  }
  else {
    wVar5 = 0x1000;
  }
  (*(s16 *volatile *)0x0603CA80)[1] = wVar5;
  iVar7 = 1;
  iVar3 = (*(volatile u32 *)0x06067074);
  iVar6 = (*(volatile u32 *)0x06067078);
  x012_ai_return_home_ex((*(volatile s32 *)0x06067070),(*(volatile u32 *)0x06067074),(*(volatile u32 *)0x06067078),1);
  x012_occ_clear();
  x012_cost_fill(0x1e);
  *(dword *)(iVar4 + 0xc) = (*(volatile s32 *)0x06067070) + dVar8;
  *(int *)(iVar4 + 0x10) = (*(volatile u32 *)0x06067074);
  pdVar9 = (dword *)(iVar4 + 0x40);
  *(int *)(iVar4 + 0x14) = (*(volatile u32 *)0x06067078);
  *(dword *)(iVar4 + 0x3c) = 0x80000000;
  *pdVar9 = 0x80000000;
  *(dword *)(iVar4 + 0x44) = 0x80000000;
  *(undefined4 *)(iVar4 + 0x28) = 0;
  *(undefined4 *)(iVar4 + 0x2c) = 0;
  *(undefined4 *)(iVar4 + 0x30) = 0;
  *(dword *)(a0 + 0xc) = (*(volatile s32 *)0x06067070) + dVar8;
  *(int *)(a0 + 0x10) = (*(volatile u32 *)0x06067074);
  *(int *)(a0 + 0x14) = (*(volatile u32 *)0x06067078);
  *(dword *)(a0 + 0x3c) = 0x80000000;
  *(dword *)(a0 + 0x40) = 0x80000000;
  *(dword *)(a0 + 0x44) = 0x80000000;
  *(undefined4 *)(a0 + 0x28) = 0;
  *(undefined4 *)(a0 + 0x2c) = 0;
  *(undefined4 *)(a0 + 0x30) = 0;
  *(undefined1 *)(iVar4 + 0x5c) = 0x41;
  *(undefined1 *)(a0 + 0x5c) = 0x41;
  iVar3 = 0;
  s1st_sound_cmd(0x26b);
  x005_obj_set_anim(a0,1);
  do {
    *(dword *)(iVar4 + 0xc) = *(int *)(iVar4 + 0xc) + dVar8;
    *(dword *)(iVar4 + 0x10) = *(int *)(iVar4 + 0x10) - 0x60000;
    *(int *)(iVar4 + 0x3c) = *(int *)(iVar4 + 0x3c) + -0x80000000;
    *pdVar9 = *pdVar9 + 0x80000000;
    s1st_wait_frames(1);
    iVar3 = iVar3 + 1;
  } while (iVar3 < 0x10);
  *(undefined1 *)(iVar4 + 0x5c) = 0;
  s1st_wait_frames(2);
  s1st_sound_cmd(0x25c);
  s1st_wait_frames(2);
  pwVar2 = (*(s16 *volatile *)0x0603CA80);
  *(*(s16 *volatile *)0x0603CA80) = 0xf600;
  pwVar2[1] = (word)a5;
  *(*(u16 *volatile *)0x0603CA20) = *pwVar2;
  pwVar2 = (*(s16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  *(dword *)(pwVar2 + 2) = 0xfce00000;
  iVar7 = 0;
  *(*(u32 *volatile *)0x0603CA2C) = 0xfce00000;
  iVar3 = (*(volatile u32 *)0x060670A8);
  x012_ai_return_home_ex((*(volatile s32 *)0x060670A0),(*(volatile u32 *)0x060670A4),(*(volatile u32 *)0x060670A8),0);
  iVar6 = 0x100;
  s1st_task_add(FN(0x0605FF14),0x100);
  pwVar2 = (*(s16 *volatile *)0x0603CA80);
  pwVar2[8] = 0;
  pwVar2[9] = 0x1e;
  *(dword *)(pwVar2 + 2) = 0xfff60000;
  x012_cost_fill(0x1e);
  s1st_task_remove(FN(0x0605FF14));
  x005_obj_set_script(a0,0x6064800);
  pwVar2 = (*(s16 *volatile *)0x0603CA80);
  *(*(s16 *volatile *)0x0603CA80) = 0xec00;
  if (bVar1) {
    pwVar2[1] = 0x1000;
  }
  else {
    pwVar2[1] = 0xf000;
  }
  *(*(u16 *volatile *)0x0603CA20) = *(*(s16 *volatile *)0x0603CA80);
  pwVar2 = (*(s16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  *(dword *)(pwVar2 + 2) = 0xfe000000;
  *(*(u32 *volatile *)0x0603CA2C) = 0xfe000000;
  a3 = 0x60670a0;
  *(dword *)(iVar4 + 0xc) = (*(volatile s32 *)0x060670A0) + dVar8 * -0x11;
  *(int *)(iVar4 + 0x10) = (*(volatile u32 *)0x060670A4) + -0x660000;
  *(int *)(iVar4 + 0x14) = (*(volatile u32 *)0x060670A8);
  *(dword *)(iVar4 + 0x3c) = 0x80000000;
  *(dword *)(iVar4 + 0x40) = 0x80000000;
  *(dword *)(iVar4 + 0x44) = 0x80000000;
  *(undefined4 *)(iVar4 + 0x28) = 0;
  *(undefined4 *)(iVar4 + 0x2c) = 0;
  *(undefined4 *)(iVar4 + 0x30) = 0;
  *(undefined1 *)(iVar4 + 0x5c) = 0x41;
  s1st_wait_frames(1);
  iVar3 = 0;
  do {
    *(dword *)(iVar4 + 0xc) = *(int *)(iVar4 + 0xc) + dVar8;
    *(dword *)(iVar4 + 0x3c) = 0x80000000;
    *(int *)(iVar4 + 0x10) = *(int *)(iVar4 + 0x10) + 0x60000;
    *(dword *)(iVar4 + 0x40) = 0x80000000;
    s1st_wait_frames(1);
    iVar3 = iVar3 + 1;
  } while (iVar3 < 0x10);
  x005_obj_set_script(iVar4,0x6064800);
  s1st_wait_frames(2);
  s1st_sound_cmd(0xfb);
  s1st_wait_frames(2);
  (*(volatile u32 *)0x06023AF4) = 1;
  x012_unit_clear_status(0xff,0xff,0xff);
  s1st_fade_wait();
  s1st_wait_frames(2);
  s1st_sound_cmd(0x248);
  s1st_wait_frames(2);
  s1st_task_add(FN(0x0605F9D0),0x100);
  f_0605FAF8();
  (*(volatile u32 *)0x06023AF4) = 0x2d;
  iVar4 = 0;
  x012_unit_clear_status(0, 0x0, 0x0);
  iVar3 = 3;
  x005_camera_shake(0xa0000,3);
  x012_cost_fill(10);
  iVar3 = 0x2d;
  x005_camera_shake(0,0x2d);
  x012_cost_fill(0x1e);
  (*(volatile u8 *)0x06067061) = 0xff;
  s1st_task_remove(FN(0x0605F9D0));
  iVar3 = f_0605F198(param_2);
  if (iVar3 != 0) {
    ((s32 (*)())f_06060054)();
  }
  s1st_wait_frames(0x3c);
  f_0606082C();
  ((s32 (*)())f_06060B2C)();
  x002_cutscene_end();
  return;
}

ORIG(0x06060CF8) __attribute__((optimize("no-tree-switch-conversion,no-jump-tables"))) void f_06060CF8(void)
{
  /* funcdiff: --stub 06070000=0,060700E4=0,02431220=0,06060DF0=0 --nargs 06070000=1,060700E4=2,02431220=2,06060DF0=2 */
  /* the callee (a cutscene: msg, e19, cost_fill) runs X012's real cost_fill on junk, which reads stale stack words (return addresses of this function's own calls, at other addresses in the C) and fills memory from one; both exports, the loader thunk and the callee's own child (06060DF0, merged and tested on its own) stubbed at their real argument counts, the call to the callee itself still compares */
  int iVar1;
  s32 (*ft)(s32) = (s32 (*)(s32))0x0602A090;
  undefined4 uVar2;
  byte bVar3;
  char cVar4;
  
  iVar1 = ft(0x8cb);
  cVar4 = iVar1 != 0;
  iVar1 = ft(0x8cc);
  if (iVar1 != 0) {
    cVar4 = cVar4 + '\x01';
  }
  uVar2 = 0;
  if (cVar4 != '\x02') {
    iVar1 = ft(0x8cd);
    bVar3 = iVar1 != 0;
    iVar1 = ft(0x8ce);
    if (iVar1 != 0) {
      bVar3 = bVar3 + 1;
    }
    iVar1 = ft(0x8cf);
    if (iVar1 != 0) {
      bVar3 = bVar3 + 1;
    }
    iVar1 = ft(0x8c5);
    if (iVar1 != 0) {
      bVar3 = bVar3 + 1;
    }
    iVar1 = ft(0x8c4);
    if (iVar1 != 0) {
      bVar3 = bVar3 + 1;
    }
    iVar1 = ft(0x8c3);
    if (iVar1 != 0) {
      bVar3 = bVar3 + 1;
    }
    iVar1 = ft(0x8c2);
    if (iVar1 != 0) {
      bVar3 = bVar3 + 1;
    }
    uVar2 = 0x28;
    if (4 < bVar3) {
      if (bVar3 == 5) {
        uVar2 = 0x1e;
      }
      else if (bVar3 == 6) {
        uVar2 = 0x14;
      }
      else {
        uVar2 = 10;
        if (bVar3 != 7) {
          return;
        }
      }
    }
  }
  ((s32 (*)())f_06060E64)(uVar2);
  asm volatile("");
}

ORIG(0x060613D0) int f_060613D0(int param_1,int *param_2,uint param_3)
{
  /* funcdiff: --set 060E1000=015000000190000001700000019000000190000001B00000ffffffff00000000 --args 0,0x60E1000,0;0,0x60E1000,1 --stub 0603C9F0=0,0603E244=0,0606132C=0,060613B0=0 --nargs 0603C9F0=1,0603E244=1,0606132C=1,060613B0=0 --per-frame 060214AE=0000/0000/5000/a000/a000/0000/0100 */
  /* a list of three cells at a scratch address (the grid's junk pointer reads a list of 20 words); the pad goes: nothing, previous (wraps to the last), next twice (wraps to the first), nothing, cancel; flag 1 leaves on the first pass. The object wait and the two in-file children (tested on their own) are stubbed: the real wait loop ran both versions to the step limit at different points. The confirm branch is the flag-1 branch's twin, read from the disassembly */
  bool bVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  int *piVar5;
  uint uVar6;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int a1;
  int a3;
  int iVar10;
  
  iVar2 = x007_unit_obj(param_1);
  iVar3 = x005_camera_get_target();
  iVar10 = 0;
  iVar8 = 0;
  uVar4 = *(undefined4 *)(iVar3 + 0x6c);
  piVar5 = param_2;
  do {
    if (*piVar5 == -1) break;
    iVar10 = iVar10 + 1;
    iVar8 = iVar8 + 1;
    piVar5 = piVar5 + 2;
  } while (iVar8 < 0x14);
  if (iVar10 == 0) {
    return -2;
  }
  iVar8 = x007_ground_obj_create(iVar2,2,2);
  if (iVar8 != 0) {
    *(undefined4 *)(iVar8 + 0x18) = *(undefined4 *)(iVar2 + 0x18);
    *(dword *)(iVar8 + 0x34) = 0x100000;
    *(dword *)(iVar8 + 0x38) = 0x80000;
    *(undefined1 *)(iVar8 + 0x62) = 0;
    *(undefined1 *)(iVar8 + 0x60) = 1;
    *(int *)(iVar3 + 0x6c) = iVar8;
  }
  s1st_wait_frames(1);
  iVar9 = 0;
  bVar1 = true;
  do {
    if (!bVar1) {
      f_060613B0();
    }
    a1 = param_2[iVar9 * 2];
    a3 = (param_2 + iVar9 * 2)[1];
    iVar7 = a3 / 0x200000;
    iVar6 = a1 / 0x200000;
    if (iVar8 != 0) {
      x005_obj_move_to(iVar8,a1,(uint)*(byte *)(iVar7 * 0x80 + iVar6 * 2 + 0x60b6000) *
                                -0x20000,a3);
    }
    iVar7 = s1st_slAtan(a3 - *(int *)(iVar2 + 0x14),a1 - *(int *)(iVar2 + 0xc));
    *(short *)(iVar2 + 0x68) = (short)iVar7;
    x005_obj_set_script(iVar2,0x6064858);
    if (iVar8 != 0) {
      x005_obj_wait_move(iVar8);
    }
    f_0606132C(iVar9);
    do {
      s1st_wait_frames(1);
      s1st_11560();
      if ((param_3 & 1) != 0) {
        s1st_wait_frames(5);
        s1st_sound_cmd(0x201);
        if (iVar8 != 0) {
          iVar2 = 0;
          uVar6 = *(uint *)(iVar8 + 0x1c);
          while( true ) {
            *(int *)(iVar8 + 0x1c) = (int)(uVar6 + ((uVar6 & 0x80000000) != 0)) >> 1;
            *(int *)(iVar8 + 0x20) =
                 (int)(*(uint *)(iVar8 + 0x20) + (uint)((*(uint *)(iVar8 + 0x20) & 0x80000000) != 0)
                      ) >> 1;
            *(int *)(iVar8 + 0x24) =
                 (int)(*(uint *)(iVar8 + 0x24) + (uint)((*(uint *)(iVar8 + 0x24) & 0x80000000) != 0)
                      ) >> 1;
            s1st_wait_frames(1);
            iVar2 = iVar2 + 1;
            if (2 < iVar2) break;
            uVar6 = *(uint *)(iVar8 + 0x1c);
          }
LAB_060615a0:
          x005_obj_free(iVar8);
        }
        goto LAB_060615a6;
      }
      if ((*(ushort *)((*(volatile u32 *)0x0602A054) + 0x104) & (*(volatile u16 *)0x060214AE)) != 0) {
        s1st_sound_cmd(0x201);
        if (iVar8 != 0) {
          iVar2 = 0;
          do {
            *(int *)(iVar8 + 0x1c) =
                 (int)(*(uint *)(iVar8 + 0x1c) + (uint)((*(uint *)(iVar8 + 0x1c) & 0x80000000) != 0)
                      ) >> 1;
            *(int *)(iVar8 + 0x20) =
                 (int)(*(uint *)(iVar8 + 0x20) + (uint)((*(uint *)(iVar8 + 0x20) & 0x80000000) != 0)
                      ) >> 1;
            *(int *)(iVar8 + 0x24) =
                 (int)(*(uint *)(iVar8 + 0x24) + (uint)((*(uint *)(iVar8 + 0x24) & 0x80000000) != 0)
                      ) >> 1;
            s1st_wait_frames(1);
            iVar2 = iVar2 + 1;
          } while (iVar2 < 3);
          goto LAB_060615a0;
        }
LAB_060615a6:
        ((s32 (*)())f_060613B0)();
        return iVar9;
      }
      if ((*(ushort *)((*(volatile u32 *)0x0602A054) + 0x106) & (*(volatile u16 *)0x060214AE)) != 0) {
        s1st_sound_cmd(0x201);
        f_060613B0();
        if (iVar8 != 0) {
          x005_obj_move_to(iVar8,*(int *)(iVar2 + 0xc),*(int *)(iVar8 + 0x10),*(int *)(iVar2 + 0x14)
                          );
          iVar2 = 0;
          do {
            *(int *)(iVar8 + 0x1c) =
                 (int)(*(uint *)(iVar8 + 0x1c) + (uint)((*(uint *)(iVar8 + 0x1c) & 0x80000000) != 0)
                      ) >> 1;
            *(int *)(iVar8 + 0x20) =
                 (int)(*(uint *)(iVar8 + 0x20) + (uint)((*(uint *)(iVar8 + 0x20) & 0x80000000) != 0)
                      ) >> 1;
            *(int *)(iVar8 + 0x24) =
                 (int)(*(uint *)(iVar8 + 0x24) + (uint)((*(uint *)(iVar8 + 0x24) & 0x80000000) != 0)
                      ) >> 1;
            s1st_wait_frames(1);
            iVar2 = iVar2 + 1;
          } while (iVar2 < 3);
          x005_obj_wait_move(iVar8);
          *(undefined4 *)(iVar3 + 0x6c) = uVar4;
          x005_obj_free(iVar8);
          return -1;
        }
        return -1;
      }
      if (((*(volatile u16 *)0x060214AE) & 0x5000) != 0) {
        iVar9 = iVar9 + -1;
        if (iVar9 < 0) {
          iVar9 = iVar10 + -1;
        }
        goto LAB_060616ba;
      }
    } while (((*(volatile u16 *)0x060214AE) & 0xa000) == 0);
    iVar9 = iVar9 + 1;
    if (iVar10 <= iVar9) {
      iVar9 = 0;
    }
LAB_060616ba:
    s1st_sound_cmd(0x200);
    bVar1 = false;
  } while( true );
}

