/* X1BTL26.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605F6B0 ((s32 (*)())FN(0x0605F6B0))
#define f_0605F728 ((s32 (*)())FN(0x0605F728))
undefined4 f_0605E144(int param_1);
undefined1 f_0605E174(int param_1);
undefined4 f_0605E1A4(int param_1);
void f_0605E8B8(void);

ORIG(0x0605E144) undefined4 f_0605E144(int param_1)
{
  int iVar1;
  
  iVar1 = s1st_rand_n(0x10);
  *(short *)(param_1 + 0x68) = (short)iVar1;
  iVar1 = s1st_rand_n(8);
  *(short *)(param_1 + 0x6a) = (short)(iVar1 << 10);
  return 0;
}

ORIG(0x0605E174) undefined1 f_0605E174(int param_1)
{
  short *psVar1;
  
  psVar1 = (short *)(param_1 + 0x68);
  if (-1 < *psVar1) {
    *(short *)(param_1 + 8) = *(short *)(param_1 + 0x6a) + (*(short *)(param_1 + 8) - 0x1000U);
    *psVar1 = *psVar1 + -1;
    return 1;
  }
  return 0;
}

ORIG(0x0605E1A4) undefined4 f_0605E1A4(int param_1)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x799);
  if (iVar1 != 0) {
    *(dword *)(param_1 + 0xc) = 0x40000000;
  }
  return 1;
}

ORIG(0x0605E8B8) void f_0605E8B8(void)
{
  x002_cutscene_begin();
  f_0605F6B0(0x54,0x6060674);
  f_0605F6B0(0x55,0x60606a4);
  f_0605F728(0x55);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
  x002_cutscene_end();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_fade_142A8 ((s32 (*)())FN1ST(0x060142A8))
#define f_0605E084 ((s32 (*)())FN(0x0605E084))
#define f_0605E0E4 ((s32 (*)())FN(0x0605E0E4))
undefined4 f_0605E1CC(void);
void f_0605E22C(void);

ORIG(0x0605E1CC) undefined4 f_0605E1CC(void)
{
  int iVar1;


  
  (*(code *)0x2718428)(0x3d,1);
  iVar1 = x002_flag_test(0x799);
  if (iVar1 != 0) {
    x012_ai_strategy_item(0x3d,0x10000000,0x10000000);
  }
  iVar1 = x002_flag_test(0x466);
  if (iVar1 == 0) {
    f_0605E22C();
    x002_flag_set(0x466);
  }
  return 0;
}

ORIG(0x0605E22C) void f_0605E22C(void)
{
  int iVar1;
  dword dVar2;
  dword dVar3;

  undefined2 *a3;
  dword a3_00;
  int a3_01;
  int iVar4;
  dword a2;




  
  x002_cutscene_begin();
  x012_range_from_cost(0x605fd8c,0x278000);
  s1st_load_wait();
  x012_battle_tables_mask(0x605fd94);
  (*(volatile u32 *)0x06023B04) = 0x96f;
  s1st_sound_cmd(0xfa);
  dVar2 = 0x3300000;
  x012_ai_strategy_item(0,0x3d00000,0x3300000);
  x012_ai_strategy_magic(0,0);
  a3 = (*(s16 *volatile *)0x0603CA80);
  dVar3 = 0x603ca80;
  (*(s16 *volatile *)0x0603CA80)[1] = 0x1000;
  *(*(u16 *volatile *)0x0603CA20) = *a3;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  s1st_sound_cmd(0xf0);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  s1st_sound_cmd(0xf);
  x012_e19(0x3f,0x80);
  x012_unit_has_held_triggers(0, 0x2);
  x012_e19(0,0x80);
  x012_e19(0x3f,0x80);
  x012_monster(0,0x3e);
  x012_e19(0x3f,0x80);
  x012_path_dirs(0x3f,0x605fba0);
  x012_e19(0x3f,0x80);
  s1st_fade_142A8((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  s1st_sound_cmd(0xf0);
  x012_path_dirs(0x3f,0x605fc30);
  x012_e19(0x40,0x80);
  x012_unit_has_held_triggers(0x3f, 0x2);
  x012_e19(0x3f,0x80);
  s1st_sound_cmd(0xf0);
  x012_path_dirs(0x42,0x605fc78);
  x012_path_dirs(0,0x605fc4c);
  x012_path_dirs(1,0x605fc4c);
  x012_path_dirs(0x3e,0x605fc4c);
  dVar2 = 0x605fc4c;
  x012_path_dirs(0x12,0x605fc4c);
  x012_cost_fill(0x3c);
  iVar1 = 0x4000;
  x012_unit_slot_param(0x12, 0x4000);
  x012_cost_fill(0xf);
  x012_unit_has_held_triggers(0x12, 0x2);
  iVar1 = 0x80;
  x012_e19(0x12,0x80);
  x012_path_xy(0);
  x012_path_xy(1);
  x012_path_xy(0x3e);
  x012_path_xy(0x12);
  iVar4 = -0x8000;
  x012_unit_slot_param(0, -0x8000);
  x012_unit_slot_param(1,-0x8000);
  x012_unit_slot_param(0x3e,-0x8000);
  x012_unit_slot_param(0x12,-0x8000);
  x012_cost_fill(0xf);
  iVar1 = x012_unit_path_to(0);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
  iVar1 = x012_unit_path_to(1);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
  iVar1 = x012_unit_path_to(0x3e);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
  iVar1 = x012_unit_path_to(0x12);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
  x012_cost_fill(2);
  x012_AI(0,0x3c00000,0x3500000);
  x012_AI(1,0x3e00000,0x3500000);
  x012_AI(0x3e,0x3900000,0x3400000);
  dVar2 = 0x4300000;
  dVar3 = 0x3200000;
  x012_AI(0x12,0x4300000,0x3200000);
  x012_unit_slot_flags(0x12);
  x012_cost_fill(2);
  iVar1 = x012_unit_path_to(0);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
  iVar1 = x012_unit_path_to(1);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
  iVar1 = x012_unit_path_to(0x3e);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
  iVar1 = x012_unit_path_to(0x12);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
  s1st_sound_cmd(0x13);
  s1st_sound_cmd(0x225);
  a3_00 = 0x2f00000;
  dVar3 = 0xfe300000;
  dVar2 = 0x3d00000;
  f_0605E084(0x41, 0x3d00000, 0xfe300000, 0x2f00000);
  iVar1 = x012_unit_path_to(0x41);
  a2 = 0xff300000;
  *(dword *)(iVar1 + 0x50) = 0xff300000;
  iVar1 = x012_unit_path_to(0x41);
  *(dword *)(iVar1 + 0x34) = 0x10000;
  iVar1 = x012_unit_path_to(0x41);
  *(undefined4 *)(iVar1 + 0x38) = 0x400;
  a3_01 = -1;
  iVar1 = -1;
  f_0605E0E4(0x41, -0x1, 0xff300000, -0x1);
  x012_unit_slot_flags(0x41);
  x012_cost_fill(0xa0);
  dVar3 = 0x10000000;
  dVar2 = 0x10000000;
  x012_ai_strategy_item(0x3f,0x10000000,0x10000000);
  x012_cost_fill(0x1e);
  iVar4 = 0;
  x012_unit_slot_param(0x41, 0x0);
  x012_cost_fill(0x1e);
  s1st_sound_cmd(0x225);
  x012_cost_fill(0x1e);
  s1st_sound_cmd(0xf0);
  iVar1 = x012_unit_path_to(0x41);
  *(dword *)(iVar1 + 0x34) = 0x20000;
  iVar1 = x012_unit_path_to(0x41);
  *(undefined4 *)(iVar1 + 0x38) = 0x400;
  dVar3 = 0x4f00000;
  dVar2 = 0xfd300000;
  iVar1 = -1;
  f_0605E0E4(0x41, -0x1, 0xfd300000, 0x4f00000);
  x012_cost_fill(0x5a);
  x012_path_xy(0x42);
  x012_e36(0,2);
  x012_AI(0,0x3d00000,0x3300000);
  x012_e36(1,2);
  x012_AI(1,0x3f00000,0x3200000);
  x012_e36(0x3e,2);
  x012_AI(0x3e,0x3b00000,0x3200000);
  x012_e36(0x12,2);
  dVar2 = 0x3100000;
  x012_AI(0x12,0x4100000,0x3100000);
  x012_unit_slot_flags(0x12);
  iVar1 = 1;
  x012_e36(0x12,1);
  x012_cost_fill(0xf);
  x012_monster(0x3e,0x12);
  x012_monster(0,1);
  x012_e19(1,0x80);
  x012_path_dirs(0,0x605fc4c);
  x012_path_dirs(1,0x605fc4c);
  x012_path_dirs(0x3e,0x605fc4c);
  x012_path_dirs(0x12,0x605fc4c);
  s1st_sound_cmd(0x11);
  x012_e19(0x40,0x80);
  iVar1 = 0x80;
  x012_e19(0x40,0x80);
  x012_path_xy(0x12);
  x012_unit_has_held_triggers(0x12, 0x1);
  x012_e19(0x12,0x80);
  x012_path_dirs(0x12,0x605fc4c);
  iVar1 = 0x80;
  x012_e19(0x40,0x80);
  x012_path_xy(0);
  x012_unit_has_held_triggers(0, 0x2);
  x012_e19(0,0x80);
  x012_path_dirs(0,0x605fc4c);
  x012_e19(0x40,0x80);
  x012_e19(0x40,0x80);
  s1st_sound_cmd(0xf0);
  x012_e19(0x40,0x80);
  iVar1 = (*(volatile u32 *)0x06023AF4);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x012_path_xy(0);
  x012_path_xy(1);
  x012_path_xy(0x3e);
  x012_path_xy(0x12);
  x012_cost_fill(0xf);
  x012_monster(0x3e,0x12);
  x012_monster(0,1);
  x012_e19(1,0x80);
  x012_unit_has_held_triggers(0, 0x2);
  x012_e19(0,0x80);
  iVar1 = 4;
  x012_e36(0x3e,4);
  x012_unit_set_ai_mode(0x3e);
  x012_e19(0x3e,0x80);
  iVar1 = 3;
  x012_e36(0x3e,3);
  x012_unit_set_ai_mode(0x3e);
  x012_e19(0x3e,0x80);
  iVar1 = 3;
  x012_e36(0,3);
  x012_unit_set_ai_mode(0);
  x012_cost_fill(0xf);
  x012_e36(1,3);
  x012_e36(0x3e,3);
  iVar1 = 3;
  x012_e36(0x12,3);
  x012_unit_set_ai_mode(0x12);
  x012_cost_fill(0xf);
  x012_e36(1,2);
  x012_AI(1,0x3d00000,0x3300000);
  x012_unit_slot_flags(1);
  x012_e36(1,1);
  x012_ai_strategy_item(1,0x10000000,0x10000000);
  x012_e36(0x3e,2);
  x012_AI(0x3e,0x3d00000,0x3300000);
  x012_unit_slot_flags(0x3e);
  x012_e36(0x3e,1);
  x012_ai_strategy_item(0x3e,0x10000000,0x10000000);
  x012_e36(0x12,2);
  x012_AI(0x12,0x3d00000,0x3300000);
  x012_unit_slot_flags(0x12);
  x012_e36(0x12,1);
  x012_ai_strategy_item(0x12,0x10000000,0x10000000);
  s1st_sound_cmd(0xf9);
  x002_cutscene_end();
  return;
}

