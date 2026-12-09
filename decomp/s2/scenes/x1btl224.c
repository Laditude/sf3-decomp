/* X1BTL224.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#include "rogan_joins.h"    /* OPT_ROGAN_JOINS: ROGAN_ABSENT (the joined flag hides him as flag 0x518 clear does) */

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x006_45E20 ((s32 (*)())0x06043E50)
#define x007_unit_vanish ((s32 (*)())0x060545C0)
#define f_0605E1EC ((s32 (*)())FN(0x0605E1EC))
#define f_0605E290 ((s32 (*)())FN(0x0605E290))
#define f_0605E310 ((s32 (*)())FN(0x0605E310))
#define f_0605E450 ((s32 (*)())FN(0x0605E450))
#define f_0605EB18 ((s32 (*)())FN(0x0605EB18))
#define f_0605EC98 ((s32 (*)())FN(0x0605EC98))
#define f_0606000C ((s32 (*)())FN(0x0606000C))
#define f_060600A4 ((s32 (*)())FN(0x060600A4))
#define f_0606011C ((s32 (*)())FN(0x0606011C))
#define f_06060660 ((s32 (*)())FN(0x06060660))
#define f_06060D18 ((s32 (*)())FN(0x06060D18))
undefined4 f_0605E534(void);
undefined4 f_0605E598(int param_1,int param_2,int param_3,int param_4);
undefined4 f_0605E894(void);
undefined4 f_0605E8CC(void);
int f_0605E97C(uint param_1,undefined4 param_2,int param_3,int param_4);
undefined4 f_0605E9E8(void);
undefined4 f_0605EE9C(void);
undefined4 f_0605EED0(void);
void f_0605EF4C(void);
void f_0605F054(void);
void f_0605F15C(void);
undefined4 f_06060240(short param_1);
undefined1 f_060603BC(short param_1);
bool f_06060484(undefined2 param_1,short param_2,short param_3);
undefined4 f_06060508(void);
void f_0606057C(void);

ORIG(0x0605E534) undefined4 f_0605E534(void)
{
  int iVar1;
  
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x02') {
    iVar1 = x002_flag_test(0x904);
    if ((iVar1 == 0) && (iVar1 = x002_flag_test(0x200), iVar1 != 0)) {
      ((s32 (*)())f_0605EC98)(0x78);
    }
  }
  return 0;
}

ORIG(0x0605E598) undefined4 f_0605E598(int param_1,int param_2,int param_3,int param_4)
{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  code *pcVar4;
  uint a1;
  int unaff_r8;
  int unaff_r9;
  int unaff_r10;
  int unaff_r11;
  int unaff_r12;
  int unaff_r13;
  int in_pr;
  
  iVar1 = f_0605EED0();
  if (iVar1 == 0) {
    pcVar4 = (code *)FN(0x0605EF4C);
  }
  else {
    pcVar4 = (code *)FN(0x0605F054);
  }
  (*pcVar4)();
  iVar1 = f_0605E1EC(param_1);
  if (iVar1 != 0) {
    iVar2 = x002_flag_test(0x933);
    if (iVar2 != 0) {
      x002_flag_set(0x22d);
    }
    iVar2 = x002_flag_test(0x22d);
    if (iVar2 != 0) {
      a1 = 4;
      if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x04') {
        a1 = (uint)*(byte *)((*(volatile u32 *)0x0602A054) + 0x102);
      }
      iVar1 = x012_unit_move_to_group(param_1,a1,iVar1);
      x007_unit_vanish(param_1);
      param_2 = 0xf;
      s1st_debug_print(0x605e580,0xf,0xf);
      param_3 = 0xf;
      if (iVar1 == 0) {
        param_2 = 0xf;
        s1st_debug_print(0x605e58c,0xf,0xf);
        iVar1 = x002_get_unit_record(param_1);
        *(undefined2 *)(iVar1 + 0x82) = 0;
        *(undefined1 *)(iVar1 + 0x99) = 0;
      }
    }
  }
  iVar1 = x002_flag_test(0x933);
  if (iVar1 == 0) {
    iVar1 = f_0605E290();
    if (iVar1 == 0) {
      f_0605E310();
      x002_cutscene_begin();
      (*(volatile u32 *)0x06023B04) = 0x9a1;
      param_2 = 0x80;
      x012_e19(-1,0x80,param_3,param_4);
      x002_cutscene_end();
    }
  }
  iVar1 = x002_get_unit_record(0x81);
  if ((*(short *)(iVar1 + 0x82) < 2) &&
     (iVar1 = x002_get_unit_record(0x80), *(short *)(iVar1 + 0x82) < 2)) {
    ((s32 (*)())f_0605EB18)();
    uVar3 = 1;
  }
  else {
    iVar1 = x002_get_unit_record(0x95);
    if (*(short *)(iVar1 + 0x82) == 0) {
      x002_cutscene_begin();
      x012_ai_move_and_act
                (0x95,param_2,param_3,param_4,in_pr,unaff_r13,unaff_r12,unaff_r11,unaff_r10,unaff_r9
                 ,unaff_r8);
      x002_cutscene_end();
      x002_flag_set(0x901);
      x002_flag_clear(0x903);
      iVar1 = x002_flag_test(0x904);
      if (iVar1 == 1) {
        x002_flag_set(0x933);
        uVar3 = 2;
      }
      else {
        uVar3 = 2;
      }
    }
    else {
      iVar1 = x002_flag_test(0x201);
      if (iVar1 == 0) {
        iVar1 = x002_get_unit_record(0x81);
        if (*(short *)(iVar1 + 0x82) < 1) {
          x002_flag_set(0x201);
          x002_flag_set(0x903);
          x002_cutscene_begin();
          (*(volatile u32 *)0x06023B04) = 0x990;
          iVar1 = 1;
          x012_unit_has_held_triggers(0x81, 0x1);
          x012_ai_return_home(0x81,iVar1,param_3,param_4);
          x012_e19(0x81,0x80,param_3,param_4);
          iVar1 = 1;
          x012_unit_has_held_triggers(0x81, 0x1);
          x012_ai_return_home(0x81,iVar1,param_3,param_4);
          x012_e19(0x81,0x80,param_3,param_4);
          iVar1 = 1;
          x012_unit_has_held_triggers(0x81, 0x1);
          x012_ai_return_home(0x81,iVar1,param_3,param_4);
          x012_unit_set_trigger_mask(0x81,0x80);
          x012_e19(0x81,0x80,param_3,param_4);
          x002_cutscene_end();
          iVar1 = x002_get_unit_record(0x80);
          *(undefined1 *)(iVar1 + 0x9a) = 0xb;
        }
        else {
          iVar1 = x002_get_unit_record(0x80);
          if (*(short *)(iVar1 + 0x82) < 1) {
            x002_flag_set(0x201);
            iVar1 = x002_get_unit_record(0x81);
            *(undefined1 *)(iVar1 + 0x9a) = 0xb;
            x002_cutscene_begin();
            (*(volatile u32 *)0x06023B04) = 0x993;
            iVar1 = 1;
            x012_unit_has_held_triggers(0x80, 0x1);
            x012_ai_return_home(0x80,iVar1,param_3,param_4);
            x012_e19(0x80,0x80,param_3,param_4);
            iVar1 = 1;
            x012_unit_has_held_triggers(0x80, 0x1);
            x012_ai_return_home(0x80,iVar1,param_3,param_4);
            x012_e19(0x80,0x80,param_3,param_4);
            x012_unit_set_trigger_mask(0x80,0x81);
            x012_e19(0x80,0x80,param_3,param_4);
            x002_cutscene_end();
          }
        }
      }
      f_0605E450();
      uVar3 = 0;
    }
  }
  return uVar3;
}

ORIG(0x0605E894) undefined4 f_0605E894(void)
{
  int iVar1;
  
  x002_flag_clear(0x903);
  iVar1 = x002_flag_test(0x904);
  if (iVar1 == 1) {
    x002_flag_set(0x933);
  }
  return 0;
}

ORIG(0x0605E8CC) undefined4 f_0605E8CC(void)
{
  int iVar1;
  
  x002_flag_clear(0x903);
  iVar1 = x002_flag_test(0x904);
  if (iVar1 == 1) {
    x002_flag_set(0x933);
  }
  return 0;
}

ORIG(0x0605E97C) int f_0605E97C(uint param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  int iVar2;
  
  iVar1 = f_0605E1EC();
  if (param_1 == *(byte *)((*(volatile u32 *)0x0602A054) + 0x100)) {
    iVar2 = 0;
    if (iVar1 != 0) {
      x002_cutscene_begin();
      (*(volatile u32 *)0x06023B04) = 0x99c;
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

ORIG(0x0605E9E8) undefined4 f_0605E9E8(void)
{
  int iVar1;
  
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x02') {
    iVar1 = x002_flag_test(0x904);
    if (iVar1 == 0) {
      (*(volatile u8 *)0x060B6D39) = 0;
      (*(volatile u8 *)0x060B869C) = 0x3a;
    }
    else {
      iVar1 = f_0606000C(0xf7);
      *(undefined1 *)(iVar1 + 0x5c) = 0;
      iVar1 = f_0606000C(0xf8);
      *(undefined1 *)(iVar1 + 0x5c) = 0;
      iVar1 = f_0606000C(0xf6);
      *(undefined1 *)(iVar1 + 0x5c) = 0;
      (*(volatile u8 *)0x060B6D39) = 2;
      (*(volatile u8 *)0x060B869C) = 0x6a;
      (*(volatile u8 *)0x060B712F) = 2;
      (*(volatile u8 *)0x060B8897) = 0x6a;
      (*(volatile u8 *)0x060B7131) = 2;
      (*(volatile u8 *)0x060B8898) = 0x6a;
    }
  }
  else {
    (*(volatile u8 *)0x060B608B) = 2;
    (*(volatile u8 *)0x060B8045) = 0x6a;
    (*(volatile u8 *)0x060B6831) = 2;
    (*(volatile u8 *)0x060B8418) = 0x6b;
    (*(volatile u8 *)0x060B68B1) = 2;
    (*(volatile u8 *)0x060B8458) = 0x6b;
    (*(volatile u8 *)0x060B8552) = 0x69;
    (*(volatile u8 *)0x060B8592) = 0x69;
    iVar1 = x002_flag_test(0x202);
    if ((iVar1 == 0) || (iVar1 = f_0605EED0(), iVar1 != 0)) {
      x002_flag_set(0x202);
      f_0605F15C();
    }
    x006_45E20();
  }
  return 0;
}

ORIG(0x0605EE9C) undefined4 f_0605EE9C(void)
{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = x002_flag_test(0x904);
  uVar2 = 0;
  if (iVar1 != 0) {
    x002_flag_clear(0x22d);
    uVar2 = ((s32 (*)())f_0605E9E8)(0);
  }
  return uVar2;
}

ORIG(0x0605EED0) undefined4 f_0605EED0(void)
{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x04') {
    do {
      iVar1 = (int)*(short *)(iVar2 * 2 + (*(volatile u32 *)0x0602A054) + 0x2c);
      if (iVar1 == -1) {
        return 1;
      }
      if (((iVar1 != 0x3c) &&
          (iVar1 = x002_get_unit_record(iVar1), *(char *)(iVar1 + 0x98) == '\x04')) &&
         ((*(uint *)(iVar1 + 0x7c) & 0xff00ff00) == 0x8000400)) {
        return 0;
      }
      iVar2 = iVar2 + 1;
    } while (iVar2 < 100);
  }
  return 1;
}

ORIG(0x0605EF4C) void f_0605EF4C(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x203);
  if ((iVar1 == 0) && (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x04')) {
    f_060600A4(0x4000,0x6060fd4);
    f_060600A4(0x4001,0x6061064);
    f_060600A4(0x4002,0x6061034);
    f_060600A4(0x4003,0x6061034);
    f_060600A4(0x4004,0x6061064);
    f_060600A4(0x4005,0x6061034);
    s1st_sound_cmd(0x232);
    f_0606011C(0x4005);
    x002_flag_set(0x203);
    (*(volatile u8 *)0x060B638B) = 10;
    (*(volatile u8 *)0x060B638D) = 10;
    (*(volatile u8 *)0x060B6607) = 10;
    (*(volatile u8 *)0x060B6687) = 10;
    (*(volatile u8 *)0x060B6809) = 10;
    (*(volatile u8 *)0x060B6889) = 10;
    (*(volatile u8 *)0x060B6819) = 10;
    (*(volatile u8 *)0x060B6899) = 10;
    (*(volatile u8 *)0x060B6A97) = 10;
    (*(volatile u8 *)0x060B6B17) = 10;
    (*(volatile u8 *)0x060B6A9F) = 10;
    (*(volatile u8 *)0x060B6B1F) = 10;
  }
  return;
}

ORIG(0x0605F054) void f_0605F054(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x203);
  if ((iVar1 != 0) && (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x04')) {
    f_060600A4(0x4000,0x6061004);
    f_060600A4(0x4001,0x6061034);
    f_060600A4(0x4002,0x6061064);
    f_060600A4(0x4003,0x6061064);
    f_060600A4(0x4004,0x6061034);
    f_060600A4(0x4005,0x6061064);
    s1st_sound_cmd(0x233);
    (*(volatile u8 *)0x060B638B) = 0;
    (*(volatile u8 *)0x060B638D) = 0;
    (*(volatile u8 *)0x060B6607) = 0;
    (*(volatile u8 *)0x060B6687) = 0;
    (*(volatile u8 *)0x060B6809) = 0;
    (*(volatile u8 *)0x060B6889) = 0;
    (*(volatile u8 *)0x060B6819) = 0;
    (*(volatile u8 *)0x060B6899) = 0;
    (*(volatile u8 *)0x060B6A97) = 0;
    (*(volatile u8 *)0x060B6B17) = 0;
    (*(volatile u8 *)0x060B6A9F) = 0;
    (*(volatile u8 *)0x060B6B1F) = 0;
    f_0606011C(0x4005);
    x002_flag_clear(0x203);
  }
  return;
}

ORIG(0x0605F15C) void f_0605F15C(void)
{
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x04') {
    f_060600A4(0x4000,0x60610c4);
    f_060600A4(0x4001,0x60610f4);
    f_060600A4(0x4002,0x6061124);
    f_060600A4(0x4003,0x6061124);
    f_060600A4(0x4004,0x60610f4);
    f_060600A4(0x4005,0x6061124);
    (*(volatile u8 *)0x060B638B) = 0;
    (*(volatile u8 *)0x060B638D) = 0;
    (*(volatile u8 *)0x060B6607) = 0;
    (*(volatile u8 *)0x060B6687) = 0;
    (*(volatile u8 *)0x060B6809) = 0;
    (*(volatile u8 *)0x060B6889) = 0;
    (*(volatile u8 *)0x060B6819) = 0;
    (*(volatile u8 *)0x060B6899) = 0;
    (*(volatile u8 *)0x060B6A97) = 0;
    (*(volatile u8 *)0x060B6B17) = 0;
    (*(volatile u8 *)0x060B6A9F) = 0;
    (*(volatile u8 *)0x060B6B1F) = 0;
    f_0606011C(0x4005);
  }
  return;
}

ORIG(0x06060240) undefined4 f_06060240(short param_1)
{
  short sVar2;
  int iVar1;
  undefined1 uVar3;
  int a0;
  
  a0 = (int)param_1;
  switch(a0) {
  case 0x81:
    iVar1 = x012_AI(5,0,0,0,0);
    if (((iVar1 != 1) && (iVar1 = x012_AI(1,0,0,0,0), iVar1 != 0)) &&
       (iVar1 = x012_AI(0,0,0,0,0), iVar1 != 1)) {
      return 0;
    }
    uVar3 = 1;
    break;
  default:
    goto switchD_06060264_caseD_82;
  case 0x87:
  case 0x88:
    iVar1 = x012_AI(5,0,0,0,0);
    if (((iVar1 != 1) || (iVar1 = x012_AI(((s32)(iVar1 == 1)),0,0,0,0), iVar1 != 0)) &&
       (iVar1 = x012_AI(0,0,0,0,0), iVar1 != 1)) {
      return 0;
    }
    uVar3 = 1;
    break;
  case 0x92:
  case 0x93:
  case 0x94:
    iVar1 = x002_get_unit_record(0x95);
    sVar2 = f_06060660(5,(u8)(*(undefined1 *)(iVar1 + 0x7c)),(u8)(*(undefined1 *)(iVar1 + 0x7e)));
    uVar3 = sVar2 == 1;
    if (!(bool)uVar3) {
      iVar1 = x012_AI(0,0,0,0,0);
      if (iVar1 != 1) {
        return 0;
      }
      goto LAB_06060396;
    }
    break;
  case 0x9c:
    iVar1 = x002_get_unit_record((s16)(a0));
    if ((*(uint *)(iVar1 + 0x74) & 0xf) != 1) {
      return 0;
    }
    iVar1 = x002_flag_test(0x203);
    if (iVar1 == 0) {
      return 0;
    }
LAB_06060396:
    uVar3 = 2;
  }
  x012_unit_set_ai_mode((s16)(a0),(int)uVar3);
switchD_06060264_caseD_82:
  return 0;
}

ORIG(0x060603BC) undefined1 f_060603BC(short param_1)
{
  u32 pipe_frame[43];   /* the stack locals at Ghidra's offsets */
  bool bVar1;
  int iVar2;
  
  iVar2 = (int)param_1;
  if (iVar2 < 0x90) {
    if (iVar2 < 0x8e) {
      return 0;
    }
    iVar2 = x002_get_unit_record(iVar2);
    bVar1 = 0x7f < *(byte *)(iVar2 + 0x98);
    if (!bVar1) {
      return 0;
    }
    iVar2 = x012_AI((uint)bVar1,0,0,0,0);
    if (((iVar2 == 0) && (iVar2 = x012_AI(3,0,0,0,0), iVar2 == 0)) &&
       (iVar2 = x012_AI(6,0,0,0,0), iVar2 == 0)) {
      return 1;
    }
    x012_AI(8,0,0,(int)((word *)((u8 *)pipe_frame + 0x0)),(int)((short *)((u8 *)pipe_frame + 0x94)));
    iVar2 = 0;
    if (0 < ((short *)((u8 *)pipe_frame + 0x94))[0]) {
      do {
        if (((word *)((u8 *)pipe_frame + 0x0))[iVar2] == 0x95) {
          return 1;
        }
        iVar2 = (int)(short)((short)iVar2 + 1);
      } while (iVar2 < ((short *)((u8 *)pipe_frame + 0x94))[0]);
    }
  }
  return 0;
}

ORIG(0x06060484) bool f_06060484(undefined2 param_1,short param_2,short param_3)
{
  short sVar1;
  undefined4 uVar2;
  
  switch(param_1) {
  case 0x8e:
  case 0x8f:
    uVar2 = 1;
    break;
  case 0x90:
  case 0x91:
    uVar2 = 0;
    break;
  default:
    return true;
  }
  sVar1 = f_06060660(uVar2,(int)param_2,(int)param_3);
  return sVar1 != 0;
}

ORIG(0x06060508) undefined4 f_06060508(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x518);
  ROGAN_ABSENT(iVar1);
  if (iVar1 == 0) {
    iVar1 = x002_get_unit_record(0x96);
    *(undefined2 *)(iVar1 + 0x82) = 0;
    *(undefined1 *)(iVar1 + 0x99) = 0;
  }
  f_06060D18(BANK_ITEM_S2(ITEM_S2_RUIN_MAP_5),0x933);
  return 1;
}

ORIG(0x0606057C) void f_0606057C(void)
{
  u32 pipe_frame[43];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  
  ((short *)((u8 *)pipe_frame + 0x94))[0] = 0;
  iVar1 = x012_AI(9,0,0,(int)((short *)((u8 *)pipe_frame + 0x0)),(int)((short *)((u8 *)pipe_frame + 0x94)));
  if (iVar1 == 1) {
LAB_060605a6:
    iVar1 = x002_flag_set(0x200);
  }
  else {
    iVar2 = 0;
    if (0 < ((short *)((u8 *)pipe_frame + 0x94))[0]) {
      do {
        if (0x94 < ((short *)((u8 *)pipe_frame + 0x0))[iVar2]) goto LAB_060605a6;
        iVar1 = (int)(short)((short)iVar2 + 1);
        iVar2 = iVar1;
      } while (iVar1 < ((short *)((u8 *)pipe_frame + 0x94))[0]);
    }
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
undefined4 f_0605E90C(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
int f_0605EBE8(undefined4 param_1,undefined4 param_2,int param_3,int param_4);

ORIG(0x0605E90C) undefined4 f_0605E90C(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  dword dVar2;
  
  iVar1 = x002_flag_test(0x903);
  if (iVar1 == 0) {
    iVar1 = x002_get_unit_record(0x80);
    if (0 < *(short *)(iVar1 + 0x82)) {
      dVar2 = 0x999;
      goto LAB_0605e934;
    }
  }
  dVar2 = 0x99a;
LAB_0605e934:
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = dVar2;
  x012_e19(0x3c,0x80);
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605EBE8) int f_0605EBE8(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x9a0;
  x012_e19(-1,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x007_object_id_alloc ((s32 (*)())0x06054530)
#define x007_statics_place ((s32 (*)())0x06054518)
#define f_0605EC20 ((s32 (*)())FN(0x0605EC20))
#undef f_0605EB18
#undef f_0605EC98
void f_0605EB18(void);
void f_0605EC98(int param_1);

ORIG(0x0605EB18) void f_0605EB18(void)
{
  /* funcdiff: --stub 060701E0=0,060701F8=0,06070180=0,0607024C=0,06070288=0,060700E4=0,06070000=0,06070060=0,06070084=0,06036914=0 --nargs 060701E0=2,060701F8=2,06070180=1,0607024C=2,06070288=0,060700E4=2,06070000=1,06036914=2 --stub-captured */
  /* scene cutscene: x022 exports stubbed, nargs are the real counts */
  int unit;

  unit = 0x81;
  if (x002_flag_test(0x903) != 0) {
    unit = 0x80;
  }
  x002_cutscene_begin();
  x022_camera_follow(unit, 1);
  x022_camera_wait();
  x022_wait(10);
  (*(volatile u32 *)0x06023B04) = 0x996;
  x022_actor_boing(unit, 1);
  x022_actor_wait_script(unit);
  x022_actor_turn_toward(unit, 0x95);
  x022_say(unit, 0x80);
  x003_msg_arg_set(unit, 1);
  x022_say(0x95, 0x80);
  x022_actor_boing(unit, 1);
  x022_actor_wait_script(unit);
  x022_say(unit, 0x80);
  x002_cutscene_end();
}

ORIG(0x0605EC98) void f_0605EC98(int param_1)
{
  /* funcdiff: --stub 060701D4=0,0607015C=0,06070198=0,0607018C=0,0607024C=0,06070288=0,060700C0=0,060700E4=0,06070000=0,06070060=0,06070084=0,06036914=0 --nargs 060701D4=2,0607015C=3,06070198=1,0607018C=3,0607024C=2,06070288=0,060700C0=1,060700E4=2,06070000=1,06036914=2 --stub-captured */
  /* scene cutscene: x022 exports stubbed, nargs are the real counts */
  u32 pipe_frame[2];
  int unit;

  unit = x007_object_id_alloc(param_1);
  if (f_0605EC20(BANK_ITEM_S2(ITEM_S2_RUIN_MAP_5), &pipe_frame[0], &pipe_frame[1]) == 0) {
    if (param_1 == 0x78) {
      return;
    }
    x002_cutscene_begin();
    (*(volatile u32 *)0x06023B04) = 0x9a2;
    s1st_load_wait();
    x022_say(-1, 0x80);
  }
  else {
    x002_flag_set(0x904);
    x002_cutscene_begin();
    x022_portrait_preload(0x3c);
    x007_statics_place(0x60611c4, unit);
    if (param_1 == 0x78) {
      x022_wait(0x28, 0x1);
      (*(volatile u32 *)0x06023B04) = 0x9a3;
    }
    else {
      x003_msg_arg_set(param_1, 1);
      (*(volatile u32 *)0x06023B04) = 0x99d;
      s1st_load_wait();
    }
    x022_say(-1, 0x80);
    (*(u16 **)0x0603CA80)[1] = 0x8000;
    x022_wait(0xf);
    x022_camera_follow(unit, 1);
    (*(volatile u32 *)0x06023B04) = 0x99e;
    x022_camera_wait();
    x022_actor_walk_to(unit, 0x2f00000, 0x4900000);
    x022_actor_hop(unit, 3);
    x022_actor_wait_move(unit);
    x022_wait(5);
    x022_say(unit, 0x80);
    x022_actor_set_speed(unit, 0x30000, 0x10000);
    f_060600A4(0xf7, 0x6064414);
    f_060600A4(0xf8, 0x6064474);
    f_0606011C(0xf7);
    x022_actor_walk_to(unit, 0x2f00000, 0x4500000);
    x022_actor_wait_move(unit);
    x022_wait(10);
    x022_camera_follow(0x14, 1);
    x007_unit_vanish(unit, 0);
    x022_wait(0x1e);
    (*(volatile u32 *)0x06023B04) = 0x99b;
    x022_say(0x3c, 0x80);
    x002_flag_set(0x22d);
    x022_wait(5);
    ((s32 (*)())f_0605E9E8)(0);
  }
  x002_cutscene_end();
}

