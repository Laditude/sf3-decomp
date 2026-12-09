/* X1BTL226.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#include "rogan_joins.h"    /* OPT_ROGAN_JOINS: ROGAN_ABSENT (the joined flag hides him as flag 0x518 clear does) */

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_09ADC ((s32 (*)())0x06009ADC)
#define s1st_15650 ((s32 (*)())0x06015650)
#define s1st_15676 ((s32 (*)())0x06015676)
#define s1st_print_str ((s32 (*)())FN1ST(0x0600D298))
#define x007_unit_obj ((s32 (*)())0x0605450C)
#define x007_unit_vanish ((s32 (*)())0x060545C0)
#define FUN_06070480 ((s32 (*)())0x06070480)
#define f_0605E1EC ((s32 (*)())FN(0x0605E1EC))
#define f_0605ECDC ((s32 (*)())FN(0x0605ECDC))
#define f_0605F184 ((s32 (*)())FN(0x0605F184))
#define f_06061C48 ((s32 (*)())FN(0x06061C48))
#define f_06061D74 ((s32 (*)())FN(0x06061D74))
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
      x012_ai_return_home_ex(0x3900000,0xffa00000,0x5700000,1);
      *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8889;
      x012_occ_clear();
      f_0605ECDC();
      x012_ai_return_home_ex(0x2900000,0xffa00000,0x5d00000,1);
      *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xf334;
      x012_occ_clear();
      pcVar2 = (code *)FN(0x0605EF68);
    }
    else {
      x002_cutscene_begin();
      iVar1 = x012_occ_build(a0,a1);
      *(undefined1 *)(iVar1 + 0x5d) = 0;
      x012_ai_return_home_ex(0x3900000,0xffa00000,0x5700000,1);
      *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8889;
      x012_occ_clear();
      f_0605F184();
      x012_ai_return_home_ex(0x2900000,0xffa00000,0x5d00000,1);
      *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xf334;
      x012_occ_clear();
      pcVar2 = (code *)FN(0x0605F410);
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
      x012_ai_follow_order(0x80000,0x40000,param_3,param_4);
      a3 = 1;
      x012_ai_return_home_ex
                (((uint)*(byte *)(iVar2 + 0x7c) * 0x20 + 0x10) * 0x10000,0,
                 ((uint)*(byte *)(iVar2 + 0x7e) * 0x20 + 0x10) * 0x10000,1,in_pr,unaff_r14);
      pwVar1 = (*(u16 *volatile *)0x0603CA80);
      (*(u16 *volatile *)0x0603CA80)[1] = 0xf778;
      *pwVar1 = 0xec00;
      x012_occ_clear();
      a2 = ((uint)*(byte *)(iVar2 + 0x7e) * 0x20 + 0x10) * 0x10000;
      x012_ai_strategy_item(a0,((uint)*(byte *)(iVar2 + 0x7c) * 0x20 + 0x10) * 0x10000,a2,a3);
      s1st_sound_cmd(0x22f);
      a1 = 0x6065778;
      x012_path_dirs(a0,0x6065778,a2,a3);
      x012_ai_return_home(a0,a1,a2,a3);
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
  ROGAN_ABSENT(iVar1);
  if (iVar1 == 0) {
    iVar1 = x002_get_unit_record(0x9a);
    *(undefined2 *)(iVar1 + 0x82) = 0;
    *(undefined1 *)(iVar1 + 0x99) = 0;
  }
  return 1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x005_camera_shake ((s32 (*)())0x0603CAB0)
#define x006_invalidate_stream ((s32 (*)())0x06043DC0)
#define x006_rebuild_blocks ((s32 (*)())0x06043DB4)
#define x006_request_refresh ((s32 (*)())0x06043D48)
#define f_0605EBC8 ((s32 (*)())FN(0x0605EBC8))
#define f_0605EC4C ((s32 (*)())FN(0x0605EC4C))
#define f_06060130 ((s32 (*)())FN(0x06060130))
#define f_06060E98 ((s32 (*)())FN(0x06060E98))
#undef f_0605ECDC
#undef f_0605F184
undefined4 f_0605E774(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
undefined4 f_0605E7E0(void);
void f_0605ECDC(void);
void f_0605EF68(void);
void f_0605F184(void);
void f_0605F410(int param_1,int param_2,int param_3,int param_4);
void f_0605FF28(void);

ORIG(0x0605E774) undefined4 f_0605E774(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  u32 v = 0x9ac;

  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x489);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = v;
  }
  else {
    (*(volatile u32 *)0x06023B04) = v + 1;
  }
  x012_e19(0x3c,0x80);
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E7E0) undefined4 f_0605E7E0(void)
{
  int iVar1;
  code *pcVar2;
  undefined1 *puVar3;
  undefined1 uVar4;
  
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x02') {
    if (((*(byte *)((*(volatile u32 *)0x0602A054) + 0x11f) & 1) == 0) && (*(byte *)((*(volatile u32 *)0x0602A054) + 0x11f) != 0)) {
      pcVar2 = (code *)FN(0x0605E920);
    }
    else {
      pcVar2 = (code *)FN(0x0605EA74);
    }
    (*pcVar2)();
    iVar1 = x002_flag_test(0x489);
    if (iVar1 == 1) {
      iVar1 = x002_flag_test(0x37f);
      if (iVar1 == 1) {
        (*(volatile u8 *)0x060B7C29) = 0;
        (*(volatile u8 *)0x060B7BA9) = 0;
        (*(volatile u8 *)0x060B7BAB) = 0;
        (*(volatile u8 *)0x060B7B29) = 0;
        (*(volatile u8 *)0x060B7B2B) = 0;
        iVar1 = f_06060E98(0x15a);
        *(undefined1 *)(iVar1 + 0x5c) = 3;
        iVar1 = f_06060E98(0x15a);
        *(dword *)(iVar1 + 0x10) = 0xffa00000;
        return 0;
      }
    }
    else {
      (*(volatile u8 *)0x060B7C29) = 0xd;
      (*(volatile u8 *)0x060B8E14) = 0x61;
    }
    iVar1 = f_06060E98(0x15a);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    return 0;
  }
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) != '\x04') {
    return 0;
  }
  iVar1 = x002_flag_test(0x37f);
  if (iVar1 == 1) {
    iVar1 = x002_flag_test(0x489);
    uVar4 = 0;
    if (iVar1 == 1) {
      (*(volatile u8 *)0x060B610D) = 0;
      puVar3 = &(*(volatile u8 *)0x060B610F);
      goto LAB_0605e8ae;
    }
  }
  (*(volatile u8 *)0x060B610D) = 0xd;
  (*(volatile u8 *)0x060B610F) = 0xd;
  uVar4 = 0x61;
  (*(volatile u8 *)0x060B8086) = 0x61;
  puVar3 = (undefined1 *)0x60b8087;
LAB_0605e8ae:
  *puVar3 = uVar4;
  return 0;
}

ORIG(0x0605ECDC) void f_0605ECDC(void)
{
  /* funcdiff: --stub 06070000=0 --nargs 06070000=1 */  /* cutscene waits (the cost_fill wait export) answered at once so the whole sequence runs; the wait reads r4 only */
  short sVar1;
  int iVar2;
  short *psVar3;
  int iVar4;
  int iVar5;
  int a2;

  int iVar6;


  
  a2 = 0;
  x012_unit_clear_status(0x40, 0x10, 0x0);
  s1st_sound_cmd(0x21f);
  iVar4 = 8;
  x005_camera_shake(0x20000,8);
  x012_cost_fill(0x10,iVar4);
  iVar5 = 8;
  x005_camera_shake(0x30000,8);
  x012_cost_fill(0x10,iVar5);
  sVar1 = (*(volatile s16 *)0x0606283A);
  psVar3 = (short *)0x606271c;
  iVar4 = 0;
  do {
    if (*psVar3 == -1) break;
    *psVar3 = sVar1;
    iVar4 = iVar4 + 1;
    psVar3 = psVar3 + 3;
  } while (iVar4 < 0xc);
  sVar1 = (*(volatile s16 *)0x0606283C);
  psVar3 = (short *)0x6062752;
  iVar4 = 0;
  do {
    if (*psVar3 == -1) break;
    *psVar3 = sVar1;
    iVar4 = iVar4 + 1;
    psVar3 = psVar3 + 3;
  } while (iVar4 < 0xc);
  sVar1 = (*(volatile s16 *)0x0606283E);
  iVar6 = 0xb;
  psVar3 = (short *)0x6062770;
  iVar4 = 0;
  do {
    if (*psVar3 == -1) break;
    *psVar3 = sVar1;
    iVar4 = iVar4 + 1;
    psVar3 = psVar3 + 3;
  } while (iVar4 < 0xc);
  f_0605EBC8();
  f_06060130(0x606271c);
  f_06060130(0x6062752);
  f_06060130(0x6062770);
  x006_request_refresh(4);
  iVar4 = 0;
  x006_invalidate_stream();
  x006_rebuild_blocks();
  f_0605EC4C();
  do {
    iVar2 = f_06060E98((int)*(short *)(iVar4 * 2 + 0x6062812));
    *(undefined1 *)(iVar2 + 0x5c) = 0;
    iVar2 = f_06060E98((int)*(short *)(iVar4 * 2 + 0x606281c));
    *(undefined1 *)(iVar2 + 0x5c) = 3;
    iVar4 = iVar4 + 1;
  } while (iVar4 < 3);
  x012_cost_fill(0x18);
  sVar1 = (*(volatile s16 *)0x06062844);
  psVar3 = (short *)0x606271c;
  iVar4 = 0;
  do {
    if (*psVar3 == -1) break;
    *psVar3 = sVar1;
    iVar4 = iVar4 + 1;
    psVar3 = psVar3 + 3;
  } while (iVar4 < 0xc);
  sVar1 = (*(volatile s16 *)0x06062846);
  psVar3 = (short *)0x6062752;
  iVar4 = 0;
  do {
    if (*psVar3 == -1) break;
    *psVar3 = sVar1;
    iVar4 = iVar4 + 1;
    psVar3 = psVar3 + 3;
  } while (iVar4 < 0xc);
  sVar1 = (*(volatile s16 *)0x06062848);
  iVar6 = 0xb;
  psVar3 = (short *)0x6062770;
  iVar4 = 0;
  do {
    if (*psVar3 == -1) break;
    *psVar3 = sVar1;
    iVar4 = iVar4 + 1;
    psVar3 = psVar3 + 3;
  } while (iVar4 < 0xc);
  f_0605EBC8();
  f_06060130(0x606271c);
  f_06060130(0x6062752);
  f_06060130(0x6062770);
  x006_request_refresh(4);
  x006_invalidate_stream();
  iVar4 = 0;
  x006_rebuild_blocks();
  f_0605EC4C();
  do {
    iVar2 = f_06060E98((int)*(short *)(iVar4 * 2 + 0x606281c));
    *(undefined1 *)(iVar2 + 0x5c) = 0;
    iVar2 = f_06060E98((int)*(short *)(iVar4 * 2 + 0x6062826));
    *(undefined1 *)(iVar2 + 0x5c) = 3;
    iVar4 = iVar4 + 1;
  } while (2 >= iVar4);
  x012_cost_fill((uint)(2 < iVar4));
  s1st_sound_cmd(0x233);
  x012_cost_fill(0x17);
  iVar4 = 8;
  x005_camera_shake(0x20000,8);
  s1st_sound_cmd(0x220);
  x012_cost_fill(0x10,iVar4);
  iVar5 = 0;
  x012_unit_clear_status(0, 0x0, 0x0);
  iVar4 = 8;
  x005_camera_shake(0x10000,8);
  x012_cost_fill(0x10,iVar4);
  iVar4 = 8;
  x005_camera_shake(0,8);
  x012_cost_fill(0x10,iVar4);
  return;
}

ORIG(0x0605EF68) void f_0605EF68(void)
{
  /* funcdiff: --stub 06070000=0 --nargs 06070000=1 */  /* cutscene waits (the cost_fill wait export) answered at once so the whole sequence runs; the wait reads r4 only */
  short sVar1;
  int iVar2;
  short *psVar3;
  int iVar4;
  int iVar5;
  int a2;

  int iVar6;


  
  a2 = 0;
  x012_unit_clear_status(0x40, 0x10, 0x0);
  s1st_sound_cmd(0x21f);
  iVar4 = 8;
  x005_camera_shake(0x20000,8);
  x012_cost_fill(0x10,iVar4);
  iVar5 = 8;
  x005_camera_shake(0x30000,8);
  x012_cost_fill(0x10,iVar5);
  sVar1 = (*(volatile s16 *)0x06062840);
  iVar4 = 0;
  psVar3 = (short *)0x60627be;
  do {
    if (*psVar3 == -1) break;
    *psVar3 = sVar1;
    iVar4 = iVar4 + 1;
    psVar3 = psVar3 + 3;
  } while (iVar4 < 0xc);
  sVar1 = (*(volatile s16 *)0x06062842);
  iVar4 = 0;
  iVar6 = 0xb;
  psVar3 = (short *)0x60627f4;
  do {
    if (*psVar3 == -1) break;
    *psVar3 = sVar1;
    iVar4 = iVar4 + 1;
    psVar3 = psVar3 + 3;
  } while (iVar4 < 0xc);
  f_0605EBC8();
  f_06060130(0x60627be);
  f_06060130(0x60627f4);
  x006_request_refresh(4);
  iVar4 = 3;
  x006_invalidate_stream();
  x006_rebuild_blocks();
  f_0605EC4C();
  do {
    iVar2 = f_06060E98((int)*(short *)(iVar4 * 2 + 0x6062812));
    *(undefined1 *)(iVar2 + 0x5c) = 0;
    iVar2 = f_06060E98((int)*(short *)(iVar4 * 2 + 0x606281c));
    *(undefined1 *)(iVar2 + 0x5c) = 3;
    iVar4 = iVar4 + 1;
  } while (iVar4 < 5);
  x012_cost_fill(0x18);
  sVar1 = (*(volatile s16 *)0x0606284A);
  iVar4 = 0;
  psVar3 = (short *)0x60627be;
  do {
    if (*psVar3 == -1) break;
    *psVar3 = sVar1;
    iVar4 = iVar4 + 1;
    psVar3 = psVar3 + 3;
  } while (iVar4 < 0xc);
  sVar1 = (*(volatile s16 *)0x0606284C);
  iVar4 = 0;
  iVar6 = 0xb;
  psVar3 = (short *)0x60627f4;
  do {
    if (*psVar3 == -1) break;
    *psVar3 = sVar1;
    iVar4 = iVar4 + 1;
    psVar3 = psVar3 + 3;
  } while (iVar4 < 0xc);
  f_0605EBC8();
  f_06060130(0x60627be);
  f_06060130(0x60627f4);
  x006_request_refresh(4);
  x006_invalidate_stream();
  iVar4 = 3;
  x006_rebuild_blocks();
  f_0605EC4C();
  do {
    iVar2 = f_06060E98((int)*(short *)(iVar4 * 2 + 0x606281c));
    *(undefined1 *)(iVar2 + 0x5c) = 0;
    iVar2 = f_06060E98((int)*(short *)(iVar4 * 2 + 0x6062826));
    *(undefined1 *)(iVar2 + 0x5c) = 3;
    iVar4 = iVar4 + 1;
  } while (4 >= iVar4);
  x012_cost_fill((uint)(4 < iVar4));
  s1st_sound_cmd(0x233);
  x012_cost_fill(0x17);
  iVar4 = 8;
  x005_camera_shake(0x20000,8);
  s1st_sound_cmd(0x220);
  x012_cost_fill(0x10,iVar4);
  iVar5 = 0;
  x012_unit_clear_status(0, 0x0, 0x0);
  iVar4 = 8;
  x005_camera_shake(0x10000,8);
  x012_cost_fill(0x10,iVar4);
  iVar4 = 8;
  x005_camera_shake(0,8);
  x012_cost_fill(0x10,iVar4);
  return;
}

ORIG(0x0605F184) void f_0605F184(void)
{
  /* funcdiff: --stub 06070000=0 --nargs 06070000=1 */  /* cutscene waits (the cost_fill wait export) answered at once so the whole sequence runs; the wait reads r4 only */
  short sVar1;
  int iVar2;
  short *psVar3;
  int iVar4;
  int iVar5;
  int a2;

  int iVar6;


  
  a2 = 0;
  x012_unit_clear_status(0x40, 0x10, 0x0);
  s1st_sound_cmd(0x21f);
  iVar4 = 8;
  x005_camera_shake(0x20000,8);
  x012_cost_fill(0x10,iVar4);
  iVar5 = 8;
  x005_camera_shake(0x30000,8);
  x012_cost_fill(0x10,iVar5);
  sVar1 = (*(volatile s16 *)0x0606283A);
  psVar3 = (short *)0x606271c;
  iVar4 = 0;
  do {
    if (*psVar3 == -1) break;
    *psVar3 = sVar1;
    iVar4 = iVar4 + 1;
    psVar3 = psVar3 + 3;
  } while (iVar4 < 0xc);
  sVar1 = (*(volatile s16 *)0x0606283C);
  psVar3 = (short *)0x6062752;
  iVar4 = 0;
  do {
    if (*psVar3 == -1) break;
    *psVar3 = sVar1;
    iVar4 = iVar4 + 1;
    psVar3 = psVar3 + 3;
  } while (iVar4 < 0xc);
  sVar1 = (*(volatile s16 *)0x0606283E);
  iVar6 = 0xb;
  psVar3 = (short *)0x6062770;
  iVar4 = 0;
  do {
    if (*psVar3 == -1) break;
    *psVar3 = sVar1;
    iVar4 = iVar4 + 1;
    psVar3 = psVar3 + 3;
  } while (iVar4 < 0xc);
  f_0605EBC8();
  f_06060130(0x606271c);
  f_06060130(0x6062752);
  f_06060130(0x6062770);
  x006_request_refresh(4);
  iVar4 = 0;
  x006_invalidate_stream();
  x006_rebuild_blocks();
  f_0605EC4C();
  do {
    iVar2 = f_06060E98((int)*(short *)(iVar4 * 2 + 0x6062826));
    *(undefined1 *)(iVar2 + 0x5c) = 0;
    iVar2 = f_06060E98((int)*(short *)(iVar4 * 2 + 0x606281c));
    *(undefined1 *)(iVar2 + 0x5c) = 3;
    iVar4 = iVar4 + 1;
  } while (iVar4 < 3);
  x012_cost_fill(0x18);
  sVar1 = (*(volatile s16 *)0x06062830);
  psVar3 = (short *)0x606271c;
  iVar4 = 0;
  do {
    if (*psVar3 == -1) break;
    *psVar3 = sVar1;
    iVar4 = iVar4 + 1;
    psVar3 = psVar3 + 3;
  } while (iVar4 < 0xc);
  sVar1 = (*(volatile s16 *)0x06062832);
  psVar3 = (short *)0x6062752;
  iVar4 = 0;
  do {
    if (*psVar3 == -1) break;
    *psVar3 = sVar1;
    iVar4 = iVar4 + 1;
    psVar3 = psVar3 + 3;
  } while (iVar4 < 0xc);
  sVar1 = (*(volatile s16 *)0x06062834);
  iVar6 = 0xb;
  psVar3 = (short *)0x6062770;
  iVar4 = 0;
  do {
    if (*psVar3 == -1) break;
    *psVar3 = sVar1;
    iVar4 = iVar4 + 1;
    psVar3 = psVar3 + 3;
  } while (iVar4 < 0xc);
  f_0605EBC8();
  f_06060130(0x606271c);
  f_06060130(0x6062752);
  f_06060130(0x6062770);
  x006_request_refresh(4);
  x006_invalidate_stream();
  iVar4 = 0;
  x006_rebuild_blocks();
  f_0605EC4C();
  do {
    iVar2 = f_06060E98((int)*(short *)(iVar4 * 2 + 0x606281c));
    *(undefined1 *)(iVar2 + 0x5c) = 0;
    iVar2 = f_06060E98((int)*(short *)(iVar4 * 2 + 0x6062812));
    *(undefined1 *)(iVar2 + 0x5c) = 3;
    iVar4 = iVar4 + 1;
  } while (2 >= iVar4);
  x012_cost_fill((uint)(2 < iVar4));
  s1st_sound_cmd(0x233);
  x012_cost_fill(0x17);
  iVar4 = 8;
  x005_camera_shake(0x20000,8);
  s1st_sound_cmd(0x220);
  x012_cost_fill(0x10,iVar4);
  iVar5 = 0;
  x012_unit_clear_status(0, 0x0, 0x0);
  iVar4 = 8;
  x005_camera_shake(0x10000,8);
  x012_cost_fill(0x10,iVar4);
  iVar4 = 8;
  x005_camera_shake(0,8);
  x012_cost_fill(0x10,iVar4);
  return;
}

/* 17 Nov 2026: a cutscene function called through a pointer with X022 in; the port read its 0x0607xxxx calls as X012's slots (retarget.py had no state for a task): they are S2's X022 slots, here S3's fade_color (slot 71; S2 56): the tint and its end (this one is called through a pointer, inside the bracket) (docs/ENGINE_NOTES.md, the battle-77 draw-job queue overflow) */
ORIG(0x0605F410) void f_0605F410(int param_1,int param_2,int param_3,int param_4)
{
  /* funcdiff: --stub 06070000=0 --nargs 06070000=1 */  /* cutscene waits (the cost_fill wait export) answered at once so the whole sequence runs; the wait reads r4 only */
  short sVar1;
  int iVar2;
  short *psVar3;
  int iVar4;
  int iVar5;
  int a2;

  int iVar6;


  
  a2 = 0;
  x022_fade_color(0x40,0x10, 0x0, param_4);
  s1st_sound_cmd(0x21f);
  iVar4 = 8;
  x005_camera_shake(0x20000,8);
  x012_cost_fill(0x10,iVar4);
  iVar5 = 8;
  x005_camera_shake(0x30000,8);
  x012_cost_fill(0x10,iVar5);
  sVar1 = (*(volatile s16 *)0x06062840);
  iVar4 = 0;
  psVar3 = (short *)0x60627be;
  do {
    if (*psVar3 == -1) break;
    *psVar3 = sVar1;
    iVar4 = iVar4 + 1;
    psVar3 = psVar3 + 3;
  } while (iVar4 < 0xc);
  sVar1 = (*(volatile s16 *)0x06062842);
  iVar4 = 0;
  iVar6 = 0xb;
  psVar3 = (short *)0x60627f4;
  do {
    if (*psVar3 == -1) break;
    *psVar3 = sVar1;
    iVar4 = iVar4 + 1;
    psVar3 = psVar3 + 3;
  } while (iVar4 < 0xc);
  f_0605EBC8();
  f_06060130(0x60627be);
  f_06060130(0x60627f4);
  x006_request_refresh(4);
  iVar4 = 3;
  x006_invalidate_stream();
  x006_rebuild_blocks();
  f_0605EC4C();
  do {
    iVar2 = f_06060E98((int)*(short *)(iVar4 * 2 + 0x6062826));
    *(undefined1 *)(iVar2 + 0x5c) = 0;
    iVar2 = f_06060E98((int)*(short *)(iVar4 * 2 + 0x606281c));
    *(undefined1 *)(iVar2 + 0x5c) = 3;
    iVar4 = iVar4 + 1;
  } while (iVar4 < 5);
  x012_cost_fill(0x18);
  sVar1 = (*(volatile s16 *)0x06062836);
  iVar4 = 0;
  psVar3 = (short *)0x60627be;
  do {
    if (*psVar3 == -1) break;
    *psVar3 = sVar1;
    iVar4 = iVar4 + 1;
    psVar3 = psVar3 + 3;
  } while (iVar4 < 0xc);
  sVar1 = (*(volatile s16 *)0x06062838);
  iVar4 = 0;
  iVar6 = 0xb;
  psVar3 = (short *)0x60627f4;
  do {
    if (*psVar3 == -1) break;
    *psVar3 = sVar1;
    iVar4 = iVar4 + 1;
    psVar3 = psVar3 + 3;
  } while (iVar4 < 0xc);
  f_0605EBC8();
  f_06060130(0x60627be);
  f_06060130(0x60627f4);
  x006_request_refresh(4);
  x006_invalidate_stream();
  iVar4 = 3;
  x006_rebuild_blocks();
  f_0605EC4C();
  do {
    iVar2 = f_06060E98((int)*(short *)(iVar4 * 2 + 0x606281c));
    *(undefined1 *)(iVar2 + 0x5c) = 0;
    iVar2 = f_06060E98((int)*(short *)(iVar4 * 2 + 0x6062812));
    *(undefined1 *)(iVar2 + 0x5c) = 3;
    iVar4 = iVar4 + 1;
  } while (4 >= iVar4);
  x012_cost_fill((uint)(4 < iVar4));
  s1st_sound_cmd(0x233);
  x012_cost_fill(0x17);
  iVar4 = 8;
  x005_camera_shake(0x20000,8);
  s1st_sound_cmd(0x220);
  x012_cost_fill(0x10,iVar4);
  iVar5 = 0;
  x022_fade_color(0,0, 0x0);
  iVar4 = 8;
  x005_camera_shake(0x10000,8);
  x012_cost_fill(0x10,iVar4);
  iVar4 = 8;
  x005_camera_shake(0,8);
  x012_cost_fill(0x10,iVar4);
  return;
}

ORIG(0x0605FF28) void f_0605FF28(void)
{
  /* funcdiff: --stub 06070000=0,0607021C=0 --nargs 06070000=1 --nargs 0607021C=1 */  /* waits and the AI move export (a long cutscene tested on its own) answered at once, so only the call arguments are compared; both read r4 only */
  int iVar1;
  int a0;
  int iVar2;
  
  iVar2 = 0;
  do {
    a0 = (int)*(short *)(iVar2 * 2 + (*(volatile u32 *)0x0602A054) + 0x2c);
    if (a0 == -1) {
      return;
    }
    if (a0 != 0x3c) {
      iVar1 = x002_get_unit_record(a0);
      if (((*(char *)(iVar1 + 0x98) == '\x02') && ((byte)(*(char *)(iVar1 + 0x7c) - 0x14U) < 2)) &&
         ((byte)(*(char *)(iVar1 + 0x7e) - 0x36U) < 2)) {
        *(undefined2 *)(iVar1 + 0x82) = 0;
        *(undefined1 *)(iVar1 + 0x99) = 0;
        *(char *)(iVar1 + 0x98) = '\0';
        x012_ai_move_and_act(a0);
      }
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 < 100);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-10: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_06060F30 ((s32 (*)())FN(0x06060F30))
#define f_06060FA8 ((s32 (*)())FN(0x06060FA8))
#define f_0606205C ((s32 (*)())FN(0x0606205C))
bool f_0605E8F8(int param_1);
void f_0605F79C(void);

ORIG(0x0605E8F8) bool f_0605E8F8(int param_1)
{
  /* funcdiff: --stub 0605F79C=0 --nargs 0605F79C=0 */  /* the cutscene it starts is a 300-call sequence tested on its own: stubbed here, so only the call and the return value are compared */
  bool bVar1;
  
  bVar1 = param_1 - 1U < 2;
  if (bVar1) {
    ((s32 (*)())f_0605F79C)();
  }
  return bVar1;
}

ORIG(0x0605F79C) void f_0605F79C(void)
{
  /* funcdiff: --stub 06070000=0,0607006C=0,06070150=0x060E0000,060701A4=0,06070294=0x060E0000,06070264=0,06070288=0,06070168=0,06070180=0,06070210=0,060702A0=0,060702AC=0,060701E0=0,060701B0=0,060701EC=0,0607036C=0,0607021C=0,06070354=0,0607027C=0,06070480=0,0605FDE8=0,0605F6CC=0,0605FF28=0 --nargs 06070000=1,0607006C=1,06070150=1,060701A4=3,06070294=0,06070264=2,06070288=0,06070168=2,06070180=1,06070210=2,060702A0=4,060702AC=0,060701E0=2,060701B0=2,060701EC=1,0607036C=1,0607021C=1,06070354=3,0607027C=4,06070480=1,0605F6CC=0,0605FF28=0 */  /* cutscene engine calls (the exports after the cutscene begin) stubbed, actor_get and camera_obj answer a scratch address; the children are tested on their own */
  /* the call target is loaded fresh at each call (the original keeps few pointers in registers: frame 72) */
#define FARCALL(a) ((s32 (*)())(a))
  u32 pipe_frame[18];
  int iVar2;
  int a0;
  int i;
  int t;

  f_0606205C(&pipe_frame[0], 0x605f754, 0xe);
  iVar2 = x002_flag_test(0x489);
  a0 = 0x81;
  if (iVar2 == 1) {
    a0 = 0xa0;
  }
  x002_cutscene_begin();
  x012_battle_tables_mask(&pipe_frame[0]);
  t = x012_unit_path_to(0x3d);
  *(byte *)(t + 0x62) = *(byte *)(t + 0x62) | 2;
  t = x012_unit_path_to(0x3d);
  *(byte *)(t + 0x5c) = *(byte *)(t + 0x5c) | 0x40;
  t = x012_unit_path_to(a0);
  *(undefined1 *)(t + 0x5c) = 0;
  x012_ai_strategy_item(a0,0x2d00000,0x5500000);
  t = x012_unit_path_to(a0);
  *(dword *)(t + 0x10) = 0x400000;
  if (a0 == 0xa0) {
    s1st_sound_cmd(0x226);
  }
  else {
    s1st_sound_cmd(0x224);
  }
  x012_cost_fill(0x40);
  s1st_sound_cmd(6);
  FARCALL(0x06070354)(0x30, 0x20, 0xc);
  s1st_sound_cmd(0x21f);
  x005_camera_shake(0x20000,8);
  x012_cost_fill(0x10);
  x005_camera_shake(0x30000,8);
  x012_cost_fill(0x10);
  t = x012_occ_build();
  *(undefined1 *)(t + 0x5d) = 0;
  x012_ai_follow_order(0x40000,0x10000);
  t = (*(volatile u32 *)0x0603CA80);
  *(undefined4 *)(t + 0x10) = 0x20;
  *(dword *)(t + 4) = 0xfe800000;
  FARCALL(0x0607027C)(0x2d00000,0x400000,0x5500000,1);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x2aaa;
  x012_occ_clear();
  x012_cost_fill(0x18);
  x012_path_dirs(0x3d,0x60620f4);
  x012_ai_return_home(0x3d);
  FARCALL(0x0607027C)(0x2d00000,0xffa00000,0x5500000,1);
  x012_unit_slot_param(a0, 0x0);
  t = x012_unit_path_to(a0);
  *(undefined1 *)(t + 0x5c) = 1;
  s1st_sound_cmd(0x241);
  x012_path_dirs(a0,0x60622c0);
  x012_cost_fill(0x20);
  x012_path_dirs(0x3d,0x6062164);
  x012_ai_return_home(a0);
  x012_occ_clear();
  FARCALL(0x0607027C)(0x2900000,0xff800000,0x5d00000,1);
  x012_occ_get(0x100000,0x420000, 0x40, 0x0);
  x012_path_dirs(0x3d,0x60621e8);
  x005_camera_shake(0x20000,8);
  s1st_sound_cmd(0x220);
  x012_cost_fill(0x10);
  FARCALL(0x06070354)(0, 0x0, 0x0);
  x005_camera_shake(0x10000,8);
  x012_cost_fill(0x10);
  x005_camera_shake(0,8);
  x012_cost_fill(0x10);
  x012_path_dirs(0x3d,0x6062198);
  s1st_task_add(FN(0x0605F62C),0x100);
  x012_occ_clear();
  x012_unit_is_boss();
  if (a0 == 0xa0) {
    s1st_sound_cmd(0x226);
  }
  else {
    s1st_sound_cmd(0x224);
  }
  x012_unit_has_held_triggers(a0, 0x2);
  x012_ai_return_home(a0);
  x012_cost_fill(0x18);
  x012_occ_clear();
  x012_unit_is_boss();
  if (a0 == 0xa0) {
    x012_occ_get(0,0xff940000, 0x70, 0);
    x012_cost_fill(8);
    x012_path_dirs(a0,0x606232c);
    x012_cost_fill(0x18);
    s1st_sound_cmd(0x26b);
    x012_e36(0x3d,1);
    x012_ai_return_home(a0);
    x012_path_dirs(a0,0x606235c);
    x012_cost_fill(0x18);
    s1st_sound_cmd(0x26b);
    x012_e36(0x3d,1);
    x012_ai_return_home(a0);
    i = 0;
    x012_unit_is_boss();
    x012_occ_get(0x60000,0, 0x20, 0x0);
    *(dword *)((*(volatile u32 *)0x0603CA80) + 4) = 0xff000000;
    do {
      i = i + 1;
      s1st_sound_cmd(0x208);
      x012_cost_fill(0x30);
    } while (1 >= i);
    x012_e41(a0);
    s1st_sound_cmd(0x226);
    x012_unit_has_held_triggers(a0, 0x2);
    x012_ai_return_home(a0);
    x012_cost_fill(0x20);
    x012_path_dirs(a0,0x60623bc);
    x012_ai_return_home(a0);
    s1st_sound_cmd(0x26b);
    x012_path_dirs(a0,0x60623f8);
    f_0605F6CC();
    x012_path_dirs(0x3e,0x606221c);
    x012_ai_return_home(0x3e);
    s1st_sound_cmd(0x218);
    x005_camera_shake(0x40000,8);
    x012_tile_is_free(1);
    x012_cost_fill(2);
    x012_tile_is_free(1);
    x012_cost_fill(0x16);
    s1st_sound_cmd(0x21f);
    x005_camera_shake(0x30000,8);
    x012_cost_fill(0x20);
    t = f_06060E98(0x15a);
    *(undefined1 *)(t + 0x5c) = 3;
    f_06060F30(0x15a,0x606241c);
    f_06060FA8(0x15a);
    s1st_sound_cmd(0x233);
    t = (*(volatile u32 *)0x0603CA80);
    *(dword *)(t + 4) = 0xfe800000;
    x005_camera_shake(0x20000,8);
    s1st_sound_cmd(0x220);
    x012_cost_fill(0x10);
    x005_camera_shake(0x10000,8);
    x012_cost_fill(0x10);
    x005_camera_shake(0,8);
    x012_cost_fill(0x10);
    ((s32 (*)())f_0605FF28)();
    x012_occ_get(0xfffa0000,0xff940000, 0x70, 0x0);
    x012_path_dirs(a0,0x6062374);
    x012_ai_return_home(a0);
    x012_path_dirs(a0,0x606238c);
    x012_cost_fill(0x18);
    s1st_sound_cmd(0x26b);
    x012_e36(0x3d,1);
    x012_ai_return_home(a0);
    x012_path_dirs(a0,0x60623a4);
    x012_ai_return_home(a0);
    (*(volatile u8 *)0x060B7BA9) = 0;
    (*(volatile u8 *)0x060B7BAB) = 0;
    (*(volatile u8 *)0x060B7B29) = 0;
    (*(volatile u8 *)0x060B7B2B) = 0;
  }
  else {
    x012_occ_get(0,0xff280000, 0xe0, 0);
    x012_cost_fill(8);
    x012_path_dirs(a0,0x606232c);
    x012_cost_fill(0x1c);
    s1st_sound_cmd(0x26b);
    x012_e36(0x3d,1);
    x012_ai_return_home(a0);
    x012_path_dirs(a0,0x606235c);
    x012_cost_fill(0x24);
    s1st_sound_cmd(0x26b);
    x012_e36(0x3d,1);
    x012_ai_return_home(a0);
    x012_path_dirs(a0,0x6062374);
    x012_ai_return_home(a0);
    x012_path_dirs(a0,0x606238c);
    x012_cost_fill(0x18);
    s1st_sound_cmd(0x26b);
    x012_e36(0x3d,1);
    x012_ai_return_home(a0);
    x012_path_dirs(a0,0x60623a4);
    x012_ai_return_home(a0);
  }
  s1st_sound_cmd(0xf0);
  t = x012_unit_path_to(a0);
  *(undefined1 *)(t + 0x5d) = 0x15;
  t = x012_unit_path_to(a0);
  *(dword *)(t + 0x50) = 0x80000;
  t = x012_unit_path_to(a0);
  *(dword *)(t + 0x10) = 0x80000;
  t = x012_unit_path_to(a0);
  *(dword *)(t + 0x40) = 0x80000000;
  x012_cost_fill(0x1e);
  ((s32 (*)())0x06070480)(a0);
  RS_PLAY(0x11);
  s1st_task_remove(FN(0x0605F62C));
  ((s32 (*)())f_0605FDE8)();
  x002_cutscene_end();
  x002_flag_set(0x37f);
  return;
#undef FARCALL
}

