/* X1BTL126.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_callbacks_reset ((s32 (*)())FN1ST(0x06010BA8))
#define s1st_dsp_release ((s32 (*)())FN1ST(0x060150F0))
#define s1st_hook_reset ((s32 (*)())FN1ST(0x06010708))
#define s1st_task_off ((s32 (*)())FN1ST(0x060150CC))
#define x007_map_reset ((s32 (*)())0x060545CC)
undefined4 f_0605E258(void);
void f_0605E308(undefined4 param_1,undefined4 param_2,int param_3,int param_4);

ORIG(0x0605E258) undefined4 f_0605E258(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x580);
  if (iVar1 == 0) {
    ((s32 (*)())f_0605E308)();
    x002_flag_set(0x580);
  }
  return 0;
}

ORIG(0x0605E308) void f_0605E308(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  dword dVar2;
  undefined2 *a3;
  dword a2;
  int unaff_r12;
  int unaff_r13;
  int unaff_r14;
  int a1;
  int in_pr;
  
  x007_map_reset();
  x012_range_from_cost(0x605fdf4,0x2d0000);
  x022_cutscene_start(0x0605FBB4);
  (*(volatile u32 *)0x06023B04) = 0x985;
  iVar1 = 0;
  x012_ai_strategy_magic(0,0,param_3,param_4);
  a3 = (*(s16 *volatile *)0x0603CA80);
  dVar2 = 0x603ca80;
  (*(s16 *volatile *)0x0603CA80)[1] = 0xf000;
  *(*(u16 *volatile *)0x0603CA20) = *a3;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  iVar1 = x012_unit_path_to(0,iVar1,0x603ca80,(int)a3);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = (*(volatile u32 *)0x06023AF4);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  iVar1 = x012_unit_path_to(0,iVar1,dVar2,(int)a3);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  x012_unit_path_to_partial(0,0x40000,0x20000,(int)a3);
  x012_e36(0,2);
  dVar2 = 0x6300000;
  x012_AI(0,0x3d00000,0x6300000,(int)a3);
  x012_unit_slot_flags(0);
  iVar1 = 1;
  x012_e36(0,1);
  x012_cost_fill(1,iVar1,dVar2,(int)a3);
  x012_e36(0,2);
  a2 = 0x4d00000;
  dVar2 = a2;
  x012_AI(0,0x3d00000,0x4d00000,(int)a3);
  x012_unit_slot_flags(0);
  iVar1 = 1;
  x012_e36(0,1);
  x012_cost_fill(0xf,iVar1,dVar2,(int)a3);
  x012_ai_strategy_item(0x12,0x3d00000,0x4d00000,(int)a3);
  x012_e36(0x12,2);
  x012_AI(0x12,0x4100000,0x4d00000,(int)a3);
  x012_unit_slot_flags(0x12);
  x012_e36(0x12,1);
  a1 = -0x8000;
  x012_unit_slot_param(0x12,-0x8000);
  x012_ai_strategy_item(0x3d,0x3d00000,0x4d00000,(int)a3);
  x012_e36(0x3d,2);
  x012_AI(0x3d,0x3b00000,0x4d00000,(int)a3);
  x012_unit_slot_flags(0x3d);
  x012_e36(0x3d,1);
  x012_unit_slot_param(0x3d,-0x8000);
  x012_ai_strategy_item(1,0x3d00000,0x4d00000,(int)a3);
  x012_e36(1,2);
  x012_AI(1,0x3f00000,0x4d00000,(int)a3);
  x012_unit_slot_flags(1);
  x012_e36(1,1);
  x012_unit_slot_param(1,-0x8000);
  x012_unit_has_held_triggers(1, 0x2);
  x012_monster(1,0,a2,(int)a3);
  x012_e19(1,0x80,a2,(int)a3);
  iVar1 = 3;
  x012_e36(0,3);
  x012_unit_set_ai_mode(0,iVar1);
  x012_cost_fill(0xf,iVar1,a2,(int)a3);
  x012_unit_set_trigger_mask(0x12,0);
  iVar1 = 4;
  x012_e36(0x12,4);
  x012_unit_set_ai_mode(0x12,iVar1);
  x012_unit_set_trigger_mask(0,0x12);
  x012_e19(0x12,0x80,a2,(int)a3);
  x012_e36(0x3d,2);
  dVar2 = 0x4c00000;
  x012_AI(0x3d,0x3b00000,0x4c00000,(int)a3);
  x012_unit_slot_flags(0x3d);
  x012_e36(0x3d,1);
  x012_e19(0x3d,0x80,dVar2,(int)a3);
  x012_unit_has_held_triggers(0, 0x2);
  iVar1 = a1;
  x012_unit_slot_param(0,-0x8000);
  x012_cost_fill(0xf,iVar1,dVar2,(int)a3);
  x012_ai_follow_order(0x80000,0x10000,dVar2,(int)a3);
  iVar1 = 1;
  x012_ai_strategy_magic(0x3e,1,dVar2,(int)a3);
  x012_occ_clear();
  x012_cost_fill(0xf,iVar1,dVar2,(int)a3);
  x012_e36(0x3e,2);
  dVar2 = 0x3100000;
  x012_AI(0x3e,0x3d00000,0x3100000,(int)a3);
  x012_unit_slot_flags(0x3e);
  x012_e36(0x3e,1);
  iVar1 = 3;
  x012_e36(0x3e,3);
  x012_unit_set_ai_mode(0x3e,iVar1);
  x012_e19(0x3e,0x80,dVar2,(int)a3);
  x012_e19(0,0x80,dVar2,(int)a3);
  iVar1 = 3;
  x012_e36(0x3e,3);
  x012_unit_set_ai_mode(0x3e,iVar1);
  x012_e19(0x3e,0x80,dVar2,(int)a3);
  x012_e19(1,0x80,dVar2,(int)a3);
  iVar1 = 3;
  x012_e36(0x3e,3);
  x012_unit_set_ai_mode(0x3e,iVar1);
  x012_e19(0x3e,0x80,dVar2,(int)a3);
  x012_e19(0x3d,0x80,dVar2,(int)a3);
  x012_unit_has_held_triggers(0x3e, 0x2);
  x012_e19(0x3e,0x80,dVar2,(int)a3);
  x012_e19(1,0x80,dVar2,(int)a3);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x3e, 0x2);
  x012_cost_fill(0x1e,iVar1,dVar2,(int)a3);
  iVar1 = 4;
  x012_e36(0x3e,4);
  x012_unit_set_ai_mode(0x3e,iVar1);
  x012_e19(0x3e,0x80,dVar2,(int)a3);
  x012_unit_has_held_triggers(0x3e, 0x2);
  x012_e19(0x3e,0x80,dVar2,(int)a3);
  x012_e19(0x12,0x80,dVar2,(int)a3);
  iVar1 = 4;
  x012_e36(0x3e,4);
  x012_unit_set_ai_mode(0x3e,iVar1);
  x012_e19(0x3e,0x80,dVar2,(int)a3);
  x012_e19(0,0x80,dVar2,(int)a3);
  iVar1 = 3;
  x012_e36(0x3e,3);
  x012_unit_set_ai_mode(0x3e,iVar1);
  x012_e19(0x3e,0x80,dVar2,(int)a3);
  x012_unit_slot_param(0x3e,-0x8000);
  x012_cost_fill(0xf,a1,dVar2,(int)a3);
  x012_e19(0x3e,0x80,dVar2,(int)a3);
  x012_unit_slot_param(0,-0x8000);
  x012_unit_slot_param(1,-0x8000);
  x012_unit_slot_param(0x3d,-0x8000);
  x012_unit_slot_param(0x12,-0x8000);
  iVar1 = 1;
  x012_ai_strategy_magic(0,1,dVar2,(int)a3);
  x012_occ_clear();
  x012_cost_fill(0xf,iVar1,dVar2,(int)a3);
  x012_monster(0x3d,0,dVar2,(int)a3);
  x012_e19(0x3d,0x80,dVar2,(int)a3);
  iVar1 = 4;
  x012_e36(0x3d,4);
  x012_unit_set_ai_mode(0x3d,iVar1);
  x012_e19(0x3d,0x80,dVar2,(int)a3);
  iVar1 = 3;
  x012_e36(0,3);
  x012_unit_set_ai_mode(0,iVar1);
  x012_e19(0,0x80,dVar2,(int)a3);
  iVar1 = 3;
  x012_e36(0x3d,3);
  x012_unit_set_ai_mode(0x3d,iVar1);
  x012_e19(0x3d,0x80,dVar2,(int)a3);
  iVar1 = 0x12;
  x012_monster(1,0x12,dVar2,(int)a3);
  x012_cost_fill(0xf,iVar1,dVar2,(int)a3);
  x012_e36(0x12,3);
  iVar1 = 3;
  x012_e36(1,3);
  x012_unit_set_ai_mode(1,iVar1);
  x012_cost_fill(0xf,iVar1,dVar2,(int)a3);
  x012_unit_set_trigger_mask(0x12,0);
  x012_unit_set_trigger_mask(1,0);
  x012_e19(1,0x80,dVar2,(int)a3);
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
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
undefined4 f_0605E2C0(undefined4 param_1,undefined4 param_2,int param_3,int param_4);

ORIG(0x0605E2C0) undefined4 f_0605E2C0(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x99c;
  x012_e19(0x3c,0x80);
  x002_cutscene_end();
  return 0;
}

