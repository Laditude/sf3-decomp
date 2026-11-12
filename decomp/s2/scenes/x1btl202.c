/* X1BTL202.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_callbacks_reset ((s32 (*)())FN1ST(0x06010BA8))
#define s1st_dsp_release ((s32 (*)())FN1ST(0x060150F0))
#define s1st_hook_reset ((s32 (*)())FN1ST(0x06010708))
#define s1st_task_off ((s32 (*)())FN1ST(0x060150CC))
#define x006_light_set_level ((s32 (*)())0x06043D9C)
#define x007_map_reset ((s32 (*)())0x060545CC)
#define x007_unit_obj_free ((s32 (*)())0x060545D8)
#define FUN_06070408 ((s32 (*)())0x06070408)
#define FUN_06070414 ((s32 (*)())0x06070414)
#define FUN_06070450 ((s32 (*)())0x06070450)
#define FUN_06070474 ((s32 (*)())0x06070474)
#define FUN_06070480 ((s32 (*)())0x06070480)
#define f_0605FB84 ((s32 (*)())FN(0x0605FB84))
#define f_06060B44 ((s32 (*)())FN(0x06060B44))
#define f_06060BDC ((s32 (*)())FN(0x06060BDC))
#define f_06060C54 ((s32 (*)())FN(0x06060C54))
#define f_06060D0C ((s32 (*)())FN(0x06060D0C))
#define f_06062E64 ((s32 (*)())0x06062E64)
void f_0605E1EC(int param_1,int param_2,int param_3,int param_4);
undefined4 f_0605E28C(void);
undefined4 f_0605E308(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
undefined4 f_0605E37C(void);
void f_0605E3C4(void);
void f_0605F2CC(void);
void f_0605F308(void);
void f_0605F6CC(void);
void f_0605FB14(int param_1,undefined4 param_2,int param_3,int param_4);
undefined1 f_06061DCC(undefined2 param_1,undefined4 param_2,undefined4 param_3,undefined2 *param_4, undefined2 *param_5);

ORIG(0x0605E1EC) void f_0605E1EC(int param_1,int param_2,int param_3,int param_4)
{
  bool bVar1;
  int iVar2;
  byte bVar3;
  int a0;
  int iVar4;
  int iVar5;
  byte *pbVar6;
  int iVar7;
  int in_pr;
  
  iVar7 = 0;
  iVar2 = x012_unit_path_to(param_1,param_2,param_3,param_4,param_1,in_pr);
  bVar1 = false;
  iVar5 = 0;
  pbVar6 = (byte *)(iVar2 + 0x5c);
  do {
    if (iVar5 == 5) {
      iVar7 = 7;
    }
    iVar4 = 0;
    iVar2 = iVar5 * 2 + iVar7 + 4;
    if (0 < iVar2) {
      do {
        a0 = 1;
        if (bVar1) {
          bVar3 = *pbVar6 & 0xfe;
        }
        else {
          a0 = 6 - iVar5;
          bVar3 = *pbVar6 | 1;
        }
        *pbVar6 = bVar3;
        x012_cost_fill(a0,param_2,param_3,param_4,param_1,in_pr);
        iVar4 = iVar4 + 1;
        bVar1 = (bool)(bVar1 ^ 1);
      } while (iVar4 < iVar2);
    }
    iVar5 = iVar5 + 1;
  } while (iVar5 < 6);
  x012_ai_strategy_item(param_1,0x10000000,0x10000000,param_4,param_1);
  return;
}

ORIG(0x0605E28C) undefined4 f_0605E28C(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x843);
  if (iVar1 == 0) {
    f_0605E3C4();
  }
  return 0;
}

ORIG(0x0605E308) undefined4 f_0605E308(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x282);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9c4;
  }
  else {
    iVar1 = x002_flag_test(0x281);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x9c5;
    }
    else {
      (*(volatile u32 *)0x06023B04) = 0x9c6;
    }
  }
  x012_e19(0x3c,0x80,param_3,param_4);
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E37C) undefined4 f_0605E37C(void)
{
  int iVar1;
  
  (*(volatile u8 *)0x060B8A5F) = 0x3a;
  (*(volatile u8 *)0x060B76CB) = 8;
  (*(volatile u8 *)0x060B774B) = 8;
  (*(volatile u8 *)0x060B77CB) = 8;
  iVar1 = f_06060B44(0xc2);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  return 0;
}

ORIG(0x0605E3C4) void f_0605E3C4(void)
{
  u32 pipe_frame[3];   /* the stack locals: three halfwords */
  undefined2 *puVar1;
  int iVar2;
  int iVar3;
  undefined2 *a1;
  int iVar4;
  dword dVar5;
  dword dVar6;
  word *a3;
  int a3_00;
  int a1_00;
  int in_pr;
  int a4;
  int a5;
  
  a4 = 0x150001;
  a5 = ((u32)((u32)(u16)(0xffff) << 16) | (u32)(u16)((*(undefined2 *)((u8 *)pipe_frame + 0x6))));
  (*(undefined2 *)((u8 *)pipe_frame + 0x0)) = 0x15;
  (*(undefined2 *)((u8 *)pipe_frame + 0x2)) = 1;
  (*(undefined2 *)((u8 *)pipe_frame + 0x4)) = 0xffff;
  x007_map_reset(0);
  x022_load_char_sprites((int)&(*(u8 *)((u8 *)pipe_frame + 0x0)),0x2d0000);
  x022_cutscene_start(0x06062C14);
  x012_ai_return_home_ex(0x4e00000,-1,0x2b00000,0,a4,a5);
  a1 = (*(s16 *volatile *)0x0603CA80);
  dVar5 = 0x603ca20;
  a3 = (*(s16 *volatile *)0x0603CA80) + 1;
  *a3 = 0;
  puVar1 = (*(u16 *volatile *)0x0603CA20);
  (*(u16 *volatile *)0x0603CA20)[1] = 0;
  *a3 = 0xf556;
  *puVar1 = *a1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  iVar2 = x012_occ_build(0x603ca80,(int)a1);
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  iVar2 = x012_unit_path_to(0x41,(int)a1,dVar5,(int)a3,a4,a5);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x012_unit_path_to(0x42,(int)a1,dVar5,(int)a3,a4,a5);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x012_unit_path_to(0x43,(int)a1,dVar5,(int)a3,a4,a5);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = (*(volatile u32 *)0x06023AF4);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x012_cost_fill(0x1e,iVar2,dVar5,(int)a3,a4,a5);
  (*(volatile u32 *)0x06023B04) = 0x995;
  a1_00 = 0x80;
  x012_e19(0x44,0x80,dVar5,(int)a3);
  FUN_06070474(0x14,0);
  FUN_06070474(0x3d,0);
  FUN_06070474(0x15,0);
  FUN_06070474(0x17,0);
  iVar2 = 0;
  FUN_06070474(0x16, 0x0);
  x012_cost_fill(0x10,iVar2,dVar5,(int)a3,a4,a5);
  x012_unit_set_trigger_mask(0x14,0x44);
  x012_unit_set_trigger_mask(0x3d,0x44);
  x012_unit_set_trigger_mask(0x15,0x44);
  x012_unit_set_trigger_mask(0x17,0x44);
  iVar4 = 0x44;
  iVar3 = 0x16;
  x012_unit_set_trigger_mask(0x16,0x44);
  iVar2 = x012_occ_build(iVar3,iVar4);
  *(dword *)(iVar2 + 0x34) = 0x100000;
  iVar2 = x012_occ_build(iVar3,iVar4);
  *(dword *)(iVar2 + 0x38) = 0x20000;
  dVar6 = 0x6100000;
  dVar5 = 0xff380000;
  iVar3 = 1;
  x012_ai_return_home_ex(0x5f00000,0xff380000,0x6100000,1,a4,a5);
  x012_occ_clear();
  x012_cost_fill(0x10,dVar5,dVar6,iVar3,a4,a5);
  iVar2 = 0x44;
  x012_unit_set_trigger_mask(0x45,0x44);
  x012_cost_fill(8,iVar2,dVar6,iVar3,a4,a5);
  iVar2 = 0x44;
  x012_unit_set_trigger_mask(0x46,0x44);
  x012_cost_fill(8,iVar2,dVar6,iVar3,a4,a5);
  iVar2 = 0x44;
  x012_unit_set_trigger_mask(0x47,0x44);
  x012_cost_fill(8,iVar2,dVar6,iVar3,a4,a5);
  iVar2 = 0x44;
  x012_unit_set_trigger_mask(0x48,0x44);
  x012_cost_fill(8,iVar2,dVar6,iVar3,a4,a5);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x44, 0x1);
  x012_cost_fill(0x18,iVar2,dVar6,iVar3,a4,a5);
  x012_e19(0x44,0x80,dVar6,iVar3);
  iVar2 = 0;
  x012_unit_slot_param(0x45, 0x0);
  x012_cost_fill(0x10,iVar2,dVar6,iVar3,a4,a5);
  iVar2 = 0x2000;
  x012_unit_slot_param(0x45, 0x2000);
  x012_cost_fill(8,iVar2,dVar6,iVar3,a4,a5);
  iVar2 = 0x45;
  x012_unit_set_trigger_mask(0x44,0x45);
  x012_cost_fill(0x10,iVar2,dVar6,iVar3,a4,a5);
  x012_e19(0x45,0x80,dVar6,iVar3);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x48, 0x1);
  x012_cost_fill(0x18,iVar2,dVar6,iVar3,a4,a5);
  x012_e19(0x48,0x80,dVar6,iVar3);
  iVar2 = 0x48;
  x012_unit_set_trigger_mask(0x44,0x48);
  x012_cost_fill(0xc,iVar2,dVar6,iVar3,a4,a5);
  iVar2 = 2;
  x012_unit_has_held_triggers(0x47, 0x2);
  x012_cost_fill(0x1c,iVar2,dVar6,iVar3,a4,a5);
  x012_e19(0x47,0x80,dVar6,iVar3);
  iVar2 = 0;
  FUN_06070474(0x44, 0x0);
  x012_cost_fill(0x3c,iVar2,dVar6,iVar3,a4,a5);
  dVar5 = 0x6064bac;
  x012_path_dirs(0x44,0x6064bac,dVar6,iVar3,a4,a5);
  x012_cost_fill(4,dVar5,dVar6,iVar3,a4,a5);
  dVar5 = 0x6064bac;
  x012_path_dirs(0x47,0x6064bac,dVar6,iVar3,a4,a5);
  x012_cost_fill(4,dVar5,dVar6,iVar3,a4,a5);
  dVar5 = 0x6064bac;
  x012_path_dirs(0x46,0x6064bac,dVar6,iVar3,a4,a5);
  x012_cost_fill(4,dVar5,dVar6,iVar3,a4,a5);
  dVar5 = 0x6064bac;
  x012_path_dirs(0x48,0x6064bac,dVar6,iVar3,a4,a5);
  x012_cost_fill(4,dVar5,dVar6,iVar3,a4,a5);
  dVar5 = 0x6064bac;
  x012_path_dirs(0x45,0x6064bac,dVar6,iVar3,a4,a5);
  x012_ai_return_home(0x45,dVar5,dVar6,iVar3,a4);
  x012_cost_fill(0x10,dVar5,dVar6,iVar3,a4,a5);
  iVar2 = 0;
  x012_unit_slot_param(0x44, 0x0);
  x012_cost_fill(0x10,iVar2,dVar6,iVar3,a4,a5);
  x012_unit_set_trigger_mask(0x45,0x44);
  x012_unit_set_trigger_mask(0x46,0x44);
  x012_unit_set_trigger_mask(0x47,0x44);
  iVar2 = 0x44;
  x012_unit_set_trigger_mask(0x48,0x44);
  x012_cost_fill(8,iVar2,dVar6,iVar3,a4,a5);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x48, 0x1);
  x012_cost_fill(0x10,iVar2,dVar6,iVar3,a4,a5);
  x012_e19(0x48,0x80,dVar6,iVar3);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x44, 0x1);
  x012_cost_fill(0x14,iVar2,dVar6,iVar3,a4,a5);
  iVar2 = -0x2000;
  x012_unit_slot_param(0x44, -0x2000);
  x012_cost_fill(0x10,iVar2,dVar6,iVar3,a4,a5);
  iVar2 = 0x2000;
  x012_unit_slot_param(0x44, 0x2000);
  x012_cost_fill(0x10,iVar2,dVar6,iVar3,a4,a5);
  iVar2 = 0;
  x012_unit_slot_param(0x44, 0x0);
  x012_cost_fill(0x20,iVar2,dVar6,iVar3,a4,a5);
  x012_e19(0x44,0x80,dVar6,iVar3);
  iVar2 = 0x47;
  x012_monster(0x45,0x47,dVar6,iVar3,a4,a5,(*(int *)((u8 *)pipe_frame + 0x8)),in_pr);
  x012_cost_fill(4,iVar2,dVar6,iVar3,a4,a5);
  iVar2 = 0x47;
  x012_monster(0x45,0x47,dVar6,iVar3,a4,a5,(*(int *)((u8 *)pipe_frame + 0x8)),in_pr);
  x012_cost_fill(0x18,iVar2,dVar6,iVar3,a4,a5);
  x012_unit_set_trigger_mask(0x45,0x44);
  x012_unit_set_trigger_mask(0x46,0x44);
  x012_unit_set_trigger_mask(0x47,0x44);
  iVar2 = 0x44;
  x012_unit_set_trigger_mask(0x48,0x44);
  x012_cost_fill(8,iVar2,dVar6,iVar3,a4,a5);
  x012_unit_has_held_triggers(0x45, 0x1);
  x012_unit_has_held_triggers(0x46, 0x1);
  x012_unit_has_held_triggers(0x47, 0x1);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x48, 0x1);
  x012_cost_fill(0x18,iVar2,dVar6,iVar3,a4,a5);
  x012_e19(0x44,0x80,dVar6,iVar3);
  iVar2 = 3;
  x012_e36(0x44,3);
  x012_unit_set_ai_mode(0x44,iVar2);
  x012_e19(0x44,0x80,dVar6,iVar3);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x44, 0x1);
  x012_cost_fill(0x18,iVar2,dVar6,iVar3,a4,a5);
  x012_path_dirs(0x44,0x6062a98,dVar6,iVar3,a4,a5);
  iVar2 = 2;
  x012_e36(0x44,2);
  x012_ai_return_home(0x44,iVar2,dVar6,iVar3,a4);
  x012_path_dirs(0x47,0x6062a98,dVar6,iVar3,a4,a5);
  iVar2 = 2;
  x012_e36(0x47,2);
  x012_cost_fill(0x10,iVar2,dVar6,iVar3,a4,a5);
  x012_path_dirs(0x48,0x6062a98,dVar6,iVar3,a4,a5);
  iVar2 = 2;
  x012_e36(0x48,2);
  x012_cost_fill(8,iVar2,dVar6,iVar3,a4,a5);
  x012_path_dirs(0x45,0x6062a98,dVar6,iVar3,a4,a5);
  iVar2 = 2;
  x012_e36(0x45,2);
  x012_cost_fill(0x18,iVar2,dVar6,iVar3,a4,a5);
  x012_path_dirs(0x46,0x6062a98,dVar6,iVar3,a4,a5);
  iVar2 = 2;
  x012_e36(0x46,2);
  x012_ai_return_home(0x46,iVar2,dVar6,iVar3,a4);
  x012_cost_fill(0x18,iVar2,dVar6,iVar3,a4,a5);
  iVar2 = x012_unit_path_to(0x41,iVar2,dVar6,iVar3,a4,a5);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  iVar2 = a1_00;
  x012_e19(0x41,0x80,dVar6,iVar3);
  iVar2 = x012_unit_path_to(0x41,iVar2,dVar6,iVar3,a4,a5);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  x012_e41(0x41, 0x1);
  x012_e41(0x42, 0x1);
  iVar3 = 1;
  iVar2 = 0x43;
  x012_e41(0x43, 0x1);
  iVar2 = x012_occ_build(iVar2,iVar3);
  *(dword *)(iVar2 + 0x38) = 0x8000;
  dVar5 = 0x4100000;
  a3_00 = 1;
  x012_ai_return_home_ex(0x3f00000,0xff380000,0x4100000,1,a4,a5);
  iVar2 = 0x2a;
  x012_cell_taken(0xffb80000,0x2a,dVar5,a3_00);
  x012_occ_clear();
  x012_cost_fill(0x30,iVar2,dVar5,a3_00,a4,a5);
  (*(volatile u32 *)0x060651C0) = FUN_06070408(0x3198);
  s1st_sound_cmd(0x221);
  (*(volatile u32 *)0x06023AF4) = 8;
  iVar3 = 0xc0;
  iVar2 = a1_00;
  x012_unit_clear_status(0x80, 0x80, 0xC0);
  x006_light_set_level(0x9999);
  x002_flag_set(0x111);
  x012_cost_fill(1,iVar2,iVar3,a3_00,a4,a5);
  x002_flag_clear(0x111);
  (*(volatile u32 *)0x06023AF0) = 0x70010;
  iVar3 = -0x80;
  iVar2 = -0x80;
  x012_unit_clear_status(-0x80, -0x80, -0x80);
  x012_cost_fill(0x20,iVar2,iVar3,a3_00,a4,a5);
  dVar6 = 0x4200000;
  FUN_06070450((*(volatile u32 *)0x060651C0),0x3c00000, 0x4200000);
  dVar5 = 0x60629e8;
  FUN_06070414((*(volatile u32 *)0x060651C0), 0x60629e8);
  x012_cost_fill(0x18,dVar5,dVar6,a3_00,a4,a5);
  s1st_sound_cmd(0x22f);
  iVar2 = x012_unit_path_to(0x41,dVar5,dVar6,a3_00,a4,a5);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  iVar2 = x012_unit_path_to(0x42,dVar5,dVar6,a3_00,a4,a5);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  iVar2 = x012_unit_path_to(0x43,dVar5,dVar6,a3_00,a4,a5);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  dVar5 = 0x6064f70;
  x012_path_dirs(0x41,0x6064f70,dVar6,a3_00,a4,a5);
  x012_path_dirs(0x42,0x6064f70,dVar6,a3_00,a4,a5);
  x012_path_dirs(0x43,0x6064f70,dVar6,a3_00,a4,a5);
  x012_ai_return_home(0x41,dVar5,dVar6,a3_00,a4);
  x012_unit_slot_param(0x41, 0x2000);
  x012_unit_slot_param(0x42, 0x2000);
  x012_unit_slot_param(0x43, 0x2000);
  x012_e41(0x41, 0x0);
  x012_e41(0x42, 0x0);
  iVar2 = 0;
  x012_e41(0x43, 0x0);
  x012_cost_fill(0x20,iVar2,dVar6,a3_00,a4,a5);
  (*(volatile u32 *)0x06023AF0) = 0x5f;
  iVar4 = 0xc0;
  iVar2 = a1_00;
  x012_unit_clear_status(0x80, 0x80, 0xC0);
  x006_light_set_level(0x10000);
  x002_flag_set(0x111);
  x012_cost_fill(1,iVar2,iVar4,a3_00,a4,a5);
  x002_flag_clear(0x111);
  iVar2 = (*(volatile u32 *)0x06023AF4);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x012_cost_fill(0x10,iVar2,iVar4,a3_00,a4,a5);
  dVar5 = 0x6064bac;
  x012_path_dirs(0x41,0x6064bac,iVar4,a3_00,a4,a5);
  x012_ai_return_home(0x41,dVar5,iVar4,a3_00,a4);
  x012_unit_slot_param(0x41, 0x2000);
  x012_e19(0x41,0x80,iVar4,a3_00);
  iVar2 = -0x6000;
  x012_unit_slot_param(0x41, -0x6000);
  x012_cost_fill(0x10,iVar2,iVar4,a3_00,a4,a5);
  iVar2 = 3;
  x012_e36(0x41,3);
  x012_unit_set_ai_mode(0x41,iVar2);
  x012_e19(0x41,0x80,iVar4,a3_00);
  x012_e36(0x42,3);
  iVar2 = 3;
  x012_e36(0x43,3);
  x012_unit_set_ai_mode(0x43,iVar2);
  x012_e36(0x42,1);
  x012_e36(0x43,1);
  x012_unit_slot_param(0x41, 0x2000);
  iVar2 = a1_00;
  x012_e19(0x3e,0x80,iVar4,a3_00);
  iVar3 = x012_unit_path_to(0x3e,iVar2,iVar4,a3_00,a4,a5);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  iVar3 = x012_unit_path_to(0x3f,iVar2,iVar4,a3_00,a4,a5);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  iVar2 = x012_unit_path_to(0x40,iVar2,iVar4,a3_00,a4,a5);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  dVar6 = 0x2500000;
  dVar5 = 0xff380000;
  iVar4 = 1;
  x012_ai_return_home_ex(0x2d00000,0xff380000,0x2500000,1,a4,a5);
  x012_occ_clear();
  x012_cost_fill(0x30,dVar5,dVar6,iVar4,a4,a5);
  s1st_sound_cmd(0x221);
  iVar3 = 0xc0;
  iVar2 = a1_00;
  x012_unit_clear_status(0x80, 0x80, 0xC0);
  x006_light_set_level(0x9999);
  x002_flag_set(0x111);
  x012_cost_fill(1,iVar2,iVar3,iVar4,a4,a5);
  x002_flag_clear(0x111);
  (*(volatile u32 *)0x06023AF0) = 0x70010;
  iVar3 = -0x80;
  iVar2 = -0x80;
  x012_unit_clear_status(-0x80, -0x80, -0x80);
  s1st_fade_wait();
  x012_cost_fill(0x20,iVar2,iVar3,iVar4,a4,a5);
  dVar6 = 0x2600000;
  FUN_06070450((*(volatile u32 *)0x060651C0),0x2a00000, 0x2600000);
  dVar5 = 0x60629e8;
  FUN_06070414((*(volatile u32 *)0x060651C0), 0x60629e8);
  x012_cost_fill(0x18,dVar5,dVar6,iVar4,a4,a5);
  s1st_sound_cmd(0x22d);
  iVar2 = x012_unit_path_to(0x3e,dVar5,dVar6,iVar4,a4,a5);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  iVar2 = x012_unit_path_to(0x3f,dVar5,dVar6,iVar4,a4,a5);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  iVar2 = x012_unit_path_to(0x40,dVar5,dVar6,iVar4,a4,a5);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  dVar5 = 0x6064d3c;
  x012_path_dirs(0x3e,0x6064d3c,dVar6,iVar4,a4,a5);
  x012_path_dirs(0x3f,0x6064d3c,dVar6,iVar4,a4,a5);
  x012_path_dirs(0x40,0x6064d3c,dVar6,iVar4,a4,a5);
  x012_ai_return_home(0x3e,dVar5,dVar6,iVar4,a4);
  x012_unit_slot_param(0x3e, 0x2000);
  x012_unit_slot_param(0x3f, 0x2000);
  iVar2 = 0x2000;
  x012_unit_slot_param(0x40, 0x2000);
  x012_cost_fill(0x20,iVar2,dVar6,iVar4,a4,a5);
  (*(volatile u32 *)0x06023AF0) = 0x5f;
  iVar3 = 0xc0;
  iVar2 = a1_00;
  x012_unit_clear_status(0x80, 0x80, 0xC0);
  x006_light_set_level(0x10000);
  x002_flag_set(0x111);
  x012_cost_fill(1,iVar2,iVar3,iVar4,a4,a5);
  x002_flag_clear(0x111);
  iVar2 = (*(volatile u32 *)0x06023AF4);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x012_cost_fill(0x10,iVar2,iVar3,iVar4,a4,a5);
  x012_unit_slot_param(0x3e, -0x6000);
  iVar2 = 4;
  x012_e36(0x3e,4);
  x012_unit_set_ai_mode(0x3e,iVar2);
  x012_e19(0x3e,0x80,iVar3,iVar4);
  x012_cost_fill(0x10,a1_00,iVar3,iVar4,a4,a5);
  x012_e19(0x16,0x80,iVar3,iVar4);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x3e, 0x1);
  x012_cost_fill(0x30,iVar2,iVar3,iVar4,a4,a5);
  x012_unit_set_trigger_mask(0x3e,0x16);
  x012_e19(0x3e,0x80,iVar3,iVar4);
  x012_unit_set_trigger_mask(0x14,0x3e);
  x012_unit_set_trigger_mask(0x15,0x3e);
  x012_unit_set_trigger_mask(0x3d,0x3e);
  x012_unit_set_trigger_mask(0x16,0x3e);
  x012_unit_set_trigger_mask(0x17,0x3e);
  x012_ai_return_home_ex(0x5100000,0xff380000,0x2d00000,1,a4,a5);
  dVar5 = 0x700000;
  iVar4 = 0;
  iVar3 = 0x40;
  x012_occ_get(0xfffc0000,0x700000, 0x40, 0x0);
  x012_occ_clear();
  x012_cost_fill(0x10,dVar5,iVar3,iVar4,a4,a5);
  x012_e19(0x17,0x80,iVar3,iVar4);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x3d, 0x1);
  x012_cost_fill(0x18,iVar2,iVar3,iVar4,a4,a5);
  x012_unit_set_trigger_mask(0x3d,0x14);
  x012_e19(0x3d,0x80,iVar3,iVar4);
  x012_unit_has_held_triggers(0x14, 0x1);
  x012_e19(0x14,0x80,iVar3,iVar4);
  iVar2 = 3;
  x012_e36(0x15,3);
  x012_unit_set_ai_mode(0x15,iVar2);
  x012_e36(0x15,1);
  x012_e19(0x15,0x80,iVar3,iVar4);
  iVar2 = 0x3d;
  x012_unit_set_trigger_mask(0x14,0x3d);
  x012_cost_fill(0x10,iVar2,iVar3,iVar4,a4,a5);
  iVar2 = 3;
  x012_e36(0x3d,3);
  x012_unit_set_ai_mode(0x3d,iVar2);
  x012_e19(0x3d,0x80,iVar3,iVar4);
  x012_e19(0x3e,0x80,iVar3,iVar4);
  (*(volatile u32 *)0x06023AF4) = 0x1e;
  bank_s2_file_load(0x16a,0);
  x002_scene_load_files(1);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  s1st_hook_reset();
  s1st_task_off();
  s1st_callbacks_reset();
  x002_scene_load_files(2);
  iVar2 = x002_flag_test(0x131);
  if (iVar2 != 0) {
    x002_scene_load_files(0xc);
  }
  s1st_dsp_release();
  s1st_load_wait();
  x002_flag_set(0x843);
  return;
}

ORIG(0x0605F2CC) void f_0605F2CC(void)
{
  if ((*(volatile u32 *)0x06062E54) == 0xc) {
    s1st_sound_cmd(0x204);
  }
  (*(volatile u32 *)0x06062E54) = (*(volatile u32 *)0x06062E54) + -1;
  if ((*(volatile u32 *)0x06062E54) == 0) {
    (*(volatile u32 *)0x06062E54) = 0xc;
  }
  return;
}

ORIG(0x0605F308) void f_0605F308(void)
{
  short sVar1;
  short sVar2;
  int iVar3;
  uint a4;
  short sVar4;
  short sVar5;
  short sVar6;
  short sVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int off;
  
  a4 = (uint)*(byte *)((*(volatile u32 *)0x0602A054) + 0x11f);
  iVar3 = x002_flag_test(0x114);
  if ((iVar3 == 1) && ((int)a4 < 4)) {
    x002_flag_set(0x137);
    x002_cutscene_begin();
    if ((int)a4 < 4) {
      iVar3 = 0;
      off = a4 << 2;
      do {
        iVar12 = iVar3 + 0x91;
        iVar8 = (int)*(short *)(off + 0x6062e58);
        iVar11 = (int)*(short *)(((u8 *)0x06062E5A) + off);
        if (iVar3 == 1) {
          iVar8 = (int)(short)(*(short *)(off + 0x6062e58) + -1);
        }
        else if (iVar3 == 2) {
          iVar11 = (int)(short)(*(short *)(((u8 *)0x06062E5A) + off) + -1);
        }
        iVar10 = (int)*(short *)(off + 0x6062e54);
        sVar4 = *(short *)((int)&(*(volatile s16 *)0x06062E54) + off + 2);
        iVar9 = (int)sVar4;
        if (iVar3 == 1) {
          iVar10 = (int)(short)(*(short *)(off + 0x6062e54) + -1);
        }
        else if (iVar3 == 2) {
          iVar9 = (int)(short)(sVar4 + -1);
        }
        iVar9 = (iVar9 * 0x20 + 0x10) * 0x10000;
        x012_ai_return_home_ex((iVar10 * 0x20 + 0x10) * 0x10000,-1,iVar9,1);
        x012_occ_clear();
        x012_cost_fill(0x10);
        x012_ai_strategy_magic(iVar12,1);
        x012_unit_path_to_partial(iVar12,0x80000,0x40000);
        s1st_task_add(FN(0x0605F2CC),0x100);
        x012_e36(iVar12,2);
        iVar9 = (iVar11 * 0x20 + 0x10) * 0x10000;
        iVar10 = (iVar8 * 0x20 + 0x10) * 0x10000;
        x012_AI(iVar12,iVar10,iVar9);
        x012_unit_slot_flags(iVar12);
        x012_e36(iVar12,1);
        s1st_task_remove(FN(0x0605F2CC));
        FUN_06070480(iVar12);
        x012_cost_fill(0x10);
        if (a4 == 3) {
          x012_ai_return_home_ex(iVar10,-1,iVar9,1);
          x012_unit_slot_flags(iVar12);
          iVar8 = 0;
          do {
            iVar10 = x012_unit_path_to(iVar12);
            *(int *)(iVar10 + 0x1c) = *(int *)(iVar10 + 0x1c) + -0xccc;
            iVar10 = x012_unit_path_to(iVar12);
            *(int *)(iVar10 + 0x20) = *(int *)(iVar10 + 0x20) + -0xccc;
            iVar10 = x012_unit_path_to(iVar12);
            *(int *)(iVar10 + 0x24) = *(int *)(iVar10 + 0x24) + -0xccc;
            x012_cost_fill(1);
            iVar8 = iVar8 + 1;
          } while (iVar8 < 0x10);
          iVar8 = x012_unit_path_to(iVar12);
          *(undefined1 *)(iVar8 + 0x5c) = 0;
          x012_cost_fill(8);
          x007_unit_obj_free(iVar12);
          iVar11 = x002_get_unit_record(iVar12);
          *(undefined1 *)(iVar11 + 0x99) = 0;
          iVar12 = x002_get_unit_record(iVar12);
          *(undefined1 *)(iVar12 + 0x98) = 0;
        }
        iVar3 = iVar3 + 1;
      } while (iVar3 < 3);
    }
    iVar3 = 0;
    if ((int)a4 < 3) {
      iVar12 = a4 * 4;
      do {
        sVar4 = *(short *)(iVar12 + 0x6062e68);
        sVar5 = *(short *)(iVar12 + 0x6062e6a);
        iVar11 = iVar3 + 0x8e;
        if (iVar3 == 1) {
          sVar6 = -1;
          sVar7 = 1;
LAB_0605f524:
          sVar5 = sVar5 + sVar7;
          sVar4 = sVar4 + sVar6;
        }
        else if (iVar3 == 2) {
          sVar6 = 1;
          sVar7 = -1;
          goto LAB_0605f524;
        }
        sVar6 = *(short *)(iVar12 + 0x6062e64);
        sVar7 = *(short *)(f_06062E64 + iVar12 + 2);
        if (iVar3 == 1) {
          sVar1 = -1;
          sVar2 = 1;
LAB_0605f5ae:
          sVar7 = sVar7 + sVar2;
          sVar6 = sVar6 + sVar1;
        }
        else if (iVar3 == 2) {
          sVar1 = 1;
          sVar2 = -1;
          goto LAB_0605f5ae;
        }
        iVar9 = (sVar7 * 0x20 + 0x10) * 0x10000;
        x012_ai_return_home_ex((sVar6 * 0x20 + 0x10) * 0x10000,-1,iVar9,1);
        iVar3 = iVar3 + 1;
        x012_occ_clear();
        x012_cost_fill(0x10);
        x012_ai_strategy_magic(iVar11,1);
        x012_unit_path_to_partial(iVar11,0x80000,0x40000);
        s1st_task_add(FN(0x0605F2CC),0x100);
        x012_e36(iVar11,2);
        iVar9 = (sVar5 * 0x20 + 0x10) * 0x10000;
        x012_AI(iVar11,(sVar4 * 0x20 + 0x10) * 0x10000,iVar9);
        x012_unit_slot_flags(iVar11);
        x012_e36(iVar11,1);
        s1st_task_remove(FN(0x0605F2CC));
        FUN_06070480(iVar11);
        x012_cost_fill(0x10);
      } while (iVar3 < 3);
    }
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605F6CC) void f_0605F6CC(void)
{
  int iVar1;
  dword dVar2;
  int a3;
  dword dVar3;
  int iVar4;
  int unaff_r14;
  int in_pr;
  
  iVar1 = x002_flag_test(0x210);
  if ((iVar1 == 1) && (iVar1 = x002_flag_test(0x281), iVar1 == 0)) {
    x002_flag_set(0x281);
    x002_cutscene_begin();
    dVar3 = 0x1f00000;
    a3 = 1;
    x012_ai_return_home_ex(0x1b00000,-1,0x1f00000,1);
    iVar1 = 0x30;
    x012_cell_taken(0xff9c0000,0x30,dVar3,a3);
    x012_occ_clear();
    x012_cost_fill(0x10,iVar1,dVar3,a3);
    x012_ai_strategy_magic(0x8e,1,dVar3,a3);
    dVar2 = 0x900000;
    f_06060D0C(0xc2,0x1f00000, 0x900000);
    iVar1 = f_06060B44(0xc2);
    dVar3 = 0x6062e78;
    *(undefined1 *)(iVar1 + 0x5c) = 3;
    f_06060BDC(0xc2, 0x6062e78);
    f_06060C54(0xc2);
    x012_cost_fill(0x20,dVar3,dVar2,a3);
    (*(volatile u32 *)0x06023B04) = 0x9b3;
    x012_e19(0x8e,0x80,dVar2,a3);
    iVar4 = 0x2000;
    iVar1 = iVar4;
    x012_unit_slot_param(0x8e,0x2000);
    x012_cost_fill(8,iVar1,dVar2,a3);
    x012_unit_slot_param(0x8f,0x2000);
    iVar1 = iVar4;
    x012_unit_slot_param(0x90,0x2000);
    x012_cost_fill(0x20,iVar1,dVar2,a3);
    x012_e19(0x8e,0x80,dVar2,a3);
    iVar1 = iVar4;
    x012_unit_slot_param(0x8e,0x2000);
    x012_cost_fill(4,iVar1,dVar2,a3);
    x012_unit_slot_param(0x8f,0x2000);
    x012_unit_slot_param(0x90,0x2000);
    x012_cost_fill(8,iVar4,dVar2,a3);
    x012_unit_path_to_partial(0x8e,0x40000,0x20000,a3);
    x012_e36(0x8e,2);
    dVar3 = 0x1d00000;
    x012_AI(0x8e,0x1900000,0x1d00000,a3);
    x012_unit_slot_flags(0x8e);
    iVar1 = 1;
    x012_e36(0x8e,1);
    iVar1 = x012_unit_path_to(0x8e,iVar1,dVar3,a3);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x012_unit_path_to_partial(0x8f,0x40000,0x20000,a3);
    x012_e36(0x8f,2);
    dVar3 = 0x1d00000;
    x012_AI(0x8f,0x1900000,0x1d00000,a3);
    x012_unit_slot_flags(0x8f);
    iVar1 = 1;
    x012_e36(0x8f,1);
    iVar1 = x012_unit_path_to(0x8f,iVar1,dVar3,a3);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x012_unit_path_to_partial(0x90,0x40000,0x20000,a3);
    x012_e36(0x90,2);
    dVar2 = 0x1d00000;
    x012_AI(0x90,0x1900000,0x1d00000,a3);
    x012_unit_slot_flags(0x90);
    iVar4 = 1;
    x012_e36(0x90,1);
    iVar1 = x012_unit_path_to(0x90,iVar4,dVar2,a3);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x007_unit_obj_free(0x8e);
    iVar1 = x002_get_unit_record(0x8e);
    *(undefined1 *)(iVar1 + 0x99) = 0;
    iVar1 = x002_get_unit_record(0x8e);
    *(undefined1 *)(iVar1 + 0x98) = 0;
    x007_unit_obj_free(0x8f);
    iVar1 = x002_get_unit_record(0x8f);
    *(undefined1 *)(iVar1 + 0x99) = 0;
    iVar1 = x002_get_unit_record(0x8f);
    *(undefined1 *)(iVar1 + 0x98) = 0;
    x007_unit_obj_free(0x90);
    iVar1 = x002_get_unit_record(0x90);
    *(undefined1 *)(iVar1 + 0x99) = 0;
    iVar1 = x002_get_unit_record(0x90);
    *(undefined1 *)(iVar1 + 0x98) = 0;
    x012_cost_fill(0x18,iVar4,dVar2,a3);
    dVar3 = 0x6062f0c;
    f_06060BDC(0xc2, 0x6062f0c);
    x012_cost_fill(0x10,dVar3,dVar2,a3);
    x012_e19(0x3c,0x80,dVar2,a3);
    x012_e19(0x14,0x80,dVar2,a3);
    x012_e19(0x3c,0x80,dVar2,a3);
    iVar1 = x002_cutscene_end();
  }
  return;
}

ORIG(0x0605FB14) void f_0605FB14(int param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  
  x002_cutscene_begin();
  x003_msg_arg_set(param_1,1);
  (*(volatile u32 *)0x06023B04) = 0x9c7;
  x012_e19(-1,0x80,param_3,param_4);
  iVar1 = f_0605FB84(BANK_ITEM_S2(ITEM_S2_RUIN_MAP_1));
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9cc;
    x012_e19(-1,0x80,param_3,param_4);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x06061DCC) undefined1 f_06061DCC(undefined2 param_1,undefined4 param_2,undefined4 param_3,undefined2 *param_4, undefined2 *param_5)
{
  int iVar1;
  undefined1 uVar2;
  
  switch(param_1) {
  case 0x80:
  case 0x81:
  case 0x82:
  case 0x83:
  case 0x84:
  case 0x85:
  case 0x86:
    iVar1 = x002_flag_test(0x282);
    uVar2 = 0;
    if (iVar1 == 0) {
      *param_4 = 99;
      param_4[3] = 0;
      param_4[4] = 0xffff;
      *param_5 = 0xffff;
      param_5[1] = 0xffff;
      uVar2 = 1;
    }
    break;
  case 0x87:
  case 0x88:
    if (*(byte *)((*(volatile u32 *)0x0602A054) + 0x11f) < 2) {
      *param_4 = 99;
      param_4[3] = 0;
      param_4[4] = 0xffff;
      *param_5 = 0xffff;
      param_5[1] = 0xffff;
      return 1;
    }
  default:
    uVar2 = 0;
  }
  return uVar2;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
undefined4 f_0605E2B4(void);
void f_0605F998(void);

ORIG(0x0605E2B4) undefined4 f_0605E2B4(void)
{
  ((s32 (*)())f_0605F308)(0);
  f_0605F998();
  f_0605F6CC();
  return 0;
}

ORIG(0x0605F998) void f_0605F998(void)
{
  bool bVar1;
  int iVar2;
  dword a2;
  int a3;
  int iVar3;


  
  bVar1 = false;
  iVar3 = 0x87;
  do {
    iVar2 = x002_get_unit_record(iVar3);
    if (*(short *)(iVar2 + 0x82) != *(short *)(iVar2 + 0x10)) {
      bVar1 = true;
    }
    iVar3 = (int)(short)((short)iVar3 + 1);
  } while (iVar3 < 0x8c);
  iVar3 = x002_flag_test(0x211);
  if (((iVar3 == 1) || (iVar3 = x002_flag_test(0x212), iVar3 == 1)) || (bVar1)) {
    iVar3 = x002_flag_test(0x282);
    if (iVar3 == 0) {
      x002_flag_set(0x282);
      x002_cutscene_begin();
      a2 = 0x3300000;
      a3 = 1;
      x012_ai_return_home_ex(0x2900000,-1,0x3300000,1);
      iVar3 = 0x30;
      x012_cell_taken(0xffb00000,0x30);
      x012_occ_clear();
      x012_cost_fill(0x10);
      iVar2 = 0x80;
      x012_ai_strategy_magic(0x80,1);
      iVar3 = 1;
      x012_unit_has_held_triggers(0x80, 0x1);
      x012_cost_fill(0x10);
      (*(volatile u32 *)0x06023B04) = 0x9ab;
      x012_e19(0x80,0x80);
      x012_e19(0x3c,0x80);
      iVar3 = 2;
      x012_unit_has_held_triggers(0x80, 0x2);
      x012_cost_fill(0x18);
      x012_e19(0x80,0x80);
      iVar3 = 0;
      x012_unit_slot_param(0x80, 0x0);
      x012_cost_fill(0x10);
      iVar3 = -0x8000;
      x012_unit_slot_param(0x80, -0x8000);
      x012_cost_fill(0x10);
      iVar3 = 0x4000;
      x012_unit_slot_param(0x80, 0x4000);
      x012_cost_fill(8);
      iVar3 = 1;
      x012_unit_has_held_triggers(0x80, 0x1);
      x012_cost_fill(0x10);
      x012_e19(0x80,0x80);
      x012_cost_fill(0x20);
      x012_e19(0x3c,0x80);
      x012_e19(0x14,0x80);
      x012_e19(0x15,0x80);
      x012_e19(0x3c,0x80);
      x002_cutscene_end();
    }
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-10: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define FUN_06070468 ((s32 (*)())0x06070468)
void f_0605EDFC(void);

ORIG(0x0605EDFC) void f_0605EDFC(void)
{
  /* funcdiff: --stub 060701A4=0,06014090=0,0602A330=0,0602A33C=0,06070000=0,06070030=0,06070060=0,060700E4=0,06070150=0x60e0000,0607015C=0,06070168=0,06070180=0,0607018C=0,06070198=0,060701B0=0,060701BC=0,060701E0=0,060701F8=0,06070204=0,06070210=0,0607027C=0,06070288=0,06070294=0x60e0000 --nargs 060701A4=3,06014090=0,0602A330=0,0602A33C=0,06070000=1,06070030=2,06070060=1,060700E4=2,06070150=1,0607015C=3,06070168=2,06070180=1,0607018C=3,06070198=1,060701B0=2,060701BC=1,060701E0=2,060701F8=2,06070204=2,06070210=2,0607027C=4,06070288=0,06070294=0 --stub-captured */  /* cutscene exports stubbed; ai_strategy_item (reached through the in-file helper at 0605E1EC) reads stale stack words, and the helper's own frame is another one in the C build: the call and its four arguments are compared */
  volatile s16 list[6];   /* the stack list {20, 1, 21, 1, -1} of halfwords (12-byte frame) */
  u16 *puVar1;
  int iVar2;
  s16 *a1;
  s16 *a3;

  list[0] = 20;
  list[1] = 1;
  list[2] = 21;
  list[3] = 1;
  list[4] = -1;
  bank_s2_file_load(0x173,0);
  s1st_fade_to_black(0x73,0x1e);
  s1st_fade_wait();
  x002_cutscene_begin();
  FUN_06070468();
  x012_range_from_cost((int)list,0x2d0000);
  x012_battle_deploy(0x6062dac);
  x012_ai_return_home_ex(0x2800000,-1,0x3700000,0);
  a1 = (*(s16 *volatile *)0x0603CA80);
  a3 = (*(s16 *volatile *)0x0603CA80) + 1;
  *a3 = 0;
  puVar1 = (*(u16 *volatile *)0x0603CA20);
  puVar1[1] = 0;
  *a3 = 0x5ddd;
  *puVar1 = *a1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  iVar2 = x012_occ_build(0x603ca80,(int)a1);
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  iVar2 = x012_unit_path_to(0x3f);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x012_unit_path_to(0x40);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  x002_flag_set(0x280);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x012_cost_fill(0x1e);
  x012_unit_has_held_triggers(0x3e, 0x1);
  x012_cost_fill(0x20);
  (*(volatile u32 *)0x06023B04) = 0x9b8;
  x012_e19(0x3e,0x80);
  x012_unit_has_held_triggers(0x15, 0x1);
  x012_cost_fill(0x18);
  x012_e19(0x15,0x80);
  x012_unit_has_held_triggers(0x3e, 0x2);
  x012_cost_fill(0x30);
  x012_e19(0x3e,0x80);
  x012_unit_has_held_triggers(0x14, 0x1);
  x012_unit_has_held_triggers(0x3d, 0x1);
  x012_unit_has_held_triggers(0x15, 0x1);
  x012_cost_fill(0x1e);
  x012_unit_slot_param(0x3d, -0x8000);
  x012_unit_slot_param(0x15, 0x0);
  x012_cost_fill(0x18);
  x012_unit_slot_param(0x3d, -0x6000);
  x012_unit_slot_param(0x15, -0x2000);
  x012_cost_fill(0x18);
  x012_e36(0x14,4);
  x012_unit_set_ai_mode(0x14);
  x012_e19(0x14,0x80);
  x012_unit_has_held_triggers(0x3e, 0x2);
  x012_cost_fill(0x20);
  x012_e19(0x3e,0x80);
  x012_e36(0x3d,3);
  x012_unit_set_ai_mode(0x3d);
  x012_e19(0x3d,0x80);
  x012_unit_has_held_triggers(0x3e, 0x1);
  x012_cost_fill(0x30);
  x012_unit_has_held_triggers(0x15, 0x1);
  x012_cost_fill(0x18);
  x012_e19(0x15,0x80);
  x012_e19(0x3e,0x80);
  ((s32 (*)())f_0605E1EC)(0x3e);
  x012_unit_has_held_triggers(0x15, 0x1);
  x012_cost_fill(0x18);
  x012_unit_set_trigger_mask(0x15,0x14);
  x012_e19(0x15,0x80);
  x012_e36(0x3d,3);
  x012_unit_set_ai_mode(0x3d);
  x012_unit_set_trigger_mask(0x3d,0x14);
  x012_e19(0x3d,0x80);
  x012_e36(0x14,3);
  x012_unit_set_ai_mode(0x14);
  x012_e19(0x14,0x80);
  x012_unit_has_held_triggers(0x3d, 0x1);
  x012_cost_fill(0x18);
  x012_monster(0x3d,0x15);
  x012_cost_fill(0x20);
  x012_unit_set_trigger_mask(0x3d,0x14);
  x012_unit_set_trigger_mask(0x15,0x14);
  x012_cost_fill(0x10);
  x012_e36(0x3d,3);
  x012_e36(0x15,3);
  x012_unit_set_ai_mode(0x15);
  x012_e36(0x3d,2);
  x012_AI(0x3d,0x2900000,0x3500000);
  x012_e36(0x15,2);
  x012_AI(0x15,0x2900000,0x3500000);
  x012_unit_slot_flags(0x15);
  x012_e36(0x15,1);
  iVar2 = x012_unit_path_to(0x3d);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x012_unit_path_to(0x15);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  x012_cost_fill(0x10);
  x012_unit_path_to_partial(0x14,0x40000,0x20000);
  x012_e36(0x14,2);
  x012_AI(0x14,0x2300000,0x3500000);
  x012_unit_slot_flags(0x14);
  x012_e36(0x14,1);
  iVar2 = x012_unit_path_to(0x14);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  x012_cost_fill(0x18);
  x012_ai_return_home_ex(0x3300000,0xff380000,0x3d00000,1);
  x012_occ_clear();
  x012_path_dirs(0x3f,0x6062b20);
  x012_e36(0x3f,2);
  x012_AI(0x3f,0x3100000,0x3f00000);
  x012_cost_fill(0x30);
  x012_unit_slot_param(0x3f, -0x6000);
  x012_path_dirs(0x40,0x6062b20);
  x012_e36(0x40,2);
  x012_AI(0x40,0x3300000,0x3d00000);
  x012_unit_slot_flags(0x40);
  x012_e36(0x40,1);
  x012_unit_slot_param(0x40, -0x6000);
  x012_cost_fill(0x10);
  x012_unit_has_held_triggers(0x3f, 0x1);
  x012_cost_fill(0x18);
  x012_e19(0x3f,0x80);
  x012_unit_has_held_triggers(0x3f, 0x1);
  x012_unit_has_held_triggers(0x40, 0x1);
  x012_cost_fill(0x20);
  x012_monster(0x3f,0x40);
  x012_cost_fill(0x10);
  x012_unit_has_held_triggers(0x3f, 0x1);
  x012_unit_has_held_triggers(0x40, 0x1);
  x012_cost_fill(0x20);
  x012_path_dirs(0x40,0x6062ba0);
  x012_cost_fill(0x10);
  x012_path_dirs(0x3f,0x6062ba0);
  x012_ai_return_home(0x40);
  s1st_sound_cmd(0xf0);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_flag_set(0x11a);
  x002_cutscene_end();
  return;
}

