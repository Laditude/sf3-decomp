/* X1BTL121.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_callbacks_reset ((s32 (*)())FN1ST(0x06010BA8))
#define s1st_dsp_release ((s32 (*)())FN1ST(0x060150F0))
#define s1st_hook_reset ((s32 (*)())FN1ST(0x06010708))
#define s1st_task_off ((s32 (*)())FN1ST(0x060150CC))
#define x007_map_reset ((s32 (*)())0x060545CC)
#define f_0605E74C ((s32 (*)())FN(0x0605E74C))
undefined4 f_0605E4B0(void);

ORIG(0x0605E4B0) undefined4 f_0605E4B0(void)
{
  u32 pipe_frame[5];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  
  (*(undefined2 *)((u8 *)pipe_frame + 0x0)) = 0;
  (*(undefined2 *)((u8 *)pipe_frame + 0x2)) = 1;
  (*(undefined2 *)((u8 *)pipe_frame + 0x4)) = 1;
  (*(undefined2 *)((u8 *)pipe_frame + 0x6)) = 1;
  (*(undefined2 *)((u8 *)pipe_frame + 0x8)) = 2;
  (*(undefined2 *)((u8 *)pipe_frame + 0xA)) = 0;
  (*(undefined2 *)((u8 *)pipe_frame + 0xC)) = 3;
  (*(undefined2 *)((u8 *)pipe_frame + 0xE)) = 0;
  (*(undefined2 *)((u8 *)pipe_frame + 0x10)) = 0xffff;
  iVar1 = x002_flag_test(0x498);
  if (iVar1 == 0) {
    x007_map_reset();
    x022_load_char_sprites((int)&(*(undefined2 *)((u8 *)pipe_frame + 0x0)),0x2d0000);
    x022_cutscene_start(0x06060544);
    ((s32 (*)())f_0605E74C)();
    x002_flag_set(0x498);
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

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#undef f_0605E74C
undefined4 f_0605E6E4(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
void f_0605E74C(int param_1,int param_2,int param_3,int param_4);
void f_0605E92C(int param_1,int param_2,int param_3,int param_4);

ORIG(0x0605E6E4) undefined4 f_0605E6E4(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x203);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x98e;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x98f;
  }
  x012_e19(1,0x80);
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E74C) void f_0605E74C(int param_1,int param_2,int param_3,int param_4)
{
  undefined2 *puVar1;
  int iVar2;
  dword dVar3;
  dword a2;
  int iVar4;
  int a1;


  
  (*(volatile u32 *)0x06023B04) = 0x985;
  iVar2 = x012_occ_build(param_1,param_2);
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x012_ai_follow_order(0x20000,0x10000);
  x012_ai_return_home_ex(0x2900000,0xff180000,0x2f00000,1);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x5000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  dVar3 = 0x3300000;
  iVar4 = 1;
  x012_ai_return_home_ex(0x2f00000,0xff430000,0x3300000,1);
  (*(s16 *volatile *)0x0603CA80)[1] = 0xb000;
  x012_occ_clear();
  x012_occ_clear();
  x012_ai_follow_order(0x80000,0x40000);
  iVar2 = 1;
  x012_ai_strategy_magic(0x3e,1);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x1000;
  x012_occ_clear();
  x012_cost_fill(0x30);
  iVar2 = 2;
  x012_unit_has_held_triggers(2, 0x2);
  x012_cost_fill(10);
  a1 = 0x80;
  iVar2 = a1;
  x012_e19(2,0x80);
  x012_cost_fill(10);
  iVar2 = 1;
  x012_unit_has_held_triggers(3, 0x1);
  x012_cost_fill(10);
  iVar2 = a1;
  x012_e19(3,0x80);
  x012_cost_fill(10);
  dVar3 = 0xff370000;
  a2 = 0x2900000;
  iVar4 = 1;
  x012_ai_return_home_ex(0x3500000,0xff370000,0x2900000,1);
  (*(s16 *volatile *)0x0603CA80)[1] = 0xb000;
  x012_occ_clear();
  x012_cost_fill(0x20);
  iVar2 = 2;
  x012_unit_has_held_triggers(1, 0x2);
  x012_cost_fill(10);
  iVar2 = 0;
  x012_unit_set_trigger_mask(1,0);
  x012_cost_fill(10);
  iVar2 = a1;
  x012_e19(1,0x80);
  x012_cost_fill(10);
  iVar2 = 1;
  x012_unit_set_trigger_mask(0,1);
  x012_cost_fill(10);
  iVar2 = 3;
  x012_e36(0,3);
  x012_unit_set_ai_mode(0);
  iVar2 = a1;
  x012_e19(0,0x80);
  x012_cost_fill(10);
  iVar2 = 3;
  x012_e36(1,3);
  x012_unit_set_ai_mode(1);
  iVar2 = 0;
  x012_unit_slot_param(1, 0x0);
  x012_cost_fill(10);
  x012_e19(1,0x80);
  x012_cost_fill(10);
  iVar2 = 0;
  x012_unit_slot_param(0, 0x0);
  x012_cost_fill(10);
  return;
}

ORIG(0x0605E92C) void f_0605E92C(int param_1,int param_2,int param_3,int param_4)
{
  int iVar1;
  dword a1;
  dword a2;
  undefined2 *a3;
  int a1_00;


  
  (*(volatile u32 *)0x06023B04) = 0x98a;
  iVar1 = x012_occ_build(param_1,param_2);
  *(undefined1 *)(iVar1 + 0x5d) = 0;
  x012_ai_follow_order(0xe0000,0x70000);
  x012_ai_strategy_magic(0,1);
  a3 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x3000;
  *(*(u16 *volatile *)0x0603CA20) = *a3;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  iVar1 = 3;
  x012_unit_set_trigger_mask(2,3);
  x012_cost_fill(10);
  iVar1 = 3;
  x012_e36(2,3);
  x012_unit_set_ai_mode(2);
  a1_00 = 0x80;
  iVar1 = a1_00;
  x012_e19(2,0x80);
  x012_cost_fill(10);
  iVar1 = 1;
  x012_unit_has_held_triggers(3, 0x1);
  x012_cost_fill(10);
  iVar1 = a1_00;
  x012_e19(3,0x80);
  x012_cost_fill(10);
  x012_unit_has_held_triggers(1, 0x1);
  iVar1 = 0;
  x012_unit_set_trigger_mask(1,0);
  x012_cost_fill(10);
  iVar1 = a1_00;
  x012_e19(1,0x80);
  x012_cost_fill(10);
  iVar1 = 3;
  x012_e36(0,3);
  x012_unit_set_ai_mode(0);
  iVar1 = 0;
  x012_unit_slot_param(0, 0x0);
  x012_cost_fill(10);
  x012_e19(0,0x80);
  x012_cost_fill(10);
  x012_unit_slot_param(1, 0x0);
  x012_unit_slot_param(2, 0x0);
  iVar1 = 0;
  x012_unit_slot_param(3, 0x0);
  x012_cost_fill(10);
  x012_e36(2,2);
  x012_AI(2,0x3f00000,0x5900000);
  x012_e36(1,2);
  x012_AI(1,0x3f00000,0x5900000);
  x012_e36(3,2);
  x012_AI(3,0x3f00000,0x5900000);
  x012_unit_slot_flags(3);
  x012_e36(3,1);
  x012_ai_strategy_item(2,0x10000000,0x10000000);
  x012_ai_strategy_item(1,0x10000000,0x10000000);
  x012_ai_strategy_item(3,0x10000000,0x10000000);
  (*(s16 *volatile *)0x0603CA80)[1] = 0;
  x012_unit_path_to_partial(0,0x40000,0x20000);
  x012_e36(0,2);
  a2 = 0x7500000;
  a1 = 0x4100000;
  x012_AI(0,0x4100000,0x7500000);
  x012_cost_fill(0x1e);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-10: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define FUN_06070468 ((s32 (*)())0x06070468)
undefined4 f_0605E5FC(void);

ORIG(0x0605E5FC) undefined4 f_0605E5FC(void)
{
  /* funcdiff: --stub 06070468=0,06070030=0,06070060=0,0605E92C=0,02431250=0,0601423C=0,06014090=0,0602A330=0,0602A33C=0 --nargs 06070030=2,06070060=1,06070468=0,0605E92C=0,02431250=2,0601423C=2,06014090=0,0602A330=0,0602A33C=0 */  /* cutscene stubs: the calls' arguments are compared; the child cutscene and the waits would run both versions to the step limit */
  u32 pipe_frame[5];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  
  (*(undefined2 *)((u8 *)pipe_frame + 0x0)) = 0;
  (*(undefined2 *)((u8 *)pipe_frame + 0x2)) = 1;
  (*(undefined2 *)((u8 *)pipe_frame + 0x4)) = 1;
  (*(undefined2 *)((u8 *)pipe_frame + 0x6)) = 0;
  (*(undefined2 *)((u8 *)pipe_frame + 0x8)) = 2;
  (*(undefined2 *)((u8 *)pipe_frame + 0xA)) = 1;
  (*(undefined2 *)((u8 *)pipe_frame + 0xC)) = 3;
  (*(undefined2 *)((u8 *)pipe_frame + 0xE)) = 0;
  (*(undefined2 *)((u8 *)pipe_frame + 0x10)) = 0xffff;
  iVar1 = x002_flag_test(0x499);
  if (iVar1 == 0) {
    (*(code *)0x2431250)(0x15c,0);
    s1st_fade_to_black(0x73,0x1e);
    s1st_fade_wait();
    x002_cutscene_begin();
    FUN_06070468();
    x012_range_from_cost((int)&(*(undefined2 *)((u8 *)pipe_frame + 0x0)),0x2d0000);
    x012_battle_deploy(0x60606c4);
    ((s32 (*)())f_0605E92C)();
    x002_flag_set(0x499);
    x002_cutscene_end();
  }
  return 0;
}

