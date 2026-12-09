/* X1BTL63.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#include "rogan_joins.h"    /* OPT_ROGAN_JOINS: Rogan joins Medion's force in the saved departure (ROGAN_MAKE_MEMBER, the joined flag, his two lines) */

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605E06C ((s32 (*)())FN(0x0605E06C))
undefined4 f_0605E144(void);
void f_0605E1B4(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
void f_0605E2B0(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
void f_0605F230(void);

ORIG(0x0605E144) undefined4 f_0605E144(void)
{
  code *pcVar1;
  
  x002_cutscene_begin();
  switch(*(undefined2 *)((*(volatile u32 *)0x0602A054) + 0x12)) {
  case 1:
    pcVar1 = (code *)FN(0x0605E1B4);
    break;
  case 2:
    ((s32 (*)())f_0605E2B0)();
  case 5:
    pcVar1 = (code *)FN(0x0605E3AC);
    break;
  default:
    goto switchD_0605e164_caseD_3;
  case 6:
    pcVar1 = (code *)FN(0x0605F590);
  }
  (*pcVar1)();
switchD_0605e164_caseD_3:
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E1B4) void f_0605E1B4(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  dword dVar1;
  dword a2;
  int unaff_r14;
  int in_pr;
  
  x002_prefetch_exit(2);
  dVar1 = 0x60620d0;
  x012_path_dirs(0x14,0x60620d0,param_3,param_4);
  x012_ai_return_home(0x14,dVar1,param_3,param_4);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x012_path_dirs(0x14,0x606209c,param_3,param_4);
  x012_unit_path_to_partial(0x14,0x20000,0x10000,param_4);
  x012_e36(0x14,2);
  dVar1 = 0x5900000;
  x012_AI(0x14,0x5900000,0x5d00000,param_4);
  x012_unit_slot_flags(0x14);
  x012_e36(0x14,1);
  x012_e36(0x14,2);
  a2 = 0x6500000;
  x012_AI(0x14,0x5900000,0x6500000,param_4);
  x012_cost_fill(0x3c,dVar1,a2,param_4);
  dVar1 = 0x60620d0;
  x012_path_dirs(0x14,0x60620d0,a2,param_4);
  x012_cost_fill(10,dVar1,a2,param_4);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
  return;
}

ORIG(0x0605E2B0) void f_0605E2B0(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  dword dVar1;
  dword a2;
  int unaff_r14;
  int in_pr;
  
  x002_prefetch_exit(1);
  dVar1 = 0x60620d0;
  x012_path_dirs(0x14,0x60620d0,param_3,param_4);
  x012_ai_return_home(0x14,dVar1,param_3,param_4);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x012_path_dirs(0x14,0x606209c,param_3,param_4);
  x012_unit_path_to_partial(0x14,0x20000,0x10000,param_4);
  x012_e36(0x14,2);
  a2 = 0x5d00000;
  x012_AI(0x14,0x5900000,0x5d00000,param_4);
  x012_unit_slot_flags(0x14);
  x012_e36(0x14,1);
  x012_e36(0x14,2);
  dVar1 = 0x5300000;
  x012_AI(0x14,0x5300000,0x5d00000,param_4);
  x012_cost_fill(0x3c,dVar1,a2,param_4);
  dVar1 = 0x60620d0;
  x012_path_dirs(0x14,0x60620d0,a2,param_4);
  x012_cost_fill(10,dVar1,a2,param_4);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  return;
}

ORIG(0x0605F230) void f_0605F230(void)
{
  (*(volatile u32 *)0x06023B04) = 0x98e;
  x012_e36(0x3e,2);
  x012_AI(0x3e,0x3300000,0x2400000);
  x012_unit_slot_flags(0x3e);
  x012_e36(0x3e,1);
  x012_e36(0x3e,2);
  x012_AI(0x3e,0x2d00000,0x2800000);
  x012_cost_fill(0x14);
  x012_e36(0x3f,2);
  x012_AI(0x3f,0x3300000,0x2400000);
  x012_unit_slot_flags(0x3f);
  x012_unit_set_trigger_mask(0x3f,0x14);
  x012_e36(0x3f,3);
  x012_unit_set_ai_mode(0x3f,3);
  x012_e19(0x3f,0x80);
  x012_e36(0x3f,2);
  x012_AI(0x3f,0x2c00000,0x2600000);
  f_0605E06C();
  x012_unit_slot_param(0x3e,0x2000);
  x012_unit_slot_param(0x3f,0x2000);
  x012_ai_strategy_magic(0x3d,1);
  x012_occ_clear();
  x012_unit_slot_param(0x14,0x0);
  x012_unit_has_held_triggers(0x17, 0x1);
  x012_ai_return_home(0x17);
  x012_unit_set_trigger_mask(0x17,0x14);
  x012_e19(0x17,0x80);
  x012_unit_set_trigger_mask(0x16,0x17);
  x012_unit_has_held_triggers(0x16, 0x1);
  x012_ai_return_home(0x16);
  x012_e19(0x16,0x80);
  x012_e19(0x3e,0x80);
  x012_unit_has_held_triggers(0x14, 0x1);
  x012_unit_has_held_triggers(0x15, 0x1);
  x012_unit_has_held_triggers(0x16, 0x1);
  x012_unit_has_held_triggers(0x17, 0x1);
  x012_unit_has_held_triggers(0x24, 0x1);
  x012_unit_has_held_triggers(0x25, 0x1);
  x012_unit_has_held_triggers(0x3d, 0x1);
  x012_ai_return_home(0x3d);
  x012_unit_set_trigger_mask(0x15,0x14);
  x012_e36(0x15,4);
  x012_unit_set_ai_mode(0x15,4);
  x012_e19(0x15,0x80);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#undef f_0605E06C
void f_0605E06C(int param_1,int param_2,int param_3,int param_4);
void f_0605E54C(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
void f_0605EFFC(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
void f_0605F3C8(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
void f_0605F43C(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
void f_0605F590(void);
void f_0605F690(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
void f_0605FA74(undefined4 param_1,undefined4 param_2,int param_3,int param_4);

ORIG(0x0605E06C) void f_0605E06C(int param_1,int param_2,int param_3,int param_4)
{
  int *piVar1;
  dword a1;
  dword a2;

  int a0;
  int iVar2;
  int *piVar3;


  
  iVar2 = 0;
  piVar1 = (int *)0x6062164;
  piVar3 = &(*(volatile u32 *)0x06062160);
  do {
    a0 = iVar2 + 0x41;
    x012_unit_path_to_partial(a0,0x80000,0x40000,param_4);
    a2 = 0x1e00000;
    x012_ai_strategy_item(a0,0x3300000,0x1e00000);
    a1 = 0x6062104;
    x012_path_dirs(a0,0x6062104);
    x012_ai_return_home(a0);
    x012_e36(a0,2);
    x012_AI(a0,*piVar3 * 0x200000,*piVar1 * 0x200000);
    piVar3 = piVar3 + 2;
    iVar2 = iVar2 + 1;
    piVar1 = piVar1 + 2;
  } while (iVar2 < 5);
  iVar2 = 0;
  do {
    x012_unit_slot_flags(iVar2 + 0x41);
    x012_unit_slot_param(iVar2 + 0x41, 0x2000);
    iVar2 = iVar2 + 1;
  } while (iVar2 < 5);
  return;
}

ORIG(0x0605E54C) void f_0605E54C(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  undefined2 *puVar1;
  undefined2 *puVar2;
  int iVar3;
  int iVar4;
  dword dVar5;
  dword dVar6;
  dword a3;
  dword dVar7;
  dword a2;




  
  iVar4 = 0;
  iVar3 = 0x14;
  x012_ai_strategy_magic(0x14,0,param_3,param_4);
  puVar2 = (*(s16 *volatile *)0x0603CA80);
  a3 = 0x603ca20;
  (*(s16 *volatile *)0x0603CA80)[1] = 0x8000;
  puVar1 = (*(u16 *volatile *)0x0603CA20);
  (*(u16 *volatile *)0x0603CA20)[1] = 0x8000;
  *puVar1 = *puVar2;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  iVar3 = x012_occ_build();
  *(undefined1 *)(iVar3 + 0x5d) = 0;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  (*(s16 *volatile *)0x0603CA80)[1] = 0xe000;
  x012_e36(0x14,2);
  dVar6 = 0x2800000;
  x012_AI(0x14,0x3300000,0x2800000);
  x012_unit_slot_flags(0x14);
  iVar3 = 1;
  x012_e36(0x14,1);
  x012_cost_fill(0x1e);
  iVar4 = 1;
  x012_unit_has_held_triggers(0x14, 0x1);
  x012_cost_fill(0xc);
  iVar3 = x012_unit_path_to(0x14);
  if (iVar3 != 0) {
    dVar6 = *(dword *)(iVar3 + 0x14);
    iVar4 = *(int *)(iVar3 + 0xc);
    x012_ai_strategy_item(0x15,iVar4,dVar6);
  }
  iVar3 = x012_unit_path_to(0x14);
  if (iVar3 != 0) {
    dVar6 = *(dword *)(iVar3 + 0x14);
    iVar4 = *(int *)(iVar3 + 0xc);
    x012_ai_strategy_item(0x16,iVar4,dVar6);
  }
  iVar3 = x012_unit_path_to(0x14);
  if (iVar3 != 0) {
    dVar6 = *(dword *)(iVar3 + 0x14);
    iVar4 = *(int *)(iVar3 + 0xc);
    x012_ai_strategy_item(0x17,iVar4,dVar6);
  }
  iVar3 = x012_unit_path_to(0x14);
  if (iVar3 != 0) {
    dVar6 = *(dword *)(iVar3 + 0x14);
    iVar4 = *(int *)(iVar3 + 0xc);
    x012_ai_strategy_item(0x3d,iVar4,dVar6);
  }
  iVar3 = x012_unit_path_to(0x14);
  if (iVar3 != 0) {
    dVar6 = *(dword *)(iVar3 + 0x14);
    iVar4 = *(int *)(iVar3 + 0xc);
    x012_ai_strategy_item((*(volatile u32 *)0x06063624),iVar4,dVar6);
  }
  iVar3 = x012_unit_path_to(0x15);
  a2 = 0x2700000;
  dVar5 = 0x3100000;
  *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) & 0xfe;
  dVar6 = a2;
  x012_AI(0x15,0x3100000,0x2700000);
  iVar3 = x012_unit_path_to((*(volatile u32 *)0x06063624));
  dVar5 = 0x2600000;
  *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) & 0xfe;
  dVar6 = 0x3300000;
  x012_AI((*(volatile u32 *)0x06063624),0x3300000,0x2600000);
  iVar3 = x012_unit_path_to(0x17);
  dVar7 = 0x2500000;
  dVar5 = 0x3100000;
  *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) & 0xfe;
  dVar6 = dVar7;
  x012_AI(0x17,0x3100000,0x2500000);
  iVar3 = x012_unit_path_to(0x16);
  dVar6 = 0x3500000;
  *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) & 0xfe;
  x012_AI(0x16,0x3500000,0x2500000);
  iVar3 = x012_unit_path_to(0x3d);
  dVar6 = 0x3500000;
  *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) & 0xfe;
  x012_AI(0x3d,0x3500000,0x2700000);
  x012_unit_slot_flags(0x3d);
  x012_cost_fill(1);
  iVar3 = x012_unit_path_to(0x3d);
  *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) | 1;
  x012_e36(0x15,1);
  x012_e36(0x16,1);
  x012_e36((*(volatile u32 *)0x06063624),1);
  x012_e36(0x17,1);
  x012_unit_slot_param(0x15, 0x0);
  x012_unit_slot_param(0x16, 0x0);
  x012_unit_slot_param(0x17, 0x0);
  x012_unit_slot_param((*(volatile u32 *)0x06063624), 0x0);
  x012_unit_slot_param(0x3d, 0x0);
  (*(volatile u32 *)0x06023B04) = 0x966;
  iVar3 = 1;
  x012_unit_has_held_triggers(0x17, 0x1);
  x012_cost_fill(10);
  iVar4 = 0x80;
  x012_e19(0x17,0x80);
  iVar3 = 3;
  x012_e36(0x1b,3);
  x012_unit_set_ai_mode(0x1b);
  iVar3 = 1;
  x012_unit_has_held_triggers(0x16, 0x1);
  x012_ai_return_home(0x16);
  iVar3 = iVar4;
  x012_e19(0x16,0x80);
  x012_cost_fill(10);
  iVar3 = 0x15;
  x012_monster(0x14,0x15);
  x012_cost_fill(0x14);
  x012_unit_set_trigger_mask(0x14,0x40);
  x012_unit_set_trigger_mask(0x15,0x40);
  x012_e36(0x14,3);
  iVar3 = 3;
  x012_e36(0x15,3);
  x012_unit_set_ai_mode(0x15);
  iVar3 = 3;
  x012_e36(0x40,3);
  x012_unit_set_ai_mode(0x40);
  x012_e19(0x40,0x80);
  x012_unit_has_held_triggers(0x15, 0x1);
  x012_unit_has_held_triggers((*(volatile u32 *)0x06063624), 0x1);
  iVar3 = 1;
  x012_unit_has_held_triggers(0x14, 0x1);
  x012_ai_return_home(0x14);
  iVar3 = 0x15;
  x012_monster(0x14,0x15);
  x012_cost_fill(0x18);
  x012_unit_set_trigger_mask(0x14,0x1b);
  x012_unit_set_trigger_mask(0x15,0x1b);
  iVar3 = 4;
  x012_e36(0x1b,4);
  x012_unit_set_ai_mode(0x1b);
  x012_e19(0x1b,0x80);
  iVar3 = 0x40;
  x012_unit_set_trigger_mask(0x1b,0x40);
  x012_cost_fill(10);
  iVar3 = 1;
  x012_unit_has_held_triggers(0x40, 0x1);
  x012_ai_return_home(0x40);
  x012_e19(0x1b,0x80);
  iVar3 = 4;
  x012_e36(0x40,4);
  x012_unit_set_ai_mode(0x40);
  x012_e19(0x40,0x80);
  x012_unit_set_trigger_mask(0x1b,0x14);
  x012_e19(0x1b,0x80);
  iVar3 = 1;
  x012_unit_has_held_triggers(0x40, 0x1);
  x012_ai_return_home(0x40);
  x012_unit_set_trigger_mask(0x40,0x1b);
  x012_e19(0x40,0x80);
  iVar3 = 1;
  x012_unit_has_held_triggers(0x1b, 0x1);
  x012_ai_return_home(0x1b);
  x012_unit_has_held_triggers(0x14, 0x1);
  iVar3 = 1;
  x012_unit_has_held_triggers(0x15, 0x1);
  x012_ai_return_home(0x15);
  iVar3 = 4;
  x012_e36(0x1b,4);
  x012_unit_set_ai_mode(0x1b);
  x012_e19(0x1b,0x80);
  iVar3 = 0x16;
  x012_monster(0x17,0x16);
  x012_cost_fill(0x14);
  x012_unit_set_trigger_mask(0x16,0x1b);
  iVar3 = 0x1b;
  x012_unit_set_trigger_mask(0x17,0x1b);
  x012_cost_fill(10);
  iVar3 = 4;
  x012_e36(0x1b,4);
  x012_unit_set_ai_mode(0x1b);
  x012_e19(0x1b,0x80);
  iVar3 = 1;
  x012_unit_has_held_triggers(0x3d, 0x1);
  x012_ai_return_home(0x3d);
  x012_e19(0x3d,0x80);
  x012_e19(0x15,0x80);
  iVar3 = 3;
  x012_e36(0x1b,3);
  x012_unit_set_ai_mode(0x1b);
  x012_e19(0x1b,0x80);
  ((s32 (*)())f_0605EFFC)();
  iVar3 = 1;
  x012_unit_has_held_triggers(0x40, 0x1);
  x012_ai_return_home(0x40);
  x012_unit_set_trigger_mask(0x40,0x14);
  iVar3 = 3;
  x012_e36(0x40,3);
  x012_unit_set_ai_mode(0x40);
  x012_e19(0x40,0x80);
  iVar3 = x012_unit_path_to((*(volatile u32 *)0x06063624));
  dVar5 = 0x2c00000;
  *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) & 0xfe;
  dVar6 = 0x3500000;
  x012_AI((*(volatile u32 *)0x06063624),0x3500000,0x2c00000);
  iVar3 = x012_unit_path_to(0x15);
  dVar7 = 0x2a00000;
  dVar5 = 0x3100000;
  *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) & 0xfe;
  dVar6 = dVar7;
  x012_AI(0x15,0x3100000,0x2a00000);
  iVar3 = x012_unit_path_to(0x17);
  dVar5 = 0x2800000;
  dVar6 = 0x3100000;
  *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) & 0xfe;
  x012_AI(0x17,0x3100000,0x2800000);
  iVar3 = x012_unit_path_to(0x16);
  *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) & 0xfe;
  x012_AI(0x16,0x3500000,0x2800000);
#if !OPT_ROGAN_JOINS
  x012_e36(0x40,2);
  dVar5 = 0x2400000;
  dVar6 = 0x3300000;
  x012_AI(0x40,0x3300000,0x2400000);
#endif
  iVar3 = x012_unit_path_to(0x3d);
  dVar6 = 0x3500000;
  *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) & 0xfe;
  x012_AI(0x3d,0x3500000,0x2a00000);
  x012_unit_slot_flags(0x3d);
  x012_cost_fill(1);
  iVar3 = x012_unit_path_to(0x3d);
  *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) | 1;
  x012_e36(0x15,1);
  x012_e36(0x16,1);
  x012_e36((*(volatile u32 *)0x06063624),1);
  x012_e36(0x17,1);
  x012_unit_slot_param(0x15, -0x8000);
  x012_unit_slot_param(0x16, -0x8000);
  x012_unit_slot_param(0x17, -0x8000);
  x012_unit_slot_param((*(volatile u32 *)0x06063624), -0x8000);
  x012_unit_slot_param(0x3d, -0x8000);
#if OPT_ROGAN_JOINS
  /* Rogan stays where he is, turned to Medion: he nods, joins the force ("{Rogan} the {Commander} joins the force!"), the joined
   * flag is set and he is out of the bench as every other join in S2 (X1SAR_C5), then Domaric nods as before; no walk to Domaric's
   * mark and none back */
  (*(volatile u32 *)0x06023B04) = 0x97a;           /* the message counter as the disc's own two lines leave it (rgn3: it read 0x9BB, past the bank's last string) */
  x022_actor_turn_toward(0x40,0x14);                /* export 41: the turn; x012_unit_set_trigger_mask (export 42) only waits for it */
  x012_unit_set_trigger_mask(0x40,0x14);
  x012_e36(0x40,3);
  x012_unit_set_ai_mode(0x40);
  ROGAN_MAKE_MEMBER();
  x022_join_force(ROGAN_ID,1);
  x002_flag_set(ROGAN_JOINED_FLAG);
  x002_force_unbench(ROGAN_ID);
  x022_actor_turn_toward(0x40,0x14);
  x012_unit_set_trigger_mask(0x40,0x14);
  x012_e36(0x3e,3);
  x012_unit_set_ai_mode(0x3e);
#else
  x012_unit_slot_flags(0x40);
  iVar3 = 3;
  x012_e36(0x40,3);
  x012_unit_set_ai_mode(0x40);
  iVar3 = 3;
  x012_e36(0x3e,3);
  x012_unit_set_ai_mode(0x3e);
  x012_e36(0x40,2);
  x012_AI(0x40,0x2a00000,0x2800000);
#endif
  return;
}

ORIG(0x0605EFFC) void f_0605EFFC(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  dword dVar2;


  
  x012_path_dirs(0x41,0x60620d0,param_3,param_4);
  x012_path_dirs(0x42,0x60620d0);
  x012_path_dirs(0x43,0x60620d0);
  x012_path_dirs(0x44,0x60620d0);
  x012_path_dirs(0x45,0x60620d0);
  x012_path_dirs(0x3e,0x60620d0);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x15, 0x1);
  x012_ai_return_home(0x15);
  iVar1 = 0x14;
  x012_unit_set_trigger_mask(0x15,0x14);
  x012_cost_fill(0x10);
  iVar1 = 4;
  x012_e36(0x14,4);
  x012_unit_set_ai_mode(0x14);
  dVar2 = 0x1e00000;
  x012_ai_strategy_item(0x3e,0x3300000,0x1e00000);
  x012_path_dirs(0x3e,0x606209c);
  x012_e19(0x3e,0x80);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
  x012_ai_strategy_magic(0x3e,1);
  x012_e36(0x3e,2);
  dVar2 = 0x2200000;
  x012_AI(0x3e,0x3300000,0x2200000);
  x012_unit_slot_flags(0x3e);
  x012_e36(0x3e,1);
  x012_unit_has_held_triggers(0x14, 0x1);
  x012_unit_has_held_triggers(0x15, 0x1);
  x012_unit_has_held_triggers(0x16, 0x1);
  x012_unit_has_held_triggers(0x17, 0x1);
  x012_unit_has_held_triggers(0x24, 0x1);
  x012_unit_has_held_triggers(0x25, 0x1);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x3d, 0x1);
  x012_ai_return_home(0x3d);
  x012_cost_fill(10);
  iVar1 = -0x8000;
  x012_unit_slot_param(0x14, -0x8000);
  x012_unit_slot_param(0x15,-0x8000);
  x012_cost_fill(5);
  x012_unit_slot_param(0x16,-0x8000);
  x012_unit_slot_param(0x17,-0x8000);
  x012_unit_slot_param(0x24,-0x8000);
  x012_unit_slot_param(0x25,-0x8000);
  x012_unit_slot_param(0x3d,-0x8000);
  iVar1 = 3;
  x012_e36(0x3e,3);
  x012_unit_set_ai_mode(0x3e);
  x012_e19(0x3e,0x80);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x3e, 0x1);
  x012_ai_return_home(0x3e);
  x012_e19(0x3e,0x80);
  x012_unit_slot_param(0x3e,-0x8000);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x3e, 0x1);
  x012_ai_return_home(0x3e);
  x012_e19(0x3e,0x80);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x6000;
  x012_ai_strategy_item(0x3f,0x3300000,0x1e00000);
  x012_e36(0x3f,2);
  dVar2 = 0x1e80000;
  x012_AI(0x3f,0x3300000,0x1e80000);
  x012_unit_slot_flags(0x3f);
  x012_e36(0x3f,1);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x3f, 0x1);
  x012_ai_return_home(0x3f);
  x012_e19(0x3f,0x80);
  iVar1 = 3;
  x012_e36(0x3e,3);
  x012_unit_set_ai_mode(0x3e);
  iVar1 = 0x14;
  x012_unit_set_trigger_mask(0x3e,0x14);
  x012_cost_fill(10);
  iVar1 = 3;
  x012_e36(0x3e,3);
  x012_unit_set_ai_mode(0x3e);
#if OPT_ROGAN_JOINS
  if (x002_flag_test(0x518))
    (*(volatile u32 *)0x06023B04) = ROGAN_LINE_DOMARIC;      /* the project's two lines (data/text/added_lines.csv): Domaric's, then Rogan's at the next id */
#endif
  x012_e19(0x3e,0x80);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x14, 0x1);
  x012_ai_return_home(0x14);
  return;
}

ORIG(0x0605F3C8) void f_0605F3C8(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;

  
  (*(volatile u32 *)0x06023B04) = 0x993;
  iVar1 = 3;
  x012_e36(0x25,3);
  x012_unit_set_ai_mode(0x25);
  x012_e19(0x25,0x80);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x25, 0x1);
  x012_ai_return_home(0x25);
  x012_unit_set_trigger_mask(0x25,0x14);
  x012_e19(0x25,0x80);
  x012_unit_set_trigger_mask(0x14,0x25);
  return;
}

ORIG(0x0605F43C) void f_0605F43C(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;

  int a1;



  
  (*(volatile u32 *)0x06023B04) = 0x996;
  iVar1 = 3;
  x012_e36(0x24,3);
  x012_unit_set_ai_mode(0x24);
  a1 = 0x80;
  x012_e19(0x24,0x80);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x24, 0x1);
  x012_ai_return_home(0x24);
  x012_e19(0x24,0x80);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x24, 0x1);
  x012_ai_return_home(0x24);
  x012_e19(0x24,0x80);
  x012_ai_strategy_magic(0x24,1);
  x012_unit_has_held_triggers(0x14, 0x1);
  x012_unit_has_held_triggers(0x15, 0x1);
  x012_unit_has_held_triggers(0x16, 0x1);
  x012_unit_has_held_triggers(0x17, 0x1);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x3d, 0x1);
  x012_ai_return_home(0x3d);
  x012_unit_set_trigger_mask(0x14,0x24);
  x012_unit_set_trigger_mask(0x15,0x24);
  x012_unit_set_trigger_mask(0x17,0x24);
  x012_unit_set_trigger_mask(0x16,0x24);
  iVar1 = 0x24;
  x012_unit_set_trigger_mask(0x3d,0x24);
  x012_cost_fill(0x14);
  iVar1 = 4;
  x012_e36(0x24,4);
  x012_unit_set_ai_mode(0x24);
  x012_e19(0x24,0x80);
  iVar1 = 0x16;
  x012_monster(0x17,0x16);
  x012_cost_fill(0x14);
  x012_unit_has_held_triggers(0x16, 0x1);
  iVar1 = 1;
  x012_unit_has_held_triggers(0x17, 0x1);
  x012_ai_return_home(0x17);
  x012_unit_set_trigger_mask(0x17,0x24);
  x012_unit_set_trigger_mask(0x16,0x24);
  iVar1 = 2;
  x012_unit_has_held_triggers(0x17, 0x2);
  x012_ai_return_home(0x17);
  x012_e19(0x17,0x80);
  x012_cost_fill(0x14);
  iVar1 = 3;
  x012_e36(0x24,3);
  x012_unit_set_ai_mode(0x24);
  x012_e19(0x24,0x80);
  iVar1 = 3;
  x012_e36(0x24,3);
  x012_unit_set_ai_mode(0x24);
  x012_cost_fill(0x14);
  return;
}

ORIG(0x0605F590) void f_0605F590(void)
{
  int iVar1;
  code *pcVar2;
  dword a1;

  dword a2;


  
  iVar1 = x002_flag_test(0x412);
  if (iVar1 == 0) {
    pcVar2 = (code *)FN(0x0605F690);
  }
  else {
    pcVar2 = (code *)FN(0x0605FA74);
  }
  (*pcVar2)();
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  x002_prefetch_exit(1);
  x012_unit_path_to_partial(0x14,0x40000,0x20000);
  x012_e36(0x14,2);
  a2 = 0x5d00000;
  x012_AI(0x14,0x5900000,0x5d00000);
  x012_unit_slot_flags(0x14);
  x012_e36(0x14,1);
  x012_e36(0x14,2);
  x012_AI(0x14,0x5300000,0x5d00000);
  x012_unit_slot_flags(0x14);
  x012_e36(0x14,1);
  a1 = 0x60620d0;
  x012_path_dirs(0x14,0x60620d0);
  x012_cost_fill(10);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  return;
}

ORIG(0x0605F690) void f_0605F690(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  undefined2 *puVar1;
  int iVar2;
  int iVar3;
  dword a1;
  undefined2 *a2;
  dword a2_00;
  dword a3;
  dword a2_01;







  
  x002_cutscene_begin();
  x012_range_from_cost(0x6062620,0x260530);
  s1st_load_wait();
  x012_battle_deploy(0x6062560);
  iVar3 = 0;
  iVar2 = 0x14;
  x012_ai_strategy_magic(0x14,0);
  a2 = (*(s16 *volatile *)0x0603CA80);
  a3 = 0x603ca20;
  (*(s16 *volatile *)0x0603CA80)[1] = 0;
  puVar1 = (*(u16 *volatile *)0x0603CA20);
  (*(u16 *volatile *)0x0603CA20)[1] = 0;
  *puVar1 = *a2;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  iVar2 = x012_occ_build();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  s1st_sound_cmd(0xf);
  iVar2 = (*(volatile u32 *)0x06023AF4);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  (*(s16 *volatile *)0x0603CA80)[1] = 0xa000;
  x012_cost_fill(0x1e);
  (*(volatile u32 *)0x06023B04) = 0x99d;
  x012_cost_fill(10);
  x012_unit_has_held_triggers(0x40, 0x2);
  iVar3 = 0x25;
  x012_round_begin(0x40,0x80,0x25);
  iVar2 = 4;
  x012_e36(0x24,4);
  x012_unit_set_ai_mode(0x24);
  x012_e19(0x24,0x80);
  x012_unit_has_held_triggers(0x40, 0x2);
  iVar3 = 0x25;
  x012_round_begin(0x40,0x80,0x25);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x24, 0x1);
  x012_ai_return_home(0x24);
  x012_e19(0x24,0x80);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x40, 0x1);
  x012_ai_return_home(0x40);
  iVar3 = 0x25;
  x012_round_begin(0x40,0x80,0x25);
  iVar2 = 2;
  x012_unit_has_held_triggers(0x24, 0x2);
  x012_ai_return_home(0x24);
  x012_unit_has_held_triggers(0x14, 0x2);
  x012_unit_has_held_triggers(0x15, 0x2);
  iVar2 = 2;
  x012_unit_has_held_triggers(0x3d, 0x2);
  x012_ai_return_home(0x3d);
  x012_cost_fill(10);
  iVar2 = 2;
  x012_unit_has_held_triggers(0x40, 0x2);
  x012_ai_return_home(0x40);
  iVar3 = 0x25;
  x012_round_begin(0x40,0x80,0x25);
  iVar2 = 3;
  x012_e36(0x24,3);
  x012_unit_set_ai_mode(0x24);
  iVar2 = 2;
  x012_unit_has_held_triggers(0x40, 0x2);
  x012_ai_return_home(0x40);
  iVar3 = 0x25;
  x012_round_begin(0x40,0x80,0x25);
  iVar2 = 0x15;
  x012_monster(0x14,0x15);
  x012_cost_fill(0x14);
  x012_unit_set_trigger_mask(0x14,0x40);
  x012_unit_set_trigger_mask(0x15,0x40);
  iVar2 = 2;
  x012_unit_has_held_triggers(0x40, 0x2);
  x012_ai_return_home(0x40);
  iVar3 = 0x25;
  x012_round_begin(0x40,0x80,0x25);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x40, 0x1);
  x012_ai_return_home(0x40);
  x012_ai_move_and_act
            (0x40);
  x012_cost_fill(0x14);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x24, 0x1);
  x012_ai_return_home(0x24);
  x012_cost_fill(0x14);
  iVar2 = 4;
  x012_e36(0x3e,4);
  x012_unit_set_ai_mode(0x3e);
  x012_e19(0x3e,0x80);
  x012_unit_set_trigger_mask(0x3f,0x3e);
  iVar2 = 3;
  x012_e36(0x3f,3);
  x012_unit_set_ai_mode(0x3f);
  x012_e19(0x3f,0x80);
  iVar2 = 3;
  x012_e36(0x3e,3);
  x012_unit_set_ai_mode(0x3e);
  x012_e19(0x3e,0x80);
  iVar2 = 3;
  x012_e36(0x3f,3);
  x012_unit_set_ai_mode(0x3f);
  iVar2 = 3;
  x012_e36(0x3e,3);
  x012_unit_set_ai_mode(0x3e);
  iVar2 = 2;
  x012_e36(0x3f,2);
  iVar2 = x012_unit_path_to(0x3e);
  if (iVar2 != 0) {
    x012_AI(0x3f,*(int *)(iVar2 + 0xc),*(int *)(iVar2 + 0x14));
  }
  x012_unit_slot_flags(0x3f);
  a2_01 = 0x10000000;
  x012_ai_strategy_item(0x3f,0x10000000,0x10000000);
  x012_e36(0x3e,2);
  x012_AI(0x3e,0x5900000,0x6100000);
  x012_unit_slot_flags(0x3e);
  x012_e36(0x3e,1);
  x012_e36(0x3e,2);
  a2_00 = 0x6000000;
  a1 = 0x5300000;
  x012_AI(0x3e,0x5300000,0x6000000);
  (*(s16 *volatile *)0x0603CA80)[1] = 0xe000;
  x012_cost_fill(0x1e);
  x012_ai_strategy_item(0x3e,0x10000000,0x10000000);
  x012_monster(0x14,0x15);
  x012_e36(0x14,4);
  iVar2 = 4;
  x012_e36(0x15,4);
  x012_unit_set_ai_mode(0x15);
  x012_e19(0x15,0x80);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x3d, 0x1);
  x012_ai_return_home(0x3d);
  iVar2 = 3;
  x012_e36(0x3d,3);
  x012_unit_set_ai_mode(0x3d);
  x012_e19(0x3d,0x80);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x24, 0x1);
  x012_ai_return_home(0x24);
  iVar2 = 3;
  x012_e36(0x24,3);
  x012_unit_set_ai_mode(0x24);
  x012_e19(0x24,0x80);
  iVar2 = 2;
  x012_e36(0x15,2);
  iVar2 = x012_unit_path_to(0x14);
  if (iVar2 != 0) {
    a2_01 = *(dword *)(iVar2 + 0x14);
    x012_AI(0x15,*(int *)(iVar2 + 0xc),a2_01);
  }
  iVar2 = 2;
  x012_e36(0x3d,2);
  iVar2 = x012_unit_path_to(0x14);
  if (iVar2 != 0) {
    a2_01 = *(dword *)(iVar2 + 0x14);
    x012_AI(0x3d,*(int *)(iVar2 + 0xc),a2_01);
  }
  iVar2 = 2;
  x012_e36(0x24,2);
  iVar2 = x012_unit_path_to(0x14);
  if (iVar2 != 0) {
    x012_AI(0x24,*(int *)(iVar2 + 0xc),*(int *)(iVar2 + 0x14));
  }
  x012_unit_slot_flags(0x15);
  x012_ai_strategy_item(0x15,0x10000000,0x10000000);
  x012_ai_strategy_item(0x24,0x10000000,0x10000000);
  x012_ai_strategy_item(0x3d,0x10000000,0x10000000);
  return;
}

ORIG(0x0605FA74) void f_0605FA74(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  undefined2 *puVar1;
  int iVar2;
  int a1;
  dword a1_00;
  undefined2 *a2;
  dword a2_00;
  dword a3;
  dword a2_01;







  
  x002_cutscene_begin();
  x012_range_from_cost(0x60626e8,0x260530);
  s1st_load_wait();
  x012_battle_deploy(0x6062628);
  a1 = 0;
  iVar2 = 0x14;
  x012_ai_strategy_magic(0x14,0);
  a2 = (*(s16 *volatile *)0x0603CA80);
  a3 = 0x603ca20;
  (*(s16 *volatile *)0x0603CA80)[1] = 0;
  puVar1 = (*(u16 *volatile *)0x0603CA20);
  (*(u16 *volatile *)0x0603CA20)[1] = 0;
  *puVar1 = *a2;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  iVar2 = x012_occ_build();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  s1st_sound_cmd(0xf);
  iVar2 = (*(volatile u32 *)0x06023AF4);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  (*(s16 *volatile *)0x0603CA80)[1] = 0xa000;
  x012_cost_fill(0x1e);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x14, 0x1);
  x012_cost_fill(0xc);
  (*(volatile u32 *)0x06023B04) = 0x9ab;
  iVar2 = 1;
  x012_unit_has_held_triggers(0x14, 0x1);
  x012_cost_fill(10);
  x012_unit_has_held_triggers(0x40, 0x3);
  x012_e19(0x40,0x80);
  iVar2 = 4;
  x012_e36(0x25,4);
  x012_unit_set_ai_mode(0x25);
  x012_e19(0x25,0x80);
  x012_unit_has_held_triggers(0x40, 0x3);
  x012_e19(0x40,0x80);
  x012_unit_has_held_triggers(0x40, 0x3);
  x012_e19(0x40,0x80);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x40, 0x1);
  x012_ai_return_home(0x40);
  x012_ai_move_and_act
            (0x40)
  ;
  x012_cost_fill(0x1e);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x25, 0x1);
  x012_ai_return_home(0x25);
  x012_cost_fill(0x14);
  x012_e19(0x25,0x80);
  x012_unit_has_held_triggers(0x14, 0x1);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x15, 0x1);
  x012_ai_return_home(0x15);
  x012_unit_set_trigger_mask(0x14,0x25);
  iVar2 = 0x25;
  x012_unit_set_trigger_mask(0x15,0x25);
  x012_cost_fill(10);
  x012_unit_set_trigger_mask(0x25,0x14);
  x012_e19(0x25,0x80);
  iVar2 = 3;
  x012_e36(0x25,3);
  x012_unit_set_ai_mode(0x25);
  x012_e19(0x25,0x80);
  iVar2 = 4;
  x012_e36(0x25,4);
  x012_unit_set_ai_mode(0x25);
  x012_e19(0x25,0x80);
  iVar2 = 4;
  x012_e36(0x3e,4);
  x012_unit_set_ai_mode(0x3e);
  x012_e19(0x3e,0x80);
  iVar2 = 3;
  x012_e36(0x3f,3);
  x012_unit_set_ai_mode(0x3f);
  x012_e19(0x3f,0x80);
  iVar2 = 3;
  x012_e36(0x3e,3);
  x012_unit_set_ai_mode(0x3e);
  x012_e19(0x3e,0x80);
  iVar2 = 3;
  x012_e36(0x3f,3);
  x012_unit_set_ai_mode(0x3f);
  iVar2 = 3;
  x012_e36(0x3f,3);
  x012_unit_set_ai_mode(0x3f);
  iVar2 = 3;
  x012_e36(0x3e,3);
  x012_unit_set_ai_mode(0x3e);
  iVar2 = 2;
  x012_e36(0x3f,2);
  iVar2 = x012_unit_path_to(0x3e);
  if (iVar2 != 0) {
    x012_AI(0x3f,*(int *)(iVar2 + 0xc),*(int *)(iVar2 + 0x14));
  }
  x012_unit_slot_flags(0x3f);
  a2_01 = 0x10000000;
  x012_ai_strategy_item(0x3f,0x10000000,0x10000000);
  x012_e36(0x3e,2);
  x012_AI(0x3e,0x5900000,0x6100000);
  x012_unit_slot_flags(0x3e);
  x012_e36(0x3e,1);
  x012_e36(0x3e,2);
  a2_00 = 0x6000000;
  a1_00 = 0x5300000;
  x012_AI(0x3e,0x5300000,0x6000000);
  (*(s16 *volatile *)0x0603CA80)[1] = 0xe000;
  x012_cost_fill(0x1e);
  x012_ai_strategy_item(0x3e,0x10000000,0x10000000);
  x012_monster(0x14,0x15);
  x012_e36(0x14,4);
  iVar2 = 4;
  x012_e36(0x15,4);
  x012_unit_set_ai_mode(0x15);
  x012_e19(0x15,0x80);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x3d, 0x1);
  x012_ai_return_home(0x3d);
  iVar2 = 3;
  x012_e36(0x3d,3);
  x012_unit_set_ai_mode(0x3d);
  x012_e19(0x3d,0x80);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x25, 0x1);
  x012_ai_return_home(0x25);
  iVar2 = 3;
  x012_e36(0x25,3);
  x012_unit_set_ai_mode(0x25);
  x012_e19(0x25,0x80);
  iVar2 = 3;
  x012_e36(0x14,3);
  x012_unit_set_ai_mode(0x14);
  iVar2 = 2;
  x012_e36(0x15,2);
  iVar2 = x012_unit_path_to(0x14);
  if (iVar2 != 0) {
    a2_01 = *(dword *)(iVar2 + 0x14);
    x012_AI(0x15,*(int *)(iVar2 + 0xc),a2_01);
  }
  iVar2 = 2;
  x012_e36(0x3d,2);
  iVar2 = x012_unit_path_to(0x14);
  if (iVar2 != 0) {
    a2_01 = *(dword *)(iVar2 + 0x14);
    x012_AI(0x3d,*(int *)(iVar2 + 0xc),a2_01);
  }
  iVar2 = 2;
  x012_e36(0x25,2);
  iVar2 = x012_unit_path_to(0x14);
  if (iVar2 != 0) {
    x012_AI(0x25,*(int *)(iVar2 + 0xc),*(int *)(iVar2 + 0x14));
  }
  x012_unit_slot_flags(0x15);
  x012_ai_strategy_item(0x15,0x10000000,0x10000000);
  x012_ai_strategy_item(0x3d,0x10000000,0x10000000);
  x012_ai_strategy_item(0x25,0x10000000,0x10000000);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605E3AC(void);
void f_0605EAE0(void);

ORIG(0x0605E3AC) void f_0605E3AC(void)
{
  /* funcdiff: --stub 0605E54C=0,0605F230=0,0605EFFC=0,060701E0=0,060701B0=0,06070210=0,060701F8=0,060701BC=0,06070180=0,06070060=0,06070030=0,060700E4=0,06070000=0,06070084=0 --nargs 0605E54C=0,0605F230=0,0605EFFC=1,060701E0=2,060701B0=2,06070210=2,060701F8=2,060701BC=1,06070180=1,06070060=1,06070030=2,060700E4=2,06070000=1 --stub-captured */
  /* scene cutscene: x022 exports stubbed with their real counts; the child cutscenes are tested on their own (E54C, F230 and EFFC pass stale registers on, see the report) */
  int iVar1;
  int ptr;

  if (x002_flag_test(0x900) == 0) {
    x002_flag_set(0x900);
    x002_cutscene_begin();
    x022_load_char_sprites(0x606254c, 0x260530);
    s1st_load_wait();
    if (x002_flag_test(0x412) == 0) {
      (*(volatile u32 *)0x06063624) = 0x24;
      ptr = 0x60623cc;
    }
    else {
      (*(volatile u32 *)0x06063624) = 0x25;
      ptr = 0x606224c;
    }
    x022_cutscene_start(ptr);
    if (x002_flag_test(0x518) == 0) {
      ((s32 (*)())f_0605EAE0)();
    }
    else {
      x002_flag_set(0x8ff);
      iVar1 = x002_give_item(0x1b, 0xe2);
      if (iVar1 == -1) {
        iVar1 = x002_get_unit_record(0x1b);
        x002_depot_add(*(s16 *)(iVar1 + 0x36) & 0x1ff);
        x002_remove_item(0x1b, 3);
        x002_give_item(0x1b, 0xe2);
      }
      ((s32 (*)())f_0605E54C)();
    }
    f_0605F230();
    if (x002_flag_test(0x412) == 0) {
      ((s32 (*)())f_0605F43C)();
    }
    else {
      ((s32 (*)())f_0605F3C8)();
    }
    x022_actor_set_anim(0x14, 3);
    x022_actor_wait_anim(0x14);
    x022_actor_boing(0x3d, 1);
    x022_actor_wait_script(0x3d);
    x022_actor_turn_toward(0x3d, 0x14);
    x022_say(0x3d, 0x80);
    x022_actor_turn_toward(0x14, 0x3d);
    x022_actor_set_anim(0x14, 3);
    x022_actor_wait_anim(0x14);
    x022_wait(10);
#if OPT_ROGAN_JOINS
    if (x002_flag_test(ROGAN_JOINED_FLAG))
      x022_actor_turn_toward(0x40, 0x14);          /* Rogan still faces Medion at the end of the scene */
#endif
    x022_actor_turn_to(0x14, 0);
    *(u32 *)((*(volatile u32 *)0x0602A06C) + 4) = 3;
  }
}

ORIG(0x0605EAE0) void f_0605EAE0(void)
{
  /* funcdiff: --stub 0605EFFC=0,060701E0=0,06070150=0x060E0000,060701B0=0,060701A4=0,06070210=0,060701F8=0,060701BC=0,06070198=0,06070180=0,0607018C=0,06070204=0,0607024C=0,06070294=0x060E0000,060700E4=0,06070000=0,06070084=0,06014090=0,06014260=0 --nargs 0605EFFC=1,060701E0=2,06070150=1,060701B0=2,060701A4=3,06070210=2,060701F8=2,060701BC=1,06070198=1,06070180=1,0607018C=3,06070204=2,0607024C=2,06070294=0,060700E4=2,06070000=1,06014260=2,06014090=0 --stub-captured */
  /* scene cutscene: x022 exports and the fade functions stubbed, nargs are the real counts */
  int iVar3;
  u16 *cam;
  u16 *p;

  x022_actor_set_pos(0x40, 0x10000000, 0x10000000);
  x022_camera_follow(0x14, 0);
  cam = *(u16 **)0x0603CA80;
  cam[1] = 0x8000;
  p = *(u16 **)0x0603CA20;
  p[1] = 0x8000;
  p[0] = cam[0];
  (*(u16 **)0x0603CA20)[1] = (*(u16 **)0x0603CA80)[1];
  iVar3 = x022_camera_obj();
  *(u8 *)(iVar3 + 0x5d) = 0;
  x022_actor_set_pos(0x1b,0x3300000,0x5000000);
  x022_actor_walk_to(0x1b,0x3100000,0x2c00000);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  (*(u16 **)0x0603CA80)[1] = 0xe000;
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x3300000,0x2800000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x022_wait(10);
  x022_actor_boing(0x14, 0x1);
  x022_wait(0xc);
  iVar3 = x022_actor_get(0x14);
  if (iVar3 != 0) {
    x022_actor_set_pos(0x15, *(int *)(iVar3 + 0xc), *(int *)(iVar3 + 0x14));
  }
  iVar3 = x022_actor_get(0x14);
  if (iVar3 != 0) {
    x022_actor_set_pos(0x16, *(int *)(iVar3 + 0xc), *(int *)(iVar3 + 0x14));
  }
  iVar3 = x022_actor_get(0x14);
  if (iVar3 != 0) {
    x022_actor_set_pos(0x17, *(int *)(iVar3 + 0xc), *(int *)(iVar3 + 0x14));
  }
  iVar3 = x022_actor_get(0x14);
  if (iVar3 != 0) {
    x022_actor_set_pos(0x3d, *(int *)(iVar3 + 0xc), *(int *)(iVar3 + 0x14));
  }
  iVar3 = x022_actor_get(0x14);
  if (iVar3 != 0) {
    x022_actor_set_pos((*(volatile u32 *)0x06063624), *(int *)(iVar3 + 0xc), *(int *)(iVar3 + 0x14));
  }
  iVar3 = x022_actor_get(0x15);
  *(u8 *)(iVar3 + 0x62) = *(u8 *)(iVar3 + 0x62) & 0xfe;
  x022_actor_walk_to(0x15,0x3100000,0x2700000);
  iVar3 = x022_actor_get((*(volatile u32 *)0x06063624));
  *(u8 *)(iVar3 + 0x62) = *(u8 *)(iVar3 + 0x62) & 0xfe;
  x022_actor_walk_to((*(volatile u32 *)0x06063624),0x3300000,0x2600000);
  iVar3 = x022_actor_get(0x17);
  *(u8 *)(iVar3 + 0x62) = *(u8 *)(iVar3 + 0x62) & 0xfe;
  x022_actor_walk_to(0x17,0x3100000,0x2500000);
  iVar3 = x022_actor_get(0x16);
  *(u8 *)(iVar3 + 0x62) = *(u8 *)(iVar3 + 0x62) & 0xfe;
  x022_actor_walk_to(0x16,0x3500000,0x2500000);
  iVar3 = x022_actor_get(0x3d);
  *(u8 *)(iVar3 + 0x62) = *(u8 *)(iVar3 + 0x62) & 0xfe;
  x022_actor_walk_to(0x3d,0x3500000,0x2700000);
  x022_actor_wait_move(0x3d);
  x022_wait(1);
  iVar3 = x022_actor_get(0x3d);
  *(u8 *)(iVar3 + 0x62) = *(u8 *)(iVar3 + 0x62) | 1;
  x022_actor_set_anim(0x15,1);
  x022_actor_set_anim(0x16,1);
  x022_actor_set_anim((*(volatile u32 *)0x06063624),1);
  x022_actor_set_anim(0x17,1);
  x022_actor_turn_to(0x15, 0x0);
  x022_actor_turn_to(0x16, 0x0);
  x022_actor_turn_to(0x17, 0x0);
  x022_actor_turn_to((*(volatile u32 *)0x06063624), 0x0);
  x022_actor_turn_to(0x3d, 0x0);
  (*(volatile u32 *)0x06023B04) = 0x97a;
  x022_actor_boing(0x17, 0x1);
  x022_actor_wait_script(0x17);
  x022_say(0x17,0x80);
  x022_actor_set_anim(0x1b,3);
  x022_actor_wait_anim(0x1b);
  x022_actor_boing(0x16, 0x1);
  x022_actor_wait_script(0x16);
  x022_say(0x16,0x80);
  x022_actor_set_anim(0x1b,4);
  x022_actor_wait_anim(0x1b);
  x022_say(0x1b,0x80);
  x022_actor_boing(0x14, 0x1);
  x022_actor_boing(0x15, 0x1);
  x022_actor_wait_script(0x15);
  x022_say(0x15,0x80);
  x022_actor_set_anim(0x1b,3);
  x022_actor_wait_anim(0x1b);
  x022_say(0x1b,0x80);
  x022_actor_boing(0x3d, 0x1);
  x022_actor_wait_script(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_boing(0x1b, 0x1);
  x022_actor_wait_script(0x1b);
  x022_say(0x1b,0x80);
  x022_actors_face_each_other(0x17,0x16);
  x022_wait(0x14);
  x022_actor_boing(0x16, 0x1);
  x022_actor_boing(0x17, 0x1);
  x022_actor_wait_script(0x17);
  x022_actor_turn_toward(0x17,0x1b);
  x022_actor_turn_toward(0x16,0x1b);
  x022_say(0x17,0x80);
  x022_actor_turn_toward(0x1b,0x17);
  x022_actor_set_anim(0x1b,3);
  x022_actor_wait_anim(0x1b);
  x022_say(0x1b,0x80);
  x022_actor_boing(0x1b, 0x1);
  x022_actor_wait_script(0x1b);
  x022_actor_turn_toward(0x1b,0x14);
  x022_say(0x1b,0x80);
  x022_actors_face_each_other(0x17,0x16);
  x022_wait(0x14);
  x022_actor_turn_toward(0x17,0x1b);
  x022_actor_turn_toward(0x16,0x1b);
  x022_actor_set_anim(0x1b,4);
  x022_actor_wait_anim(0x1b);
  x022_say(0x1b,0x80);
  x022_actor_boing(0x3d, 0x1);
  x022_actor_wait_script(0x3d);
  x022_say(0x3d,0x80);
  x022_say(0x15,0x80);
  x022_actor_set_anim(0x1b,3);
  x022_actor_wait_anim(0x1b);
  x022_say(0x1b,0x80);
  ((s32 (*)())f_0605EFFC)();
  iVar3 = x022_actor_get((*(volatile u32 *)0x06063624));
  *(u8 *)(iVar3 + 0x62) = *(u8 *)(iVar3 + 0x62) & 0xfe;
  x022_actor_walk_to((*(volatile u32 *)0x06063624),0x3500000,0x2c00000);
  iVar3 = x022_actor_get(0x15);
  *(u8 *)(iVar3 + 0x62) = *(u8 *)(iVar3 + 0x62) & 0xfe;
  x022_actor_walk_to(0x15,0x3100000,0x2a00000);
  iVar3 = x022_actor_get(0x17);
  *(u8 *)(iVar3 + 0x62) = *(u8 *)(iVar3 + 0x62) & 0xfe;
  x022_actor_walk_to(0x17,0x3100000,0x2800000);
  iVar3 = x022_actor_get(0x16);
  *(u8 *)(iVar3 + 0x62) = *(u8 *)(iVar3 + 0x62) & 0xfe;
  x022_actor_walk_to(0x16,0x3500000,0x2800000);
  iVar3 = x022_actor_get(0x3d);
  *(u8 *)(iVar3 + 0x62) = *(u8 *)(iVar3 + 0x62) & 0xfe;
  x022_actor_walk_to(0x3d,0x3500000,0x2a00000);
  x022_actor_wait_move(0x3d);
  x022_wait(1);
  iVar3 = x022_actor_get(0x3d);
  *(u8 *)(iVar3 + 0x62) = *(u8 *)(iVar3 + 0x62) | 1;
  x022_actor_set_anim(0x15,1);
  x022_actor_set_anim(0x16,1);
  x022_actor_set_anim((*(volatile u32 *)0x06063624),1);
  x022_actor_set_anim(0x17,1);
  x022_actor_turn_to(0x15, -0x8000);
  x022_actor_turn_to(0x16, -0x8000);
  x022_actor_turn_to(0x17, -0x8000);
  x022_actor_turn_to((*(volatile u32 *)0x06063624), -0x8000);
  x022_actor_turn_to(0x3d, -0x8000);
  asm volatile("");
}

