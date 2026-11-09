/* X1BTL24.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
undefined4 f_0605E080(void);
void f_0605E0B4(void);

ORIG(0x0605E080) undefined4 f_0605E080(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x465);
  if (iVar1 == 0) {
    f_0605E0B4();
    x002_flag_set(0x465);
  }
  return 0;
}

ORIG(0x0605E0B4) void f_0605E0B4(void)
{
  int iVar1;
  int iVar2;
  dword dVar3;
  dword dVar4;
  undefined2 *a3;
  dword dVar5;
  int iVar6;
  int unaff_r13 = (int)({ int v; __asm__ volatile ("mov r13,%0" : "=r"(v) : : "r13"); v; });
  int unaff_r14 = (int)({ int v; __asm__ volatile ("mov r14,%0" : "=r"(v) : : "r14"); v; });
  int in_pr = (int)(__builtin_return_address(0));
  int in_stack_ffffffdc;
  
  x002_cutscene_begin();
  x012_range_from_cost(0x605f8a4,0x260000);
  (*(volatile u32 *)0x06023B04) = 0x966;
  s1st_load_wait();
  x012_battle_tables_mask(0x605f808);
  dVar3 = 0x5900000;
  dVar4 = 0x60701a4;
  x012_ai_strategy_item(0,0x2900000,0x5900000,0x60701a4,in_stack_ffffffdc);
  x012_ai_strategy_magic(0,0,dVar3,dVar4,in_stack_ffffffdc,in_pr);
  a3 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0xf000;
  *(*(u16 *volatile *)0x0603CA20) = *a3;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x012_unit_path_to_partial(0,0x20000,0x10000,(int)a3,in_stack_ffffffdc,in_pr);
  x012_e36(0,2);
  dVar4 = 0x5700000;
  x012_AI(0,0x2900000,0x5700000,0x607018c,in_stack_ffffffdc);
  x012_unit_slot_flags(0);
  x012_e36(0,1);
  iVar6 = 0x4000;
  x012_unit_slot_param(0, 0x4000);
  x012_ai_strategy_item(0x12,0x2900000,0x5700000,0x60701a4,in_stack_ffffffdc);
  x012_e36(0x12,2);
  dVar3 = dVar4;
  x012_AI(0x12,0x2d00000,0x5700000,0x607018c,in_stack_ffffffdc);
  dVar5 = 0x6070198;
  x012_unit_slot_flags(0x12);
  iVar2 = 1;
  x012_e36(0x12,1);
  x012_cost_fill(0xf,iVar2,dVar3,dVar5,in_stack_ffffffdc,in_pr);
  iVar2 = 2;
  dVar5 = 0x60701e0;
  x012_unit_has_held_triggers(0x12, 0x2);
  x012_cost_fill(0x1e,iVar2,dVar3,dVar5,in_stack_ffffffdc,in_pr);
  iVar2 = 0x2000;
  x012_unit_slot_param(0x12, 0x2000);
  x012_cost_fill(0xf,iVar2,dVar3,dVar5,in_stack_ffffffdc,in_pr);
  iVar2 = 0x6000;
  x012_unit_slot_param(0x12, 0x6000);
  x012_cost_fill(0xf,iVar2,dVar3,dVar5,in_stack_ffffffdc,in_pr);
  x012_unit_slot_param(0x12,0x4000);
  x012_cost_fill(0x1e,iVar6,dVar3,dVar5,in_stack_ffffffdc,in_pr);
  dVar5 = 0x60701e0;
  x012_unit_has_held_triggers(0x12, 0x2);
  iVar6 = 0x80;
  x012_e19(0x12,0x80);
  dVar5 = 0x60701e0;
  x012_unit_has_held_triggers(0x12, 0x2);
  x012_unit_set_trigger_mask(0x12,0);
  x012_e19(0x12,0x80);
  x012_ai_strategy_item(1,0x2900000,0x5700000,0x60701a4,in_stack_ffffffdc);
  x012_e36(1,2);
  x012_AI(1,0x2b40000,0x5700000,0x607018c,in_stack_ffffffdc);
  dVar3 = 0x6070198;
  x012_unit_slot_flags(1);
  iVar2 = 1;
  x012_e36(1,1);
  x012_cost_fill(2,iVar2,dVar4,dVar3,in_stack_ffffffdc,in_pr);
  x012_e36(1,2);
  x012_AI(1,0x2b40000,0x5840000,0x607018c,in_stack_ffffffdc);
  x012_unit_slot_flags(1);
  x012_e36(1,1);
  x012_unit_set_trigger_mask(1,0x12);
  x012_ai_strategy_item(0x3d,0x2900000,0x5700000,0x60701a4,in_stack_ffffffdc);
  x012_e36(0x3d,2);
  dVar3 = 0x5500000;
  x012_AI(0x3d,0x2900000,0x5500000,0x607018c,in_stack_ffffffdc);
  x012_unit_slot_flags(0x3d);
  x012_e36(0x3d,1);
  x012_unit_set_trigger_mask(0x3d,0x12);
  dVar4 = 0x60701e0;
  x012_unit_has_held_triggers(1, 0x2);
  x012_e19(1,0x80);
  dVar4 = 0x60701e0;
  x012_unit_has_held_triggers(0x12, 0x2);
  x012_e19(0x12,0x80);
  iVar2 = 3;
  x012_e36(0x3d,3);
  x012_unit_set_ai_mode(0x3d);
  x012_e19(0x3d,0x80);
  dVar4 = 0x60701e0;
  x012_unit_has_held_triggers(0x12, 0x2);
  x012_e19(0x12,0x80);
  iVar2 = 0x3d;
  x012_monster(0,0x3d,dVar3,dVar4,in_stack_ffffffdc,in_pr,unaff_r14,unaff_r13);
  x012_cost_fill(0xf,iVar2,dVar3,dVar4,in_stack_ffffffdc,in_pr);
  x012_unit_set_trigger_mask(0x3d,0x12);
  x012_unit_set_trigger_mask(0,0x12);
  x012_e36(0x3d,3);
  iVar2 = 3;
  x012_e36(0,3);
  x012_unit_set_ai_mode(0);
  x012_e19(0,0x80);
  dVar4 = 0x60701e0;
  x012_unit_has_held_triggers(0x12, 0x2);
  x012_e19(0x12,0x80);
  iVar2 = 0;
  do {
    iVar1 = x012_unit_path_to(0x12,iVar6,dVar3,dVar4,in_stack_ffffffdc,in_pr);
    *(short *)(iVar1 + 8) = *(short *)(iVar1 + 8) + 0x800;
    x012_cost_fill(1,iVar6,dVar3,dVar4,in_stack_ffffffdc,in_pr);
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0x20);
  iVar2 = 0;
  do {
    iVar1 = x012_unit_path_to(0x12,iVar6,dVar3,dVar4,in_stack_ffffffdc,in_pr);
    *(short *)(iVar1 + 8) = *(short *)(iVar1 + 8) + 0x1000;
    x012_cost_fill(1,iVar6,dVar3,dVar4,in_stack_ffffffdc,in_pr);
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0x20);
  iVar2 = 0;
  do {
    iVar1 = x012_unit_path_to(0x12,iVar6,dVar3,dVar4,in_stack_ffffffdc,in_pr);
    *(short *)(iVar1 + 8) = *(short *)(iVar1 + 8) + 0x2000;
    x012_cost_fill(1,iVar6,dVar3,dVar4,in_stack_ffffffdc,in_pr);
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0x20);
  x012_ai_strategy_item(0x12,0x10000000,0x10000000,0x60701a4,in_stack_ffffffdc);
  dVar3 = 0x5700000;
  dVar4 = 0x60701a4;
  x012_ai_strategy_item(0x3f,0x2d00000,0x5700000,0x60701a4,in_stack_ffffffdc);
  s1st_sound_cmd(0x222);
  iVar2 = 1;
  x012_e36(0x3f,1);
  x012_cost_fill(8,iVar2,dVar3,dVar4,in_stack_ffffffdc,in_pr);
  x012_ai_approach_attack(1,1,dVar3,dVar4,in_stack_ffffffdc,in_pr);
  x012_ai_approach_attack(0,1,dVar3,dVar4,in_stack_ffffffdc,in_pr);
  iVar2 = 1;
  x012_ai_approach_attack(0x3d,1,dVar3,dVar4,in_stack_ffffffdc,in_pr);
  x012_cost_fill(0x3c,iVar2,dVar3,dVar4,in_stack_ffffffdc,in_pr);
  x012_monster(0,1,dVar3,dVar4,in_stack_ffffffdc,in_pr,unaff_r14,unaff_r13);
  iVar2 = 3;
  x012_e36(1,3);
  x012_unit_set_ai_mode(1);
  x012_cost_fill(0xf,iVar2,dVar3,dVar4,in_stack_ffffffdc,in_pr);
  x012_monster(0,0x3d,dVar3,dVar4,in_stack_ffffffdc,in_pr,unaff_r14,unaff_r13);
  x012_e19(0x3d,0x80);
  x012_e36(0x3d,3);
  iVar2 = 3;
  x012_e36(0,3);
  x012_unit_set_ai_mode(0);
  x012_e36(0x3d,2);
  x012_AI(0x3d,0x2900000,0x5700000,dVar4,in_stack_ffffffdc);
  x012_unit_slot_flags(0x3d);
  x012_e36(0x3d,1);
  dVar3 = 0x60701a4;
  x012_ai_strategy_item(0x3d,0x10000000,0x10000000,0x60701a4,in_stack_ffffffdc);
  x012_unit_set_trigger_mask(0,1);
  x012_e36(1,3);
  iVar2 = 3;
  x012_e36(0,3);
  x012_unit_set_ai_mode(0);
  x012_e36(1,2);
  x012_AI(1,0x2900000,0x5700000,dVar3,in_stack_ffffffdc);
  x012_unit_slot_flags(1);
  x012_e36(1,1);
  x012_ai_strategy_item(1,0x10000000,0x10000000,0x60701a4,in_stack_ffffffdc);
  x002_cutscene_end();
  return;
}

