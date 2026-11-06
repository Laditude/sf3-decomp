/* X1BTL227.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x007_unit_vanish ((s32 (*)())0x060545C0)
#define f_0605E7C0 ((s32 (*)())0x0605E7C0)
#define f_0605E828 ((s32 (*)())0x0605E828)
#define f_0605EAA4 ((s32 (*)())0x0605EAA4)
#define f_0605EB48 ((s32 (*)())0x0605EB48)
#define f_0605EBC8 ((s32 (*)())0x0605EBC8)
#define f_0605EC5C ((s32 (*)())0x0605EC5C)
#define f_0605ED08 ((s32 (*)())0x0605ED08)
#define f_0605EDE4 ((s32 (*)())0x0605EDE4)
#define f_06060460 ((s32 (*)())0x06060460)
#define f_06060838 ((s32 (*)())0x06060838)
#define f_06060E78 ((s32 (*)())0x06060E78)
#define f_06061388 ((s32 (*)())0x06061388)
#define f_06061A58 ((s32 (*)())0x06061A58)
undefined4 f_0605E1F4(undefined4 param_1,int param_2,int param_3,int param_4);
undefined4 f_0605E2FC(int param_1);
undefined4 f_0605E448(void);
undefined4 f_0605E470(void);
int f_0605E4DC(uint param_1,undefined4 param_2,int param_3,int param_4);
void f_0605E548(void);
undefined4 f_06060694(short param_1);
undefined4 f_06060750(short param_1);
undefined4 f_06060804(void);

ORIG(0x0605E1F4) undefined4 f_0605E1F4(undefined4 param_1,int param_2,int param_3,int param_4)
{
  int iVar1;
  int a0;
  
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x02') {
    iVar1 = x002_flag_test(0x955);
    if (iVar1 != 0) {
      iVar1 = x002_flag_test(0x954);
      if ((iVar1 == 0) && (iVar1 = x002_flag_test(0x302), iVar1 != 0)) {
        x002_cutscene_begin();
        (*(volatile u32 *)0x06023B04) = 0x9b0;
        param_2 = 0x80;
        x012_e19(-1,0x80,param_3,param_4);
        x002_flag_set(0x954);
        ((s32 (*)())f_0605E548)(0);
        x002_cutscene_end();
      }
    }
    iVar1 = x002_flag_test(0x213);
    if ((iVar1 != 0) && (iVar1 = x002_flag_test(0x956), iVar1 == 0)) {
      a0 = 0x1e5;
      iVar1 = f_0605E7C0(0x1e5);
      if (iVar1 != 0) {
        x002_cutscene_begin();
        iVar1 = x012_occ_build(a0,param_2);
        *(undefined1 *)(iVar1 + 0x5d) = 0;
        f_0605E828();
        x002_cutscene_end();
        x002_flag_set(0x22d);
        x002_flag_set(0x934);
      }
    }
  }
  return 0;
}

ORIG(0x0605E2FC) undefined4 f_0605E2FC(int param_1)
{
  int iVar1;
  undefined1 uVar2;
  
  f_0605EDE4();
  f_06060E78(param_1);
  iVar1 = f_0605EAA4(param_1);
  if (iVar1 != 0) {
    uVar2 = 4;
    if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x04') {
      uVar2 = *(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x102);
    }
    iVar1 = x012_unit_move_to_group(param_1,(int)uVar2,iVar1);
    x007_unit_vanish(param_1);
    if (iVar1 == 1) {
      iVar1 = x002_flag_test(0x22d);
      if (iVar1 == 0) {
        s1st_debug_print(0x605e2f0,0x18,0x18);
        x002_flag_set(0x22d);
        x002_flag_set(0x27e);
        x002_flag_set(0x934);
      }
    }
    else {
      s1st_sound_cmd(0x246);
      iVar1 = x002_get_unit_record(param_1);
      *(undefined2 *)(iVar1 + 0x82) = 0;
      *(undefined1 *)(iVar1 + 0x99) = 0;
    }
  }
  if (((*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x04') && (iVar1 = x002_flag_test(0x954), iVar1 == 0))
     && (iVar1 = f_0605EB48(), iVar1 == 0)) {
    f_0605EBC8();
    x002_flag_set(0x302);
  }
  f_0605ED08();
  return 0;
}

ORIG(0x0605E448) undefined4 f_0605E448(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x955);
  if (iVar1 != 0) {
    x002_flag_set(0x954);
  }
  return 0;
}

ORIG(0x0605E470) undefined4 f_0605E470(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x955);
  if (iVar1 != 0) {
    x002_flag_set(0x954);
  }
  return 0;
}

ORIG(0x0605E4DC) int f_0605E4DC(uint param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  int iVar2;
  
  iVar1 = f_0605EAA4();
  if (param_1 == *(byte *)((*(volatile u32 *)0x0602A054) + 0x100)) {
    iVar2 = 0;
    if (iVar1 != 0) {
      x002_cutscene_begin();
      (*(volatile u32 *)0x06023B04) = 0x9b2;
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

ORIG(0x0605E548) void f_0605E548(void)
{
  u32 pipe_frame[13];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  
  ((word *)((u8 *)pipe_frame + 0x0))[0] = 0xff;
  ((word *)((u8 *)pipe_frame + 0x0))[1] = 2;
  ((word *)((u8 *)pipe_frame + 0x0))[2] = 0x2f;
  ((word *)((u8 *)pipe_frame + 0x0))[3] = 0xff;
  ((word *)((u8 *)pipe_frame + 0x0))[4] = 2;
  ((word *)((u8 *)pipe_frame + 0x0))[5] = 0x3c;
  ((word *)((u8 *)pipe_frame + 0x0))[6] = 0xffff;
  (*(undefined2 *)((u8 *)pipe_frame + 0x10)) = 0;
  (*(undefined2 *)((u8 *)pipe_frame + 0x12)) = 2;
  (*(undefined2 *)((u8 *)pipe_frame + 0x14)) = 0x2f;
  (*(undefined2 *)((u8 *)pipe_frame + 0x16)) = 0;
  (*(undefined2 *)((u8 *)pipe_frame + 0x18)) = 2;
  (*(undefined2 *)((u8 *)pipe_frame + 0x1A)) = 0x31;
  (*(undefined2 *)((u8 *)pipe_frame + 0x1C)) = 0xffff;
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x02') {
    iVar1 = x002_flag_test(0x955);
    if (iVar1 == 0) {
      (*(volatile u8 *)0x060B6185) = 0;
      (*(volatile u8 *)0x060B80C2) = 0x3a;
    }
    else {
      f_0605EC5C(2,3);
      x002_flag_set(0x934);
      iVar1 = f_06060460(0x118);
      *(undefined1 *)(iVar1 + 0x5c) = 0;
      ((word *)((u8 *)pipe_frame + 0x0))[3] = 2;
    }
    f_06061388(((word *)((u8 *)pipe_frame + 0x0)));
    f_06061A58(&(*(undefined2 *)((u8 *)pipe_frame + 0x10)));
  }
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x04') {
    (*(volatile u8 *)0x060B6151) = 2;
    (*(volatile u8 *)0x060B80A8) = 0x6a;
    (*(volatile u8 *)0x060B87F0) = 0x6e;
    (*(volatile u8 *)0x060B87F5) = 0x6f;
    (*(volatile u8 *)0x060B87F6) = 0x6f;
  }
  return;
}

ORIG(0x06060694) undefined4 f_06060694(short param_1)
{
  int iVar1;
  int a1;
  
  switch((int)param_1) {
  case 0x8e:
    iVar1 = x002_flag_test(0x952);
    a1 = 0xf;
    if (iVar1 != 0) {
LAB_06060718:
      x012_unit_set_ai_mode((s16)((int)param_1),a1);
      return 0;
    }
    break;
  case 0x8f:
    iVar1 = x002_get_unit_record(0x80);
    a1 = 0xf;
    if (*(short *)(iVar1 + 0x82) != *(short *)(iVar1 + 0x10)) goto LAB_06060718;
    break;
  case 0x90:
    iVar1 = x002_get_unit_record(0x80);
    a1 = 1;
    if (*(short *)(iVar1 + 0x82) != *(short *)(iVar1 + 0x10)) goto LAB_06060718;
    break;
  case 0x97:
  case 0x98:
  case 0x99:
    x002_flag_set(0x934);
  }
  return 0;
}

ORIG(0x06060750) undefined4 f_06060750(short param_1)
{
  char cVar1;
  int iVar2;
  char *pcVar3;
  
  if (param_1 == 0x8a) {
    iVar2 = x002_get_unit_record(0x8a);
    if (0x7f < *(byte *)(iVar2 + 0x98)) {
      iVar2 = x002_flag_test(0x952);
      if (iVar2 == 0) {
        return 0;
      }
      return 1;
    }
    iVar2 = x002_get_unit_record(0x8a);
    if (0 < *(short *)(iVar2 + 0x82)) {
      return 0;
    }
    pcVar3 = (char *)x002_get_unit_record(0x8a);
    cVar1 = *pcVar3;
    *pcVar3 = cVar1 + -1;
    if (((char)(cVar1 + -1) == '\0') && ((pcVar3[0x47] & 3U) < 3)) {
      return 1;
    }
  }
  return 0;
}

ORIG(0x06060804) undefined4 f_06060804(void)
{
  f_06060838(0x1e5,0x9d3);
  return 1;
}

