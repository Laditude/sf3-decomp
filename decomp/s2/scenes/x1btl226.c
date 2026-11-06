/* X1BTL226.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_09ADC ((s32 (*)())0x06009ADC)
#define s1st_15650 ((s32 (*)())0x06015650)
#define s1st_15676 ((s32 (*)())0x06015676)
#define s1st_print_str ((s32 (*)())0x0600D298)
#define x007_unit_obj ((s32 (*)())0x0605450C)
#define x007_unit_vanish ((s32 (*)())0x060545C0)
#define FUN_06070480 ((s32 (*)())0x06070480)
#define f_0605E1EC ((s32 (*)())0x0605E1EC)
#define f_0605ECDC ((s32 (*)())0x0605ECDC)
#define f_0605F184 ((s32 (*)())0x0605F184)
#define f_06061C48 ((s32 (*)())0x06061C48)
#define f_06061D74 ((s32 (*)())0x06061D74)
undefined4 f_0605E534(int param_1);
undefined4 f_0605E67C(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6,int param_7, int param_8);
void f_0605F62C(void);
void f_0605F6CC(void);
void f_0605FDE8(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
undefined4 f_06061434(short param_1);
undefined4 f_0606151C(word param_1,short param_2,short param_3);
undefined4 f_06061580(void);

ORIG(0x0605E534) undefined4 f_0605E534(int param_1)
{
  int iVar1;
  code *pcVar2;
  int a0;
  int a1;
  int unaff_r11;
  int in_pr;
  
  a1 = 0x18;
  s1st_debug_print_dec(param_1,0x18,0x18);
  a0 = 0x114;
  iVar1 = x002_flag_test(0x114);
  if (((iVar1 == 1) && (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x02')) &&
     (*(byte *)((*(volatile u32 *)0x0602A054) + 0x11f) != 1)) {
    if ((*(byte *)((*(volatile u32 *)0x0602A054) + 0x11f) & 1) == 0) {
      x002_cutscene_begin();
      iVar1 = x012_occ_build(a0,a1);
      *(undefined1 *)(iVar1 + 0x5d) = 0;
      x012_ai_return_home_ex(0x3900000,0xffa00000,0x5700000,1,in_pr,unaff_r11);
      *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8889;
      x012_occ_clear();
      f_0605ECDC();
      x012_ai_return_home_ex(0x2900000,0xffa00000,0x5d00000,1,in_pr,unaff_r11);
      *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xf334;
      x012_occ_clear();
      pcVar2 = (code *)0x605ef68;
    }
    else {
      x002_cutscene_begin();
      iVar1 = x012_occ_build(a0,a1);
      *(undefined1 *)(iVar1 + 0x5d) = 0;
      x012_ai_return_home_ex(0x3900000,0xffa00000,0x5700000,1,in_pr,unaff_r11);
      *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8889;
      x012_occ_clear();
      f_0605F184();
      x012_ai_return_home_ex(0x2900000,0xffa00000,0x5d00000,1,in_pr,unaff_r11);
      *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xf334;
      x012_occ_clear();
      pcVar2 = (code *)0x605f410;
    }
    (*pcVar2)();
    x002_cutscene_end();
  }
  return 0;
}

ORIG(0x0605E67C) undefined4 f_0605E67C(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6,int param_7, int param_8)
{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  uint a1;
  int unaff_r8;
  int unaff_r9;
  int in_pr;
  
  iVar1 = f_0605E1EC();
  if (iVar1 != 0) {
    a1 = 4;
    if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x04') {
      a1 = (uint)*(byte *)((*(volatile u32 *)0x0602A054) + 0x102);
    }
    iVar2 = x012_unit_move_to_group(param_1,a1,iVar1);
    param_2 = 0;
    x007_unit_vanish(param_1);
    if (iVar2 == 1) {
      iVar2 = x002_flag_test(0x22d);
      param_3 = iVar1;
      if (iVar2 == 0) {
        x002_flag_set(0x22d);
        param_3 = iVar1;
      }
    }
    else {
      iVar2 = x002_get_unit_record(param_1);
      *(undefined2 *)(iVar2 + 0x82) = 0;
      *(undefined1 *)(iVar2 + 0x99) = 0;
      param_3 = iVar1;
    }
  }
  iVar1 = f_06061D74();
  uVar3 = 0;
  if (iVar1 == 0) {
    iVar1 = x002_get_unit_record(0x99);
    uVar3 = 0;
    if (*(short *)(iVar1 + 0x82) == 0) {
      x002_cutscene_begin();
      x012_ai_move_and_act
                (0x99,param_2,param_3,param_4,in_pr,unaff_r9,unaff_r8,param_5,param_6,param_7,
                 param_8);
      x002_cutscene_end();
      x002_flag_set(0x901);
      uVar3 = 2;
    }
  }
  return uVar3;
}

ORIG(0x0605F62C) void f_0605F62C(void)
{
  u32 pipe_frame[10];   /* the stack locals at Ghidra's offsets */
  word wVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = x002_flag_test(0x489);
  wVar1 = 0x81;
  if (iVar2 == 1) {
    wVar1 = 0xa0;
  }
  iVar2 = x007_unit_obj((int)(short)wVar1);
  if (iVar2 != 0) {
    s1st_15676();
    s1st_09ADC((int)*(short *)(iVar2 + 8));
    s1st_slCalcPoint(0,0,0x180000,(int)((int *)((u8 *)pipe_frame + 0x0)));
    s1st_15650();
    iVar3 = x007_unit_obj(0x3d);
    if (iVar3 != 0) {
      *(int *)(iVar3 + 0xc) = *(int *)(iVar2 + 0xc) + ((int *)((u8 *)pipe_frame + 0x0))[0];
      *(int *)(iVar3 + 0x10) = *(int *)(iVar2 + 0x10) + -0x180000;
      *(int *)(iVar3 + 0x14) = *(int *)(iVar2 + 0x14) + (*(int *)((u8 *)pipe_frame + 0x8));
      *(short *)(iVar3 + 8) = *(short *)(iVar2 + 8);
    }
  }
  return;
}

ORIG(0x0605F6CC) void f_0605F6CC(void)
{
  u32 pipe_frame[10];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  
  iVar1 = x007_unit_obj(0xa0);
  if (iVar1 != 0) {
    s1st_15676();
    s1st_09ADC((int)*(short *)(iVar1 + 8));
    s1st_slCalcPoint(0,0,0x180000,(int)((int *)((u8 *)pipe_frame + 0x0)));
    s1st_15650();
    iVar2 = x007_unit_obj(0x3e);
    if (iVar2 != 0) {
      *(int *)(iVar2 + 0xc) = *(int *)(iVar1 + 0xc) + ((int *)((u8 *)pipe_frame + 0x0))[0];
      *(int *)(iVar2 + 0x10) = *(int *)(iVar1 + 0x10) + -0x180000;
      *(int *)(iVar2 + 0x14) = *(int *)(iVar1 + 0x14) + (*(int *)((u8 *)pipe_frame + 0x8));
      *(short *)(iVar2 + 8) = *(short *)(iVar1 + 8);
    }
  }
  return;
}

ORIG(0x0605FDE8) void f_0605FDE8(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  word *pwVar1;
  int iVar2;
  dword a1;
  int a2;
  int a3;
  int a0;
  short *psVar3;
  int iVar4;
  int unaff_r14;
  int in_pr;
  
  psVar3 = (short *)0x60c8000;
  iVar4 = 0;
  do {
    a0 = (int)*psVar3;
    psVar3 = psVar3 + 1;
    if (a0 == -1) {
      return;
    }
    if ((a0 != 0xa0) && (a0 != 0x81)) {
      iVar2 = x002_get_unit_record(a0);
      *(undefined1 *)(iVar2 + 0x99) = 1;
      *(undefined1 *)(iVar2 + 0x98) = 2;
      x012_ai_follow_order(0x80000,0x40000,param_3,param_4,in_pr);
      a3 = 1;
      x012_ai_return_home_ex
                (((uint)*(byte *)(iVar2 + 0x7c) * 0x20 + 0x10) * 0x10000,0,
                 ((uint)*(byte *)(iVar2 + 0x7e) * 0x20 + 0x10) * 0x10000,1,in_pr,unaff_r14);
      pwVar1 = (*(u16 *volatile *)0x0603CA80);
      (*(u16 *volatile *)0x0603CA80)[1] = 0xf778;
      *pwVar1 = 0xec00;
      x012_occ_clear();
      a2 = ((uint)*(byte *)(iVar2 + 0x7e) * 0x20 + 0x10) * 0x10000;
      x012_ai_strategy_item(a0,((uint)*(byte *)(iVar2 + 0x7c) * 0x20 + 0x10) * 0x10000,a2,a3,in_pr);
      s1st_sound_cmd(0x22f);
      a1 = 0x6065778;
      x012_path_dirs(a0,0x6065778,a2,a3,in_pr,unaff_r14);
      x012_ai_return_home(a0,a1,a2,a3,in_pr);
      FUN_06070480(a0);
      x003_msg_arg_set(a0,1);
      param_4 = 1;
      param_3 = 0x90;
      x003_msg_window(0x97c,0xa0,0x90,1);
    }
    iVar4 = iVar4 + 1;
  } while (iVar4 < 0x20);
  return;
}

ORIG(0x06061434) undefined4 f_06061434(short param_1)
{
  int iVar1;
  int iVar2;
  
  iVar2 = (int)param_1;
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) != '\x02') {
    return 0;
  }
  iVar1 = x002_get_unit_record((s16)(iVar2));
  if (*(byte *)(iVar1 + 0x98) < 0x80) {
    return 0;
  }
  if (iVar2 == 0x98) {
    iVar2 = x002_flag_test(0x214);
  }
  else {
    if (iVar2 < 0x99) {
      if (iVar2 != 0x81) {
        return 0;
      }
      iVar2 = x002_flag_test(0x489);
      if (iVar2 != 0) {
        return 0;
      }
      iVar2 = x002_flag_test(0x211);
      if (iVar2 == 0) {
        return 0;
      }
      iVar2 = x002_flag_test(0x11e);
      if (iVar2 == 0) {
        return 1;
      }
      iVar2 = s1st_text_cell_addr(10,10);
      s1st_print_str(0x606142c,iVar2);
      s1st_wait_frames(10);
      return 1;
    }
    if (iVar2 != 0xa0) {
      return 0;
    }
    iVar2 = x002_flag_test(0x489);
    if (iVar2 == 0) {
      return 0;
    }
    iVar2 = x002_flag_test(0x211);
  }
  if (iVar2 != 0) {
    return 1;
  }
  return 0;
}

ORIG(0x0606151C) undefined4 f_0606151C(word param_1,short param_2,short param_3)
{
  short sVar2;
  undefined4 uVar1;
  
  if (param_1 == 0x98) {
    sVar2 = f_06061C48(6,(s16)((int)param_2),(int)param_3);
    uVar1 = 1;
    if (sVar2 == 0) {
      uVar1 = 0;
    }
  }
  else {
    uVar1 = 1;
  }
  return uVar1;
}

ORIG(0x06061580) undefined4 f_06061580(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x518);
  if (iVar1 == 0) {
    iVar1 = x002_get_unit_record(0x9a);
    *(undefined2 *)(iVar1 + 0x82) = 0;
    *(undefined1 *)(iVar1 + 0x99) = 0;
  }
  return 1;
}

