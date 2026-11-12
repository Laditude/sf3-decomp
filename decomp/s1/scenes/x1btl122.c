/* X1BTL122.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_callbacks_reset ((s32 (*)())FN1ST(0x06010BA8))
#define s1st_dsp_release ((s32 (*)())FN1ST(0x060150F0))
#define s1st_hook_reset ((s32 (*)())FN1ST(0x06010708))
#define s1st_print_hex ((s32 (*)())FN1ST(0x0600D2B4))
#define s1st_task_off ((s32 (*)())FN1ST(0x060150CC))
#define x007_map_reset ((s32 (*)())0x060545CC)
#define x007_unit_vanish ((s32 (*)())0x060545C0)
#define f_0605EBD8 ((s32 (*)())FN(0x0605EBD8))
#define f_0605F9C8 ((s32 (*)())FN(0x0605F9C8))
#define f_0605FA6C ((s32 (*)())FN(0x0605FA6C))
#define f_0605FAEC ((s32 (*)())FN(0x0605FAEC))
#define f_06060708 ((s32 (*)())FN(0x06060708))
#define f_0606150C ((s32 (*)())FN(0x0606150C))
#define f_06061708 ((s32 (*)())FN(0x06061708))
undefined1 f_0605E258(int param_1);
undefined4 f_0605E274(void);
undefined4 f_0605E368(int param_1,int param_2);
undefined4 f_0605E4D8(int param_1);
undefined4 f_0605E920(void);
undefined4 f_0605E954(void);
int f_0605EAA0(uint param_1,undefined4 param_2,int param_3,int param_4);
undefined4 f_0605EB48(void);
undefined1 f_0605F958(void);
undefined4 f_0605FC28(short param_1);
undefined4 f_0605FE58(void);

ORIG(0x0605E258) undefined1 f_0605E258(int param_1)
{
  if ((int)0xffc7ffff < *(int *)(param_1 + 0x10)) {
    *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + -0x4000;
    return 1;
  }
  return 0;
}

ORIG(0x0605E274) undefined4 f_0605E274(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x548);
  if (iVar1 == 0) {
    x007_map_reset();
    x012_range_from_cost(0x6061b68,0x2d0000);
    x022_cutscene_start(0x06061AD8);
    ((s32 (*)())f_0605EBD8)();
    x002_flag_set(0x548);
    bank_s1_file_load(0x153,0);
    x002_scene_load_files(1);
    s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    x002_cutscene_end();
    s1st_hook_reset();
    s1st_task_off();
    s1st_callbacks_reset();
    x002_scene_load_files(2);
    iVar1 = x002_flag_test(0x131);
    if (iVar1 != 0) {
      x002_scene_load_files(0xc);
    }
    s1st_dsp_release();
    s1st_load_wait();
  }
  return 0;
}

ORIG(0x0605E368) undefined4 f_0605E368(int param_1,int param_2)
{
  byte bVar1;
  byte bVar2;
  int iVar3;
  word wVar4;
  dword a2;
  int unaff_r9;
  int a0;
  int in_pr;
  
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) != '\x04') {
    a0 = 0x291;
    iVar3 = x002_flag_test(0x291);
    if (iVar3 != 0) {
      x002_cutscene_begin();
      *(word *)((*(volatile s32 *)0x0603CA80) + 2) = 0x800;
      iVar3 = x012_occ_build(a0,param_2);
      *(undefined1 *)(iVar3 + 0x5d) = 0;
      a2 = 0x4000000;
      iVar3 = 1;
      x012_ai_return_home_ex(0x4000000,0xff400000,0x4000000,1);
      x012_occ_clear();
      (*(volatile u32 *)0x06023B04) = 0x9ba;
      x012_e19(-1,0x80,a2,iVar3);
      x002_cutscene_end();
      x002_flag_clear(0x291);
    }
    iVar3 = x002_get_unit_record(param_1);
    bVar1 = *(byte *)(iVar3 + 0x7c);
    bVar2 = *(byte *)(iVar3 + 0x7e);
    if (bVar1 < 0x16) {
      if (bVar1 < 0x14) {
        if (bVar2 < 0x23) {
          if (bVar2 < 0x1e) {
            wVar4 = 0x2800;
          }
          else {
            wVar4 = 0x4800;
          }
        }
        else {
          wVar4 = 0x6800;
        }
      }
      else if (bVar2 < 0x20) {
        wVar4 = 0x800;
      }
      else {
        wVar4 = 0x8800;
      }
    }
    else if (bVar1 < 0x18) {
      if (bVar2 < 0x20) {
        wVar4 = 0x800;
      }
      else {
        wVar4 = 0x8800;
      }
    }
    else if (bVar2 < 0x23) {
      if (bVar2 < 0x1e) {
        wVar4 = 0xe800;
      }
      else {
        wVar4 = 0xc800;
      }
    }
    else {
      wVar4 = 0xa800;
    }
    *(word *)((*(volatile s32 *)0x0603CA80) + 2) = wVar4;
  }
  return 0;
}

ORIG(0x0605E4D8) undefined4 f_0605E4D8(int param_1)
{
  u32 pipe_frame[40];   /* the stack locals at Ghidra's offsets */
  bool bVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined1 uVar7;
  short *psVar6;
  
  psVar6 = ((short *)((u8 *)pipe_frame + 0x0));
  f_06061708();
  iVar2 = x002_get_unit_record(param_1);
  iVar3 = f_06060708();
  if (iVar3 != 0) {
    iVar3 = x002_get_unit_record(0x80);
    *(undefined1 *)(iVar3 + 0x99) = 0;
  }
  uVar7 = 4;
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x04') {
    uVar7 = *(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x102);
  }
  iVar3 = f_0605F9C8(param_1);
  if (iVar3 == 4) {
    iVar4 = x012_unit_move_to_group((int)(short)param_1,(int)uVar7,4);
    x007_unit_vanish(param_1);
    if (*(short *)(iVar2 + 0x4c) == 0xe) {
      x002_flag_set(0x42d);
      x002_flag_set(0x555);
    }
    if ((short)iVar4 == 0) {
      iVar2 = x002_get_unit_record(param_1);
      *(undefined2 *)(iVar2 + 0x82) = 0;
      *(undefined1 *)(iVar2 + 0x99) = 0;
    }
  }
  if (iVar3 == 10) {
    x007_unit_vanish(param_1);
    bVar1 = false;
    if (*(short *)(iVar2 + 0x4c) == 0xe) {
      iVar4 = 0;
      iVar3 = iVar2;
      do {
        if (*(short *)(iVar3 + 0x30) != 0) {
          bVar1 = true;
        }
        iVar4 = iVar4 + 1;
        iVar3 = iVar3 + 2;
      } while (iVar4 < 4);
      if (bVar1) {
        x002_flag_set(0x554);
      }
    }
    *(undefined2 *)(iVar2 + 0x82) = 0;
    *(undefined1 *)(iVar2 + 0x99) = 0;
  }
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x04') {
    iVar2 = f_0605FA6C();
    iVar3 = x002_flag_test(0x58f);
    if (iVar3 == 0) {
      iVar3 = x002_flag_test(0x290);
      if ((iVar3 != 0) && (iVar3 = 0, iVar2 == 0)) {
        iVar2 = bank_s1_force_list(3,((short *)((u8 *)pipe_frame + 0x0)));
        iVar4 = 0;
        if (0 < iVar2) {
          do {
            iVar5 = x002_get_unit_record((int)*psVar6);
            if ((*(char *)(iVar5 + 0x98) == '\x04') && (0 < *(short *)(iVar5 + 0x82))) {
              iVar3 = iVar3 + 1;
            }
            iVar4 = iVar4 + 1;
            psVar6 = psVar6 + 1;
          } while (iVar4 < iVar2);
        }
        if (iVar3 != 0) {
          x002_flag_set(0x291);
        }
        f_0605FAEC();
        x002_flag_set(0x58f);
      }
    }
  }
  return 0;
}

ORIG(0x0605E920) undefined4 f_0605E920(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x555);
  if (iVar1 != 0) {
    x002_flag_set(0x554);
    x002_flag_set(0x58f);
  }
  return 0;
}

ORIG(0x0605E954) undefined4 f_0605E954(void)
{
  int iVar1;
  
  x002_flag_clear(0x500);
  x002_flag_clear(0x41f);
  x002_force_nibble_set(0x44,0);
  iVar1 = x002_flag_test(0x555);
  if (iVar1 != 0) {
    x002_flag_set(0x554);
    x002_flag_set(0x58f);
  }
  return 0;
}

ORIG(0x0605EAA0) int f_0605EAA0(uint param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  int iVar2;
  
  iVar1 = f_0605F9C8();
  iVar2 = 0;
  if ((param_1 == *(byte *)((*(volatile u32 *)0x0602A054) + 0x100)) && (iVar1 != 0)) {
    x002_cutscene_begin();
    (*(volatile u32 *)0x06023B04) = 0x9b9;
    x012_e19(0x3c,0x80,param_3,param_4);
    x002_cutscene_end();
    iVar2 = iVar1;
  }
  else if ((iVar1 == 10) && ((int)param_1 < 0x5a)) {
    iVar2 = 1;
    x002_cutscene_begin();
    (*(volatile u32 *)0x06023B04) = 0x9b0;
    x003_msg_arg_set(param_1,1);
    x012_e19(-1,0x80,param_3,param_4);
    x002_cutscene_end();
  }
  return iVar2;
}

ORIG(0x0605EB48) undefined4 f_0605EB48(void)
{
  (*(volatile u8 *)0x060B7041) = 2;
  (*(volatile u8 *)0x060B8820) = 0x14;
  (*(volatile u8 *)0x060B84D4) = 0;
  (*(volatile u8 *)0x060B84D5) = 0;
  (*(volatile u8 *)0x060B87D2) = 0;
  (*(volatile u8 *)0x060B8812) = 0;
  x002_flag_set(0x22d);
  return 0;
}

ORIG(0x0605F958) undefined1 f_0605F958(void)
{
  u32 pipe_frame[40];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar4 = 0;
  iVar1 = bank_s1_force_list(1,((short *)((u8 *)pipe_frame + 0x0)));
  if (0 < iVar1) {
    iVar2 = 0;
    do {
      iVar3 = x002_get_unit_record((int)((short *)((u8 *)pipe_frame + 0x0))[iVar2]);
      iVar2 = 0;
      do {
        iVar2 = iVar2 + 1;
        if (*(word *)(iVar3 + 0x30) == BANK_ITEM_S1(ITEM_S1_RUIN_MAP_5)) {
          return 1;
        }
        iVar3 = iVar3 + 2;
      } while (iVar2 < 4);
      iVar4 = iVar4 + 1;
    } while (iVar4 < iVar1);
  }
  return 0;
}

ORIG(0x0605FC28) undefined4 f_0605FC28(short param_1)
{
  u32 pipe_frame[43];   /* the stack locals at Ghidra's offsets */
  bool bVar1;
  int iVar2;
  int a0;
  
  a0 = (int)param_1;
  iVar2 = x002_flag_test(0x11e);
  if (iVar2 != 0) {
    iVar2 = s1st_text_cell_addr(10,0xf);
    s1st_print_hex(a0,iVar2);
    s1st_wait_frames(10);
  }
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x04') {
    switch(a0) {
    case 0x99:
    case 0x9a:
    case 0x9b:
      iVar2 = x002_get_unit_record(a0);
      if (*(byte *)(iVar2 + 0x98) < 0x80) {
        return 0;
      }
      if (4 < *(byte *)((*(volatile u32 *)0x0602A054) + 0x11f)) {
        return 0;
      }
      iVar2 = x012_AI(0,0,0,0,0);
      if ((short)iVar2 == 1) {
        return 1;
      }
      iVar2 = x012_AI(1,0,0,0,0);
      if ((short)iVar2 == 1) {
        return 1;
      }
      iVar2 = x012_AI(2,0,0,0,0);
      if ((short)iVar2 == 1) {
        return 1;
      }
      iVar2 = x002_flag_test(0x260);
      if (iVar2 != 0) {
        return 1;
      }
      iVar2 = x002_flag_test(0x261);
      if (iVar2 != 0) {
        return 1;
      }
      iVar2 = x002_flag_test(0x262);
      break;
    default:
      goto switchD_0605fc82_caseD_9c;
    case 0x9f:
    case 0xa0:
      iVar2 = x002_get_unit_record(a0);
      if (*(byte *)(iVar2 + 0x98) < 0x80) {
        return 0;
      }
      if (6 < *(byte *)((*(volatile u32 *)0x0602A054) + 0x11f)) {
        return 0;
      }
      iVar2 = x012_AI(6,0,0,0,0);
      if ((short)iVar2 == 1) {
        return 1;
      }
      iVar2 = x002_flag_test(0x266);
    }
    if (iVar2 != 0) {
      return 1;
    }
    return 0;
  }
  if (a0 != 0x96) {
    return 0;
  }
  iVar2 = x002_flag_test(0x500);
  if (iVar2 != 0) {
    return 0;
  }
  bVar1 = false;
  iVar2 = x002_flag_test(0x200);
  if ((iVar2 == 0) && (iVar2 = x002_flag_test(0x20a), iVar2 == 0)) {
    ((short *)((u8 *)pipe_frame + 0x90))[0] = 0;
    iVar2 = x012_AI(9,(int)((short *)((u8 *)pipe_frame + 0x0)),(int)((short *)((u8 *)pipe_frame + 0x90)),0,0);
    if ((short)iVar2 == 1) {
      iVar2 = 0;
      if (0 < ((short *)((u8 *)pipe_frame + 0x90))[0]) {
        do {
          if (((short *)((u8 *)pipe_frame + 0x0))[iVar2] == 0) {
            bVar1 = true;
          }
          iVar2 = (int)(short)((short)iVar2 + 1);
        } while (iVar2 < ((short *)((u8 *)pipe_frame + 0x90))[0]);
      }
    }
  }
  else {
    bVar1 = true;
  }
  if (bVar1) {
    return 1;
  }
switchD_0605fc82_caseD_9c:
  return 0;
}

ORIG(0x0605FE58) undefined4 f_0605FE58(void)
{
  int iVar1;
  
  iVar1 = x002_get_unit_record(0x80);
  *(undefined1 *)(iVar1 + 0x9a) = 2;
  f_0606150C(BANK_ITEM_S1(ITEM_S1_RUIN_MAP_5));
  return 1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#undef f_0605EBD8
void f_0605EBD8(int param_1,int param_2,int param_3,int param_4);
void f_0605EE0C(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
void f_0605EF98(undefined4 param_1,int param_2,int param_3,int param_4);

ORIG(0x0605EBD8) void f_0605EBD8(int param_1,int param_2,int param_3,int param_4)
{
  int iVar1;
  dword dVar2;
  dword dVar3;
  undefined2 *a3;
  int iVar4;
  int a1;




  
  (*(volatile u32 *)0x06023B04) = 0x985;
  iVar1 = x012_occ_build(param_1,param_2);
  *(undefined1 *)(iVar1 + 0x5d) = 0;
  x012_ai_follow_order(0x60000,0x30000);
  dVar2 = 0x2f00000;
  x012_ai_return_home_ex(0x2700000,0xff920000,0x2f00000,0);
  a3 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0xe000;
  *(*(u16 *volatile *)0x0603CA20) = *a3;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  iVar1 = 1;
  x012_unit_has_held_triggers(2, 0x1);
  x012_cost_fill(5);
  a1 = 0x80;
  iVar1 = a1;
  x012_e19(0x2002,0x80);
  x012_cost_fill(10);
  iVar1 = 3;
  x012_e36(3,3);
  x012_unit_set_ai_mode(3);
  x012_cost_fill(5);
  iVar1 = a1;
  x012_e19(0x2003,0x80);
  x012_cost_fill(10);
  iVar1 = a1;
  x012_e19(0x3d,0x80);
  x012_cost_fill(10);
  x012_unit_has_held_triggers(0, 0x2);
  x012_unit_has_held_triggers(1, 0x2);
  x012_unit_has_held_triggers(3, 0x2);
  iVar1 = 2;
  x012_unit_has_held_triggers(2, 0x2);
  x012_cost_fill(10);
  x012_monster(1,0);
  iVar1 = 2;
  x012_monster(3,2);
  x012_cost_fill(10);
  iVar1 = 0x2000;
  x012_unit_slot_param(0, 0x2000);
  x012_unit_slot_param(1,0x2000);
  x012_unit_slot_param(3,0x2000);
  x012_unit_slot_param(2,0x2000);
  x012_cost_fill(5);
  dVar3 = 0x3ea0000;
  dVar2 = 0xfec00000;
  iVar4 = 1;
  x012_ai_return_home_ex(0x36f0000,0xfec00000,0x3ea0000,1);
  (*(s16 *volatile *)0x0603CA80)[1] = 0;
  x012_occ_clear();
  x012_cost_fill(0x10);
  iVar1 = 4;
  x012_e36(0x3d,4);
  x012_unit_set_ai_mode(0x3d);
  iVar1 = a1;
  x012_e19(0x3d,0x80);
  x012_cost_fill(10);
  iVar1 = 3;
  x012_e36(0x3d,3);
  x012_unit_set_ai_mode(0x3d);
  iVar1 = a1;
  x012_e19(0x3d,0x80);
  x012_cost_fill(10);
  dVar3 = 0x2f00000;
  dVar2 = 0xff920000;
  iVar4 = 1;
  x012_ai_return_home_ex(0x2700000,0xff920000,0x2f00000,1);
  (*(s16 *volatile *)0x0603CA80)[1] = 0xe000;
  x012_occ_clear();
  x012_cost_fill(0x20);
  iVar1 = 1;
  x012_unit_has_held_triggers(1, 0x1);
  x012_cost_fill(10);
  iVar1 = 0;
  x012_unit_set_trigger_mask(1,0);
  x012_cost_fill(10);
  iVar1 = a1;
  x012_e19(0x2001,0x80);
  x012_cost_fill(10);
  iVar1 = 0;
  x012_monster(1,0);
  x012_cost_fill(10);
  x012_unit_slot_param(0,0x2000);
  x012_unit_slot_param(1,0x2000);
  x012_e19(0x2001,0x80);
  x012_cost_fill(10);
  return;
}

ORIG(0x0605EE0C) void f_0605EE0C(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  dword dVar1;
  int iVar2;
  dword a2;
  int a3;
  int a1;
  dword a2_00;


  
  (*(volatile u32 *)0x06023B04) = 0x98c;
  a1 = 0x80;
  iVar2 = a1;
  x012_e19(0x96,0x80,param_3,param_4);
  x012_cost_fill(10);
  iVar2 = a1;
  x012_e19(0x80,0x80);
  x012_cost_fill(10);
  x012_ai_follow_order(0x60000,0x30000);
  a2_00 = 0x3f00000;
  x012_ai_strategy_item(0x96,0x2bc0000,0x3f00000);
  a2 = 0x4100000;
  dVar1 = 0xfe700000;
  a3 = 1;
  x012_ai_return_home_ex(0x2100000,0xfe700000,0x4100000,1);
  iVar2 = (*(volatile u32 *)0x0603CA80);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  *(dword *)(iVar2 + 4) = 0xfe000000;
  x012_occ_clear();
  x012_cost_fill(10);
  x012_e36(0x96,2);
  dVar1 = 0x2300000;
  x012_AI(0x96,0x2300000,0x3f00000);
  x012_cost_fill(0x20);
  iVar2 = a1;
  x012_e19(0x96,0x80);
  x012_cost_fill(10);
  iVar2 = a1;
  x012_e19(0,0x80);
  x012_cost_fill(10);
  iVar2 = 3;
  x012_e36(0x96,3);
  x012_unit_set_ai_mode(0x96);
  x012_cost_fill(5);
  iVar2 = a1;
  x012_e19(0x96,0x80);
  x012_cost_fill(10);
  iVar2 = a1;
  x012_e19(1,0x80);
  x012_cost_fill(10);
  iVar2 = 3;
  x012_e36(0x96,3);
  x012_unit_set_ai_mode(0x96);
  x012_cost_fill(5);
  iVar2 = a1;
  x012_e19(0x96,0x80);
  x012_cost_fill(10);
  iVar2 = a1;
  x012_e19(0x80,0x80);
  x012_cost_fill(10);
  iVar2 = 4;
  x012_e36(0x96,4);
  x012_unit_set_ai_mode(0x96);
  x012_cost_fill(5);
  iVar2 = a1;
  x012_e19(0x96,0x80);
  x012_cost_fill(10);
  iVar2 = a1;
  x012_e19(0x80,0x80);
  x012_cost_fill(10);
  iVar2 = 4;
  x012_e36(0x96,4);
  x012_unit_set_ai_mode(0x96);
  x012_cost_fill(5);
  iVar2 = a1;
  x012_e19(0x96,0x80);
  x012_cost_fill(10);
  x012_e19(0x80,0x80);
  x012_cost_fill(10);
  return;
}

ORIG(0x0605EF98) void f_0605EF98(undefined4 param_1,int param_2,int param_3,int param_4)
{
  undefined2 *puVar1;
  int iVar2;
  int iVar3;
  dword dVar4;
  dword dVar5;
  int a3;

  int a1;



  
  iVar3 = 0x3d;
  iVar2 = x012_unit_path_to(0x3d,param_2,param_3,param_4);
  *(undefined4 *)(iVar2 + 0x40) = *(undefined4 *)(iVar2 + 0x10);
  (*(volatile u32 *)0x06023B04) = 0x998;
  iVar2 = x012_occ_build();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x012_ai_follow_order(0xe0000,0x70000);
  x012_ai_return_home_ex(0x2100000,0xfe700000,0x4b00000,0);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  dVar4 = 0x603ca80;
  dVar5 = 0x603ca20;
  (*(s16 *volatile *)0x0603CA80)[1] = 0x6000;
  *(dword *)(puVar1 + 2) = 0xfe000000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  s1st_sound_cmd(0x25);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  iVar2 = 1;
  x012_unit_has_held_triggers(2, 0x1);
  x012_cost_fill(5);
  iVar3 = 0x80;
  iVar2 = iVar3;
  x012_e19(2,0x80);
  x012_cost_fill(10);
  x012_e36(2,3);
  x012_e36(3,3);
  iVar2 = 3;
  x012_e36(1,3);
  x012_unit_set_ai_mode(1);
  x012_cost_fill(5);
  iVar2 = x002_get_unit_record(0x80);
  if (*(char *)(iVar2 + 0x9a) == '\x01') {
    (*(volatile u32 *)0x06023B04) = 0x999;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x99a;
  }
  x012_e19(0x3d,0x80);
  x012_cost_fill(10);
  iVar3 = -0x32;
  x012_unit_clear_status(-0x32, -0x32, -0x32);
  s1st_sound_cmd(0xfa);
  s1st_sound_cmd(0x11);
  (*(volatile u32 *)0x06023B04) = 0x99b;
  a1 = 0x80;
  iVar2 = a1;
  x012_e19(0x3f,0x80);
  x012_cost_fill(10);
  x012_unit_has_held_triggers(2, 0x1);
  x012_unit_has_held_triggers(3, 0x1);
  x012_unit_has_held_triggers(1, 0x1);
  x012_unit_has_held_triggers(0, 0x1);
  iVar2 = 3;
  x012_unit_has_held_triggers(0x3d, 0x3);
  x012_cost_fill(5);
  iVar2 = a1;
  x012_e19(0x3d,0x80);
  x012_cost_fill(10);
  x012_unit_has_held_triggers(2, 0x1);
  x012_unit_has_held_triggers(3, 0x1);
  x012_unit_has_held_triggers(1, 0x1);
  iVar2 = 1;
  x012_unit_has_held_triggers(0, 0x1);
  x012_cost_fill(5);
  iVar2 = 3;
  x012_e36(3,3);
  x012_unit_set_ai_mode(3);
  x012_cost_fill(5);
  x012_e19(3,0x80);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x3e, 0x1);
  x012_cost_fill(5);
  iVar2 = a1;
  x012_e19(0x3e,0x80);
  x012_cost_fill(10);
  iVar2 = 1;
  x012_unit_has_held_triggers(1, 0x1);
  x012_cost_fill(5);
  iVar2 = a1;
  x012_e19(1,0x80);
  x012_cost_fill(10);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x3e, 0x1);
  x012_cost_fill(5);
  iVar2 = 3;
  x012_e36(0x3e,3);
  x012_unit_set_ai_mode(0x3e);
  x012_cost_fill(5);
  iVar2 = a1;
  x012_e19(0x3e,0x80);
  x012_cost_fill(10);
  iVar2 = 0;
  x012_unit_set_trigger_mask(1,0);
  x012_cost_fill(0x14);
  iVar2 = 0x3e;
  x012_unit_set_trigger_mask(1,0x3e);
  x012_cost_fill(5);
  iVar2 = 4;
  x012_e36(1,4);
  x012_unit_set_ai_mode(1);
  x012_cost_fill(5);
  iVar2 = a1;
  x012_e19(1,0x80);
  x012_cost_fill(10);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x3e, 0x1);
  x012_cost_fill(5);
  iVar2 = a1;
  x012_e19(0x3e,0x80);
  x012_cost_fill(10);
  x012_e36(1,2);
  x012_AI(1,0x2700000,0x4900000);
  dVar5 = 0x4f00000;
  dVar4 = 0xfe700000;
  a3 = 1;
  x012_ai_return_home_ex(0x2500000,0xfe700000,0x4f00000,1);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x8000;
  x012_cost_fill(0x14);
  dVar5 = 0x4300000;
  x012_ai_strategy_item(0x3f,0x2100000,0x4300000);
  dVar4 = 0x60619c4;
  x012_path_dirs(0x3f,0x60619c4);
  x012_ai_return_home(0x3f);
  x012_cost_fill(5);
  iVar2 = 1;
  x012_unit_has_held_triggers(0, 0x1);
  x012_cost_fill(5);
  iVar2 = a1;
  x012_e19(0,0x80);
  x012_cost_fill(10);
  iVar2 = 1;
  x012_unit_has_held_triggers(1, 0x1);
  x012_cost_fill(5);
  iVar2 = x012_unit_path_to(1);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x012_e36(1,2);
  dVar4 = 0x4900000;
  x012_AI(1,0x2900000,0x4900000);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x3e, 0x1);
  x012_cost_fill(5);
  iVar2 = 2;
  x012_ai_approach_attack(0x3e,2);
  iVar2 = x012_unit_path_to(0x3e);
  dVar4 = 0x2300000;
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x012_AI(0x3e,0x2300000,0x4300000);
  x012_tile_is_free(1);
  dVar5 = 0x4700000;
  dVar4 = 0x2300000;
  x012_ai_strategy_item(0x40,0x2300000,0x4700000);
  iVar2 = x012_unit_path_to(0x40);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 2;
  iVar2 = x012_unit_path_to(0x40);
  dVar4 = 0x6061768;
  *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) | 0x40;
  x012_path_dirs(0x40,0x6061768);
  s1st_sound_cmd(0x21e);
  x012_cost_fill(0x14);
  iVar3 = 1;
  x012_unit_has_held_triggers(0x3f, 0x1);
  x012_cost_fill(5);
  iVar2 = x012_unit_path_to(1);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  iVar2 = x012_unit_path_to(0x3e);
  iVar3 = 0x3e;
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  x012_monster(0x3f,0x3e);
  x012_cost_fill(5);
  iVar2 = a1;
  x012_e19(0x3f,0x80);
  x012_cost_fill(10);
  iVar2 = 3;
  x012_e36(0x3e,3);
  x012_unit_set_ai_mode(0x3e);
  x012_cost_fill(5);
  iVar2 = a1;
  x012_e19(0x3e,0x80);
  x012_cost_fill(10);
  iVar2 = 3;
  x012_e36(0x3f,3);
  x012_unit_set_ai_mode(0x3f);
  x012_cost_fill(5);
  iVar2 = a1;
  x012_e19(0x3f,0x80);
  x012_cost_fill(10);
  iVar2 = 3;
  x012_e36(0x3e,3);
  x012_unit_set_ai_mode(0x3e);
  x012_cost_fill(5);
  iVar2 = 0x3d;
  x012_unit_set_trigger_mask(0x3f,0x3d);
  x012_cost_fill(5);
  iVar2 = a1;
  x012_e19(0x3f,0x80);
  x012_cost_fill(10);
  dVar4 = 0x606191c;
  x012_path_dirs(0x3f,0x606191c);
  x012_cost_fill(10);
  x012_unit_has_held_triggers(0, 0x1);
  x012_unit_has_held_triggers(3, 0x1);
  x012_unit_has_held_triggers(2, 0x1);
  iVar2 = 1;
  x012_unit_has_held_triggers(1, 0x1);
  x012_ai_return_home(0x3f);
  x012_cost_fill(10);
  dVar4 = 0x4500000;
  x012_AI(0x3f,0x2100000,0x4500000);
  x012_monster(3,2);
  iVar2 = 1;
  x012_monster(0,1);
  x012_unit_slot_flags(0x3f);
  x012_cost_fill(10);
  dVar4 = 0x4700000;
  x012_AI(0x3f,0x2300000,0x4700000);
  iVar2 = -0x6000;
  x012_unit_slot_param(0, -0x6000);
  x012_unit_slot_param(1, -0x4000);
  x012_unit_slot_param(3,-0x6000);
  x012_unit_slot_param(2,-0x6000);
  x012_cost_fill(10);
  iVar2 = 1;
  x012_unit_has_held_triggers(1, 0x1);
  x012_cost_fill(5);
  x012_e36(1,2);
  dVar5 = 0x4900000;
  dVar4 = 0x2700000;
  x012_AI(1,0x2700000,0x4900000);
  x012_cost_fill(10);
  iVar2 = 1;
  x012_unit_set_trigger_mask(0x3e,1);
  x012_cost_fill(5);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x3e, 0x1);
  x012_cost_fill(5);
  iVar2 = a1;
  x012_e19(0x3e,0x80);
  x012_cost_fill(10);
  x012_tile_is_free(1);
  dVar4 = 0x4900000;
  x012_ai_strategy_item(0x40,0x2700000,0x4900000);
  x012_path_dirs(0x40,0x6061768);
  s1st_sound_cmd(0x21e);
  iVar2 = 2;
  x012_ai_approach_attack(1,2);
  iVar2 = x012_unit_path_to(1);
  dVar4 = 0x2b00000;
  dVar5 = 0x4900000;
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x012_AI(1,0x2b00000,0x4900000);
  x012_cost_fill(0x14);
  iVar2 = a1;
  x012_e19(0x3e,0x80);
  x012_cost_fill(10);
  iVar2 = 3;
  x012_e36(0x3f,3);
  x012_unit_set_ai_mode(0x3f);
  x012_cost_fill(5);
  iVar2 = a1;
  x012_e19(0x3f,0x80);
  x012_cost_fill(10);
  iVar2 = 0x3e;
  x012_unit_set_trigger_mask(0x3f,0x3e);
  x012_cost_fill(10);
  iVar2 = 0x3d;
  x012_unit_set_trigger_mask(0x3f,0x3d);
  x012_cost_fill(10);
  iVar2 = 1;
  bank_s1_x022_obj_lit(0x3d, 0x1, 0x4900000, 0x1);
  x012_cost_fill(0x14);
  dVar4 = 0x606191c;
  x012_path_dirs(0x3d,0x606191c);
  x012_cost_fill(0x1e);
  x012_unit_set_trigger_mask(0x3f,0x3e);
  iVar2 = a1;
  x012_e19(0x3f,0x80);
  x012_cost_fill(10);
  iVar2 = 3;
  x012_e36(0x3e,3);
  x012_unit_set_ai_mode(0x3e);
  x012_cost_fill(5);
  iVar2 = 3;
  x012_e36(0x3f,3);
  x012_unit_set_ai_mode(0x3f);
  x012_cost_fill(5);
  iVar2 = 0x3d;
  x012_unit_set_trigger_mask(0x3f,0x3d);
  x012_cost_fill(5);
  dVar4 = 0x6061794;
  x012_path_dirs(0x3d,0x6061794);
  x012_cost_fill(0x32);
  dVar4 = 0x6061828;
  x012_path_dirs(0x3f,0x6061828);
  x012_ai_return_home(0x3f);
  x012_unit_clear_status(0, 0x0, 0x0);
  dVar5 = 0x10000000;
  x012_ai_strategy_item(0x3f,0x10000000,0x10000000);
  dVar4 = dVar5;
  x012_ai_strategy_item(0x3d,0x10000000,0x10000000);
  s1st_sound_cmd(0xf0);
  x012_cost_fill(0x14);
  s1st_sound_cmd(0xf9);
  iVar2 = 1;
  x012_unit_has_held_triggers(2, 0x1);
  x012_cost_fill(5);
  iVar2 = a1;
  x012_e19(2,0x80);
  x012_cost_fill(10);
  iVar2 = 2;
  x012_unit_set_trigger_mask(0x3e,2);
  x012_cost_fill(5);
  iVar2 = 4;
  x012_e36(0x3e,4);
  x012_unit_set_ai_mode(0x3e);
  x012_cost_fill(5);
  iVar2 = a1;
  x012_e19(0x3e,0x80);
  x012_cost_fill(10);
  x012_unit_has_held_triggers(0, 0x1);
  x012_e36(1,2);
  dVar4 = 0x4900000;
  x012_AI(1,0x2900000,0x4900000);
  x012_unit_slot_flags(1);
  x012_e36(1,1);
  iVar2 = 1;
  x012_monster(0,1);
  x012_cost_fill(5);
  iVar2 = a1;
  x012_e19(0,0x80);
  x012_cost_fill(10);
  x012_e36(0x3e,2);
  dVar4 = 0x4700000;
  x012_AI(0x3e,0x2300000,0x4700000);
  x012_unit_slot_flags(0x3e);
  x012_e36(0x3e,1);
  iVar2 = 0x3e;
  x012_unit_set_trigger_mask(0,0x3e);
  x012_cost_fill(5);
  iVar2 = 3;
  x012_e36(0x3e,3);
  x012_unit_set_ai_mode(0x3e);
  x012_cost_fill(5);
  x012_e19(0x3e,0x80);
  x012_cost_fill(10);
  x012_e36(0x3e,2);
  dVar5 = 0x4100000;
  dVar4 = dVar5;
  x012_AI(0x3e,0x2300000,0x4100000);
  x012_monster(0,1);
  iVar2 = 2;
  x012_monster(3,2);
  x012_cost_fill(5);
  x012_e36(0,3);
  x012_e36(3,3);
  x012_e36(1,3);
  iVar2 = 3;
  x012_e36(2,3);
  x012_unit_set_ai_mode(2);
  x012_AI(2,0x2700000,0x4b00000);
  x012_AI(3,0x2700000,0x4b00000);
  x012_AI(1,0x2700000,0x4b00000);
  x012_unit_slot_flags(1);
  x012_ai_strategy_item(1,0x10000000,0x10000000);
  x012_unit_slot_flags(2);
  x012_ai_strategy_item(2,0x10000000,0x10000000);
  x012_unit_slot_flags(3);
  x012_ai_strategy_item(3,0x10000000,0x10000000);
  x012_e36(0,2);
  x012_AI(0,0x2300000,0x4700000);
  x012_unit_slot_flags(0x3e);
  x012_e36(0x3e,2);
  x012_AI(0x3e,0x2440000,0x4100000);
  x012_unit_slot_flags(0x3e);
  x012_e36(0x3e,1);
  x012_ai_strategy_item(0x3e,0x10000000,0x10000000);
  x012_unit_slot_flags(0);
  x012_e36(0,2);
  x012_AI(0,0x2300000,0x4100000);
  x012_ai_follow_order(0x20000,0x10000);
  dVar5 = 0x3e00000;
  iVar2 = 1;
  dVar4 = dVar5;
  x012_ai_return_home_ex(0x2c10000,0xfe700000,0x3e00000,1);
  x012_cell_taken(0xc0000000,0x32);
  x012_unit_slot_flags(0);
  x012_e36(0,2);
  x012_AI(0,0x2440000,0x4100000);
  x012_unit_slot_flags(0);
  x012_e36(0,1);
  x012_ai_strategy_item(0,0x10000000,0x10000000);
  iVar3 = 1;
  dVar4 = dVar5;
  x012_ai_return_home_ex(0x2c10000,0xfe0c0000,0x3e00000,1);
  iVar2 = 0x32;
  x012_cell_taken(0xe0000000,0x32);
  x012_cost_fill(0x32);
  iVar3 = 1;
  x012_ai_return_home_ex(0x2c10000,0xfda80000,0x3e00000,1);
  iVar2 = 0x32;
  x012_cell_taken(0,0x32);
  x012_cost_fill(0x32);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x007_unit_obj_slot ((s32 (*)())0x0605453C)
#define FUN_06070468 ((s32 (*)())0x06070468)
void f_0605E6A8(void);
undefined4 f_0605E870(void);
undefined4 f_0605E9B4(void);
bool f_0605EB94(int param_1);

ORIG(0x0605E6A8) void f_0605E6A8(void)
{
  /* funcdiff: --stub 06070150=0x060E0000,060701B0=0,060701A4=0,060701BC=0,0607006C=0,060700E4=0,06070000=0 --nargs 06070150=1,060701B0=2,060701A4=3,060701BC=1,0607006C=1,060700E4=2,06070000=1 --steps 2000000 */
  int i;
  undefined4 *puVar1;

  x002_cutscene_begin();
  bank_s1_file_load_wait(0x43c,0x2d0000);
  x005_sprite_register_sheet(0x2d0000);
  s1st_load_wait();
  x022_actors_add(0x6061b78);
  (*(volatile u32 *)0x06023B04) = 0x9b1;
  x022_say(0x11,0x80);
  x022_say(0x11,0x80);
  x022_actor_set_pos(0x3d,0x3f00000,0x900000);
  i = 0;
  do {
    x002_flag_set(0x300);
    x022_wait(8 - i);
    x002_flag_clear(0x300);
    x022_wait(8 - i);
    i = i + 1;
  } while (i < 8);
  x002_flag_set(0x300);
  x022_wait(10);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_wait(5);
  x022_say(0x11,0x80);
  x022_wait(10);
  bank_s1_x022_join(0x11, 0x1);
  x022_wait(10);
  x022_say(0x11,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_wait(10);
  x022_actor_set_anim(0x3d,5);
  x022_wait(0x14);
  s1st_sound_cmd(0x24b);
  x022_actor_set_pos(0x3e,0x3f00000,0x900000);
  x022_actor_set_anim(0x3e,1);
  x022_wait(5);
  x022_actor_set_pos(0x3d,0x10000000,0x10000000);
  x022_actor_wait_anim(0x3e);
  x022_actor_set_pos(0x3e,0x10000000,0x10000000);
  x002_flag_set(0x41f);
  x005_obj_free(x022_actor_get(0x3d));
  puVar1 = (undefined4 *)x007_unit_obj_slot(0x3d);
  *puVar1 = 0;
  x005_obj_free(x022_actor_get(0x3e));
  puVar1 = (undefined4 *)x007_unit_obj_slot(0x3e);
  *puVar1 = 0;
  x005_sprite_register_sheet(0x210000);
  x002_scene_load_files(99);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E870) undefined4 f_0605E870(void)
{
  /* funcdiff: --stub 06070060=0,06070030=0,06070468=0,0605EF98=0 --nargs 06070468=0,0605EF98=0,06070060=1,06070030=2 */
  bank_s1_file_load(0x15c,0);
  s1st_fade_to_black(0x73,0x1e);
  s1st_fade_wait();
  x002_cutscene_begin();
  FUN_06070468();
  x022_load_char_sprites(0x6061c98,0x2d0000);
  bank_s1_file_load_wait(0x43b,0x210000);
  x005_sprite_register_sheet(0x210000);
  x002_flag_set(0x131);
  x022_cutscene_start(0x6061bc0);
  ((s32 (*)())f_0605EF98)();
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E9B4) undefined4 f_0605E9B4(void)
{
  /* funcdiff: --stub 060700E4=0 --nargs 060700E4=2 */
  x002_cutscene_begin();
  if (*(char *)(x002_get_unit_record(0x80) + 0x9a) == 1) {
    (*(volatile u32 *)0x06023B04) = 0x9b8;
  }
  else if (x002_flag_test(0x58f) || x002_flag_test(0x200) || x002_flag_test(0x205) ||
           x002_flag_test(0x206) || x002_flag_test(0x207) || x002_flag_test(0x209) ||
           x002_flag_test(0x20a)) {
    (*(volatile u32 *)0x06023B04) = 0x9b7;
    x003_msg_arg_set(BANK_ITEM_S1(ITEM_S1_ELBESEM_ORB_BOUND),2);
  }
  else if (x002_flag_test(0x290)) {
    (*(volatile u32 *)0x06023B04) = 0x9b5;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9b6;
  }
  x022_say(0x3c,0x80);
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605EB94) bool f_0605EB94(int param_1)
{
  /* funcdiff: --stub 0605EE0C=0 --nargs 0605EE0C=0 */
  if (param_1 == 1) {
    x002_cutscene_begin();
    ((s32 (*)())f_0605EE0C)();
    x002_cutscene_end();
    x002_flag_set(0x500);
    return 1;
  }
  return 0;
}

