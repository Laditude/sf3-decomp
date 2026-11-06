/* X1BTL107.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_callbacks_reset ((s32 (*)())0x06010BA8)
#define s1st_dsp_release ((s32 (*)())0x060150F0)
#define s1st_hook_reset ((s32 (*)())0x06010708)
#define s1st_task_off ((s32 (*)())0x060150CC)
#define x007_map_reset ((s32 (*)())0x060545CC)
#define x007_object_id_alloc ((s32 (*)())0x06054530)
#define x007_statics_place ((s32 (*)())0x06054518)
#define x007_unit_vanish ((s32 (*)())0x060545C0)
#define FUN_06070468 ((s32 (*)())0x06070468)
#define f_0605E258 ((s32 (*)())0x0605E258)
#define f_0605E2FC ((s32 (*)())0x0605E2FC)
#define f_0605E37C ((s32 (*)())0x0605E37C)
#define f_0605E4B0 ((s32 (*)())0x0605E4B0)
#define f_0605E5F8 ((s32 (*)())0x0605E5F8)
#define f_0605F678 ((s32 (*)())0x0605F678)
#define f_060605F4 ((s32 (*)())0x060605F4)
#define f_0606066C ((s32 (*)())0x0606066C)
#define f_06060AE4 ((s32 (*)())0x06060AE4)
int f_0605E5C0(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
void f_0605E670(int param_1,undefined4 param_2,undefined4 param_3,int param_4);
void f_0605E8BC(void);
void f_0605E8F4(void);
undefined4 f_0605E92C(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
undefined4 f_0605F0A4(int param_1);
undefined4 f_0605F1A8(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
undefined4 f_0605F580(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
int f_0605F5B8(uint param_1,undefined4 param_2,int param_3,int param_4);
void f_0605F624(void);
void f_0605F6AC(int param_1,int param_2);
void f_0605F6E8(void);

ORIG(0x0605E5C0) int f_0605E5C0(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x9aa;
  x012_e19(-1,0x80,param_3,param_4);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E670) void f_0605E670(int param_1,undefined4 param_2,undefined4 param_3,int param_4)
{
  u32 pipe_frame[13];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  int iVar3;
  undefined1 *a1;
  dword a1_00;
  undefined1 *a2;
  dword dVar4;
  dword dVar5;
  int iVar6;
  
  a1 = &(*(u8 *)((u8 *)pipe_frame + 0x0));
  iVar1 = x007_object_id_alloc();
  x002_cutscene_begin();
  a2 = &(*(u8 *)((u8 *)pipe_frame + 0x4));
  iVar2 = f_0605E5F8(0x1d7);
  if (iVar2 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9ab;
    s1st_load_wait();
    x012_e19(-1,0x80,(int)a2,param_4);
  }
  else {
    s1st_sound_cmd(0x232);
    x012_list_adjacent(0x3c,(int)a1,(int)a2,param_4);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xe000;
    x003_msg_arg_set(param_1,1);
    (*(volatile u32 *)0x06023B04) = 0x9a7;
    s1st_load_wait();
    x012_e19(-1,0x80,(int)a2,param_4);
    iVar2 = iVar1;
    x007_statics_place(0x6060c54,iVar1);
    x012_cost_fill(5,iVar2,(int)a2,param_4,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
    dVar5 = 0x607024c;
    x012_ai_strategy_magic(iVar1,1,(int)a2,0x607024c,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
    dVar4 = 0x4b00000;
    x012_AI(iVar1,0x3f00000,0x4b00000,dVar5,(*(int *)((u8 *)pipe_frame + 0x0)));
    iVar2 = 3;
    x012_ai_approach_attack(iVar1,3,dVar4,dVar5,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
    x012_unit_slot_flags(iVar1);
    x012_cost_fill(5,iVar2,dVar4,dVar5,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
    x012_e19(iVar1,0x80,dVar4,dVar5);
    x012_unit_path_to_partial(iVar1,0x30000,0x10000,dVar5,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
    dVar4 = 0x4900000;
    x012_AI(iVar1,0x4100000,0x4900000,dVar5,(*(int *)((u8 *)pipe_frame + 0x0)));
    iVar2 = 3;
    x012_ai_approach_attack(iVar1,3,dVar4,dVar5,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
    x012_unit_slot_flags(iVar1);
    x012_cost_fill(5,iVar2,dVar4,dVar5,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
    dVar4 = 0x4700000;
    x012_AI(iVar1,0x4100000,0x4700000,dVar5,(*(int *)((u8 *)pipe_frame + 0x0)));
    iVar2 = 3;
    x012_ai_approach_attack(iVar1,3,dVar4,dVar5,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
    x012_unit_slot_flags(iVar1);
    x012_cost_fill(5,iVar2,dVar4,dVar5,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
    dVar5 = 0x607024c;
    x012_ai_strategy_magic(param_1,1,dVar4,0x607024c,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
    dVar4 = 0x4500000;
    x012_AI(iVar1,0x4300000,0x4500000,dVar5,(*(int *)((u8 *)pipe_frame + 0x0)));
    iVar2 = 3;
    x012_ai_approach_attack(iVar1,3,dVar4,dVar5,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
    iVar6 = 0;
    x012_occ_clear();
    x002_flag_set(0x452);
    x002_flag_set(0x301);
    x012_unit_slot_flags(iVar1);
    x012_cost_fill(10,iVar2,dVar4,dVar5,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
    do {
      iVar3 = x012_unit_path_to(iVar1,iVar2,dVar4,dVar5,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
      *(int *)(iVar3 + 0x1c) = *(int *)(iVar3 + 0x1c) + -0x1000;
      iVar3 = x012_unit_path_to(iVar1,iVar2,dVar4,dVar5,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
      *(int *)(iVar3 + 0x20) = *(int *)(iVar3 + 0x20) + -0x1000;
      iVar3 = x012_unit_path_to(iVar1,iVar2,dVar4,dVar5,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
      *(int *)(iVar3 + 0x24) = *(int *)(iVar3 + 0x24) + -0x1000;
      iVar3 = x012_unit_path_to(iVar1,iVar2,dVar4,dVar5,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
      *(short *)(iVar3 + 6) = *(short *)(iVar3 + 6) + 0xe000;
      s1st_wait_frames(1);
      iVar6 = iVar6 + 1;
    } while (iVar6 < 8);
    a1_00 = 0x10000000;
    dVar4 = a1_00;
    x012_ai_strategy_item(iVar1,0x10000000,0x10000000,dVar5,(*(int *)((u8 *)pipe_frame + 0x0)));
    x012_cost_fill(0x28,a1_00,dVar4,dVar5,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
    (*(volatile u32 *)0x06023B04) = 0x9a5;
    iVar1 = 0x80;
    x012_e19(0x3c,0x80,dVar4,dVar5);
    x002_flag_set(0x22d);
    x012_cost_fill(5,iVar1,dVar4,dVar5,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
    ((s32 (*)())f_0605F624)(0);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605E8BC) void f_0605E8BC(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_060605F4(0x54,0x6060be4);
  f_0606066C(0x54);
  iVar1 = x002_cutscene_end();
  return;
}

ORIG(0x0605E8F4) void f_0605E8F4(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_060605F4(0x54,0x6060c08);
  f_0606066C(0x54);
  iVar1 = x002_cutscene_end();
  return;
}

ORIG(0x0605E92C) undefined4 f_0605E92C(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  dword dVar2;
  dword dVar3;
  undefined2 *a3;
  int iVar4;
  int a1;
  int unaff_r14;
  int in_pr;
  
  iVar1 = x002_flag_test(0x450);
  if (iVar1 == 0) {
    x007_map_reset();
    dVar3 = 0x2d0000;
    x012_range_from_cost(0x6060e74,0x2d0000);
    dVar2 = 0x6060cc4;
    x022_cutscene_start(0x06060CC4);
    (*(volatile u32 *)0x06023B04) = 0x985;
    iVar1 = x012_occ_build(dVar2,dVar3);
    *(undefined1 *)(iVar1 + 0x5d) = 0;
    x012_ai_follow_order(0x60000,0x30000,param_3,param_4,in_pr);
    dVar2 = 0x2b00000;
    x012_ai_return_home_ex(0x3300000,0xff240000,0x2b00000,0,in_pr,unaff_r14);
    a3 = (*(s16 *volatile *)0x0603CA80);
    (*(s16 *volatile *)0x0603CA80)[1] = 0x8000;
    *(*(u16 *volatile *)0x0603CA20) = *a3;
    (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
    iVar1 = (*(volatile u32 *)0x06023AF4);
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    x012_cost_fill(0x14,iVar1,dVar2,(int)a3,in_pr,unaff_r14);
    x012_unit_path_to_partial(0,0x40000,0x20000,(int)a3,in_pr,unaff_r14);
    x012_e36(0,2);
    dVar3 = 0x2900000;
    dVar2 = 0x3700000;
    x012_AI(0,0x3700000,0x2900000,(int)a3,in_pr);
    x012_cost_fill(0x14,dVar2,dVar3,(int)a3,in_pr,unaff_r14);
    (*(s16 *volatile *)0x0603CA80)[1] = 0x4000;
    x012_e36(0,2);
    x012_AI(0,0x3700000,0x2900000,(int)a3,in_pr);
    x012_unit_slot_flags(0);
    x012_e36(0,1);
    x012_ai_strategy_item(0x3d,0x3700000,0x2900000,(int)a3,in_pr);
    x012_ai_strategy_item(1,0x3700000,0x2900000,(int)a3,in_pr);
    x012_ai_strategy_item(2,0x3700000,0x2900000,(int)a3,in_pr);
    x012_ai_strategy_item(3,0x3700000,0x2900000,(int)a3,in_pr);
    x012_e36(0x3d,2);
    x012_AI(0x3d,0x3500000,0x2700000,(int)a3,in_pr);
    x012_e36(1,2);
    x012_AI(1,0x3500000,0x2b00000,(int)a3,in_pr);
    x012_e36(2,2);
    x012_AI(2,0x3300000,0x2700000,(int)a3,in_pr);
    x012_e36(3,2);
    dVar2 = 0x2b00000;
    x012_AI(3,0x3300000,0x2b00000,(int)a3,in_pr);
    x012_unit_slot_flags(3);
    x012_e36(3,1);
    x012_e36(0x3d,1);
    x012_e36(1,1);
    x012_e36(2,1);
    x012_e36(3,1);
    x012_unit_slot_param(0);
    x012_unit_slot_param(0x3d);
    iVar1 = -0x8000;
    x012_unit_slot_param(1);
    x012_unit_slot_param(2);
    x012_unit_slot_param(3);
    x012_cost_fill(10,iVar1,dVar2,(int)a3,in_pr,unaff_r14);
    a1 = 0x80;
    iVar1 = a1;
    x012_e19(1,0x80,dVar2,(int)a3);
    x012_cost_fill(10,iVar1,dVar2,(int)a3,in_pr,unaff_r14);
    iVar1 = -0x1000;
    x012_unit_slot_param(2);
    x012_cost_fill(10,iVar1,dVar2,(int)a3,in_pr,unaff_r14);
    iVar1 = 0;
    x012_unit_slot_param(2);
    x012_cost_fill(5,iVar1,dVar2,(int)a3,in_pr,unaff_r14);
    iVar1 = a1;
    x012_e19(2,0x80,dVar2,(int)a3);
    x012_cost_fill(10,iVar1,dVar2,(int)a3,in_pr,unaff_r14);
    iVar1 = a1;
    x012_e19(-1,0x80,dVar2,(int)a3);
    x012_cost_fill(10,iVar1,dVar2,(int)a3,in_pr,unaff_r14);
    dVar2 = 0x1f00000;
    x012_ai_strategy_item(7,0x2b00000,0x1f00000,(int)a3,in_pr);
    (*(s16 *volatile *)0x0603CA80)[1] = 0x9000;
    x012_occ_clear();
    iVar1 = 2;
    x012_unit_has_held_triggers(1);
    x012_cost_fill(10,iVar1,dVar2,(int)a3,in_pr,unaff_r14);
    iVar1 = a1;
    x012_e19(1,0x80,dVar2,(int)a3);
    x012_cost_fill(10,iVar1,dVar2,(int)a3,in_pr,unaff_r14);
    iVar1 = 1;
    x012_unit_has_held_triggers(3);
    x012_cost_fill(10,iVar1,dVar2,(int)a3,in_pr,unaff_r14);
    iVar1 = a1;
    x012_e19(3,0x80,dVar2,(int)a3);
    x012_cost_fill(10,iVar1,dVar2,(int)a3,in_pr,unaff_r14);
    x012_unit_path_to_partial(7,0x30000,0x10000,(int)a3,in_pr,unaff_r14);
    x012_e36(7,2);
    dVar3 = 0x3100000;
    dVar2 = dVar3;
    x012_AI(7,0x2f00000,0x3100000,(int)a3,in_pr);
    x012_unit_set_trigger_mask(0,7);
    x012_unit_set_trigger_mask(0x3d,7);
    x012_unit_set_trigger_mask(1,7);
    x012_unit_set_trigger_mask(2,7);
    x012_unit_set_trigger_mask(3,7);
    x012_unit_set_trigger_mask(0,7);
    x012_unit_set_trigger_mask(0x3d,7);
    x012_unit_set_trigger_mask(1,7);
    x012_unit_set_trigger_mask(2,7);
    iVar1 = 7;
    x012_unit_set_trigger_mask(3,7);
    x012_cost_fill(0x20,iVar1,dVar2,(int)a3,in_pr,unaff_r14);
    (*(s16 *volatile *)0x0603CA80)[1] = 0xd000;
    x012_occ_clear();
    x012_e36(7,2);
    x012_AI(7,0x2f00000,0x3100000,(int)a3,in_pr);
    x012_unit_slot_flags(7);
    x012_e36(7,1);
    x012_unit_set_trigger_mask(0,7);
    x012_unit_set_trigger_mask(0x3d,7);
    x012_unit_set_trigger_mask(1,7);
    x012_unit_set_trigger_mask(2,7);
    x012_unit_set_trigger_mask(3,7);
    iVar1 = a1;
    x012_e19(1,0x80,dVar3,(int)a3);
    x012_cost_fill(10,iVar1,dVar3,(int)a3,in_pr,unaff_r14);
    iVar1 = 0;
    x012_unit_set_trigger_mask(7,0);
    x012_cost_fill(10,iVar1,dVar3,(int)a3,in_pr,unaff_r14);
    iVar1 = 1;
    x012_unit_has_held_triggers(7);
    x012_cost_fill(10,iVar1,dVar3,(int)a3,in_pr,unaff_r14);
    iVar1 = a1;
    x012_e19(7,0x80,dVar3,(int)a3);
    x012_cost_fill(10,iVar1,dVar3,(int)a3,in_pr,unaff_r14);
    iVar1 = 3;
    x012_e36(0x3d,3);
    x012_unit_set_ai_mode(0x3d,iVar1);
    iVar1 = a1;
    x012_e19(0x3d,0x80,dVar3,(int)a3);
    x012_cost_fill(10,iVar1,dVar3,(int)a3,in_pr,unaff_r14);
    iVar1 = a1;
    x012_e19(7,0x80,dVar3,(int)a3);
    x012_cost_fill(10,iVar1,dVar3,(int)a3,in_pr,unaff_r14);
    iVar1 = a1;
    x012_e19(0x3d,0x80,dVar3,(int)a3);
    x012_cost_fill(10,iVar1,dVar3,(int)a3,in_pr,unaff_r14);
    iVar1 = 2;
    x012_unit_has_held_triggers(7);
    x012_cost_fill(10,iVar1,dVar3,(int)a3,in_pr,unaff_r14);
    iVar1 = a1;
    x012_e19(7,0x80,dVar3,(int)a3);
    x012_cost_fill(10,iVar1,dVar3,(int)a3,in_pr,unaff_r14);
    iVar1 = a1;
    x012_e19(0x3d,0x80,dVar3,(int)a3);
    x012_cost_fill(10,iVar1,dVar3,(int)a3,in_pr,unaff_r14);
    x012_unit_set_trigger_mask(0,1);
    iVar1 = 0;
    x012_unit_set_trigger_mask(1,0);
    x012_cost_fill(10,iVar1,dVar3,(int)a3,in_pr,unaff_r14);
    iVar1 = a1;
    x012_e19(0,0x80,dVar3,(int)a3);
    x012_cost_fill(10,iVar1,dVar3,(int)a3,in_pr,unaff_r14);
    iVar1 = 0x3d;
    x012_unit_set_trigger_mask(1,0x3d);
    x012_cost_fill(10,iVar1,dVar3,(int)a3,in_pr,unaff_r14);
    iVar1 = a1;
    x012_e19(1,0x80,dVar3,(int)a3);
    x012_cost_fill(10,iVar1,dVar3,(int)a3,in_pr,unaff_r14);
    iVar1 = 0x3000;
    x012_unit_slot_param(7);
    x012_cost_fill(5,iVar1,dVar3,(int)a3,in_pr,unaff_r14);
    iVar1 = a1;
    x012_e19(7,0x80,dVar3,(int)a3);
    x012_cost_fill(10,iVar1,dVar3,(int)a3,in_pr,unaff_r14);
    x012_unit_set_trigger_mask(0,0x3e);
    x012_unit_set_trigger_mask(0x3d,0x3e);
    x012_unit_set_trigger_mask(1,0x3e);
    x012_unit_set_trigger_mask(2,0x3e);
    x012_unit_set_trigger_mask(3,0x3e);
    x012_ai_follow_order(0xe0000,0x70000,dVar3,(int)a3,in_pr);
    dVar3 = 0x4700000;
    dVar2 = 0xff240000;
    iVar4 = 1;
    x012_ai_return_home_ex(0x4d00000,0xff240000,0x4700000,1,in_pr,unaff_r14);
    (*(s16 *volatile *)0x0603CA80)[1] = 0x3000;
    x012_occ_clear();
    x012_cost_fill(0x20,dVar2,dVar3,iVar4,in_pr,unaff_r14);
    iVar1 = 0;
    x012_unit_set_trigger_mask(0x3e,0);
    x012_cost_fill(5,iVar1,dVar3,iVar4,in_pr,unaff_r14);
    iVar1 = 1;
    x012_unit_has_held_triggers(0x3e);
    x012_cost_fill(10,iVar1,dVar3,iVar4,in_pr,unaff_r14);
    iVar1 = a1;
    x012_e19(0x3e,0x80,dVar3,iVar4);
    x012_cost_fill(10,iVar1,dVar3,iVar4,in_pr,unaff_r14);
    iVar1 = a1;
    x012_e19(7,0x80,dVar3,iVar4);
    x012_cost_fill(10,iVar1,dVar3,iVar4,in_pr,unaff_r14);
    iVar1 = 2;
    x012_unit_has_held_triggers(0x3e);
    x012_cost_fill(10,iVar1,dVar3,iVar4,in_pr,unaff_r14);
    iVar1 = a1;
    x012_e19(0x3e,0x80,dVar3,iVar4);
    x012_cost_fill(10,iVar1,dVar3,iVar4,in_pr,unaff_r14);
    dVar3 = 0x2b00000;
    dVar2 = 0xff240000;
    iVar4 = 1;
    x012_ai_return_home_ex(0x3300000,0xff240000,0x2b00000,1,in_pr,unaff_r14);
    (*(s16 *volatile *)0x0603CA80)[1] = 0x4000;
    x012_occ_clear();
    x012_cost_fill(0x20,dVar2,dVar3,iVar4,in_pr,unaff_r14);
    iVar1 = 7;
    x012_unit_set_trigger_mask(0x3d,7);
    x012_cost_fill(10,iVar1,dVar3,iVar4,in_pr,unaff_r14);
    iVar1 = 3;
    x012_e36(0x3d,3);
    x012_unit_set_ai_mode(0x3d,iVar1);
    iVar1 = a1;
    x012_e19(0x3d,0x80,dVar3,iVar4);
    x012_cost_fill(10,iVar1,dVar3,iVar4,in_pr,unaff_r14);
    iVar1 = 0x3d;
    x012_unit_set_trigger_mask(7,0x3d);
    x012_cost_fill(10,iVar1,dVar3,iVar4,in_pr,unaff_r14);
    iVar1 = 1;
    x012_unit_has_held_triggers(7);
    x012_cost_fill(10,iVar1,dVar3,iVar4,in_pr,unaff_r14);
    iVar1 = a1;
    x012_e19(7,0x80,dVar3,iVar4);
    x012_cost_fill(10,iVar1,dVar3,iVar4,in_pr,unaff_r14);
    iVar1 = a1;
    x012_e19(0x3d,0x80,dVar3,iVar4);
    x012_cost_fill(10,iVar1,dVar3,iVar4,in_pr,unaff_r14);
    x012_unit_set_trigger_mask(0,1);
    iVar1 = 0;
    x012_unit_set_trigger_mask(1,0);
    x012_cost_fill(10,iVar1,dVar3,iVar4,in_pr,unaff_r14);
    iVar1 = a1;
    x012_e19(0,0x80,dVar3,iVar4);
    x012_cost_fill(10,iVar1,dVar3,iVar4,in_pr,unaff_r14);
    iVar1 = 0x3e;
    x012_unit_set_trigger_mask(2,0x3e);
    x012_cost_fill(10,iVar1,dVar3,iVar4,in_pr,unaff_r14);
    iVar1 = 2;
    x012_unit_has_held_triggers(2);
    x012_cost_fill(10,iVar1,dVar3,iVar4,in_pr,unaff_r14);
    iVar1 = a1;
    x012_e19(2,0x80,dVar3,iVar4);
    x012_cost_fill(10,iVar1,dVar3,iVar4,in_pr,unaff_r14);
    x012_unit_set_trigger_mask(0,0x3e);
    x012_unit_set_trigger_mask(1,0x3e);
    x012_unit_set_trigger_mask(0x3d,0x3e);
    iVar1 = 0x3e;
    x012_unit_set_trigger_mask(3,0x3e);
    x012_cost_fill(10,iVar1,dVar3,iVar4,in_pr,unaff_r14);
    iVar1 = 3;
    x012_e36(0x3d,3);
    x012_unit_set_ai_mode(0x3d,iVar1);
    iVar1 = a1;
    x012_e19(0x3d,0x80,dVar3,iVar4);
    x012_cost_fill(10,iVar1,dVar3,iVar4,in_pr,unaff_r14);
    iVar1 = 7;
    x012_unit_set_trigger_mask(0x3d,7);
    x012_cost_fill(10,iVar1,dVar3,iVar4,in_pr,unaff_r14);
    iVar1 = a1;
    x012_e19(0x3d,0x80,dVar3,iVar4);
    x012_cost_fill(10,iVar1,dVar3,iVar4,in_pr,unaff_r14);
    x012_unit_set_trigger_mask(0,7);
    x012_unit_set_trigger_mask(1,7);
    x012_unit_set_trigger_mask(2,7);
    iVar1 = 7;
    x012_unit_set_trigger_mask(3,7);
    x012_cost_fill(10,iVar1,dVar3,iVar4,in_pr,unaff_r14);
    x012_e19(7,0x80,dVar3,iVar4);
    x012_cost_fill(10,a1,dVar3,iVar4,in_pr,unaff_r14);
    (*(code *)0x27180e0)(7,1);
    iVar1 = x002_get_unit_record(7);
    *(undefined1 *)(iVar1 + 0x96) = 0;
    x002_flag_set(0x450);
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

ORIG(0x0605F0A4) undefined4 f_0605F0A4(int param_1)
{
  int iVar1;
  int iVar2;
  undefined1 uVar3;
  
  f_06060AE4();
  iVar1 = f_0605E258(param_1);
  if ((iVar1 != 0) && (iVar2 = x002_flag_test(0x22d), iVar2 != 0)) {
    if (iVar1 == 3) {
      f_0605E8BC();
    }
    uVar3 = 4;
    if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x04') {
      uVar3 = *(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x102);
    }
    iVar2 = x012_unit_move_to_group(param_1,(int)uVar3,iVar1);
    x007_unit_vanish(param_1);
    if (iVar2 == 0) {
      iVar2 = x002_get_unit_record(param_1);
      *(undefined2 *)(iVar2 + 0x82) = 0;
      *(undefined1 *)(iVar2 + 0x99) = 0;
    }
    if (iVar1 == 3) {
      f_0605E8F4();
    }
  }
  s1st_debug_print(0x605f098,0,9);
  iVar1 = f_0605E2FC();
  s1st_debug_print_dec(iVar1,0,10);
  iVar1 = f_0605E2FC();
  if (iVar1 == 0) {
    f_0605E37C();
    x002_flag_set(0x300);
  }
  return 0;
}

ORIG(0x0605F1A8) undefined4 f_0605F1A8(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  dword dVar2;
  dword a1;
  undefined2 *a3;
  int a3_00;
  int unaff_r14;
  int in_pr;
  
  iVar1 = x002_flag_test(0x452);
  if (iVar1 == 1) {
    x002_flag_set(0x453);
    x002_flag_clear(0x301);
  }
  iVar1 = x002_flag_test(0x451);
  if (iVar1 == 0) {
    (*(code *)0x2431250)(0x15c,0);
    s1st_fade_to_black(0x73,0x1e);
    s1st_fade_wait();
    x002_cutscene_begin();
    FUN_06070468();
    a1 = 0x2d0000;
    x012_range_from_cost(0x6060e74,0x2d0000);
    dVar2 = 0x6060e80;
    x022_cutscene_start(0x06060E80);
    (*(volatile u32 *)0x06023B04) = 0x9a0;
    iVar1 = x012_occ_build(dVar2,a1);
    *(undefined1 *)(iVar1 + 0x5d) = 0;
    x012_ai_follow_order(0xe0000,0x70000,param_3,param_4,in_pr);
    dVar2 = 0x4100000;
    x012_ai_return_home_ex(0x5500000,0xff380000,0x4100000,0,in_pr,unaff_r14);
    a3 = (*(s16 *volatile *)0x0603CA80);
    (*(s16 *volatile *)0x0603CA80)[1] = 0;
    *(*(u16 *volatile *)0x0603CA20) = *a3;
    (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    iVar1 = 0x80;
    x012_e19(0x3d,0x80,dVar2,(int)a3);
    x012_cost_fill(10,iVar1,dVar2,(int)a3,in_pr,unaff_r14);
    iVar1 = 0x80;
    x012_e19(2,0x80,dVar2,(int)a3);
    x012_cost_fill(10,iVar1,dVar2,(int)a3,in_pr,unaff_r14);
    iVar1 = 0x4000;
    x012_unit_slot_param(7);
    x012_cost_fill(10,iVar1,dVar2,(int)a3,in_pr,unaff_r14);
    iVar1 = 0x80;
    x012_e19(7,0x80,dVar2,(int)a3);
    x012_cost_fill(10,iVar1,dVar2,(int)a3,in_pr,unaff_r14);
    x012_ai_strategy_magic(7,1,dVar2,(int)a3,in_pr,unaff_r14);
    (*(s16 *volatile *)0x0603CA80)[1] = 0x4000;
    x012_unit_set_trigger_mask(2,7);
    x012_unit_set_trigger_mask(3,7);
    x012_unit_set_trigger_mask(0,7);
    iVar1 = 7;
    x012_unit_set_trigger_mask(1,7);
    x012_cost_fill(10,iVar1,dVar2,(int)a3,in_pr,unaff_r14);
    x012_unit_path_to_partial(7,0x40000,0x20000,(int)a3,in_pr,unaff_r14);
    x012_e36(7,2);
    dVar2 = 0x4500000;
    x012_AI(7,0x6100000,0x4500000,(int)a3,in_pr);
    x012_unit_slot_flags(7);
    iVar1 = 1;
    x012_e36(7,1);
    x012_cost_fill(10,iVar1,dVar2,(int)a3,in_pr,unaff_r14);
    x012_ai_follow_order(0x40000,0x20000,dVar2,(int)a3,in_pr);
    iVar1 = 1;
    x012_ai_strategy_magic(7,1,dVar2,(int)a3,in_pr,unaff_r14);
    x012_occ_clear();
    x012_cost_fill(0x14,iVar1,dVar2,(int)a3,in_pr,unaff_r14);
    x012_ai_strategy_magic(7,1,dVar2,(int)a3,in_pr,unaff_r14);
    (*(s16 *volatile *)0x0603CA80)[1] = 0x4000;
    x012_e36(7,5);
    iVar1 = 0x80;
    x012_e19(7,0x80,dVar2,(int)a3);
    x012_cost_fill(0x14,iVar1,dVar2,(int)a3,in_pr,unaff_r14);
    dVar2 = 0x43c0000;
    a3_00 = 1;
    iVar1 = -1;
    x012_ai_return_home_ex(0x5800000,-1,0x43c0000,1,in_pr,unaff_r14);
    (*(s16 *volatile *)0x0603CA80)[1] = 0xc000;
    x012_cost_fill(0x3c,iVar1,dVar2,a3_00,in_pr,unaff_r14);
    x012_occ_clear();
    iVar1 = 1;
    x012_ai_strategy_magic(0,1,dVar2,a3_00,in_pr,unaff_r14);
    x012_occ_clear();
    x012_cost_fill(10,iVar1,dVar2,a3_00,in_pr,unaff_r14);
    x012_unit_set_trigger_mask(2,3);
    x012_unit_set_trigger_mask(3,2);
    x012_unit_set_trigger_mask(0,1);
    iVar1 = 0;
    x012_unit_set_trigger_mask(1,0);
    x012_cost_fill(10,iVar1,dVar2,a3_00,in_pr,unaff_r14);
    x012_unit_set_trigger_mask(2,7);
    x012_unit_set_trigger_mask(3,7);
    x012_unit_set_trigger_mask(0,7);
    iVar1 = 7;
    x012_unit_set_trigger_mask(1,7);
    x012_cost_fill(10,iVar1,dVar2,a3_00,in_pr,unaff_r14);
    iVar1 = 0x80;
    x012_e19(0x3d,0x80,dVar2,a3_00);
    x012_cost_fill(10,iVar1,dVar2,a3_00,in_pr,unaff_r14);
    iVar1 = 3;
    x012_e36(0x3d,3);
    x012_unit_set_ai_mode(0x3d,iVar1);
    x012_unit_has_held_triggers(0);
    x012_unit_has_held_triggers(1);
    x012_unit_has_held_triggers(2);
    iVar1 = 1;
    x012_unit_has_held_triggers(3);
    x012_cost_fill(5,iVar1,dVar2,a3_00,in_pr,unaff_r14);
    s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    x002_flag_set(0x451);
    x002_cutscene_end();
  }
  iVar1 = x002_get_unit_record(7);
  *(undefined1 *)(iVar1 + 0x96) = 0;
  return 0;
}

ORIG(0x0605F580) undefined4 f_0605F580(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x9ad;
  x012_e19(0x3c,0x80,param_3,param_4);
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605F5B8) int f_0605F5B8(uint param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  int iVar2;
  
  iVar1 = f_0605E258();
  if (param_1 == *(byte *)((*(volatile u32 *)0x0602A054) + 0x100)) {
    iVar2 = 0;
    if (iVar1 != 0) {
      x002_cutscene_begin();
      (*(volatile u32 *)0x06023B04) = 0x9a6;
      x012_e19(0x3c,0x80,param_3,param_4);
      x002_cutscene_end();
      iVar2 = iVar1;
    }
  }
  else {
    iVar2 = 0;
  }
  return iVar2;
}

ORIG(0x0605F624) void f_0605F624(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x453);
  if (iVar1 == 0) {
    iVar1 = x002_flag_test(0x452);
    if (iVar1 != 0) {
      f_0605F678(0x21,0x22);
    }
  }
  else {
    ((s32 (*)())f_0605F6AC)(0x21);
    f_0605F6AC(0x21,0x22);
  }
  return;
}

ORIG(0x0605F6AC) void f_0605F6AC(int param_1,int param_2)
{
  *(undefined1 *)(param_2 * 0x80 + param_1 * 2 + 0x60b6001) = 0;
  (*(volatile u8 *)0x060B71C3) = 0;
  *(undefined1 *)(param_2 * 0x40 + param_1 + 0x60b8000) = 0x32;
  return;
}

ORIG(0x0605F6E8) void f_0605F6E8(void)
{
  int iVar1;
  dword a2;
  dword a3;
  int unaff_r9;
  int in_pr;
  
  iVar1 = x002_flag_test(0x453);
  if (iVar1 == 0) {
    x002_flag_set(0x453);
    x002_flag_clear(0x301);
    x012_ai_return_home_ex(0x4300000,-1,0x4300000,1,in_pr,unaff_r9);
    x012_occ_clear();
    a3 = 0x300000;
    a2 = 0x4500000;
    f_0605E4B0(0x4300000,0xff380000,0x4500000,0x300000,0x6666,0x3c);
    (*(volatile u32 *)0x06023B04) = 0x9a9;
    x012_e19(-1,0x80,a2,a3);
    ((s32 (*)())f_0605F624)(0);
    x002_flag_clear(0x22d);
  }
  return;
}

