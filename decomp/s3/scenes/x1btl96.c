/* X1BTL96.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605F990 ((s32 (*)())FN(0x0605F990))
#define f_0605FB58 ((s32 (*)())FN(0x0605FB58))
int f_0605E06C(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
undefined4 f_0605E0C4(void);

ORIG(0x0605E06C) int f_0605E06C(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0xc63);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0xa2b;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0xa2c;
  }
  x012_e19(-1,0x80,param_3,param_4);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E0C4) undefined4 f_0605E0C4(void)
{
  int iVar1;
  code *pcVar2;
  undefined4 uVar3;
  
  x002_cutscene_begin();
  (*(volatile u8 *)0x060B8C53) = 0x11;
  (*(volatile u8 *)0x060B83DE) = 0x12;
  (*(volatile u8 *)0x060B83DF) = 0x12;
  (*(volatile u8 *)0x060B83E0) = 0x12;
  (*(volatile u8 *)0x060B83E1) = 0x12;
  (*(volatile u8 *)0x060B83E2) = 0x12;
  (*(volatile u8 *)0x060B83E3) = 0x12;
  f_0605FB58(0xfffffffe,0x10000000,0x10000000);
  iVar1 = x002_flag_test(0xc62);
  if ((iVar1 != 0) && (iVar1 = x002_flag_test(0xc63), iVar1 != 0)) {
    (*(volatile u8 *)0x060B7141) = 0;
    (*(volatile u8 *)0x060B71C1) = 0;
    (*(volatile u8 *)0x060B7241) = 0;
    (*(volatile u8 *)0x060B713F) = 0;
    (*(volatile u8 *)0x060B723F) = 0;
    (*(volatile u8 *)0x060B713D) = 0;
    (*(volatile u8 *)0x060B71BD) = 0;
    (*(volatile u8 *)0x060B723D) = 0;
    (*(volatile u8 *)0x060B88A0) = 0x3a;
    (*(volatile u8 *)0x060B88E0) = 0x3a;
    (*(volatile u8 *)0x060B8920) = 0x3a;
    (*(volatile u8 *)0x060B889F) = 0x3a;
    (*(volatile u8 *)0x060B891F) = 0x3a;
    (*(volatile u8 *)0x060B889E) = 0x3a;
    (*(volatile u8 *)0x060B88DE) = 0x3a;
    (*(volatile u8 *)0x060B891E) = 0x3a;
  }
  iVar1 = x002_flag_test(0xc63);
  if (iVar1 == 0) {
    iVar1 = x002_flag_test(0xc62);
    if (iVar1 == 0) {
      iVar1 = f_0605F990(0x3b);
      *(undefined1 *)(iVar1 + 0x5c) = 0;
      uVar3 = 0x39;
    }
    else {
      iVar1 = f_0605F990(0x3b);
      *(undefined1 *)(iVar1 + 0x5c) = 0;
      uVar3 = 0x3a;
    }
  }
  else {
    iVar1 = f_0605F990(0x39);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    uVar3 = 0x3a;
  }
  iVar1 = f_0605F990(uVar3);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 4) {
    iVar1 = x002_flag_test(0xc61);
    if (iVar1 != 0) goto LAB_0605e1d6;
    x002_flag_set(0xc61);
    pcVar2 = (code *)FN(0x0605E3B0);
  }
  else {
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 5) goto LAB_0605e1d6;
    pcVar2 = (code *)FN(0x0605E6CC);
  }
  (*pcVar2)();
LAB_0605e1d6:
  x002_cutscene_end();
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define FUN_0607045c ((s32 (*)())0x0607045C)
#define FUN_06070474 ((s32 (*)())0x06070474)
#define f_0605E270 ((s32 (*)())FN(0x0605E270))
#define f_0605E348 ((s32 (*)())FN(0x0605E348))
void f_0605E3B0(void);
void f_0605E6CC(void);

ORIG(0x0605E3B0) void f_0605E3B0(void)
{
  u32 pipe_frame[26];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  dword dVar2;
  dword a1;
  int a2;
  undefined2 *a3;
  int a3_00;
  int a1_00;
  int a4;
  int a5;
  int a6;
  int a7;
  
  /* the five actors walked to the places at +0x14 (r15+0..16 in the original; 11 Nov 2026: never set) */
  pipe_frame[0] = 0x3d;
  pipe_frame[1] = 0x1f;
  pipe_frame[2] = 0x20;
  pipe_frame[3] = 0x2b;
  pipe_frame[4] = 0x28;
  a4 = 0x3d;
  a5 = 0x1f;
  a6 = 0x20;
  a7 = 0x2b;
  (*(undefined4 *)((u8 *)pipe_frame + 0x14)) = 0x430;
  (*(undefined4 *)((u8 *)pipe_frame + 0x18)) = 0x2b0;
  (*(undefined4 *)((u8 *)pipe_frame + 0x1C)) = 0x3f0;
  (*(undefined4 *)((u8 *)pipe_frame + 0x28)) = 0x290;
  (*(undefined4 *)((u8 *)pipe_frame + 0x2C)) = 0x410;
  (*(undefined4 *)((u8 *)pipe_frame + 0x3C)) = 0;
  a1 = 0x245000;
  dVar2 = 0x60623c0;
  (*(undefined4 *)((u8 *)pipe_frame + 0x20)) = (*(undefined4 *)((u8 *)pipe_frame + 0x18));
  (*(undefined4 *)((u8 *)pipe_frame + 0x24)) = (*(undefined4 *)((u8 *)pipe_frame + 0x14));
  (*(undefined4 *)((u8 *)pipe_frame + 0x30)) = (*(undefined4 *)((u8 *)pipe_frame + 0x28));
  (*(undefined4 *)((u8 *)pipe_frame + 0x34)) = (*(undefined4 *)((u8 *)pipe_frame + 0x1C));
  (*(undefined4 *)((u8 *)pipe_frame + 0x38)) = (*(undefined4 *)((u8 *)pipe_frame + 0x28));
  x012_range_from_cost(0x60623c0,0x245000);
  (*(volatile u32 *)0x06023AF4) = 0x3c;
  iVar1 = x012_occ_build();
  *(undefined1 *)(iVar1 + 0x5d) = 0;
  a3 = (*(s16 *volatile *)0x0603CA80);
  dVar2 = 0x603ca80;
  (*(s16 *volatile *)0x0603CA80)[1] = 0;
  *(*(u16 *volatile *)0x0603CA20) = *a3;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  s1st_load_wait();
  x012_battle_tables_mask(0x60623d4);
  iVar1 = (*(volatile u32 *)0x06023AF4);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  (*(volatile u32 *)0x06023B04) = 0x9bd;
  x012_cost_fill(0x1e,iVar1,dVar2,(int)a3,a4,a5);
  x012_e36(7,2);
  dVar2 = 0x2b00000;
  x012_AI(7,0x4100000,0x2b00000,(int)a3,a4);
  x012_cell_taken(0xc80000,0x50);
  x012_unit_slot_flags(7);
  a3_00 = 5;
  a2 = 0;
  f_0605E270(&(*(undefined4 *)((u8 *)pipe_frame + 0x14)),&(*(u8 *)((u8 *)pipe_frame + 0x0)), 0x0, 0x5);
  iVar1 = 1;
  x012_e36(7,1);
  x012_cost_fill(0x14,iVar1,a2,a3_00,a4,a5);
  iVar1 = 3;
  x012_e36(0x3d,3);
  x012_unit_set_ai_mode(0x3d);
  a1_00 = 0x80;
  x012_e19(0x3d,0x80);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x1f, 0x2);
  x012_ai_return_home(0x1f,iVar1,a2,a3_00,a4);
  iVar1 = a1_00;
  x012_e19(0x1f,0x80);
  x012_cost_fill(0x10,iVar1,a2,a3_00,a4,a5);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x20, 0x1);
  x012_ai_return_home(0x20,iVar1,a2,a3_00,a4);
  x012_unit_set_trigger_mask(0x20,0x3d);
  x012_e19(0x20,0x80);
  iVar1 = 0x2b;
  x012_monster(0x28,0x2b,a2,a3_00,a4,a5,a6,a7);
  x012_cost_fill(0x14,iVar1,a2,a3_00,a4,a5);
  x012_unit_set_trigger_mask(0x28,0x3d);
  iVar1 = 0x3d;
  x012_unit_set_trigger_mask(0x2b,0x3d);
  x012_cost_fill(10,iVar1,a2,a3_00,a4,a5);
  x012_e19(0x28,0x80);
  x012_unit_has_held_triggers(0x2b, 0x1);
  iVar1 = a1_00;
  x012_e19(0x2b,0x80);
  x012_ai_return_home(0x2b,iVar1,a2,a3_00,a4);
  x012_unit_set_trigger_mask(0x3d,0x2b);
  iVar1 = 4;
  x012_e36(0x3d,4);
  x012_unit_set_ai_mode(0x3d);
  x012_e19(0x3d,0x80);
  iVar1 = 0x1f;
  x012_monster(7,0x1f,a2,a3_00,a4,a5,a6,a7);
  x012_cost_fill(0x14,iVar1,a2,a3_00,a4,a5);
  x012_unit_set_trigger_mask(7,0x3d);
  x012_unit_set_trigger_mask(0x1f,0x3d);
  iVar1 = a1_00;
  x012_e19(0x1f,0x80);
  x012_cost_fill(0x14,iVar1,a2,a3_00,a4,a5);
  x012_unit_set_trigger_mask(0x3d,7);
  x012_e36(7,3);
  iVar1 = 3;
  x012_e36(0x1f,3);
  x012_unit_set_ai_mode(0x1f);
  x012_cost_fill(10,iVar1,a2,a3_00,a4,a5);
  iVar1 = 0x28;
  x012_unit_set_trigger_mask(0x3d,0x28);
  x012_cost_fill(0x14,iVar1,a2,a3_00,a4,a5);
  x012_unit_set_trigger_mask(0x28,0x3d);
  x012_unit_set_trigger_mask(0x2b,0x3d);
  x012_e36(0x28,3);
  iVar1 = 3;
  x012_e36(0x2b,3);
  x012_unit_set_ai_mode(0x2b);
  x012_cost_fill(10,iVar1,a2,a3_00,a4,a5);
  x012_unit_set_trigger_mask(0x3d,0x20);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x20, 0x1);
  x012_ai_return_home(0x20,iVar1,a2,a3_00,a4);
  x012_e36(0x20,4);
  x012_e19(0x20,0x80);
  x012_ai_trigger_param(0x20,4);
  iVar1 = 3;
  x012_e36(0x3d,3);
  x012_unit_set_ai_mode(0x3d);
  x012_unit_slot_param(0x3d, 0x0);
  x012_e19(0x3d,0x80);
  x012_cost_fill(0x14,a1_00,a2,a3_00,a4,a5);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x3d, 0x1);
  x012_ai_return_home(0x3d,iVar1,a2,a3_00,a4);
  x012_unit_slot_param(7, 0x0);
  x012_unit_slot_param(0x1f, 0x0);
  x012_unit_slot_param(0x28, 0x0);
  x012_unit_slot_param(0x2b, 0x0);
  x012_e19(0x3d,0x80);
  iVar1 = 3;
  x012_e36(7,3);
  x012_unit_set_ai_mode(7);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 3;
  return;
}

ORIG(0x0605E6CC) void f_0605E6CC(void)
{
  u32 pipe_frame[15];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  dword dVar2;
  dword a1;
  undefined2 *a3;
  int a3_00;
  int a1_00;
  int a4;
  int a5;
  int a6;
  int a7;
  
  /* the five actors f_0605E348 is given (r15+0..16 in the original; 11 Nov 2026: never set) */
  pipe_frame[0] = 0x1f;
  pipe_frame[1] = 0x3d;
  pipe_frame[2] = 0x28;
  pipe_frame[3] = 0x20;
  pipe_frame[4] = 0x2b;
  a4 = 0x1f;
  a5 = 0x3d;
  a6 = 0x28;
  a7 = 0x20;
  a1 = 0x245000;
  dVar2 = 0x6062464;
  x012_range_from_cost(0x6062464,0x245000);
  (*(volatile u32 *)0x06023AF4) = 0x3c;
  iVar1 = x012_occ_build();
  *(undefined1 *)(iVar1 + 0x5d) = 0;
  a3 = (*(s16 *volatile *)0x0603CA80);
  dVar2 = 0x603ca80;
  (*(s16 *volatile *)0x0603CA80)[1] = 0xa000;
  *(*(u16 *volatile *)0x0603CA20) = *a3;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  s1st_load_wait();
  x012_battle_tables_mask(0x6062478);
  (*(volatile u32 *)0x06023B04) = 0x9c7;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  iVar1 = 0x3c;
  x012_cell_taken(0x960000,0x3c);
  x012_cost_fill(0x3c,iVar1,dVar2,(int)a3,a4,a5);
  iVar1 = 3;
  x012_e36(0x28,3);
  x012_unit_set_ai_mode(0x28);
  a1_00 = 0x80;
  x012_e19(0x28,0x80);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x20, 0x1);
  x012_ai_return_home(0x20,iVar1,dVar2,(int)a3,a4);
  x012_e36(0x20,3);
  x012_e19(0x20,0x80);
  iVar1 = 3;
  x012_ai_trigger_param(0x20,3);
  x012_cost_fill(0x1e,iVar1,dVar2,(int)a3,a4,a5);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x3d, 0x1);
  x012_ai_return_home(0x3d,iVar1,dVar2,(int)a3,a4);
  x012_unit_slot_param(0x3d, 0x4000);
  dVar2 = 0x5d00000;
  iVar1 = 1;
  x012_ai_return_home_ex(0x6100000,-1,0x5d00000,1,a4,a5);
  x012_occ_clear();
  x012_ai_strategy_magic(0x3e,1,dVar2,iVar1,a4,a5);
  x012_e19(0x3d,0x80);
  x012_AI(0x3e,0x5100000,0x5900000,iVar1,a4);
  x012_unit_slot_flags(0x3e);
  dVar2 = 0x4d00000;
  x012_AI(0x3e,0x4d00000,0x5100000,iVar1,a4);
  x012_unit_slot_flags(0x3e);
  x012_AI(0x3e,0x4500000,0x4d00000,iVar1,a4);
  x012_unit_slot_flags(0x3e);
  x012_e19(0x3d,0x80);
  a3_00 = 1;
  dVar2 = 0x5900000;
  x012_ai_return_home_ex(0x2b00000,-1,0x5900000,1,a4,a5);
  x012_occ_clear();
  x012_ai_strategy_magic(7,1,dVar2,a3_00,a4,a5);
  iVar1 = 0x1f;
  x012_monster(7,0x1f,dVar2,a3_00,a4,a5,a6,a7);
  x012_cost_fill(0x14,iVar1,dVar2,a3_00,a4,a5);
  x012_unit_set_trigger_mask(7,0x3d);
  iVar1 = 0x3d;
  x012_unit_set_trigger_mask(0x1f,0x3d);
  x012_cost_fill(0x14,iVar1,dVar2,a3_00,a4,a5);
  iVar1 = 0;
  FUN_06070474(0x1f, 0x0);
  x012_cost_fill(0x10,iVar1,dVar2,a3_00,a4,a5);
  x012_unit_has_held_triggers(0x1f, 0x1);
  x012_e19(0x1f,0x80);
  x012_ai_return_home(0x1f,a1_00,dVar2,a3_00,a4);
  x012_unit_set_trigger_mask(0x3d,0x1f);
  x012_e19(0x3d,0x80);
  x012_unit_has_held_triggers(7, 0x1);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x1f, 0x1);
  x012_ai_return_home(0x1f,iVar1,dVar2,a3_00,a4);
  x012_cost_fill(0x14,iVar1,dVar2,a3_00,a4,a5);
  iVar1 = 4;
  x012_e36(0x3d,4);
  x012_unit_set_ai_mode(0x3d);
  x012_e19(0x3d,0x80);
  x012_monster(0x2b,0x28,dVar2,a3_00,a4,a5,a6,a7);
  x012_e19(0x2b,0x80);
  iVar1 = 3;
  x012_e36(0x28,3);
  x012_unit_set_ai_mode(0x28);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x2b, 0x2);
  x012_ai_return_home(0x2b,iVar1,dVar2,a3_00,a4);
  x012_unit_set_trigger_mask(0x2b,0x3d);
  x012_e19(0x2b,0x80);
  iVar1 = 4;
  x012_e36(0x3d,4);
  x012_unit_set_ai_mode(0x3d);
  x012_e19(0x3d,0x80);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x20, 0x1);
  x012_ai_return_home(0x20,iVar1,dVar2,a3_00,a4);
  x012_unit_set_trigger_mask(0x20,7);
  x012_list_spell_targets(0x20,0x80,dVar2,a3_00,a4);
  iVar1 = FUN_0607045c(7,0);
  if (iVar1 != 0) {
    (*(volatile u32 *)0x06023B04) = 0x9d3;
  }
  x012_e36(0x1f,3);
  x012_e19(0x1f,0x80);
  x012_ai_trigger_param(0x1f,3);
  (*(volatile u32 *)0x06023B04) = 0x9d4;
  iVar1 = 3;
  x012_e36(0x3d,3);
  x012_unit_set_ai_mode(0x3d);
  x012_e19(0x3d,0x80);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x3d, 0x2);
  x012_ai_return_home(0x3d,iVar1,dVar2,a3_00,a4);
  x012_unit_slot_param(0x3d, 0x0);
  x012_e19(0x3d,0x80);
  iVar1 = 3;
  x012_e36(7,3);
  x012_unit_set_ai_mode(7);
  x012_e36(0x20,3);
  x012_e36(0x2b,3);
  x012_e36(0x28,3);
  iVar1 = 3;
  x012_e36(0x1f,3);
  x012_unit_set_ai_mode(0x1f);
  f_0605E348(&(*(u8 *)((u8 *)pipe_frame + 0x0)),5);
  x012_e36(7,2);
  x012_AI(7,0x2700000,0x5f00000,a3_00,a4);
  x012_unit_slot_flags(7);
  x012_e36(7,1);
  x012_e36(7,2);
  x012_AI(7,0x2700000,0x6300000,a3_00,a4);
  x002_flag_set(0x11a);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  return;
}

