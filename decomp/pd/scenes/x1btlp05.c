/* X1BTLP05.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_DEC0 ((s32 (*)())0x0600DEC0)
#define x006_light_tint ((s32 (*)())0x06043E2C)
undefined4 f_0605EC48(void);

ORIG(0x0605EC48) undefined4 f_0605EC48(void)
{
  s1st_DEC0(0x100000);
  x006_light_tint(-8,-5,-4);
  x002_flag_set(0x111);
  s1st_wait_frames(1);
  x002_flag_clear(0x111);
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605EC9C ((s32 (*)())0x0605EC9C)
#define f_0605EF1C ((s32 (*)())0x0605EF1C)
void f_0605E21C(int param_1,int param_2,int param_3,int param_4);
__attribute__((optimize("no-tree-switch-conversion", "no-jump-tables"))) void f_0605E404(s16 param_1,int param_2,int param_3,int param_4);
__attribute__((optimize("no-tree-switch-conversion", "no-jump-tables"))) void f_0605E5A0(s16 param_1,int param_2,int param_3,int param_4);
__attribute__((optimize("no-tree-switch-conversion", "no-jump-tables"))) void f_0605E73C(s16 param_1,int param_2,int param_3,int param_4);
__attribute__((optimize("no-tree-switch-conversion", "no-jump-tables"))) undefined4 f_0605E8D0(void);

ORIG(0x0605E21C) void f_0605E21C(int param_1,int param_2,int param_3,int param_4)
{
  x002_cutscene_begin();
  x012_unit_set_trigger_mask(0x86,param_1);
  (*(volatile u32 *)0x06023B04) = 0xa7c;
  x012_e19(0x86,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E404) __attribute__((optimize("no-tree-switch-conversion", "no-jump-tables"))) void f_0605E404(s16 param_1,int param_2,int param_3,int param_4)
{
  volatile int keep;
  int iVar3;
  int iVar4;

  keep = param_2;
  iVar3 = 0;
  iVar4 = 0x11e;
  switch(param_1) {
  case 1:
    iVar3 = 0xcbf;
    iVar4 = 0x58;
    break;
  case 2:
    iVar3 = 0xcc0;
    iVar4 = 0x62;
    break;
  case 3:
    iVar3 = 0xcc1;
    iVar4 = 99;
    break;
  case 4:
    iVar3 = 0xcc2;
    iVar4 = 0x5d;
    break;
  case 5:
    iVar3 = 0xcc3;
    iVar4 = 0x5e;
    break;
  case 6:
    iVar3 = 0xcc4;
    iVar4 = 0x5f;
    break;
  case 7:
    iVar3 = 0xcc5;
    iVar4 = 0x61;
    break;
  case 8:
    iVar3 = 0xcc6;
    iVar4 = 200;
    break;
  case 9:
    iVar3 = 0xcc7;
    iVar4 = 0x43;
    break;
  case 10:
    iVar3 = 0xcc8;
    iVar4 = 0x11f;
    break;
  default:
    break;
  }
  if (iVar3 != 0) {
    if (x002_flag_test(iVar3) != 0) {
      iVar4 = 0x11e;
    }
    x002_flag_set(iVar3);
  }
  if (x012_mark_spell_range(iVar4,0,keep,param_4) == -1) {
    x003_msg_args_clear();
    x003_msg_arg_set(iVar4,2);
    x003_msg_arg_set(keep,1);
    (*(volatile u32 *)0x06023B04) = 0xa8b;
    x012_cost_fill(10);
    s1st_sound_cmd(0x108);
    x012_e19(-1,0x80);
    x003_msg_args_clear();
    x003_msg_arg_set(keep,1);
    (*(volatile u32 *)0x06023B04) = 0xa88;
    x012_cost_fill(10);
    x012_e19(0x3c,0x80);
    x002_depot_add(iVar4);
  }
  return;
}

ORIG(0x0605E5A0) __attribute__((optimize("no-tree-switch-conversion", "no-jump-tables"))) void f_0605E5A0(s16 param_1,int param_2,int param_3,int param_4)
{
  volatile int keep;
  int iVar3;
  int iVar4;

  keep = param_2;
  iVar3 = 0;
  iVar4 = 0x11e;
  switch(param_1) {
  case 1:
    iVar3 = 0xcc9;
    iVar4 = 0x62;
    break;
  case 2:
    iVar3 = 0xcca;
    iVar4 = 0x5d;
    break;
  case 3:
    iVar3 = 0xccb;
    iVar4 = 99;
    break;
  case 4:
    iVar3 = 0xccc;
    iVar4 = 0x5f;
    break;
  case 5:
    iVar3 = 0xccd;
    iVar4 = 0x5e;
    break;
  case 6:
    iVar3 = 0xcce;
    iVar4 = 0x61;
    break;
  case 7:
    iVar3 = 0xccf;
    iVar4 = 0x57;
    break;
  case 8:
    iVar3 = 0xcd0;
    iVar4 = 0x60;
    break;
  case 9:
    iVar3 = 0xcd1;
    iVar4 = 200;
    break;
  case 10:
    iVar3 = 0xcd2;
    iVar4 = 0x120;
    break;
  default:
    break;
  }
  if (iVar3 != 0) {
    if (x002_flag_test(iVar3) != 0) {
      iVar4 = 0x11e;
    }
    x002_flag_set(iVar3);
  }
  if (x012_mark_spell_range(iVar4,0,keep,param_4) == -1) {
    x003_msg_args_clear();
    x003_msg_arg_set(keep,1);
    x003_msg_arg_set(iVar4,2);
    (*(volatile u32 *)0x06023B04) = 0xa8b;
    x012_cost_fill(10);
    s1st_sound_cmd(0x108);
    x012_e19(-1,0x80);
    x003_msg_args_clear();
    x003_msg_arg_set(keep,1);
    (*(volatile u32 *)0x06023B04) = 0xa89;
    x012_cost_fill(10);
    x012_e19(0x3c,0x80);
    x002_depot_add(iVar4);
  }
  return;
}

ORIG(0x0605E73C) __attribute__((optimize("no-tree-switch-conversion", "no-jump-tables"))) void f_0605E73C(s16 param_1,int param_2,int param_3,int param_4)
{
  /* funcdiff: --stub 0x060700A8=0xFFFFFFFF,0x06070000=0 */
  /* The test state has X012 at 0x06070000, but this function calls X022's slots (give_item_to at 0x060700A8, then
     X022 slot 0): X012's mark_spell_range reads a list pointer from r7 and the stack that nothing here sets (grid
     chr 8..10 beyond its table, junk writes at 0x0FFFFFF1), and X012's cost_fill reads stack arguments, so the
     frame depth of the two builds shows. Both are stubbed (full path); chr in range already agrees unstubbed. */
  int iVar3;
  int iVar4;

  iVar3 = 0;
  iVar4 = 0x11e;
  switch(param_1) {
  case 1:
    iVar3 = 0xcd3;
    iVar4 = 0x56;
    break;
  case 2:
    iVar3 = 0xcd4;
    iVar4 = 0x5f;
    break;
  case 3:
    iVar3 = 0xcd5;
    iVar4 = 99;
    break;
  case 4:
    iVar3 = 0xcd6;
    iVar4 = 0x5d;
    break;
  case 5:
    iVar3 = 0xcd7;
    iVar4 = 0x5e;
    break;
  case 6:
    iVar3 = 0xcd8;
    iVar4 = 0x62;
    break;
  case 7:
    iVar3 = 0xcd9;
    iVar4 = 0x60;
    break;
  case 8:
    iVar3 = 0xcda;
    iVar4 = 0x43;
    break;
  case 9:
    iVar3 = 0xcdb;
    iVar4 = 0x59;
    break;
  case 10:
    iVar3 = 0xcdc;
    iVar4 = 0x82;
    break;
  default:
    break;
  }
  if (iVar3 != 0) {
    if (x002_flag_test(iVar3) != 0) {
      iVar4 = 0x11e;
    }
    x002_flag_set(iVar3);
  }
  if (x012_mark_spell_range(iVar4,0,param_2) == -1) {
    x003_msg_arg_set(iVar4,2);
    x003_msg_arg_set(param_2,1);
    (*(volatile u32 *)0x06023B04) = 0xa8b;
    x012_cost_fill(10);
    s1st_sound_cmd(0x108);
    x012_e19(-1,0x80);
    x003_msg_args_clear();
    x003_msg_arg_set(param_2,1);
    (*(volatile u32 *)0x06023B04) = 0xa8a;
    x012_cost_fill(10);
    x012_e19(0x3c,0x80);
    x002_depot_add(iVar4);
  }
  return;
}

ORIG(0x0605E8D0) __attribute__((optimize("no-tree-switch-conversion", "no-jump-tables"))) undefined4 f_0605E8D0(void)
{
  byte bVar1;
  int iVar2;
  int iVar4;
  s16 *a3;
  register int unaff_r12 asm("r12");

  iVar2 = x002_flagbyte_get(0xce0);
  switch(iVar2) {
  case 1:
    iVar2 = 2;
    break;
  case 2:
    iVar2 = 3;
    break;
  case 3:
    iVar2 = 4;
    break;
  case 4:
    iVar2 = 5;
    break;
  case 5:
    iVar2 = 6;
    break;
  case 6:
    iVar2 = 7;
    break;
  case 7:
    iVar2 = 8;
    break;
  case 8:
    iVar2 = 9;
    break;
  case 9:
    iVar2 = 10;
    break;
  case 10:
    iVar2 = 0;
    break;
  default:
    goto switchD_0605e8f6_default;
  }
  x002_flagbyte_set(0xce0,iVar2);
switchD_0605e8f6_default:
  (*(code *)0x2431290)(0x19a,0);
  s1st_fade_to_black(0x73,0x1e);
  s1st_fade_wait();
  x002_cutscene_begin();
  {
    register void (*sfree)() asm("r1") = (void (*)())0x06070468;
    sfree();
  }
  bVar1 = *(byte *)((*(volatile u32 *)0x0602A054) + 0x102);
  if (bVar1 == 2) {
    unaff_r12 = 0x14;
    x012_range_from_cost(0x6060f52,0x2d0000);
    x012_battle_deploy(0x6060eec);
  }
  else if (bVar1 < 3) {
    if (bVar1 != 1) goto LAB_0605ea1a;
    unaff_r12 = 0;
    x012_range_from_cost(0x6060f4c,0x2d0000);
    x012_battle_deploy(0x6060ebc);
  }
  else {
    if (bVar1 != 3) goto LAB_0605ea1a;
    unaff_r12 = 7;
    x012_range_from_cost(0x6060f58,0x2d0000);
    x012_battle_deploy(0x6060f1c);
  }
LAB_0605ea1a:
  x012_ai_strategy_item(unaff_r12,0x1b00000,0x1b00000);
  x012_unit_slot_param(unaff_r12,-0x8000);
  iVar2 = x012_occ_build();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  iVar2 = x012_unit_path_to(unaff_r12);
  iVar4 = (int)(short)((uint)*(undefined4 *)(iVar2 + 0x10) >> 0x10) << 0x10;
  x012_ai_return_home_ex
            ((int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,iVar4,
             (int)(short)((uint)*(undefined4 *)(iVar2 + 0x14) >> 0x10) << 0x10,1);
  a3 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0;
  *(*(u16 *volatile *)0x0603CA20) = *a3;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  iVar2 = x012_unit_path_to(unaff_r12,iVar4,0x603ca80,a3);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x012_cost_fill(0x1e);
  x012_e41(unaff_r12,1);
  f_0605EC9C(unaff_r12);
  f_0605EF1C(unaff_r12);
  s1st_sound_cmd(600);
  s1st_wait_frames(0x50);
  x012_path_dirs(unaff_r12,0x6060e60);
  x012_cost_fill(0x78);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  s1st_task_remove(0x605ed04);
  x002_cutscene_end();
  x002_force_heal(-1);
  return 0;
}

