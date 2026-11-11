/* X1BTL109.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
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
#define x007_unit_obj_replace ((s32 (*)())0x06054638)
#define f_06061050 ((s32 (*)())FN(0x06061050))
#define f_060610E8 ((s32 (*)())FN(0x060610E8))
#define f_06061160 ((s32 (*)())FN(0x06061160))
#define f_06061218 ((s32 (*)())FN(0x06061218))
#define f_060616C4 ((s32 (*)())FN(0x060616C4))
undefined4 f_0605E4D0(int param_1);
undefined4 f_0605E4F8(void);
undefined4 f_0605EE08(void);
void f_0605EE54(void);
undefined4 f_0605EEA4(void);
undefined4 f_0605F448(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
undefined4 f_0605F484(void);
void f_0605F564(undefined4 param_1,undefined4 param_2,int param_3,int param_4);

ORIG(0x0605E4D0) undefined4 f_0605E4D0(int param_1)
{
  int iVar1;
  
  iVar1 = *(int *)(param_1 + 0x10) + 0xa000;
  *(int *)(param_1 + 0x10) = iVar1;
  if (iVar1 < (int)0xffdf0001) {
    return 1;
  }
  *(dword *)(param_1 + 0x10) = 0xffe00000;
  return 0;
}

ORIG(0x0605E4F8) undefined4 f_0605E4F8(void)
{
  int iVar1;
  uint uVar2;
  dword dVar3;
  dword dVar4;
  int iVar5;
  int a3;
  dword dVar6;
  int a4;
  int a5;
  
  a4 = 0;
  a5 = 0;
  iVar1 = x002_flag_test(0x458);
  if (iVar1 != 1) {
    x007_map_reset();
    dVar3 = 0x2d0000;
    x012_range_from_cost(0x6061d60,0x2d0000);
    x022_cutscene_start(0x06061B38);
    uVar2 = x002_force_nibble_get(0x18);
    if ((uVar2 & 7) == 0) {
      dVar3 = 0x7d00000;
      x012_ai_strategy_item(6,0x7d00000,0x9900000);
      a4 = 1;
    }
    iVar1 = 0x10;
    uVar2 = x002_force_nibble_get(0x10);
    if ((uVar2 & 7) == 0) {
      dVar3 = 0x7d00000;
      iVar1 = 4;
      x012_ai_strategy_item(4,0x7d00000,0x9900000);
      a5 = 1;
    }
    (*(volatile u32 *)0x06023B04) = 0x985;
    iVar1 = x012_occ_build(iVar1,dVar3);
    *(undefined1 *)(iVar1 + 0x5d) = 0;
    iVar5 = 0;
    dVar3 = 0x3000000;
    x012_ai_return_home_ex(0x2300000,0,0x3000000,0,a4,a5);
    iVar1 = -0x8000;
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x9000;
    x012_unit_slot_param(2,-0x8000);
    x012_cost_fill(10,iVar1,dVar3,iVar5,a4,a5);
    x012_occ_clear();
    iVar1 = -0x8000;
    x012_unit_slot_param(2,-0x8000);
    x012_cost_fill(10,iVar1,dVar3,iVar5,a4,a5);
    f_06061218(0xf5,0x10000000,0x10000000);
    f_06061218(0xf7,0x10000000,0x10000000);
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    dVar6 = 0x3a00000;
    x012_ai_strategy_item(0x3e,0x3a00000,0x2e00000,iVar5,a4);
    x012_ai_strategy_item(0x40,0x3a00000,0x3000000,iVar5,a4);
    x012_ai_strategy_item(0x3f,0x3a00000,0x2e00000,iVar5,a4);
    dVar4 = 0x3000000;
    x012_ai_strategy_item(0x41,0x3a00000,0x3000000,iVar5,a4);
    x012_path_dirs(0x3e,0x6061720,dVar4,iVar5,a4,a5);
    x012_path_dirs(0x40,0x6061720,dVar4,iVar5,a4,a5);
    dVar3 = 0x6061830;
    x012_path_dirs(0x3f,0x6061830,dVar4,iVar5,a4,a5);
    x012_path_dirs(0x41,0x6061830,dVar4,iVar5,a4,a5);
    x012_ai_return_home(0x3e,dVar3,dVar4,iVar5,a4);
    x012_ai_return_home(0x40,dVar3,dVar4,iVar5,a4);
    x012_ai_return_home(0x3f,dVar3,dVar4,iVar5,a4);
    x012_ai_return_home(0x41,dVar3,dVar4,iVar5,a4);
    x012_unit_path_to_partial(0x3e,0x30000,0x10000,iVar5,a4,a5);
    x012_unit_path_to_partial(0x40,0x30000,0x10000,iVar5,a4,a5);
    x012_unit_path_to_partial(0x3f,0x30000,0x10000,iVar5,a4,a5);
    x012_unit_path_to_partial(0x41,0x30000,0x10000,iVar5,a4,a5);
    x012_AI(0x3e,0x600000,0x2e00000,iVar5,a4);
    x012_AI(0x40,0x600000,0x3000000,iVar5,a4);
    x012_AI(0x3f,0x600000,0x2e00000,iVar5,a4);
    dVar3 = 0x3000000;
    x012_AI(0x41,0x600000,0x3000000,iVar5,a4);
    iVar1 = 3;
    x012_unit_has_held_triggers(2, 0x3);
    x012_cost_fill(10,iVar1,dVar3,iVar5,a4,a5);
    x012_e19(2,0x80,dVar3,iVar5);
    iVar5 = 1;
    x012_ai_return_home_ex(0x2700000,0,0x3a00000,1,a4,a5);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xf000;
    x012_occ_clear();
    iVar1 = 2;
    x012_unit_has_held_triggers(3, 0x2);
    x012_cost_fill(10,iVar1,dVar6,iVar5,a4,a5);
    iVar1 = 2;
    x012_unit_set_trigger_mask(3,2);
    x012_cost_fill(10,iVar1,dVar6,iVar5,a4,a5);
    iVar1 = 1;
    x012_unit_has_held_triggers(3, 0x1);
    x012_cost_fill(10,iVar1,dVar6,iVar5,a4,a5);
    iVar1 = 0x80;
    x012_e19(3,0x80,dVar6,iVar5);
    x012_cost_fill(0x20,iVar1,dVar6,iVar5,a4,a5);
    x012_unit_has_held_triggers(0, 0x1);
    iVar1 = 1;
    x012_unit_has_held_triggers(0x3d, 0x1);
    x012_cost_fill(10,iVar1,dVar6,iVar5,a4,a5);
    iVar1 = 1;
    x012_unit_has_held_triggers(7, 0x1);
    x012_cost_fill(10,iVar1,dVar6,iVar5,a4,a5);
    iVar1 = -0x8000;
    x012_unit_slot_param(7,-0x8000);
    x012_cost_fill(10,iVar1,dVar6,iVar5,a4,a5);
    iVar1 = 1;
    x012_unit_has_held_triggers(7, 0x1);
    x012_cost_fill(10,iVar1,dVar6,iVar5,a4,a5);
    iVar1 = 0x80;
    x012_e19(7,0x80,dVar6,iVar5);
    x012_cost_fill(0x20,iVar1,dVar6,iVar5,a4,a5);
    x012_unit_has_held_triggers(1, 0x1);
    iVar1 = 1;
    x012_unit_has_held_triggers(8, 0x1);
    x012_cost_fill(10,iVar1,dVar6,iVar5,a4,a5);
    x012_unit_slot_param(1,-0x8000);
    iVar1 = -0x8000;
    x012_unit_slot_param(8,-0x8000);
    x012_cost_fill(10,iVar1,dVar6,iVar5,a4,a5);
    x012_e36(1,3);
    iVar1 = 1;
    x012_unit_has_held_triggers(8, 0x1);
    x012_cost_fill(10,iVar1,dVar6,iVar5,a4,a5);
    iVar1 = 0x80;
    x012_e19(1,0x80,dVar6,iVar5);
    x012_cost_fill(0x20,iVar1,dVar6,iVar5,a4,a5);
    iVar1 = 1;
    x012_unit_has_held_triggers(8, 0x1);
    x012_cost_fill(10,iVar1,dVar6,iVar5,a4,a5);
    iVar1 = 0x80;
    x012_e19(8,0x80,dVar6,iVar5);
    x012_cost_fill(0x20,iVar1,dVar6,iVar5,a4,a5);
    iVar1 = 0x80;
    x012_e19(-1,0x80,dVar6,iVar5);
    x012_cost_fill(0x20,iVar1,dVar6,iVar5,a4,a5);
    dVar6 = 0x3900000;
    x012_ai_strategy_item(0x3e,0x1700000,0x3900000,iVar5,a4);
    x012_ai_strategy_item(0x40,0x1700000,0x3900000,iVar5,a4);
    x012_ai_strategy_item(0x3f,0x1700000,0x3900000,iVar5,a4);
    dVar3 = dVar6;
    x012_ai_strategy_item(0x41,0x1700000,0x3900000,iVar5,a4);
    x012_path_dirs(0x3e,0x606176c,dVar3,iVar5,a4,a5);
    x012_path_dirs(0x40,0x606176c,dVar3,iVar5,a4,a5);
    dVar4 = 0x606187c;
    x012_path_dirs(0x3f,0x606187c,dVar3,iVar5,a4,a5);
    x012_path_dirs(0x41,0x606187c,dVar3,iVar5,a4,a5);
    x012_ai_return_home(0x3e,dVar4,dVar3,iVar5,a4);
    x012_ai_return_home(0x40,dVar4,dVar3,iVar5,a4);
    x012_ai_return_home(0x3f,dVar4,dVar3,iVar5,a4);
    x012_ai_return_home(0x41,dVar4,dVar3,iVar5,a4);
    x012_unit_slot_param(0,-0x4000);
    x012_unit_slot_param(0x3d,-0x4000);
    x012_unit_slot_param(2,-0x4000);
    x012_unit_slot_param(3,-0x4000);
    if (a5 == 0) {
      x012_unit_slot_param(4,-0x4000);
    }
    x012_unit_slot_param(5,-0x4000);
    x012_unit_slot_param(7,-0x4000);
    if (a4 == 0) {
      x012_unit_slot_param(6,-0x4000);
    }
    x012_unit_slot_param(1,-0x4000);
    iVar1 = -0x4000;
    x012_unit_slot_param(8,-0x4000);
    x012_cost_fill(10,iVar1,dVar3,iVar5,a4,a5);
    a3 = 1;
    dVar4 = 0x3500000;
    iVar1 = 0;
    x012_ai_return_home_ex(0x1f00000,0,0x3500000,1,a4,a5);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xb000;
    x012_occ_clear();
    x012_cost_fill(10,iVar1,dVar4,a3,a4,a5);
    x012_cost_fill(10,iVar1,dVar4,a3,a4,a5);
    dVar3 = 0x60618b8;
    f_060610E8(0x69, 0x60618b8);
    f_06061160(0x69);
    x012_cost_fill(0x14,dVar3,dVar4,a3,a4,a5);
    f_06061218(0x69,0x10000000,0x10000000);
    x012_e36(0x41,2);
    x012_e36(0x3e,2);
    x012_e36(0x40,2);
    x012_e36(0x3f,2);
    x012_e36(0x41,2);
    x012_AI(0x41,0x1b00000,0x3900000,a3,a4);
    x012_e36(0x3e,2);
    dVar4 = 0x1900000;
    x012_AI(0x3e,0x1900000,0x3700000,a3,a4);
    x012_e36(0x40,2);
    x012_AI(0x40,0x1900000,0x3b00000,a3,a4);
    x012_e36(0x3f,2);
    dVar3 = dVar6;
    x012_AI(0x3f,0x1900000,0x3900000,a3,a4);
    x012_cost_fill(0x20,dVar4,dVar3,a3,a4,a5);
    iVar5 = 0x4000;
    x012_unit_slot_param(0x41,0x4000);
    x012_unit_slot_param(0x3e,0x4000);
    x012_unit_slot_param(0x40,0x4000);
    x012_unit_slot_param(0x3f,0x4000);
    x012_e36(0x41,1);
    x012_e36(0x3e,1);
    x012_e36(0x40,1);
    x012_e36(0x3f,1);
    iVar1 = 1;
    x012_unit_has_held_triggers(0x41, 0x1);
    x012_cost_fill(10,iVar1,dVar3,a3,a4,a5);
    iVar1 = 0x80;
    x012_e19(-1,0x80,dVar3,a3);
    x012_cost_fill(0x20,iVar1,dVar3,a3,a4,a5);
    iVar1 = 0x80;
    x012_e19(1,0x80,dVar3,a3);
    x012_cost_fill(0x20,iVar1,dVar3,a3,a4,a5);
    iVar1 = 0x80;
    x012_e19(-1,0x80,dVar3,a3);
    x012_cost_fill(0x20,iVar1,dVar3,a3,a4,a5);
    iVar1 = 0x80;
    x012_e19(0,0x80,dVar3,a3);
    x012_cost_fill(0x20,iVar1,dVar3,a3,a4,a5);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xd000;
    x012_occ_clear();
    x012_cost_fill(0x14,iVar1,dVar3,a3,a4,a5);
    iVar1 = 3;
    x012_e36(0x3d,3);
    x012_cost_fill(10,iVar1,dVar3,a3,a4,a5);
    iVar1 = 0x80;
    x012_e19(0x3d,0x80,dVar3,a3);
    x012_cost_fill(0x20,iVar1,dVar3,a3,a4,a5);
    iVar1 = iVar5;
    x012_unit_slot_param(0x3d,0x4000);
    x012_cost_fill(10,iVar1,dVar3,a3,a4,a5);
    x012_unit_slot_param(0,0x4000);
    x012_unit_slot_param(1,0x4000);
    x012_unit_slot_param(2,0x4000);
    x012_unit_slot_param(8,0x4000);
    x012_unit_slot_param(3,0x4000);
    if (a5 == 0) {
      x012_unit_slot_param(4,0x4000);
    }
    x012_unit_slot_param(5, 0x4000);
    iVar1 = iVar5;
    x012_unit_slot_param(7,0x4000);
    if (a4 == 0) {
      x012_unit_slot_param(6,0x4000);
      iVar1 = iVar5;
    }
    x012_cost_fill(0x14,iVar1,dVar3,a3,a4,a5);
    iVar5 = 1;
    iVar1 = 0;
    x012_ai_return_home_ex(0x3700000,0,0x3900000,1,a4,a5);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
    x012_occ_clear();
    x012_cost_fill(0x40,iVar1,dVar6,iVar5,a4,a5);
    f_060610E8(0xf6,0x6061950);
    f_06061160(0xf6);
    f_06061218(0xf6,0x10000000,0x10000000);
    f_060610E8(0xf8,0x606199c);
    f_06061160(0xf8);
    f_06061218(0xf8,0x10000000,0x10000000);
    x012_ai_strategy_item(0x42,0x3900000,0x3300000,iVar5,a4);
    x012_ai_strategy_item(0x45,0x3900000,0x3f00000,iVar5,a4);
    x012_ai_strategy_item(0x43,0x3900000,0x3300000,iVar5,a4);
    x012_ai_strategy_item(0x44,0x3900000,0x3f00000,iVar5,a4);
    x012_e36(0x42,2);
    x012_e36(0x45,2);
    x012_e36(0x43,2);
    x012_e36(0x44,2);
    x012_e36(0x42,2);
    x012_AI(0x42,0x3900000,0x3500000,iVar5,a4);
    x012_e36(0x45,2);
    x012_AI(0x45,0x3900000,0x3d00000,iVar5,a4);
    x012_e36(0x43,2);
    x012_AI(0x43,0x3900000,0x3700000,iVar5,a4);
    x012_e36(0x44,2);
    dVar3 = 0x3b00000;
    x012_AI(0x44,0x3900000,0x3b00000,iVar5,a4);
    x012_unit_slot_flags(0x44);
    x012_e36(0x44,1);
    x012_unit_slot_param(0x42,-0x4000);
    x012_unit_slot_param(0x45,-0x4000);
    x012_unit_slot_param(0x43,-0x4000);
    iVar1 = -0x4000;
    x012_unit_slot_param(0x44,-0x4000);
    x012_cost_fill(10,iVar1,dVar3,iVar5,a4,a5);
    x012_e36(0x42,1);
    x012_e36(0x45,1);
    x012_e36(0x43,1);
    x012_e36(0x44,1);
    iVar1 = 1;
    x012_unit_has_held_triggers(0x43, 0x1);
    x012_cost_fill(0x14,iVar1,dVar3,iVar5,a4,a5);
    iVar1 = 0x80;
    x012_e19(0x43,0x80,dVar3,iVar5);
    x012_cost_fill(0x20,iVar1,dVar3,iVar5,a4,a5);
    iVar1 = 0x80;
    x012_e19(-1,0x80,dVar3,iVar5);
    x012_cost_fill(0x20,iVar1,dVar3,iVar5,a4,a5);
    iVar5 = 1;
    dVar3 = 0x3b00000;
    x012_ai_return_home_ex(0x3d00000,0,0x3b00000,1,a4,a5);
    iVar1 = 1;
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
    x012_unit_has_held_triggers(0x47, 0x1);
    x012_cost_fill(10,iVar1,dVar3,iVar5,a4,a5);
    iVar1 = 0x80;
    x012_e19(0x47,0x80,dVar3,iVar5);
    x012_cost_fill(0x20,iVar1,dVar3,iVar5,a4,a5);
    iVar1 = 0x80;
    x012_e19(1,0x80,dVar3,iVar5);
    x012_cost_fill(0x20,iVar1,dVar3,iVar5,a4,a5);
    iVar5 = 1;
    dVar3 = 0x3700000;
    x012_ai_return_home_ex(0x2900000,0,0x3700000,1,a4,a5);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xd000;
    x012_occ_clear();
    iVar1 = 1;
    x012_unit_has_held_triggers(0, 0x1);
    x012_cost_fill(10,iVar1,dVar3,iVar5,a4,a5);
    iVar1 = 0x80;
    x012_e19(0,0x80,dVar3,iVar5);
    x012_cost_fill(0x20,iVar1,dVar3,iVar5,a4,a5);
    iVar1 = 3;
    x012_e36(0x3d,3);
    x012_cost_fill(10,iVar1,dVar3,iVar5,a4,a5);
    iVar1 = 0x80;
    x012_e19(0x3d,0x80,dVar3,iVar5);
    x012_cost_fill(0x20,iVar1,dVar3,iVar5,a4,a5);
    x002_flag_set(0x458);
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
  iVar1 = x002_flag_test(0x459);
  if (iVar1 == 0) {
    (*(code *)0x2431250)(0x153,0x6070000);
  }
  return 0;
}

ORIG(0x0605EE08) undefined4 f_0605EE08(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x204);
  if ((iVar1 == 1) && (iVar1 = x002_flag_test(0x280), iVar1 == 0)) {
    x002_cutscene_begin();
    ((s32 (*)())f_0605F564)();
    x002_cutscene_end();
  }
  return 0;
}

ORIG(0x0605EE54) void f_0605EE54(void)
{
  int iVar1;
  
  iVar1 = (*(volatile u32 *)0x06063E50);
  if ((*(volatile s32 *)0x06063E48) < (int)0x40000) {
    (*(volatile s32 *)0x06063E48) = (*(volatile s32 *)0x06063E48) + 0x147a;
  }
  (*(volatile u32 *)0x06063620) = (*(volatile u32 *)0x06063620) + (*(volatile s32 *)0x06063E48);
  *(int *)((*(volatile u32 *)0x06063E50) + 0xc) = *(int *)((*(volatile u32 *)0x06063E50) + 0xc) + (*(volatile s32 *)0x06063E48);
  *(dword *)(iVar1 + 0x3c) = 0x80000000;
  return;
}

ORIG(0x0605EEA4) undefined4 f_0605EEA4(void)
{
  int a0;
  
  s1st_debug_print(0x605ee94,0,9);
  a0 = x002_flag_test(0x204);
  s1st_debug_print_dec(a0,0,10);
  f_060616C4();
  return 0;
}

ORIG(0x0605F448) undefined4 f_0605F448(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x9ac;
  x012_e19(0x3c,0x80,param_3,param_4);
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605F484) undefined4 f_0605F484(void)
{
  *(word *)((*(volatile u32 *)0x0602A054) + 0x114) = 0x8000;
  s1st_sound_cmd(0x22b);
  f_06061218(0xf5,0x10000000,0x10000000);
  f_06061218(0xf6,0x10000000,0x10000000);
  f_06061218(0xf7,0x10000000,0x10000000);
  f_06061218(0xf8,0x10000000,0x10000000);
  return 0;
}

ORIG(0x0605F564) void f_0605F564(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  dword dVar2;
  dword dVar3;
  int a3;
  int iVar4;
  dword a2;
  int unaff_r14;
  int in_pr;
  
  (*(volatile u32 *)0x06023B04) = 0x996;
  iVar1 = 0x80;
  x012_e19(0x88,0x80,param_3,param_4);
  x012_cost_fill(10,iVar1,param_3,param_4);
  x012_ai_strategy_magic(0x88,1,param_3,param_4);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  x012_occ_clear();
  iVar1 = 1;
  x012_unit_has_held_triggers(0x88, 0x1);
  x012_cost_fill(10,iVar1,param_3,param_4);
  iVar1 = 0x80;
  x012_e19(0x88,0x80,param_3,param_4);
  x012_cost_fill(0x14,iVar1,param_3,param_4);
  iVar4 = 0x8a;
  iVar1 = iVar4;
  x012_unit_set_trigger_mask(0x88,0x8a);
  x012_cost_fill(10,iVar1,param_3,param_4);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x88, 0x1);
  x012_cost_fill(10,iVar1,param_3,param_4);
  iVar1 = 0x80;
  x012_e19(0x88,0x80,param_3,param_4);
  x012_cost_fill(10,iVar1,param_3,param_4);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x8a, 0x1);
  x012_cost_fill(10,iVar1,param_3,param_4);
  iVar1 = 0x4000;
  x012_unit_slot_param(0x8a, 0x4000);
  x012_cost_fill(10,iVar1,param_3,param_4);
  x012_unit_path_to_partial(0x8a,0x50000,0x20000,param_4);
  x012_e36(0x8a,2);
  a2 = 0x3900000;
  x012_AI(0x8a,0x4300000,0x3900000,param_4);
  x012_unit_slot_flags(0x8a);
  x012_e36(0x8a,1);
  f_060610E8(0x6a,0x6061904);
  f_06061160(0x6a);
  x012_e36(0x8a,2);
  dVar3 = a2;
  x012_AI(0x8a,0x4700000,0x3900000,param_4);
  x012_unit_slot_flags(0x8a);
  x012_e36(0x8a,1);
  dVar2 = 0x60618b8;
  f_060610E8(0x6a, 0x60618b8);
  (*(volatile u32 *)0x06063E4C) = f_06061050(0x90);
  (*(volatile u32 *)0x06063E50) = x012_unit_path_to(0x8a,dVar2,dVar3,param_4);
  (*(volatile u32 *)0x06063620) = 0;
  a3 = 1;
  x012_ai_return_home_ex(0x4700000,-1,0x3900000,1);
  iVar1 = 0x30;
  x012_cell_taken(0xfffc0000,0x30,a2,a3);
  x012_cost_fill(0x18,iVar1,a2,a3);
  iVar1 = -0x4000;
  x012_unit_slot_param(0x8a, -0x4000);
  x012_unit_is_boss(iVar4);
  x012_cost_fill(0x10,iVar1,a2,a3);
  dVar3 = 0x6061d70;
  *(undefined1 *)((*(volatile u32 *)0x06063E50) + 0x5d) = 0;
  x012_path_dirs(0x8a,0x6061d70,a2,a3);
  x012_cost_fill(0x10,dVar3,a2,a3);
  iVar1 = x012_unit_path_to(0x8a,dVar3,a2,a3);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
  iVar1 = x012_unit_path_to(0x8a,dVar3,a2,a3);
  *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
  x012_ai_return_home(0x8a,dVar3,a2,a3);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x8a, 0x2);
  x012_cost_fill(0x18,iVar1,a2,a3);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x8a, 0x2);
  x012_cost_fill(0x18,iVar1,a2,a3);
  s1st_sound_cmd(0x23e);
  iVar1 = 4;
  x005_camera_shake(0x20000,4);
  x012_cost_fill(0x10,iVar1,a2,a3);
  x005_camera_shake(0,0);
  s1st_sound_cmd(5);
  dVar3 = 0x6061dd8;
  x012_path_dirs(0x8a,0x6061dd8,a2,a3);
  x012_cost_fill(0x10,dVar3,a2,a3);
  iVar1 = x012_unit_path_to(0x8a,dVar3,a2,a3);
  *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) & 0xbf;
  x012_ai_return_home(0x8a,dVar3,a2,a3);
  iVar1 = -0x4000;
  x012_unit_slot_param(0x8a, -0x4000);
  x012_cost_fill(0x10,iVar1,a2,a3);
  iVar1 = (*(volatile u32 *)0x06063E50);
  iVar4 = 0x100;
  *(undefined4 *)((*(volatile u32 *)0x06063E50) + 0x28) = 0;
  *(undefined4 *)(iVar1 + 0x2c) = 0;
  *(undefined4 *)(iVar1 + 0x30) = 0;
  s1st_task_add(FN(0x0605EE54),0x100);
  x002_flag_set(0x2a0);
  x012_cost_fill(1,iVar4,a2,a3);
  dVar2 = 0x10000000;
  dVar3 = dVar2;
  f_06061218(0x90, 0x10000000, 0x10000000);
  s1st_sound_cmd(0x23c);
  x012_cost_fill(0xc,dVar2,dVar3,a3);
  s1st_sound_cmd(0x23d);
  dVar2 = 0x500000;
  iVar1 = 0x50;
  x012_cell_taken(0x500000,0x50,dVar3,a3);
  x012_unit_is_boss(dVar2);
  x012_cost_fill(0x3c,iVar1,dVar3,a3);
  x012_ai_strategy_magic(0x88,1,dVar3,a3);
  x012_occ_clear();
  s1st_task_remove(FN(0x0605EE54));
  iVar1 = -0x4000;
  x012_unit_slot_param(0x88, -0x4000);
  x012_cost_fill(10,iVar1,dVar3,a3);
  iVar1 = 0x80;
  x012_e19(0x88,0x80,dVar3,a3);
  x012_cost_fill(10,iVar1,dVar3,a3);
  iVar4 = 0x80;
  x012_e19(0x3c,0x80,dVar3,a3);
  x012_cost_fill(0x14,iVar4,dVar3,a3);
  iVar1 = x002_get_unit_record(0x8a);
  *(undefined2 *)(iVar1 + 0x82) = 0;
  iVar1 = x002_get_unit_record(0x8a);
  *(undefined1 *)(iVar1 + 0x99) = 0;
  x007_unit_obj_replace(0x8a,iVar4);
  iVar1 = x002_get_unit_record(0x8a);
  *(undefined1 *)(iVar1 + 0x99) = 0;
  iVar1 = x002_get_unit_record(0x8a);
  *(undefined1 *)(iVar1 + 0x98) = 0;
  x002_flag_set(0x280);
  s1st_sound_cmd(0xf0);
  x012_cost_fill(0x1e,iVar4,dVar3,a3);
  x002_play_scene_music();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define FUN_06070468 ((s32 (*)())0x06070468)
undefined4 f_0605EEE4(void);

ORIG(0x0605EEE4) undefined4 f_0605EEE4(void)
{
  /* funcdiff: --stub 060701E0=0,06070168=0,060701B0=0,06070210=0,060701F8=0,06070198=0,06070180=0,0607018C=0,0607027C=0,06070294=0x060E0000,06070288=0,06070060=0,06070030=0,060700E4=0,06070000=0,06070468=0 --nargs 06070468=0,060701E0=2,06070168=2,060701B0=2,06070210=2,060701F8=2,06070198=1,06070180=1,0607018C=3,0607027C=4,06070294=0,06070288=0,06070060=1,06070030=2,060700E4=2,06070000=1 */
  /* the cutscene's calls are X022 exports (stubbed, argument counts real; the sprites-free call too) so the grid runs the whole sequence; the camera object answers a scratch address */
  s32 a;

  if (x002_flag_test(0x459) != 1) {
    ((s32 (*)())0x2431250)(0x15c, 0);
    s1st_fade_to_black(0x73, 0x1e);
    s1st_fade_wait();
    x002_cutscene_begin();
    FUN_06070468();
    x022_load_char_sprites(0x6061d60, 0x2d0000);
    x022_cutscene_start(0x6061e40);
    ((volatile u32 *)0x06023AF0)[5] = 0x99b;
    a = x022_camera_obj();
    *(u8 *)(a + 0x5d) = 0;
    x022_camera_move(0x3b00000, 0, 0x3900000, 0);
    (*(u16 *volatile *)0x0603CA80)[1] = 0x3000;
    f_06061218(0xf5, 0x10000000, 0x10000000);
    f_06061218(0xf7, 0x10000000, 0x10000000);
    f_06061218(0xf6, 0x10000000, 0x10000000);
    f_06061218(0xf8, 0x10000000, 0x10000000);
    s1st_fade_in((*(volatile u32 *)0x06023AF0), (*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    x022_actor_set_anim(1, 4);
    x022_wait(0xa);
    x022_actor_turn_toward(1, 0);
    x022_wait(0xa);
    x022_say(1, 0x80);
    x022_wait(0x20);
    x022_actor_boing(0, 1);
    x022_wait(0xa);
    x022_actor_turn_toward(0, 0x3d);
    x022_wait(0xa);
    x022_say(0, 0x80);
    x022_wait(0x20);
    x022_actor_turn_toward(0x3d, 0);
    x022_wait(0xa);
    x022_actor_set_anim(0x3d, 3);
    x022_wait(0xa);
    x022_say(0x3d, 0x80);
    x022_wait(0x20);
    x022_actor_run_script(0x3e, 0x60617a8);
    x022_actor_run_script(9, 0x60617a8);
    x022_say(9, 0x80);
    x022_wait(0x20);
    x022_actor_turn_to(0, -0x4000);
    x022_actor_turn_to(1, -0x4000);
    x022_actor_turn_to(0x3d, -0x4000);
    x022_actor_wait_script(0x3e);
    x022_actor_wait_script(9);
    x022_camera_move(0x2b00000, 0, 0x3900000, 1);
    (*(u16 *volatile *)0x0603CA80)[1] = 0xd000;
    x022_wait(0x14);
    x022_camera_wait();
    (*(u16 *volatile *)0x0603CA80)[1] = 0x3000;
    x022_actor_set_anim(0x3e, 2);
    x022_actor_walk_to(0x3e, 0x3900000, 0x3b00000);
    x022_actor_set_anim(9, 2);
    x022_actor_walk_to(9, 0x3900000, 0x3700000);
    x022_wait(0x20);
    x022_camera_move(0x3b00000, 0, 0x3900000, 1);
    x022_wait(0x20);
    x022_actor_set_anim(9, 2);
    x022_actor_walk_to(9, 0x3900000, 0x3700000);
    x022_actor_wait_move(9);
    x022_actor_set_anim(9, 1);
    x022_actor_run_script(0x3e, 0x60617f4);
    x022_actor_run_script(9, 0x60617f4);
    x022_actor_wait_script(0x3e);
    x022_actor_wait_script(9);
    x022_wait(0x14);
    x022_actor_turn_to(9, 0x4000);
    x022_actor_turn_to(0x3e, 0x4000);
    x022_say(1, 0x80);
    x022_wait(0x20);
    x022_actor_turn_to(9, 0x4000);
    x022_actor_turn_to(0x3e, 0x4000);
    x022_wait(0xa);
    x022_actor_boing(9, 1);
    x022_wait(0xa);
    x022_say(0x3e, 0x80);
    x022_wait(0x20);
    x022_actor_set_anim(1, 3);
    x022_wait(0xa);
    x022_say(1, 0x80);
    x022_wait(0x20);
    x022_actor_boing(9, 1);
    x022_wait(0xa);
    x022_say(9, 0x80);
    x022_wait(0x20);
    x022_actor_turn_toward(0x3e, 9);
    x022_wait(0xa);
    x022_actor_boing(0x3e, 1);
    x022_wait(0xa);
    x022_actor_turn_to(0x3e, 0x4000);
    x022_wait(0xa);
    x022_say(0x3e, 0x80);
    x022_wait(0x20);
    x022_actor_boing(9, 1);
    x022_wait(0xa);
    x022_say(9, 0x80);
    x022_wait(0x20);
    x022_actor_set_anim(0x3d, 3);
    x022_wait(0xa);
    x022_say(0x3d, 0x80);
    x022_wait(0x20);
    x022_actor_boing(9, 1);
    x022_actor_boing(0x3e, 1);
    x022_wait(0xa);
    x022_actor_turn_toward(9, 0x3e);
    x022_actor_turn_toward(0x3e, 9);
    x022_wait(0x14);
    x022_actor_turn_to(9, 0x4000);
    x022_actor_turn_to(0x3e, 0x4000);
    x022_wait(0xa);
    x022_actor_boing(9, 1);
    x022_actor_boing(0x3e, 1);
    x022_wait(0x14);
    x022_say(9, 0x80);
    x022_wait(0x20);
    x022_actor_turn_toward(0, 0x3d);
    x022_actor_turn_toward(0x3d, 0);
    x022_wait(0xa);
    x022_actor_turn_to(0, -0x4000);
    x022_actor_turn_to(0x3d, -0x4000);
    x022_wait(0xa);
    x022_say(0, 0x80);
    x022_wait(0x20);
    x022_actor_boing(0x3e, 1);
    x022_wait(0xa);
    x022_say(0x3e, 0x80);
    x022_wait(0x20);
    x022_actor_turn_toward(0, 1);
    x022_actor_turn_toward(1, 0);
    x022_wait(0xa);
    x022_actor_boing(1, 1);
    x022_wait(0xa);
    x022_actor_turn_to(1, -0x4000);
    x022_wait(0xa);
    x022_say(1, 0x80);
    x022_wait(0x20);
    x022_actor_boing(9, 1);
    x022_actor_boing(0x3e, 1);
    x022_wait(0xa);
    x022_actor_turn_toward(9, 0x3e);
    x022_actor_turn_toward(0x3e, 9);
    x022_wait(0xa);
    x022_actor_turn_to(9, 0x4000);
    x022_actor_turn_to(0x3e, 0x4000);
    x022_wait(0xa);
    x022_say(9, 0x80);
    x022_wait(0x21);
    x022_actor_turn_toward(0, 0x3d);
    x022_actor_turn_toward(0x3d, 0);
    x022_wait(0xa);
    x022_actor_set_anim(0, 3);
    x022_actor_set_anim(0x3d, 3);
    x022_wait(0xa);
    x022_say(0x3d, 0x80);
    x022_wait(0x20);
    x022_actor_set_anim(0, 3);
    x022_actor_set_anim(0x3d, 3);
    x022_actor_set_anim(1, 3);
    x022_actor_boing(9, 1);
    x022_actor_boing(0x3e, 1);
    x022_wait(0x14);
    s1st_fade_to_black((*(volatile u32 *)0x06023AF0), (*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    x002_flag_set(0x459);
    x002_cutscene_end();
  }
  return 0;
}

