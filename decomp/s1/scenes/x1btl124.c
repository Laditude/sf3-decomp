/* X1BTL124.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_callbacks_reset ((s32 (*)())0x06010BA8)
#define s1st_dsp_release ((s32 (*)())0x060150F0)
#define s1st_hook_reset ((s32 (*)())0x06010708)
#define s1st_task_off ((s32 (*)())0x060150CC)
#define x007_map_reset ((s32 (*)())0x060545CC)
#define f_0605EF40 ((s32 (*)())0x0605EF40)
undefined4 f_0605E258(void);
void f_0605E7D4(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
void f_0605E978(undefined4 param_1,undefined4 param_2,int param_3,int param_4);

ORIG(0x0605E258) undefined4 f_0605E258(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x549);
  if (iVar1 == 0) {
    x007_map_reset();
    x022_load_char_sprites(0x60608f8,0x2d0000);
    x022_cutscene_start(0x06060898);
    ((s32 (*)())f_0605E7D4)();
    x002_flag_set(0x549);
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

ORIG(0x0605E7D4) void f_0605E7D4(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  int a1;
  int a1_00;
  int unaff_r14;
  int in_pr;
  
  (*(volatile u32 *)0x06023B04) = 0x985;
  x012_ai_follow_order(0xe0000,0x70000,param_3,param_4,in_pr);
  iVar1 = 1;
  x012_ai_strategy_magic(0,1,param_3,param_4,in_pr,unaff_r14);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xf000;
  x012_occ_clear();
  x012_cost_fill(0x20,iVar1,param_3,param_4,in_pr,unaff_r14);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  iVar1 = 1;
  x012_unit_has_held_triggers(1);
  x012_cost_fill(5,iVar1,param_3,param_4,in_pr,unaff_r14);
  iVar1 = 0;
  x012_unit_set_trigger_mask(1,0);
  x012_cost_fill(5,iVar1,param_3,param_4,in_pr,unaff_r14);
  a1_00 = 0x80;
  iVar1 = a1_00;
  x012_e19(1,0x80,param_3,param_4);
  x012_cost_fill(10,iVar1,param_3,param_4,in_pr,unaff_r14);
  iVar1 = 1;
  x012_unit_set_trigger_mask(0,1);
  x012_cost_fill(5,iVar1,param_3,param_4,in_pr,unaff_r14);
  iVar1 = 3;
  x012_e36(0,3);
  x012_unit_set_ai_mode(0,iVar1);
  x012_cost_fill(5,iVar1,param_3,param_4,in_pr,unaff_r14);
  iVar1 = a1_00;
  x012_e19(0,0x80,param_3,param_4);
  x012_cost_fill(10,iVar1,param_3,param_4,in_pr,unaff_r14);
  iVar1 = 0;
  x012_unit_set_trigger_mask(0x3d,0);
  x012_cost_fill(5,iVar1,param_3,param_4,in_pr,unaff_r14);
  iVar1 = a1_00;
  x012_e19(0x3d,0x80,param_3,param_4);
  x012_cost_fill(10,iVar1,param_3,param_4,in_pr,unaff_r14);
  iVar1 = 1;
  x012_unit_has_held_triggers(0);
  x012_cost_fill(5,iVar1,param_3,param_4,in_pr,unaff_r14);
  iVar1 = 0x3d;
  x012_unit_set_trigger_mask(0,0x3d);
  x012_cost_fill(5,iVar1,param_3,param_4,in_pr,unaff_r14);
  iVar1 = 3;
  x012_e36(0,3);
  x012_unit_set_ai_mode(0,iVar1);
  x012_cost_fill(5,iVar1,param_3,param_4,in_pr,unaff_r14);
  iVar1 = 0x3d;
  x012_unit_set_trigger_mask(1,0x3d);
  x012_cost_fill(5,iVar1,param_3,param_4,in_pr,unaff_r14);
  iVar1 = 4;
  x012_e36(1,4);
  x012_unit_set_ai_mode(1,iVar1);
  x012_cost_fill(5,iVar1,param_3,param_4,in_pr,unaff_r14);
  iVar1 = a1_00;
  x012_e19(1,0x80,param_3,param_4);
  x012_cost_fill(10,iVar1,param_3,param_4,in_pr,unaff_r14);
  iVar1 = 1;
  x012_unit_set_trigger_mask(0x3d,1);
  x012_cost_fill(5,iVar1,param_3,param_4,in_pr,unaff_r14);
  iVar1 = 3;
  x012_e36(0x3d,3);
  x012_unit_set_ai_mode(0x3d,iVar1);
  x012_cost_fill(5,iVar1,param_3,param_4,in_pr,unaff_r14);
  iVar1 = a1_00;
  x012_e19(0x3d,0x80,param_3,param_4);
  x012_cost_fill(10,iVar1,param_3,param_4,in_pr,unaff_r14);
  a1 = -0x8000;
  iVar1 = a1;
  x012_unit_slot_param(0x3d);
  x012_cost_fill(10,iVar1,param_3,param_4,in_pr,unaff_r14);
  x012_e19(0x3d,0x80,param_3,param_4);
  x012_cost_fill(10,a1_00,param_3,param_4,in_pr,unaff_r14);
  x012_unit_slot_param(0);
  x012_unit_slot_param(1);
  x012_cost_fill(5,a1,param_3,param_4,in_pr,unaff_r14);
  iVar1 = 3;
  x012_e36(0,3);
  x012_unit_set_ai_mode(0,iVar1);
  x012_cost_fill(0x1e,iVar1,param_3,param_4,in_pr,unaff_r14);
  return;
}

ORIG(0x0605E978) void f_0605E978(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  dword a1;
  int a3;
  int iVar2;
  dword a2;
  int unaff_r12;
  int unaff_r13;
  int unaff_r14;
  int in_pr;
  
  (*(volatile u32 *)0x06023B04) = 0x996;
  x012_ai_follow_order(0xe0000,0x70000,param_3,param_4,in_pr);
  iVar1 = 1;
  x012_ai_strategy_magic(0,1,param_3,param_4,in_pr,unaff_r14);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xf000;
  x012_occ_clear();
  x012_cost_fill(0x20,iVar1,param_3,param_4,in_pr,unaff_r14);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  iVar1 = 1;
  x012_unit_has_held_triggers(1);
  x012_cost_fill(5,iVar1,param_3,param_4,in_pr,unaff_r14);
  iVar2 = 0x80;
  iVar1 = iVar2;
  x012_e19(1,0x80,param_3,param_4);
  x012_cost_fill(10,iVar1,param_3,param_4,in_pr,unaff_r14);
  iVar1 = 0;
  x012_monster(1,0,param_3,param_4,in_pr,unaff_r14,unaff_r13,unaff_r12);
  x012_cost_fill(5,iVar1,param_3,param_4,in_pr,unaff_r14);
  x012_e36(1,3);
  iVar1 = 3;
  x012_e36(0,3);
  x012_unit_set_ai_mode(0,iVar1);
  x012_cost_fill(0xf,iVar1,param_3,param_4,in_pr,unaff_r14);
  iVar1 = -0x8000;
  x012_unit_slot_param(0x3d);
  x012_cost_fill(5,iVar1,param_3,param_4,in_pr,unaff_r14);
  iVar1 = iVar2;
  x012_e19(0x3d,0x80,param_3,param_4);
  x012_cost_fill(10,iVar1,param_3,param_4,in_pr,unaff_r14);
  x012_unit_set_trigger_mask(1,0x3d);
  iVar1 = 0x3d;
  x012_unit_set_trigger_mask(0,0x3d);
  x012_cost_fill(5,iVar1,param_3,param_4,in_pr,unaff_r14);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x3d);
  x012_cost_fill(10,iVar1,param_3,param_4,in_pr,unaff_r14);
  iVar1 = 0;
  x012_monster(1,0,param_3,param_4,in_pr,unaff_r14,unaff_r13,unaff_r12);
  x012_cost_fill(10,iVar1,param_3,param_4,in_pr,unaff_r14);
  x012_unit_set_trigger_mask(1,0x3d);
  iVar1 = 0x3d;
  x012_unit_set_trigger_mask(0,0x3d);
  x012_cost_fill(5,iVar1,param_3,param_4,in_pr,unaff_r14);
  iVar1 = iVar2;
  x012_e19(1,0x80,param_3,param_4);
  x012_cost_fill(10,iVar1,param_3,param_4,in_pr,unaff_r14);
  iVar1 = 0;
  x012_unit_set_trigger_mask(0x3d,0);
  x012_cost_fill(0x1e,iVar1,param_3,param_4,in_pr,unaff_r14);
  iVar1 = 3;
  x012_e36(0x3d,3);
  x012_unit_set_ai_mode(0x3d,iVar1);
  x012_cost_fill(5,iVar1,param_3,param_4,in_pr,unaff_r14);
  iVar1 = iVar2;
  x012_e19(0x3d,0x80,param_3,param_4);
  x012_cost_fill(10,iVar1,param_3,param_4,in_pr,unaff_r14);
  iVar1 = 4;
  x012_e36(1,4);
  x012_unit_set_ai_mode(1,iVar1);
  x012_cost_fill(5,iVar1,param_3,param_4,in_pr,unaff_r14);
  iVar1 = iVar2;
  x012_e19(1,0x80,param_3,param_4);
  x012_cost_fill(10,iVar1,param_3,param_4,in_pr,unaff_r14);
  iVar1 = 3;
  x012_e36(0x3d,3);
  x012_unit_set_ai_mode(0x3d,iVar1);
  x012_cost_fill(5,iVar1,param_3,param_4,in_pr,unaff_r14);
  iVar1 = -0x8000;
  x012_unit_slot_param(0x3d);
  x012_cost_fill(5,iVar1,param_3,param_4,in_pr,unaff_r14);
  iVar1 = iVar2;
  x012_e19(0x3d,0x80,param_3,param_4);
  x012_cost_fill(10,iVar1,param_3,param_4,in_pr,unaff_r14);
  iVar1 = 0;
  x012_monster(1,0,param_3,param_4,in_pr,unaff_r14,unaff_r13,unaff_r12);
  x012_cost_fill(0xf,iVar1,param_3,param_4,in_pr,unaff_r14);
  x012_unit_set_trigger_mask(1,0x3d);
  iVar1 = 0x3d;
  x012_unit_set_trigger_mask(0,0x3d);
  x012_cost_fill(5,iVar1,param_3,param_4,in_pr,unaff_r14);
  iVar1 = iVar2;
  x012_e19(0,0x80,param_3,param_4);
  x012_cost_fill(10,iVar1,param_3,param_4,in_pr,unaff_r14);
  iVar1 = 4;
  x012_e36(0x3d,4);
  x012_unit_set_ai_mode(0x3d,iVar1);
  x012_cost_fill(5,iVar1,param_3,param_4,in_pr,unaff_r14);
  iVar1 = iVar2;
  x012_e19(0x3d,0x80,param_3,param_4);
  x012_cost_fill(0x1e,iVar1,param_3,param_4,in_pr,unaff_r14);
  iVar1 = 0;
  x012_unit_set_trigger_mask(0x3d,0);
  x012_cost_fill(5,iVar1,param_3,param_4,in_pr,unaff_r14);
  iVar1 = 3;
  x012_e36(0x3d,3);
  x012_unit_set_ai_mode(0x3d,iVar1);
  x012_cost_fill(5,iVar1,param_3,param_4,in_pr,unaff_r14);
  x012_e19(0x3d,0x80,param_3,param_4);
  x012_cost_fill(10,iVar2,param_3,param_4,in_pr,unaff_r14);
  iVar1 = 3;
  x012_e36(0,3);
  x012_unit_set_ai_mode(0,iVar1);
  x012_cost_fill(5,iVar1,param_3,param_4,in_pr,unaff_r14);
  iVar1 = 1;
  x012_monster(0,1,param_3,param_4,in_pr,unaff_r14,unaff_r13,unaff_r12);
  x012_cost_fill(5,iVar1,param_3,param_4,in_pr,unaff_r14);
  x012_e36(0,3);
  iVar1 = 3;
  x012_e36(1,3);
  x012_unit_set_ai_mode(1,iVar1);
  x012_cost_fill(5,iVar1,param_3,param_4,in_pr,unaff_r14);
  x012_e36(0,2);
  a2 = 0x10000;
  x012_AI(0,0x3f00000,0x10000,param_4,in_pr);
  x012_e36(0x3d,2);
  a1 = 0x4100000;
  x012_AI(0x3d,0x4100000,0x10000,param_4,in_pr);
  x012_cost_fill(0x1e,a1,a2,param_4,in_pr,unaff_r14);
  x012_e36(1,2);
  x012_AI(1,0x3f00000,0x2100000,param_4,in_pr);
  x012_unit_slot_flags(1);
  x012_e36(1,1);
  x012_e36(1,2);
  x012_AI(1,0x3f00000,0x10000,param_4,in_pr);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_sound_cmd(0xf0);
  s1st_fade_wait();
  x002_flag_set(0x113);
  x002_flag_set(0x10f);
  (*(volatile u32 *)0x06023AF4) = 0xf;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),0xf);
  s1st_fade_wait();
  a3 = 0x101;
  iVar1 = 0xa0;
  x003_msg_window(0x99f,0xa0,100,0x101);
  x003_msg_window(0x9a0,0xa0,100,0x101);
  iVar2 = 100;
  x003_msg_window(0x9a1,0xa0,100,0x101);
  x012_cost_fill(10,iVar1,iVar2,a3,in_pr,unaff_r14);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  f_0605EF40(5,1);
  x002_play_scene_music();
  x002_flag_clear(0x113);
  x002_flag_clear(0x10f);
  x002_flag_set(0x11a);
  return;
}

