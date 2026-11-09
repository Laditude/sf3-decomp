/* X1BTL212.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_DEC0 ((s32 (*)())0x0600DEC0)
#define s1st_fade_white ((s32 (*)())0x06014284)
#define x006_light_tint ((s32 (*)())0x06043E2C)
#define x007_unit_obj_free ((s32 (*)())0x060545D8)
#define x007_unit_obj_slot ((s32 (*)())0x0605453C)
#define FUN_06070408 ((s32 (*)())0x06070408)
#define FUN_06070450 ((s32 (*)())0x06070450)
#define f_0605E1EC ((s32 (*)())FN(0x0605E1EC))
#define f_0605E7D0 ((s32 (*)())FN(0x0605E7D0))
#define f_0605E8D0 ((s32 (*)())FN(0x0605E8D0))
undefined4 f_0605E208(void);
undefined4 f_0605E730(void);
undefined4 f_0605E748(void);
void f_0605E83C(void);

ORIG(0x0605E208) undefined4 f_0605E208(void)
{
  bool bVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 *puVar5;
  dword dVar6;
  int iVar7;
  int a3;
  int iVar8;
  int unaff_r9;
  int iVar9;
  int unaff_r10;
  int unaff_r11;
  int unaff_r12;
  int unaff_r13;
  int unaff_r14;
  int in_pr;
  
  iVar2 = x002_get_unit_record(0x80);
  bVar1 = false;
  if ((*(short *)(iVar2 + 0x82) < 1) &&
     (iVar2 = x002_get_unit_record(0x80), *(char *)(iVar2 + 0x99) != '\0')) {
    bVar1 = true;
    iVar2 = x002_flag_test(0x847);
    if (iVar2 == 0) {
      iVar2 = x002_get_unit_record(0x84);
      *(undefined1 *)(iVar2 + 0x98) = 0;
    }
  }
  iVar2 = x002_get_unit_record(0x84);
  if ((*(short *)(iVar2 + 0x82) < 1) &&
     (iVar2 = x002_get_unit_record(0x84), *(char *)(iVar2 + 0x99) != '\0')) {
    iVar2 = x002_flag_test(0x847);
    if ((iVar2 == 0) && (!bVar1)) {
      x002_cutscene_begin();
      x012_battle_tables_mask(0x606194C);
      s1st_sound_cmd(0xf);
      iVar2 = x002_get_unit_record(0x84);
      a3 = 1;
      iVar7 = ((uint)*(byte *)(iVar2 + 0x7e) * 0x20 + 0x10) * 0x10000;
      x012_ai_return_home_ex
                (((uint)*(byte *)(iVar2 + 0x7c) * 0x20 + 0x10) * 0x10000,-1,iVar7,1,in_pr,unaff_r14)
      ;
      dVar6 = 0x15c0000;
      iVar2 = 0x30;
      x012_cell_taken(0x15c0000,0x30,iVar7,a3);
      x012_occ_clear();
      x012_unit_is_boss(dVar6);
      x012_cost_fill(0x20,iVar2,iVar7,a3);
      s1st_sound_cmd(0x261);
      (*(volatile u32 *)0x06023AF4) = 8;
      iVar2 = 8;
      iVar9 = 0;
      s1st_fade_to_black((*(volatile u32 *)0x06023AF0),8);
      s1st_fade_wait();
      do {
        iVar8 = (int)*(short *)(iVar9 * 2 + (*(volatile u32 *)0x0602A054) + 0x2c);
        if (iVar8 == -1) break;
        if (((iVar8 != 0x84) && (iVar8 != 0x3c)) &&
           (iVar3 = x002_get_unit_record(iVar8), *(char *)(iVar3 + 0x98) == '\x02')) {
          iVar8 = x012_unit_path_to(iVar8,iVar2,iVar7,a3);
          *(undefined1 *)(iVar8 + 0x5c) = 0;
        }
        iVar9 = iVar9 + 1;
      } while (iVar9 < 100);
      x012_unit_slot_param(0x84,-0x8000);
      x002_flag_set(0x2f8);
      f_0605E1EC(0);
      x006_light_tint(-0x1f,-0x1f,-0x1f);
      x002_flag_set(0x111);
      s1st_wait_frames(1);
      x002_flag_clear(0x111);
      *(*(s8 *volatile *)0x06064858) = *(*(s8 *volatile *)0x06064858) & 0xfb;
      iVar9 = 0x59;
      s1st_DEC0(0x100000);
      f_0605E83C();
      s1st_task_add(FN(0x0605E8A0),0);
      (*(volatile u32 *)0x06063F40) = FUN_06070408(0x5b5c);
      *(undefined1 *)((*(volatile u32 *)0x06063F40) + 0x5c) = 6;
      *(dword *)((*(volatile u32 *)0x06063F40) + 0x1c) = 0x13333;
      iVar2 = x002_get_unit_record(0x84);
      iVar7 = ((uint)*(byte *)(iVar2 + 0x7e) * 0x20 + 0x10) * 0x10000;
      FUN_06070450((*(volatile u32 *)0x06063F40),((uint)*(byte *)(iVar2 + 0x7c) * 0x20 + 0x10) * 0x10000,iVar7);
      (*(volatile u32 *)0x06023AF4) = 0x40;
      s1st_fade_in((*(volatile u32 *)0x06023AF0),0x40);
      s1st_fade_wait();
      iVar2 = (*(volatile u32 *)0x0603CA80);
      *(undefined4 *)((*(volatile u32 *)0x0603CA80) + 0x10) = 0x40;
      *(dword *)(iVar2 + 4) = 0xfe800000;
      iVar2 = x002_promotion_tier(0x1d);
      if (iVar2 == 0) {
        iVar9 = 0x1d;
      }
      (*(volatile u32 *)0x06023B04) = 0x994;
      iVar2 = 1;
      x012_unit_has_held_triggers(0x84, 0x1);
      x012_ai_return_home(0x84,iVar2,iVar7,a3);
      x012_e19(0x84,0x80,iVar7,a3);
      iVar2 = iVar9;
      x012_round_begin(0x3d,0x80,iVar9);
      iVar7 = 1;
      x012_unit_has_held_triggers(0x84, 0x1);
      x012_ai_return_home(0x84,iVar7,iVar2,a3);
      x012_e19(0x84,0x80,iVar2,a3);
      iVar2 = iVar9;
      x012_round_begin(0x3d,0x80,iVar9);
      iVar7 = 1;
      x012_unit_has_held_triggers(0x84, 0x1);
      x012_ai_return_home(0x84,iVar7,iVar2,a3);
      x012_e19(0x84,0x80,iVar2,a3);
      iVar7 = iVar9;
      x012_round_begin(0x3d,0x80,iVar9);
      iVar2 = 2;
      x012_unit_has_held_triggers(0x84, 0x2);
      x012_ai_return_home(0x84,iVar2,iVar7,a3);
      iVar2 = 2;
      x012_unit_has_held_triggers(0x84, 0x2);
      x012_ai_return_home(0x84,iVar2,iVar7,a3);
      iVar2 = 2;
      x012_unit_has_held_triggers(0x84, 0x2);
      x012_ai_return_home(0x84,iVar2,iVar7,a3);
      x012_e19(0x84,0x80,iVar7,a3);
      dVar6 = 0x6063b00;
      x012_path_dirs(0x84,0x6063b00,iVar7,a3);
      x012_cost_fill(0x10,dVar6,iVar7,a3);
      x012_ai_move_and_act
                (0x84,dVar6,iVar7,a3,in_pr,unaff_r14,unaff_r13,unaff_r12,unaff_r11,unaff_r10,
                 unaff_r9);
      x007_unit_obj_free(0x84);
      iVar2 = x002_get_unit_record(0x84);
      *(undefined1 *)(iVar2 + 0x99) = 0;
      iVar2 = x002_get_unit_record(0x84);
      *(undefined1 *)(iVar2 + 0x98) = 0;
      x012_cost_fill(0x10,dVar6,iVar7,a3);
      *(dword *)((*(volatile u32 *)0x0603CA80) + 4) = 0xfe000000;
      iVar2 = (*(volatile u32 *)0x06023AF4);
      s1st_fade_white((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
      iVar8 = 0;
      s1st_fade_wait();
      do {
        iVar3 = (int)*(short *)(iVar8 * 2 + (*(volatile u32 *)0x0602A054) + 0x2c);
        if (iVar3 == -1) break;
        if ((iVar3 != 0x3c) &&
           (iVar4 = x002_get_unit_record(iVar3), *(char *)(iVar4 + 0x98) == '\x02')) {
          iVar3 = x012_unit_path_to(iVar3,iVar2,iVar7,a3);
          *(undefined1 *)(iVar3 + 0x5c) = 1;
        }
        iVar8 = iVar8 + 1;
      } while (iVar8 < 100);
      x002_flag_clear(0x2f8);
      f_0605E1EC(0x50);
      f_0605E8D0();
      *(*(s8 *volatile *)0x06064858) = *(*(s8 *volatile *)0x06064858) | 4;
      s1st_DEC0(0x10);
      s1st_task_remove(FN(0x0605E8A0));
      *(undefined1 *)((*(volatile u32 *)0x06063F40) + 0x5c) = 0;
      x012_cost_fill(0x10,iVar2,iVar7,a3);
      iVar2 = (*(volatile u32 *)0x06023AF4);
      s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
      x012_cost_fill(0x10,iVar2,iVar7,a3);
      iVar8 = 0x80;
      iVar2 = iVar8;
      x012_e19(iVar9,0x80,iVar7,a3);
      x012_cost_fill(0x18,iVar2,iVar7,a3);
      x012_e19(0x3c,0x80,iVar7,a3);
      s1st_sound_cmd(0xf9);
      iVar2 = x012_unit_path_to(0x3d,iVar8,iVar7,a3);
      x005_obj_free(iVar2);
      puVar5 = (undefined4 *)x007_unit_obj_slot(0x3d);
      *puVar5 = 0;
      x002_cutscene_end();
      x002_flag_set(0x847);
    }
  }
  return 0;
}

ORIG(0x0605E730) undefined4 f_0605E730(void)
{
  x002_flag_clear(0x847);
  return 0;
}

ORIG(0x0605E748) undefined4 f_0605E748(void)
{
  x002_flag_clear(0x847);
  return 0;
}

ORIG(0x0605E83C) void f_0605E83C(void)
{
  int iVar1;
  word *pwVar2;
  
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x06063FD0) = s1st_vdp1_slot_alloc(iVar1,8,8,2,0x60b0000,0);
  f_0605E7D0(0x84,1,(*(volatile u32 *)0x06063FD0));
  iVar1 = 0;
  pwVar2 = (word *)0x6063fd8;
  do {
    *pwVar2 = 0x4296;
    iVar1 = iVar1 + 1;
    pwVar2 = pwVar2 + 1;
  } while (iVar1 < 4);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-08: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
undefined4 f_0605E768(undefined4 param_1,undefined4 param_2,int param_3,int param_4);

ORIG(0x0605E768) undefined4 f_0605E768(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  u32 v = 0x9a9;
  asm volatile("" : "+r"(v));

  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x847);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = v;
  }
  else {
    (*(volatile u32 *)0x06023B04) = v + 1;
  }
  x012_e19(0x3c,0x80);
  x002_cutscene_end();
  return 0;
}

