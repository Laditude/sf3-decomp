/* X1BTL213.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_06060984 ((s32 (*)())FN(0x06060984))
undefined4 f_0605E204(void);
undefined4 f_0605E224(void);
undefined4 f_060607A0(short param_1);
bool f_060607E0(short param_1);
undefined4 f_060608D0(void);
undefined1 f_060608F4(undefined2 *param_1,int param_2,int param_3);

ORIG(0x0605E204) undefined4 f_0605E204(void)
{
  x002_force_nibble_set(0x1c,0);
  x002_force_party_resize(0xc);
  return 0;
}

ORIG(0x0605E224) undefined4 f_0605E224(void)
{
  x002_force_nibble_set(0x1c,0);
  x002_force_party_resize(0xc);
  return 0;
}

ORIG(0x060607A0) undefined4 f_060607A0(short param_1)
{
  int iVar1;
  
  if ((param_1 == 0x8b) && (iVar1 = x002_get_unit_record(7), *(byte *)(iVar1 + 0x98) < 0x80)) {
    x012_unit_set_ai_mode(0x8b,1);
  }
  return 0;
}

ORIG(0x060607E0) bool f_060607E0(short param_1)
{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = (int)param_1;
  switch(iVar1) {
  case 0x82:
  case 0x92:
  case 0x93:
    iVar1 = x002_get_unit_record(iVar1);
    if (*(byte *)(iVar1 + 0x98) < 0x80) {
      return false;
    }
    uVar2 = 4;
    break;
  default:
    return false;
  case 0x8e:
  case 0x8f:
    iVar1 = x002_get_unit_record(iVar1);
    if (*(byte *)(iVar1 + 0x98) < 0x80) {
      return false;
    }
    uVar2 = 3;
    break;
  case 0x90:
  case 0x91:
    iVar1 = x002_get_unit_record(iVar1);
    if (*(byte *)(iVar1 + 0x98) < 0x80) {
      return false;
    }
    uVar2 = 5;
  }
  iVar1 = f_06060984(uVar2,0x1f);
  return iVar1 == 1;
}

ORIG(0x060608D0) undefined4 f_060608D0(void)
{
  x002_flag_set(0x139);
  return 1;
}

ORIG(0x060608F4) undefined1 f_060608F4(undefined2 *param_1,int param_2,int param_3)
{
  int iVar1;
  undefined1 uVar2;
  
  iVar1 = x002_get_unit_record(7);
  uVar2 = 0;
  if (0x7f < *(byte *)(iVar1 + 0x98)) {
    iVar1 = x002_flag_test(0x210);
    if (((iVar1 == 0) && (iVar1 = x002_flag_test(0x211), iVar1 == 0)) &&
       (iVar1 = x002_flag_test(0x216), iVar1 == 0)) {
      return 0;
    }
    iVar1 = x012_unit_place(0x1f,param_2,param_3,1);
    uVar2 = 0;
    if ((short)iVar1 == 1) {
      *param_1 = 0x1f;
      param_1[1] = 0xffff;
      uVar2 = 1;
    }
  }
  return uVar2;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
undefined4 f_0605E24C(undefined4 param_1,undefined4 param_2,int param_3,int param_4);

ORIG(0x0605E24C) undefined4 f_0605E24C(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  dword dVar2;
  
  iVar1 = x002_flag_test(0x280);
  dVar2 = 0x9a0;
  if (iVar1 != 0) {
    dVar2 = 0x9a1;
  }
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = dVar2;
  x012_e19(0x3c,0x80);
  x002_cutscene_end();
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x007_unit_sprite_refresh ((s32 (*)())0x060545F0)
undefined4 f_0605E2A4(int param_1);
void f_0605E2E8(void);

ORIG(0x0605E2A4) undefined4 f_0605E2A4(int param_1)
{
  /* funcdiff: --stub 0605E2E8=0 --nargs 0605E2E8=0 */
  /* the cutscene child is a long sequence tested on its own; here only the call is compared */
  int iVar1;
  undefined4 uVar2;
  
  if (param_1 == 1) {
    iVar1 = x002_flag_test(0x280);
    uVar2 = 0;
    if (iVar1 == 0) {
      ((s32 (*)())f_0605E2E8)();
      x002_flag_set(0x280);
      uVar2 = 1;
    }
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}

ORIG(0x0605E2E8) void f_0605E2E8(void)
{
  /* funcdiff: --stub 06070000=0,06070030=0,06070150=0x060E0000,060700E4=0,060701A4=0,0607027C=0,060701E0=0,06070180=0,06070210=0,060701F8=0,060701B0=0,060701BC=0,060700D8=0,0607024C=0,0607045C=0,06070084=0,0602A330=0,0602A33C=0,0602A00C=0,0602A084=0x060E0000,060545F0=0,0603C954=0,060120D8=0 --nargs 06070000=1,06070030=2,06070150=1,060700E4=2,060701A4=3,0607027C=4,060701E0=2,06070180=1,06070210=2,060701F8=2,060701B0=2,060701BC=1,060700D8=2,0607024C=2,0607045C=2,06070084=2,0602A330=0,0602A33C=0,0602A00C=1,0602A084=1,060545F0=1,0603C954=2,060120D8=0 */
  /* cutscene: the engine calls are stubbed so the grid runs the whole sequence; the stubs compare each call's arguments */
  int rec;

  x002_cutscene_begin();
  x012_range_from_cost(0x6060d78,0x2d0000);
  s1st_load_wait();
  x005_obj_set_sprite(x012_unit_path_to(0x14),-1);
  x012_cost_fill(10);
  *(undefined1 *)(x012_unit_path_to(7) + 0x5c) = 0;
  x012_ai_strategy_item(7,0x3300000,0x3700000);
  (*(volatile u32 *)0x06023B04) = 0x990;
  x012_e19(7,0x80);
  *(undefined1 *)(x012_unit_path_to(7) + 0x5c) = 1;
  x012_e19(0x14,0x80);
  x012_ai_return_home_ex(0x3700000,-1,0x3500000,1);
  x012_cost_fill(0x14);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xa000;
  x012_unit_has_held_triggers(7, 0x1);
  x012_ai_return_home(7);
  x012_cost_fill(0x14);
  x012_e19(0x3c,0x80);
  x012_unit_slot_param(7, -0x4000);
  x012_cost_fill(8);
  x012_unit_slot_param(7, -0x8000);
  x012_cost_fill(8);
  x012_unit_slot_param(7, 0x4000);
  x012_cost_fill(0x14);
  x012_unit_has_held_triggers(7, 0x1);
  x012_ai_return_home(7);
  x012_unit_set_trigger_mask(7,0x14);
  x012_unit_set_trigger_mask(0x14,7);
  x012_unit_set_trigger_mask(0x16,7);
  x012_unit_set_trigger_mask(0x15,7);
  x012_unit_set_trigger_mask(0x17,7);
  x012_cost_fill(10);
  x012_e36(7,3);
  x012_unit_set_ai_mode(7);
  x012_e19(7,0x80);
  x012_e36(7,4);
  x012_unit_set_ai_mode(7);
  x012_cost_fill(10);
  x012_e19(7,0x80);
  x012_e19(0x3c,0x80);
  x012_e36(7,3);
  x012_unit_set_ai_mode(7);
  x012_e19(0x3c,0x80);
  x012_unit_slot_param(7, 0x4000);
  x012_cost_fill(8);
  x012_unit_slot_param(7, 0x2000);
  x012_cost_fill(8);
  x012_unit_slot_param(7, 0x0);
  x012_cost_fill(0x14);
  x012_unit_slot_param(7, -0x2000);
  x012_cost_fill(8);
  x012_unit_slot_param(7, -0x4000);
  x012_cost_fill(8);
  x012_unit_slot_param(7, -0x6000);
  x012_cost_fill(8);
  x012_unit_slot_param(7, -0x4000);
  x012_cost_fill(8);
  x012_unit_slot_param(7, 0x0);
  x012_cost_fill(8);
  x012_e36(7,3);
  x012_unit_set_ai_mode(7);
  x012_e19(7,0x80);
  x012_unit_set_trigger_mask(7,0x14);
  x012_cost_fill(10);
  x012_unit_has_held_triggers(7, 0x2);
  x012_ai_return_home(7);
  x012_e19(7,0x80);
  x012_e36(7,3);
  x012_unit_set_ai_mode(7);
  x012_list_spell_targets(7,0x80);
  x012_ai_strategy_magic(0x14,1);
  x012_cost_fill(0xf);
  if (((s32 (*)())0x0607045C)(0x14,-1) == 0) {
    (*(volatile u32 *)0x06023B04) = 0x99a;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x99b;
  }
  x012_ai_return_home_ex(0x3500000,-1,0x3500000,1);
  x007_unit_sprite_refresh(0x14);
  x007_unit_sprite_refresh(0x1f);
  x002_scene_load_files(99);
  x012_cost_fill(10);
  x012_e36(7,4);
  x012_unit_set_ai_mode(7);
  x012_e19(7,0x80);
  (*(volatile u32 *)0x06023B04) = 0x99c;
  x012_unit_has_held_triggers(7, 0x1);
  x012_ai_return_home(7);
  x012_e19(7,0x80);
  x012_e19(0x3c,0x80);
  x012_unit_has_held_triggers(7, 0x1);
  x012_ai_return_home(7);
  x012_e36(7,3);
  x012_unit_set_ai_mode(7);
  x012_e19(7,0x80);
  x012_map_terrain(7,1);
  x012_unit_has_held_triggers(7, 0x1);
  x012_ai_return_home(7);
  x012_unit_slot_param(7, -0x8000);
  x012_cost_fill(0x14);
  x012_unit_set_trigger_mask(7,0x14);
  x012_cost_fill(10);
  x012_e19(7,0x80);
  rec = x002_get_unit_record(7);
  *(undefined1 *)(rec + 0x96) = 0;
  rec = x002_get_unit_record(7);
  *(undefined1 *)(rec + 0x97) = 0;
  x002_cutscene_end();
}

