/* X1BTL214.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_callbacks_reset ((s32 (*)())FN1ST(0x06010BA8))
#define s1st_dsp_release ((s32 (*)())FN1ST(0x060150F0))
#define s1st_hook_reset ((s32 (*)())FN1ST(0x06010708))
#define s1st_task_off ((s32 (*)())FN1ST(0x060150CC))
#define x007_map_reset ((s32 (*)())0x060545CC)
#define x007_unit_vanish ((s32 (*)())0x060545C0)
#define f_0605EDFC ((s32 (*)())FN(0x0605EDFC))
#define f_0605FF58 ((s32 (*)())FN(0x0605FF58))
#define f_060609B8 ((s32 (*)())FN(0x060609B8))
#define f_06061018 ((s32 (*)())FN(0x06061018))
#define f_060610BC ((s32 (*)())FN(0x060610BC))
#define f_0606113C ((s32 (*)())FN(0x0606113C))
#define f_060611D0 ((s32 (*)())FN(0x060611D0))
#define f_0606122C ((s32 (*)())FN(0x0606122C))
#define f_0606127C ((s32 (*)())FN(0x0606127C))
#define f_06061518 ((s32 (*)())FN(0x06061518))
undefined4 f_0605E1EC(void);
undefined4 f_0605E224(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
undefined4 f_0605E2B0(int param_1);
undefined4 f_0605E438(void);
undefined4 f_0605E468(void);
int f_0605E4F4(uint param_1,undefined4 param_2,int param_3,int param_4);
undefined4 f_0605E560(void);
void f_0605E6FC(void);
int f_0605ED4C(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
void f_0605F040(void);
undefined1 f_06060538(short param_1);
undefined4 f_0606066C(void);
int f_0606076C(short param_1,undefined4 param_2,undefined4 param_3);
char f_0606084C(short param_1,short param_2,short param_3,short param_4,short param_5,short param_6, int param_7,short *param_8);

ORIG(0x0605E1EC) undefined4 f_0605E1EC(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x880);
  if (iVar1 == 0) {
    f_0605E6FC();
    x002_flag_set(0x880);
  }
  return 0;
}

ORIG(0x0605E224) undefined4 f_0605E224(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x882);
  if (iVar1 == 0) {
    iVar1 = f_0606066C();
    if (iVar1 != 0) {
      ((s32 (*)())f_0605EDFC)(0x78);
    }
  }
  iVar1 = x002_flag_test(0x883);
  if (iVar1 != 0) {
    x002_flag_clear(0x883);
    x002_cutscene_begin();
    (*(volatile u32 *)0x06023B04) = 0x9a8;
    x012_e19(-1,0x80,param_3,param_4);
    x002_cutscene_end();
    ((s32 (*)())f_0605F040)(0);
  }
  return 0;
}

ORIG(0x0605E2B0) undefined4 f_0605E2B0(int param_1)
{
  char cVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  undefined1 uVar6;
  
  iVar2 = f_06061018();
  if ((iVar2 != 0) && (iVar3 = x002_flag_test(0x22d), iVar3 != 0)) {
    uVar6 = 4;
    if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x04') {
      uVar6 = *(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x102);
    }
    iVar2 = x012_unit_move_to_group((s16)((int)(short)param_1),(u8)((int)uVar6),(s16)((int)(short)iVar2));
    x007_unit_vanish(param_1);
    if ((short)iVar2 == 0) {
      iVar2 = x002_get_unit_record(param_1);
      *(undefined2 *)(iVar2 + 0x82) = 0;
      *(undefined1 *)(iVar2 + 0x99) = 0;
    }
  }
  iVar2 = f_060610BC();
  if (iVar2 == 0) {
    f_0606113C();
    x002_flag_set(0x883);
  }
  f_0606127C();
  iVar2 = 0;
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x02') {
    iVar3 = 0x80;
    do {
      iVar4 = x002_get_unit_record(iVar3);
      if ((*(char *)(iVar4 + 0x98) == '\x02') && (0 < *(short *)(iVar4 + 0x82))) {
        cVar1 = *(char *)(iVar4 + 0x97);
        if ((cVar1 != '\0') &&
           ((((cVar1 != '\x03' && (cVar1 != '\a')) && (cVar1 != '\b')) &&
            ((cVar1 != '\t' && (uVar5 = x012_unit_slot_flags(iVar3), (uVar5 & 0x40) == 0)))))) {
          iVar2 = iVar2 + 1;
        }
      }
      iVar3 = iVar3 + 1;
    } while (iVar3 < 0xbc);
    if ((iVar2 == 0) && (iVar2 = x002_flag_test(0x22d), iVar2 != 0)) {
      f_0606113C();
      x002_flag_set(0x883);
      ((s32 (*)())f_0605F040)(0);
    }
  }
  return 0;
}

ORIG(0x0605E438) undefined4 f_0605E438(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x22d);
  if (iVar1 != 0) {
    ((s32 (*)())f_0605F040)(0);
  }
  f_06061518();
  return 0;
}

ORIG(0x0605E468) undefined4 f_0605E468(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x22d);
  if (iVar1 != 0) {
    ((s32 (*)())f_0605F040)(0);
  }
  f_06061518();
  return 0;
}

ORIG(0x0605E4F4) int f_0605E4F4(uint param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  int iVar2;
  
  iVar1 = f_06061018();
  if (param_1 == *(byte *)((*(volatile u32 *)0x0602A054) + 0x100)) {
    iVar2 = 0;
    if (iVar1 != 0) {
      x002_cutscene_begin();
      (*(volatile u32 *)0x06023B04) = 0x9a3;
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

ORIG(0x0605E560) undefined4 f_0605E560(void)
{
  int iVar1;
  
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x02') {
    iVar1 = x002_flag_test(0x22d);
    if (iVar1 == 0) {
      iVar1 = x002_flag_test(0x882);
      if (iVar1 != 0) {
        f_0606122C(0x19,0x14);
        iVar1 = f_0605FF58(0x91);
        *(undefined1 *)(iVar1 + 0x5c) = 0;
        iVar1 = f_0605FF58(0x94);
        *(undefined1 *)(iVar1 + 0x5c) = 0;
        iVar1 = f_0605FF58(0x92);
        *(undefined1 *)(iVar1 + 0x5c) = 3;
        iVar1 = f_0605FF58(0x93);
        *(undefined1 *)(iVar1 + 0x5c) = 3;
      }
    }
    else {
      iVar1 = f_0605FF58(0x91);
      *(undefined1 *)(iVar1 + 0x5c) = 0;
      iVar1 = f_0605FF58(0x94);
      *(undefined1 *)(iVar1 + 0x5c) = 3;
      iVar1 = f_0605FF58(0x91);
      *(undefined1 *)(iVar1 + 0x5c) = 0;
      iVar1 = f_0605FF58(0x91);
      *(undefined1 *)(iVar1 + 0x5c) = 0;
      f_060611D0(0x19,0x14);
    }
  }
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x04') {
    (*(volatile u8 *)0x060B6A03) = 2;
    (*(volatile u8 *)0x060B8501) = 0x6a;
    (*(volatile u8 *)0x060B6A07) = 2;
    (*(volatile u8 *)0x060B8503) = 0x6a;
    (*(volatile u8 *)0x060B6A0B) = 2;
    (*(volatile u8 *)0x060B8505) = 0x6a;
    (*(volatile u8 *)0x060B6A13) = 2;
    (*(volatile u8 *)0x060B8509) = 0x6a;
    (*(volatile u8 *)0x060B6A1B) = 2;
    (*(volatile u8 *)0x060B850D) = 0x6a;
    (*(volatile u8 *)0x060B6A23) = 2;
    (*(volatile u8 *)0x060B8511) = 0x6a;
    (*(volatile u8 *)0x060B6083) = 2;
    (*(volatile u8 *)0x060B8041) = 0x6a;
    (*(volatile u8 *)0x060B6087) = 2;
    (*(volatile u8 *)0x060B8043) = 0x6a;
    (*(volatile u8 *)0x060B608B) = 2;
    (*(volatile u8 *)0x060B8045) = 0x6a;
    (*(volatile u8 *)0x060B6093) = 2;
    (*(volatile u8 *)0x060B8049) = 0x6a;
    (*(volatile u8 *)0x060B609B) = 2;
    (*(volatile u8 *)0x060B804D) = 0x6a;
    (*(volatile u8 *)0x060B60A3) = 2;
    (*(volatile u8 *)0x060B8051) = 0x6a;
  }
  return 0;
}

ORIG(0x0605E6FC) void f_0605E6FC(void)
{
  u32 pipe_frame[13];   /* the stack locals at Ghidra's offsets */
  undefined2 *puVar1;
  int iVar2;
  undefined2 *a2;
  dword dVar3;
  dword a3;
  int a1;
  int in_pr;
  int a4;
  int a5;
  int a6;
  
  /* the list X022 0x06070030 reads through r4 (the original's halfwords at r15 + 0..8: units 20 and 21, each 1, then
   * -1 ends it); it loads their files (0x40, 0x41) to 0x002D0000. 10 Nov 2026: this C computed the words but never
   * stored them, so X022 read stale stack and loaded file 0x2C instead; found when the relink first ran this C (the
   * packed build kept the original here) */
  ((s16 *)pipe_frame)[0] = 20;
  ((s16 *)pipe_frame)[1] = 1;
  ((s16 *)pipe_frame)[2] = 21;
  ((s16 *)pipe_frame)[3] = 1;
  ((s16 *)pipe_frame)[4] = -1;
  a4 = 0x140001;
  a5 = 0x150001;
  a6 = ((u32)((u32)(u16)(0xffff) << 16) | (u32)(u16)((*(undefined2 *)((u8 *)pipe_frame + 0xA))));
  x007_map_reset();
  x012_range_from_cost((int)&(*(u8 *)((u8 *)pipe_frame + 0x0)),0x2d0000);
  x022_cutscene_start(0x06061C24);
  x012_ai_return_home_ex(0x2d00000,-1,0x4d00000,0,a4,a5);
  a2 = (*(s16 *volatile *)0x0603CA80);
  a3 = 0x603ca20;
  (*(s16 *volatile *)0x0603CA80)[1] = 0xe000;
  puVar1 = (*(u16 *volatile *)0x0603CA20);
  (*(u16 *volatile *)0x0603CA20)[1] = 0xe000;
  *puVar1 = *a2;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  iVar2 = (*(volatile u32 *)0x06023AF4);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x012_cost_fill(0x1e,iVar2,(int)a2,a3,a4,a5);
  x012_e36(0x14,2);
  dVar3 = 0x4d00000;
  x012_AI(0x14,0x2900000,0x4d00000,a3,a4);
  x012_unit_slot_flags(0x14);
  x012_e36(0x14,1);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x14, 0x1);
  x012_ai_return_home(0x14,iVar2,dVar3,a3,a4);
  iVar2 = 0x6000;
  x012_unit_slot_param(0x14,0x6000);
  x012_ai_strategy_item(0x15,0x2900000,0x4d00000,a3,a4);
  x012_ai_strategy_item(0x3d,0x2900000,0x4d00000,a3,a4);
  x012_e36(0x15,2);
  x012_AI(0x15,0x2700000,0x4f00000,a3,a4);
  x012_e36(0x3d,2);
  dVar3 = 0x4b00000;
  x012_AI(0x3d,0x2700000,0x4b00000,a3,a4);
  x012_unit_slot_flags(0x3d);
  x012_e36(0x3d,1);
  x012_e36(0x15,1);
  x012_unit_slot_param(0x3d,0x4000);
  x012_unit_slot_param(0x15,0x6000);
  (*(volatile u32 *)0x06023B04) = 0x990;
  x012_cost_fill(0x1e,iVar2,dVar3,a3,a4,a5);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x3d, 0x1);
  x012_ai_return_home(0x3d,iVar2,dVar3,a3,a4);
  a1 = 0x80;
  iVar2 = a1;
  x012_e19(0x3d,0x80,dVar3,a3);
  x012_cost_fill(0x10,iVar2,dVar3,a3,a4,a5);
  iVar2 = 0x3d;
  x012_monster(0x20,0x3d,dVar3,a3,a4,a5,a6,in_pr);
  x012_cost_fill(0x18,iVar2,dVar3,a3,a4,a5);
  iVar2 = 4;
  x012_e36(0x20,4);
  x012_unit_set_ai_mode(0x20,iVar2);
  x012_e19(0x20,0x80,dVar3,a3);
  x012_unit_has_held_triggers(0x15, 0x2);
  x012_e19(0x15,0x80,dVar3,a3);
  iVar2 = 2;
  x012_unit_has_held_triggers(0x20, 0x2);
  x012_ai_return_home(0x20,iVar2,dVar3,a3,a4);
  x012_cost_fill(10,iVar2,dVar3,a3,a4,a5);
  iVar2 = -0x8000;
  x012_unit_slot_param(0x20,-0x8000);
  x012_cost_fill(0x10,iVar2,dVar3,a3,a4,a5);
  iVar2 = 4;
  x012_e36(0x20,4);
  x012_unit_set_ai_mode(0x20,iVar2);
  x012_cost_fill(0x10,iVar2,dVar3,a3,a4,a5);
  x012_e19(0x20,0x80,dVar3,a3);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x14, 0x1);
  x012_ai_return_home(0x14,iVar2,dVar3,a3,a4);
  x012_cost_fill(10,iVar2,dVar3,a3,a4,a5);
  iVar2 = 3;
  x012_e36(0x14,3);
  x012_unit_set_ai_mode(0x14,iVar2);
  x012_cost_fill(0x10,iVar2,dVar3,a3,a4,a5);
  x012_e19(0x14,0x80,dVar3,a3);
  iVar2 = 2;
  x012_unit_has_held_triggers(0x20, 0x2);
  x012_ai_return_home(0x20,iVar2,dVar3,a3,a4);
  x012_cost_fill(0x10,iVar2,dVar3,a3,a4,a5);
  x012_unit_set_trigger_mask(0x20,0x14);
  iVar2 = 0x3d;
  x012_monster(0x15,0x3d,dVar3,a3,a4,a5,a6,in_pr);
  x012_cost_fill(0x18,iVar2,dVar3,a3,a4,a5);
  x012_unit_set_trigger_mask(0x3d,0x14);
  x012_unit_set_trigger_mask(0x15,0x14);
  iVar2 = 4;
  x012_e36(0x3d,4);
  x012_unit_set_ai_mode(0x3d,iVar2);
  iVar2 = a1;
  x012_e19(0x3d,0x80,dVar3,a3);
  x012_cost_fill(10,iVar2,dVar3,a3,a4,a5);
  iVar2 = 3;
  x012_e36(0x14,3);
  x012_unit_set_ai_mode(0x14,iVar2);
  x012_cost_fill(0x10,iVar2,dVar3,a3,a4,a5);
  iVar2 = 4;
  x012_e36(0x15,4);
  x012_unit_set_ai_mode(0x15,iVar2);
  x012_e19(0x15,0x80,dVar3,a3);
  iVar2 = 3;
  x012_e36(0x14,3);
  x012_unit_set_ai_mode(0x14,iVar2);
  x012_cost_fill(0x10,iVar2,dVar3,a3,a4,a5);
  iVar2 = 2;
  x012_unit_has_held_triggers(0x20, 0x2);
  x012_ai_return_home(0x20,iVar2,dVar3,a3,a4);
  x012_cost_fill(0x10,iVar2,dVar3,a3,a4,a5);
  iVar2 = 3;
  x012_e36(0x20,3);
  x012_unit_set_ai_mode(0x20,iVar2);
  x012_cost_fill(0x10,iVar2,dVar3,a3,a4,a5);
  x012_e36(0x20,2);
  dVar3 = 0x4d00000;
  x012_AI(0x20,0x2d00000,0x4d00000,a3,a4);
  x012_unit_slot_flags(0x20);
  x012_e36(0x20,1);
  x012_e19(0x20,0x80,dVar3,a3);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x3d, 0x1);
  x012_ai_return_home(0x3d,iVar2,dVar3,a3,a4);
  x012_cost_fill(10,iVar2,dVar3,a3,a4,a5);
  iVar2 = a1;
  x012_e19(0x3d,0x80,dVar3,a3);
  x012_cost_fill(10,iVar2,dVar3,a3,a4,a5);
  iVar2 = 3;
  x012_e36(0x20,3);
  x012_unit_set_ai_mode(0x20,iVar2);
  x012_cost_fill(0x10,iVar2,dVar3,a3,a4,a5);
  x012_e19(0x20,0x80,dVar3,a3);
  x012_cost_fill(0x10,a1,dVar3,a3,a4,a5);
  iVar2 = 3;
  x012_e36(0x20,3);
  x012_unit_set_ai_mode(0x20,iVar2);
  x012_e36(0x14,3);
  x012_e36(0x15,3);
  iVar2 = 3;
  x012_e36(0x3d,3);
  x012_unit_set_ai_mode(0x3d,iVar2);
  x012_cost_fill(10,iVar2,dVar3,a3,a4,a5);
  bank_s2_file_load(0x16a,0);
  x002_scene_load_files(1);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  s1st_hook_reset();
  s1st_task_off();
  s1st_callbacks_reset();
  x002_scene_load_files(2);
  iVar2 = x002_flag_test(0x131);
  if (iVar2 != 0) {
    x002_scene_load_files(0xc);
  }
  s1st_dsp_release();
  s1st_load_wait();
  return;
}

ORIG(0x0605ED4C) int f_0605ED4C(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x9a7;
  x012_e19(-1,0x80,param_3,param_4);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605F040) void f_0605F040(void)
{
  int iVar1;
  int iVar2;
  dword a2;
  dword a3;
  int in_pr;
  int in_stack_00000000;
  
  iVar1 = x002_flag_test(0x882);
  iVar2 = 0;
  if (iVar1 != 0) {
    x002_cutscene_begin();
    x012_ai_return_home_ex(0x3100000,-1,0x2b00000,1,in_pr,in_stack_00000000);
    x012_occ_clear();
    a3 = 0x300000;
    a2 = 0x2900000;
    f_060609B8(0x3300000,0xff380000,0x2900000,0x300000,0x6666,0x3c);
    (*(volatile u32 *)0x06023B04) = 0x9a6;
    x012_e19(-1,0x80,a2,a3);
    x002_flag_clear(0x22d);
    ((s32 (*)())f_0605E560)(0);
    iVar2 = x002_cutscene_end();
  }
  return;
}

ORIG(0x06060538) undefined1 f_06060538(short param_1)
{
  int iVar1;
  int iVar2;
  
  iVar2 = (int)param_1;
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x02') {
    switch(iVar2) {
    case 0x8e:
    case 0x8f:
      iVar1 = x002_get_unit_record((s16)(iVar2));
      if (*(byte *)(iVar1 + 0x98) < 0x80) {
        return 0;
      }
      iVar1 = x002_flag_test(0x882);
      if (iVar1 == 0) {
        return 0;
      }
      iVar1 = x002_flag_test(0x114);
      if (iVar1 == 0) {
        return 0;
      }
      iVar1 = x002_get_unit_record((s16)(iVar2));
      if (*(char *)(iVar1 + 1) == '\x01') {
        return 1;
      }
      iVar2 = x002_get_unit_record((s16)(iVar2));
      *(undefined1 *)(iVar2 + 1) = 1;
    }
  }
  return 0;
}

ORIG(0x0606066C) undefined4 f_0606066C(void)
{
  u32 pipe_frame[45];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  short sVar2;
  uint uVar3;
  
  iVar1 = x002_flag_test(0x882);
  if (iVar1 == 0) {
    uVar3 = 0;
    do {
      if ((uVar3 & 1) == 0) {
        s1st_wait_frames(1);
      }
      if ((int)uVar3 < 6) {
        sVar2 = f_0606076C(uVar3,((short *)((u8 *)pipe_frame + 0x0)),((short *)((u8 *)pipe_frame + 0x94)));
        if ((sVar2 == 1) && (iVar1 = 0, 0 < ((short *)((u8 *)pipe_frame + 0x94))[0])) {
          do {
            if (((short *)((u8 *)pipe_frame + 0x0))[iVar1] == 0x1b) {
              return 1;
            }
            iVar1 = (int)(short)((short)iVar1 + 1);
          } while (iVar1 < ((short *)((u8 *)pipe_frame + 0x94))[0]);
        }
      }
      else if (uVar3 == 6) {
        sVar2 = f_0606076C(6,((short *)((u8 *)pipe_frame + 0x0)),((short *)((u8 *)pipe_frame + 0x94)));
        if ((sVar2 == 1) && (iVar1 = 0, 0 < ((short *)((u8 *)pipe_frame + 0x94))[0])) {
          do {
            if (((short *)((u8 *)pipe_frame + 0x0))[iVar1] == 0x15) {
              return 1;
            }
            if (((short *)((u8 *)pipe_frame + 0x0))[iVar1] == 0x18) {
              return 1;
            }
            iVar1 = (int)(short)((short)iVar1 + 1);
          } while (iVar1 < ((short *)((u8 *)pipe_frame + 0x94))[0]);
        }
      }
      else {
        sVar2 = f_0606076C(uVar3,((short *)((u8 *)pipe_frame + 0x0)),((short *)((u8 *)pipe_frame + 0x94)));
        if (sVar2 == 1) {
          return 1;
        }
      }
      uVar3 = (uint)(short)((short)uVar3 + 1);
    } while ((int)uVar3 < 0xb);
  }
  return 0;
}

ORIG(0x0606076C) int f_0606076C(short param_1,undefined4 param_2,undefined4 param_3)
{
  int iVar1;
  short sVar2;
  
  if (param_1 == -1) {
    iVar1 = 0;
  }
  else {
    iVar1 = param_1 * 0x12;
    if (*(char *)(iVar1 + 0x6063f98) == '\x03') {
      sVar2 = f_0606084C((int)*(short *)(((u8 *)0x06063F9A) + iVar1),
                         (int)*(short *)(((u8 *)0x06063F9C) + iVar1),
                         (int)*(short *)(((u8 *)0x06063F9E) + iVar1),
                         (int)*(short *)(((u8 *)0x06063FA0) + iVar1),
                         (int)*(short *)(((u8 *)0x06063FA2) + iVar1),
                         (int)*(short *)(((u8 *)0x06063FA4) + iVar1),param_2,param_3);
    }
    else {
      sVar2 = f_0606084C((int)*(short *)(((u8 *)0x06063F9A) + iVar1),
                         (int)*(short *)(((u8 *)0x06063F9C) + iVar1),
                         (int)*(short *)(((u8 *)0x06063F9E) + iVar1),
                         (int)*(short *)(((u8 *)0x06063FA0) + iVar1),
                         (int)*(short *)(((u8 *)0x06063FA6) + iVar1),
                         (int)*(short *)(((u8 *)0x06063FA8) + iVar1),param_2,param_3);
      if (sVar2 == 1) {
        return 1;
      }
      sVar2 = f_0606084C((int)*(short *)(((u8 *)0x06063FA2) + iVar1),
                         (int)*(short *)(((u8 *)0x06063FA4) + iVar1),
                         (int)*(short *)(((u8 *)0x06063F9E) + iVar1),
                         (int)*(short *)(((u8 *)0x06063FA0) + iVar1),
                         (int)*(short *)(((u8 *)0x06063FA6) + iVar1),
                         (int)*(short *)(((u8 *)0x06063FA8) + iVar1),param_2,param_3);
    }
    iVar1 = (int)sVar2;
  }
  return iVar1;
}

ORIG(0x0606084C) char f_0606084C(short param_1,short param_2,short param_3,short param_4,short param_5,short param_6, int param_7,short *param_8)
{
  u32 pipe_frame[54];   /* the stack locals at Ghidra's offsets */
  byte bVar1;
  char cVar2;
  short sVar4;
  int iVar3;
  char cVar5;
  short *psVar6;
  int iVar7;
  int iVar8;
  
  (*(int *)((u8 *)pipe_frame + 0xA0)) = (int)param_3;
  (*(int *)((u8 *)pipe_frame + 0xA4)) = (int)param_4;
  (*(int *)((u8 *)pipe_frame + 0xA8)) = (int)param_5;
  (*(int *)((u8 *)pipe_frame + 0xAC)) = (int)param_6;
  sVar4 = bank_s2_force_list(1,((short *)((u8 *)pipe_frame + 0x0)));
  cVar2 = '\0';
  if (param_8 == (short *)0x0) {
    iVar8 = 0;
  }
  else {
    iVar8 = (int)*param_8;
  }
  iVar7 = 0;
  if (0 < sVar4) {
    do {
      psVar6 = ((short *)((u8 *)pipe_frame + 0x0)) + iVar7;
      iVar3 = x002_get_unit_record((int)*psVar6);
      if (0 < *(short *)(iVar3 + 0x82)) {
        iVar3 = x002_get_unit_record((int)*psVar6);
        bVar1 = *(byte *)(iVar3 + 0x7c);
        iVar3 = x002_get_unit_record((int)*psVar6);
        iVar3 = x012_monster((u8)((uint)bVar1),(u8)((uint)*(byte *)(iVar3 + 0x7e)),(int)param_1,(int)param_2,
                             (*(int *)((u8 *)pipe_frame + 0xA0)),(*(int *)((u8 *)pipe_frame + 0xA4)),(*(int *)((u8 *)pipe_frame + 0xA8)),(*(int *)((u8 *)pipe_frame + 0xAC)));
        if (((short)iVar3 != 0) && (cVar2 = '\x01', param_7 != 0)) {
          *(short *)(param_7 + iVar8 * 2) = *psVar6;
          iVar8 = (int)(short)((short)iVar8 + 1);
        }
      }
      iVar7 = (int)(short)((short)iVar7 + 1);
    } while (iVar7 < sVar4);
  }
  if (param_7 != 0) {
    *param_8 = (short)iVar8;
  }
  cVar5 = '\0';
  if (cVar2 != '\0') {
    cVar5 = cVar2;
  }
  return cVar5;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define FUN_06070468 ((s32 (*)())0x06070468)
#define f_06061358 ((s32 (*)())FN(0x06061358))
undefined4 f_0605E404(void);
undefined4 f_0605E4A0(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
void f_0605EB0C(undefined4 param_1,undefined4 param_2,int param_3,int param_4);

ORIG(0x0605E404) undefined4 f_0605E404(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x881);
  if (iVar1 == 0) {
    ((s32 (*)())f_0605EB0C)();
    x002_flag_set(0x881);
  }
  return 0;
}

ORIG(0x0605E4A0) undefined4 f_0605E4A0(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  dword dVar2;
  
  iVar1 = x002_get_unit_record(0x20);
  dVar2 = 0x9a0;
  if (*(short *)(iVar1 + 0x82) < 1) {
    dVar2 = 0x9a1;
  }
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = dVar2;
  x012_e19(0x3c,0x80);
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605EB0C) void f_0605EB0C(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  dword a1;
  int a1_00;
  dword a2;


  
  f_06061358();
  bank_s2_file_load(0x173,0);
  s1st_fade_to_black(0x73,0x1e);
  s1st_fade_wait();
  x002_cutscene_begin();
  FUN_06070468();
  x012_range_from_cost(0x6061d14,0x2d0000);
  s1st_load_wait();
  x012_battle_deploy(0x6061c9c);
  iVar1 = (*(volatile u32 *)0x06023AF4);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x012_cost_fill(0x10);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xe000;
  x012_cost_fill(0x10);
  (*(volatile u32 *)0x06023B04) = 0x99a;
  iVar1 = 1;
  x012_unit_has_held_triggers(0x20, 0x1);
  x012_ai_return_home(0x20);
  iVar1 = -0x2000;
  x012_unit_slot_param(0x20, -0x2000);
  x012_cost_fill(10);
  iVar1 = 4;
  x012_e36(0x20,4);
  x012_unit_set_ai_mode(0x20);
  a1_00 = 0x80;
  iVar1 = a1_00;
  x012_e19(0x20,0x80);
  x012_cost_fill(0x10);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x3d, 0x1);
  x012_ai_return_home(0x3d);
  x012_unit_set_trigger_mask(0x3d,0x20);
  x012_unit_set_trigger_mask(0x14,0x20);
  iVar1 = 0x20;
  x012_unit_set_trigger_mask(0x15,0x20);
  x012_cost_fill(10);
  iVar1 = 4;
  x012_e36(0x3d,4);
  x012_unit_set_ai_mode(0x3d);
  x012_cost_fill(10);
  iVar1 = a1_00;
  x012_e19(0x3d,0x80);
  x012_cost_fill(0x10);
  x012_cost_fill(0x10);
  iVar1 = 3;
  x012_e36(0x15,3);
  x012_unit_set_ai_mode(0x15);
  iVar1 = a1_00;
  x012_e19(0x15,0x80);
  x012_cost_fill(0x10);
  x012_unit_set_trigger_mask(0x20,0x14);
  x012_e19(0x20,0x80);
  iVar1 = 3;
  x012_e36(0x14,3);
  x012_unit_set_ai_mode(0x14);
  x012_cost_fill(0x10);
  iVar1 = a1_00;
  x012_e19(0x14,0x80);
  x012_cost_fill(10);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x20, 0x1);
  x012_ai_return_home(0x20);
  iVar1 = 3;
  x012_e36(0x20,3);
  x012_unit_set_ai_mode(0x20);
  x012_e19(0x20,0x80);
  x012_cost_fill(10);
  iVar1 = 3;
  x012_e36(0x14,3);
  x012_unit_set_ai_mode(0x14);
  x012_cost_fill(10);
  x012_e36(0x14,2);
  a2 = 0x1b00000;
  x012_AI(0x14,0x5500000,0x1b00000);
  x012_e36(0x15,2);
  x012_AI(0x15,0x5700000,0x1b00000);
  x012_e36(0x20,2);
  x012_AI(0x20,0x5500000,0x1700000);
  x012_e36(0x3d,2);
  a1 = 0x5300000;
  x012_AI(0x3d,0x5300000,0x1b00000);
  x012_cost_fill(10);
  f_06061518();
  x002_cutscene_end();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x007_object_id_alloc ((s32 (*)())0x06054530)
#define x007_statics_place ((s32 (*)())0x06054518)
#define f_0605ED84 ((s32 (*)())FN(0x0605ED84))
#define f_06061478 ((s32 (*)())FN(0x06061478))
#define f_06061554 ((s32 (*)())FN(0x06061554))
#define f_060618D4 ((s32 (*)())FN(0x060618D4))
#undef f_0605EDFC
void f_0605EDFC(int param_1);
undefined4 f_0606061C(void);

ORIG(0x0605EDFC) void f_0605EDFC(int param_1)
{
  /* funcdiff: --stub 0607018C=0,060701D4=0,0607024C=0,06070000=0,060700E4=0,060700C0=0,06070288=0,06070150=0x060E0000,0607015C=0,06070198=0 --nargs 0607018C=3,060701D4=2,0607024C=2,06070000=1,060700E4=2,060700C0=1,06070288=0,06070150=1,0607015C=3,06070198=1 */
  /* cutscene: the X012 exports it calls are answered at once with their real argument counts, unit_path_to with a scratch address, so the grid runs the whole sequence */
  int fr[2];
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;

  iVar1 = x007_object_id_alloc();
  iVar2 = f_0605ED84(BANK_ITEM_S2(ITEM_S2_RUIN_MAP_3),&fr[0],&fr[1]);
  if (iVar2 == 0) {
    if (param_1 == 0x78) {
      return;
    }
    x002_cutscene_begin();
    (*(volatile u32 *)0x06023B04) = 0x9a9;
    iVar1 = -1;
  }
  else {
    x002_flag_set(0x882);
    x002_cutscene_begin();
    x012_list_adjacent(0x3c);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xe000;
    if (param_1 != 0x78) {
      x003_msg_arg_set(param_1,1);
      (*(volatile u32 *)0x06023B04) = 0x9a4;
      s1st_load_wait();
      x012_e19(-1,0x80);
    }
    (*(volatile u32 *)0x06023B04) = 0x9a5;
    x007_statics_place(0x6061d20,iVar1);
    x012_cost_fill(5);
    x012_ai_strategy_magic(iVar1,1);
    x012_cost_fill(0x23);
    x012_e19(iVar1,0x80);
    x012_unit_path_to_partial(iVar1,0x30000,0x10000);
    x012_AI(iVar1,0x3300000,0x2700000);
    x012_ai_approach_attack(iVar1,3);
    s1st_sound_cmd(0x22e);
    x012_unit_slot_flags(iVar1);
    x012_cost_fill(5);
    x012_ai_strategy_magic(param_1,1);
    x012_AI(iVar1,0x3300000,0x2900000);
    x012_ai_approach_attack(iVar1,3);
    s1st_sound_cmd(0x22e);
    x012_occ_clear();
    x012_unit_slot_flags(iVar1);
    x002_flag_set(0x22d);
    x012_cost_fill(10);
    s1st_sound_cmd(0x222);
    x012_cost_fill(5);
    ((s32 (*)())f_0605E560)(0);
    iVar4 = 0;
    do {
      iVar3 = x012_unit_path_to(iVar1);
      *(int *)(iVar3 + 0x1c) = *(int *)(iVar3 + 0x1c) + -0x1000;
      iVar3 = x012_unit_path_to(iVar1);
      *(int *)(iVar3 + 0x20) = *(int *)(iVar3 + 0x20) + -0x1000;
      iVar3 = x012_unit_path_to(iVar1);
      *(int *)(iVar3 + 0x24) = *(int *)(iVar3 + 0x24) + -0x1000;
      iVar3 = x012_unit_path_to(iVar1);
      *(short *)(iVar3 + 6) = *(short *)(iVar3 + 6) + 0xe000;
      s1st_wait_frames(1);
      iVar4 = iVar4 + 1;
    } while (iVar4 < 8);
    iVar1 = x012_unit_path_to(iVar1);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x012_cost_fill(0x1e);
    (*(volatile u32 *)0x06023B04) = 0x9a2;
    iVar1 = 0x3c;
  }
  x012_e19(iVar1,0x80);
  x002_cutscene_end();
  asm volatile("");
}

ORIG(0x0606061C) undefined4 f_0606061C(void)
{
  int iVar1;
  undefined1 uVar2;
  
  f_06061478();
  iVar1 = x002_get_unit_record(0x20);
  uVar2 = f_06061554();
  *(undefined1 *)(iVar1 + 0x47) = uVar2;
  f_060618D4(BANK_ITEM_S2(ITEM_S2_RUIN_MAP_3),0xffffffff);
  return 1;
}

