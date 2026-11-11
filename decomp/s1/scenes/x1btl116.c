/* X1BTL116.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_callbacks_reset ((s32 (*)())FN1ST(0x06010BA8))
#define s1st_dsp_release ((s32 (*)())FN1ST(0x060150F0))
#define s1st_hook_reset ((s32 (*)())FN1ST(0x06010708))
#define s1st_task_off ((s32 (*)())FN1ST(0x060150CC))
#define x007_map_reset ((s32 (*)())0x060545CC)
#define f_0605E9B8 ((s32 (*)())FN(0x0605E9B8))
#define f_0605FD5C ((s32 (*)())FN(0x0605FD5C))
#define f_0605FDD4 ((s32 (*)())FN(0x0605FDD4))
#define f_0605FEF4 ((s32 (*)())FN(0x0605FEF4))
undefined4 f_0605E4B0(void);
undefined4 f_0605E64C(void);
undefined4 f_0605EEB8(short param_1);

ORIG(0x0605E4B0) undefined4 f_0605E4B0(void)
{
  u32 pipe_frame[11];   /* the stack locals at Ghidra's offsets */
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
  x007_map_reset();
  iVar1 = x002_flag_test(0x48e);
  if (iVar1 == 0) {
    x012_range_from_cost((int)&(*(undefined2 *)((u8 *)pipe_frame + 0x0)),0x2d0000);
    x022_cutscene_start(0x060603D8);
    ((s32 (*)())f_0605E9B8)();
    x002_flag_set(0x48e);
  }
  else {
    iVar1 = x002_flag_test(0x48f);
    if (iVar1 == 0) {
      f_0605FD5C(0x73,0x606035c);
      f_0605FD5C(0x72,0x6060338);
      f_0605FD5C(0x75,0x606035c);
      f_0605FD5C(0x74,0x6060338);
      f_0605FDD4(0x73);
      f_0605FDD4(0x72);
      f_0605FDD4(0x75);
      f_0605FDD4(0x74);
    }
  }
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
  return 0;
}

ORIG(0x0605E64C) undefined4 f_0605E64C(void)
{
  int iVar1;
  
  s1st_debug_print(0x605e63c,0,10);
  s1st_debug_print_dec
            ((int)*(short *)(*(short *)((*(volatile u32 *)0x0602A054) + 0x2a) * 2 + (*(volatile u32 *)0x0602A054) + 0x2c),0,0xb);
  iVar1 = f_0605FEF4();
  if (iVar1 != 0) {
    iVar1 = x002_get_unit_record(0x80);
    *(undefined1 *)(iVar1 + 0x99) = 0;
  }
  return 0;
}

ORIG(0x0605EEB8) undefined4 f_0605EEB8(short param_1)
{
  int iVar1;
  
  iVar1 = (int)param_1;
  if (iVar1 < 0x8e) {
    if (iVar1 < 0x86) {
      return 0;
    }
    iVar1 = x002_get_unit_record(iVar1);
    if ((ushort)(*(byte *)(iVar1 + 0x98) - 1) < 4) {
      return 0;
    }
    iVar1 = x012_AI(0,0,0,0,0);
    if ((iVar1 == 1) || (iVar1 = x012_AI(1,0,0,0,0), iVar1 == 1)) {
      return 1;
    }
  }
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#undef f_0605E9B8
undefined4 f_0605E794(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
void f_0605E7F4(int param_1,undefined4 param_2,undefined4 param_3,int param_4);
void f_0605E9B8(int param_1,int param_2,int param_3,int param_4);
void f_0605EBB8(int param_1,int param_2,int param_3,int param_4);

ORIG(0x0605E794) undefined4 f_0605E794(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x280);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x994;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x995;
  }
  x012_e19(0x3c,0x80);
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E7F4) void f_0605E7F4(int param_1,undefined4 param_2,undefined4 param_3,int param_4)
{
  dword a2;


  
  a2 = 0x2500000;
  x012_ai_strategy_item(param_1,0x4b00000,0x2500000,param_4);
  x012_unit_slot_param(param_1, 0x0);
  x012_ai_approach_attack(param_1,2);
  return;
}

ORIG(0x0605E9B8) void f_0605E9B8(int param_1,int param_2,int param_3,int param_4)
{
  int iVar1;
  dword dVar2;
  dword dVar3;
  undefined2 *a3;
  int a3_00;
  int a1;


  
  (*(volatile u32 *)0x06023B04) = 0x985;
  iVar1 = x012_occ_build(param_1,param_2);
  *(undefined1 *)(iVar1 + 0x5d) = 0;
  x012_ai_follow_order(0xe0000,0x70000);
  dVar3 = 0x3b00000;
  dVar2 = 0xff3b0000;
  x012_ai_return_home_ex(0x3300000,0xff3b0000,0x3b00000,0);
  a3 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0;
  *(*(u16 *volatile *)0x0603CA20) = *a3;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  x012_occ_clear();
  x012_cost_fill(0x14);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  iVar1 = 1;
  x012_ai_strategy_magic(0,1);
  x012_occ_clear();
  x012_cost_fill(0x20);
  dVar3 = 0x5100000;
  dVar2 = 0xff3a0000;
  a3_00 = 1;
  x012_ai_return_home_ex(0x4f00000,0xff3a0000,0x5100000,1);
  x012_occ_clear();
  (*(s16 *volatile *)0x0603CA80)[1] = 0x3000;
  x012_cost_fill(0x14);
  iVar1 = 2;
  x012_unit_has_held_triggers(2, 0x2);
  x012_cost_fill(10);
  a1 = 0x80;
  iVar1 = a1;
  x012_e19(2,0x80);
  x012_cost_fill(10);
  iVar1 = 3;
  x012_e36(0,3);
  x012_unit_set_ai_mode(0);
  iVar1 = 1;
  x012_unit_set_trigger_mask(0,1);
  x012_cost_fill(10);
  iVar1 = a1;
  x012_e19(0,0x80);
  x012_cost_fill(10);
  iVar1 = 3;
  x012_e36(1,3);
  x012_unit_set_ai_mode(1);
  iVar1 = a1;
  x012_e19(1,0x80);
  x012_cost_fill(10);
  iVar1 = 1;
  x012_ai_strategy_magic(0x3d,1);
  x012_occ_clear();
  x012_cost_fill(0x20);
  (*(s16 *volatile *)0x0603CA80)[1] = 0;
  x012_cost_fill(10);
  iVar1 = 0;
  x012_unit_set_trigger_mask(0x3d,0);
  x012_cost_fill(10);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x3d, 0x2);
  x012_cost_fill(10);
  iVar1 = a1;
  x012_e19(0x3d,0x80);
  x012_cost_fill(10);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x3d, 0x2);
  x012_cost_fill(5);
  x012_e36(0x3d,2);
  dVar2 = 0x3d00000;
  x012_AI(0x3d,0x3700000,0x3d00000);
  x012_unit_slot_flags(0x3d);
  x012_e36(0x3d,1);
  iVar1 = 0x7000;
  x012_unit_slot_param(0x3d, 0x7000);
  x012_cost_fill(5);
  x012_e19(0x3d,0x80);
  x012_cost_fill(10);
  return;
}

ORIG(0x0605EBB8) void f_0605EBB8(int param_1,int param_2,int param_3,int param_4)
{
  int iVar1;
  dword dVar2;
  dword dVar3;
  undefined2 *a3;
  int iVar4;


  
  (*(volatile u32 *)0x06023B04) = 0x98b;
  iVar1 = x012_occ_build(param_1,param_2);
  *(undefined1 *)(iVar1 + 0x5d) = 0;
  x012_ai_follow_order(0xe0000,0x70000);
  dVar2 = 0x2700000;
  x012_ai_return_home_ex(0x4500000,0xff240000,0x2700000,0);
  a3 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x1000;
  *(*(u16 *volatile *)0x0603CA20) = *a3;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  x012_occ_clear();
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  iVar1 = 3;
  x012_e36(0,3);
  x012_unit_set_ai_mode(0);
  iVar1 = 0x80;
  x012_e19(0,0x80);
  x012_cost_fill(10);
  iVar1 = 0;
  x012_unit_set_trigger_mask(3,0);
  x012_cost_fill(10);
  iVar1 = 4;
  x012_e36(3,4);
  x012_unit_set_ai_mode(3);
  iVar1 = 0x80;
  x012_e19(3,0x80);
  x012_cost_fill(10);
  x012_unit_set_trigger_mask(3,2);
  iVar1 = 3;
  x012_unit_set_trigger_mask(2,3);
  x012_cost_fill(10);
  x012_unit_has_held_triggers(3, 0x1);
  iVar1 = 1;
  x012_unit_has_held_triggers(2, 0x1);
  x012_cost_fill(5);
  iVar1 = 0x80;
  x012_e19(2,0x80);
  x012_cost_fill(10);
  iVar4 = 0x1000;
  iVar1 = iVar4;
  x012_unit_slot_param(1, 0x1000);
  x012_cost_fill(10);
  iVar1 = 1;
  x012_unit_has_held_triggers(1, 0x1);
  x012_cost_fill(5);
  iVar1 = 0;
  x012_unit_set_trigger_mask(1,0);
  x012_cost_fill(10);
  iVar1 = 0x80;
  x012_e19(1,0x80);
  x012_cost_fill(10);
  x012_unit_slot_param(0,0x1000);
  x012_unit_slot_param(1,0x1000);
  x012_unit_slot_param(2,0x1000);
  x012_unit_slot_param(3,0x1000);
  x012_cost_fill(10);
  dVar3 = 0x5100000;
  iVar4 = 1;
  x012_ai_return_home_ex(0x4f00000,0xff3a0000,0x5100000,1);
  x012_occ_clear();
  (*(s16 *volatile *)0x0603CA80)[1] = 0x3000;
  f_0605FD5C(0x73,0x6060338);
  dVar2 = 0x606035c;
  f_0605FD5C(0x72,0x606035c);
  f_0605FD5C(0x75,0x6060338);
  f_0605FD5C(0x74,0x606035c);   /* original: r5 = r10 (0x606035c) */
  s1st_sound_cmd(0x234);
  f_0605FDD4(0x74);
  s1st_sound_cmd(0x233);
  x012_cost_fill(0x20);
  iVar1 = 0x80;
  x012_e19(0,0x80);
  x012_cost_fill(10);
  dVar3 = 0x2700000;
  dVar2 = 0xff240000;
  iVar4 = 1;
  x012_ai_return_home_ex(0x4500000,0xff240000,0x2700000,1);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x1000;
  x012_occ_clear();
  x012_cost_fill(0x20);
  x012_unit_set_trigger_mask(0,1);
  iVar1 = 0;
  x012_unit_set_trigger_mask(1,0);
  x012_cost_fill(10);
  iVar1 = 0x80;
  x012_e19(1,0x80);
  x012_cost_fill(10);
  x012_unit_set_trigger_mask(2,3);
  iVar1 = 2;
  x012_unit_set_trigger_mask(3,2);
  x012_cost_fill(10);
  x012_unit_slot_param(0, -0x8000);
  x012_unit_slot_param(1,-0x8000);
  iVar1 = 0x80;
  x012_e19(2,0x80);
  x012_cost_fill(10);
  iVar1 = 0;
  x012_unit_set_trigger_mask(3,0);
  x012_cost_fill(10);
  iVar1 = 4;
  x012_e36(3,4);
  x012_unit_set_ai_mode(3);
  iVar1 = 0x80;
  x012_e19(3,0x80);
  x012_cost_fill(10);
  x012_unit_has_held_triggers(0, 0x1);
  x012_unit_has_held_triggers(1, 0x1);
  x012_unit_has_held_triggers(2, 0x1);
  iVar1 = 1;
  x012_unit_has_held_triggers(3, 0x1);
  x012_cost_fill(5);
  x012_unit_set_trigger_mask(0,1);
  iVar1 = 0;
  x012_unit_set_trigger_mask(1,0);
  x012_cost_fill(10);
  iVar1 = 1;
  x012_unit_has_held_triggers(1, 0x1);
  x012_cost_fill(5);
  iVar1 = 0x80;
  x012_e19(1,0x80);
  x012_cost_fill(10);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
undefined4 f_0605E6AC(void);
undefined4 f_0605E82C(int param_1,undefined4 param_2,int param_3,int param_4);

ORIG(0x0605E6AC) undefined4 f_0605E6AC(void)
{
  /* funcdiff: --stub 06070060=0,06070030=0,06070468=0 --nargs 06070060=1,06070030=2,06070468=0 */
  /* cutscene: the X022 exports are stubbed so the grid runs the whole sequence */
  u32 pipe_frame[5];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  
  (*(undefined2 *)((u8 *)pipe_frame + 0x0)) = 0;
  (*(undefined2 *)((u8 *)pipe_frame + 0x2)) = 1;
  (*(undefined2 *)((u8 *)pipe_frame + 0x4)) = 1;
  (*(undefined2 *)((u8 *)pipe_frame + 0x6)) = 0;
  (*(undefined2 *)((u8 *)pipe_frame + 0x8)) = 2;
  (*(undefined2 *)((u8 *)pipe_frame + 0xA)) = 0;
  (*(undefined2 *)((u8 *)pipe_frame + 0xC)) = 3;
  (*(undefined2 *)((u8 *)pipe_frame + 0xE)) = 1;
  (*(undefined2 *)((u8 *)pipe_frame + 0x10)) = 0xffff;
  iVar1 = x002_flag_test(0x48f);
  if (iVar1 == 0) {
    (*(code *)0x2431250)(0x15c,0);
    s1st_fade_to_black(0x73,0x1e);
    s1st_fade_wait();
    x002_cutscene_begin();
    ((s32 (*)())0x06070468)();
    x022_load_char_sprites((int)&(*(undefined2 *)((u8 *)pipe_frame + 0x0)),0x2d0000);
    x022_cutscene_start(0x60604e0);
    ((s32 (*)())f_0605EBB8)();
    x002_flag_set(0x48f);
    x002_cutscene_end();
  }
  return 0;
}

ORIG(0x0605E82C) undefined4 f_0605E82C(int param_1,undefined4 param_2,int param_3,int param_4)
{
  /* funcdiff: --stub 06070168=0,06070180=0,0607027C=0,060700E4=0,06070000=0,06070468=0 --nargs 06070168=2,06070180=1,0607027C=4,060700E4=2,06070000=1,06070468=0 */
  /* cutscene: the X022 exports are stubbed so the grid runs the whole sequence */
  undefined4 uVar3;

  uVar3 = 0;
  if (param_1 == 1) {
    if (x002_flag_test(0x280) == 0) {
      x002_cutscene_begin();
      (*(volatile u32 *)0x06023B04) = 0x98a;
      x022_say(-1, 0x80);
      x022_wait(10);
      x022_camera_move(0x4b00000, -1, 0x2900000, 1);
      *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x7000;
      x022_wait(0x3c);
      ((s32 (*)())f_0605E7F4)(0x86);
      x022_wait(0xf);
      x022_actor_run_script(0x86, 0x6060558);
      x022_wait(0xf);
      ((s32 (*)())f_0605E7F4)(0x88);
      x022_wait(0xf);
      x022_actor_run_script(0x88, 0x60605cc);
      x022_wait(0xf);
      ((s32 (*)())f_0605E7F4)(0x87);
      x022_wait(0xf);
      x022_actor_run_script(0x87, 0x60605a0);
      x022_wait(0xf);
      ((s32 (*)())f_0605E7F4)(0x89);
      x022_wait(0xf);
      x022_actor_run_script(0x89, 0x6060614);
      x022_wait(0xf);
      ((s32 (*)())f_0605E7F4)(0x8b);
      x022_wait(0xf);
      x022_actor_run_script(0x8b, 0x6060688);
      x022_wait(0xf);
      ((s32 (*)())f_0605E7F4)(0x8a);
      x022_wait(0xf);
      x022_actor_run_script(0x8a, 0x606065c);
      x022_wait(0xf);
      ((s32 (*)())f_0605E7F4)(0x8c);
      x022_wait(0xf);
      x022_actor_run_script(0x8c, 0x60606d0);
      x022_wait(0xf);
      ((s32 (*)())f_0605E7F4)(0x8d);
      x022_wait(0xf);
      x022_actor_run_script(0x8d, 0x6060718);
      x022_actor_wait_script(0x8d);
      uVar3 = 1;
      x002_cutscene_end();
      x002_flag_set(0x280);
    }
  }
  return uVar3;
}

