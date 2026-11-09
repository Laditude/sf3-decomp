/* X1BTL127.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x007_unit_obj_replace ((s32 (*)())0x06054638)
#define x007_unit_vanish ((s32 (*)())0x060545C0)
#define f_0605E844 ((s32 (*)())0x0605E844)
#define f_0605E8EC ((s32 (*)())0x0605E8EC)
#define f_0605EA10 ((s32 (*)())0x0605EA10)
#define f_0605FC64 ((s32 (*)())0x0605FC64)
#define f_06060024 ((s32 (*)())0x06060024)
#define f_06060220 ((s32 (*)())0x06060220)
#define f_0606030C ((s32 (*)())0x0606030C)
undefined4 f_0605E27C(int param_1,int param_2,int param_3,int param_4);
undefined4 f_0605E6C4(void);
undefined4 f_0605E6F0(void);
int f_0605E77C(uint param_1,undefined4 param_2,int param_3,int param_4);
undefined4 f_0605E7E8(void);
undefined4 f_0605EB44(short param_1);
undefined1 f_0605ED18(short param_1);
undefined4 f_0605ED6C(void);

ORIG(0x0605E27C) undefined4 f_0605E27C(int param_1,int param_2,int param_3,int param_4)
{
  int iVar1;
  int iVar2;
  dword a1;
  uint a1_00;
  int a2;
  int in_stack_ffffffd8;
  int iStack_24;
  
  f_0606030C();
  iVar1 = x002_flag_test(0x52d);
  if ((iVar1 == 0) && (iVar1 = x002_get_unit_record(0x81), *(short *)(iVar1 + 0x82) < 1)) {
    x002_cutscene_begin();
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xb000;
    x012_cost_fill(0x1e,param_2,param_3,param_4,param_1,in_stack_ffffffd8);
    iVar1 = 2;
    x012_unit_has_held_triggers(0x81, 0x2);
    x012_cost_fill(10,iVar1,param_3,param_4,param_1,in_stack_ffffffd8);
    (*(volatile u32 *)0x06023B04) = 0x985;
    param_2 = 0x80;
    iVar1 = param_2;
    x012_e19(0x81,0x80,param_3,param_4);
    x012_cost_fill(0x14,iVar1,param_3,param_4,param_1,in_stack_ffffffd8);
    a1 = 0x606372c;
    x012_path_dirs(0x81,0x606372c,param_3,param_4,param_1,in_stack_ffffffd8);
    x012_ai_return_home(0x81,a1,param_3,param_4,param_1);
    x012_cost_fill(0x14,a1,param_3,param_4,param_1,in_stack_ffffffd8);
    iVar1 = 2;
    x012_unit_has_held_triggers(0x81, 0x2);
    x012_cost_fill(10,iVar1,param_3,param_4,param_1,in_stack_ffffffd8);
    iVar1 = param_2;
    x012_e19(0x81,0x80,param_3,param_4);
    x012_cost_fill(0x14,iVar1,param_3,param_4,param_1,in_stack_ffffffd8);
    iVar1 = 6;
    x012_e36(0x81,6);
    x012_unit_set_ai_mode(0x81,iVar1);
    x012_cost_fill(0x1e,iVar1,param_3,param_4,param_1,in_stack_ffffffd8);
    iVar1 = param_2;
    x012_e19(0x81,0x80,param_3,param_4);
    x012_cost_fill(10,iVar1,param_3,param_4,param_1,in_stack_ffffffd8);
    iVar1 = 1;
    x012_unit_has_held_triggers(0x81, 0x1);
    x012_cost_fill(10,iVar1,param_3,param_4,param_1,in_stack_ffffffd8);
    iVar1 = param_2;
    x012_e19(0x81,0x80,param_3,param_4);
    x012_cost_fill(0x1e,iVar1,param_3,param_4,param_1,in_stack_ffffffd8);
    iVar1 = param_2;
    x012_e19(0x80,0x80,param_3,param_4);
    x012_cost_fill(0x14,iVar1,param_3,param_4,param_1,in_stack_ffffffd8);
    iVar1 = 1;
    x012_unit_has_held_triggers(0x81, 0x1);
    x012_cost_fill(10,iVar1,param_3,param_4,param_1,in_stack_ffffffd8);
    iVar1 = param_2;
    x012_e19(0x81,0x80,param_3,param_4);
    x012_cost_fill(10,iVar1,param_3,param_4,param_1,in_stack_ffffffd8);
    iVar1 = 2;
    x012_unit_has_held_triggers(0x81, 0x2);
    x012_cost_fill(0xf,iVar1,param_3,param_4,param_1,in_stack_ffffffd8);
    iVar1 = 3;
    x012_unit_has_held_triggers(0x81, 0x3);
    x012_cost_fill(0x14,iVar1,param_3,param_4,param_1,in_stack_ffffffd8);
    iVar1 = 1;
    x012_unit_has_held_triggers(0x81, 0x1);
    x012_cost_fill(0x1e,iVar1,param_3,param_4,param_1,in_stack_ffffffd8);
    iVar1 = 8;
    x012_e36(0x81,8);
    x012_unit_set_ai_mode(0x81,iVar1);
    x012_cost_fill(0x1e,iVar1,param_3,param_4,param_1,in_stack_ffffffd8);
    iVar1 = param_2;
    x012_e19(0x81,0x80,param_3,param_4);
    x012_cost_fill(0x14,iVar1,param_3,param_4,param_1,in_stack_ffffffd8);
    iVar1 = param_2;
    x012_e19(0,0x80,param_3,param_4);
    x012_cost_fill(0x14,iVar1,param_3,param_4,param_1,in_stack_ffffffd8);
    iVar1 = 2;
    x012_unit_has_held_triggers(0x81, 0x2);
    x012_cost_fill(10,iVar1,param_3,param_4,param_1,in_stack_ffffffd8);
    iVar1 = param_2;
    x012_e19(0x81,0x80,param_3,param_4);
    x012_cost_fill(10,iVar1,param_3,param_4,param_1,in_stack_ffffffd8);
    iVar2 = x012_unit_path_to(0x81,iVar1,param_3,param_4,param_1,in_stack_ffffffd8);
    a2 = *(int *)(iVar2 + 0x14);
    iVar1 = x012_unit_path_to(0x81,iVar1,param_3,param_4,param_1,in_stack_ffffffd8);
    iVar2 = *(int *)(iVar1 + 0xc);
    ((s32 (*)())f_0605E844)(0x81);
    x007_unit_obj_replace(0x81,iVar2);
    iVar1 = x002_get_unit_record(0x81);
    *(undefined1 *)(iVar1 + 0x99) = 0;
    iVar1 = x002_get_unit_record(0x81);
    *(undefined1 *)(iVar1 + 0x98) = 0;
    x012_cost_fill(0x14,iVar2,a2,param_4,param_1,in_stack_ffffffd8);
    iVar1 = 1;
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xa000;
    x012_ai_strategy_magic(0x80,1,a2,param_4,param_1,in_stack_ffffffd8);
    x012_occ_clear();
    x012_cost_fill(0x1e,iVar1,a2,param_4,param_1,in_stack_ffffffd8);
    x012_e19(0x80,0x80,a2,param_4);
    x012_cost_fill(10,param_2,a2,param_4,param_1,in_stack_ffffffd8);
    x002_cutscene_end();
    x002_flag_set(0x52d);
    param_3 = a2;
  }
  f_06060220();
  iVar1 = f_0605E8EC(param_1);
  iVar2 = x002_flag_test(0x520);
  if ((iVar2 == 0) && (iVar2 = x002_flag_test(0x290), iVar2 != 0)) {
    if ((param_1 == 0x95) && (iVar1 == 0xb)) {
      x007_unit_obj_replace(0x95,param_2);
      iVar1 = x002_get_unit_record(0x95);
      *(undefined1 *)(iVar1 + 0x99) = 0;
      iVar1 = x002_get_unit_record(0x95);
      *(undefined1 *)(iVar1 + 0x98) = 0;
      x002_flag_set(0x520);
      iVar1 = 0;
      iStack_24 = in_stack_ffffffd8;
      do {
        iVar2 = x002_get_unit_record(iVar1);
        if ((*(char *)(iVar2 + 0x98) == '\x04') && (0 < *(short *)(iVar2 + 0x82))) {
          iStack_24 = iStack_24 + 1;
        }
        iVar1 = iVar1 + 1;
      } while (iVar1 < 0x3c);
    }
    else {
      iVar2 = x002_get_unit_record(0x95);
      if (0 < *(short *)(iVar2 + 0x82)) goto LAB_0605e5ee;
      x007_unit_obj_replace(0x95,param_2);
      iVar1 = x002_get_unit_record(0x95);
      *(undefined1 *)(iVar1 + 0x99) = 0;
      iVar1 = x002_get_unit_record(0x95);
      *(undefined1 *)(iVar1 + 0x98) = 0;
      iVar1 = 0;
      x002_flag_set(0x520);
      do {
        iVar2 = x002_get_unit_record(iVar1);
        if ((*(char *)(iVar2 + 0x98) == '\x04') && (0 < *(short *)(iVar2 + 0x82))) {
          iStack_24 = iStack_24 + 1;
        }
        iVar1 = iVar1 + 1;
      } while (iVar1 < 0x3c);
    }
    if (iStack_24 != 0) {
      x002_cutscene_begin();
      (*(volatile u32 *)0x06023B04) = 0x998;
      x012_e19(-1,0x80,param_3,param_4);
      x002_cutscene_end();
      f_0605EA10();
    }
  }
  else {
LAB_0605e5ee:
    if (iVar1 != 0) {
      a1_00 = 4;
      if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x04') {
        a1_00 = (uint)*(byte *)((*(volatile u32 *)0x0602A054) + 0x102);
      }
      iVar1 = x012_unit_move_to_group(param_1,a1_00,iVar1);
      x007_unit_vanish(param_1);
      if (iVar1 == 0) {
        iVar1 = x002_get_unit_record(param_1);
        *(undefined2 *)(iVar1 + 0x82) = 0;
        *(undefined1 *)(iVar1 + 0x99) = 0;
      }
      if ((param_1 == 0x95) && (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x01')) {
        s1st_sound_cmd(0x233);
        f_0605FC64(0x19a,0x2a00000,0x4620000);
        x002_flag_set(0x51f);
        x002_flag_set(0x521);
      }
    }
  }
  return 0;
}

ORIG(0x0605E6C4) undefined4 f_0605E6C4(void)
{
  x002_flag_clear(0x52d);
  x002_flag_clear(0x520);
  x002_flag_clear(0x51f);
  return 0;
}

ORIG(0x0605E6F0) undefined4 f_0605E6F0(void)
{
  x002_flag_clear(0x52d);
  x002_flag_clear(0x520);
  x002_flag_clear(0x51f);
  return 0;
}

ORIG(0x0605E77C) int f_0605E77C(uint param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  int iVar2;
  
  iVar1 = f_0605E8EC();
  if (param_1 == *(byte *)((*(volatile u32 *)0x0602A054) + 0x100)) {
    iVar2 = 0;
    if (iVar1 != 0) {
      x002_cutscene_begin();
      (*(volatile u32 *)0x06023B04) = 0x98f;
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

ORIG(0x0605E7E8) undefined4 f_0605E7E8(void)
{
  int iVar1;
  
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x01') {
    iVar1 = x002_flag_test(0x521);
    if ((iVar1 == 0) && (iVar1 = x002_flag_test(0x290), iVar1 != 0)) {
      f_0605FC64(0x19a,0x10000000,0x10000000);
    }
  }
  return 0;
}

ORIG(0x0605EB44) undefined4 f_0605EB44(short param_1)
{
  u32 pipe_frame[44];   /* the stack locals at Ghidra's offsets */
  bool bVar1;
  int iVar2;
  int iVar3;
  uint a1;
  int a0;
  
  a0 = (int)param_1;
  if (a0 == 0x96) {
    if (*(char *)((*(volatile u32 *)0x0602A054) + 0x11f) == '\x05') {
      ((short *)((u8 *)pipe_frame + 0x90))[0] = 0;
      iVar2 = x012_AI(0,(int)((short *)((u8 *)pipe_frame + 0x0)),(int)((short *)((u8 *)pipe_frame + 0x90)),0,0);
      if (iVar2 == 1) {
        bVar1 = false;
        iVar2 = 0;
        if (0 < ((short *)((u8 *)pipe_frame + 0x90))[0]) {
          do {
            iVar3 = x002_get_unit_record((int)((short *)((u8 *)pipe_frame + 0x0))[iVar2]);
            if (*(char *)(iVar3 + 0x51) == '\x05') {
              bVar1 = true;
            }
            iVar2 = (int)(short)((short)iVar2 + 1);
          } while (iVar2 < ((short *)((u8 *)pipe_frame + 0x90))[0]);
        }
        if (bVar1) {
          x012_unit_set_ai_mode(0x96,1);
        }
      }
    }
    if (*(char *)((*(volatile u32 *)0x0602A054) + 0x11f) == '\x06') {
      ((short *)((u8 *)pipe_frame + 0x90))[0] = 0;
      iVar2 = x012_AI(1,(int)((short *)((u8 *)pipe_frame + 0x0)),(int)((short *)((u8 *)pipe_frame + 0x90)),0,0);
      if (iVar2 == 1) {
        bVar1 = false;
        iVar2 = 0;
        if (0 < ((short *)((u8 *)pipe_frame + 0x90))[0]) {
          do {
            iVar3 = x002_get_unit_record((int)((short *)((u8 *)pipe_frame + 0x0))[iVar2]);
            if (*(char *)(iVar3 + 0x51) == '\x05') {
              bVar1 = true;
            }
            iVar2 = (int)(short)((short)iVar2 + 1);
          } while (iVar2 < ((short *)((u8 *)pipe_frame + 0x90))[0]);
        }
        if (bVar1) {
          x012_unit_set_ai_mode(0x96,1);
        }
      }
    }
    if (*(byte *)((*(volatile u32 *)0x0602A054) + 0x11f) < 8) {
      return 0;
    }
    iVar2 = x012_AI(3,0,0,0,0);
    if (iVar2 != 1) {
      return 0;
    }
    a1 = 2;
  }
  else {
    if (a0 != 0x97) {
      return 0;
    }
    ((short *)((u8 *)pipe_frame + 0x90))[0] = 0;
    iVar2 = x012_AI(2,(int)((short *)((u8 *)pipe_frame + 0x0)),(int)((short *)((u8 *)pipe_frame + 0x90)),0,0);
    if (iVar2 != 1) {
      return 0;
    }
    bVar1 = false;
    iVar2 = 0;
    if (0 < ((short *)((u8 *)pipe_frame + 0x90))[0]) {
      do {
        iVar3 = x002_get_unit_record((int)((short *)((u8 *)pipe_frame + 0x0))[iVar2]);
        if (*(char *)(iVar3 + 0x51) == '\x05') {
          bVar1 = true;
        }
        iVar2 = (int)(short)((short)iVar2 + 1);
      } while (iVar2 < ((short *)((u8 *)pipe_frame + 0x90))[0]);
    }
    a1 = (uint)bVar1;
    if (!bVar1) {
      return 0;
    }
  }
  x012_unit_set_ai_mode(a0,a1);
  return 0;
}

ORIG(0x0605ED18) undefined1 f_0605ED18(short param_1)
{
  int iVar1;
  undefined1 uVar2;
  
  if (param_1 == 0x96) {
    iVar1 = x002_get_unit_record(0x96);
    uVar2 = 0;
    if (0x7f < *(byte *)(iVar1 + 0x98)) {
      uVar2 = 0;
      if (1 < *(byte *)((*(volatile u32 *)0x0602A054) + 0x11f)) {
        uVar2 = 1;
      }
    }
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}

ORIG(0x0605ED6C) undefined4 f_0605ED6C(void)
{
  f_06060024(0x1db);
  return 1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
undefined4 f_0605E724(undefined4 param_1,undefined4 param_2,int param_3,int param_4);

ORIG(0x0605E724) undefined4 f_0605E724(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x205);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x98f;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x990;
  }
  x012_e19(0x3c,0x80);
  x002_cutscene_end();
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#undef f_0605E844
void f_0605E844(int param_1,int param_2,int param_3,int param_4);

ORIG(0x0605E844) void f_0605E844(int param_1,int param_2,int param_3,int param_4)
{
  int iVar1;
  int iVar2;
  int iVar3;


  
  iVar3 = 6;
  do {
    iVar1 = x012_unit_path_to(param_1,param_2,param_3,param_4);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = 0;
    do {
      x012_cost_fill(1);
      iVar1 = iVar1 + 1;
    } while (iVar1 < 2);
    iVar1 = x012_unit_path_to(param_1);
    iVar2 = 0;
    *(undefined1 *)(iVar1 + 0x5c) = 1;
    if (0 < iVar3) {
      do {
        x012_cost_fill(1);
        iVar2 = iVar2 + 1;
      } while (iVar2 < iVar3);
    }
    iVar3 = iVar3 + -1;
    iVar1 = 0;
  } while (1 < iVar3);
  do {
    iVar3 = x012_unit_path_to(param_1);
    *(undefined1 *)(iVar3 + 0x5c) = 0;
    x012_cost_fill(1);
    iVar3 = x012_unit_path_to(param_1);
    *(undefined1 *)(iVar3 + 0x5c) = 1;
    x012_cost_fill(1);
    iVar1 = iVar1 + 1;
  } while (iVar1 < 0xc);
  iVar3 = x012_unit_path_to(param_1);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  x012_cost_fill(1);
  return;
}

