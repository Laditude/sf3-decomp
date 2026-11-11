/* X1BTL51A.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605FF90 ((s32 (*)())FN(0x0605FF90))
undefined4 f_0605E06C(void);
void f_0605ED34(undefined4 param_1,int param_2,int param_3,int param_4);

ORIG(0x0605E06C) undefined4 f_0605E06C(void)
{
  u32 pipe_frame[5];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  code *pcVar2;
  
  (*(undefined2 *)((u8 *)pipe_frame + 0x0)) = 0x15;
  (*(undefined2 *)((u8 *)pipe_frame + 0x2)) = 1;
  (*(undefined2 *)((u8 *)pipe_frame + 0x4)) = 0xffff;
  (*(volatile u8 *)0x060B8D0E) = 0x11;
  (*(volatile u8 *)0x060B8D0D) = 0x11;
  (*(volatile u8 *)0x060B8A98) = 0x12;
  (*(volatile u8 *)0x060B8AD8) = 0x12;
  (*(volatile u8 *)0x060B8E0B) = 0x13;
  (*(volatile u8 *)0x060B8E0A) = 0x13;
  (*(volatile u8 *)0x060B8BC6) = 0x14;
  (*(volatile u8 *)0x060B8C06) = 0x14;
  (*(volatile u8 *)0x060B8950) = 0x15;
  (*(volatile u8 *)0x060B894F) = 0x15;
  (*(volatile u8 *)0x060B8D11) = 0x22;
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 0xb) {
    pcVar2 = (code *)FN(0x0605E760);
  }
  else {
    iVar1 = x002_flag_test(0x845);
    if (iVar1 != 0) {
      return 0;
    }
    x002_cutscene_begin();
    x012_range_from_cost((int)&(*(undefined2 *)((u8 *)pipe_frame + 0x0)),0x258000);
    s1st_load_wait();
    pcVar2 = (code *)0x602a33c;
  }
  (*pcVar2)();
  return 0;
}

ORIG(0x0605ED34) void f_0605ED34(undefined4 param_1,int param_2,int param_3,int param_4)
{
  int iVar1;
  dword dVar2;
  int unaff_r10;
  int in_pr;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x3b3);
  if (iVar1 == 1) {
    dVar2 = 0x6061304;
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x9556;
    f_0605FF90(0x46, 0x6061304);
    x012_cost_fill(0x14,dVar2,param_3,param_4);
    iVar1 = x012_unit_path_to(0x14,dVar2,param_3,param_4);
    *(undefined1 *)(iVar1 + 0x5d) = 0;
    x012_unit_path_to_partial(0x14,0x20000,0x10000,param_4);
    x012_e36(0x14,2);
    dVar2 = 0x6700000;
    x012_AI(0x14,0x2300000,0x6700000,param_4);
    x012_unit_slot_flags(0x14);
    iVar1 = 1;
    x012_e36(0x14,1);
    iVar1 = x012_unit_path_to(0x14,iVar1,dVar2,param_4);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    s1st_sound_cmd(0x20c);
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xb;
    goto LAB_0605ee4e;
  }
  if ((*(volatile s16 *)0x06061644) < 4) {
    (*(volatile u32 *)0x06023B04) = 0xa1b;
LAB_0605ee3c:
    iVar1 = -1;
  }
  else if ((*(volatile s16 *)0x06061644) == 4) {
    (*(volatile u32 *)0x06023B04) = 0xa1c;
    iVar1 = 0x81d;
  }
  else {
    if ((*(volatile s16 *)0x06061644) == 5) {
      (*(volatile u32 *)0x06023B04) = 0xa1d;
      goto LAB_0605ee3c;
    }
    if ((*(volatile s16 *)0x06061644) == 6) {
      s1st_sound_cmd(0x236);
      x012_cost_fill(0x30,param_2,param_3,param_4);
      (*(volatile u32 *)0x06023B04) = 0xa1e;
      iVar1 = 0x81d;
    }
    else {
      if ((*(volatile s16 *)0x06061644) != 7) {
        (*(volatile u32 *)0x06023B04) = 0xa20;
        goto LAB_0605ee3c;
      }
      s1st_sound_cmd(0x236);
      x012_cost_fill(0x30,param_2,param_3,param_4);
      (*(volatile u32 *)0x06023B04) = 0xa1f;
      iVar1 = 0x81d;
    }
  }
  x012_e19(iVar1,0x80,param_3,param_4);
  (*(volatile s16 *)0x06061644) = (*(volatile s16 *)0x06061644) + 1;
LAB_0605ee4e:
  x002_cutscene_end();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605E144(undefined4 param_1,undefined4 param_2,int param_3,int param_4);

ORIG(0x0605E144) void f_0605E144(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  dword dVar2;
  int iVar3;
  int iVar4;
  dword dVar5;

  dword a1;



  
  x002_cutscene_begin();
  x012_battle_tables_mask(0x6061464);
  x012_e36(0x14,1);
  s1st_sound_cmd(0);
  (*(volatile u32 *)0x06023B04) = 0x966;
  x012_e19(-1,0x80);
  iVar3 = 1;
  dVar2 = 0x6900000;
  x012_ai_return_home_ex(0x2700000,-1,0x6900000,1);
  x012_cell_taken(0xff6a0000,0x38);
  x012_e36(0x14,2);
  x012_AI(0x14,0x2d00000,0x6900000);
  x012_unit_slot_flags(0x14);
  x012_e36(0x14,1);
  iVar4 = -0x8000;
  iVar1 = 0x14;
  x012_unit_slot_param(0x14, -0x8000);
  x012_occ_clear();
  x012_unit_is_boss();
  x012_ai_strategy_item(0x3d,0x2d00000,0x6900000);
  x012_e36(0x3d,2);
  dVar5 = 0x6b00000;
  x012_AI(0x3d,0x2b00000,0x6b00000);
  x012_unit_slot_flags(0x3d);
  x012_e36(0x3d,1);
  x012_unit_slot_param(0x3d, -0x8000);
  x012_ai_strategy_item(0x15,0x2d00000,0x6900000);
  x012_e36(0x15,2);
  x012_AI(0x15,0x2d00000,0x6b00000);
  x012_unit_slot_flags(0x15);
  x012_e36(0x15,1);
  x012_unit_slot_param(0x15, -0x8000);
  x012_cost_fill(0x10);
  x012_unit_slot_param(0x14, 0x0);
  iVar1 = 0x14;
  x012_unit_set_trigger_mask(0x3d,0x14);
  x012_cost_fill(0x10);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x15, 0x1);
  x012_ai_return_home(0x15);
  iVar1 = 0x80;
  x012_e19(0x15,0x80);
  x012_cost_fill(0x10);
  s1st_sound_cmd(4);
  x012_e19(0x1d,0x80);
  dVar2 = 0x60612d4;
  f_0605FF90(0x46, 0x60612d4);
  x012_cost_fill(0xf);
  a1 = 0x40000;
  dVar5 = 0x80000;
  dVar2 = a1;
  x012_unit_path_to_partial(0x1d,0x80000,0x40000);
  iVar1 = x012_unit_path_to(0x1d);
  *(undefined1 *)(iVar1 + 0x5d) = 2;
  iVar1 = x012_unit_path_to(0x1d);
  *(dword *)(iVar1 + 0x50) = 0xffe00000;
  x012_ai_strategy_item(0x1d,0x2300000,0x6700000);
  x012_e36(0x1d,2);
  x012_AI(0x1d,0x2300000,0x6900000);
  x012_unit_slot_flags(0x1d);
  x012_e36(0x1d,1);
  x012_e36(0x1d,2);
  dVar2 = 0x6900000;
  x012_AI(0x1d,0x2700000,0x6900000);
  x012_unit_slot_flags(0x1d);
  x012_e36(0x1d,1);
  iVar1 = 0x14;
  x012_unit_set_trigger_mask(0x1d,0x14);
  x012_cost_fill(0x10);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x1d, 0x1);
  x012_ai_return_home(0x1d);
  x012_unit_set_trigger_mask(0x14,0x1d);
  x012_unit_set_trigger_mask(0x15,0x1d);
  iVar1 = 0x1d;
  x012_unit_set_trigger_mask(0x3d,0x1d);
  x012_cost_fill(0x10);
  dVar2 = 0x20000;
  x012_unit_path_to_partial(0x1d,0x40000,0x20000);
  iVar1 = x012_unit_path_to(0x1d);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
  x012_e36(0x1d,2);
  dVar2 = 0x6900000;
  x012_AI(0x1d,0x2500000,0x6900000);
  x012_unit_slot_flags(0x1d);
  iVar1 = 1;
  x012_e36(0x1d,1);
  x012_cost_fill(1);
  iVar1 = x012_unit_path_to(0x1d);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
  x012_e19(0x1d,0x80);
  iVar1 = 4;
  x012_e36(0x3d,4);
  x012_unit_set_ai_mode(0x3d);
  x012_e19(0x3d,0x80);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x1d, 0x1);
  x012_ai_return_home(0x1d);
  x012_e19(0x1d,0x80);
  iVar1 = 0x15;
  x012_monster(0x14,0x15);
  x012_cost_fill(0x18);
  x012_unit_set_trigger_mask(0x14,0x1d);
  x012_unit_set_trigger_mask(0x15,0x1d);
  x012_e36(0x15,3);
  iVar1 = 3;
  x012_e36(0x14,3);
  x012_unit_set_ai_mode(0x14);
  x012_e36(0x15,1);
  iVar1 = 3;
  x012_e36(0x1d,3);
  x012_unit_set_ai_mode(0x1d);
  x012_cost_fill(0x10);
  x012_e36(0x1d,2);
  x012_AI(0x1d,0x2b00000,0x6900000);
  x012_unit_slot_flags(0x1d);
  x012_e36(0x1d,1);
  x012_e36(0x1d,2);
  dVar2 = 0x6700000;
  x012_AI(0x1d,0x2b00000,0x6700000);
  x012_unit_slot_flags(0x1d);
  x012_e36(0x1d,1);
  x012_unit_slot_param(0x1d, -0x6000);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x1d, 0x1);
  x012_ai_return_home(0x1d);
  x012_e19(0x1d,0x80);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x3d, 0x1);
  x012_ai_return_home(0x3d);
  x012_e19(0x3d,0x80);
  iVar1 = 0x3d;
  x012_unit_set_trigger_mask(0x1d,0x3d);
  x012_cost_fill(0x10);
  iVar1 = 3;
  x012_e36(0x1d,3);
  x012_unit_set_ai_mode(0x1d);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x15, 0x1);
  x012_ai_return_home(0x15);
  x012_e19(0x15,0x80);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x1d, 0x1);
  x012_ai_return_home(0x1d);
  x012_ai_follow_order(0x80000,0x10000);
  dVar2 = 0x5500000;
  iVar1 = 1;
  x012_ai_return_home_ex(0x2100000,0xff500000,0x5500000,1);
  x012_occ_clear();
  x012_e19(0x1d,0x80);
  dVar2 = 0x6900000;
  iVar3 = 1;
  x012_ai_return_home_ex(0x2700000,0xffe00000,0x6900000,1);
  x012_occ_clear();
  x012_unit_set_trigger_mask(0x1d,0x15);
  x012_e19(0x1d,0x80);
  iVar1 = 3;
  x012_e36(0x14,3);
  x012_unit_set_ai_mode(0x14);
  x012_e19(0x14,0x80);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x1d, 0x1);
  x012_ai_return_home(0x1d);
  x012_unit_set_trigger_mask(0x1d,0x14);
  x012_e19(0x1d,0x80);
  x012_monster(0x14,0x15);
  x012_e36(0x15,3);
  iVar1 = 3;
  x012_e36(0x14,3);
  x012_unit_set_ai_mode(0x14);
  iVar1 = 1;
  x012_e36(0x15,1);
  x012_cost_fill(0x10);
  x012_unit_set_trigger_mask(0x14,0x1d);
  iVar1 = 0x1d;
  x012_unit_set_trigger_mask(0x15,0x1d);
  x012_cost_fill(0x10);
  iVar1 = 3;
  x012_e36(0x1d,3);
  x012_unit_set_ai_mode(0x1d);
  x012_e19(0x1d,0x80);
  x012_map_terrain(0x1d,1);
  s1st_jingle_wait();
  x012_e36(0x15,3);
  x012_e36(0x3d,3);
  iVar1 = 3;
  x012_e36(0x14,3);
  x012_unit_set_ai_mode(0x14);
  x012_e36(0x15,1);
  iVar1 = 1;
  x012_e36(0x3d,1);
  x012_cost_fill(0x10);
  iVar1 = 3;
  x012_e36(0x1d,3);
  x012_unit_set_ai_mode(0x1d);
  x012_cost_fill(0x10);
  x012_unit_set_trigger_mask(0x3d,0x14);
  x012_e19(0x3d,0x80);
  iVar1 = 3;
  x012_e36(0x3d,3);
  x012_unit_set_ai_mode(0x3d);
  x012_e19(0x3d,0x80);
  x012_unit_set_trigger_mask(0x14,0x3d);
  x012_unit_set_trigger_mask(0x15,0x3d);
  x012_unit_set_trigger_mask(0x1d,0x3d);
  x012_e36(0x3d,2);
  x012_AI(0x3d,0x1d00000,0x6d00000);
  x012_unit_slot_flags(0x3d);
  x012_e36(0x3d,1);
  x012_e36(0x3d,2);
  dVar2 = 0x6900000;
  x012_AI(0x3d,0x1d00000,0x6900000);
  x012_unit_slot_flags(0x3d);
  iVar4 = 1;
  x012_e36(0x3d,1);
  iVar1 = x012_unit_path_to(0x3d);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  x012_cost_fill(0x10);
  x012_unit_slot_param(0x14, -0x6000);
  x012_unit_slot_param(0x15, -0x6000);
  iVar1 = -0x6000;
  x012_unit_slot_param(0x1d, -0x6000);
  x012_cost_fill(0x10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 10;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  x002_flag_set(0x845);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-10: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605E760(void);

ORIG(0x0605E760) void f_0605E760(void)
{
  /* funcdiff: --stub 06070000=0,06070030=0,06070060=0,0607027C=0,06070150=0x060E0000,060701B0=0,060701BC=0,060700E4=0,060701E0=0,06070180=0,06070204=0,060701F8=0,060702B8=0,06070168=0,0607021C=0,06070210=0,0607018C=0,06070198=0,060701A4=0,06014090=0,060120D8=0,0602A330=0,0602A33C=0 --nargs 06070000=1,06070030=2,06070060=1,0607027C=4,06070150=1,060701B0=2,060701BC=1,060700E4=2,060701E0=2,06070180=1,06070204=2,060701F8=2,060702B8=2,06070168=2,0607021C=1,06070210=2,0607018C=3,06070198=1,060701A4=3,06014090=0,060120D8=0,0602A330=0,0602A33C=0 */  /* cutscene engine calls (the exports after the cutscene begin) stubbed with their real argument counts; actor_get answers a scratch address; the cutscene begin/end and the fade and load waits are stubbed so the grid runs to the end instead of stopping in their waits */
  u32 pipe_frame[5];   /* the stack locals at Ghidra's offsets */
  undefined2 *puVar1;
  int iVar2;
  undefined2 *a1;
  dword a1_00;
  dword a2;
  word *a3;
  int a1_01;
  s16 *list = (s16 *)pipe_frame;

  list[0] = 0x15;
  list[1] = 1;
  list[2] = 0x16;
  list[3] = 1;
  list[4] = 0x17;
  list[5] = 1;
  list[6] = -1;
  x002_cutscene_begin();
  x012_range_from_cost((int)list,0x23c000);
  s1st_load_wait();
  x012_battle_deploy(0x6061584);
  x012_ai_return_home_ex(0x2000000,-1,0x4f00000,0);
  a1 = (*(s16 *volatile *)0x0603CA80);
  a2 = 0x603ca20;
  a3 = (*(s16 *volatile *)0x0603CA80) + 1;
  *a3 = 0;
  puVar1 = (*(u16 *volatile *)0x0603CA20);
  (*(u16 *volatile *)0x0603CA20)[1] = 0;
  *a3 = 0x1c71;
  *puVar1 = *a1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  iVar2 = x012_unit_path_to(0x3e);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 2;
  iVar2 = x012_unit_path_to(0x3e);
  *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) | 0x40;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  (*(volatile u32 *)0x06023B04) = 0x97a;
  iVar2 = 3;
  x012_e36(0x17,3);
  x012_unit_set_ai_mode(0x17);
  a1_01 = 0x80;
  x012_e19(0x17,0x80);
  iVar2 = 2;
  x012_unit_has_held_triggers(0x3e,0x2);
  x012_ai_return_home(0x3e);
  x012_e19(0x3e,0x80);
  x012_monster(0x14,0x15);
  iVar2 = 0x17;
  x012_monster(0x16,0x17);
  x012_cost_fill(0x18);
  x012_unit_set_trigger_mask(0x14,0x3e);
  x012_unit_set_trigger_mask(0x15,0x3e);
  x012_unit_set_trigger_mask(0x16,0x3e);
  x012_unit_set_trigger_mask(0x17,0x3e);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x16,0x1);
  x012_ai_return_home(0x16);
  x012_e19(0x16,0x80);
  iVar2 = 2;
  x012_unit_has_held_triggers(0x3e,0x2);
  x012_ai_return_home(0x3e);
  x012_e19(0x3e,0x80);
  x012_cell_taken(0xffd80000,0x30);
  x012_unit_set_trigger_mask(0x14,0x1d);
  x012_unit_set_trigger_mask(0x15,0x1d);
  x012_unit_set_trigger_mask(0x16,0x1d);
  x012_unit_set_trigger_mask(0x17,0x1d);
  iVar2 = 0x1d;
  x012_unit_set_trigger_mask(0x3d,0x1d);
  x012_cost_fill(0x10);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x1d,0x1);
  x012_ai_return_home(0x1d);
  x012_e19(0x1d,0x80);
  iVar2 = 2;
  x012_unit_has_held_triggers(0x3e,0x2);
  x012_ai_return_home(0x3e);
  x012_e19(0x3e,0x80);
  iVar2 = 0x14;
  x012_monster(0x15,0x14);
  x012_cost_fill(0x18);
  x012_unit_set_trigger_mask(0x14,0x3e);
  x012_unit_set_trigger_mask(0x15,0x3e);
  x012_e19(0x15,0x80);
  iVar2 = 2;
  x012_unit_has_held_triggers(0x3e,0x2);
  x012_ai_return_home(0x3e);
  x012_e19(0x3e,0x80);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x1d,0x1);
  x012_ai_return_home(0x1d);
  iVar2 = 0x6000;
  x012_unit_slot_param(0x1d,0x6000);
  x012_cost_fill(0x20);
  iVar2 = 2;
  x012_unit_has_held_triggers(0x3e,0x2);
  x012_ai_return_home(0x3e);
  x012_e19(0x3e,0x80);
  a1_00 = 0x6062328;
  x012_path_dirs(0x3e,0x6062328);
  x012_cost_fill(0x10);
  x012_ai_move_and_act(0x3e);
  x012_cost_fill(0x20);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x1d,0x1);
  x012_ai_return_home(0x1d);
  iVar2 = 0x4000;
  x012_unit_slot_param(0x1d,0x4000);
  x012_cost_fill(0x10);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x3d,0x1);
  x012_ai_return_home(0x3d);
  x012_e19(0x3d,0x80);
  iVar2 = 3;
  x012_e36(0x1d,3);
  x012_unit_set_ai_mode(0x1d);
  x012_e19(0x1d,0x80);
  iVar2 = 0x14;
  x012_monster(0x15,0x14);
  x012_cost_fill(0x18);
  x012_unit_set_trigger_mask(0x14,0x1d);
  x012_unit_set_trigger_mask(0x15,0x1d);
  x012_e19(0x14,0x80);
  iVar2 = 3;
  x012_e36(0x1d,3);
  x012_unit_set_ai_mode(0x1d);
  x012_e19(0x1d,0x80);
  iVar2 = 4;
  x012_e36(0x16,4);
  x012_unit_set_ai_mode(0x16);
  x012_e19(0x16,0x80);
  x012_unit_set_trigger_mask(0x1d,0x16);
  iVar2 = 4;
  x012_e36(0x1d,4);
  x012_unit_set_ai_mode(0x1d);
  x012_e19(0x1d,0x80);
  iVar2 = 0x14;
  x012_unit_set_trigger_mask(0x15,0x14);
  x012_cost_fill(0x20);
  x012_unit_set_trigger_mask(0x15,0x1d);
  x012_e19(0x15,0x80);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x1d,0x1);
  x012_ai_return_home(0x1d);
  x012_unit_set_trigger_mask(0x1d,0x15);
  iVar2 = 3;
  x012_e36(0x1d,3);
  x012_unit_set_ai_mode(0x1d);
  x012_e19(0x1d,0x80);
  x012_unit_slot_param(0x1d,0x6000);
  x012_e19(0x1d,0x80);
  iVar2 = 4;
  x012_e36(0x1d,4);
  x012_unit_set_ai_mode(0x1d);
  x012_e19(0x1d,0x80);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x14,0x1);
  x012_ai_return_home(0x14);
  x012_e19(0x14,0x80);
  x012_unit_set_trigger_mask(0x1d,0x14);
  x012_e19(0x1d,0x80);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x17,0x1);
  x012_ai_return_home(0x17);
  x012_e19(0x17,0x80);
  iVar2 = 4;
  x012_e36(0x1d,4);
  x012_unit_set_ai_mode(0x1d);
  x012_e19(0x1d,0x80);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x16,0x1);
  x012_ai_return_home(0x16);
  x012_e19(0x16,0x80);
  iVar2 = 3;
  x012_e36(0x1d,3);
  x012_unit_set_ai_mode(0x1d);
  x012_e19(0x1d,0x80);
  x012_unit_set_trigger_mask(0x1d,0x14);
  x012_e19(0x1d,0x80);
  iVar2 = 0x14;
  x012_monster(0x3d,0x14);
  x012_cost_fill(0x18);
  x012_unit_set_trigger_mask(0x14,0x1d);
  x012_unit_set_trigger_mask(0x3d,0x1d);
  x012_e19(0x3d,0x80);
  iVar2 = 4;
  x012_e36(0x1d,4);
  x012_unit_set_ai_mode(0x1d);
  x012_e19(0x1d,0x80);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x14,0x1);
  x012_ai_return_home(0x14);
  x012_e19(0x14,0x80);
  iVar2 = 3;
  x012_e36(0x1d,3);
  x012_unit_set_ai_mode(0x1d);
  x012_e19(0x1d,0x80);
  x012_monster(0x14,0x3d);
  iVar2 = 3;
  x012_e36(0x3d,3);
  x012_unit_set_ai_mode(0x3d);
  x012_cost_fill(0x10);
  x012_unit_set_trigger_mask(0x3d,0x1d);
  x012_e19(0x3d,0x80);
  iVar2 = 4;
  x012_e36(0x1d,4);
  x012_unit_set_ai_mode(0x1d);
  x012_e19(0x1d,0x80);
  x012_cost_fill(0x18);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x16,0x1);
  x012_ai_return_home(0x16);
  x012_unit_set_trigger_mask(0x16,0x14);
  x012_e19(0x16,0x80);
  x012_unit_set_trigger_mask(0x14,0x16);
  iVar2 = 3;
  x012_e36(0x14,3);
  x012_unit_set_ai_mode(0x14);
  x012_cost_fill(0x10);
  x012_unit_slot_param(0x14,-0x8000);
  x012_e19(0x14,0x80);
  x012_unit_slot_param(0x15,-0x8000);
  x012_unit_slot_param(0x1d,-0x8000);
  x012_unit_slot_param(0x16,-0x8000);
  x012_unit_slot_param(0x17,-0x8000);
  x012_unit_slot_param(0x3d,-0x8000);
  iVar2 = 3;
  x012_e36(0x15,3);
  x012_unit_set_ai_mode(0x15);
  x012_e19(0x15,0x80);
  x012_e36(0x3d,2);
  x012_AI(0x3d,0x1f00000,0x5300000);
  x012_unit_slot_flags(0x3d);
  x012_e36(0x3d,1);
  x012_ai_strategy_item(0x3d,0x10000000,0x10000000);
  x012_e36(0x15,2);
  x012_AI(0x15,0x1f00000,0x5300000);
  x012_unit_slot_flags(0x15);
  x012_e36(0x15,1);
  x012_ai_strategy_item(0x15,0x10000000,0x10000000);
  x012_e36(0x16,2);
  x012_AI(0x16,0x1f00000,0x5300000);
  x012_unit_slot_flags(0x16);
  x012_e36(0x16,1);
  x012_ai_strategy_item(0x16,0x10000000,0x10000000);
  x012_e36(0x17,2);
  x012_AI(0x17,0x1f00000,0x5300000);
  x012_unit_slot_flags(0x17);
  x012_e36(0x17,1);
  x012_ai_strategy_item(0x17,0x10000000,0x10000000);
  x012_e36(0x1d,2);
  x012_AI(0x1d,0x1f00000,0x5300000);
  x012_unit_slot_flags(0x1d);
  x012_e36(0x1d,1);
  x012_ai_strategy_item(0x1d,0x10000000,0x10000000);
  x002_flag_set(0x11a);
  x002_cutscene_end();
  return;
}

