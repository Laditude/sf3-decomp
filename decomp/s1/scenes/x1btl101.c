/* X1BTL101.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_callbacks_reset ((s32 (*)())FN1ST(0x06010BA8))
#define s1st_dsp_release ((s32 (*)())FN1ST(0x060150F0))
#define s1st_hook_reset ((s32 (*)())FN1ST(0x06010708))
#define s1st_task_off ((s32 (*)())FN1ST(0x060150CC))
#define x007_map_reset ((s32 (*)())0x060545CC)
#define FUN_06070408 ((s32 (*)())0x06070408)
#define FUN_06070414 ((s32 (*)())0x06070414)
#define FUN_06070450 ((s32 (*)())0x06070450)
#define FUN_06070468 ((s32 (*)())0x06070468)
#define f_0605FB98 ((s32 (*)())FN(0x0605FB98))
#define f_0605FC10 ((s32 (*)())FN(0x0605FC10))
void f_0605E258(int param_1,int param_2,int param_3,int param_4);
undefined4 f_0605E2E0(void);
undefined4 f_0605E9B4(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
undefined4 f_0605EC60(undefined4 param_1,undefined4 param_2,int param_3,int param_4);

ORIG(0x0605E258) void f_0605E258(int param_1,int param_2,int param_3,int param_4)
{
  bool bVar1;
  int iVar2;
  byte bVar3;
  int a0;
  int iVar4;
  int iVar5;
  byte *pbVar6;
  int iVar7;
  int unaff_r14;
  int in_pr;
  
  iVar7 = 0;
  iVar2 = x012_unit_path_to(param_1,param_2,param_3,param_4);
  bVar1 = false;
  iVar5 = 0;
  pbVar6 = (byte *)(iVar2 + 0x5c);
  do {
    if (iVar5 == 5) {
      iVar7 = 8;
    }
    iVar4 = 0;
    iVar2 = iVar5 * 2 + iVar7 + 4;
    if (0 < iVar2) {
      do {
        a0 = 1;
        if (bVar1) {
          bVar3 = *pbVar6 & 0xfe;
        }
        else {
          a0 = 6 - iVar5;
          bVar3 = *pbVar6 | 1;
        }
        *pbVar6 = bVar3;
        x012_cost_fill(a0,param_2,param_3,param_4);
        iVar4 = iVar4 + 1;
        bVar1 = (bool)(bVar1 ^ 1);
      } while (iVar4 < iVar2);
    }
    iVar5 = iVar5 + 1;
  } while (iVar5 < 6);
  return;
}

ORIG(0x0605E2E0) undefined4 f_0605E2E0(void)
{
  u32 pipe_frame[18];   /* the stack locals at Ghidra's offsets */
  undefined2 *puVar1;
  undefined2 *puVar2;
  int iVar3;
  int iVar4;
  int a7;
  int iVar5;
  int iVar6;
  int iVar7;
  word *pwVar8;
  dword dVar9;
  dword dVar10;
  dword dVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  int a1;
  int a4;
  int a5;
  
  /* the list X022 0x06070030 reads through r4 (the original's halfwords at r15 + 0..8: characters 0 and 1, each 1,
   * then -1; 11 Nov 2026: never stored, as S2 X1BTL214's) */
  ((s16 *)pipe_frame)[0] = 0;
  ((s16 *)pipe_frame)[1] = 1;
  ((s16 *)pipe_frame)[2] = 1;
  ((s16 *)pipe_frame)[3] = 1;
  ((s16 *)pipe_frame)[4] = -1;
  a4 = 1;
  a5 = 0x10001;
  iVar14 = ((u32)((u32)(u16)(0xffff) << 16) | (u32)(u16)((*(undefined2 *)((u8 *)pipe_frame + 0xA))));
  iVar3 = x002_flag_test(0x430);
  if (iVar3 != 1) {
    x007_map_reset();
    x012_range_from_cost((int)&(*(u8 *)((u8 *)pipe_frame + 0x0)),0x2d0000);
    x022_cutscene_start(0x0605FDEC);
    puVar2 = (*(s16 *volatile *)0x0603CA80);
    pwVar8 = (*(s16 *volatile *)0x0603CA80) + 1;
    *pwVar8 = 0;
    puVar1 = (*(u16 *volatile *)0x0603CA20);
    (*(u16 *volatile *)0x0603CA20)[1] = 0;
    *pwVar8 = 0x1c71;
    *puVar1 = *puVar2;
    dVar11 = 0x4d00000;
    iVar12 = 0;
    (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
    x012_ai_return_home_ex(0x5700000,-1,0x4d00000,0,a4,a5);
    dVar10 = 0x10000;
    dVar9 = 0x80000;
    x012_ai_follow_order(0x80000,0x10000,dVar11,iVar12,a4);
    iVar3 = x012_occ_build(dVar9,dVar10);
    *(undefined1 *)(iVar3 + 0x5d) = 0;
    *(dword *)((*(s16 *volatile *)0x0603CA80) + 2) = 0xfeaaaaab;
    iVar4 = FUN_06070408(0x4298);
    a7 = FUN_06070408(0x4298);
    iVar5 = FUN_06070408(0x4298);
    iVar6 = FUN_06070408(0x4298);
    iVar7 = FUN_06070408(0x4298);
    *(undefined1 *)(iVar4 + 0x5c) = 0;
    *(undefined1 *)(a7 + 0x5c) = 0;
    *(undefined1 *)(iVar5 + 0x5c) = 0;
    *(undefined1 *)(iVar6 + 0x5c) = 0;
    *(undefined1 *)(iVar7 + 0x5c) = 0;
    iVar3 = (*(volatile u32 *)0x06023AF4);
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    x012_list_adjacent(2,iVar3,dVar11,iVar12);
    x012_list_adjacent(1,iVar3,dVar11,iVar12);
    x012_list_adjacent(0,iVar3,dVar11,iVar12);
    f_0605FB98(0x5f,0x6061d4c);
    f_0605FB98(0x5e,0x6061d7c);
    f_0605FC10(0x5e);
    x012_e36(0,2);
    dVar11 = 0x4b00000;
    dVar10 = 0x5500000;
    dVar9 = dVar11;
    x012_AI(0,0x5500000,0x4b00000,iVar12,a4);
    x012_cost_fill(0x10,dVar10,dVar9,iVar12,a4,a5);
    iVar13 = 1;
    dVar9 = 0x4900000;
    x012_ai_return_home_ex(0x5300000,0,0x4900000,1,a4,a5);
    *(dword *)((*(s16 *volatile *)0x0603CA80) + 2) = 0xfe000000;
    x012_unit_slot_flags(0);
    iVar3 = 1;
    x012_e36(0,1);
    x012_cost_fill(0x18,iVar3,dVar9,iVar13,a4,a5);
    (*(volatile u32 *)0x06023B04) = 0x985;
    a1 = 0x80;
    x012_e19(0x3d,0x80,dVar9,iVar13);
    x012_ai_strategy_item(1,0x5500000,0x4b00000,iVar13,a4);
    x012_ai_strategy_item(3,0x5500000,0x4b00000,iVar13,a4);
    x012_ai_strategy_item(2,0x5500000,0x4b00000,iVar13,a4);
    x012_AI(1,0x5500000,0x4d00000,iVar13,a4);
    x012_AI(3,0x5700000,0x4b00000,iVar13,a4);
    dVar9 = 0x4d00000;
    x012_AI(2,0x5700000,0x4d00000,iVar13,a4);
    x012_unit_slot_flags(2);
    iVar12 = -0x4000;
    x012_unit_slot_param(1,-0x4000);
    x012_unit_slot_param(3,-0x4000);
    iVar3 = iVar12;
    x012_unit_slot_param(2,-0x4000);
    x012_cost_fill(0x10,iVar3,dVar9,iVar13,a4,a5);
    x012_monster(0,1,dVar9,iVar13,a4,a5,iVar14,a7);
    iVar3 = 2;
    x012_monster(3,2,dVar9,iVar13,a4,a5,iVar14,a7);
    x012_cost_fill(0x18,iVar3,dVar9,iVar13,a4,a5);
    x012_unit_slot_param(0,-0x4000);
    x012_unit_slot_param(1, -0x4000);
    x012_unit_slot_param(3,-0x4000);
    iVar3 = iVar12;
    x012_unit_slot_param(2,-0x4000);
    x012_cost_fill(8,iVar3,dVar9,iVar13,a4,a5);
    iVar13 = 1;
    dVar9 = 0x4900000;
    iVar3 = 0;
    x012_ai_return_home_ex(0x4300000,0,0x4900000,1,a4,a5);
    x012_cost_fill(8,iVar3,dVar9,iVar13,a4,a5);
    dVar9 = 0xffb00000;
    iVar13 = 0;
    iVar3 = 0x20;
    x012_occ_get(0,0xffb00000, 0x20, 0x0);
    x012_occ_clear();
    x012_cost_fill(0x10,dVar9,iVar3,iVar13,a4,a5);
    dVar9 = dVar11;
    x012_ai_strategy_item(0x3d,0x3f00000,0x4b00000,iVar13,a4);
    x012_path_dirs(0x3d,0x6061a38,dVar9,iVar13,a4,a5);
    dVar9 = dVar11;
    FUN_06070450(iVar4,0x3f00000, 0x4B00000);
    dVar10 = 0x605fd64;
    FUN_06070414(iVar4, 0x605fd64);
    s1st_sound_cmd(0x22d);
    x012_ai_return_home(0x3d,dVar10,dVar9,iVar13,a4);
    x012_cost_fill(8,dVar10,dVar9,iVar13,a4,a5);
    iVar3 = -0x8000;
    x012_unit_slot_param(0x3d,-0x8000);
    x012_cost_fill(0x10,iVar3,dVar9,iVar13,a4,a5);
    iVar3 = 3;
    x012_e36(0x3d,3);
    x012_unit_set_ai_mode(0x3d,iVar3);
    x012_e19(0x3d,0x80,dVar9,iVar13);
    x012_ai_follow_order(0x40000,0x10000,dVar9,iVar13,a4);
    iVar4 = 1;
    iVar3 = 0;
    x012_ai_return_home_ex(0x4d00000,0,0x4b00000,1,a4,a5);
    x012_cost_fill(0xc,iVar3,dVar11,iVar4,a4,a5);
    dVar9 = 0xffe00000;
    iVar13 = 0;
    iVar4 = 0x20;
    x012_occ_get(0x40000,0xffe00000, 0x20, 0x0);
    x012_cost_fill(0x30,dVar9,iVar4,iVar13,a4,a5);
    iVar3 = 2;
    x012_monster(3,2,iVar4,iVar13,a4,a5,iVar14,a7);
    x012_cost_fill(0x18,iVar3,iVar4,iVar13,a4,a5);
    iVar3 = a1;
    x012_e19(2,0x80,iVar4,iVar13);
    x012_cost_fill(0x10,iVar3,iVar4,iVar13,a4,a5);
    x012_unit_slot_param(2,-0x4000);
    x012_unit_slot_param(3,-0x4000);
    x012_occ_get(0xfffc0000,0x200000, 0x2D, 0x0);
    iVar4 = 1;
    dVar9 = 0x4900000;
    x012_ai_return_home_ex(0x4300000,0,0x4900000,1,a4,a5);
    iVar3 = 1;
    x012_unit_has_held_triggers(0x3d, 0x1);
    x012_cost_fill(0x18,iVar3,dVar9,iVar4,a4,a5);
    iVar3 = 0x4000;
    x012_unit_slot_param(0x3d,0x4000);
    x012_cost_fill(0x10,iVar3,dVar9,iVar4,a4,a5);
    iVar3 = 0x3d;
    x012_e19(0x3d,0x80,dVar9,iVar4);
    x012_occ_clear();
    x012_unit_is_boss(iVar3);
    x012_ai_follow_order(0x80000,0x10000,dVar9,iVar4,a4);
    iVar4 = 1;
    dVar9 = 0x4900000;
    iVar3 = 0;
    x012_ai_return_home_ex(0x5300000,0,0x4900000,1,a4,a5);
    x012_cost_fill(8,iVar3,dVar9,iVar4,a4,a5);
    dVar9 = 0x500000;
    iVar13 = 0;
    iVar4 = 0x30;
    iVar3 = 0;
    x012_occ_get(0,0x500000, 0x30, 0x0);
    x012_occ_clear();
    x012_unit_is_boss(iVar3);
    x012_cost_fill(0x10,dVar9,iVar4,iVar13,a4,a5);
    iVar3 = 1;
    x012_monster(0,1,iVar4,iVar13,a4,a5,iVar14,a7);
    x012_cost_fill(0x18,iVar3,iVar4,iVar13,a4,a5);
    x012_unit_slot_param(0,-0x4000);
    x012_unit_slot_param(1,-0x4000);
    x012_cost_fill(0x10,iVar12,iVar4,iVar13,a4,a5);
    x012_e36(0,3);
    iVar3 = 3;
    x012_e36(1,3);
    x012_unit_set_ai_mode(0,iVar3);
    x012_e19(1,0x80,iVar4,iVar13);
    iVar3 = 3;
    x012_e36(0,3);
    x012_unit_set_ai_mode(0,iVar3);
    x012_e19(0,0x80,iVar4,iVar13);
    iVar14 = 1;
    dVar9 = 0x4900000;
    iVar3 = 0;
    x012_ai_return_home_ex(0x4300000,0,0x4900000,1,a4,a5);
    x012_cost_fill(8,iVar3,dVar9,iVar14,a4,a5);
    iVar4 = 0;
    iVar14 = 0x20;
    x012_occ_get(0,0xffa00000, 0x20, 0x0);
    x012_occ_clear();
    iVar3 = 4;
    x012_e36(0x3d,4);
    x012_unit_set_ai_mode(0x3d,iVar3);
    x012_e19(0x3d,0x80,iVar14,iVar4);
    x012_cost_fill(0x10,a1,iVar14,iVar4,a4,a5);
    x012_unit_slot_param(0x3e,0x4000);
    dVar9 = 0x4d00000;
    x012_ai_strategy_item(0x3e,0x4300000,0x4d00000,iVar4,a4);
    x012_path_dirs(0x3e,0x6061a38,dVar9,iVar4,a4,a5);
    dVar10 = 0x4d00000;
    FUN_06070450(a7,0x4300000, 0x4d00000);
    dVar9 = 0x605fd64;
    FUN_06070414(a7, 0x605fd64);
    s1st_sound_cmd(0x22d);
    x012_cost_fill(0xc,dVar9,dVar10,iVar4,a4,a5);
    x012_unit_slot_param(0x3f,0x4000);
    dVar9 = 0x4900000;
    x012_ai_strategy_item(0x3f,0x4300000,0x4900000,iVar4,a4);
    x012_path_dirs(0x3f,0x6061a38,dVar9,iVar4,a4,a5);
    dVar10 = 0x4900000;
    FUN_06070450(iVar5,0x4300000, 0x4900000);
    dVar9 = 0x605fd64;
    FUN_06070414(iVar5, 0x605fd64);
    s1st_sound_cmd(0x22d);
    x012_cost_fill(0xc,dVar9,dVar10,iVar4,a4,a5);
    x012_unit_slot_param(0x40,0x4000);
    dVar10 = 0x4700000;
    dVar9 = dVar10;
    x012_ai_strategy_item(0x40,0x4100000,0x4700000,iVar4,a4);
    x012_path_dirs(0x40,0x6061a38,dVar9,iVar4,a4,a5);
    FUN_06070450(iVar6,0x4100000, 0x4700000);
    dVar9 = 0x605fd64;
    FUN_06070414(iVar6, 0x605fd64);
    s1st_sound_cmd(0x22d);
    x012_cost_fill(0xc,dVar9,dVar10,iVar4,a4,a5);
    x012_unit_slot_param(0x41,0x4000);
    dVar10 = 0x4f00000;
    dVar9 = dVar10;
    x012_ai_strategy_item(0x41,0x4100000,0x4f00000,iVar4,a4);
    x012_path_dirs(0x41,0x6061a38,dVar9,iVar4,a4,a5);
    FUN_06070450(iVar7,0x4100000, 0x4F00000);
    dVar9 = 0x605fd64;
    FUN_06070414(iVar7, 0x605fd64);
    s1st_sound_cmd(0x22d);
    x012_cost_fill(0x38,dVar9,dVar10,iVar4,a4,a5);
    (*(code *)0x2431250)(0x153,0);
    x002_scene_load_files(1);
    s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    x002_cutscene_end();
    s1st_hook_reset();
    s1st_task_off();
    s1st_callbacks_reset();
    x002_scene_load_files(2);
    iVar3 = x002_flag_test(0x131);
    if (iVar3 != 0) {
      x002_scene_load_files(0xc);
    }
    s1st_dsp_release();
    s1st_load_wait();
    x002_flag_set(0x430);
  }
  return 0;
}

ORIG(0x0605E9B4) undefined4 f_0605E9B4(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  u32 pipe_frame[14];   /* the stack locals at Ghidra's offsets */
  undefined2 *puVar1;
  undefined2 *puVar2;
  int iVar3;
  word *pwVar4;
  dword a0;
  int iVar5;
  dword a2;
  int a3;
  int a4;
  int a5;
  
  /* the list X022 0x06070030 reads through r4 (the original's halfwords at r15 + 0..16: characters 0, 1, 3, 2, each 1,
   * then -1; 11 Nov 2026: never stored) */
  ((s16 *)pipe_frame)[0] = 0;
  ((s16 *)pipe_frame)[1] = 1;
  ((s16 *)pipe_frame)[2] = 1;
  ((s16 *)pipe_frame)[3] = 1;
  ((s16 *)pipe_frame)[4] = 3;
  ((s16 *)pipe_frame)[5] = 1;
  ((s16 *)pipe_frame)[6] = 2;
  ((s16 *)pipe_frame)[7] = 1;
  ((s16 *)pipe_frame)[8] = -1;
  a4 = 1;
  a5 = 0x10001;
  (*(code *)0x2431250)(0x15c,0);
  s1st_fade_to_black(0x73,0x1e);
  s1st_fade_wait();
  x002_cutscene_begin();
  FUN_06070468();
  x012_range_from_cost((int)&(*(u8 *)((u8 *)pipe_frame + 0x0)),0x222000);
  x022_cutscene_start(0x0605FEDC);
  iVar5 = 0;
  x012_e36(0x3d,0);
  iVar3 = x012_unit_path_to(0x3d,iVar5,param_3,param_4,a4,a5);
  *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) | 2;
  iVar3 = x012_unit_path_to(0x3d,iVar5,param_3,param_4,a4,a5);
  *(byte *)(iVar3 + 0x5c) = *(byte *)(iVar3 + 0x5c) | 0x40;
  puVar2 = (*(s16 *volatile *)0x0603CA80);
  pwVar4 = (*(s16 *volatile *)0x0603CA80) + 1;
  *pwVar4 = 0;
  puVar1 = (*(u16 *volatile *)0x0603CA20);
  (*(u16 *volatile *)0x0603CA20)[1] = 0;
  *pwVar4 = 0x71c;
  a0 = 0x3f00000;
  *puVar1 = *puVar2;
  a2 = 0x4b00000;
  a3 = 0;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  iVar5 = -1;
  x012_ai_return_home_ex(0x3f00000,-1,0x4b00000,0,a4,a5);
  iVar3 = x012_occ_build(a0,iVar5);
  *(dword *)(iVar3 + 0x38) = 0x10000;
  iVar3 = x012_occ_build(a0,iVar5);
  *(dword *)(iVar3 + 0x34) = 0xa0000;
  iVar3 = x012_occ_build(a0,iVar5);
  *(undefined1 *)(iVar3 + 0x5d) = 0;
  iVar3 = (*(volatile u32 *)0x06023AF4);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x012_list_adjacent(2,iVar3,a2,a3);
  x012_list_adjacent(1,iVar3,a2,a3);
  x012_cost_fill(0x18,iVar3,a2,a3,a4,a5);
  ((s32 (*)())f_0605E258)(0x3d);
  x012_cost_fill(0x18,iVar3,a2,a3,a4,a5);
  x012_unit_slot_param(2,-0x8000);
  (*(volatile u32 *)0x06023B04) = 0x98c;
  iVar3 = 0x80;
  x012_e19(2,0x80,a2,a3);
  x012_cost_fill(0x18,iVar3,a2,a3,a4,a5);
  iVar3 = 0x2000;
  x012_unit_slot_param(1,0x2000);
  x012_cost_fill(0x10,iVar3,a2,a3,a4,a5);
  iVar3 = 4;
  x012_e36(1,4);
  x012_unit_set_ai_mode(1,iVar3);
  x012_e19(1,0x80,a2,a3);
  x012_unit_set_trigger_mask(0,1);
  x012_unit_set_trigger_mask(3,1);
  iVar3 = 1;
  x012_unit_set_trigger_mask(2,1);
  x012_cost_fill(0x10,iVar3,a2,a3,a4,a5);
  x012_e36(0,3);
  x012_e36(3,3);
  iVar3 = 3;
  x012_e36(2,3);
  x012_unit_set_ai_mode(0,iVar3);
  x012_cost_fill(0x20,iVar3,a2,a3,a4,a5);
  x012_e36(1,2);
  x012_AI(1,0x4000000,0x5000000,a3,a4);
  x012_e36(3,2);
  x012_AI(3,0x4000000,0x5000000,a3,a4);
  x012_e36(2,2);
  x012_AI(2,0x4000000,0x5000000,a3,a4);
  x012_unit_slot_flags(3);
  x012_ai_strategy_item(1,0x10000000,0x10000000,a3,a4);
  x012_ai_strategy_item(3,0x10000000,0x10000000,a3,a4);
  x012_ai_strategy_item(2,0x10000000,0x10000000,a3,a4);
  x002_cutscene_end();
  x002_flag_set(0x431);
  return 0;
}

ORIG(0x0605EC60) undefined4 f_0605EC60(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x98e;
  x012_e19(0x3c,0x80,param_3,param_4);
  x002_cutscene_end();
  return 0;
}

