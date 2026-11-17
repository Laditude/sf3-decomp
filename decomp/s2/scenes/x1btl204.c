/* X1BTL204.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_callbacks_reset ((s32 (*)())FN1ST(0x06010BA8))
#define s1st_dsp_release ((s32 (*)())FN1ST(0x060150F0))
#define s1st_hook_reset ((s32 (*)())FN1ST(0x06010708))
#define s1st_task_off ((s32 (*)())FN1ST(0x060150CC))
#define x007_map_reset ((s32 (*)())0x060545CC)
undefined4 f_0605E340(void);

ORIG(0x0605E340) undefined4 f_0605E340(void)
{
  word *pwVar1;
  int iVar2;
  dword dVar3;
  dword dVar4;
  int iVar5;
  int iVar6;
  dword a2;
  int unaff_r13;
  dword a2_00;
  int unaff_r14;
  int in_pr;
  int in_stack_ffffffdc;
  
  iVar2 = x002_flag_test(0x808);
  if (iVar2 == 0) {
    x007_map_reset();
    x012_range_from_cost(0x606268c,0x2d0000);
    x022_cutscene_start(0x060625E4);
    s1st_sound_cmd(0x22c);
    pwVar1 = (*(s16 *volatile *)0x0603CA80);
    a2_00 = 0x1100000;
    (*(s16 *volatile *)0x0603CA80)[1] = 0x1000;
    *(*(u16 *volatile *)0x0603CA20) = *pwVar1;
    iVar6 = 0;
    (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
    x012_ai_return_home_ex(0x2f00000,-1,0x1100000,0,in_stack_ffffffdc,in_pr);
    a2 = 0x10000;
    x012_unit_path_to_partial(0x14,0x20000,0x10000,iVar6,in_stack_ffffffdc,in_pr);
    x012_e36(0x14,2);
    x012_AI(0x14,0x2d00000,0x1100000,iVar6,in_stack_ffffffdc);
    (*(volatile u8 *)0x06064182) = 0;
    x002_flag_set(0x280);
    (*(volatile u32 *)0x06023AF4) = 0x50;
    s1st_fade_in((*(volatile u32 *)0x06023AF0),0x50);
    x012_unit_slot_flags(0x14);
    x012_e36(0x14,1);
    x012_unit_slot_param(0x14,0x1000);
    dVar3 = 0x20000;
    dVar4 = a2;
    x012_unit_path_to_partial(0x3d,0x20000,0x10000,iVar6,in_stack_ffffffdc,in_pr);
    iVar2 = x012_unit_path_to(0x14,dVar3,dVar4,iVar6,in_stack_ffffffdc,in_pr);
    if (iVar2 != 0) {
      x012_ai_strategy_item
                (0x3d,*(int *)(iVar2 + 0xc),*(int *)(iVar2 + 0x14),iVar6,in_stack_ffffffdc);
    }
    x012_e36(0x3d,2);
    dVar3 = 0xf00000;
    x012_AI(0x3d,0x2f00000,0xf00000,iVar6,in_stack_ffffffdc);
    x012_unit_slot_flags(0x3d);
    x012_e36(0x3d,1);
    x012_unit_slot_param(0x3d,0x1000);
    dVar4 = 0x20000;
    x012_unit_path_to_partial(0x15,0x20000,0x10000,iVar6,in_stack_ffffffdc,in_pr);
    iVar2 = x012_unit_path_to(0x14,dVar4,a2,iVar6,in_stack_ffffffdc,in_pr);
    if (iVar2 != 0) {
      x012_ai_strategy_item
                (0x15,*(int *)(iVar2 + 0xc),*(int *)(iVar2 + 0x14),iVar6,in_stack_ffffffdc);
    }
    x012_e36(0x15,2);
    x012_AI(0x15,0x2b00000,0xf00000,iVar6,in_stack_ffffffdc);
    x012_unit_slot_flags(0x15);
    x012_e36(0x15,1);
    iVar5 = 0x1000;
    x012_unit_slot_param(0x15,0x1000);
    iVar2 = 0x1e;
    x012_cost_fill(0x1e,iVar5,dVar3,iVar6,in_stack_ffffffdc,in_pr);
    iVar2 = x012_occ_build(iVar2,iVar5);
    *(undefined1 *)(iVar2 + 0x5d) = 0;
    pwVar1 = (*(s16 *volatile *)0x0603CA80);
    pwVar1[4] = 0;
    pwVar1[5] = 10;
    *pwVar1 = 0x71c;
    x012_ai_follow_order(0x30000,0x18000,dVar3,iVar6,in_stack_ffffffdc);
    dVar4 = 0xffa60000;
    iVar6 = 1;
    x012_ai_return_home_ex(0x2f00000,0xffa60000,0x1100000,1,in_stack_ffffffdc,in_pr);
    x012_occ_clear();
    x012_cost_fill(0x1e,dVar4,a2_00,iVar6,in_stack_ffffffdc,in_pr);
    s1st_task_add(FN(0x0605EEC4),0x100);
    iVar2 = 0x3d;
    x012_monster(0x15,0x3d,a2_00,iVar6,in_stack_ffffffdc,in_pr,unaff_r14,unaff_r13);
    x012_cost_fill(0x14,iVar2,a2_00,iVar6,in_stack_ffffffdc,in_pr);
    iVar2 = 1;
    x012_unit_has_held_triggers(0x15, 0x1);
    x012_cost_fill(10,iVar2,a2_00,iVar6,in_stack_ffffffdc,in_pr);
    iVar2 = 0x14;
    x012_unit_set_trigger_mask(0x15,0x14);
    x012_cost_fill(3,iVar2,a2_00,iVar6,in_stack_ffffffdc,in_pr);
    (*(volatile u32 *)0x06023B04) = 0x9a8;
    x012_e19(0x15,0x80,a2_00,iVar6);
    iVar2 = 0x3d;
    x012_monster(0x14,0x3d,a2_00,iVar6,in_stack_ffffffdc,in_pr,unaff_r14,unaff_r13);
    x012_cost_fill(10,iVar2,a2_00,iVar6,in_stack_ffffffdc,in_pr);
    x012_e36(0x14,3);
    iVar2 = 3;
    x012_e36(0x3d,3);
    x012_unit_set_ai_mode(0x3d,iVar2);
    x012_cost_fill(5,iVar2,a2_00,iVar6,in_stack_ffffffdc,in_pr);
    iVar2 = 0x1000;
    x012_unit_slot_param(0x14,0x1000);
    x012_cost_fill(5,iVar2,a2_00,iVar6,in_stack_ffffffdc,in_pr);
    x012_e19(0x14,0x80,a2_00,iVar6);
    x012_unit_has_held_triggers(0x3d, 0x1);
    iVar2 = 1;
    x012_unit_has_held_triggers(0x15, 0x1);
    x012_cost_fill(10,iVar2,a2_00,iVar6,in_stack_ffffffdc,in_pr);
    x012_unit_slot_param(0x3d,0x1000);
    iVar2 = 0x1000;
    x012_unit_slot_param(0x15,0x1000);
    x012_cost_fill(10,iVar2,a2_00,iVar6,in_stack_ffffffdc,in_pr);
    pwVar1 = (*(s16 *volatile *)0x0603CA80);
    pwVar1[4] = 0;
    pwVar1[5] = 6;
    *pwVar1 = 0xff4a;
    x012_ai_follow_order(0x90000,0x40000,a2_00,iVar6,in_stack_ffffffdc);
    iVar5 = 1;
    x012_ai_return_home_ex(0x3700000,0xff000000,0x2f00000,1,in_stack_ffffffdc,in_pr);
    x012_unit_path_to_partial(0x3e,0x20000,0x10000,iVar5,in_stack_ffffffdc,in_pr);
    x012_unit_path_to_partial(0x3f,0x20000,0x10000,iVar5,in_stack_ffffffdc,in_pr);
    x012_unit_path_to_partial(0x40,0x20000,0x10000,iVar5,in_stack_ffffffdc,in_pr);
    dVar3 = 0x3000000;
    x012_ai_strategy_item(0x3e,0x3200000,0x3000000,iVar5,in_stack_ffffffdc);
    x012_ai_strategy_item(0x3f,0x3200000,0x3000000,iVar5,in_stack_ffffffdc);
    x012_ai_strategy_item(0x40,0x3200000,0x3000000,iVar5,in_stack_ffffffdc);
    x012_path_dirs(0x3e,0x6062698,dVar3,iVar5,in_stack_ffffffdc,in_pr);
    x012_path_dirs(0x3f,0x60626fc,dVar3,iVar5,in_stack_ffffffdc,in_pr);
    dVar4 = 0x6062754;
    x012_path_dirs(0x40,0x6062754,dVar3,iVar5,in_stack_ffffffdc,in_pr);
    x012_cost_fill(0x5a,dVar4,dVar3,iVar5,in_stack_ffffffdc,in_pr);
    iVar2 = 1;
    x012_unit_has_held_triggers(0x3f, 0x1);
    x012_cost_fill(10,iVar2,dVar3,iVar5,in_stack_ffffffdc,in_pr);
    iVar2 = 4;
    x012_e36(0x3f,4);
    x012_unit_set_ai_mode(0x3f,iVar2);
    x012_e19(0x3f,0x80,dVar3,iVar5);
    iVar2 = 1;
    x012_unit_has_held_triggers(0x3e, 0x1);
    x012_cost_fill(10,iVar2,dVar3,iVar5,in_stack_ffffffdc,in_pr);
    iVar2 = 0;
    x012_unit_slot_param(0x3e,0x0);
    x012_cost_fill(0x1e,iVar2,dVar3,iVar5,in_stack_ffffffdc,in_pr);
    iVar2 = 0x80;
    x012_e19(0x3e,0x80,dVar3,iVar5);
    x012_cost_fill(0x1e,iVar2,dVar3,iVar5,in_stack_ffffffdc,in_pr);
    iVar6 = -0x8000;
    iVar2 = iVar6;
    x012_unit_slot_param(0x40,-0x8000);
    x012_cost_fill(10,iVar2,dVar3,iVar5,in_stack_ffffffdc,in_pr);
    dVar4 = 0x6061f84;
    x012_path_dirs(0x40,0x6061f84,dVar3,iVar5,in_stack_ffffffdc,in_pr);
    x012_ai_return_home(0x40,dVar4,dVar3,iVar5,in_stack_ffffffdc);
    x012_cost_fill(0x14,dVar4,dVar3,iVar5,in_stack_ffffffdc,in_pr);
    iVar2 = 0x80;
    x012_e19(0x40,0x80,dVar3,iVar5);
    x012_cost_fill(10,iVar2,dVar3,iVar5,in_stack_ffffffdc,in_pr);
    iVar2 = iVar6;
    x012_unit_slot_param(0x3e,-0x8000);
    x012_cost_fill(10,iVar2,dVar3,iVar5,in_stack_ffffffdc,in_pr);
    iVar2 = 1;
    x012_unit_has_held_triggers(0x3f, 0x1);
    x012_cost_fill(10,iVar2,dVar3,iVar5,in_stack_ffffffdc,in_pr);
    pwVar1 = (*(s16 *volatile *)0x0603CA80);
    pwVar1[4] = 0;
    pwVar1[5] = 0x3c;
    *pwVar1 = 0xf8e4;
    x012_e36(0x3f,2);
    dVar4 = 0x2f00000;
    x012_AI(0x3f,0x3700000,0x2f00000,iVar5,in_stack_ffffffdc);
    x012_unit_slot_flags(0x3f);
    iVar2 = 1;
    x012_e36(0x3f,1);
    x012_cost_fill(0x14,iVar2,dVar4,iVar5,in_stack_ffffffdc,in_pr);
    x012_e36(0x3f,2);
    dVar4 = 0x2d00000;
    x012_AI(0x3f,0x3700000,0x2d00000,iVar5,in_stack_ffffffdc);
    iVar2 = 0x40;
    x012_monster(0x3e,0x40,dVar4,iVar5,in_stack_ffffffdc,in_pr,unaff_r14,unaff_r13);
    x012_cost_fill(0x14,iVar2,dVar4,iVar5,in_stack_ffffffdc,in_pr);
    x012_e36(0x3f,1);
    x012_unit_slot_param(0x3e,-0x8000);
    iVar2 = iVar6;
    x012_unit_slot_param(0x40,-0x8000);
    x012_cost_fill(10,iVar2,dVar4,iVar5,in_stack_ffffffdc,in_pr);
    x012_unit_has_held_triggers(0x3e, 0x1);
    iVar2 = 1;
    x012_unit_has_held_triggers(0x40, 0x1);
    x012_cost_fill(10,iVar2,dVar4,iVar5,in_stack_ffffffdc,in_pr);
    x012_e36(0x3e,2);
    dVar4 = 0x2e00000;
    x012_AI(0x3e,0x3900000,0x2e00000,iVar5,in_stack_ffffffdc);
    x012_unit_slot_flags(0x3e);
    x012_e36(0x3e,1);
    x012_e36(0x40,2);
    x012_AI(0x40,0x3500000,0x2e00000,iVar5,in_stack_ffffffdc);
    x012_unit_slot_flags(0x40);
    x012_e36(0x40,1);
    iVar2 = 4;
    x012_e36(0x3f,4);
    x012_unit_set_ai_mode(0x3f,iVar2);
    x012_e19(0x3f,0x80,dVar4,iVar5);
    iVar2 = 0x40;
    x012_monster(0x3e,0x40,dVar4,iVar5,in_stack_ffffffdc,in_pr,unaff_r14,unaff_r13);
    x012_cost_fill(0x14,iVar2,dVar4,iVar5,in_stack_ffffffdc,in_pr);
    x012_unit_has_held_triggers(0x3e, 0x1);
    iVar2 = 1;
    x012_unit_has_held_triggers(0x40, 0x1);
    x012_cost_fill(10,iVar2,dVar4,iVar5,in_stack_ffffffdc,in_pr);
    x012_unit_slot_param(0x3e,-0x8000);
    x012_unit_slot_param(0x40,-0x8000);
    x012_cost_fill(3,iVar6,dVar4,iVar5,in_stack_ffffffdc,in_pr);
    iVar2 = 3;
    x012_e36(0x3e,3);
    x012_unit_set_ai_mode(0x3e,iVar2);
    iVar2 = 0x80;
    x012_e19(0x3e,0x80,dVar4,iVar5);
    x012_cost_fill(5,iVar2,dVar4,iVar5,in_stack_ffffffdc,in_pr);
    x012_e36(0x3f,3);
    iVar2 = 3;
    x012_e36(0x40,3);
    x012_unit_set_ai_mode(0x40,iVar2);
    x012_cost_fill(10,iVar2,dVar4,iVar5,in_stack_ffffffdc,in_pr);
    iVar2 = 1;
    x012_unit_has_held_triggers(0x40, 0x1);
    x012_cost_fill(10,iVar2,dVar4,iVar5,in_stack_ffffffdc,in_pr);
    x012_e19(0x40,0x80,dVar4,iVar5);
    x012_ai_follow_order(0x180000,0x180000,dVar4,iVar5,in_stack_ffffffdc);
    pwVar1 = (*(s16 *volatile *)0x0603CA80);
    iVar2 = 1;
    (*(s16 *volatile *)0x0603CA80)[10] = 0x5555;
    pwVar1[4] = 0;
    pwVar1[5] = 2;
    pwVar1[1] = 0xa000;
    *pwVar1 = 0xec00;
    x012_ai_strategy_magic(0x14,1,dVar4,iVar5,in_stack_ffffffdc,in_pr);
    x012_occ_clear();
    x012_cost_fill(0x1e,iVar2,dVar4,iVar5,in_stack_ffffffdc,in_pr);
    iVar2 = 0x15;
    x012_monster(0x14,0x15,dVar4,iVar5,in_stack_ffffffdc,in_pr,unaff_r14,unaff_r13);
    x012_cost_fill(0x14,iVar2,dVar4,iVar5,in_stack_ffffffdc,in_pr);
    x012_unit_slot_param(0x14,0x1000);
    iVar2 = 0x1000;
    x012_unit_slot_param(0x15,0x1000);
    x012_cost_fill(5,iVar2,dVar4,iVar5,in_stack_ffffffdc,in_pr);
    iVar2 = 3;
    x012_e36(0x15,3);
    x012_unit_set_ai_mode(0x15,iVar2);
    x012_e19(0x15,0x80,dVar4,iVar5);
    iVar2 = 3;
    x012_e36(0x14,3);
    x012_unit_set_ai_mode(0x14,iVar2);
    x012_cost_fill(5,iVar2,dVar4,iVar5,in_stack_ffffffdc,in_pr);
    iVar2 = 4;
    x012_e36(0x3d,4);
    x012_unit_set_ai_mode(0x3d,iVar2);
    x012_e19(0x3d,0x80,dVar4,iVar5);
    x012_e36(0x14,3);
    iVar2 = 3;
    x012_e36(0x15,3);
    x012_unit_set_ai_mode(0x15,iVar2);
    x012_cost_fill(0x1e,iVar2,dVar4,iVar5,in_stack_ffffffdc,in_pr);
    (*(volatile u8 *)0x06064182) = 1;
    x002_flag_clear(0x280);
    x002_flag_set(0x808);
    s1st_task_remove(FN(0x0605EEC4));
    (*(volatile u32 *)0x06023AF4) = 1;
    x012_unit_clear_status(0, 0x0, 0x0);
    (*(volatile u32 *)0x06023AF4) = 0x1e;
    s1st_sound_cmd(0xfb);
    bank_s2_file_load(0x16a,0);
    x002_scene_load_files(1);
    s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    x002_cutscene_end();
    s1st_hook_reset();
    s1st_task_off();
    s1st_callbacks_reset();
    x002_scene_load_files(2);
    iVar2 = x002_flag_test(0x131);
    if (iVar2 != 0) {
      x002_scene_load_files(0xc);
    }
    s1st_dsp_release();
    s1st_load_wait();
  }
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605EE14 ((s32 (*)())FN(0x0605EE14))
undefined4 f_0605EAAC(void);
undefined4 f_0605EDC8(undefined4 param_1,undefined4 param_2,int param_3,int param_4);

ORIG(0x0605EAAC) undefined4 f_0605EAAC(void)
{
  int iVar1;
  dword a1;
  dword a2;
  undefined2 *a3;
  int a1_00;




  
  x002_cutscene_begin();
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x012_range_from_cost(0x6062810,0x2d0000);
  x012_battle_deploy(0x6062798);
  s1st_sound_cmd(0x22c);
  x012_ai_return_home_ex(0x3d00000,-1,0x2d00000,0);
  a3 = (*(s16 *volatile *)0x0603CA80);
  a2 = 0x603ca80;
  (*(s16 *volatile *)0x0603CA80)[1] = 0x6000;
  *(*(u16 *volatile *)0x0603CA20) = *a3;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  (*(volatile u8 *)0x06064182) = 0;
  x012_e36(0x3e,5);
  iVar1 = (*(volatile u32 *)0x06023AF4);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x012_cost_fill(0x1e);
  s1st_task_add(FN(0x0605EEC4),0x100);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x3e, 0x1);
  x012_cost_fill(10);
  x012_path_dirs(0x3e,0x6061b0c);
  (*(volatile u32 *)0x06023B04) = 0x9b2;
  a1_00 = 0x80;
  iVar1 = a1_00;
  x012_e19(0x3e,0x80);
  x012_cost_fill(10);
  x012_e36(0x14,4);
  iVar1 = 4;
  x012_e36(0x15,4);
  x012_cost_fill(10);
  iVar1 = 4;
  x012_e36(0x3d,4);
  x012_unit_set_ai_mode(0x3d);
  x012_e19(0x3e,0x80);
  iVar1 = 0x15;
  x012_monster(0x3d,0x15);
  x012_cost_fill(0x14);
  x012_unit_slot_param(0x3d, -0x2000);
  iVar1 = 0x2000;
  x012_unit_slot_param(0x15, 0x2000);
  x012_cost_fill(5);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x3e, 0x2);
  x012_cost_fill(10);
  x012_path_dirs(0x3e,0x6061b0c);
  iVar1 = a1_00;
  x012_e19(0x3e,0x80);
  x012_cost_fill(0x14);
  iVar1 = 3;
  x012_unit_has_held_triggers(0x3e, 0x3);
  x012_cost_fill(0xf);
  x012_path_dirs(0x3e,0x6061b0c);
  iVar1 = a1_00;
  x012_e19(0x3e,0x80);
  f_0605EE14(0x3e);
  x012_cost_fill(0x14);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x14, 0x1);
  x012_cost_fill(10);
  iVar1 = a1_00;
  x012_e19(0x14,0x80);
  x012_cost_fill(5);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x15, 0x1);
  x012_cost_fill(10);
  iVar1 = 3;
  x012_e36(0x15,3);
  x012_unit_set_ai_mode(0x15);
  iVar1 = a1_00;
  x012_e19(0x15,0x80);
  x012_cost_fill(5);
  iVar1 = 3;
  x012_e36(0x14,3);
  x012_unit_set_ai_mode(0x14);
  iVar1 = 4;
  x012_e36(0x3d,4);
  x012_unit_set_ai_mode(0x3d);
  x012_e19(0x3d,0x80);
  x012_cost_fill(0xf);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x3d, 0x1);
  x012_cost_fill(10);
  iVar1 = 0x14;
  x012_unit_set_trigger_mask(0x3d,0x14);
  x012_cost_fill(5);
  x012_e19(0x3d,0x80);
  x012_e36(0x15,3);
  iVar1 = 3;
  x012_e36(0x14,3);
  x012_unit_set_ai_mode(0x14);
  x012_cost_fill(0x1e);
  x012_path_dirs(0x14,0x606281c);
  x012_path_dirs(0x15,0x6062838);
  a1 = 0x606285c;
  x012_path_dirs(0x3d,0x606285c);
  x012_cost_fill(0x2d);
  s1st_task_remove(FN(0x0605EEC4));
  (*(volatile u32 *)0x06023AF4) = 1;
  x012_unit_clear_status(0, 0x0, 0x0);
  (*(volatile u32 *)0x06023AF4) = 0x78;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0x78);
  s1st_fade_wait();
  (*(volatile u8 *)0x06064182) = 1;
  s1st_sound_cmd(0xfb);
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605EDC8) undefined4 f_0605EDC8(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x9c4;
  x012_e19(0x3c,0x80);
  x002_cutscene_end();
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605EEC4(int p1,int p2,int p3,int p4);

/* 17 Nov 2026: a cutscene task (added and removed with X022 in); the port read its 0x0607xxxx calls as X012's slots (retarget.py had no state for a task): they are S2's X022 slots, here S3's fade_color (slot 71; S2 56): the lightning's flashes, where S3's slot 56 turned the camera (docs/ENGINE_NOTES.md, the battle-77 draw-job queue overflow) */
ORIG(0x0605EEC4) void f_0605EEC4(int p1,int p2,int p3,int p4)
{
  /* r7 stays the caller's (or the last average) and goes on to fade_color, which reads r4-r6 */
  int a;
  int b;
  int t;
  u8 v;

  if ((*(volatile u8 *)0x06062898) == 0) {
    if (20000 < (*(volatile u32 *)0x06062894)) {
      (*(volatile u8 *)0x06062898) = 3;
      (*(volatile u32 *)0x06062894) = 0;
    }
    if (15000 < (*(volatile u32 *)0x06062894)) {
      a = s1st_rand16();
      b = s1st_rand16();
      t = (a >> 4) % 100 + (b >> 4) % 100;
      p4 = t / 2;
      if (90 < p4) {
        (*(volatile u8 *)0x06062898) = 2;
      }
    }
    if (10000 < (*(volatile u32 *)0x06062894)) {
      a = s1st_rand16();
      b = s1st_rand16();
      t = (a >> 4) % 100 + (b >> 4) % 100;
      p4 = t / 2;
      if (95 < p4) {
        (*(volatile u8 *)0x06062898) = 3;
      }
    }
  }
  v = (*(volatile u8 *)0x06062898);
  if (v == 0) {
    (*(volatile u32 *)0x06023AF4) = 1;
    x022_fade_color(0,0,0,p4);
  }
  else {
    (*(volatile u32 *)0x06023AF4) = 1;
    if (v == 2) {
      x022_fade_color(200,200,200,p4);
    }
    else if (v < 3) {
      if (v == 1) {
        x022_fade_color(0x96,0x96,0x96,p4);
      }
    }
    else if (v == 3) {
      x022_fade_color(0xff,0xff,0xff,p4);
      s1st_sound_cmd(0x21c);
    }
    (*(volatile u8 *)0x06062898) = (*(volatile u8 *)0x06062898) - 1;
  }
  a = s1st_rand16();
  b = s1st_rand16();
  t = (a >> 4) % 200 + (b >> 4) % 200;
  (*(volatile u32 *)0x06062894) = (*(volatile u32 *)0x06062894) + t / 2;
}

