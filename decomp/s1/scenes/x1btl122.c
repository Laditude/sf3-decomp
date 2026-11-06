/* X1BTL122.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_callbacks_reset ((s32 (*)())0x06010BA8)
#define s1st_dsp_release ((s32 (*)())0x060150F0)
#define s1st_hook_reset ((s32 (*)())0x06010708)
#define s1st_print_hex ((s32 (*)())0x0600D2B4)
#define s1st_task_off ((s32 (*)())0x060150CC)
#define x007_map_reset ((s32 (*)())0x060545CC)
#define x007_unit_vanish ((s32 (*)())0x060545C0)
#define f_0605EBD8 ((s32 (*)())0x0605EBD8)
#define f_0605F9C8 ((s32 (*)())0x0605F9C8)
#define f_0605FA6C ((s32 (*)())0x0605FA6C)
#define f_0605FAEC ((s32 (*)())0x0605FAEC)
#define f_06060708 ((s32 (*)())0x06060708)
#define f_0606150C ((s32 (*)())0x0606150C)
#define f_06061708 ((s32 (*)())0x06061708)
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
    x012_battle_deploy();
    ((s32 (*)())f_0605EBD8)();
    x002_flag_set(0x548);
    (*(code *)0x2431250)(0x153,0);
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
      x012_ai_return_home_ex(0x4000000,0xff400000,0x4000000,1,in_pr,unaff_r9);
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
        iVar2 = (*(code *)0x2431270)(3,((short *)((u8 *)pipe_frame + 0x0)));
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
  iVar1 = (*(code *)0x2431270)(1,((short *)((u8 *)pipe_frame + 0x0)));
  if (0 < iVar1) {
    iVar2 = 0;
    do {
      iVar3 = x002_get_unit_record((int)((short *)((u8 *)pipe_frame + 0x0))[iVar2]);
      iVar2 = 0;
      do {
        iVar2 = iVar2 + 1;
        if (*(word *)(iVar3 + 0x30) == 0x1da) {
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
  f_0606150C(0x1da);
  return 1;
}

