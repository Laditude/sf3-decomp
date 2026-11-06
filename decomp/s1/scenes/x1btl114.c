/* X1BTL114.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_callbacks_reset ((s32 (*)())0x06010BA8)
#define s1st_dsp_release ((s32 (*)())0x060150F0)
#define s1st_hook_reset ((s32 (*)())0x06010708)
#define s1st_task_off ((s32 (*)())0x060150CC)
#define x005_camera_shake ((s32 (*)())0x0603CAB0)
#define x007_map_reset ((s32 (*)())0x060545CC)
#define x007_unit_vanish ((s32 (*)())0x060545C0)
#define x012_block_hostiles ((s32 (*)())0x06070378)
#define f_0605E258 ((s32 (*)())0x0605E258)
#define f_0605E2FC ((s32 (*)())0x0605E2FC)
#define f_0605E37C ((s32 (*)())0x0605E37C)
#define f_0605EF34 ((s32 (*)())0x0605EF34)
#define f_0605EFE8 ((s32 (*)())0x0605EFE8)
#define f_0605F1D8 ((s32 (*)())0x0605F1D8)
#define f_0605F338 ((s32 (*)())0x0605F338)
#define f_060606C8 ((s32 (*)())0x060606C8)
#define f_06060794 ((s32 (*)())0x06060794)
#define f_06061FE4 ((s32 (*)())0x06061FE4)
#define f_060620F4 ((s32 (*)())0x060620F4)
#define f_06065310 ((s32 (*)())0x06065310)
undefined4 f_0605E7EC(void);
undefined4 f_0605E900(undefined4 param_1,int param_2);
undefined4 f_0605EA38(int param_1);
int f_0605ECC8(uint param_1,undefined4 param_2,int param_3,int param_4);
void f_0605ED34(void);
undefined1 f_06060548(short param_1);
undefined4 f_06060610(word param_1);
undefined4 f_06060650(undefined4 param_1,undefined4 param_2,word *param_3);

ORIG(0x0605E7EC) undefined4 f_0605E7EC(void)
{
  u32 pipe_frame[8];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  
  (*(undefined2 *)((u8 *)pipe_frame + 0x0)) = 0;
  (*(undefined2 *)((u8 *)pipe_frame + 0x2)) = 1;
  (*(undefined2 *)((u8 *)pipe_frame + 0x4)) = 1;
  (*(undefined2 *)((u8 *)pipe_frame + 0x6)) = 1;
  (*(undefined2 *)((u8 *)pipe_frame + 0x8)) = 0xffff;
  iVar1 = x002_flag_test(0x48a);
  if (iVar1 == 0) {
    x007_map_reset();
    x012_range_from_cost((int)&(*(undefined2 *)((u8 *)pipe_frame + 0x0)),0x2d0000);
    x012_battle_deploy();
    ((s32 (*)())f_0605EFE8)();
    x002_flag_set(0x48a);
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

ORIG(0x0605E900) undefined4 f_0605E900(undefined4 param_1,int param_2)
{
  int iVar1;
  dword a1;
  dword a2;
  int a0;
  
  iVar1 = x002_flag_test(0x300);
  if (iVar1 != 0) {
    x002_flag_clear(0x300);
    x002_cutscene_begin();
    ((s32 (*)())f_0605EF34)(0);
    x002_cutscene_end();
  }
  iVar1 = x002_flag_test(0x283);
  if ((iVar1 == 0) && (iVar1 = x002_flag_test(0x285), iVar1 == 1)) {
    ((s32 (*)())f_0605F1D8)();
    x002_flag_set(0x283);
  }
  a0 = 0x284;
  iVar1 = x002_flag_test(0x284);
  if (iVar1 == 0) {
    iVar1 = x002_get_unit_record(0x95);
    if ((*(short *)(iVar1 + 0x82) < 1) &&
       (iVar1 = x002_get_unit_record(0x80), 0 < *(short *)(iVar1 + 0x82))) {
      x002_cutscene_begin();
      x012_tile_is_free(0xf0,param_2);
      x005_camera_shake(0x80000,4);
      s1st_sound_cmd(0x218);
      a2 = 0x2d00000;
      a1 = 0xff380000;
      f_06061FE4(0x5900000,0xff380000,0x2d00000,0x600000,0x6666,0x78);
      x002_flag_set(0x284);
      x012_block_hostiles(a0,a1,a2);
      x005_camera_shake(0,0);
      f_0605F338();
      x002_cutscene_end();
    }
  }
  return 0;
}

ORIG(0x0605EA38) undefined4 f_0605EA38(int param_1)
{
  short sVar3;
  int iVar1;
  uint uVar2;
  undefined1 uVar4;
  
  f_060620F4();
  sVar3 = f_06060794();
  if (sVar3 != 0) {
    iVar1 = x002_get_unit_record(0x80);
    *(undefined1 *)(iVar1 + 0x99) = 0;
  }
  uVar2 = f_0605E258(param_1);
  if (((uVar2 & 0xffff) != 0) && (iVar1 = x002_flag_test(0x22d), iVar1 != 0)) {
    uVar4 = 4;
    if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x04') {
      uVar4 = *(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x102);
    }
    iVar1 = x012_unit_move_to_group(param_1,(int)uVar4,uVar2 & 0xffff);
    x007_unit_vanish(param_1);
    if (iVar1 == 0) {
      iVar1 = x002_get_unit_record(param_1);
      *(undefined2 *)(iVar1 + 0x82) = 0;
      *(undefined1 *)(iVar1 + 0x99) = 0;
    }
  }
  iVar1 = f_0605E2FC();
  if (iVar1 == 0) {
    f_0605E37C();
    x002_flag_set(0x300);
  }
  return 0;
}

ORIG(0x0605ECC8) int f_0605ECC8(uint param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  int iVar2;
  
  iVar1 = f_0605E258();
  if (param_1 == *(byte *)((*(volatile u32 *)0x0602A054) + 0x100)) {
    iVar2 = 0;
    if (iVar1 != 0) {
      x002_cutscene_begin();
      (*(volatile u32 *)0x06023B04) = 0x9bc;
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

ORIG(0x0605ED34) void f_0605ED34(void)
{
  int iVar1;
  code *pcVar2;
  
  iVar1 = x002_flag_test(0x551);
  if (iVar1 == 0) {
    iVar1 = x002_flag_test(0x550);
    if (iVar1 == 0) {
      return;
    }
    pcVar2 = (code *)0x605eecc;
  }
  else {
    pcVar2 = (code *)0x605ef00;
  }
  (*pcVar2)(0x1e,0x23);
  return;
}

ORIG(0x06060548) undefined1 f_06060548(short param_1)
{
  int iVar1;
  int iVar2;
  undefined1 uVar3;
  int iVar4;
  short sVar5;
  
  if (param_1 == 0x96) {
    iVar1 = x002_flag_test(0x283);
    uVar3 = 0;
    if (iVar1 == 0) {
      sVar5 = 0;
      iVar1 = 0x80;
      do {
        iVar2 = x002_get_unit_record(iVar1);
        iVar4 = (iVar1 + -0x80) * 4;
        if (((ushort)*(byte *)(iVar2 + 0x7c) == *(ushort *)(iVar4 + 0x6065310)) &&
           (iVar2 = x002_get_unit_record(iVar1),
           (ushort)*(byte *)(iVar2 + 0x7e) == *(ushort *)(f_06065310 + iVar4 + 2))) {
          sVar5 = sVar5 + 1;
        }
        iVar1 = (int)(short)((short)iVar1 + 1);
      } while (iVar1 < 0x86);
      uVar3 = 0;
      if (sVar5 == 6) {
        iVar1 = x002_get_unit_record(0x96);
        uVar3 = 0;
        if (0x7f < *(byte *)(iVar1 + 0x98)) {
          uVar3 = 1;
        }
      }
    }
  }
  else {
    uVar3 = 0;
  }
  return uVar3;
}

ORIG(0x06060610) undefined4 f_06060610(word param_1)
{
  short sVar2;
  undefined4 uVar1;
  word *in_stack_00000008;
  
  if (param_1 == 0x96) {
    sVar2 = f_060606C8(param_1 == 0x96,0);
    uVar1 = 0xffffffff;
    if (sVar2 == 1) {
      *in_stack_00000008 = 0x84;
      in_stack_00000008[1] = 0xffff;
      uVar1 = 1;
    }
  }
  else {
    uVar1 = 0xffffffff;
  }
  return uVar1;
}

ORIG(0x06060650) undefined4 f_06060650(undefined4 param_1,undefined4 param_2,word *param_3)
{
  short sVar2;
  undefined4 uVar1;
  
  sVar2 = f_060606C8(1,0);
  if (sVar2 == 1) {
    *param_3 = 0x85;
    param_3[1] = 0x80;
    param_3[2] = 0x81;
    param_3[3] = 0x82;
    param_3[4] = 0x83;
    param_3[5] = 0x84;
    param_3[6] = 0xffff;
    f_060606C8(0,0);
    uVar1 = 6;
  }
  else {
    f_060606C8(0);
    uVar1 = 0xffffffff;
  }
  return uVar1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#undef f_0605EF34
void f_0605EF34(void);

ORIG(0x0605EF34) void f_0605EF34(void)
{
  int iVar1;
  dword a3;
  dword a2;
  int unaff_r10;
  int in_pr;
  
  iVar1 = x002_flag_test(0x551);
  if (iVar1 == 0) {
    x002_flag_set(0x551);
    x002_flag_clear(0x301);
    a2 = 0x4700000;
    x012_ai_return_home_ex(0x3d00000,-1,0x4700000,1,in_pr,unaff_r10);
    x012_occ_clear();
    a3 = 0x300000;
    f_06061FE4(0x3d00000,0xff380000,0x4700000,0x300000,0x6666,0x3c);
    (*(volatile u32 *)0x06023B04) = 0x9bf;
    x012_e19(-1,0x80,a2,a3);
    ((s32 (*)())f_0605ED34)(0);
    x002_flag_clear(0x22d);
  }
  return;
}

