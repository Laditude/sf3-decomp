/* X1BTL95.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605E0E0(int *param_1,undefined4 *param_2,undefined4 param_3,int param_4);
void f_0605E1BC(undefined4 *param_1,int param_2);

ORIG(0x0605E0E0) void f_0605E0E0(int *param_1,undefined4 *param_2,undefined4 param_3,int param_4)
{
  undefined *puVar1;
  undefined *puVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 *puVar5;
  int iVar6;
  
  puVar2 = ((u32)0x06070150);
  puVar1 = ((u32)0x0607015C);
  iVar6 = 0;
  puVar5 = param_2;
  if (0 < param_4) {
    do {
      (*(code *)puVar1)(*puVar5,((s32)0x00060000),((s32)0x00030000));
      iVar3 = (*(code *)puVar2)(7);
      if (iVar3 != 0) {
        (*(code *)((u32)0x060701A4))
                  (*puVar5,*(undefined4 *)(iVar3 + 0xc),*(undefined4 *)(iVar3 + 0x14));
      }
      iVar3 = (*(code *)puVar2)(*puVar5);
      *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) & 0xfe;
      (*(code *)((u32)0x0607018C))(*puVar5,*param_1 << 0x10,param_1[1] << 0x10);
      iVar6 = iVar6 + 1;
      param_1 = param_1 + 2;
      puVar5 = puVar5 + 1;
    } while (iVar6 < param_4);
  }
  (*(code *)((u32)0x06070000))(2);
  puVar2 = ((u32)0x060701B0);
  puVar1 = ((u32)0x06070198);
  iVar6 = 0;
  if (0 < param_4) {
    do {
      (*(code *)puVar1)(*param_2);
      iVar3 = (*(code *)((u32)0x06070150))(*param_2);
      *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) | 1;
      (*(code *)puVar2)(*param_2,1);
      (*(code *)((u32)0x06070000))(1);
      uVar4 = *param_2;
      param_2 = param_2 + 1;
      (*(code *)((u32)0x06070210))(uVar4,0);
      iVar6 = iVar6 + 1;
    } while (iVar6 < param_4);
  }
  return;
}

ORIG(0x0605E1BC) void f_0605E1BC(undefined4 *param_1,int param_2)
{
  undefined *puVar1;
  int iVar2;
  undefined4 *puVar3;
  int iVar4;
  
  iVar2 = (*(code *)((u32)0x06070150))(7);
  puVar1 = ((u32)0x060621D8);
  *(undefined4 *)(((u32)0x060621D8) + 4) = *(undefined4 *)(iVar2 + 0xc);
  iVar4 = 0;
  *(undefined4 *)(puVar1 + 8) = *(undefined4 *)(iVar2 + 0x10);
  *(undefined4 *)(puVar1 + 0xc) = *(undefined4 *)(iVar2 + 0x14);
  puVar1 = ((u32)0x06070168);
  puVar3 = param_1;
  if (0 < param_2) {
    do {
      (*(code *)puVar1)(*puVar3,((u32)0x060621D8));
      iVar4 = iVar4 + 1;
      puVar3 = puVar3 + 1;
    } while (iVar4 < param_2);
  }
  (*(code *)((u32)0x06070180))(param_1[iVar4 + -1]);
  (*(code *)((u32)0x06070000))(2);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
undefined4 f_0605E06C(void);
void f_0605E950(void);

ORIG(0x0605E06C) undefined4 f_0605E06C(void)
{
  short sVar1;
  int iVar2;
  code *pcVar3;
  
  x002_cutscene_begin();
  sVar1 = *(short *)((*(volatile u32 *)0x0602A054) + 0x12);
  if (sVar1 == 1) {
    pcVar3 = (code *)FN(0x0605E950);
  }
  else if (sVar1 == 4) {
    iVar2 = x002_flag_test(0xc60);
    if (iVar2 != 0) goto LAB_0605e0ae;
    x002_flag_set(0xc60);
    pcVar3 = (code *)FN(0x0605E230);
  }
  else {
    if (sVar1 != 5) goto LAB_0605e0ae;
    pcVar3 = (code *)FN(0x0605E6C0);
  }
  (*pcVar3)();
LAB_0605e0ae:
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E950) void f_0605E950(void)
{
  dword dVar1;
  dword dVar2;
  int in_r7;
  int unaff_r12;
  int in_pr;
  
  dVar2 = 0x20000;
  x012_unit_path_to_partial(7,0x40000,0x20000,in_r7);
  dVar1 = 0x60620f4;
  x012_path_dirs(7,0x60620f4,dVar2,in_r7);
  x012_ai_return_home(7,dVar1,dVar2,in_r7);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x012_path_dirs(7,0x60620c0,dVar2,in_r7);
  x012_e36(7,2);
  dVar2 = 0x4c00000;
  dVar1 = 0x4a00000;
  x012_AI(7,0x4a00000,0x4c00000,in_r7);
  x012_ai_return_home(7,dVar1,dVar2,in_r7);
  x012_unit_slot_flags(7);
  x012_e36(7,2);
  x012_AI(7,0x5700000,0x4f00000,in_r7);
  x012_unit_slot_flags(7);
  x012_e36(7,1);
  x012_e36(7,2);
  x012_AI(7,0x5d00000,0x5500000,in_r7);
  x012_unit_slot_flags(7);
  x012_e36(7,1);
  x012_e36(7,2);
  x012_AI(7,0x5f00000,0x5b00000,in_r7);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 3;
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605E230(undefined4 param_1,undefined4 param_2,int param_3);
void f_0605E6C0(void);

ORIG(0x0605E230) void f_0605E230(undefined4 param_1,undefined4 param_2,int param_3)
{
  u32 pipe_frame[23];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  dword dVar2;
  dword a1;
  int iVar3;
  undefined2 *a3;
  int a3_00;
  int a4;
  int a5;
  int a6;
  int a7;
  
  /* the four actors walked to the places at +0x10 (r15+0..12 in the original; 11 Nov 2026: never set) */
  pipe_frame[0] = 0x1f;
  pipe_frame[1] = 0x28;
  pipe_frame[2] = 0x2b;
  pipe_frame[3] = 0x20;
  a4 = 0x1f;
  a5 = 0x28;
  a6 = 0x2b;
  a7 = 0x20;
  (*(undefined4 *)((u8 *)pipe_frame + 0x10)) = 0x2b0;
  (*(undefined4 *)((u8 *)pipe_frame + 0x1C)) = 0x290;
  (*(undefined4 *)((u8 *)pipe_frame + 0x20)) = 0x2d0;
  (*(undefined4 *)((u8 *)pipe_frame + 0x24)) = 0x270;
  (*(undefined4 *)((u8 *)pipe_frame + 0x28)) = 0x2f0;
  (*(undefined4 *)((u8 *)pipe_frame + 0x30)) = 0;
  a1 = 0x245000;
  dVar2 = 0x6062204;
  (*(undefined4 *)((u8 *)pipe_frame + 0x14)) = (*(undefined4 *)((u8 *)pipe_frame + 0x10));
  (*(undefined4 *)((u8 *)pipe_frame + 0x18)) = (*(undefined4 *)((u8 *)pipe_frame + 0x10));
  (*(undefined4 *)((u8 *)pipe_frame + 0x2C)) = (*(undefined4 *)((u8 *)pipe_frame + 0x24));
  x012_range_from_cost(0x6062204,0x245000);
  (*(volatile u32 *)0x06023AF4) = 0x3c;
  iVar1 = x012_occ_build();
  *(undefined1 *)(iVar1 + 0x5d) = 0;
  a3 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x2000;
  *(*(u16 *volatile *)0x0603CA20) = *a3;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  s1st_load_wait();
  x012_battle_tables_mask(0x6062218);
  x012_ai_strategy_magic(0x3d,0,param_3,(int)a3,a4,a5);
  dVar2 = 0x20000;
  x012_unit_path_to_partial(0x3d,0x40000,0x20000,(int)a3,a4,a5);
  x012_unit_path_to_partial(7,0x40000,0x20000,(int)a3,a4,a5);
  iVar1 = (*(volatile u32 *)0x06023AF4);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  x012_cost_fill(0x28,iVar1,dVar2,(int)a3,a4,a5);
  x012_e36(0x3d,2);
  x012_AI(0x3d,0x2f00000,0x2900000,(int)a3,a4);
  x012_unit_slot_flags(0x3d);
  x012_e36(0x3d,1);
  dVar2 = 0x1f00000;
  x012_ai_strategy_item(7,0x2d00000,0x1f00000,(int)a3,a4);
  iVar1 = 0x32;
  x012_cell_taken(0x910000,0x32);
  x012_cost_fill(0x32,iVar1,dVar2,(int)a3,a4,a5);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x3d, 0x2);
  x012_ai_return_home(0x3d,iVar1,dVar2,(int)a3,a4);
  x012_e36(0x3d,2);
  x012_AI(0x3d,0x2f00000,0x2b00000,(int)a3,a4);
  x012_e36(7,2);
  x012_AI(7,0x2d00000,0x2900000,(int)a3,a4);
  x012_unit_slot_flags(7);
  x012_e36(7,1);
  a3_00 = 4;
  iVar3 = 0x2000;
  f_0605E0E0(&(*(undefined4 *)((u8 *)pipe_frame + 0x10)),&(*(u8 *)((u8 *)pipe_frame + 0x0)), 0x2000, 0x4);
  (*(volatile u32 *)0x06023B04) = 0x9a8;
  x012_unit_set_trigger_mask(0x20,0x3d);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x20, 0x2);
  x012_ai_return_home(0x20,iVar1,iVar3,a3_00,a4);
  x012_unit_has_held_triggers(0x20, 0x1);
  iVar1 = 0x80;
  x012_e19(0x20,0x80);
  x012_ai_return_home(0x20,iVar1,iVar3,a3_00,a4);
  iVar1 = 0x20;
  x012_unit_set_trigger_mask(0x3d,0x20);
  x012_cost_fill(0x1e,iVar1,iVar3,a3_00,a4,a5);
  x012_e19(0x3d,0x80);
  x012_monster(0x1f,7,iVar3,a3_00,a4,a5,a6,a7);
  iVar1 = 0x28;
  x012_monster(0x2b,0x28,iVar3,a3_00,a4,a5,a6,a7);
  x012_cost_fill(0x28,iVar1,iVar3,a3_00,a4,a5);
  x012_unit_set_trigger_mask(7,0x3d);
  x012_unit_set_trigger_mask(0x1f,0x3d);
  x012_unit_set_trigger_mask(0x28,0x3d);
  iVar1 = 0x3d;
  x012_unit_set_trigger_mask(0x2b,0x3d);
  x012_cost_fill(0x14,iVar1,iVar3,a3_00,a4,a5);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x3d, 0x1);
  x012_ai_return_home(0x3d,iVar1,iVar3,a3_00,a4);
  x012_unit_set_trigger_mask(0x3d,7);
  x012_e36(0x3d,4);
  x012_e19(0x3d,0x80);
  iVar1 = 4;
  x012_ai_trigger_param(0x3d,4);
  x012_cost_fill(0x14,iVar1,iVar3,a3_00,a4,a5);
  x012_unit_slot_param(0x3d, 0x2000);
  iVar1 = 3;
  x012_e36(0x3d,3);
  x012_unit_set_ai_mode(0x3d);
  x012_cost_fill(0x14,iVar1,iVar3,a3_00,a4,a5);
  x012_e19(0x3d,0x80);
  x012_unit_slot_param(7, 0x2000);
  x012_unit_slot_param(0x20, 0x2000);
  x012_unit_slot_param(0x1f, 0x2000);
  x012_unit_slot_param(0x28, 0x2000);
  x012_unit_slot_param(0x2b, 0x2000);
  dVar2 = 0x4100000;
  iVar1 = 1;
  x012_ai_return_home_ex(0x4500000,-1,0x4100000,1,a4,a5);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x2000;
  x012_occ_clear();
  x012_e19(0x20,0x80);
  x012_e19(0x3d,0x80);
  iVar3 = 1;
  dVar2 = 0x2900000;
  iVar1 = -1;
  x012_ai_return_home_ex(0x2d00000,-1,0x2900000,1,a4,a5);
  x012_cost_fill(0x10,iVar1,dVar2,iVar3,a4,a5);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x7000;
  x012_occ_clear();
  x012_ai_strategy_magic(7,1,dVar2,iVar3,a4,a5);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x1f, 0x2);
  x012_ai_return_home(0x1f,iVar1,dVar2,iVar3,a4);
  x012_e19(0x1f,0x80);
  x012_unit_set_trigger_mask(0x3d,0x1f);
  x012_e19(0x3d,0x80);
  iVar1 = 7;
  x012_monster(0x1f,7,dVar2,iVar3,a4,a5,a6,a7);
  x012_cost_fill(0x14,iVar1,dVar2,iVar3,a4,a5);
  x012_unit_set_trigger_mask(0x1f,0x3d);
  x012_unit_set_trigger_mask(7,0x3d);
  iVar1 = 0x80;
  x012_e19(0x1f,0x80);
  x012_cost_fill(10,iVar1,dVar2,iVar3,a4,a5);
  iVar1 = 4;
  x012_e36(0x3d,4);
  x012_unit_set_ai_mode(0x3d);
  x012_e19(0x3d,0x80);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x3d, 0x1);
  x012_ai_return_home(0x3d,iVar1,dVar2,iVar3,a4);
  iVar1 = 0x2000;
  x012_unit_slot_param(0x3d, 0x2000);
  x012_cost_fill(0x3c,iVar1,dVar2,iVar3,a4,a5);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x3d, 0x1);
  x012_ai_return_home(0x3d,iVar1,dVar2,iVar3,a4);
  x012_unit_set_trigger_mask(0x3d,7);
  x012_e19(0x3d,0x80);
  iVar1 = 0x2b;
  x012_monster(0x28,0x2b,dVar2,iVar3,a4,a5,a6,a7);
  x012_cost_fill(0x10,iVar1,dVar2,iVar3,a4,a5);
  x012_unit_set_trigger_mask(0x28,7);
  x012_unit_set_trigger_mask(0x2b,7);
  x012_e19(0x2b,0x80);
  x012_e36(0x28,3);
  x012_e19(0x28,0x80);
  x012_ai_trigger_param(0x28,3);
  iVar1 = 7;
  x012_monster(0x1f,7,dVar2,iVar3,a4,a5,a6,a7);
  x012_cost_fill(0x10,iVar1,dVar2,iVar3,a4,a5);
  x012_e36(0x1f,3);
  iVar1 = 3;
  x012_e36(7,3);
  x012_unit_set_ai_mode(7);
  x012_unit_set_trigger_mask(7,0x3d);
  iVar1 = 0x3d;
  x012_unit_set_trigger_mask(0x1f,0x3d);
  x012_cost_fill(0x10,iVar1,dVar2,iVar3,a4,a5);
  x012_e36(0x1f,3);
  iVar1 = 3;
  x012_e36(7,3);
  x012_unit_set_ai_mode(7);
  iVar1 = 3;
  x012_e36(0x3d,3);
  x012_unit_set_ai_mode(0x3d);
  x012_cost_fill(0x18,iVar1,dVar2,iVar3,a4,a5);
  x012_unit_slot_param(0x3d, 0x2000);
  x012_e19(0x3d,0x80);
  iVar1 = 3;
  x012_e36(7,3);
  x012_unit_set_ai_mode(7);
  x012_cost_fill(10,iVar1,dVar2,iVar3,a4,a5);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
  return;
}

ORIG(0x0605E6C0) void f_0605E6C0(void)
{
  u32 pipe_frame[15];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  dword dVar2;
  dword a1;
  undefined2 *a3;
  int iVar3;
  int a4;
  int a5;
  int a6;
  int a7;
  
  /* the five actors f_0605E1BC is given (r15+0..16 in the original; 11 Nov 2026: never set) */
  pipe_frame[0] = 0x28;
  pipe_frame[1] = 0x20;
  pipe_frame[2] = 0x3d;
  pipe_frame[3] = 0x2b;
  pipe_frame[4] = 0x1f;
  a4 = 0x28;
  a5 = 0x20;
  a6 = 0x3d;
  a7 = 0x2b;
  a1 = 0x245000;
  dVar2 = 0x60622f0;
  x012_range_from_cost(0x60622f0,0x245000);
  (*(volatile u32 *)0x06023AF4) = 0x3c;
  iVar1 = x012_occ_build();
  *(undefined1 *)(iVar1 + 0x5d) = 0;
  x012_ai_return_home_ex(0x5700000,-1,0x5b00000,0,a4,a5);
  a3 = (*(s16 *volatile *)0x0603CA80);
  dVar2 = 0x603ca80;
  (*(s16 *volatile *)0x0603CA80)[1] = 0x2000;
  *(*(u16 *volatile *)0x0603CA20) = *a3;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  s1st_load_wait();
  x012_battle_tables_mask(0x6062304);
  iVar1 = (*(volatile u32 *)0x06023AF4);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  (*(volatile u32 *)0x06023B04) = 0x9b6;
  x012_cost_fill(0x3c,iVar1,dVar2,(int)a3,a4,a5);
  dVar2 = 0x5100000;
  iVar3 = 1;
  x012_ai_return_home_ex(0x5100000,-1,0x5100000,1,a4,a5);
  x012_occ_clear();
  iVar1 = 1;
  x012_unit_has_held_triggers(0x20, 0x1);
  x012_ai_return_home(0x20,iVar1,dVar2,iVar3,a4);
  x012_e36(0x20,4);
  x012_e19(0x20,0x80);
  x012_ai_trigger_param(0x20,4);
  x012_cell_taken(0x960000,0x50);
  dVar2 = 0x4b00000;
  iVar3 = 1;
  iVar1 = -1;
  x012_ai_return_home_ex(0x4900000,-1,0x4b00000,1,a4,a5);
  x012_occ_clear();
  x012_cost_fill(0x28,iVar1,dVar2,iVar3,a4,a5);
  iVar1 = 3;
  x012_e36(0x3d,3);
  x012_unit_set_ai_mode(0x3d);
  x012_e19(0x3d,0x80);
  iVar1 = 0x2b;
  x012_monster(0x28,0x2b,dVar2,iVar3,a4,a5,a6,a7);
  x012_cost_fill(0x14,iVar1,dVar2,iVar3,a4,a5);
  x012_e36(0x2b,4);
  x012_e19(0x2b,0x80);
  x012_ai_trigger_param(0x2b,4);
  iVar1 = 3;
  x012_e36(0x28,3);
  x012_unit_set_ai_mode(0x28);
  x012_unit_set_trigger_mask(0x28,0x3d);
  x012_unit_set_trigger_mask(0x2b,0x3d);
  x012_e19(0x28,0x80);
  iVar1 = 3;
  x012_unit_has_held_triggers(0x1f, 0x3);
  x012_ai_return_home(0x1f,iVar1,dVar2,iVar3,a4);
  x012_e19(0x1f,0x80);
  x012_unit_set_trigger_mask(0x3d,0x1f);
  iVar1 = 3;
  x012_e36(0x3d,3);
  x012_unit_set_ai_mode(0x3d);
  x012_e19(0x3d,0x80);
  iVar1 = 7;
  x012_monster(0x1f,7,dVar2,iVar3,a4,a5,a6,a7);
  x012_cost_fill(10,iVar1,dVar2,iVar3,a4,a5);
  x012_e19(0x1f,0x80);
  iVar1 = 3;
  x012_e36(7,3);
  x012_unit_set_ai_mode(7);
  f_0605E1BC(&(*(u8 *)((u8 *)pipe_frame + 0x0)),5);
  iVar1 = 0;
  x012_unit_slot_param(7, 0x0);
  x012_cost_fill(0x14,iVar1,dVar2,iVar3,a4,a5);
  x012_e36(7,2);
  dVar2 = 0x4f00000;
  x012_AI(7,0x4a00000,0x4f00000,iVar3,a4);
  x012_unit_slot_flags(7);
  x012_e36(7,1);
  x012_path_dirs(7,0x60620f4,dVar2,iVar3,a4,a5);
  x012_e36(7,2);
  x012_AI(7,0x4a00000,0x5000000,iVar3,a4);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  return;
}

