/* X1BTL114.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_callbacks_reset ((s32 (*)())FN1ST(0x06010BA8))
#define s1st_dsp_release ((s32 (*)())FN1ST(0x060150F0))
#define s1st_hook_reset ((s32 (*)())FN1ST(0x06010708))
#define s1st_task_off ((s32 (*)())FN1ST(0x060150CC))
#define x005_camera_shake ((s32 (*)())0x0603CAB0)
#define x007_map_reset ((s32 (*)())0x060545CC)
#define x007_unit_vanish ((s32 (*)())0x060545C0)
#define x012_block_hostiles ((s32 (*)())0x06070378)
#define f_0605E258 ((s32 (*)())FN(0x0605E258))
#define f_0605E2FC ((s32 (*)())FN(0x0605E2FC))
#define f_0605E37C ((s32 (*)())FN(0x0605E37C))
#define f_0605EF34 ((s32 (*)())FN(0x0605EF34))
#define f_0605EFE8 ((s32 (*)())FN(0x0605EFE8))
#define f_0605F1D8 ((s32 (*)())FN(0x0605F1D8))
#define f_0605F338 ((s32 (*)())FN(0x0605F338))
#define f_060606C8 ((s32 (*)())FN(0x060606C8))
#define f_06060794 ((s32 (*)())FN(0x06060794))
#define f_06061FE4 ((s32 (*)())FN(0x06061FE4))
#define f_060620F4 ((s32 (*)())FN(0x060620F4))
#define f_06065310 ((s32 (*)())0x06065310)
undefined4 f_0605E7EC(void);
undefined4 f_0605E900(undefined4 param_1,int param_2);
undefined4 f_0605EA38(int param_1);
int f_0605ECC8(uint param_1,undefined4 param_2,int param_3,int param_4);
void f_0605ED34(void);
undefined1 f_06060548(short param_1);
undefined4 f_06060610(word param_1,int param_2,int param_3,int param_4,int param_5,word *param_6);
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
    x022_cutscene_start(0x06062764);
    ((s32 (*)())f_0605EFE8)();
    x002_flag_set(0x48a);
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
    pcVar2 = (code *)FN(0x0605EECC);
  }
  else {
    pcVar2 = (code *)FN(0x0605EF00);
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

ORIG(0x06060610) undefined4 f_06060610(word param_1,int param_2,int param_3,int param_4,int param_5,word *param_6)
{
  short sVar2;
  undefined4 uVar1;
  
  if (param_1 == 0x96) {
    sVar2 = f_060606C8(param_1 == 0x96,0);
    uVar1 = 0xffffffff;
    if (sVar2 == 1) {
      *param_6 = 0x84;
      param_6[1] = 0xffff;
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
    f_060606C8(0,0);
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

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_cos ((s32 (*)())FN1ST(0x060057E0))
#define s1st_fade_142A8 ((s32 (*)())FN1ST(0x060142A8))
#define s1st_sin ((s32 (*)())FN1ST(0x06005804))
#undef f_0605EFE8
#undef f_0605F1D8
int f_0605E4B0(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
undefined4 f_0605EC70(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
bool f_0605ED78(int param_1,int param_2,int param_3,int param_4);
void f_0605EFE8(int param_1,int param_2,int param_3,int param_4);
void f_0605F1D8(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
void f_0605F554(undefined4 param_1,undefined4 param_2,int param_3,int param_4);

ORIG(0x0605E4B0) int f_0605E4B0(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x9c0;
  x012_e19(-1,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605EC70) undefined4 f_0605EC70(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x284);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9c3;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9c4;
  }
  x012_e19(0x3c,0x80);
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605ED78) bool f_0605ED78(int param_1,int param_2,int param_3,int param_4)
{
  int iVar1;
  int iVar2;
  dword a1;
  int a2;
  int a3;


  
  if (param_1 == 1) {
    x002_cutscene_begin();
    s1st_sound_cmd(0x11);
    iVar2 = 0x22d;
    s1st_sound_cmd(0x22d);
    iVar2 = x012_occ_build(iVar2);
    *(undefined1 *)(iVar2 + 0x5d) = 0;
    iVar2 = (*(volatile u32 *)0x06023AF4);
    s1st_fade_142A8((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    iVar1 = x012_unit_path_to(0x96);
    *(undefined1 *)(iVar1 + 0x5d) = 0;
    iVar1 = x012_unit_path_to(0x96);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
    iVar2 = x012_unit_path_to(0x96);
    *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) | 0x40;
    x012_path_dirs(0x96,0x606261c);
    x012_ai_strategy_magic(0x96,1);
    x012_occ_clear();
    a2 = 0xa0;
    a1 = 0x1680000;
    a3 = 0;
    x012_occ_get(0,0x1680000, 0xa0, 0x0);
    x012_tile_is_free(3);
    iVar1 = 0x218;
    iVar2 = iVar1;
    s1st_sound_cmd(0x218);
    x012_block_hostiles(iVar2);
    x012_ai_return_home(0x96);
    x012_tile_is_free(3);
    s1st_sound_cmd(0x218);
    x012_block_hostiles(iVar1);
    x002_flag_set(0x285);
    iVar2 = (*(volatile u32 *)0x06023AF0);
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    x012_unit_is_boss();
    x002_cutscene_end();
  }
  return param_1 == 1;
}

ORIG(0x0605EFE8) void f_0605EFE8(int param_1,int param_2,int param_3,int param_4)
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
  x012_ai_follow_order(0xe0000,0x70000);
  dVar2 = 0x4f00000;
  x012_ai_return_home_ex(0x2700000,0xff390000,0x4f00000,0);
  a3 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0;
  *(*(u16 *volatile *)0x0603CA20) = *a3;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  iVar1 = -0x8000;
  x012_unit_slot_param(1, -0x8000);
  x012_cost_fill(5);
  iVar1 = 0x4000;
  x012_unit_slot_param(1, 0x4000);
  x012_cost_fill(5);
  iVar1 = 0;
  x012_unit_set_trigger_mask(1,0);
  x012_cost_fill(10);
  a1 = 0x80;
  iVar1 = a1;
  x012_e19(1,0x80);
  x012_cost_fill(10);
  x012_e36(1,3);
  iVar1 = 3;
  x012_e36(0x3d,3);
  x012_unit_set_ai_mode(0x3d);
  iVar1 = 1;
  x012_unit_set_trigger_mask(0,1);
  x012_cost_fill(10);
  iVar4 = 0x7000;
  iVar1 = iVar4;
  x012_unit_slot_param(0, 0x7000);
  x012_cost_fill(10);
  iVar1 = a1;
  x012_e19(0,0x80);
  x012_cost_fill(10);
  x012_unit_has_held_triggers(1, 0x2);
  x012_unit_has_held_triggers(0x3d, 0x2);
  x012_unit_slot_param(1,0x7000);
  x012_unit_slot_param(0x3d,0x7000);
  x012_cost_fill(10);
  dVar3 = 0x3700000;
  dVar2 = 0xff3b0000;
  iVar4 = 1;
  x012_ai_return_home_ex(0x4900000,0xff3b0000,0x3700000,1);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x3000;
  x012_occ_clear();
  x012_cost_fill(0x20);
  iVar1 = a1;
  x012_e19(1,0x80);
  x012_cost_fill(10);
  dVar3 = 0x4f00000;
  dVar2 = 0xff390000;
  iVar4 = 1;
  x012_ai_return_home_ex(0x2700000,0xff390000,0x4f00000,1);
  (*(s16 *volatile *)0x0603CA80)[1] = 0;
  x012_occ_clear();
  x012_cost_fill(0x20);
  iVar1 = 0x4000;
  x012_unit_slot_param(0x3d, 0x4000);
  x012_cost_fill(0x20);
  iVar1 = a1;
  x012_e19(0x3d,0x80);
  x012_cost_fill(10);
  iVar1 = 0x3d;
  x012_unit_set_trigger_mask(0,0x3d);
  x012_cost_fill(0x20);
  iVar1 = a1;
  x012_e19(0,0x80);
  x012_cost_fill(10);
  iVar1 = 3;
  x012_e36(0x3d,3);
  x012_unit_set_ai_mode(0x3d);
  x012_e19(0x3d,0x80);
  x012_cost_fill(10);
  return;
}

ORIG(0x0605F1D8) void f_0605F1D8(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  int iVar2;
  dword a2;
  int a1;
  int a1_00;


  
  x002_cutscene_begin();
  a1 = 0x80;
  a1_00 = 0x96;
  iVar1 = a1;
  x012_unit_set_trigger_mask(0x96,0x80);
  iVar2 = 10;
  x012_cost_fill(10);
  (*(volatile u32 *)0x06023B04) = 0x98b;
  iVar1 = x012_occ_build();
  *(undefined1 *)(iVar1 + 0x5d) = 0;
  a2 = 0x2a80000;
  iVar2 = 1;
  x012_ai_return_home_ex(0x5db0000,0xff060000,0x2a80000,1);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x3000;
  x012_occ_clear();
  iVar1 = a1;
  x012_e19(0x96,0x80);
  x012_cost_fill(10);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x96, 0x1);
  x012_cost_fill(10);
  iVar1 = a1;
  x012_e19(0x96,0x80);
  x012_cost_fill(10);
  x012_unit_has_held_triggers(0x96, 0x1);
  iVar1 = a1;
  x012_e19(0x96,0x80);
  x012_cost_fill(10);
  iVar1 = a1;
  x012_unit_set_trigger_mask(0x96,0x80);
  x012_cost_fill(10);
  x012_e19(0x96,0x80);
  x012_cost_fill(10);
  x012_ai_follow_order(0x40000,0x20000);
  iVar1 = 1;
  x012_ai_strategy_magic(0x80,1);
  x012_occ_clear();
  x012_cost_fill(0x20);
  iVar1 = -0x8000;
  x012_unit_slot_param(0x80, -0x8000);
  x012_cost_fill(10);
  iVar1 = 0;
  x012_unit_slot_param(0x80, 0x0);
  x012_cost_fill(10);
  x012_unit_set_trigger_mask(0x80,0x96);
  x012_cost_fill(10);
  s1st_sound_cmd(0xf0);
  x012_cost_fill(0x1e);
  x002_play_scene_music();
  x002_cutscene_end();
  return;
}

ORIG(0x0605F554) void f_0605F554(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  dword dVar5;
  dword dVar6;
  word *pwVar7;
  int iVar8;
  int a0;
  int iVar9;
  short sVar10;
  dword a2;


  
  iVar4 = 3;
  iVar2 = 0x3e;
  x012_e36(0x3e,3);
  (*(volatile u32 *)0x06023B04) = 0x997;
  iVar2 = x012_occ_build();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x012_ai_follow_order(0xe0000,0x70000);
  dVar6 = 0x2b00000;
  x012_ai_return_home_ex(0x5900000,0xff3c0000,0x2b00000,0);
  pwVar7 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x4000;
  *(*(u16 *volatile *)0x0603CA20) = *pwVar7;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  x012_path_dirs(0x3f,0x6062514,dVar6,(int)pwVar7);
  x012_path_dirs(0x40,0x6062514);
  dVar5 = 0x6062484;
  x012_path_dirs(0x3e,0x6062484);
  x012_ai_return_home(0x3f);
  x012_unit_path_to_partial(0x3f,0x110000,0x80000);
  a2 = 0x3700000;
  x012_ai_return_home_ex(0x5200000,0xff240000,0x3700000,1);
  iVar4 = 0;
  (*(s16 *volatile *)0x0603CA80)[1] = 0xd000;
  dVar5 = a2;
  x012_ai_return_home_ex(0x5200000,0xff240000,0x3700000,0);
  iVar2 = (*(volatile u32 *)0x06023AF4);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x012_occ_clear();
  x012_cost_fill(0x40);
  x012_unit_path_to_partial(10,0x20000,0x10000);
  dVar5 = 0x3900000;
  x012_AI(10,0x4900000,0x3900000);
  x012_unit_slot_flags(10);
  iVar2 = 2;
  x012_unit_has_held_triggers(10, 0x2);
  x012_cost_fill(10);
  iVar2 = 0x80;
  x012_e19(10,0x80);
  x012_cost_fill(10);
  x012_unit_set_trigger_mask(1,0);
  iVar2 = 1;
  x012_unit_has_held_triggers(0, 0x1);
  x012_cost_fill(10);
  iVar2 = 0x80;
  x012_e19(0,0x80);
  x012_cost_fill(10);
  s1st_sound_cmd(0xf0);
  (*(volatile u32 *)0x06023AF4) = 0x3c;
  s1st_fade_142A8((*(volatile u32 *)0x06023AF0),0x3c);
  s1st_fade_wait();
  iVar2 = 0x80;
  x012_e19(0x3f,0x80);
  x012_cost_fill(10);
  x012_ai_follow_order(0x40000,0x20000);
  dVar5 = 0xff000000;
  dVar6 = 0x4d00000;
  iVar8 = 1;
  x012_ai_return_home_ex(0x4d00000,0xff000000,0x3700000,1);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x3000;
  x012_occ_clear();
  x012_cost_fill(0x3c);
  s1st_sound_cmd(0x21c);
  x012_tile_is_free(6);
  iVar4 = 3;
  x005_camera_shake(0x30000,3);
  iVar2 = 0x218;
  s1st_sound_cmd(0x218);
  x012_block_hostiles(iVar2,iVar4);
  x005_camera_shake(0,0);
  iVar2 = 0x80;
  x012_e19(0x3f,0x80);
  x012_cost_fill(10);
  s1st_sound_cmd(0x24b);
  x012_path_dirs(0x3f,0x6062578);
  dVar5 = 0x2f00000;
  x012_AI(0x3f,0x4d00000,0x2f00000);
  (*(s16 *volatile *)0x0603CA80)[1] = 0xd000;
  x012_ai_return_home(0x3f);
  s1st_sound_cmd(0x210);
  iVar2 = 0x4000;
  x012_unit_slot_param(7, 0x4000);
  x012_unit_slot_param(0,0x4000);
  x012_unit_slot_param(0x3d,0x4000);
  x012_unit_slot_param(1,0x4000);
  x012_unit_slot_param(2,0x4000);
  x012_unit_slot_param(3,0x4000);
  x012_unit_slot_param(10,0x4000);
  x012_cost_fill(0x20);
  iVar4 = 0x3000;
  iVar2 = iVar4;
  x012_unit_slot_param(0x3f, 0x3000);
  x012_cost_fill(10);
  dVar5 = 0x10000;
  x012_unit_path_to_partial(0x3f,0x30000,0x10000);
  iVar2 = 2;
  x012_unit_has_held_triggers(0x3f, 0x2);
  x012_cost_fill(10);
  iVar2 = 0x80;
  x012_e19(0x3f,0x80);
  x012_cost_fill(10);
  s1st_sound_cmd(0x29);
  x012_cost_fill(0x1e);
  iVar2 = 0x80;
  x012_e19(0x40,0x80);
  x012_cost_fill(10);
  iVar2 = 1;
  x012_ai_strategy_magic(7,1);
  x012_occ_clear();
  x012_cost_fill(10);
  iVar2 = 2;
  x012_unit_has_held_triggers(7, 0x2);
  x012_cost_fill(10);
  iVar2 = 2;
  x012_unit_has_held_triggers(7, 0x2);
  x012_cost_fill(10);
  pwVar7 = (*(s16 *volatile *)0x0603CA80);
  iVar2 = 0x80;
  *(dword *)((*(s16 *volatile *)0x0603CA80) + 2) = 0xfeaaaaab;
  *pwVar7 = 0xf000;
  x012_e19(7,0x80);
  x012_cost_fill(10);
  x012_unit_slot_param(7,0x3000);
  x012_cost_fill(10);
  dVar6 = 0x4100000;
  iVar4 = 1;
  dVar5 = dVar6;
  x012_ai_return_home_ex(0x5300000,0xff380000,0x4100000,1);
  pwVar7 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x5000;
  *(dword *)(pwVar7 + 2) = 0xfe000000;
  x012_path_dirs(0x40,0x6062554);
  iVar2 = 1;
  x012_ai_strategy_magic(0x40,1);
  x012_occ_clear();
  x012_cost_fill(10);
  iVar2 = 0x80;
  x012_e19(0x3f,0x80);
  x012_cost_fill(10);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x40, 0x1);
  x012_cost_fill(10);
  iVar2 = 0x80;
  x012_e19(0x3f,0x80);
  x012_cost_fill(10);
  iVar2 = -0x8000;
  x012_unit_slot_param(0x40, -0x8000);
  x012_cost_fill(10);
  iVar2 = 0x80;
  x012_e19(0x40,0x80);
  x012_cost_fill(10);
  dVar5 = 0x20000;
  x012_unit_path_to_partial(7,0x40000,0x20000);
  iVar2 = 0x80;
  x012_e19(0x3f,0x80);
  x012_cost_fill(10);
  iVar4 = 1;
  x012_ai_return_home_ex(0x5300000,0xff380000,0x4100000,1);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x7000;
  x012_e36(7,2);
  x012_AI(7,0x5100000,0x4100000);
  x012_unit_slot_flags(7);
  x012_e36(7,1);
  x012_unit_set_trigger_mask(7,0x40);
  iVar2 = 1;
  x012_unit_has_held_triggers(7, 0x1);
  x012_cost_fill(10);
  iVar2 = 2;
  x012_unit_has_held_triggers(7, 0x2);
  x012_cost_fill(10);
  iVar2 = 1;
  x012_unit_has_held_triggers(2, 0x1);
  x012_cost_fill(5);
  iVar2 = 7;
  x012_unit_set_trigger_mask(2,7);
  x012_cost_fill(10);
  x012_unit_set_trigger_mask(0,7);
  x012_unit_set_trigger_mask(1,7);
  x012_unit_set_trigger_mask(3,7);
  x012_unit_set_trigger_mask(10,7);
  x012_unit_set_trigger_mask(0x3d,7);
  iVar2 = x002_get_unit_record(7);
  if ((*(short *)(iVar2 + 0x82) < 1) &&
     (iVar2 = x002_get_unit_record(7), *(char *)(iVar2 + 0x99) != '\0')) {
    (*(volatile u32 *)0x06023B04) = 0x9a4;
    iVar2 = 0x80;
    x012_e19(2,0x80);
    x012_cost_fill(10);
    iVar2 = 2;
    x012_unit_set_trigger_mask(7,2);
    x012_cost_fill(10);
    iVar2 = 0x80;
    x012_e19(7,0x80);
    x012_cost_fill(10);
  }
  else {
    iVar8 = 0x80;
    iVar2 = iVar8;
    x012_e19(2,0x80);
    x012_cost_fill(10);
    iVar2 = 2;
    x012_unit_set_trigger_mask(7,2);
    x012_cost_fill(10);
    x012_e19(7,0x80);
    x012_cost_fill(10);
    (*(volatile u32 *)0x06023B04) = 0x9a6;
  }
  iVar2 = 0x40;
  x012_unit_set_trigger_mask(7,0x40);
  x012_cost_fill(10);
  iVar2 = 0x80;
  x012_e19(0x40,0x80);
  x012_cost_fill(10);
  iVar2 = 2;
  x012_unit_has_held_triggers(7, 0x2);
  x012_cost_fill(10);
  iVar2 = 7;
  x012_unit_set_trigger_mask(0x40,7);
  x012_cost_fill(10);
  iVar2 = 2;
  x012_unit_has_held_triggers(7, 0x2);
  x012_cost_fill(10);
  iVar2 = 0x80;
  x012_e19(0x40,0x80);
  x012_cost_fill(10);
  iVar2 = 1;
  x012_unit_has_held_triggers(7, 0x1);
  x012_cost_fill(10);
  iVar2 = 2;
  x012_unit_set_trigger_mask(7,2);
  x012_cost_fill(0xf);
  iVar2 = 4;
  x012_e36(2,4);
  x012_unit_set_ai_mode(2);
  iVar2 = 0x40;
  x012_unit_set_trigger_mask(7,0x40);
  x012_cost_fill(10);
  iVar2 = 0x3f;
  x012_unit_set_trigger_mask(0x40,0x3f);
  x012_cost_fill(10);
  iVar2 = 2;
  x012_unit_has_held_triggers(7, 0x2);
  x012_cost_fill(10);
  iVar2 = 0x80;
  x012_e19(7,0x80);
  x012_cost_fill(10);
  *(dword *)((*(s16 *volatile *)0x0603CA80) + 2) = 0xfeaaaaab;
  x012_unit_path_to_partial(7,0xc0000,0x60000);
  x012_e36(7,2);
  dVar6 = 0x4100000;
  x012_AI(7,0x5500000,0x4100000);
  x012_unit_slot_flags(7);
  iVar2 = 1;
  x012_e36(7,1);
  s1st_sound_cmd(0x21c);
  s1st_sound_cmd(0x248);
  x012_tile_is_free(6);
  dVar5 = 0x30000;
  iVar2 = 3;
  x005_camera_shake(0x30000,3);
  x012_block_hostiles(dVar5,iVar2);
  x012_path_dirs(7,0x6062484);
  iVar2 = 1;
  bank_s1_x022_obj_lit(7, 0x1);
  x012_cost_fill(10);
  x005_camera_shake(0,0);
  iVar2 = 0x80;
  x012_e19(7,0x80);
  x012_cost_fill(10);
  iVar2 = 0;
  (*(s16 *volatile *)0x0603CA80)[1] = 0x9000;
  bank_s1_x022_obj_lit(7, 0x0);
  x012_cost_fill(5);
  dVar5 = 0x60629d4;
  *(dword *)((*(s16 *volatile *)0x0603CA80) + 2) = 0xfe000000;
  x012_path_dirs(7,0x60629d4);
  iVar2 = x012_unit_path_to(7);
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  iVar2 = 0;
  do {
    iVar8 = x012_unit_path_to(7);
    *(dword *)(iVar8 + 0x10) = *(int *)(iVar8 + 0x10) - 0x10000;
    x012_cost_fill(1);
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0x40);
  iVar8 = 0x80;
  x012_e19(7,0x80);
  x012_cost_fill(0x1e);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x5000;
  iVar2 = x012_unit_path_to(7);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 2;
  iVar2 = x012_unit_path_to(7);
  iVar9 = 0;
  sVar10 = 0;
  *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) | 0x40;
  do {
    iVar2 = x012_unit_path_to(7);
    a0 = (int)(short)((short)iVar9 * 0x200);
    iVar1 = s1st_sin((s16)(a0));
    *(int *)(iVar2 + 0x10) = *(int *)(iVar2 + 0x10) + iVar1 * -4;
    iVar2 = x012_unit_path_to(7);
    iVar1 = s1st_cos((s16)(a0));
    *(int *)(iVar2 + 0xc) = *(int *)(iVar2 + 0xc) + iVar1 * 4;
    iVar2 = x012_unit_path_to(7);
    *(short *)(iVar2 + 10) = sVar10;
    x012_cost_fill(1);
    sVar10 = sVar10 - 0x200;
    iVar9 = iVar9 + 1;
  } while (iVar9 < 0x40);
  iVar2 = 0;
  do {
    iVar9 = x012_unit_path_to(7);
    *(dword *)(iVar9 + 0x10) = *(int *)(iVar9 + 0x10) + 0x30000;
    x012_cost_fill(1);
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0x20);
  dVar6 = 0x10000000;
  dVar5 = dVar6;
  x012_ai_strategy_item(7,0x10000000,0x10000000);
  x012_cost_fill(10);
  x002_force_nibble_set(0x1c,0);
  x002_force_party_resize(0xc);
  iVar2 = 0;
  do {
    iVar8 = x002_get_unit_record(7);
    uVar3 = (uint)(byte)*(undefined2 *)(iVar2 * 2 + iVar8 + 0x30);
    if (uVar3 != 0) {
      x002_depot_add(uVar3);
      /* option FIX_JULIAN_ITEMS: the original leaves the item in his bag (+0x30, 4 slots) as well as the depot's, so it
       * exists twice; the slot is emptied as it goes there */
      if (OPT_FIX_JULIAN_ITEMS) *(s16 *)(iVar2 * 2 + iVar8 + 0x30) = 0;
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 < 4);
  iVar2 = 0;
  do {
    iVar8 = x002_get_unit_record(7);
    uVar3 = (uint)(byte)*(undefined2 *)(iVar2 * 2 + iVar8 + 0x2c);
    if (uVar3 != 0) {
      x002_depot_add(uVar3);
      /* option FIX_JULIAN_ITEMS: likewise his worn weapon and accessory (+0x2C, +0x2E) */
      if (OPT_FIX_JULIAN_ITEMS) *(s16 *)(iVar2 * 2 + iVar8 + 0x2c) = 0;
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 < 2);
  x012_e36(2,2);
  dVar5 = 0x4700000;
  x012_AI(2,0x5700000,0x4700000);
  x012_ai_strategy_magic(0x40,1);
  iVar8 = 0x80;
  (*(s16 *volatile *)0x0603CA80)[1] = 0xb000;
  iVar2 = iVar8;
  x012_e19(2,0x80);
  x012_occ_clear();
  x012_cost_fill(0x20);
  iVar2 = iVar8;
  x012_e19(0x40,0x80);
  x012_cost_fill(10);
  x012_e36(2,4);
  x012_unit_has_held_triggers(0x40, 0x3);
  iVar2 = 1;
  bank_s1_x022_obj_lit(0x40,iVar2);   /* original: r5 = r14 (=1, as in ai_strategy_magic(0x40,1)) */
  x012_cost_fill(5);
  s1st_sound_cmd(0x213);
  s1st_sound_cmd(0xf0);
  dVar5 = 0x10000000;
  x012_ai_strategy_item(0x40,0x10000000,0x10000000);
  iVar2 = 1;
  x012_ai_strategy_magic(0x3f,1);
  x012_occ_clear();
  x012_cost_fill(0x20);
  x012_cost_fill(10);
  iVar2 = iVar8;
  x012_e19(0x3f,0x80);
  x012_cost_fill(10);
  s1st_sound_cmd(0x11);
  iVar2 = 1;
  x012_unit_has_held_triggers(2, 0x1);
  x012_cost_fill(4);
  iVar2 = 0x3f;
  x012_unit_set_trigger_mask(2,0x3f);
  x012_cost_fill(10);
  x012_unit_set_trigger_mask(0,0x3f);
  x012_unit_set_trigger_mask(1,0x3f);
  x012_unit_set_trigger_mask(3,0x3f);
  x012_unit_set_trigger_mask(10,0x3f);
  x012_unit_set_trigger_mask(0x3d,0x3f);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x3f, 0x1);
  x012_cost_fill(10);
  iVar2 = iVar8;
  x012_e19(0x3f,0x80);
  x012_cost_fill(10);
  x012_unit_slot_param(2, 0x3000);
  x012_ai_strategy_magic(0,1);
  (*(s16 *volatile *)0x0603CA80)[1] = 0xf000;
  bank_s1_x022_obj_lit(0x3e,1,0x10000000,1);   /* original: r5 = r14 (1); r6/r7 are what the earlier calls left (strategy_item's 0x10000000, return_home_ex's 1) */
  dVar6 = 0x606259c;
  x012_path_dirs(0x3e,0x606259c);
  x012_ai_return_home(0x3e);
  iVar2 = 2;
  x012_unit_has_held_triggers(1, 0x2);
  x012_cost_fill(10);
  iVar2 = iVar8;
  x012_e19(1,0x80);
  x012_cost_fill(10);
  iVar2 = iVar8;
  x012_e19(0x3f,0x80);
  x012_cost_fill(10);
  x012_ai_strategy_magic(0x3f,1);
  dVar6 = 0x60625dc;
  x012_path_dirs(0x3f,0x60625dc);
  x012_ai_return_home(0x3f);
  dVar6 = 0x4d00000;
  dVar5 = 0x7900000;
  (*(s16 *volatile *)0x0603CA80)[1] = 0x1000;
  x012_AI(0x3e,0x7900000,0x4d00000);
  x012_AI(0x3f,0x7900000,0x4d00000);
  x012_cost_fill(0x14);
  x012_cost_fill(0x3c);
  s1st_sound_cmd(0xf0);
  x012_cost_fill(0x1e);
  (*(volatile u32 *)0x06023AF4) = 0x1e;
  iVar2 = 0x1e;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),0x1e);
  s1st_fade_wait();
  s1st_sound_cmd(0xf);
  x012_cost_fill(0x1e);
  iVar2 = iVar8;
  x012_e19(2,0x80);
  x012_cost_fill(10);
  iVar2 = iVar8;
  x012_e19(3,0x80);
  x012_cost_fill(10);
  iVar2 = iVar8;
  x012_e19(0,0x80);
  x012_cost_fill(10);
  iVar2 = iVar8;
  x012_e19(0x3d,0x80);
  x012_cost_fill(10);
  x012_unit_set_trigger_mask(2,0x3d);
  x012_unit_set_trigger_mask(0,0x3d);
  x012_unit_set_trigger_mask(1,0x3d);
  x012_unit_set_trigger_mask(3,0x3d);
  x012_unit_set_trigger_mask(10,0x3d);
  iVar2 = 0x3000;
  x012_unit_slot_param(0x3d, 0x3000);
  x012_cost_fill(10);
  dVar5 = 0xa0000;
  x012_ai_follow_order(0x140000,0xa0000);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x9000;
  x012_occ_clear();
  x012_cost_fill(0x20);
  iVar2 = 1;
  x012_ai_strategy_magic(0x3d,1);
  x012_occ_clear();
  x012_cost_fill(10);
  iVar2 = iVar8;
  x012_e19(10,0x80);
  x012_cost_fill(10);
  iVar2 = iVar8;
  x012_e19(1,0x80);
  x012_cost_fill(10);
  iVar2 = iVar8;
  x012_e19(10,0x80);
  x012_cost_fill(10);
  iVar2 = iVar8;
  x012_e19(0,0x80);
  x012_cost_fill(10);
  x012_e19(0x3d,0x80);
  x012_cost_fill(10);
  x002_flag_set(0x11a);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x007_object_id_alloc ((s32 (*)())0x06054530)
#define x007_statics_place ((s32 (*)())0x06054518)
#define f_0605E4E8 ((s32 (*)())FN(0x0605E4E8))
#undef f_0605F338
__attribute__((optimize("no-gcse,no-tree-pre,no-tree-fre,no-tree-dominator-opts,no-rerun-cse-after-loop,no-cse-follow-jumps,no-ira-share-spill-slots,no-caller-saves"))) void f_0605E560(int param_1);
__attribute__((optimize("no-gcse,no-tree-pre,no-tree-fre,no-tree-dominator-opts,no-rerun-cse-after-loop,no-cse-follow-jumps,no-ira-share-spill-slots,no-caller-saves"))) void f_0605F338(void);

ORIG(0x0605E560) __attribute__((optimize("no-gcse,no-tree-pre,no-tree-fre,no-tree-dominator-opts,no-rerun-cse-after-loop,no-cse-follow-jumps,no-ira-share-spill-slots,no-caller-saves"))) void f_0605E560(int param_1)
{
  u32 pipe_frame[3];   /* 12 bytes: [0] and [1] are out words of f_0605E4E8, [2] holds param_1 */
  int iVar1;
  int iVar2;
  int iVar3;
  int i;
  u32 c80;

  pipe_frame[2] = param_1;
  iVar1 = x007_object_id_alloc();
  x002_cutscene_begin();
  iVar2 = f_0605E4E8(BANK_ITEM_S1(ITEM_S1_RUIN_MAP_3), &pipe_frame[0], &pipe_frame[1]);
  if (iVar2 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9c1;
    s1st_load_wait();
    x012_e19(-1,0x80);
  }
  else {
    s1st_sound_cmd(0x232);
    x012_list_adjacent(0x3c);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xe000;
    x003_msg_arg_set(pipe_frame[2],1);
    (*(volatile u32 *)0x06023B04) = 0x9bd;
    s1st_load_wait();
    c80 = 0x80;
    x012_e19(-1,c80);
    x007_statics_place(0x60626d0,iVar1);
    x012_cost_fill(5);
    x012_ai_strategy_magic(iVar1,1);
    x012_unit_path_to_partial(iVar1,0x80000,0x40000);
    x012_AI(iVar1,0x3900000,0x4100000);
    x012_ai_approach_attack(iVar1,3);
    iVar2 = x012_unit_path_to(iVar1);
    *(dword *)(iVar2 + 0x2c) = 0xffec0000;
    x012_unit_slot_flags(iVar1);
    x012_cost_fill(5);
    x012_e19(iVar1,c80);
    x012_AI(iVar1,0x3900000,0x4500000);
    x012_ai_approach_attack(iVar1,3);
    iVar2 = x012_unit_path_to(iVar1);
    *(dword *)(iVar2 + 0x2c) = 0xffe20000;
    x012_unit_slot_flags(iVar1);
    x012_cost_fill(5);
    x012_AI(iVar1,0x3b00000,0x4900000);
    x012_ai_approach_attack(iVar1,3);
    iVar2 = x012_unit_path_to(iVar1);
    *(dword *)(iVar2 + 0x2c) = 0xffe20000;
    x012_unit_slot_flags(iVar1);
    x012_cost_fill(5);
    x012_ai_strategy_magic(pipe_frame[2],1);
    x012_AI(iVar1,0x3d00000,0x4700000);
    x012_ai_approach_attack(iVar1,3);
    iVar2 = x012_unit_path_to(iVar1);
    *(dword *)(iVar2 + 0x2c) = 0xffec0000;
    x012_occ_clear();
    x002_flag_set(0x550);
    x002_flag_set(0x301);
    x012_unit_slot_flags(iVar1);
    x012_cost_fill(10);
    i = 0;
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
      i = i + 1;
    } while (i < 8);
    x012_ai_strategy_item(iVar1,0x10000000,0x10000000);
    x012_cost_fill(0x28);
    (*(volatile u32 *)0x06023B04) = 0x9bb;
    x012_e19(0x3c,c80);
    x002_flag_set(0x22d);
    x012_cost_fill(5);
    ((s32 (*)())f_0605ED34)(0);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605F338) __attribute__((optimize("no-gcse,no-tree-pre,no-tree-fre,no-tree-dominator-opts,no-rerun-cse-after-loop,no-cse-follow-jumps,no-ira-share-spill-slots,no-caller-saves"))) void f_0605F338(void)
{
  int iVar1;
  int a0;

  s1st_fade_142A8((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  (*(volatile u32 *)0x06023B04) = 0x990;
  iVar1 = x012_occ_build();
  *(undefined1 *)(iVar1 + 0x5d) = 0;
  x012_ai_return_home_ex(0x5db0000,0xff060000,0x2a80000,1);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x3000;
  x012_occ_clear();
  x012_e19(0x96,0x80);
  x012_cost_fill(10);
  x012_unit_slot_param(0x96, -0x7000);
  x012_cost_fill(10);
  x012_unit_slot_param(0x96, -0x1000);
  x012_cost_fill(0x20);
  x012_unit_has_held_triggers(0x96, 0x2);
  x012_cost_fill(10);
  x012_e19(0x96,0x80);
  x012_cost_fill(10);
  x012_unit_set_trigger_mask(0x96,0x80);
  x012_cost_fill(10);
  x012_unit_has_held_triggers(0x96, 0x2);
  x012_cost_fill(10);
  x012_e19(0x96,0x80);
  x012_cost_fill(10);
  s1st_fade_142A8((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  x005_camera_shake(0x30000,3);
  x012_tile_is_free(3);
  s1st_sound_cmd(0x218);
  x012_block_hostiles();
  x005_camera_shake(0,0);
  x012_e19(-1,0x80);
  x012_cost_fill(10);
  x012_unit_slot_param(0x96, 0x1000);
  x012_cost_fill(6);
  x012_unit_slot_param(0x96, -0x7000);
  x012_cost_fill(6);
  x012_unit_set_trigger_mask(0x96,0x80);
  x012_cost_fill(10);
  x012_e19(0x96,0x80);
  x012_cost_fill(10);
  x012_e19(-1,0x80);
  x012_cost_fill(10);
  x012_e19(0x96,0x80);
  x012_cost_fill(10);
  x012_unit_set_trigger_mask(0x80,0x96);
  x012_cost_fill(10);
  x012_unit_has_held_triggers(0x80, 0x2);
  x012_cost_fill(10);
  x012_path_dirs(0x96,0x606242c);
  s1st_sound_cmd(0x22d);
  x012_cost_fill(10);
  iVar1 = x002_get_unit_record(0x96);
  *(undefined2 *)(iVar1 + 0x82) = 0;
  iVar1 = x002_get_unit_record(0x96);
  *(undefined1 *)(iVar1 + 0x99) = 0;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  a0 = 0x80;
  do {
    iVar1 = x002_get_unit_record(a0);
    *(undefined1 *)(iVar1 + 1) = 0;
    a0 = (int)(short)((short)a0 + 1);
  } while (a0 < 0x86);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-10: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define FUN_06070468 ((s32 (*)())0x06070468)
#define f_06062150 ((s32 (*)())FN(0x06062150))
undefined4 f_0605EB14(void);
__attribute__((optimize("no-gcse,no-tree-pre,no-tree-fre,no-tree-dominator-opts,no-rerun-cse-after-loop,no-cse-follow-jumps,no-ira-share-spill-slots,no-caller-saves"))) undefined4 f_060600B8(short param_1,int param_2,int param_3,undefined2 *param_4,undefined2 *param_5);

ORIG(0x0605EB14) undefined4 f_0605EB14(void)
{
  /* funcdiff: --stub 06070468=0,06070030=0,06070060=0,0605F554=0,02431250=0,0601423C=0,06014090=0,0602A330=0,0602A33C=0 --nargs 06070030=2,06070060=1,06070468=0,0605F554=0,02431250=2,0601423C=2,06014090=0,0602A330=0,0602A33C=0 */  /* cutscene stubs: the calls' arguments are compared; the child cutscene and the waits would run both versions to the step limit */
  u32 pipe_frame[3];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  (*(volatile undefined2 *)((u8 *)pipe_frame + 0x0)) = 2;
  (*(volatile undefined2 *)((u8 *)pipe_frame + 0x2)) = 1;
  (*(volatile undefined2 *)((u8 *)pipe_frame + 0x4)) = 7;
  (*(volatile undefined2 *)((u8 *)pipe_frame + 0x6)) = 1;
  (*(volatile undefined2 *)((u8 *)pipe_frame + 0x8)) = 0xffff;
  iVar1 = x002_flag_test(0x550);
  if (iVar1 == 1) {
    x002_flag_set(0x551);
    x002_flag_clear(0x301);
  }
  iVar1 = x002_flag_test(0x48b);
  if (iVar1 == 0) {
    bank_s1_file_load(0x15c,0);
    s1st_fade_to_black(0x73,0x1e);
    s1st_fade_wait();
    x002_cutscene_begin();
    FUN_06070468();
    x012_range_from_cost((int)&(*(undefined2 *)((u8 *)pipe_frame + 0x0)),0x2d0000);
    x012_battle_deploy(0x60628cc);
    ((s32 (*)())f_0605F554)();
    x002_flag_set(0x48b);
    x002_cutscene_end();
  }
  return 0;
}

ORIG(0x060600B8) __attribute__((optimize("no-gcse,no-tree-pre,no-tree-fre,no-tree-dominator-opts,no-rerun-cse-after-loop,no-cse-follow-jumps,no-ira-share-spill-slots,no-caller-saves"))) undefined4 f_060600B8(short param_1,int param_2,int param_3,undefined2 *param_4,undefined2 *param_5)
{
  /* funcdiff: --stub 02718480=0 --nargs 02718480=4 */  /* the port's battle-action call (eleven arguments) is not run in the test state and both versions ran on into empty memory to the step limit; its register arguments are compared */
  int iVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  short *psVar5;
  short sVar6;
  int iVar7;
  undefined1 uVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  
  iVar7 = (int)param_1;
  f_060606C8(0,0);
  switch(iVar7) {
  case 0x80:
  case 0x81:
  case 0x82:
  case 0x83:
  case 0x84:
  case 0x85:
    iVar1 = x002_flag_test(0x283);
    if (iVar1 == 0) {
      iVar1 = x002_get_unit_record(iVar7);
      if (*(char *)(iVar1 + 1) == '\x01') {
        uVar10 = 2;
        uVar9 = 3;
        iVar1 = x002_get_unit_record(iVar7);
        uVar4 = (uint)*(byte *)(iVar1 + 0x7e);
        iVar1 = x002_get_unit_record(iVar7);
        uVar8 = *(undefined1 *)(iVar1 + 0x7c);
        iVar1 = (iVar7 + -0x80) * 4;
        psVar5 = (short *)(iVar1 + 0x6065328);
        iVar1 = (int)*(short *)(((u8 *)0x0606532A) + iVar1);
      }
      else {
        iVar1 = x002_get_unit_record(iVar7);
        iVar2 = (iVar7 + -0x80) * 4;
        if (((ushort)*(byte *)(iVar1 + 0x7c) == *(ushort *)(iVar2 + 0x6065310)) &&
           (iVar1 = x002_get_unit_record(iVar7),
           (ushort)*(byte *)(iVar1 + 0x7e) == *(ushort *)(iVar2 + 0x6065312))) {
          return 1;
        }
        uVar10 = 2;
        uVar9 = 3;
        iVar1 = x002_get_unit_record(iVar7);
        uVar4 = (uint)*(byte *)(iVar1 + 0x7e);
        iVar1 = x002_get_unit_record(iVar7);
        uVar8 = *(undefined1 *)(iVar1 + 0x7c);
        iVar1 = (iVar7 + -0x80) * 4;
        psVar5 = (short *)(iVar1 + 0x6065310);
        iVar1 = (int)*(short *)(iVar1 + 0x6065312);
      }
      goto LAB_060603a8;
    }
    iVar1 = x002_flag_test(0x283);
    if (((iVar1 != 0) && (iVar1 = x002_flag_test(0x284), iVar1 == 0)) &&
       (iVar1 = x002_get_unit_record(0x95), 0 < *(short *)(iVar1 + 0x82))) {
      *param_4 = 0;
      param_4[3] = 1;
      param_4[4] = 0x95;
      param_4 = param_4 + 5;
      goto LAB_060604f0;
    }
    iVar1 = x002_flag_test(0x284);
    if (iVar1 == 0) {
      return 0;
    }
    iVar1 = x002_flag_test(0x249);
    if (iVar1 != 0) {
      return 0;
    }
    iVar1 = x002_get_unit_record(iVar7);
    sVar6 = 0;
    if (*(char *)(iVar1 + 1) == '\x01') {
      uVar10 = 2;
      uVar9 = 3;
      iVar1 = x002_get_unit_record(iVar7);
      uVar4 = (uint)*(byte *)(iVar1 + 0x7e);
      iVar1 = x002_get_unit_record(iVar7);
      uVar8 = *(undefined1 *)(iVar1 + 0x7c);
      iVar1 = (iVar7 + -0x80) * 4;
      psVar5 = (short *)(iVar1 + 0x6065328);
      iVar1 = (int)*(short *)(((u8 *)0x0606532A) + iVar1);
LAB_060603a8:
      (*(code *)0x2718480)
                ((s16)(iVar7),param_2,param_3,param_4,param_5,(int)*psVar5,iVar1,uVar8,uVar4,uVar9,uVar10);
      return 1;
    }
    iVar1 = 0x80;
    do {
      iVar2 = f_06062150(iVar1);
      iVar3 = x002_get_unit_record(iVar1);
      if (((ushort)*(byte *)(iVar3 + 0x7c) == *(ushort *)(iVar2 + 2)) &&
         (iVar3 = x002_get_unit_record(iVar1),
         (ushort)*(byte *)(iVar3 + 0x7e) == *(ushort *)(iVar2 + 4))) {
        sVar6 = sVar6 + 1;
      }
      iVar1 = (int)(short)((short)iVar1 + 1);
    } while (iVar1 < 0x86);
    if (sVar6 == 6) {
      x002_flag_set(0x249);
      return 0;
    }
    iVar2 = f_06062150((s16)(iVar7));
    iVar1 = x002_get_unit_record(iVar7);
    if (((ushort)*(byte *)(iVar1 + 0x7c) != *(ushort *)(iVar2 + 2)) ||
       (iVar1 = x002_get_unit_record(iVar7),
       (ushort)*(byte *)(iVar1 + 0x7e) != *(ushort *)(iVar2 + 4))) {
      uVar10 = 2;
      uVar9 = 3;
      iVar1 = x002_get_unit_record(iVar7);
      uVar4 = (uint)*(byte *)(iVar1 + 0x7e);
      iVar1 = x002_get_unit_record(iVar7);
      uVar8 = *(undefined1 *)(iVar1 + 0x7c);
      iVar1 = (int)*(short *)(iVar2 + 4);
      psVar5 = (short *)(iVar2 + 2);
      goto LAB_060603a8;
    }
    break;
  default:
    return 0;
  case 0x95:
    iVar1 = x002_get_unit_record(iVar7);
    iVar2 = x002_get_unit_record(iVar7);
    if ((*(short *)(iVar1 + 0x82) != *(short *)(iVar2 + 0x10)) &&
       (iVar7 = x012_ai_strategy_magic((s16)(iVar7),param_2,param_3,(int)param_4,(int)param_5,0),
       (short)iVar7 == 1)) {
      return 1;
    }
    break;
  case 0x96:
    iVar1 = x002_flag_test(0x283);
    if ((iVar1 != 0) && (iVar1 = x002_flag_test(0x284), iVar1 == 0)) {
      sVar6 = 0;
      iVar1 = 0x80;
      do {
        iVar2 = x002_get_unit_record(iVar1);
        iVar3 = x002_get_unit_record(iVar1);
        if (*(short *)(iVar2 + 0x82) != *(short *)(iVar3 + 0x10)) {
          sVar6 = sVar6 + 1;
        }
        if (0 < sVar6) {
          iVar7 = x002_get_unit_record(iVar7);
          *param_4 = 3;
          iVar1 = 0;
          goto LAB_06060420;
        }
        iVar1 = (int)(short)((short)iVar1 + 1);
      } while (iVar1 < 0x86);
    }
  }
  *param_4 = 99;
  param_4[3] = 0;
  param_4 = param_4 + 4;
LAB_060604f0:
  *param_4 = 0xffff;
  *param_5 = 0xffff;
  param_5[1] = 0xffff;
  return 1;
  while( true ) {
    sVar6 = sVar6 + 1;
    iVar1 = (int)sVar6;
    if (3 < iVar1) break;
LAB_06060420:
    sVar6 = (short)iVar1;
    if (*(word *)(iVar1 * 2 + iVar7 + 0x2c) == 0xe6) break;
  }
  param_4[1] = sVar6;
  param_4[3] = 6;
  param_4[4] = 0x85;
  param_4[5] = 0x80;
  param_4[6] = 0x81;
  param_4[7] = 0x82;
  param_4[8] = 0x83;
  param_4[9] = 0x84;
  param_4[10] = 0xffff;
  *param_5 = 0xffff;
  param_5[1] = 0xffff;
  f_060606C8(0,1);
  return 1;
}

