/* X1BTL198.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_callbacks_reset ((s32 (*)())0x06010BA8)
#define s1st_dsp_release ((s32 (*)())0x060150F0)
#define s1st_hook_reset ((s32 (*)())0x06010708)
#define s1st_task_off ((s32 (*)())0x060150CC)
#define x007_map_reset ((s32 (*)())0x060545CC)
undefined4 f_0605E4D0(void);
void f_0605F318(int param_1,int param_2,int param_3,int param_4);
undefined4 f_0605F3A4(short param_1);

ORIG(0x0605E4D0) undefined4 f_0605E4D0(void)
{
  int iVar1;
  dword dVar2;
  dword dVar3;
  int iVar4;
  int iVar5;
  int unaff_r14;
  int a1;
  int in_pr;
  
  iVar1 = x002_flag_test(0x45a);
  if (iVar1 != 1) {
    x007_map_reset();
    dVar3 = 0x2d0000;
    x012_range_from_cost(0x6061584,0x2d0000);
    dVar2 = 0x60614c4;
    x012_battle_deploy();
    (*(volatile u32 *)0x06023B04) = 0x985;
    iVar1 = x012_occ_build(dVar2,dVar3);
    *(undefined1 *)(iVar1 + 0x5d) = 0;
    dVar3 = 0x2400000;
    dVar2 = 0xff600000;
    iVar4 = 0;
    x012_ai_return_home_ex(0xfe000000,0xff600000,0x2400000,0,in_pr,unaff_r14);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
    x012_cost_fill(0x1e,dVar2,dVar3,iVar4,in_pr,unaff_r14);
    x012_occ_clear();
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    x012_ai_strategy_magic(0,1,dVar3,iVar4,in_pr,unaff_r14);
    dVar2 = 0x50000;
    x012_ai_follow_order(0xa0000,0x50000,dVar3,iVar4,in_pr);
    x012_cost_fill(0xa0,dVar2,dVar3,iVar4,in_pr,unaff_r14);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x1000;
    x012_occ_clear();
    x012_cost_fill(0x4a,dVar2,dVar3,iVar4,in_pr,unaff_r14);
    iVar5 = 0x80;
    x012_e19(-1,0x80,dVar3,iVar4);
    x012_unit_set_trigger_mask(1,0);
    x012_unit_set_trigger_mask(0,1);
    x012_unit_set_trigger_mask(9,0x40);
    iVar1 = 9;
    x012_unit_set_trigger_mask(0x40,9);
    x012_cost_fill(0x14,iVar1,dVar3,iVar4,in_pr,unaff_r14);
    a1 = -0x5000;
    x012_unit_slot_param(0);
    x012_unit_slot_param(1);
    x012_unit_slot_param(9);
    iVar1 = a1;
    x012_unit_slot_param(0x40);
    x012_cost_fill(10,iVar1,dVar3,iVar4,in_pr,unaff_r14);
    iVar1 = 3;
    x012_e36(0x3d,3);
    x012_cost_fill(0x20,iVar1,dVar3,iVar4,in_pr,unaff_r14);
    iVar1 = iVar5;
    x012_e19(0x3d,0x80,dVar3,iVar4);
    x012_cost_fill(0x20,iVar1,dVar3,iVar4,in_pr,unaff_r14);
    x012_ai_follow_order(0xc0000,0x60000,dVar3,iVar4,in_pr);
    x012_ai_return_home_ex(0x6e00000,0xff000000,0x1200000,1,in_pr,unaff_r14);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xf000;
    x012_occ_clear();
    dVar2 = 0x1e00000;
    iVar4 = 1;
    iVar1 = 0;
    x012_ai_return_home_ex(0x3000000,0,0x1e00000,1,in_pr,unaff_r14);
    x012_occ_clear();
    x012_cost_fill(0x20,iVar1,dVar2,iVar4,in_pr,unaff_r14);
    iVar1 = iVar5;
    x012_e19(-1,0x80,dVar2,iVar4);
    x012_cost_fill(0x14,iVar1,dVar2,iVar4,in_pr,unaff_r14);
    iVar1 = iVar5;
    x012_e19(0x3d,0x80,dVar2,iVar4);
    x012_cost_fill(0x20,iVar1,dVar2,iVar4,in_pr,unaff_r14);
    iVar1 = 1;
    x012_unit_has_held_triggers(0x3e);
    x012_cost_fill(10,iVar1,dVar2,iVar4,in_pr,unaff_r14);
    iVar1 = iVar5;
    x012_e19(-1,0x80,dVar2,iVar4);
    x012_cost_fill(0x14,iVar1,dVar2,iVar4,in_pr,unaff_r14);
    iVar1 = iVar5;
    x012_e19(0,0x80,dVar2,iVar4);
    x012_cost_fill(0x20,iVar1,dVar2,iVar4,in_pr,unaff_r14);
    x012_unit_set_trigger_mask(0x3f,0x3e);
    iVar1 = 0x3f;
    x012_unit_set_trigger_mask(0x3e,0x3f);
    x012_cost_fill(0x20,iVar1,dVar2,iVar4,in_pr,unaff_r14);
    x012_unit_slot_param(0x3f);
    iVar1 = 0x4000;
    x012_unit_slot_param(0x3e);
    x012_cost_fill(0x20,iVar1,dVar2,iVar4,in_pr,unaff_r14);
    x012_e19(-1,0x80,dVar2,iVar4);
    iVar1 = 1;
    x012_unit_has_held_triggers(0x3e);
    x012_cost_fill(10,iVar1,dVar2,iVar4,in_pr,unaff_r14);
    x012_e36(0x3e,4);
    iVar1 = 4;
    x012_e36(0x3e,4);
    x012_cost_fill(10,iVar1,dVar2,iVar4,in_pr,unaff_r14);
    iVar1 = iVar5;
    x012_e19(-1,0x80,dVar2,iVar4);
    x012_cost_fill(0x14,iVar1,dVar2,iVar4,in_pr,unaff_r14);
    iVar1 = 1;
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x1000;
    x012_ai_strategy_magic(0,1,dVar2,iVar4,in_pr,unaff_r14);
    x012_cost_fill(0x60,iVar1,dVar2,iVar4,in_pr,unaff_r14);
    iVar1 = 0;
    x012_unit_set_trigger_mask(1,0);
    x012_cost_fill(0x14,iVar1,dVar2,iVar4,in_pr,unaff_r14);
    iVar1 = iVar5;
    x012_e19(1,0x80,dVar2,iVar4);
    x012_cost_fill(10,iVar1,dVar2,iVar4,in_pr,unaff_r14);
    iVar1 = 1;
    x012_unit_set_trigger_mask(0,1);
    x012_cost_fill(0x20,iVar1,dVar2,iVar4,in_pr,unaff_r14);
    x012_e36(0,3);
    iVar1 = 3;
    x012_e36(1,3);
    x012_cost_fill(0x20,iVar1,dVar2,iVar4,in_pr,unaff_r14);
    x012_unit_set_trigger_mask(0,0x3d);
    iVar1 = 0;
    x012_unit_set_trigger_mask(0x3d,0);
    x012_cost_fill(0x20,iVar1,dVar2,iVar4,in_pr,unaff_r14);
    x012_e19(0,0x80,dVar2,iVar4);
    x012_cost_fill(0x20,iVar5,dVar2,iVar4,in_pr,unaff_r14);
    x012_unit_slot_param(0);
    x012_unit_slot_param(1);
    iVar1 = 0x40;
    x012_unit_set_trigger_mask(0x3d,0x40);
    x012_cost_fill(0x20,iVar1,dVar2,iVar4,in_pr,unaff_r14);
    x012_e19(0x3d,0x80,dVar2,iVar4);
    iVar1 = 1;
    x012_unit_has_held_triggers(0x40);
    x012_cost_fill(0x14,iVar1,dVar2,iVar4,in_pr,unaff_r14);
    x012_e36(0x3d,3);
    iVar1 = 1;
    x012_unit_has_held_triggers(0x40);
    x012_cost_fill(0x14,iVar1,dVar2,iVar4,in_pr,unaff_r14);
    iVar1 = 0x4000;
    x012_unit_slot_param(0x40);
    x012_cost_fill(0x20,iVar1,dVar2,iVar4,in_pr,unaff_r14);
    dVar3 = 0x50000;
    x012_unit_path_to_partial(0x40,0xa0000,0x50000,iVar4,in_pr,unaff_r14);
    x012_e36(0x40,1);
    dVar2 = 0x60612fc;
    x012_path_dirs(0x40,0x60612fc,dVar3,iVar4,in_pr,unaff_r14);
    x012_ai_return_home(0x40,dVar2,dVar3,iVar4,in_pr);
    x012_path_dirs(0x40,0x6061320,dVar3,iVar4,in_pr,unaff_r14);
    x012_e36(0x40,2);
    dVar2 = 0x1b00000;
    x012_AI(0x40,0x9200000,0x1b00000,iVar4,in_pr);
    x012_ai_follow_order(0xb0000,0x58000,dVar2,iVar4,in_pr);
    dVar3 = 0x2600000;
    dVar2 = 0xffa00000;
    iVar5 = 1;
    x012_ai_return_home_ex(0x6600000,0xffa00000,0x2600000,1,in_pr,unaff_r14);
    x012_cost_fill(0x28,dVar2,dVar3,iVar5,in_pr,unaff_r14);
    dVar2 = 0x10000000;
    x012_ai_strategy_item(0x40,0x10000000,0x10000000,iVar5,in_pr);
    x012_unit_slot_param(0x3d);
    x012_cost_fill(0x14,a1,dVar2,iVar5,in_pr,unaff_r14);
    x012_e36(0x3d,4);
    iVar1 = 4;
    x012_e36(0x3d,4);
    x012_cost_fill(0x20,iVar1,dVar2,iVar5,in_pr,unaff_r14);
    x012_e19(0x3d,0x80,dVar2,iVar5);
    x002_flag_set(0x45a);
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

ORIG(0x0605F318) void f_0605F318(int param_1,int param_2,int param_3,int param_4)
{
  dword dVar1;
  int a1;
  dword dVar2;
  int a2;
  int iVar3;
  int unaff_r14;
  int in_pr;
  
  iVar3 = 0;
  do {
    dVar1 = 0x10000000;
    dVar2 = 0x10000000;
    x012_ai_strategy_item(param_1,0x10000000,0x10000000,param_4,in_pr);
    x012_cost_fill(1,dVar1,dVar2,param_4,in_pr,unaff_r14);
    a2 = param_3 << 0x10;
    a1 = param_2 << 0x10;
    x012_ai_strategy_item(param_1,a1,a2,param_4,in_pr);
    x012_cost_fill(1,a1,a2,param_4,in_pr,unaff_r14);
    iVar3 = iVar3 + 1;
  } while (iVar3 < 0x10);
  s1st_sound_cmd(0x246);
  dVar2 = 0x10000000;
  dVar1 = dVar2;
  x012_ai_strategy_item(param_1,0x10000000,0x10000000,param_4,in_pr);
  x012_cost_fill(1,dVar2,dVar1,param_4,in_pr,unaff_r14);
  return;
}

ORIG(0x0605F3A4) undefined4 f_0605F3A4(short param_1)
{
  char cVar1;
  int iVar2;
  char *pcVar3;
  byte *pbVar4;
  
  if (param_1 == 0x8a) {
    iVar2 = x002_get_unit_record(0x8a);
    if ((*(byte *)(iVar2 + 0x98) == 0) || (4 < *(byte *)(iVar2 + 0x98))) {
      iVar2 = x012_AI(3,0,0,0,0);
      if ((short)iVar2 == 0) {
        iVar2 = x002_get_unit_record(0x8a);
        *(byte *)(iVar2 + 0x47) = *(byte *)(iVar2 + 0x47) & 0xfc | 1;
        return 9;
      }
    }
    else if (*(short *)(iVar2 + 0x82) < 1) {
      pbVar4 = (byte *)(iVar2 + 0x47);
      if ((*pbVar4 & 3) == 0) {
        return 0;
      }
      pcVar3 = (char *)x002_get_unit_record(0x8a);
      cVar1 = *pcVar3;
      *pcVar3 = cVar1 + -1;
      if ((char)(cVar1 + -1) == '\0') {
        *pbVar4 = *pbVar4 & 0xfc | (*pbVar4 & 3) - 1;
        return 9;
      }
    }
  }
  else {
    if (param_1 != 0x8b) {
      return 0;
    }
    iVar2 = x002_get_unit_record(0x8b);
    if ((*(byte *)(iVar2 + 0x98) == 0) || (4 < *(byte *)(iVar2 + 0x98))) {
      iVar2 = x012_AI(3,0,0,0,0);
      if ((short)iVar2 == 0) {
        iVar2 = x002_get_unit_record(0x8b);
        *(byte *)(iVar2 + 0x47) = *(byte *)(iVar2 + 0x47) & 0xfc | 1;
        return 0xe;
      }
    }
    else if (*(short *)(iVar2 + 0x82) < 1) {
      pbVar4 = (byte *)(iVar2 + 0x47);
      if ((*pbVar4 & 3) == 0) {
        return 0;
      }
      pcVar3 = (char *)x002_get_unit_record(0x8b);
      cVar1 = *pcVar3;
      *pcVar3 = cVar1 + -1;
      if ((char)(cVar1 + -1) == '\0') {
        *pbVar4 = *pbVar4 & 0xfc | (*pbVar4 & 3) - 1;
        return 0xe;
      }
    }
  }
  return 0;
}

