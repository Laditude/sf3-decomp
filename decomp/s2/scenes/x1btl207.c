/* X1BTL207.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_callbacks_reset ((s32 (*)())0x06010BA8)
#define s1st_dsp_release ((s32 (*)())0x060150F0)
#define s1st_hook_reset ((s32 (*)())0x06010708)
#define s1st_task_off ((s32 (*)())0x060150CC)
#define x005_camera_shake ((s32 (*)())0x0603CAB0)
#define x007_map_reset ((s32 (*)())0x060545CC)
#define f_0605E304 ((s32 (*)())0x0605E304)
#define f_06060248 ((s32 (*)())0x06060248)
#define f_06060284 ((s32 (*)())0x06060284)
#define f_060602FC ((s32 (*)())0x060602FC)
#define f_06060334 ((s32 (*)())0x06060334)
#define f_0606037C ((s32 (*)())0x0606037C)
#define f_060603B4 ((s32 (*)())0x060603B4)
undefined4 f_0605E1F0(void);
void f_0605EDA4(int param_1,int param_2);
undefined4 f_060607BC(void);

ORIG(0x0605E1F0) undefined4 f_0605E1F0(void)
{
  u32 pipe_frame[8];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  
  (*(undefined2 *)((u8 *)pipe_frame + 0x0)) = 0x14;
  (*(undefined2 *)((u8 *)pipe_frame + 0x2)) = 1;
  (*(undefined2 *)((u8 *)pipe_frame + 0x4)) = 0x15;
  (*(undefined2 *)((u8 *)pipe_frame + 0x6)) = 1;
  (*(undefined2 *)((u8 *)pipe_frame + 0x8)) = 0xffff;
  x007_map_reset();
  iVar1 = x002_flag_test(0x812);
  if (iVar1 == 0) {
    x012_range_from_cost((int)&(*(undefined2 *)((u8 *)pipe_frame + 0x0)),0x2d0000);
    x022_cutscene_start(0x06061944);
    ((s32 (*)())f_0605E304)();
  }
  x002_force_nibble_set(0x6c,2);
  (*(code *)0x2431210)(0x16a,0);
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
  return 0;
}

ORIG(0x0605EDA4) void f_0605EDA4(int param_1,int param_2)
{
  int iVar1;
  dword dVar2;
  dword dVar3;
  undefined2 *a3;
  int a3_00;
  int unaff_r14;
  int in_pr;
  
  (*(volatile u32 *)0x06023B04) = 0x9ad;
  iVar1 = x012_occ_build(param_1,param_2);
  *(undefined1 *)(iVar1 + 0x5d) = 0;
  dVar2 = 0x4b00000;
  x012_ai_return_home_ex(0x4500000,0xff240000,0x4b00000,0,in_pr,unaff_r14);
  a3 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x1000;
  *(*(u16 *volatile *)0x0603CA20) = *a3;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  iVar1 = (*(volatile u32 *)0x06023AF4);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x012_cost_fill(0x32,iVar1,dVar2,(int)a3,in_pr,unaff_r14);
  iVar1 = 4;
  x012_e36(0x15,4);
  x012_unit_set_ai_mode(0x15,iVar1);
  x012_cost_fill(10,iVar1,dVar2,(int)a3,in_pr,unaff_r14);
  iVar1 = 0x80;
  x012_e19(0x15,0x80,dVar2,(int)a3);
  x012_cost_fill(0x14,iVar1,dVar2,(int)a3,in_pr,unaff_r14);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x3d);
  x012_cost_fill(10,iVar1,dVar2,(int)a3,in_pr,unaff_r14);
  iVar1 = 0x80;
  x012_e19(0x3d,0x80,dVar2,(int)a3);
  x012_cost_fill(10,iVar1,dVar2,(int)a3,in_pr,unaff_r14);
  iVar1 = 0x3d;
  x012_unit_set_trigger_mask(0x14,0x3d);
  x012_cost_fill(10,iVar1,dVar2,(int)a3,in_pr,unaff_r14);
  iVar1 = 3;
  x012_e36(0x14,3);
  x012_unit_set_ai_mode(0x14,iVar1);
  x012_cost_fill(10,iVar1,dVar2,(int)a3,in_pr,unaff_r14);
  iVar1 = 0x80;
  x012_e19(0x14,0x80,dVar2,(int)a3);
  x012_cost_fill(10,iVar1,dVar2,(int)a3,in_pr,unaff_r14);
  iVar1 = 3;
  x012_e36(0x15,3);
  x012_unit_set_ai_mode(0x15,iVar1);
  x012_cost_fill(10,iVar1,dVar2,(int)a3,in_pr,unaff_r14);
  iVar1 = 0x15;
  x012_unit_set_trigger_mask(0x14,0x15);
  x012_cost_fill(10,iVar1,dVar2,(int)a3,in_pr,unaff_r14);
  iVar1 = 0x80;
  x012_e19(0x15,0x80,dVar2,(int)a3);
  x012_cost_fill(10,iVar1,dVar2,(int)a3,in_pr,unaff_r14);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x3d);
  x012_cost_fill(10,iVar1,dVar2,(int)a3,in_pr,unaff_r14);
  iVar1 = 0x1000;
  x012_unit_slot_param(0x3d);
  x012_cost_fill(10,iVar1,dVar2,(int)a3,in_pr,unaff_r14);
  iVar1 = 0x80;
  x012_e19(0x3d,0x80,dVar2,(int)a3);
  x012_cost_fill(10,iVar1,dVar2,(int)a3,in_pr,unaff_r14);
  x012_ai_follow_order(0x60000,0x30000,dVar2,(int)a3,in_pr);
  dVar2 = 0xff380000;
  dVar3 = 0x5900000;
  a3_00 = 1;
  x012_ai_return_home_ex(0x5100000,0xff380000,0x5900000,1,in_pr,unaff_r14);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x9000;
  x012_cost_fill(0x14,dVar2,dVar3,a3_00,in_pr,unaff_r14);
  x012_unit_path_to_partial(0x14,0x40000,0x20000,a3_00,in_pr,unaff_r14);
  x012_unit_path_to_partial(0x3d,0x40000,0x20000,a3_00,in_pr,unaff_r14);
  x012_unit_path_to_partial(0x15,0x40000,0x20000,a3_00,in_pr,unaff_r14);
  x012_e36(0x14,2);
  x012_AI(0x14,0x4d00000,0x5500000,a3_00,in_pr);
  x012_e36(0x3d,2);
  x012_AI(0x3d,0x4f00000,0x5500000,a3_00,in_pr);
  x012_e36(0x15,2);
  dVar3 = 0x5700000;
  dVar2 = dVar3;
  x012_AI(0x15,0x4d00000,0x5700000,a3_00,in_pr);
  x012_unit_slot_flags(0x15);
  x012_e36(0x15,1);
  x012_e36(0x14,1);
  x012_e36(0x3d,1);
  x012_unit_slot_param(0x14);
  x012_unit_slot_param(0x3d);
  iVar1 = 0x3000;
  x012_unit_slot_param(0x15);
  x012_occ_clear();
  x012_cost_fill(10,iVar1,dVar2,a3_00,in_pr,unaff_r14);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x1000;
  x012_cost_fill(0x32,iVar1,dVar2,a3_00,in_pr,unaff_r14);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x14);
  x012_cost_fill(10,iVar1,dVar2,a3_00,in_pr,unaff_r14);
  iVar1 = 0x80;
  x012_e19(0x14,0x80,dVar2,a3_00);
  x012_cost_fill(10,iVar1,dVar2,a3_00,in_pr,unaff_r14);
  iVar1 = 3;
  x012_e36(0x15,3);
  x012_unit_set_ai_mode(0x15,iVar1);
  x012_cost_fill(10,iVar1,dVar2,a3_00,in_pr,unaff_r14);
  iVar1 = 0x80;
  x012_e19(0x15,0x80,dVar2,a3_00);
  x012_cost_fill(0x14,iVar1,dVar2,a3_00,in_pr,unaff_r14);
  x012_unit_path_to_partial(0x15,0x20000,0x10000,a3_00,in_pr,unaff_r14);
  x012_e36(0x15,2);
  x012_AI(0x15,0x5100000,0x5700000,a3_00,in_pr);
  x012_unit_slot_flags(0x15);
  x012_e36(0x15,1);
  iVar1 = 0;
  x012_unit_slot_param(0x15);
  x012_cost_fill(0x14,iVar1,dVar3,a3_00,in_pr,unaff_r14);
  iVar1 = 3;
  x012_e36(0x15,3);
  x012_unit_set_ai_mode(0x15,iVar1);
  x012_cost_fill(10,iVar1,dVar3,a3_00,in_pr,unaff_r14);
  iVar1 = 0x80;
  x012_e19(-1,0x80,dVar3,a3_00);
  x012_cost_fill(0x1e,iVar1,dVar3,a3_00,in_pr,unaff_r14);
  x005_camera_shake(0x20000,0x1e);
  s1st_sound_cmd(0x21f);
  f_06060248(0x8a,0x20000,0x10000);
  f_06060334(0x8a,0x5300000,0x5900000);
  f_0606037C(0x8a);
  f_06060284(0x8a,0x60618d4);
  f_06060334(0x8a,0x5400000,0x5800000);
  f_0606037C(0x8a);
  f_06060334(0x8a,0x5200000,0x5200000);
  f_060602FC(0x8a);
  dVar3 = 0x10000000;
  dVar2 = dVar3;
  f_060603B4(0x8a,0x10000000, 0x10000000);
  s1st_sound_cmd(0x220);
  x005_camera_shake(0,0);
  x012_unit_has_held_triggers(0x14);
  x012_unit_has_held_triggers(0x15);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x3d);
  x012_cost_fill(10,iVar1,dVar2,a3_00,in_pr,unaff_r14);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x9000;
  x012_cost_fill(0x28,iVar1,dVar2,a3_00,in_pr,unaff_r14);
  iVar1 = 0x80;
  x012_e19(0x3d,0x80,dVar2,a3_00);
  x012_cost_fill(10,iVar1,dVar2,a3_00,in_pr,unaff_r14);
  x012_unit_set_trigger_mask(0x15,0x14);
  iVar1 = 0x14;
  x012_unit_set_trigger_mask(0x3d,0x14);
  x012_cost_fill(10,iVar1,dVar2,a3_00,in_pr,unaff_r14);
  x012_e36(0x15,3);
  iVar1 = 3;
  x012_e36(0x3d,3);
  x012_unit_set_ai_mode(0x3d,iVar1);
  x012_cost_fill(10,iVar1,dVar2,a3_00,in_pr,unaff_r14);
  iVar1 = 0x80;
  x012_e19(0x15,0x80,dVar2,a3_00);
  x012_cost_fill(10,iVar1,dVar2,a3_00,in_pr,unaff_r14);
  iVar1 = 3;
  x012_e36(0x14,3);
  x012_unit_set_ai_mode(0x14,iVar1);
  x012_cost_fill(10,iVar1,dVar2,a3_00,in_pr,unaff_r14);
  x012_e36(0x15,3);
  iVar1 = 3;
  x012_e36(0x3d,3);
  x012_unit_set_ai_mode(0x3d,iVar1);
  x012_cost_fill(10,iVar1,dVar2,a3_00,in_pr,unaff_r14);
  x012_e36(0x15,2);
  x012_AI(0x15,0x4d00000,0x5500000,a3_00,in_pr);
  x012_unit_slot_flags(0x15);
  x012_e36(0x15,1);
  x012_ai_strategy_item(0x15,0x10000000,0x10000000,a3_00,in_pr);
  x012_unit_path_to_partial(0x3d,0x20000,0x10000,a3_00,in_pr,unaff_r14);
  x012_e36(0x3d,2);
  x012_AI(0x3d,0x4d00000,0x5500000,a3_00,in_pr);
  x012_unit_slot_flags(0x3d);
  x012_e36(0x3d,1);
  dVar2 = dVar3;
  x012_ai_strategy_item(0x3d,0x10000000,0x10000000,a3_00,in_pr);
  x012_cost_fill(10,dVar3,dVar2,a3_00,in_pr,unaff_r14);
  x012_e36(0x14,2);
  dVar3 = 0x5900000;
  x012_AI(0x14,0x5100000,0x5900000,a3_00,in_pr);
  x012_unit_slot_flags(0x14);
  x012_e36(0x14,1);
  dVar2 = 0x6061770;
  x012_path_dirs(0x14,0x6061770,dVar3,a3_00,in_pr,unaff_r14);
  x012_cost_fill(10,dVar2,dVar3,a3_00,in_pr,unaff_r14);
  s1st_sound_cmd(0x20c);
  return;
}

ORIG(0x060607BC) undefined4 f_060607BC(void)
{
  int iVar1;
  
  iVar1 = x002_get_unit_record(0x1b);
  *(undefined1 *)(iVar1 + 0x96) = 0;
  return 1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x007_bosses_down ((s32 (*)())0x06054614)
#define FUN_06070468 ((s32 (*)())0x06070468)
#undef f_0605E304
void f_0605E304(int param_1,int param_2);
undefined4 f_0605EBE0(void);
void f_0605EC80(undefined4 param_1,int param_2,int param_3,int param_4);
undefined4 f_0605ED08(void);
undefined4 f_0605F2E0(undefined4 param_1,undefined4 param_2,int param_3,int param_4);

ORIG(0x0605E304) void f_0605E304(int param_1,int param_2)
{
  int iVar1;
  int iVar2;
  dword dVar3;
  undefined2 *a3;
  int a3_00;
  dword dVar4;
  dword a2;
  int iVar5;
  dword a2_00;


  
  (*(volatile u32 *)0x06023B04) = 0x990;
  iVar1 = x012_occ_build(param_1,param_2);
  *(undefined1 *)(iVar1 + 0x5d) = 0;
  x012_ai_return_home_ex(0x3f00000,0xff3a0000,0x2700000,0);
  a3 = (*(s16 *volatile *)0x0603CA80);
  dVar4 = 0x10000000;
  (*(s16 *volatile *)0x0603CA80)[1] = 0x5000;
  *(*(u16 *volatile *)0x0603CA20) = *a3;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  x012_ai_strategy_item(0x3d,0x10000000,0x10000000,(int)a3);
  dVar3 = dVar4;
  x012_ai_strategy_item(0x15,0x10000000,0x10000000);
  iVar1 = x012_unit_path_to(0x1b);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x012_unit_path_to(0x3e);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x012_unit_path_to(0x3f);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x012_unit_path_to(0x40);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  x012_path_dirs(0x1b,0x606184c);
  iVar5 = -0x4000;
  x012_unit_slot_param(0x14, -0x4000);
  iVar2 = 0x104;
  a3_00 = 0;
  x012_occ_get(0,0x1680000, 0x104, 0x0);
  iVar1 = (*(volatile u32 *)0x06023AF4);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x012_cost_fill(0x28);
  x012_unit_path_to_partial(0x14,0x20000,0x10000);
  x012_e36(0x14,2);
  dVar3 = 0x2700000;
  x012_AI(0x14,0x3f00000,0x2700000);
  x012_unit_slot_flags(0x14);
  iVar1 = 1;
  x012_e36(0x14,1);
  x012_cost_fill(0x3c);
  iVar2 = 0x80;
  iVar1 = iVar2;
  x012_e19(0x1b,0x80);
  x012_cost_fill(10);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x14, 0x2);
  x012_cost_fill(10);
  x012_ai_strategy_item(0x3d,0x3f00000,0x2700000);
  x012_e36(0x3d,2);
  dVar3 = 0x2500000;
  x012_AI(0x3d,0x4100000,0x2500000);
  x012_unit_slot_flags(0x3d);
  x012_e36(0x3d,1);
  x012_ai_strategy_item(0x15,0x3f00000,0x2700000);
  x012_e36(0x15,2);
  x012_AI(0x15,0x3d00000,0x2500000);
  x012_unit_slot_flags(0x15);
  x012_e36(0x15,1);
  x012_unit_slot_param(0x14, -0x8000);
  x012_unit_slot_param(0x3d);
  iVar1 = 0x4000;
  x012_unit_slot_param(0x15, 0x4000);
  x012_cost_fill(10);
  x012_unit_slot_param(0x14);
  x012_unit_slot_param(0x3d, -0x8000);
  x012_unit_slot_param(0x15);
  x012_cost_fill(10);
  x012_unit_slot_param(0x14);
  x012_unit_slot_param(0x3d);
  iVar1 = -0x8000;
  x012_unit_slot_param(0x15, -0x8000);
  x012_cost_fill(10);
  x012_unit_slot_param(0x14, 0x0);
  x012_unit_slot_param(0x3d, 0x0);
  iVar1 = 0;
  x012_unit_slot_param(0x15, 0x0);
  x012_cost_fill(10);
  x012_unit_has_held_triggers(0x14);
  x012_unit_has_held_triggers(0x3d, 0x3);
  iVar1 = 3;
  x012_unit_has_held_triggers(0x15, 0x3);
  x012_cost_fill(10);
  iVar1 = x012_unit_path_to(0x1b);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  x012_unit_path_to_partial(0x1b,0x40000,0x20000);
  dVar4 = 0x2b00000;
  x012_AI(0x1b,0x3f00000,0x2b00000);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x1000;
  x012_unit_slot_flags(0x1b);
  dVar3 = 0x6061888;
  x012_path_dirs(0x1b,0x6061888);
  x012_ai_return_home(0x1b);
  iVar1 = iVar2;
  x012_e19(0x1b,0x80);
  x012_cost_fill(0x14);
  x012_unit_set_trigger_mask(0x14,0x15);
  iVar1 = 0x14;
  x012_unit_set_trigger_mask(0x15,0x14);
  x012_cost_fill(10);
  x012_unit_has_held_triggers(0x14, 0x1);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x15, 0x1);
  x012_cost_fill(10);
  x012_unit_slot_param(0x14, 0x0);
  iVar1 = 0;
  x012_unit_slot_param(0x15, 0x0);
  x012_cost_fill(10);
  iVar1 = 3;
  x012_e36(0x14,3);
  x012_unit_set_ai_mode(0x14);
  x012_cost_fill(10);
  iVar1 = iVar2;
  x012_e19(0x14,0x80);
  x012_cost_fill(10);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x1b, 0x2);
  x012_cost_fill(10);
  iVar1 = iVar2;
  x012_e19(0x1b,0x80);
  x012_cost_fill(10);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x15, 0x2);
  x012_cost_fill(10);
  iVar1 = iVar2;
  x012_e19(0x15,0x80);
  x012_cost_fill(0x14);
  iVar1 = 3;
  x012_e36(0x1b,3);
  x012_unit_set_ai_mode(0x1b);
  iVar1 = 1;
  x012_e36(0x1b,1);
  x012_cost_fill(10);
  iVar1 = iVar2;
  x012_e19(0x1b,0x80);
  x012_cost_fill(10);
  x012_unit_set_trigger_mask(0x14,0x3d);
  iVar1 = 0x14;
  x012_unit_set_trigger_mask(0x3d,0x14);
  x012_cost_fill(10);
  iVar1 = 3;
  x012_e36(0x14,3);
  x012_unit_set_ai_mode(0x14);
  iVar1 = 3;
  x012_e36(0x3d,3);
  x012_unit_set_ai_mode(0x3d);
  x012_cost_fill(10);
  x012_unit_set_trigger_mask(0x3d,0x1b);
  iVar1 = 0x1b;
  x012_unit_set_trigger_mask(0x14,0x1b);
  x012_cost_fill(10);
  iVar1 = iVar2;
  x012_e19(0x3d,0x80);
  x012_cost_fill(10);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x1b, 0x2);
  x012_cost_fill(10);
  iVar1 = iVar2;
  x012_e19(0x1b,0x80);
  x012_cost_fill(10);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x14, 0x2);
  x012_cost_fill(10);
  iVar1 = iVar2;
  x012_e19(0x14,0x80);
  x012_cost_fill(10);
  iVar1 = 3;
  x012_e36(0x1b,3);
  x012_unit_set_ai_mode(0x1b);
  iVar1 = 1;
  x012_e36(0x1b,1);
  x012_cost_fill(10);
  x012_unit_set_trigger_mask(0x15,0x3d);
  iVar1 = 0x15;
  x012_unit_set_trigger_mask(0x3d,0x15);
  x012_cost_fill(10);
  x012_unit_set_trigger_mask(0x15,0x1b);
  iVar1 = 0x1b;
  x012_unit_set_trigger_mask(0x3d,0x1b);
  x012_cost_fill(10);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x15, 0x2);
  x012_cost_fill(10);
  iVar1 = iVar2;
  x012_e19(0x15,0x80);
  x012_cost_fill(10);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x1b, 0x2);
  x012_cost_fill(10);
  iVar1 = iVar2;
  x012_e19(0x1b,0x80);
  x012_cost_fill(10);
  x012_unit_set_trigger_mask(0x14,0x3d);
  iVar1 = 0x14;
  x012_unit_set_trigger_mask(0x3d,0x14);
  x012_cost_fill(10);
  x012_unit_set_trigger_mask(0x14,0x1b);
  iVar1 = 0x1b;
  x012_unit_set_trigger_mask(0x3d,0x1b);
  x012_cost_fill(10);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x3d, 0x2);
  x012_cost_fill(10);
  iVar1 = iVar2;
  x012_e19(0x3d,0x80);
  x012_cost_fill(10);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x14, 0x2);
  x012_cost_fill(10);
  iVar1 = iVar2;
  x012_e19(0x14,0x80);
  x012_cost_fill(10);
  iVar1 = 4;
  x012_e36(0x1b,4);
  x012_unit_set_ai_mode(0x1b);
  iVar1 = 1;
  x012_e36(0x1b,1);
  x012_cost_fill(10);
  iVar1 = iVar2;
  x012_e19(0x1b,0x80);
  x012_cost_fill(10);
  x012_unit_set_trigger_mask(0x14,0x15);
  iVar1 = 0x14;
  x012_unit_set_trigger_mask(0x15,0x14);
  x012_cost_fill(10);
  iVar1 = 3;
  x012_e36(0x15,3);
  x012_unit_set_ai_mode(0x15);
  x012_cost_fill(10);
  x012_unit_set_trigger_mask(0x14,0x1b);
  iVar1 = 0x1b;
  x012_unit_set_trigger_mask(0x15,0x1b);
  x012_cost_fill(10);
  iVar1 = 4;
  x012_e36(0x15,4);
  x012_unit_set_ai_mode(0x15);
  x012_cost_fill(10);
  iVar1 = iVar2;
  x012_e19(0x15,0x80);
  x012_cost_fill(10);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x1b, 0x2);
  x012_cost_fill(10);
  iVar1 = iVar2;
  x012_e19(0x1b,0x80);
  x012_cost_fill(10);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x3d, 0x2);
  x012_cost_fill(10);
  iVar1 = 3;
  x012_e36(0x3d,3);
  x012_unit_set_ai_mode(0x3d);
  x012_cost_fill(10);
  iVar1 = iVar2;
  x012_e19(0x3d,0x80);
  x012_cost_fill(10);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x1b, 0x2);
  x012_cost_fill(10);
  iVar1 = 4;
  x012_e36(0x1b,4);
  x012_unit_set_ai_mode(0x1b);
  iVar1 = 1;
  x012_e36(0x1b,1);
  x012_cost_fill(10);
  iVar1 = iVar2;
  x012_e19(0x1b,0x80);
  x012_cost_fill(0x14);
  x012_unit_set_trigger_mask(0x14,0x15);
  iVar1 = 0x14;
  x012_unit_set_trigger_mask(0x15,0x14);
  x012_cost_fill(0x14);
  iVar1 = 3;
  x012_e36(0x15,3);
  x012_unit_set_ai_mode(0x15);
  x012_cost_fill(10);
  x012_unit_set_trigger_mask(0x14,0x3d);
  iVar1 = 0x14;
  x012_unit_set_trigger_mask(0x3d,0x14);
  x012_cost_fill(10);
  iVar1 = 3;
  x012_e36(0x3d,3);
  x012_unit_set_ai_mode(0x3d);
  x012_cost_fill(10);
  x012_unit_set_trigger_mask(0x14,0x1b);
  x012_unit_set_trigger_mask(0x15,0x1b);
  iVar1 = 0x1b;
  x012_unit_set_trigger_mask(0x3d,0x1b);
  x012_cost_fill(10);
  iVar1 = 3;
  x012_e36(0x14,3);
  x012_unit_set_ai_mode(0x14);
  x012_cost_fill(10);
  iVar1 = 1;
  x012_map_terrain(0x1b,1);
  x012_cost_fill(10);
  iVar1 = 4;
  x012_e36(0x15,4);
  x012_unit_set_ai_mode(0x15);
  x012_cost_fill(10);
  iVar1 = iVar2;
  x012_e19(0x15,0x80);
  x012_cost_fill(10);
  x012_e36(0x14,3);
  iVar1 = 3;
  x012_e36(0x3d,3);
  x012_cost_fill(0x28);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x1b, 0x2);
  x012_cost_fill(10);
  iVar1 = iVar2;
  x012_e19(0x1b,0x80);
  x012_cost_fill(10);
  x012_unit_set_trigger_mask(0x15,0x3d);
  iVar1 = 0x15;
  x012_unit_set_trigger_mask(0x3d,0x15);
  x012_cost_fill(10);
  x012_unit_set_trigger_mask(0x15,0x1b);
  iVar1 = 0x1b;
  x012_unit_set_trigger_mask(0x3d,0x1b);
  x012_cost_fill(10);
  iVar1 = 3;
  x012_e36(0x3d,3);
  x012_unit_set_ai_mode(0x3d);
  x012_cost_fill(10);
  iVar1 = iVar2;
  x012_e19(0x3d,0x80);
  x012_cost_fill(10);
  iVar1 = 3;
  x012_e36(0x1b,3);
  x012_unit_set_ai_mode(0x1b);
  iVar1 = 1;
  x012_e36(0x1b,1);
  x012_cost_fill(10);
  iVar1 = 0;
  x012_unit_slot_param(0x1b, 0x0);
  x012_cost_fill(10);
  iVar1 = x012_unit_path_to(0x3e);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  x012_unit_slot_param(0x3e, -0x8000);
  x012_unit_slot_param(0x3f, -0x8000);
  iVar1 = -0x8000;
  x012_unit_slot_param(0x40, -0x8000);
  s1st_sound_cmd(0x18);
  x012_cost_fill(10);
  x012_occ_get(0,0x1680000, 0xc8, 0x0);
  a2_00 = 0x4500000;
  dVar4 = 0xff380000;
  a2 = 0x4300000;
  iVar5 = 1;
  dVar3 = a2_00;
  x012_ai_return_home_ex(0x4300000,0xff380000,0x4500000,1);
  x012_occ_clear();
  x012_cost_fill(0x3c);
  x012_e36(0x3e,2);
  dVar3 = a2;
  x012_AI(0x3e,0x4100000,0x4300000);
  x012_unit_slot_flags(0x3e);
  x012_e36(0x3e,1);
  iVar1 = -0x8000;
  x012_unit_slot_param(0x3e, -0x8000);
  x012_cost_fill(10);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x3e, 0x2);
  x012_cost_fill(10);
  iVar1 = iVar2;
  x012_e19(0x3e,0x80);
  x012_cost_fill(10);
  iVar1 = x012_unit_path_to(0x3f);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  x012_e36(0x3f,2);
  x012_AI(0x3f,0x4300000,0x4500000);
  x012_unit_slot_flags(0x3f);
  x012_e36(0x3f,1);
  iVar1 = -0x8000;
  x012_unit_slot_param(0x3f, -0x8000);
  x012_cost_fill(10);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x3f, 0x2);
  x012_cost_fill(10);
  iVar1 = iVar2;
  x012_e19(0x3f,0x80);
  x012_cost_fill(10);
  iVar1 = x012_unit_path_to(0x40);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  x012_e36(0x40,2);
  x012_AI(0x40,0x4500000,0x4300000);
  x012_unit_slot_flags(0x40);
  x012_e36(0x40,1);
  iVar1 = -0x8000;
  x012_unit_slot_param(0x40, -0x8000);
  x012_cost_fill(10);
  iVar1 = 4;
  x012_e36(0x40,4);
  x012_unit_set_ai_mode(0x40);
  x012_cost_fill(10);
  iVar1 = iVar2;
  x012_e19(0x40,0x80);
  x012_cost_fill(10);
  iVar1 = 3;
  x012_e36(0x3e,3);
  x012_unit_set_ai_mode(0x3e);
  x012_cost_fill(10);
  iVar1 = iVar2;
  x012_e19(0x3e,0x80);
  x012_cost_fill(10);
  iVar1 = iVar2;
  x012_e19(0x15,0x80);
  x012_cost_fill(10);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x3f, 0x2);
  x012_cost_fill(10);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x3f, 0x2);
  x012_cost_fill(10);
  iVar1 = iVar2;
  x012_e19(0x3f,0x80);
  x012_cost_fill(10);
  x012_e19(0x3d,0x80);
  x012_cost_fill(10);
  x002_flag_set(0x812);
  s1st_sound_cmd(0xf0);
  x012_cost_fill(0x1e);
  x002_play_scene_music();
  return;
}

ORIG(0x0605EBE0) undefined4 f_0605EBE0(void)
{
  char cVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  
  iVar5 = 0;
  iVar4 = 0x80;
  do {
    iVar2 = x002_get_unit_record(iVar4);
    if (((*(byte *)(iVar2 + 0x98) != 0) && (*(byte *)(iVar2 + 0x98) < 0x80)) &&
       (0 < *(short *)(iVar2 + 0x82))) {
      cVar1 = *(char *)(iVar2 + 0x97);
      if ((((cVar1 != '\0') && (cVar1 != '\x03')) &&
          ((cVar1 != '\a' && ((cVar1 != '\b' && (cVar1 != '\t')))))) &&
         (uVar3 = x012_unit_slot_flags((s16)((int)(short)iVar4)), (uVar3 & 0x40) == 0)) {
        iVar5 = iVar5 + 1;
      }
    }
    iVar4 = iVar4 + 1;
  } while (iVar4 < 0xbc);
  iVar4 = x007_bosses_down();
  if (iVar4 == 1) {
    ((s32 (*)())f_0605EC80)();
  }
  if (iVar5 == 0) {
    x002_prefetch_exit(1);
  }
  return 0;
}

ORIG(0x0605EC80) void f_0605EC80(undefined4 param_1,int param_2,int param_3,int param_4)
{
  int iVar1;


  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x9ac;
  x012_unit_path_to_partial
            ((u8)((uint)*(byte *)((*(volatile u32 *)0x0602A054) + 0x102)));
  iVar1 = 1;
  x012_ai_strategy_magic(0x80,1);
  x012_occ_clear();
  x012_cost_fill(0x14);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x80, 0x2);
  x012_cost_fill(10);
  x012_e19(0x80,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605ED08) undefined4 f_0605ED08(void)
{
  u32 pipe_frame[6];   /* the stack locals at Ghidra's offsets */
  
  (*(undefined2 *)((u8 *)pipe_frame + 0x0)) = 0x14;
  (*(undefined2 *)((u8 *)pipe_frame + 0x2)) = 1;
  (*(undefined2 *)((u8 *)pipe_frame + 0x4)) = 0x15;
  (*(undefined2 *)((u8 *)pipe_frame + 0x6)) = 1;
  (*(undefined2 *)((u8 *)pipe_frame + 0x8)) = 0xffff;
  (*(code *)0x2431210)(0x173,0);
  s1st_fade_to_black(0x73,0x1e);
  s1st_fade_wait();
  x002_cutscene_begin();
  FUN_06070468();
  x012_range_from_cost((int)&(*(undefined2 *)((u8 *)pipe_frame + 0x0)),0x2d0000);
  x012_battle_deploy(0x6061a04);
  ((s32 (*)())f_0605EDA4)();
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605F2E0) undefined4 f_0605F2E0(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x9c1;
  x012_e19(0x3c,0x80);
  x002_cutscene_end();
  return 0;
}

