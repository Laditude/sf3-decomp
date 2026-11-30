/* X1BTL103.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#include "split.h"         /* (BANK_SYNC) the Synchronology's split battles: split_arm */

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_callbacks_reset ((s32 (*)())FN1ST(0x06010BA8))
#define s1st_dsp_release ((s32 (*)())FN1ST(0x060150F0))
#define s1st_hook_reset ((s32 (*)())FN1ST(0x06010708))
#define s1st_task_off ((s32 (*)())FN1ST(0x060150CC))
#define x007_map_reset ((s32 (*)())0x060545CC)
#define x007_unit_obj_replace ((s32 (*)())0x06054638)
#define FUN_06070474 ((s32 (*)())0x06070474)
#define FUN_06070480 ((s32 (*)())0x06070480)
#define f_06060E64 ((s32 (*)())FN(0x06060E64))
undefined4 f_0605E520(void);
undefined4 f_0605EDC4(void);
undefined4 f_0605F278(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
undefined4 f_0605F30C(int param_1,undefined4 param_2,undefined4 param_3,int param_4);
undefined4 f_0605F608(word param_1,undefined4 param_2,undefined4 param_3,undefined2 *param_4, undefined2 *param_5);
undefined4 f_0605F71C(short param_1,short param_2,short param_3);

ORIG(0x0605E520) undefined4 f_0605E520(void)
{
  u32 pipe_frame[13];   /* the stack locals at Ghidra's offsets */
  undefined2 *puVar1;
  int iVar2;
  undefined2 *a1;
  dword dVar3;
  dword dVar4;
  int iVar5;
  dword dVar6;
  word *a3;
  int iVar7;
  int in_pr;
  int a4;
  int a5;
  int a6;
  
  /* the list X022 0x06070030 reads through r4 (the original's halfwords at r15 + 0..8: characters 3 and 2, each 1,
   * then -1; 11 Nov 2026: never stored) */
  ((s16 *)pipe_frame)[0] = 3;
  ((s16 *)pipe_frame)[1] = 1;
  ((s16 *)pipe_frame)[2] = 2;
  ((s16 *)pipe_frame)[3] = 1;
  ((s16 *)pipe_frame)[4] = -1;
  a4 = 0x30001;
  a5 = 0x20001;
  a6 = ((u32)((u32)(u16)(0xffff) << 16) | (u32)(u16)((*(undefined2 *)((u8 *)pipe_frame + 0xA))));
  iVar2 = x002_flag_test(0x409);
  if (iVar2 != 1) {
    x007_map_reset();
    bank_s1_file_load_wait(0x439,0x210000);
    x005_sprite_register_sheet(0x210000);
    x002_flag_set(0x131);
    x012_range_from_cost((int)&(*(u8 *)((u8 *)pipe_frame + 0x0)),0x2d0000);
    x022_cutscene_start(0x060612E8);
    x012_ai_return_home_ex(0x4e00000,-1,0x2b00000,0,a4,a5);
    a1 = (*(s16 *volatile *)0x0603CA80);
    dVar4 = 0x603ca20;
    a3 = (*(s16 *volatile *)0x0603CA80) + 1;
    *a3 = 0;
    puVar1 = (*(u16 *volatile *)0x0603CA20);
    (*(u16 *volatile *)0x0603CA20)[1] = 0;
    *a3 = 0xf556;
    *puVar1 = *a1;
    (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
    iVar2 = x012_unit_path_to(0x3e,(int)a1,0x603ca20,(int)a3,a4,a5);
    *(undefined1 *)(iVar2 + 0x5c) = 0;
    iVar2 = x012_unit_path_to(0x3f,(int)a1,dVar4,(int)a3,a4,a5);
    *(undefined1 *)(iVar2 + 0x5c) = 0;
    iVar2 = x012_unit_path_to(0x40,(int)a1,dVar4,(int)a3,a4,a5);
    *(undefined1 *)(iVar2 + 0x5c) = 0;
    iVar2 = (*(volatile u32 *)0x06023AF4);
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    x012_list_adjacent(2,iVar2,dVar4,(int)a3);
    x012_cost_fill(0x1e,iVar2,dVar4,(int)a3,a4,a5);
    dVar3 = 0x6060f90;
    x012_path_dirs(2,0x6060f90,dVar4,(int)a3,a4,a5);
    x012_ai_return_home(2,dVar3,dVar4,(int)a3,a4);
    x012_cost_fill(8,dVar3,dVar4,(int)a3,a4,a5);
    (*(volatile u32 *)0x06023B04) = 0x985;
    iVar2 = 0x80;
    x012_e19(2,0x80,dVar4,(int)a3);
    x012_cost_fill(8,iVar2,dVar4,(int)a3,a4,a5);
    x012_e36(0x3d,3);
    iVar2 = 3;
    x012_e36(3,3);
    x012_unit_set_ai_mode(3,iVar2);
    x012_list_adjacent(3,iVar2,dVar4,(int)a3);
    x012_cost_fill(0x14,iVar2,dVar4,(int)a3,a4,a5);
    dVar3 = 0x6061124;
    x012_path_dirs(3,0x6061124,dVar4,(int)a3,a4,a5);
    x012_ai_return_home(3,dVar3,dVar4,(int)a3,a4);
    x012_cost_fill(0x12,dVar3,dVar4,(int)a3,a4,a5);
    iVar2 = 0x80;
    x012_e19(3,0x80,dVar4,(int)a3);
    x012_cost_fill(0x24,iVar2,dVar4,(int)a3,a4,a5);
    x012_list_adjacent(1,iVar2,dVar4,(int)a3);
    iVar2 = 1;
    x012_unit_has_held_triggers(2, 0x1);
    x012_cost_fill(0x10,iVar2,dVar4,(int)a3,a4,a5);
    iVar2 = 0;
    FUN_06070474(2, 0x0);
    x012_cost_fill(0x18,iVar2,dVar4,(int)a3,a4,a5);
    dVar4 = 0xc0000;
    dVar3 = 0x60000;
    iVar7 = 0;
    iVar5 = 0x48;
    x012_occ_get(0x60000,0xc0000, 0x48, 0x0);
    iVar2 = x012_occ_build(dVar3,dVar4);
    *(undefined1 *)(iVar2 + 0x5d) = 0;
    x012_ai_follow_order(0x10000,0x10000,iVar5,iVar7,a4);
    dVar3 = 0x2700000;
    iVar7 = 1;
    x012_ai_return_home_ex(0x4e00000,0xff4c0000,0x2700000,1,a4,a5);
    iVar5 = 0x6000;
    iVar2 = iVar5;
    x012_unit_slot_param(2, 0x6000);
    x012_cost_fill(0xc,iVar2,dVar3,iVar7,a4,a5);
    iVar2 = -0x8000;
    x012_unit_slot_param(2, -0x8000);
    x012_cost_fill(0x24,iVar2,dVar3,iVar7,a4,a5);
    iVar2 = 0x80;
    x012_e19(2,0x80,dVar3,iVar7);
    x012_cost_fill(0x18,iVar2,dVar3,iVar7,a4,a5);
    iVar7 = 0;
    iVar2 = 0x24;
    x012_occ_get(0xfffa0000,0xfff40000, 0x24, 0x0);
    x012_ai_follow_order(0x20000,0x10000,iVar2,iVar7,a4);
    dVar6 = 0x2b00000;
    iVar7 = 1;
    x012_ai_return_home_ex(0x4e00000,0xff380000,0x2b00000,1,a4,a5);
    x012_unit_slot_param(2, 0x6000);
    x012_cost_fill(4,iVar5,dVar6,iVar7,a4,a5);
    iVar2 = 0x4000;
    x012_unit_slot_param(2, 0x4000);
    x012_cost_fill(8,iVar2,dVar6,iVar7,a4,a5);
    x012_path_search(2,iVar2,dVar6,iVar7,a4);
    x012_list_adjacent(0x3d,iVar2,dVar6,iVar7);
    x012_e36(2,3);
    iVar2 = 3;
    x012_e36(3,3);
    x012_unit_set_ai_mode(3,iVar2);
    x012_cost_fill(0x38,iVar2,dVar6,iVar7,a4,a5);
    iVar2 = 1;
    x012_unit_has_held_triggers(1, 0x1);
    x012_cost_fill(0x10,iVar2,dVar6,iVar7,a4,a5);
    x012_unit_slot_param(2, 0x2000);
    iVar5 = -0x2000;
    iVar2 = iVar5;
    x012_unit_slot_param(3, -0x2000);
    x012_cost_fill(2,iVar2,dVar6,iVar7,a4,a5);
    x012_unit_slot_param(2, 0x0);
    iVar2 = 0;
    x012_unit_slot_param(3, 0x0);
    x012_cost_fill(4,iVar2,dVar6,iVar7,a4,a5);
    iVar2 = 0x80;
    x012_e19(1,0x80,dVar6,iVar7);
    x012_cost_fill(0x18,iVar2,dVar6,iVar7,a4,a5);
    iVar2 = 0x4000;
    x012_unit_slot_param(0x3d, 0x4000);
    x012_cost_fill(4,iVar2,dVar6,iVar7,a4,a5);
    iVar2 = -0x8000;
    x012_unit_slot_param(0x3d, -0x8000);
    x012_cost_fill(8,iVar2,dVar6,iVar7,a4,a5);
    iVar2 = 3;
    x012_e36(0x3d,3);
    x012_cost_fill(0x10,iVar2,dVar6,iVar7,a4,a5);
    iVar2 = 0x80;
    x012_e19(0x3d,0x80,dVar6,iVar7);
    x012_cost_fill(0x10,iVar2,dVar6,iVar7,a4,a5);
    x012_path_search(1,iVar2,dVar6,iVar7,a4);
    x012_list_adjacent(0,iVar2,dVar6,iVar7);
    x012_unit_has_held_triggers(0, 0x1);
    iVar2 = 1;
    x012_unit_has_held_triggers(1, 0x1);
    x012_cost_fill(0x1c,iVar2,dVar6,iVar7,a4,a5);
    x012_unit_slot_param(0, -0x2000);
    iVar2 = 0x2000;
    x012_unit_slot_param(1, 0x2000);
    x012_cost_fill(6,iVar2,dVar6,iVar7,a4,a5);
    x012_unit_slot_param(0, -0x4000);
    iVar2 = 0x4000;
    x012_unit_slot_param(1, 0x4000);
    x012_cost_fill(0x1c,iVar2,dVar6,iVar7,a4,a5);
    x012_unit_slot_param(0, -0x2000);
    iVar2 = 0x2000;
    x012_unit_slot_param(1, 0x2000);
    x012_cost_fill(0x10,iVar2,dVar6,iVar7,a4,a5);
    iVar2 = 0x80;
    x012_e19(0,0x80,dVar6,iVar7);
    x012_cost_fill(0x10,iVar2,dVar6,iVar7,a4,a5);
    x012_path_search(0,iVar2,dVar6,iVar7,a4);
    x012_list_adjacent(2,iVar2,dVar6,iVar7);
    x012_unit_slot_param(2, 0x2000);
    iVar2 = iVar5;
    x012_unit_slot_param(3, -0x2000);
    x012_cost_fill(6,iVar2,dVar6,iVar7,a4,a5);
    x012_unit_slot_param(2, 0x4000);
    iVar2 = -0x4000;
    x012_unit_slot_param(3, -0x4000);
    x012_cost_fill(0x18,iVar2,dVar6,iVar7,a4,a5);
    x012_unit_slot_param(3, -0x2000);
    x012_cost_fill(0x10,iVar5,dVar6,iVar7,a4,a5);
    iVar2 = 0x80;
    x012_e19(3,0x80,dVar6,iVar7);
    x012_cost_fill(8,iVar2,dVar6,iVar7,a4,a5);
    iVar2 = 0x2000;
    x012_unit_slot_param(2, 0x2000);
    x012_cost_fill(8,iVar2,dVar6,iVar7,a4,a5);
    iVar2 = 3;
    x012_e36(0x3d,3);
    x012_cost_fill(0x10,iVar2,dVar6,iVar7,a4,a5);
    iVar2 = 0x80;
    x012_e19(0x3d,0x80,dVar6,iVar7);
    x012_cost_fill(8,iVar2,dVar6,iVar7,a4,a5);
    iVar2 = 3;
    x012_e36(2,3);
    x012_cost_fill(0x18,iVar2,dVar6,iVar7,a4,a5);
    iVar2 = 0x80;
    x012_e19(2,0x80,dVar6,iVar7);
    x012_cost_fill(0x10,iVar2,dVar6,iVar7,a4,a5);
    x012_list_adjacent(0x3d,iVar2,dVar6,iVar7);
    x012_e36(0x3d,3);
    iVar2 = 3;
    x012_e36(3,3);
    x012_unit_set_ai_mode(0x3d,iVar2);
    x012_cost_fill(0x14,iVar2,dVar6,iVar7,a4,a5);
    iVar2 = 1;
    x012_unit_has_held_triggers(0x3d, 0x1);
    x012_cost_fill(0x10,iVar2,dVar6,iVar7,a4,a5);
    iVar2 = 0x80;
    x012_e19(0x3d,0x80,dVar6,iVar7);
    x012_cost_fill(0x10,iVar2,dVar6,iVar7,a4,a5);
    x012_e36(2,3);
    iVar2 = 3;
    x012_e36(3,3);
    x012_unit_set_ai_mode(3,iVar2);
    x012_cost_fill(0x28,iVar2,dVar6,iVar7,a4,a5);
    s1st_sound_cmd(0xf0);
    iVar2 = 0x80;
    x012_e19(0x3f,0x80,dVar6,iVar7);
    x012_cost_fill(8,iVar2,dVar6,iVar7,a4,a5);
    x012_unit_has_held_triggers(0x3d, 0x1);
    x012_unit_has_held_triggers(0, 0x1);
    x012_unit_has_held_triggers(1, 0x1);
    x012_unit_has_held_triggers(3, 0x1);
    iVar2 = 1;
    x012_unit_has_held_triggers(2, 0x1);
    x012_cost_fill(0x1c,iVar2,dVar6,iVar7,a4,a5);
    s1st_sound_cmd(0x16);
    iVar2 = -0x4000;
    x012_unit_slot_param(0x3d, -0x4000);
    x012_cost_fill(4,iVar2,dVar6,iVar7,a4,a5);
    dVar3 = 0xa0000;
    dVar4 = 0x10000;
    x012_ai_follow_order(0xa0000,0x10000,dVar6,iVar7,a4);
    iVar2 = x012_occ_build(dVar3,dVar4);
    *(undefined1 *)(iVar2 + 0x5d) = 0;
    x012_ai_return_home_ex(0x3900000,0xff380000,0x2d00000,1,a4,a5);
    dVar3 = 0xffb80000;
    iVar7 = 0;
    iVar5 = 0x2a;
    x012_occ_get(0x80000,0xffb80000, 0x2A, 0x0);
    x012_occ_clear();
    x012_cost_fill(0x1c,dVar3,iVar5,iVar7,a4,a5);
    iVar2 = x012_unit_path_to(0x3e,dVar3,iVar5,iVar7,a4,a5);
    *(undefined1 *)(iVar2 + 0x5c) = 1;
    iVar2 = x012_unit_path_to(0x3f,dVar3,iVar5,iVar7,a4,a5);
    *(undefined1 *)(iVar2 + 0x5c) = 1;
    iVar2 = x012_unit_path_to(0x40,dVar3,iVar5,iVar7,a4,a5);
    *(undefined1 *)(iVar2 + 0x5c) = 1;
    x012_e36(0x3e,2);
    x012_e36(0x3f,2);
    x012_e36(0x40,2);
    x012_AI(0x3e,0x3900000,0x2900000,iVar7,a4);
    x012_AI(0x3f,0x3680000,0x2b00000,iVar7,a4);
    x012_AI(0x40,0x3700000,0x2700000,iVar7,a4);
    x012_ai_return_home_ex(0x3700000,0xff380000,0x2b00000,1,a4,a5);
    iVar7 = 0;
    iVar5 = 0x2a;
    x012_occ_get(0xfff40000,0x80000, 0x2A, 0x0);
    x012_unit_slot_flags(0x40);
    x012_unit_slot_param(0x3e, 0x4000);
    x012_unit_slot_param(0x3f, 0x4000);
    x012_unit_slot_param(0x40, 0x4000);
    x012_e36(0x3e,1);
    x012_e36(0x3f,1);
    iVar2 = 1;
    x012_e36(0x40,1);
    x012_cost_fill(0x18,iVar2,iVar5,iVar7,a4,a5);
    iVar2 = 0x80;
    x012_e19(0x3d,0x80,iVar5,iVar7);
    x012_cost_fill(0xc,iVar2,iVar5,iVar7,a4,a5);
    iVar2 = 1;
    x012_unit_has_held_triggers(0x40, 0x1);
    x012_cost_fill(0x18,iVar2,iVar5,iVar7,a4,a5);
    iVar2 = 0;
    x012_unit_slot_param(0x40, 0x0);
    x012_cost_fill(0x10,iVar2,iVar5,iVar7,a4,a5);
    iVar2 = 0x4000;
    x012_unit_slot_param(0x40, 0x4000);
    x012_cost_fill(0x10,iVar2,iVar5,iVar7,a4,a5);
    iVar2 = 0x80;
    x012_e19(0x40,0x80,iVar5,iVar7);
    x012_cost_fill(0x18,iVar2,iVar5,iVar7,a4,a5);
    x012_e36(0x40,2);
    dVar3 = 0x2700000;
    x012_AI(0x40,0x3a00000,0x2700000,iVar7,a4);
    x012_unit_slot_flags(0x40);
    iVar2 = 1;
    x012_e36(0x40,1);
    x012_cost_fill(0x10,iVar2,dVar3,iVar7,a4,a5);
    iVar2 = 0x80;
    x012_e19(0x40,0x80,dVar3,iVar7);
    x012_cost_fill(0x10,iVar2,dVar3,iVar7,a4,a5);
    iVar2 = 0x3e;
    x012_monster(0x40,0x3e,dVar3,iVar7,a4,a5,a6,in_pr);
    x012_cost_fill(0x18,iVar2,dVar3,iVar7,a4,a5);
    iVar2 = 0x4000;
    x012_unit_slot_param(0x40, 0x4000);
    x012_cost_fill(0x10,iVar2,dVar3,iVar7,a4,a5);
    iVar2 = 0x4000;
    x012_unit_slot_param(0x3e, 0x4000);
    x012_cost_fill(4,iVar2,dVar3,iVar7,a4,a5);
    iVar2 = 4;
    x012_e36(0x40,4);
    x012_unit_set_ai_mode(0x40,iVar2);
    x012_cost_fill(0x10,iVar2,dVar3,iVar7,a4,a5);
    x012_e36(0x40,1);
    iVar2 = 0x80;
    x012_e19(0x40,0x80,dVar3,iVar7);
    x012_cost_fill(0x10,iVar2,dVar3,iVar7,a4,a5);
    x012_unit_has_held_triggers(0x40, 0x1);
    iVar2 = 1;
    bank_s1_x022_obj_lit(0x40);
    x012_cost_fill(0x10,iVar2,dVar3,iVar7,a4,a5);
    iVar2 = 0;
    bank_s1_x022_obj_lit(0x40);
    x012_cost_fill(8,iVar2,dVar3,iVar7,a4,a5);
    x012_tile_is_free(1,iVar2);
    x012_cost_fill(2,iVar2,dVar3,iVar7,a4,a5);
    x012_tile_is_free(1,iVar2);
    dVar6 = 0x2100000;
    x012_ai_strategy_item(0x41,0x3d00000,0x2100000,iVar7,a4);
    dVar4 = 0x6062e68;
    dVar3 = dVar4;
    x012_path_dirs(0x41,0x6062e68,dVar6,iVar7,a4,a5);
    x012_cost_fill(0xc,dVar3,dVar6,iVar7,a4,a5);
    dVar6 = 0x2b00000;
    x012_ai_strategy_item(0x42,0x3100000,0x2b00000,iVar7,a4);
    dVar3 = dVar4;
    x012_path_dirs(0x42,0x6062e68,dVar6,iVar7,a4,a5);
    s1st_sound_cmd(0x22d);
    x012_cost_fill(0xc,dVar3,dVar6,iVar7,a4,a5);
    dVar6 = 0x2700000;
    x012_ai_strategy_item(0x43,0x3d00000,0x2700000,iVar7,a4);
    dVar3 = dVar4;
    x012_path_dirs(0x43,0x6062e68,dVar6,iVar7,a4,a5);
    s1st_sound_cmd(0x22d);
    x012_cost_fill(0xc,dVar3,dVar6,iVar7,a4,a5);
    dVar6 = 0x2300000;
    x012_ai_strategy_item(0x44,0x3300000,0x2300000,iVar7,a4);
    dVar3 = dVar4;
    x012_path_dirs(0x44,0x6062e68,dVar6,iVar7,a4,a5);
    s1st_sound_cmd(0x22d);
    x012_cost_fill(0xc,dVar3,dVar6,iVar7,a4,a5);
    dVar6 = 0x2500000;
    x012_ai_strategy_item(0x45,0x3f00000,0x2500000,iVar7,a4);
    dVar3 = dVar4;
    x012_path_dirs(0x45,0x6062e68,dVar6,iVar7,a4,a5);
    s1st_sound_cmd(0x22d);
    x012_cost_fill(0xc,dVar3,dVar6,iVar7,a4,a5);
    dVar3 = 0x2300000;
    x012_ai_strategy_item(0x46,0x3100000,0x2300000,iVar7,a4);
    x012_path_dirs(0x46,0x6062e68,dVar3,iVar7,a4,a5);
    s1st_sound_cmd(0x22d);
    x012_cost_fill(0xc,dVar4,dVar3,iVar7,a4,a5);
    x012_cost_fill(0x20,dVar4,dVar3,iVar7,a4,a5);
    iVar2 = 0x80;
    x012_e19(0x3d,0x80,dVar3,iVar7);
    x012_cost_fill(8,iVar2,dVar3,iVar7,a4,a5);
    s1st_sound_cmd(0xf0);
    bank_s1_file_load(0x153,0);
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
    x002_flag_set(0x409);
    x002_play_scene_music();
  }
  return 0;
}

ORIG(0x0605EDC4) undefined4 f_0605EDC4(void)
{
  short sVar1;
  short sVar2;
  int iVar3;
  uint a4;
  dword a1;
  int iVar4;
  dword dVar5;
  int iVar6;
  uint uVar7;
  int a1_00;
  int iVar8;
  int in_pr;
  
  a4 = (uint)*(byte *)((*(volatile u32 *)0x0602A054) + 0x11f);
  iVar3 = x002_flag_test(0x114);
  if ((iVar3 == 1) && ((int)a4 < 5)) {
    x002_cutscene_begin();
    iVar6 = 1;
    iVar8 = a4 * 4;
    sVar1 = *(short *)(((u8 *)0x0606143A) + iVar8);
    iVar3 = -1;
    sVar2 = *(short *)(iVar8 + 0x6061438);
    iVar4 = (*(short *)(((u8 *)0x06061436) + iVar8) * 0x20 + 0x10) * 0x10000;
    x012_ai_return_home_ex
              ((*(short *)(((u8 *)0x06061434) + iVar8) * 0x20 + 0x10) * 0x10000,-1,iVar4,1,a4,in_pr);
    x012_occ_clear();
    x012_cost_fill(0x10,iVar3,iVar4,iVar6,a4,in_pr);
    x012_ai_strategy_magic(0x8e,1,iVar4,iVar6,a4,in_pr);
    x012_e36(0x8e,2);
    dVar5 = (sVar1 * 0x20 + 0x10) * 0x10000;
    x012_AI(0x8e,(sVar2 * 0x20 + 0x10) * 0x10000,dVar5,iVar6,a4);
    x012_unit_slot_flags(0x8e);
    iVar3 = 1;
    x012_e36(0x8e,1);
    FUN_06070480(0x8e);
    x012_cost_fill(0x10,iVar3,dVar5,iVar6,a4,in_pr);
    uVar7 = (uint)(a4 == 4);
    if (a4 == 4) {
      dVar5 = 0x3300000;
      x012_ai_return_home_ex(0x2300000,-1,0x3300000,1,4,in_pr);
      iVar3 = 0x24;
      x012_cell_taken(0xffc40000,0x24,dVar5,uVar7);
      x012_cost_fill(0x30,iVar3,dVar5,uVar7,a4,in_pr);
      x012_unit_slot_param(0x8e,0x6000);
      (*(volatile u32 *)0x06023B04) = 0x99d;
      iVar4 = 0x80;
      x012_e19(0x8e,0x80,dVar5,uVar7);
      iVar3 = 4;
      x012_e36(0x8e,4);
      x012_unit_set_ai_mode(0x8e,iVar3);
      x012_cost_fill(0x18,iVar3,dVar5,uVar7,a4,in_pr);
      x012_list_spell_targets(0x8e,0x80,dVar5,uVar7,a4);
      x012_weapon_reach_ring(0x8e,iVar4);
      x012_unit_path_to_partial(0x8e,0x20000,0x10000,uVar7,a4,in_pr);
      x012_e36(0x8e,2);
      dVar5 = 0x3400000;
      a1 = 0x2200000;
      x012_AI(0x8e,0x2200000,0x3400000,uVar7,a4);
      x012_unit_slot_flags(0x8e);
      iVar3 = x012_unit_path_to(0x8e,a1,dVar5,uVar7,a4,in_pr);
      *(undefined1 *)(iVar3 + 0x5c) = 0;
      x012_cost_fill(0x20,a1,dVar5,uVar7,a4,in_pr);
      x007_unit_obj_replace(0x8e,a1);
      iVar3 = x002_get_unit_record(0x8e);
      *(undefined1 *)(iVar3 + 0x99) = 0;
      iVar3 = x002_get_unit_record(0x8e);
      *(undefined1 *)(iVar3 + 0x98) = 0;
    }
    sVar1 = *(short *)(iVar8 + 0x606144c);
    sVar2 = *(short *)(((u8 *)0x0606144E) + iVar8);
    x012_ai_strategy_magic(0x8f,1,dVar5,uVar7,a4,in_pr);
    x012_occ_clear();
    x012_e36(0x8f,2);
    iVar6 = (sVar2 * 0x20 + 0x10) * 0x10000;
    a1_00 = (sVar1 * 0x20 + 0x10) * 0x10000;
    iVar3 = iVar6;
    x012_AI(0x8f,a1_00,iVar6,uVar7,a4);
    x012_unit_slot_flags(0x8f);
    iVar4 = 1;
    x012_e36(0x8f,1);
    FUN_06070480(0x8f);
    x012_cost_fill(0x10,iVar4,iVar3,uVar7,a4,in_pr);
    uVar7 = (uint)(a4 == 4);
    if (a4 == 4) {
      x012_ai_return_home_ex(a1_00,-1,iVar6,1,4,in_pr);
      iVar3 = 0x6000;
      x012_unit_slot_param(0x8f,0x6000);
      x012_cost_fill(0x20,iVar3,iVar6,uVar7,a4,in_pr);
      x012_e36(0x8f,2);
      iVar3 = (sVar2 * 0x20 + 0x20) * 0x10000;
      iVar6 = (int)sVar1 * 0x200000;
      x012_AI(0x8f,iVar6,iVar3,uVar7,a4);
      x012_unit_slot_flags(0x8f);
      iVar4 = x012_unit_path_to(0x8f,iVar6,iVar3,uVar7,a4,in_pr);
      *(undefined1 *)(iVar4 + 0x5c) = 0;
      x012_cost_fill(0x20,iVar6,iVar3,uVar7,a4,in_pr);
      x007_unit_obj_replace(0x8f,iVar6);
      iVar4 = x002_get_unit_record(0x8f);
      *(undefined1 *)(iVar4 + 0x99) = 0;
      iVar4 = x002_get_unit_record(0x8f);
      *(undefined1 *)(iVar4 + 0x98) = 0;
    }
    sVar1 = *(short *)(iVar8 + 0x6061460);
    sVar2 = *(short *)(((u8 *)0x06061462) + iVar8);
    x012_ai_strategy_magic(0x90,1,iVar3,uVar7,a4,in_pr);
    x012_occ_clear();
    x012_e36(0x90,2);
    iVar6 = (sVar2 * 0x20 + 0x10) * 0x10000;
    iVar8 = (sVar1 * 0x20 + 0x10) * 0x10000;
    iVar3 = iVar6;
    x012_AI(0x90,iVar8,iVar6,uVar7,a4);
    x012_unit_slot_flags(0x90);
    iVar4 = 1;
    x012_e36(0x90,1);
    FUN_06070480(0x90);
    x012_cost_fill(0x10,iVar4,iVar3,uVar7,a4,in_pr);
    uVar7 = (uint)(a4 == 4);
    if (a4 == 4) {
      x012_ai_return_home_ex(iVar8,-1,iVar6,1,4,in_pr);
      iVar3 = 0x6000;
      x012_unit_slot_param(0x90,0x6000);
      x012_cost_fill(0x20,iVar3,iVar6,uVar7,a4,in_pr);
      x012_e36(0x90,2);
      iVar6 = (sVar2 * 0x20 + 0x20) * 0x10000;
      iVar4 = (int)sVar1 * 0x200000;
      x012_AI(0x90,iVar4,iVar6,uVar7,a4);
      x012_unit_slot_flags(0x90);
      iVar3 = x012_unit_path_to(0x90,iVar4,iVar6,uVar7,a4,in_pr);
      *(undefined1 *)(iVar3 + 0x5c) = 0;
      x012_cost_fill(0x20,iVar4,iVar6,uVar7,a4,in_pr);
      x007_unit_obj_replace(0x90,iVar4);
      iVar3 = x002_get_unit_record(0x90);
      *(undefined1 *)(iVar3 + 0x99) = 0;
      iVar3 = x002_get_unit_record(0x90);
      *(undefined1 *)(iVar3 + 0x98) = 0;
    }
    x002_cutscene_end();
  }
  return 0;
}

ORIG(0x0605F278) undefined4 f_0605F278(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x200);
  if (iVar1 == 0) {
    iVar1 = x002_get_unit_record(0x87);
    if (0 < *(short *)(iVar1 + 0x82)) {
      iVar1 = x002_flag_test(0x280);
      if (iVar1 == 0) {
        (*(volatile u32 *)0x06023B04) = 0x9bf;
      }
      else {
        (*(volatile u32 *)0x06023B04) = 0x9c0;
      }
      goto LAB_0605f2be;
    }
  }
  (*(volatile u32 *)0x06023B04) = 0x9c1;
LAB_0605f2be:
  x012_e19(0x3c,0x80,param_3,param_4);
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605F30C) undefined4 f_0605F30C(int param_1,undefined4 param_2,undefined4 param_3,int param_4)
{
  short sVar1;
  undefined4 uVar2;
  dword dVar3;
  dword a1;
  int a1_00;
  int iVar4;
  int a2;
  int a3;
  short *psVar5;
  int iVar6;
  dword dVar7;
  int iVar8;
  int unaff_r14;
  int in_pr;
  
  if (param_1 == 1) {
    iVar6 = 0;
    x002_cutscene_begin();
    s1st_sound_cmd(0x109);
    s1st_jingle_wait();
    do {
      dVar7 = 0x10000000;
      x012_ai_strategy_item
                ((int)*(short *)(iVar6 * 2 + 0x6061474),0x10000000,0x10000000,param_4,in_pr);
      iVar6 = iVar6 + 1;
    } while (iVar6 < 7);
    (*(volatile u32 *)0x06023B04) = 0x995;
    x012_e19(0x3c,0x80,dVar7,param_4);
    a1 = 0x10000;
    dVar3 = 0xa0000;
    x012_ai_follow_order(0xa0000,0x10000,dVar7,param_4);
    iVar6 = x012_occ_build(dVar3,a1);
    *(undefined1 *)(iVar6 + 0x5d) = 0;
    dVar7 = 0x2300000;
    x012_ai_return_home_ex(0x4d00000,0xff380000,0x2300000,1);
    iVar6 = (0x6000 - *(short *)((*(volatile u32 *)0x0603CA80) + 2)) * 0x168;
    if (iVar6 < 0) {
      iVar6 = iVar6 + 0xffff;
    }
    iVar6 = (int)(short)((uint)iVar6 >> 0x10) << 0x10;
    a3 = 0;
    iVar4 = 0x30;
    x012_occ_get(0,iVar6, 0x30, 0x0);
    iVar8 = 0;
    x012_occ_clear();
    x012_cost_fill(0x18,iVar6,iVar4,a3);
    dVar3 = 0x4f00000;
    x012_ai_strategy_item((int)(*(volatile s16 *)0x06061474),0x4f00000,0x1f00000,a3);
    x012_e36((int)(*(volatile s16 *)0x06061474),2);
    x012_AI((int)(*(volatile s16 *)0x06061474),0x4f00000,0x2300000,a3);
    x012_unit_slot_flags((int)(*(volatile s16 *)0x06061474));
    x012_cost_fill(0x10,dVar3,dVar7,a3);
    iVar6 = 0;
    do {
      iVar4 = 0;
      dVar7 = 0x4d00000;
      do {
        psVar5 = (short *)((iVar8 + iVar4) * 2 + 0x6061476);
        x012_ai_strategy_item((int)*psVar5,0x4f00000,0x1f00000,a3);
        x012_e36((int)*psVar5,2);
        a2 = ((0x10 - iVar6) * 0x20 + 0x20) * 0x10000;
        dVar3 = dVar7;
        x012_AI((int)*psVar5,dVar7,a2,a3);
        x012_cost_fill(0x10,dVar3,a2,a3);
        dVar7 = dVar7 + 0x200000;
        iVar4 = iVar4 + 1;
      } while (2 >= iVar4);
      iVar6 = iVar6 + 1;
      iVar8 = iVar8 + 3;
    } while (iVar6 <= (int)(uint)(2 < iVar4));
    iVar6 = 0;
    x012_unit_slot_flags((int)(*(volatile s16 *)0x06061480));
    iVar4 = 0;
    do {
      iVar8 = 0;
      do {
        a1_00 = 0;
        x012_unit_slot_param((int)*(short *)((iVar4 + iVar8) * 2 + 0x6061476),0x0);
        iVar8 = iVar8 + 1;
      } while (2 >= iVar8);
      iVar6 = iVar6 + 1;
      iVar4 = iVar4 + 3;
    } while (iVar6 <= (int)(uint)(2 < iVar8));
    x012_cost_fill(0x20,a1_00,a2,a3);
    iVar6 = 0;
    psVar5 = &(*(volatile s16 *)0x06061474);
    do {
      sVar1 = *psVar5;
      psVar5 = psVar5 + 1;
      x012_e36((int)sVar1,1);
      iVar6 = iVar6 + 1;
    } while (iVar6 < 7);
    iVar6 = x002_flag_test(0x412);
    if (iVar6 == 1) {
      iVar6 = -0x8000;
      x012_unit_slot_param((int)(*(volatile s16 *)0x06061474),-0x8000);
      x012_cost_fill(0x10,iVar6,a2,a3);
      (*(volatile u32 *)0x06023B04) = 0x996;
      iVar6 = 0x80;
      x012_e19(0x87,0x80,a2,a3);
      x012_cost_fill(0x10,iVar6,a2,a3);
      x012_e19(0x3c,0x80,a2,a3);
    }
    else {
      iVar6 = -0x8000;
      x012_unit_slot_param((int)(*(volatile s16 *)0x06061474),-0x8000);
      x012_cost_fill(0x10,iVar6,a2,a3);
      (*(volatile u32 *)0x06023B04) = 0x998;
      iVar4 = 0x80;
      x012_e19(0x87,0x80,a2,a3);
      iVar6 = 0;
      x012_unit_slot_param((int)(*(volatile s16 *)0x06061474),0x0);
      x012_cost_fill(0x20,iVar6,a2,a3);
      x012_list_spell_targets(0x87,0x80,a2,a3);
      iVar6 = 1;
      x012_unit_has_held_triggers((int)(*(volatile s16 *)0x06061474), 0x1);
      x012_cost_fill(0x10,iVar6,a2,a3);
      x012_list_spell_targets(0x87,0x80,a2,a3);
      x012_cost_fill(0x10,iVar4,a2,a3);
      x012_e19(0x3c,0x80,a2,a3);
    }
    x002_flag_set(0x280);
    x002_cutscene_end();
    uVar2 = 1;
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}

ORIG(0x0605F608) undefined4 f_0605F608(word param_1,undefined4 param_2,undefined4 param_3,undefined2 *param_4, undefined2 *param_5)
{
  if ((param_1 == 0x80) && (*(byte *)((*(volatile u32 *)0x0602A054) + 0x11f) < 5)) {
    *param_4 = 99;
    param_4[3] = 0;
    param_4[4] = 0xffff;
    *param_5 = 0xffff;
    param_5[1] = 0xffff;
    return 1;
  }
  return 0;
}

ORIG(0x0605F71C) undefined4 f_0605F71C(short param_1,short param_2,short param_3)
{
  undefined4 uVar1;
  short sVar2;
  
  if (param_1 < (short)0x8e) {
    uVar1 = 1;
    if ((short)0x86 < param_1) {
      sVar2 = f_06060E64(6,(int)param_2,(int)param_3);
      if ((sVar2 != 1) && (sVar2 = f_06060E64(7,(int)param_2,(int)param_3), sVar2 != 1)) {
        return 1;
      }
      uVar1 = 0;
    }
  }
  else {
    uVar1 = 1;
  }
  return uVar1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
undefined4 f_0605F1D8(void);
undefined4 f_0605F654(int param_1);

ORIG(0x0605F1D8) undefined4 f_0605F1D8(void)
{
  /* funcdiff: --stub 06070144=0 --nargs 06070144=1 */  /* find_boss reads r4 only; in the test state the original never returns from this call (the slot likely holds the field module), so it is answered with 0 */
  int iVar1;
  uint a0;
  u8 *g;
  u32 side;

  g = (u8 *)(*(volatile u32 *)0x0602A054);
  side = g[0x101];
  if (side == 4) {
    side = g[0x102];
  }
  iVar1 = x012_find_boss(side);
  iVar1 = x002_get_unit_record(iVar1);
#if BANK_SYNC
  /* (BANK_SYNC, the Synchronology's battle B3 split, 30 Nov 2026: the user's DECISIONS round 59, docs/SYNC_BATTLES.md "S1's
   * battle B3 in two") exactly one of the battle's two bosses is down (the one x012_find_boss names, unit 0x87): a fade out,
   * the record armed and the battle ended (61, kept by X007 / X039); the move only names the switch (S1 comes back here,
   * BANK_TR_HOLD). With both down the original's rule below ends the battle as it always did (then the generals' second
   * half plays after the battle, the cut's fallback) */
  if (bank_cut_next(SYNC_CUT_S1_B3) &&
      ((*(short *)(iVar1 + 0x82) < 1) != (*(short *)(x002_get_unit_record(0x87) + 0x82) < 1))) {
    s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    split_arm();
    bank_cut_move(255, 1);
    return 0x3d;
  }
#endif
  if ((*(short *)(iVar1 + 0x82) < 1) &&
     (iVar1 = x002_get_unit_record(0x87), *(short *)(iVar1 + 0x82) < 1)) {
    a0 = 0x80;
    do {
      iVar1 = x002_get_unit_record(a0);
      if (0 < *(short *)(iVar1 + 0x82)) {
        *(short *)(iVar1 + 0x82) = 0;
      }
      a0 = a0 + 1 & 0xffff;
    } while (a0 < 0xbc);
  }
  return 0;
}

ORIG(0x0605F654) undefined4 f_0605F654(int param_1)
{
  int iVar1;
  int a0;

  a0 = (s16)param_1;
  if (a0 > 0x8d) {
    return 0;
  }
  if (a0 < 0x87) {
    return 0;
  }
  iVar1 = x002_get_unit_record(a0);
  if ((ushort)(*(byte *)(iVar1 + 0x98) - 1) < 4) {
    return 0;
  }
  /* the original dispatches through a jump table twice (flag set, or the byte at 11f above 4); both give the same value */
  if (x002_flag_test(0x204) == 0) {
    if (*(byte *)((*(volatile u32 *)0x0602A054) + 0x11f) <= 4) {
      return 0;
    }
  }
  if (a0 <= 0x89) {
    return 0x14;
  }
  if (a0 <= 0x8b) {
    return 0xf;
  }
  return 7;
}

