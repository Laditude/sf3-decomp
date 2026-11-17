/* X1BTL220.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_print_str ((s32 (*)())FN1ST(0x0600D298))
#define x006_45E20 ((s32 (*)())0x06043E50)
#define x007_unit_obj ((s32 (*)())0x0605450C)
#define f_0605EF54 ((s32 (*)())FN(0x0605EF54))
#define f_06060B9C ((s32 (*)())FN(0x06060B9C))
#define f_06060D64 ((s32 (*)())FN(0x06060D64))
#define f_06061084 ((s32 (*)())FN(0x06061084))
#define f_06061838 ((s32 (*)())FN(0x06061838))
#define f_06061A00 ((s32 (*)())FN(0x06061A00))
#define f_060620D0 ((s32 (*)())FN(0x060620D0))
undefined4 f_0605E214(undefined4 param_1,int param_2,int param_3,int param_4);
undefined4 f_0605E350(void);
undefined4 f_0605E424(void);
void f_0605E9A4(void);
void f_0605EDC4(void);
void f_0605EE6C(void);
undefined4 f_06060E20(short param_1);
undefined4 f_06060EE0(short param_1,short param_2,short param_3);
undefined4 f_06060F58(void);

ORIG(0x0605E214) undefined4 f_0605E214(undefined4 param_1,int param_2,int param_3,int param_4)
{
  int iVar1;
  int a3;
  int iVar2;
  int iVar3;
  int unaff_r14;
  int in_pr;
  
  iVar1 = x002_flag_test(0x280);
  if (iVar1 == 0) {
    iVar1 = x002_get_unit_record(0x81);
    if (*(short *)(iVar1 + 0x82) < 1) {
      x002_cutscene_begin();
      iVar1 = x002_flag_test(0x281);
      if (iVar1 == 0) {
        ((s32 (*)())f_0605EF54)(0);
      }
      iVar1 = 0x282;
      x002_flag_set(0x282);
      iVar1 = x012_occ_build(iVar1,param_2);
      *(undefined1 *)(iVar1 + 0x5d) = 0;
      *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xb000;
      iVar1 = x012_unit_path_to(0x81,param_2,param_3,param_4);
      iVar3 = *(int *)(iVar1 + 0x14);
      iVar1 = x012_unit_path_to(0x81,param_2,param_3,param_4);
      iVar2 = *(int *)(iVar1 + 0x10);
      iVar1 = x012_unit_path_to(0x81,param_2,param_3,param_4);
      a3 = 1;
      x012_ai_return_home_ex(*(int *)(iVar1 + 0xc),iVar2,iVar3,1);
      x012_occ_clear();
      x012_cost_fill(0x1e,iVar2,iVar3,a3);
      iVar3 = 0;
      iVar2 = -1;
      x012_ai_return_home_ex(-1,-1,-1,0);
      (*(volatile u32 *)0x06023B04) = 0x9b9;
      x012_e19(0x81,0x80,iVar2,iVar3);
      iVar1 = x012_mark_weapon_range(0xf2,0,iVar2,iVar3);
      if (iVar1 == -1) {
        (*(volatile u32 *)0x06023B04) = 0x9c8;
        x012_e19(0x3c,0x80,iVar2,iVar3);
        x002_depot_add(0xf2);
      }
      x002_flag_set(0x280);
      x002_cutscene_end();
    }
  }
  return 0;
}

ORIG(0x0605E350) undefined4 f_0605E350(void)
{
  f_06061084();
  x002_flag_set(0x11a);
  return 0;
}

ORIG(0x0605E424) undefined4 f_0605E424(void)
{
  (*(volatile u32 *)0x06064BF8) = 0;
  f_06060D64(0x4000,0x10000000,0x10000000);
  f_06060D64(0x4001,0x10000000,0x10000000);
  f_06060D64(0x4002,0x10000000,0x10000000);
  f_06060D64(0x4003,0x10000000,0x10000000);
  f_06060D64(0x26,0x10000000,0x10000000);
  (*(volatile u32 *)0x060624E0) = 0x10000;
  x006_45E20();
  f_0605EDC4();
  f_0605E9A4();
  (*(volatile u16 *)0x06064BF4) = 2;
  s1st_task_add(FN(0x0605E3E0),0x100);
  return 0;
}

ORIG(0x0605E9A4) void f_0605E9A4(void)
{
  u32 pipe_frame[6];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  dword dVar2;
  
  ((word *)((u8 *)pipe_frame + 0x0))[3] = 0xffff;
  iVar1 = x002_flag_test(0x8c7);
  if (iVar1 != 0) {
    iVar1 = f_06060B9C(0x1a);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
  }
  iVar1 = x002_flag_test(0x8c8);
  if (iVar1 != 0) {
    iVar1 = f_06060B9C(0x1b);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
  }
  iVar1 = x002_flag_test(0x8c9);
  if (iVar1 != 0) {
    iVar1 = f_06060B9C(0x1c);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
  }
  iVar1 = x002_flag_test(0x8ca);
  if (iVar1 != 0) {
    iVar1 = f_06060B9C(0x1d);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
  }
  iVar1 = x002_flag_test(0x8cb);
  if (iVar1 != 0) {
    iVar1 = f_06060B9C(0x2b);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
  }
  iVar1 = x002_flag_test(0x8cc);
  if (iVar1 != 0) {
    iVar1 = f_06060B9C(0x2a);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
  }
  iVar1 = x002_flag_test(0x8cd);
  if (iVar1 != 0) {
    ((word *)((u8 *)pipe_frame + 0x0))[0] = 1;
    ((word *)((u8 *)pipe_frame + 0x0))[1] = 0x12;
    ((word *)((u8 *)pipe_frame + 0x0))[2] = 0xe;
    f_060620D0(((word *)((u8 *)pipe_frame + 0x0)));
    ((word *)((u8 *)pipe_frame + 0x0))[0] = 0xb0;
    f_06061A00(((word *)((u8 *)pipe_frame + 0x0)));
  }
  iVar1 = x002_flag_test(0x8ce);
  if (iVar1 != 0) {
    ((word *)((u8 *)pipe_frame + 0x0))[0] = 1;
    ((word *)((u8 *)pipe_frame + 0x0))[1] = 0x13;
    ((word *)((u8 *)pipe_frame + 0x0))[2] = 0xb;
    f_060620D0(((word *)((u8 *)pipe_frame + 0x0)));
    ((word *)((u8 *)pipe_frame + 0x0))[0] = 0xe3;
    f_06061A00(((word *)((u8 *)pipe_frame + 0x0)));
  }
  iVar1 = x002_flag_test(0x8cf);
  if (iVar1 != 0) {
    ((word *)((u8 *)pipe_frame + 0x0))[0] = 1;
    ((word *)((u8 *)pipe_frame + 0x0))[1] = 0x11;
    ((word *)((u8 *)pipe_frame + 0x0))[2] = 0x14;
    f_060620D0(((word *)((u8 *)pipe_frame + 0x0)));
    ((word *)((u8 *)pipe_frame + 0x0))[0] = 0xe3;
    f_06061A00(((word *)((u8 *)pipe_frame + 0x0)));
  }
  iVar1 = x002_flag_test(0x8c5);
  if (iVar1 != 0) {
    ((word *)((u8 *)pipe_frame + 0x0))[0] = 1;
    ((word *)((u8 *)pipe_frame + 0x0))[1] = 0x13;
    ((word *)((u8 *)pipe_frame + 0x0))[2] = 8;
    f_060620D0(((word *)((u8 *)pipe_frame + 0x0)));
    ((word *)((u8 *)pipe_frame + 0x0))[0] = 0xe6;
    f_06061A00(((word *)((u8 *)pipe_frame + 0x0)));
  }
  iVar1 = x002_flag_test(0x8c4);
  if (iVar1 != 0) {
    ((word *)((u8 *)pipe_frame + 0x0))[0] = 1;
    ((word *)((u8 *)pipe_frame + 0x0))[1] = 0x14;
    ((word *)((u8 *)pipe_frame + 0x0))[2] = 0xe;
    f_060620D0(((word *)((u8 *)pipe_frame + 0x0)));
    ((word *)((u8 *)pipe_frame + 0x0))[0] = 0xb0;
    f_06061A00(((word *)((u8 *)pipe_frame + 0x0)));
  }
  iVar1 = x002_flag_test(0x8c3);
  if (iVar1 != 0) {
    ((word *)((u8 *)pipe_frame + 0x0))[0] = 1;
    ((word *)((u8 *)pipe_frame + 0x0))[1] = 0x11;
    ((word *)((u8 *)pipe_frame + 0x0))[2] = 0x11;
    f_060620D0(((word *)((u8 *)pipe_frame + 0x0)));
    ((word *)((u8 *)pipe_frame + 0x0))[0] = 0xb0;
    f_06061A00(((word *)((u8 *)pipe_frame + 0x0)));
  }
  iVar1 = x002_flag_test(0x8c2);
  if (iVar1 != 0) {
    ((word *)((u8 *)pipe_frame + 0x0))[0] = 1;
    ((word *)((u8 *)pipe_frame + 0x0))[1] = 0x11;
    ((word *)((u8 *)pipe_frame + 0x0))[2] = 0xc;
    f_060620D0(((word *)((u8 *)pipe_frame + 0x0)));
    ((word *)((u8 *)pipe_frame + 0x0))[0] = 0xb0;
    f_06061A00(((word *)((u8 *)pipe_frame + 0x0)));
  }
  iVar1 = x002_flag_test(0x8c7);
  if (iVar1 == 0) {
    dVar2 = 0x605e8dc;
  }
  else {
    dVar2 = 0x605e8d4;
  }
  s1st_debug_print(dVar2,0x23,10);
  iVar1 = x002_flag_test(0x8c8);
  if (iVar1 == 0) {
    dVar2 = 0x605e8ec;
  }
  else {
    dVar2 = 0x605e8e4;
  }
  s1st_debug_print(dVar2,0x23,0xb);
  iVar1 = x002_flag_test(0x8c9);
  if (iVar1 == 0) {
    dVar2 = 0x605e8fc;
  }
  else {
    dVar2 = 0x605e8f4;
  }
  s1st_debug_print(dVar2,0x23,0xc);
  iVar1 = x002_flag_test(0x8ca);
  if (iVar1 == 0) {
    dVar2 = 0x605e90c;
  }
  else {
    dVar2 = 0x605e904;
  }
  s1st_debug_print(dVar2,0x23,0xd);
  iVar1 = x002_flag_test(0x8cb);
  if (iVar1 == 0) {
    dVar2 = 0x605e91c;
  }
  else {
    dVar2 = 0x605e914;
  }
  s1st_debug_print(dVar2,0x23,0xe);
  iVar1 = x002_flag_test(0x8cc);
  if (iVar1 == 0) {
    dVar2 = 0x605e92c;
  }
  else {
    dVar2 = 0x605e924;
  }
  s1st_debug_print(dVar2,0x23,0xf);
  iVar1 = x002_flag_test(0x8cd);
  if (iVar1 == 0) {
    dVar2 = 0x605e93c;
  }
  else {
    dVar2 = 0x605e934;
  }
  s1st_debug_print(dVar2,0x23,0x10);
  iVar1 = x002_flag_test(0x8ce);
  if (iVar1 == 0) {
    dVar2 = 0x605e94c;
  }
  else {
    dVar2 = 0x605e944;
  }
  s1st_debug_print(dVar2,0x23,0x11);
  iVar1 = x002_flag_test(0x8cf);
  if (iVar1 == 0) {
    dVar2 = 0x605e95c;
  }
  else {
    dVar2 = 0x605e954;
  }
  s1st_debug_print(dVar2,0x23,0x12);
  iVar1 = x002_flag_test(0x8c5);
  if (iVar1 == 0) {
    dVar2 = 0x605e96c;
  }
  else {
    dVar2 = 0x605e964;
  }
  s1st_debug_print(dVar2,0x23,0x13);
  iVar1 = x002_flag_test(0x8c4);
  if (iVar1 == 0) {
    dVar2 = 0x605e97c;
  }
  else {
    dVar2 = 0x605e974;
  }
  s1st_debug_print(dVar2,0x23,0x14);
  iVar1 = x002_flag_test(0x8c3);
  if (iVar1 == 0) {
    dVar2 = 0x605e98c;
  }
  else {
    dVar2 = 0x605e984;
  }
  s1st_debug_print(dVar2,0x23,0x15);
  iVar1 = x002_flag_test(0x8c2);
  if (iVar1 == 0) {
    dVar2 = 0x605e99c;
  }
  else {
    dVar2 = 0x605e994;
  }
  s1st_debug_print(dVar2,0x23,0x16);
  return;
}

ORIG(0x0605EDC4) void f_0605EDC4(void)
{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 0;
  x002_flag_set(0x13c);
  do {
    iVar2 = (int)*(short *)(iVar3 * 2 + (*(volatile u32 *)0x0602A054) + 0x2c);
    if (iVar2 == -1) {
      return;
    }
    if (((iVar2 != 0x3c) && (iVar1 = x002_get_unit_record(iVar2), *(char *)(iVar1 + 0x98) == '\x02')
        ) && (iVar2 = x007_unit_obj(iVar2), iVar2 != 0)) {
      *(dword *)(iVar2 + 0x54) = 0x6065540;
    }
    iVar3 = iVar3 + 1;
  } while (iVar3 < 100);
  return;
}

/* 17 Nov 2026: a cutscene task (added and removed with X022 in); the port read its 0x0607xxxx calls as X012's slots (retarget.py had no state for a task): they are S2's X022 slots, here S3's fade_color (slot 71; S2 56): the coloured flashes, where S3's slot 56 turned the camera (docs/ENGINE_NOTES.md, the battle-77 draw-job queue overflow) */
ORIG(0x0605EE6C) void f_0605EE6C(void)
{
  int iVar1;
  short sVar3;
  int iVar2;
  short sVar4;
  short sVar5;

  if (((*(volatile s8 *)0x06064BFD) == -1) && ((*(volatile u8 *)0x06064BFC) == '\0')) {
    s1st_sound_cmd(0x25d);
    iVar1 = s1st_rand16();
    sVar5 = iVar1;
    iVar1 = (s32)(iVar1) / 0x40;   /* 06020E00 helper: >>6 */
    sVar5 = (short)(sVar5 + (short)iVar1 * -0x40 + 0x40);
    iVar1 = s1st_rand16();
    sVar3 = iVar1;
    iVar1 = (s32)(iVar1) / 0x40;
    iVar2 = s1st_rand16();
    sVar4 = iVar2;
    iVar2 = (s32)(iVar2) / 0x40;
    x022_fade_color((s16)((int)(short)(sVar4 + (short)iVar2 * -0x40 + 0x40)),
                 (s16)((int)(short)(sVar3 + (short)iVar1 * -0x40 + 0x40)),
                 (s16)sVar5);
  }
  if (((*(volatile s8 *)0x06064BFD) == '\x01') && ((*(volatile u8 *)0x06064BFC) == '\0')) {
    x022_fade_color(0,0, 0x0);
  }
  (*(volatile u8 *)0x06064BFC) = (*(volatile u8 *)0x06064BFC) + 1;
  if (0x1e < (*(volatile u8 *)0x06064BFC)) {
    (*(volatile u8 *)0x06064BFC) = 0;
    (*(volatile s8 *)0x06064BFD) = -(*(volatile s8 *)0x06064BFD);
  }
  return;
}

ORIG(0x06060E20) undefined4 f_06060E20(short param_1)
{
  int iVar1;
  int iVar2;
  
  iVar2 = (int)param_1;
  if (iVar2 == 0x80) {
    iVar2 = x002_get_unit_record(0x80);
    if (*(byte *)(iVar2 + 0x98) < 0x80) {
      return 0;
    }
    iVar2 = x002_get_unit_record(0x93);
    iVar1 = x002_get_unit_record(0x81);
    if (*(short *)(iVar1 + 0x82) < 1) {
      return 1;
    }
    if (*(short *)(iVar2 + 0x82) != *(short *)(iVar2 + 0x10)) {
      return 1;
    }
  }
  else {
    if (iVar2 < 0x80) {
      return 0;
    }
    if (0x92 < iVar2) {
      return 0;
    }
    if (iVar2 < 0x8f) {
      return 0;
    }
    iVar1 = x002_flag_test(0x282);
    if (iVar1 != 0) {
      return 0;
    }
    iVar2 = x002_get_unit_record(iVar2);
    if (*(byte *)(iVar2 + 0x98) < 0x80) {
      return 0;
    }
    iVar2 = x002_flag_test(0x210);
    if (iVar2 != 0) {
      return 5;
    }
  }
  return 0;
}

ORIG(0x06060EE0) undefined4 f_06060EE0(short param_1,short param_2,short param_3)
{
  undefined4 uVar1;
  short sVar3;
  int iVar2;
  
  if (param_1 < (short)0x93) {
    uVar1 = 1;
    if ((short)0x8e < param_1) {
      sVar3 = f_06061838(1,(s16)((int)param_2),(int)param_3);
      uVar1 = 1;
      if (sVar3 == 0) {
        iVar2 = x002_flag_test(0x11e);
        if (iVar2 != 0) {
          iVar2 = s1st_text_cell_addr(10,10);
          s1st_print_str(0x6060ed4,iVar2);
          s1st_wait_frames(10);
        }
        uVar1 = 0;
      }
    }
  }
  else {
    uVar1 = 1;
  }
  return uVar1;
}

ORIG(0x06060F58) undefined4 f_06060F58(void)
{
  x002_flag_clear(0x139);
  x002_flag_set(0x13a);
  x002_flag_clear(0x135);
  return 1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x007_unit_obj_free ((s32 (*)())0x060545D8)
#define FUN_06070480 ((s32 (*)())0x06070480)
#undef f_0605EF54
undefined4 f_0605E3A0(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
undefined4 f_0605E4C4(int param_1,int param_2);
void f_0605EF54(int param_1);

ORIG(0x0605E3A0) undefined4 f_0605E3A0(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  u32 v = 0x9cc;
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = v;
  x012_e19(0x3c,0x80);
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E4C4) undefined4 f_0605E4C4(int param_1,int param_2)
{
  /* funcdiff: --stub 0605EF54=0,06070294=0x060E0000,0607027C=0,06070288=0,06070000=0,060700E4=0,060701A4=0,06070168=0,06070180=0,06070150=0x060E0000,06070060=0,06070084=0 --nargs 0605EF54=1,06070294=0,0607027C=4,06070288=0,06070000=1,060700E4=2,060701A4=3,06070168=2,06070180=1,06070150=1 */
  /* cutscene: the X012 exports are stubbed (answering a scratch address where a result is used), and the child cutscene (tested on its own) too, so the grid runs the whole sequence and compares each call's arguments */
  u16 pipe_frame[4];   /* the stack list: 8 bytes */
  int iVar1;
  int rec;
  
  if (param_1 == 1) {
    pipe_frame[0] = 0xef;
    pipe_frame[1] = 6;
    pipe_frame[2] = 0x10;
    pipe_frame[3] = 0xffff;
    x002_cutscene_begin();
    iVar1 = x012_occ_build();
    *(undefined1 *)(iVar1 + 0x5d) = 0;
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xb000;
    x012_ai_return_home_ex(0xf00000,0xffe80000,0x4900000,1);
    x012_occ_clear();
    x012_cost_fill(0x1e);
    (*(volatile u32 *)0x06023B04) = 0x9e5;
    x012_e19(0x93,0x80);
    x012_e19(0x81,0x80);
    x012_cost_fill(0x14);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x6000;
    x012_ai_return_home_ex(0xd00000,0xffb00000,0x5f00000,1);
    x012_occ_clear();
    x012_cost_fill(0x1e);
    f_06061A00(pipe_frame);
    x012_cost_fill(1);
    pipe_frame[0] = 0xf0;
    f_06061A00(pipe_frame);
    s1st_sound_cmd(0x24c);
    x012_cost_fill(0x14);
    s1st_sound_cmd(0x222);
    x012_ai_strategy_item(0x91,0xd00000,0x5f00000);
    x012_path_dirs(0x91,0x6062430);
    x012_cost_fill(10);
    s1st_sound_cmd(0x222);
    x012_ai_strategy_item(0x8f,0xd00000,0x5f00000);
    x012_path_dirs(0x8f,0x6062430);
    x012_cost_fill(10);
    s1st_sound_cmd(0x222);
    x012_ai_strategy_item(0x92,0xd00000,0x5f00000);
    x012_path_dirs(0x92,0x6062430);
    x012_cost_fill(10);
    s1st_sound_cmd(0x222);
    x012_ai_strategy_item(0x90,0xd00000,0x5f00000);
    x012_path_dirs(0x90,0x6062430);
    x012_ai_return_home(0x90);
    x012_cost_fill(10);
    pipe_frame[0] = 0xf0;
    f_06061A00(pipe_frame);
    x012_cost_fill(1);
    pipe_frame[0] = 0x4d;
    f_06061A00(pipe_frame);
    s1st_sound_cmd(0x24c);
    iVar1 = x012_unit_path_to(0x91);
    *(dword *)(iVar1 + 0x54) = 0x6065540;
    iVar1 = x012_unit_path_to(0x8f);
    *(dword *)(iVar1 + 0x54) = 0x6065540;
    iVar1 = x012_unit_path_to(0x92);
    *(dword *)(iVar1 + 0x54) = 0x6065540;
    iVar1 = x012_unit_path_to(0x90);
    *(dword *)(iVar1 + 0x54) = 0x6065540;
    x012_cost_fill(0x1e);
    rec = x002_get_unit_record(0x91);
    x012_ai_return_home_ex(((uint)*(byte *)(rec + 0x7c) * 0x20 + 0x10) * 0x10000,0,((uint)*(byte *)(rec + 0x7e) * 0x20 + 0x10) * 0x10000,1);
    x012_occ_clear();
    s1st_sound_cmd(0x212);
    x012_cost_fill(0x1e);
    x012_ai_strategy_item(0x91,((uint)*(byte *)(rec + 0x7c) * 0x20 + 0x10) * 0x10000,((uint)*(byte *)(rec + 0x7e) * 0x20 + 0x10) * 0x10000);
    x012_path_dirs(0x91,0x6062484);
    x012_cost_fill(10);
    rec = x002_get_unit_record(0x8f);
    x012_ai_strategy_item(0x8f,((uint)*(byte *)(rec + 0x7c) * 0x20 + 0x10) * 0x10000,((uint)*(byte *)(rec + 0x7e) * 0x20 + 0x10) * 0x10000);
    x012_path_dirs(0x8f,0x6062484);
    x012_cost_fill(10);
    rec = x002_get_unit_record(0x92);
    x012_ai_strategy_item(0x92,((uint)*(byte *)(rec + 0x7c) * 0x20 + 0x10) * 0x10000,((uint)*(byte *)(rec + 0x7e) * 0x20 + 0x10) * 0x10000);
    x012_path_dirs(0x92,0x6062484);
    x012_cost_fill(10);
    rec = x002_get_unit_record(0x90);
    x012_ai_strategy_item(0x90,((uint)*(byte *)(rec + 0x7c) * 0x20 + 0x10) * 0x10000,((uint)*(byte *)(rec + 0x7e) * 0x20 + 0x10) * 0x10000);
    x012_path_dirs(0x90,0x6062484);
    x012_ai_return_home(0x90);
    x012_cost_fill(0x14);
    x003_msg_arg_set(0x92,1);
    x003_msg_window(0x97c,0xa0,0x90,1);
    x003_msg_arg_set(0x90,1);
    x003_msg_window(0x97c,0xa0,0x90,1);
    x012_cost_fill(0x1e);
    x012_e19(0x3c,0x80);
  }
  else {
    iVar1 = x002_flag_test(0x281);
    if (iVar1 != 0) {
      return 0;
    }
    if (param_1 != 2) {
      return 1;
    }
    x002_cutscene_begin();
    iVar1 = x002_flag_test(0x282);
    ((s32 (*)())f_0605EF54)(iVar1 == 0 ? 2 : 1);
  }
  x002_cutscene_end();
  return 1;
}

ORIG(0x0605EF54) void f_0605EF54(int param_1)
{
  /* funcdiff: --stub 06070150=0x060E0000,060701EC=0,060701A4=0,06070480=0,06070354=0,060700E4=0,0607027C=0,06070288=0,06070000=0,060701B0=0,060701BC=0,06070120=0 --nargs 06070150=1,060701EC=2,060701A4=3,06070480=1,06070354=3,060700E4=2,0607027C=4,06070288=0,06070000=1,060701B0=2,060701BC=1,06070120=3 */
  /* cutscene: the X012 exports are stubbed (unit_path_to answers a scratch address), so the grid reaches the end of each path and compares every call's arguments */
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar8;
  
  iVar8 = (s8)param_1;
  if (iVar8 == 1) {
    iVar1 = x012_unit_path_to(0x80);
    *(dword *)(iVar1 + 0x54) = 0x6065540;
    x012_e41(0x80,1);
    iVar1 = x012_unit_path_to(0x80);
    iVar2 = x012_unit_path_to(0x3d);
    *(undefined2 *)(iVar1 + 8) = *(undefined2 *)(iVar2 + 8);
    iVar1 = x012_unit_path_to(0x80);
    iVar2 = x012_unit_path_to(0x3d);
    *(undefined4 *)(iVar1 + 0xc) = *(undefined4 *)(iVar2 + 0xc);
    iVar1 = x012_unit_path_to(0x80);
    iVar2 = x012_unit_path_to(0x3d);
    *(undefined4 *)(iVar1 + 0x10) = *(undefined4 *)(iVar2 + 0x10);
    iVar1 = x012_unit_path_to(0x80);
    iVar2 = x012_unit_path_to(0x3d);
    *(undefined4 *)(iVar1 + 0x14) = *(undefined4 *)(iVar2 + 0x14);
    iVar1 = x012_unit_path_to(0x80);
    *(dword *)(iVar1 + 0x3c) = 0x80000000;
    iVar1 = x012_unit_path_to(0x80);
    *(dword *)(iVar1 + 0x40) = 0x80000000;
    iVar1 = x012_unit_path_to(0x80);
    *(dword *)(iVar1 + 0x44) = 0x80000000;
    x012_ai_strategy_item(0x3d,0x10000000,0x10000000);
    FUN_06070480(0x80);
    while (((*(volatile s8 *)0x06064BFD) != -1 || ((*(volatile u8 *)0x06064BFC) != '\0'))) {
      s1st_wait_frames(1);
    }
    x012_e41(0x80,0);
    x012_e41(0x3d,0);
    s1st_task_remove(FN(0x0605EE6C));
    x012_unit_clear_status(0,0,0);
    s1st_fade_wait();
    x002_flag_set(0x281);
    x002_flag_clear(0x282);
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9b5;
    x012_e19(0x93,0x80);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x6000;
    iVar3 = *(int *)(x012_unit_path_to(0x93) + 0x14);
    iVar2 = *(int *)(x012_unit_path_to(0x93) + 0x10);
    iVar1 = x012_unit_path_to(0x93);
    x012_ai_return_home_ex(*(int *)(iVar1 + 0xc),iVar2,iVar3,1);
    x012_occ_clear();
    x012_cost_fill(0x1e);
    x012_e36(0x93,4);
    x012_unit_set_ai_mode(0x93);
    x012_cost_fill(10);
    x012_e19(0x93,0x80);
    s1st_sound_cmd(0x213);
    x012_cost_fill(2);
    (*(volatile u32 *)0x06023AF4) = 1;
    x012_unit_clear_status(0xff,0xff,0xff);
    s1st_fade_wait();
    x012_cost_fill(0x1e);
    if (iVar8 == 0) {
      iVar1 = x012_unit_path_to(0x3d);
      *(dword *)(iVar1 + 0x54) = 0x6065540;
      iVar1 = x012_unit_path_to(0x3d);
      iVar2 = x012_unit_path_to(0x93);
      *(undefined4 *)(iVar1 + 0xc) = *(undefined4 *)(iVar2 + 0xc);
      iVar1 = x012_unit_path_to(0x3d);
      iVar2 = x012_unit_path_to(0x93);
      *(undefined4 *)(iVar1 + 0x10) = *(undefined4 *)(iVar2 + 0x10);
      iVar1 = x012_unit_path_to(0x3d);
      iVar2 = x012_unit_path_to(0x93);
      *(undefined4 *)(iVar1 + 0x14) = *(undefined4 *)(iVar2 + 0x14);
      iVar1 = x012_unit_path_to(0x3d);
      *(dword *)(iVar1 + 0x3c) = 0x80000000;
      iVar1 = x012_unit_path_to(0x3d);
      *(dword *)(iVar1 + 0x40) = 0x80000000;
      iVar1 = x012_unit_path_to(0x3d);
      *(dword *)(iVar1 + 0x44) = 0x80000000;
      iVar1 = x012_unit_path_to(0x3d);
      iVar2 = x012_unit_path_to(0x93);
      *(undefined2 *)(iVar1 + 8) = *(undefined2 *)(iVar2 + 8);
      iVar1 = x012_unit_path_to(0x3d);
      *(undefined1 *)(iVar1 + 0x5d) = 3;
    }
    if (iVar8 == 2) {
      iVar1 = x012_unit_path_to(0x80);
      iVar2 = x012_unit_path_to(0x93);
      *(undefined4 *)(iVar1 + 0xc) = *(undefined4 *)(iVar2 + 0xc);
      iVar1 = x012_unit_path_to(0x80);
      iVar2 = x012_unit_path_to(0x93);
      *(undefined4 *)(iVar1 + 0x10) = *(undefined4 *)(iVar2 + 0x10);
      iVar1 = x012_unit_path_to(0x80);
      iVar2 = x012_unit_path_to(0x93);
      *(undefined4 *)(iVar1 + 0x14) = *(undefined4 *)(iVar2 + 0x14);
      iVar1 = x012_unit_path_to(0x80);
      *(dword *)(iVar1 + 0x3c) = 0x80000000;
      iVar1 = x012_unit_path_to(0x80);
      *(dword *)(iVar1 + 0x40) = 0x80000000;
      iVar1 = x012_unit_path_to(0x80);
      *(dword *)(iVar1 + 0x44) = 0x80000000;
      iVar1 = x012_unit_path_to(0x80);
      iVar2 = x012_unit_path_to(0x93);
      *(undefined2 *)(iVar1 + 8) = *(undefined2 *)(iVar2 + 8);
      FUN_06070480(0x80);
    }
    x012_ai_strategy_item(0x93,0x10000000,0x10000000);
    iVar1 = x002_get_unit_record(0x93);
    *(undefined2 *)(iVar1 + 0x82) = 0;
    FUN_06070480(0x93);
    x007_unit_obj_free(0x93);
    iVar1 = x002_get_unit_record(0x93);
    *(undefined1 *)(iVar1 + 0x99) = 0;
    iVar1 = x002_get_unit_record(0x93);
    *(undefined1 *)(iVar1 + 0x98) = 0;
    (*(volatile u32 *)0x06023AF4) = 0x1e;
    x012_unit_clear_status(0,0,0);
    s1st_fade_wait();
    x012_cost_fill(0x1e);
    iVar1 = x002_get_unit_record(0x80);
    *(undefined1 *)(iVar1 + 0x9a) = 2;
    (*(volatile s8 *)0x06064BFD) = -1;
    (*(volatile u8 *)0x06064BFC) = '\0';
    s1st_task_add(FN(0x0605EE6C),0x100);
    if (iVar8 == 0) {
      x012_e41(0x3d,1);
      x012_cost_fill(0x5a);
      x012_e19(0x3d,0x80);
      x012_cost_fill(0x14);
    }
    if (iVar8 != 2) {
      return;
    }
    x012_e41(0x80,1);
    x012_cost_fill(0x5a);
    x012_e19(0x80,0x80);
    x012_cost_fill(0x14);
    x012_round_begin(-1,0x80,0xb4);
    x012_cost_fill(0x5a);
    while (((*(volatile s8 *)0x06064BFD) != -1 || ((*(volatile u8 *)0x06064BFC) != '\0'))) {
      s1st_wait_frames(1);
    }
    x012_e41(0x80,0);
    s1st_task_remove(FN(0x0605EE6C));
    x012_unit_clear_status(0,0,0);
    s1st_fade_wait();
    x002_flag_set(0x281);
  }
}

