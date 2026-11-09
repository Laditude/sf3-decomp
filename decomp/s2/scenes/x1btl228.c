/* X1BTL228.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_fade_white ((s32 (*)())0x06014284)
#define x005_camera_shake ((s32 (*)())0x0603CAB0)
#define x006_light_tint ((s32 (*)())0x06043E2C)
#define x006_texanim_pause ((s32 (*)())0x06043DE4)
#define x007_unit_obj ((s32 (*)())0x0605450C)
#define x007_unit_obj_slot ((s32 (*)())0x0605453C)
#define x007_units_list ((s32 (*)())0x060545B4)
#define FUN_06070408 ((s32 (*)())0x06070408)
#define FUN_06070414 ((s32 (*)())0x06070414)
#define FUN_0607042c ((s32 (*)())0x0607042C)
#define FUN_06070450 ((s32 (*)())0x06070450)
#define FUN_06070480 ((s32 (*)())0x06070480)
#define f_0605E85C ((s32 (*)())0x0605E85C)
#define f_0605E95C ((s32 (*)())0x0605E95C)
#define f_0605F1C0 ((s32 (*)())0x0605F1C0)
#define f_060602B0 ((s32 (*)())0x060602B0)
#define f_06060FA8 ((s32 (*)())0x06060FA8)
#define f_060611DC ((s32 (*)())0x060611DC)
#define f_06061FAC ((s32 (*)())0x06061FAC)
#define f_06062354 ((s32 (*)())0x06062354)
#define f_060623DC ((s32 (*)())0x060623DC)
#define f_060628B0 ((s32 (*)())0x060628B0)
#define f_06062F4C ((s32 (*)())0x06062F4C)
#define f_060631D4 ((s32 (*)())0x060631D4)
undefined4 f_0605E1F0(void);
void f_0605E208(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6);
undefined4 f_0605E348(int param_1);
undefined4 f_0605E554(int param_1,undefined4 param_2,int param_3,int param_4);
undefined4 f_0605E620(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
undefined4 f_0605E7B4(int param_1);
undefined4 f_0605E824(void);
void f_0605E8C8(void);
void f_0605E9C8(short param_1,int param_2,int param_3,int param_4);
undefined4 f_0605EB5C(void);
void f_0605F230(short param_1);
void f_0605F3A4(short param_1);
void f_0605F788(short param_1,short param_2);
void f_0605FBA4(undefined4 param_1,int param_2,int param_3,int param_4);
__attribute__((optimize("no-tree-switch-conversion", "no-jump-tables"))) void f_0605FCBC(short param_1,undefined4 param_2,int param_3,int param_4);
void f_0605FF40(undefined4 param_1,undefined4 param_2,int param_3,int param_4);
void f_06060090(void);
void f_060600E4(void);
undefined4 f_06061B10(short param_1);
undefined4 f_06061B64(short param_1,short param_2,short param_3);
undefined4 f_06061CD0(void);
uint f_06061E48(short param_1,short param_2);
undefined1 f_06061EC4(short param_1,short param_2);

ORIG(0x0605E1F0) undefined4 f_0605E1F0(void)
{
  x002_flag_set(0x22d);
  return 0;
}

ORIG(0x0605E208) void f_0605E208(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6)
{
  int iVar1;
  int iVar2;
  int a0;
  int a2;
  int a3;
  int in_pr;
  
  iVar1 = x002_get_unit_record(param_2);
  if (((param_1 == param_2) && (*(short *)(iVar1 + 0x82) != 0)) &&
     (*(char *)(iVar1 + 0x98) == '\x04')) {
    a0 = param_2 + 0x200;
    iVar2 = x002_flag_test(a0);
    if ((iVar2 == 0) &&
       ((iVar2 = x002_flag_test(param_3), iVar2 != 0 ||
        (iVar2 = x002_flag_test(param_4), iVar2 != 0)))) {
      iVar2 = x007_unit_obj(param_2);
      if (iVar2 != 0) {
        x002_cutscene_begin();
        a2 = *(int *)(iVar2 + 0x14);
        a3 = 1;
        x012_ai_return_home_ex(*(int *)(iVar2 + 0xc),-1,a2,1,a0,in_pr);
        x012_occ_clear();
        iVar2 = 1;
        x012_ai_strategy_magic(param_2,1,a2,a3,a0,in_pr);
        x012_cost_fill(10,iVar2,a2,a3,a0,in_pr);
        x012_ai_approach_attack(param_2,2,a2,a3,a0,in_pr);
        x012_AI(param_2,(param_5 * 0x20 + 0x10) * 0x10000,(param_6 * 0x20 + 0x10) * 0x10000,a3,a0);
        x012_unit_slot_flags(param_2);
        *(char *)(iVar1 + 0x7c) = (char)param_5;
        *(char *)(iVar1 + 0x7e) = (char)param_6;
        *(undefined1 *)(iVar1 + 0x7d) = *(undefined1 *)(param_6 * 0x80 + param_5 * 2 + 0x60b6000);
        x002_cutscene_end();
        x002_flag_set(a0);
      }
    }
  }
  return;
}

ORIG(0x0605E348) undefined4 f_0605E348(int param_1)
{
  int iVar1;
  int a2;
  int a3;
  int unaff_r14;
  int in_pr;
  
  s1st_debug_print_dec(param_1,0x18,10);
  (*(volatile s16 *)0x060666DC) = *(byte *)((*(volatile u32 *)0x0602A054) + 0x11f) - 9;
  iVar1 = x002_flag_test(0x114);
  if ((iVar1 == 1) && (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x02')) {
    if ((*(volatile s16 *)0x060666DC) == 6) {
      f_060600E4();
      return 2;
    }
    f_0605F3A4((int)(*(volatile s16 *)0x060666DC));
  }
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x04') {
    f_0605E208(param_1,0x88,0x267,0x267,9,0x16);
    f_0605E208(param_1,0x89,0x267,0x267,0x15,0x16);
    f_0605E208(param_1,0x8a,0x260,0x263,9,0x13);
    f_0605E208(param_1,0x8b,0x260,0x263,0x15,0x13);
    f_0605E208(param_1,0x8c,0x262,0x263,9,0xb);
    f_0605E208(param_1,0x8d,0x262,0x263,0x15,9);
    if ((*(volatile s16 *)0x060666DC) == 6) {
      iVar1 = x002_flag_test(0x114);
      if (iVar1 != 1) {
        return 0;
      }
      x002_cutscene_begin();
      iVar1 = x002_get_unit_record(0x84);
      a3 = 1;
      a2 = ((uint)*(byte *)(iVar1 + 0x7e) * 0x20 + 0x10) * 0x10000;
      x012_ai_return_home_ex
                (((uint)*(byte *)(iVar1 + 0x7c) * 0x20 + 0x10) * 0x10000,-1,a2,1,in_pr,unaff_r14);
      *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xccc;
      x012_occ_clear();
      (*(volatile u32 *)0x06023B04) = 0x9ea;
      x012_e19(0x84,0x80,a2,a3);
      x012_unit_slot_param(0x84,-0x8000);
      iVar1 = 2;
      x012_unit_has_held_triggers(0x84, 0x2);
      x012_ai_return_home(0x84,iVar1,a2,a3,in_pr);
      x012_e19(0x84,0x80,a2,a3);
      x012_e19(0x1d,0x80,a2,a3);
      iVar1 = 1;
      x012_unit_has_held_triggers(0x84, 0x1);
      x012_ai_return_home(0x84,iVar1,a2,a3,in_pr);
      x012_e19(0x84,0x80,a2,a3);
      x012_e19(0x1d,0x80,a2,a3);
      x002_cutscene_end();
    }
  }
  return 0;
}

ORIG(0x0605E554) undefined4 f_0605E554(int param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  
  x002_get_unit_record(param_1);
  f_060602B0();
  iVar1 = x002_get_unit_record(0x84);
  if (*(short *)(iVar1 + 0x82) < 1) {
    x002_cutscene_begin();
    (*(volatile u32 *)0x06023B04) = 0x9ef;
    x012_e19(0x80,0x80,param_3,param_4);
    x012_e19(0x1d,0x80,param_3,param_4);
    x002_cutscene_end();
    uVar2 = 1;
  }
  else {
    f_060623DC(param_1);
    iVar1 = 0x80;
    do {
      iVar3 = x002_get_unit_record(iVar1);
      if (((*(short *)(iVar3 + 0x82) == 0) && (*(char *)(iVar3 + 0x99) != '\0')) &&
         (((int)*(char *)(iVar3 + 0xf) & 0x80U) != 0)) {
        f_06062354(iVar1);
      }
      iVar1 = iVar1 + 1;
      uVar2 = 0;
    } while (iVar1 < 0xbc);
  }
  return uVar2;
}

ORIG(0x0605E620) undefined4 f_0605E620(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int a0;
  
  x002_cutscene_begin();
  a0 = 0x1d;
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x02') {
    (*(volatile u32 *)0x06023B04) = 0xa85;
    a0 = 0x3c;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0xa86;
  }
  x012_e19(a0,0x80,param_3,param_4);
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E7B4) undefined4 f_0605E7B4(int param_1)
{
  undefined4 uVar1;
  
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x02') {
    uVar1 = 0;
    if (param_1 == 1) {
      if ((short)(*(byte *)((*(volatile u32 *)0x0602A054) + 0x11f) - 9) < 2) {
        ((s32 (*)())f_0605FF40)();
        uVar1 = 1;
      }
      else {
        ((s32 (*)())f_0605FCBC)();
        uVar1 = 1;
      }
    }
  }
  else {
    uVar1 = 0;
    if (param_1 == 1) {
      uVar1 = f_0605EB5C();
      return uVar1;
    }
  }
  return uVar1;
}

ORIG(0x0605E824) undefined4 f_0605E824(void)
{
  x002_flag_set(0x27f);
  x002_force_nibble_set(0x74,0);
  x002_force_party_resize(0xc);
  x002_force_nibble_set(0x74,10);
  return 0;
}

ORIG(0x0605E8C8) void f_0605E8C8(void)
{
  int iVar1;
  word *pwVar2;
  
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x06066690) = s1st_vdp1_slot_alloc(iVar1,8,8,2,0x60b0000,0);
  f_0605E85C(0x3d,1,(*(volatile u32 *)0x06066690));
  iVar1 = 0;
  pwVar2 = (word *)0x6066698;
  do {
    *pwVar2 = 0x4210;
    iVar1 = iVar1 + 1;
    pwVar2 = pwVar2 + 1;
  } while (iVar1 < 4);
  return;
}

ORIG(0x0605E9C8) void f_0605E9C8(short param_1,int param_2,int param_3,int param_4)
{
  int iVar1;
  int unaff_r13;
  int in_pr;
  
  iVar1 = x012_unit_path_to(0x3d,param_2,param_3,param_4);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  iVar1 = x012_unit_path_to(0x84,param_2,param_3,param_4);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  x012_cost_fill((s16)((int)param_1),param_2,param_3,param_4);
  iVar1 = x012_unit_path_to(0x3d,param_2,param_3,param_4);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x012_unit_path_to(0x84,param_2,param_3,param_4);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  x012_cost_fill((s16)((int)param_1),param_2,param_3,param_4);
  return;
}

ORIG(0x0605EB5C) undefined4 f_0605EB5C(void)
{
  u32 pipe_frame[65];   /* the stack locals at Ghidra's offsets */
  short sVar1;
  int iVar2;
  int iVar3;
  int a0;
  undefined4 *puVar4;
  dword dVar5;
  int iVar6;
  undefined1 *a2;
  int in_r7;
  undefined1 *a3;
  short *psVar7;
  short *psVar8;
  int iVar9;
  uint uVar10;
  byte *pbVar11;
  byte *pbVar12;
  
  psVar7 = (short *)&(*(u8 *)((u8 *)pipe_frame + 0x0));
  psVar8 = (short *)&(*(u8 *)((u8 *)pipe_frame + 0x0));
  f_060631D4(((undefined1 *)((u8 *)pipe_frame + 0x1C)),0x605ea9c,0x30);
  iVar9 = 0;
  x002_cutscene_begin();
  x012_battle_tables_mask();
  f_0605E8C8();
  s1st_task_add(0x605e92c,0);
  (*(volatile u32 *)0x06066548) = FUN_06070408(0x721a);
  *(undefined1 *)((*(volatile u32 *)0x06066548) + 0x5c) = 0;
  *(dword *)((*(volatile u32 *)0x06066548) + 0x1c) = 0x10000;
  iVar2 = x002_get_unit_record(0x8e);
  iVar6 = ((uint)*(byte *)(iVar2 + 0x7e) * 0x20 + 0x10) * 0x10000;
  iVar2 = ((uint)*(byte *)(iVar2 + 0x7c) * 0x20 + 0x10) * 0x10000;
  FUN_06070450((*(volatile u32 *)0x06066548));
  do {
    iVar3 = x012_unit_path_to(iVar9 + 0x3e,iVar2,iVar6,in_r7,0xee00ac,0xab00ad);
    *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) | 2;
    iVar3 = x012_unit_path_to(iVar9 + 0x3e,iVar2,iVar6,in_r7,0xee00ac,0xab00ad);
    iVar9 = iVar9 + 1;
    *(byte *)(iVar3 + 0x5c) = *(byte *)(iVar3 + 0x5c) | 0x40;
  } while (iVar9 < 6);
  (*(volatile u32 *)0x06023B04) = 0x9dc;
  iVar2 = x002_get_unit_record(0x8e);
  pbVar11 = (byte *)(iVar2 + 0x7e);
  pbVar12 = (byte *)(iVar2 + 0x7c);
  iVar3 = 1;
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xccc;
  iVar9 = ((uint)*pbVar11 * 0x20 + 0x10) * 0x10000;
  x012_ai_return_home_ex(((uint)*pbVar12 * 0x20 + 0x10) * 0x10000,-1,iVar9,1,0xee00ac,0xab00ad);
  x012_occ_clear();
  s1st_sound_cmd(0xf0);
  x012_unit_slot_param(0x8e,-0x8000);
  iVar6 = 0x80;
  x012_e19(0x8e,0x80,iVar9,iVar3);
  iVar2 = 2;
  x012_unit_has_held_triggers(0x8e, 0x2);
  x012_ai_return_home(0x8e,iVar2,iVar9,iVar3,0xee00ac);
  x012_e19(0x8e,0x80,iVar9,iVar3);
  x012_e19(0x1d,0x80,iVar9,iVar3);
  iVar2 = 2;
  x012_unit_has_held_triggers(0x8e, 0x2);
  x012_ai_return_home(0x8e,iVar2,iVar9,iVar3,0xee00ac);
  x012_e19(0x8e,0x80,iVar9,iVar3);
  x012_e19(0x1d,0x80,iVar9,iVar3);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x8e, 0x1);
  x012_ai_return_home(0x8e,iVar2,iVar9,iVar3,0xee00ac);
  x012_e19(0x8e,0x80,iVar9,iVar3);
  iVar2 = 2;
  x012_unit_has_held_triggers(0x8e, 0x2);
  x012_ai_return_home(0x8e,iVar2,iVar9,iVar3,0xee00ac);
  x012_e19(0x8e,0x80,iVar9,iVar3);
  x012_e19(0x1d,0x80,iVar9,iVar3);
  iVar2 = 1;
  x012_unit_has_held_triggers(0x8e, 0x1);
  x012_ai_return_home(0x8e,iVar2,iVar9,iVar3,0xee00ac);
  x012_e19(0x8e,0x80,iVar9,iVar3);
  x012_cost_fill(0x18,iVar6,iVar9,iVar3,0xee00ac,0xab00ad);
  s1st_sound_cmd(0x221);
  (*(volatile u32 *)0x06023AF4) = 8;
  iVar2 = 8;
  s1st_fade_white((*(volatile u32 *)0x06023AF0),8);
  s1st_fade_wait();
  iVar2 = x012_unit_path_to(0x8e,iVar2,iVar9,iVar3,0xee00ac,0xab00ad);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar6 = ((uint)*pbVar11 * 0x20 + 0x10) * 0x10000;
  iVar2 = ((uint)*pbVar12 * 0x20 + 0x10) * 0x10000;
  x012_ai_strategy_item(0x3d,iVar2,iVar6,iVar3,0xee00ac);
  iVar2 = x012_unit_path_to(0x84,iVar2,iVar6,iVar3,0xee00ac,0xab00ad);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = ((uint)*pbVar11 * 0x20 + 0x10) * 0x10000;
  x012_ai_strategy_item(0x84,((uint)*pbVar12 * 0x20 + 0x10) * 0x10000,iVar2,iVar3,0xee00ac);
  x012_path_dirs(0x84,0x60632f4,iVar2,iVar3,0xee00ac,0xab00ad);
  x012_e36(0x84,0);
  iVar2 = 0;
  do {
    sVar1 = *psVar7;
    psVar7 = psVar7 + 1;
    iVar9 = 8;
    f_06060FA8(1,(int)sVar1,2, 0x8);
    iVar2 = iVar2 + 1;
    iVar6 = -0x10;
  } while (iVar2 < 0xc);
  iVar2 = -0x10;
  x006_light_tint(-0x10,-0x10,-0x10);
  x002_flag_set(0x111);
  x012_cost_fill(1,iVar2,iVar6,iVar9,0xee00ac,0xab00ad);
  x002_flag_clear(0x111);
  iVar2 = 0;
  *(undefined1 *)((*(volatile u32 *)0x06066548) + 0x5c) = 6;
  a2 = &(*(volatile u16 *)0x0606669A);
  a3 = &(*(volatile u16 *)0x0606669C);
  do {
    (*(volatile u16 *)0x06066698) = 0x1084;
    (*(volatile u16 *)0x0606669A) = 0x1084;
    (*(volatile u16 *)0x0606669C) = 0x1084;
    iVar2 = iVar2 + 1;
    (*(volatile u16 *)0x0606669E) = 0x1084;
  } while (iVar2 < 0x10);
  uVar10 = 0;
  iVar2 = (*(volatile u32 *)0x06023AF4);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x012_cost_fill(0x30,iVar2,(int)a2,(int)a3,0xee00ac,0xab00ad);
  s1st_sound_cmd(0x255);
  iVar2 = (*(volatile u32 *)0x0603CA80);
  dVar5 = 0x6063340;
  *(undefined4 *)((*(volatile u32 *)0x0603CA80) + 0x10) = 0x20;
  *(dword *)(iVar2 + 4) = 0xfeaaaaab;
  x012_path_dirs(0x3d,0x6063340,(int)a2,(int)a3,0xee00ac,0xab00ad);
  x012_cost_fill(0x30,dVar5,(int)a2,(int)a3,0xee00ac,0xab00ad);
  dVar5 = 0x606356c;
  FUN_06070414((*(volatile u32 *)0x06066548), 0x606356c);
  do {
    (*(volatile u16 *)0x06066698) =
         (ushort)((uVar10 + 8 & 0x1f) << 10) |
         (ushort)((((int)(((uVar10 & 0x80000000) != 0) + uVar10) >> 1) + 4U & 0x1f) << 5) |
         (short)uVar10 + 6U & 0x1f;
    (*(volatile u16 *)0x0606669A) = (*(volatile u16 *)0x06066698);
    (*(volatile u16 *)0x0606669C) = (*(volatile u16 *)0x06066698);
    (*(volatile u16 *)0x0606669E) = (*(volatile u16 *)0x06066698);
    x012_cost_fill(4,dVar5,(int)a2,(int)a3,0xee00ac,0xab00ad);
    uVar10 = uVar10 + 1;
  } while ((int)uVar10 < 0x10);
  iVar2 = 0;
  do {
    ((s32 (*)())f_0605E9C8)(0xc);
    iVar2 = iVar2 + 1;
  } while (iVar2 < 2);
  dVar5 = 0x10000000;
  x012_ai_strategy_item(0x3d,0x10000000,0x10000000,(int)a3,0xee00ac);
  (*(volatile u32 *)0x06023AF4) = 1;
  iVar2 = 0xff;
  iVar6 = 0xc0;
  x012_unit_clear_status(0xff, 0xC0, 0xFF);
  x012_cost_fill(0x10,iVar6,iVar2,(int)a3,0xee00ac,0xab00ad);
  (*(volatile u32 *)0x06023AF4) = 0x40;
  iVar6 = 0x40;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),0x40);
  s1st_sound_cmd(0x226);
  x012_cost_fill(0x10,iVar6,iVar2,(int)a3,0xee00ac,0xab00ad);
  x012_path_dirs(0x84,0x60634ac,iVar2,(int)a3,0xee00ac,0xab00ad);
  iVar6 = 1;
  x012_e36(0x84,1);
  x012_cost_fill(0x60,iVar6,iVar2,(int)a3,0xee00ac,0xab00ad);
  s1st_sound_cmd(9);
  FUN_06070480(0x84);
  x012_ai_strategy_item(0x8e,0x10000000,0x10000000,(int)a3,0xee00ac);
  iVar2 = x002_get_unit_record(0x8e);
  *(undefined2 *)(iVar2 + 0x82) = 0;
  *(undefined1 *)(iVar2 + 0x99) = 0;
  x012_e19(0x1d,0x80,dVar5,(int)a3);
  iVar2 = 2;
  x012_unit_has_held_triggers(0x84, 0x2);
  x012_ai_return_home(0x84,iVar2,dVar5,(int)a3,0xee00ac);
  s1st_sound_cmd(0x227);
  x012_e19(0x84,0x80,dVar5,(int)a3);
  x012_e19(0x1d,0x80,dVar5,(int)a3);
  iVar2 = 2;
  x012_unit_has_held_triggers(0x84, 0x2);
  x012_ai_return_home(0x84,iVar2,dVar5,(int)a3,0xee00ac);
  x012_e19(0x84,0x80,dVar5,(int)a3);
  (*(volatile u32 *)0x06023AF4) = 8;
  s1st_fade_white((*(volatile u32 *)0x06023AF0),8);
  iVar2 = 0;
  s1st_fade_wait();
  f_0605E95C();
  do {
    sVar1 = *psVar8;
    psVar8 = psVar8 + 1;
    iVar9 = 8;
    iVar6 = 2;
    f_06060FA8(0,(int)sVar1, 0x2, 0x8);
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0xc);
  *(undefined1 *)((*(volatile u32 *)0x06066548) + 0x5c) = 0;
  *(dword *)((*(volatile u32 *)0x0603CA80) + 4) = 0xfe000000;
  (*(volatile u32 *)0x06023AF4) = 0x1e;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),0x1e);
  s1st_fade_wait();
  iVar2 = 0x80;
  x012_e19(0x1d,0x80,iVar6,iVar9);
  s1st_task_remove(0x605e92c);
  *(undefined1 *)((*(volatile u32 *)0x06066548) + 0x5c) = 0;
  iVar3 = 0;
  do {
    a0 = x012_unit_path_to(iVar3 + 0x3d,iVar2,iVar6,iVar9,0xee00ac,0xab00ad);
    x005_obj_free(a0);
    puVar4 = (undefined4 *)x007_unit_obj_slot(iVar3 + 0x3d);
    *puVar4 = 0;
    iVar3 = iVar3 + 1;
  } while (iVar3 < 7);
  x002_flag_set(0x290);
  x002_cutscene_end();
  return 1;
}

ORIG(0x0605F230) void f_0605F230(short param_1)
{
  undefined1 *puVar1;
  int iVar2;
  undefined1 *puVar3;
  int iVar4;
  
  iVar4 = (int)param_1;
  if (0 < iVar4) {
    f_06062F4C(2,2,0x21,0x2f,10,4);
    f_060628B0(2,2,0x21,0x32,10,4);
    f_060628B0(2,2,0x21,0x36,10,1);
    if (iVar4 < 6) {
      f_06062F4C(2,2,0x21,(s16)((int)(short)(param_1 * -4 + 0x2f)),10,(int)(short)(param_1 * 4));
      f_060628B0(2,2,0x21,(s16)((int)(short)(param_1 * -4 + 0x32)),10,(int)(short)(param_1 * 4));
      iVar2 = 0;
      if (0 < iVar4) {
        puVar1 = (undefined1 *)0x60b6ac7;
        puVar3 = &(*(volatile u8 *)0x060B6AD1);
        do {
          *puVar1 = 2;
          *puVar3 = 2;
          puVar3 = puVar3 + 0x200;
          iVar2 = iVar2 + 1;
          puVar1 = puVar1 + 0x200;
        } while (iVar2 < iVar4);
      }
    }
  }
  return;
}

ORIG(0x0605F3A4) void f_0605F3A4(short param_1)
{
  short sVar1;
  bool bVar2;
  word *pwVar3;
  undefined2 *puVar4;
  dword dVar5;
  dword a2;
  int a2_00;
  int iVar6;
  int a3;
  short *psVar7;
  int iVar8;
  int iVar9;
  int in_pr;
  int in_stack_ffffffe0;
  
  iVar9 = (int)param_1;
  if ((iVar9 - 1U & 0xffff) < 5) {
    (*(volatile u16 *)0x060666DE) = 0;
    iVar8 = 0;
    puVar4 = (undefined2 *)0x60666b0;
    do {
      *puVar4 = 0xffff;
      iVar8 = iVar8 + 1;
      puVar4 = puVar4 + 1;
    } while (iVar8 < 0x14);
    x002_flag_set(0x2a0);
    x002_cutscene_begin();
    if (iVar9 == 1) {
      a2 = 0x2d00000;
      iVar6 = 1;
      iVar8 = -1;
      x012_ai_return_home_ex(0x4b00000,-1,0x2d00000,1,in_stack_ffffffe0,in_pr);
      (*(u16 *volatile *)0x0603CA80)[1] = 0x6000;
    }
    else {
      a2 = ((iVar9 * 4 + 0xe) * 0x20 + 0x10) * 0x10000;
      iVar6 = 1;
      iVar8 = -1;
      x012_ai_return_home_ex(0x4b00000,-1,a2,1,in_stack_ffffffe0,in_pr);
      pwVar3 = (*(u16 *volatile *)0x0603CA80);
      (*(u16 *volatile *)0x0603CA80)[1] = 0x6000;
      *pwVar3 = 0xe650;
      pwVar3[8] = 0;
      pwVar3[9] = 0x20;
      *(dword *)(pwVar3 + 2) = 0xfd000000;
      x012_occ_clear();
    }
    x012_cost_fill(0x20,iVar8,a2,iVar6,in_stack_ffffffe0,in_pr);
    if (iVar9 == 1) {
      x005_camera_shake(0x10000,8);
    }
    (*(volatile u32 *)0x06067104) = 0x9999;
    iVar8 = 0;
    psVar7 = (short *)0x60632bc;
    do {
      if ((iVar8 == 0) || (iVar8 == 5)) {
        sVar1 = *psVar7;
        dVar5 = 0x6063944;
      }
      else {
        sVar1 = *psVar7;
        dVar5 = 0x6063984;
      }
      psVar7 = psVar7 + 1;
      f_060611DC((int)sVar1,dVar5);
      iVar8 = iVar8 + 1;
    } while (9 >= iVar8);
    x006_texanim_pause((uint)(9 < iVar8),0);
    s1st_sound_cmd(0x27e);
    if (iVar9 == 1) {
      dVar5 = 0x60635c8;
      FUN_06070414((*(volatile u32 *)0x06067100), 0x60635c8);
      x012_cost_fill(0x5a,dVar5,a2,iVar6,in_stack_ffffffe0,in_pr);
      pwVar3 = (*(u16 *volatile *)0x0603CA80);
      (*(u16 *volatile *)0x0603CA80)[1] = 0x8aaa;
      *pwVar3 = 0xe650;
      pwVar3[8] = 0;
      pwVar3[9] = 0x20;
      *(dword *)(pwVar3 + 2) = 0xfd000000;
      x012_cost_fill(0x72,dVar5,a2,iVar6,in_stack_ffffffe0,in_pr);
      iVar8 = 0;
      f_0605F788(1, 0x0);
      x012_cost_fill(0x10,iVar8,a2,iVar6,in_stack_ffffffe0,in_pr);
      f_060611DC((int)(*(volatile u8 *)0x060632D0),0x6063614);
      dVar5 = 0x6063760;
      f_060611DC((int)(*(volatile u8 *)0x060632D2), 0x6063760);
      x012_cost_fill(0x10,dVar5,a2,iVar6,in_stack_ffffffe0,in_pr);
    }
    else {
      dVar5 = 0x6063588;
      FUN_06070414((*(volatile u32 *)0x06067100), 0x6063588);
      x012_cost_fill(0x20,dVar5,a2,iVar6,in_stack_ffffffe0,in_pr);
      iVar8 = 0;
      f_0605F788((s16)(iVar9), 0x0);
      x012_cost_fill(0x20,iVar8,a2,iVar6,in_stack_ffffffe0,in_pr);
      f_060611DC((int)*(short *)(iVar9 * 4 + 0x60632cc),0x6063614);
      f_060611DC((int)*(short *)(iVar9 * 4 + 0x60632ce),0x6063760);
    }
    iVar8 = 1;
    f_0605F788((s16)(iVar9), 0x1);
    x012_cost_fill(0x20,iVar8,a2,iVar6,in_stack_ffffffe0,in_pr);
    iVar8 = 2;
    f_0605F788((s16)(iVar9), 0x2);
    x012_cost_fill(0x20,iVar8,a2,iVar6,in_stack_ffffffe0,in_pr);
    f_0605F788((s16)(iVar9),3);
    iVar8 = 0;
    FUN_0607042c((*(volatile u32 *)0x06067100));
    psVar7 = (short *)0x60632bc;
    do {
      sVar1 = *psVar7;
      psVar7 = psVar7 + 1;
      f_060611DC((int)sVar1,0x60664c8);
      iVar8 = iVar8 + 1;
      bVar2 = 9 < iVar8;
    } while (!bVar2);
    x006_texanim_pause((uint)bVar2,(uint)bVar2);
    s1st_sound_cmd(0xfb);
    s1st_sound_cmd(0x282);
    iVar8 = 8;
    x005_camera_shake(0x30000,8);
    x012_cost_fill(0x10,iVar8,a2,iVar6,in_stack_ffffffe0,in_pr);
    iVar8 = 8;
    x005_camera_shake(0,8);
    x012_cost_fill(0x10,iVar8,a2,iVar6,in_stack_ffffffe0,in_pr);
    pwVar3 = (*(u16 *volatile *)0x0603CA80);
    (*(volatile u32 *)0x06067104) = 0;
    *(*(u16 *volatile *)0x0603CA80) = 0xec00;
    *(dword *)(pwVar3 + 2) = 0xfe000000;
    x012_cost_fill(0x10,iVar8,a2,iVar6,in_stack_ffffffe0,in_pr);
    ((s32 (*)())f_0605FBA4)((s16)(iVar9));
    x012_cost_fill(0x10,iVar8,a2,iVar6,in_stack_ffffffe0,in_pr);
    if (iVar9 == 1) {
      (*(volatile u32 *)0x06023B04) = 0x9d8;
      x012_e19(0x3c,0x80,a2,iVar6);
    }
    if (iVar9 == 5) {
      iVar8 = x002_get_unit_record(0x14);
      a3 = 1;
      iVar6 = -1;
      (*(u16 *volatile *)0x0603CA80)[1] = 0xc000;
      a2_00 = ((uint)*(byte *)(iVar8 + 0x7e) * 0x20 + 0x10) * 0x10000;
      x012_ai_return_home_ex
                (((uint)*(byte *)(iVar8 + 0x7c) * 0x20 + 0x10) * 0x10000,-1,a2_00,1,
                 in_stack_ffffffe0,in_pr);
      x012_cost_fill(0x20,iVar6,a2_00,a3,in_stack_ffffffe0,in_pr);
      x012_occ_clear();
      (*(volatile u32 *)0x06023B04) = 0x9d9;
      x012_e19(0x3c,0x80,a2_00,a3);
      iVar8 = 1;
      x012_unit_has_held_triggers(0x14, 0x1);
      x012_ai_return_home(0x14,iVar8,a2_00,a3,in_stack_ffffffe0);
      iVar6 = -0x8000;
      iVar8 = iVar6;
      x012_unit_slot_param(0x14,-0x8000);
      x012_cost_fill(0x10,iVar8,a2_00,a3,in_stack_ffffffe0,in_pr);
      iVar8 = 0;
      x012_unit_slot_param(0x14,0x0);
      x012_cost_fill(0x10,iVar8,a2_00,a3,in_stack_ffffffe0,in_pr);
      x012_unit_slot_param(0x14,-0x8000);
      x012_cost_fill(0x10,iVar6,a2_00,a3,in_stack_ffffffe0,in_pr);
      x012_e19(0x14,0x80,a2_00,a3);
      x012_e19(0x3c,0x80,a2_00,a3);
    }
    x002_cutscene_end();
    f_0605F1C0((s16)(iVar9));
  }
  return;
}

ORIG(0x0605F788) void f_0605F788(short param_1,short param_2)
{
  u32 pipe_frame[29];   /* the stack locals at Ghidra's offsets */
  short sVar1;
  int iVar2;
  undefined2 *puVar3;
  undefined1 *puVar4;
  uint uVar5;
  short *psVar6;
  ushort uVar7;
  dword dVar8;
  short *psVar9;
  dword dVar10;
  short *a2;
  short *psVar11;
  int iVar12;
  int iVar13;
  undefined1 *puVar14;
  char cVar15;
  short asStackY_ae [10];
  undefined1 auStackY_9a [20];
  undefined1 auStackY_86 [26];
  
  puVar3 = (undefined2 *)&(*(u8 *)((u8 *)pipe_frame + 0x0));
  psVar11 = (short *)&(*(u8 *)((u8 *)pipe_frame + 0x0));
  psVar9 = (short *)&(*(u8 *)((u8 *)pipe_frame + 0x0));
  psVar6 = (short *)&(*(u8 *)((u8 *)pipe_frame + 0x0));
  a2 = (short *)&(*(u8 *)((u8 *)pipe_frame + 0x0));
  puVar14 = &(*(u8 *)((u8 *)pipe_frame + 0x0));
  uVar7 = (param_1 + -1) * 4 + param_2 + 0x11;
  (*(undefined4 *)((u8 *)pipe_frame + 0x3C)) = (uint)(short)(uVar7 + 4);
  iVar12 = 0;
  do {
    *puVar3 = 0;
    puVar3[10] = 0;
    puVar3[0x14] = 0;
    iVar12 = iVar12 + 1;
    puVar3 = puVar3 + 1;
  } while (iVar12 < 10);
  iVar12 = x007_units_list(0x6066550);
  (*(int *)((u8 *)pipe_frame + 0x48)) = (int)(short)iVar12;
  iVar13 = 0;
  if (0 < (short)iVar12) {
    do {
      sVar1 = *(short *)(iVar13 * 2 + 0x6066550);
      iVar12 = (int)sVar1;
      if (iVar12 == -1) break;
      if ((iVar12 != 0x3c) &&
         (iVar12 = x002_get_unit_record(iVar12), *(char *)(iVar12 + 0x98) == '\x02')) {
        if (*(byte *)(iVar12 + 0x7e) == uVar7) {
          if ((0x20 < *(byte *)(iVar12 + 0x7c)) && (*(byte *)(iVar12 + 0x7e) < 0x2b)) {
            asStackY_ae[*(byte *)(iVar12 + 0x7c)] = sVar1;
            goto LAB_0605f8a2;
          }
        }
        if (*(byte *)(iVar12 + 0x7e) == (*(undefined4 *)((u8 *)pipe_frame + 0x3C))) {
          uVar5 = (uint)*(byte *)(iVar12 + 0x7c);
          if ((uVar5 < 0x21) || (0x2a < *(byte *)(iVar12 + 0x7e))) goto LAB_0605f86e;
          puVar4 = auStackY_9a;
        }
        else {
LAB_0605f86e:
          if ((((uint)*(byte *)(iVar12 + 0x7e) != (*(undefined4 *)((u8 *)pipe_frame + 0x3C)) + 1) ||
              (uVar5 = (uint)*(byte *)(iVar12 + 0x7c), uVar5 < 0x21)) ||
             (0x2a < *(byte *)(iVar12 + 0x7e))) goto LAB_0605f8a2;
          puVar4 = auStackY_86;
        }
        *(undefined2 *)(puVar4 + uVar5 * 2) = 0xffff;
      }
LAB_0605f8a2:
      iVar13 = iVar13 + 1;
    } while (iVar13 < (*(int *)((u8 *)pipe_frame + 0x48)));
  }
  iVar12 = 0;
  do {
    if ((*psVar11 != 0) && (psVar11[10] == 0)) {
      psVar11[10] = *psVar11;
      *psVar11 = 0;
    }
    iVar12 = iVar12 + 1;
    psVar11 = psVar11 + 1;
  } while (iVar12 < 10);
  iVar12 = 0;
  do {
    if (*psVar9 != 0) {
      uVar5 = 0;
      do {
        if ((uVar5 + ((int)uVar5 < 5) & 1) == 0) {
          iVar13 = ((int)(((uVar5 & 0x80000000) != 0) + uVar5) >> 1) + iVar12 + 1;
          if (iVar13 < 10) goto LAB_0605f928;
        }
        else {
          iVar13 = (iVar12 + -1) - ((int)(((uVar5 & 0x80000000) != 0) + uVar5) >> 1);
          if (-1 < iVar13) {
LAB_0605f928:
            if (((short *)((u8 *)pipe_frame + 0x14))[iVar13] == 0) {
              ((short *)((u8 *)pipe_frame + 0x14))[iVar13] = *psVar9;
              *psVar9 = 0;
              break;
            }
          }
        }
        uVar5 = uVar5 + 1;
      } while ((int)uVar5 < 10);
    }
    iVar12 = iVar12 + 1;
    psVar9 = psVar9 + 1;
  } while (iVar12 < 10);
  iVar12 = 0;
  do {
    sVar1 = *psVar6;
    psVar11 = (short *)(int)sVar1;
    if ((sVar1 != 0) && (psVar6[0x14] == 0)) {
      psVar6[0x14] = sVar1;
      *psVar6 = 0;
    }
    iVar12 = iVar12 + 1;
    psVar6 = psVar6 + 1;
  } while (iVar12 < 10);
  iVar12 = 0;
  dVar8 = 9;
  do {
    if (*a2 != 0) {
      uVar5 = 0;
      do {
        psVar11 = a2;
        if ((uVar5 + ((int)uVar5 < 5) & 1) == 0) {
          iVar13 = ((int)(((uVar5 & 0x80000000) != 0) + uVar5) >> 1) + iVar12 + 1;
          if (iVar13 < 10) goto LAB_0605f9ca;
        }
        else {
          iVar13 = (iVar12 + -1) - ((int)(((uVar5 & 0x80000000) != 0) + uVar5) >> 1);
          if (-1 < iVar13) {
LAB_0605f9ca:
            if (((short *)((u8 *)pipe_frame + 0x28))[iVar13] == 0) {
              ((short *)((u8 *)pipe_frame + 0x28))[iVar13] = *a2;
              *a2 = 0;
              break;
            }
          }
        }
        uVar5 = uVar5 + 1;
      } while ((int)uVar5 < 10);
    }
    iVar12 = iVar12 + 1;
    a2 = a2 + 1;
    if (9 < iVar12) {
      (*(int *)((u8 *)pipe_frame + 0x48)) = 0;
      iVar12 = 0;
      cVar15 = '!';
      (*(undefined4 *)((u8 *)pipe_frame + 0x40)) = (*(undefined4 *)((u8 *)pipe_frame + 0x3C)) + 1;
      (*(dword *)((u8 *)pipe_frame + 0x44)) = 0x4300000;
      do {
        sVar1 = *(short *)(puVar14 + 0x14);
        iVar13 = (int)sVar1;
        if (0 < iVar13) {
          iVar2 = x012_unit_path_to(iVar13,dVar8,(int)a2,(int)psVar11,(*(int *)((u8 *)pipe_frame + 0x0)),
                                    (*(int *)((u8 *)pipe_frame + 0x4)));
          *(dword *)(iVar2 + 0x2c) = 0xfff80000;
          iVar2 = x012_unit_path_to(iVar13,dVar8,(int)a2,(int)psVar11,(*(int *)((u8 *)pipe_frame + 0x0)),
                                    (*(int *)((u8 *)pipe_frame + 0x4)));
          *(undefined1 *)(iVar2 + 0x61) = 0;
          dVar10 = 0x40000;
          dVar8 = 0x80000;
          x012_unit_path_to_partial
                    (iVar13,0x80000,0x40000,(int)psVar11,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
          iVar2 = x012_unit_path_to(iVar13,dVar8,dVar10,(int)psVar11,(*(int *)((u8 *)pipe_frame + 0x0)),
                                    (*(int *)((u8 *)pipe_frame + 0x4)));
          *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
          a2 = (short *)(((*(undefined4 *)((u8 *)pipe_frame + 0x3C)) * 0x20 + 0x10) * 0x10000);
          dVar8 = (*(dword *)((u8 *)pipe_frame + 0x44));
          x012_AI(iVar13,(*(dword *)((u8 *)pipe_frame + 0x44)),(int)a2,(int)psVar11,(*(int *)((u8 *)pipe_frame + 0x0)));
          iVar13 = x002_get_unit_record(iVar13);
          *(char *)(iVar13 + 0x7c) = cVar15;
          *(undefined1 *)(iVar13 + 0x7e) = (undefined1)(*(undefined4 *)((u8 *)pipe_frame + 0x3C));
          iVar13 = (int)(*(volatile s16 *)0x060666DE);
          (*(volatile s16 *)0x060666DE) = (*(volatile s16 *)0x060666DE) + 1;
          *(short *)(iVar13 * 2 + 0x60666b0) = sVar1;
          (*(int *)((u8 *)pipe_frame + 0x48)) = (*(int *)((u8 *)pipe_frame + 0x48)) + 1;
        }
        sVar1 = *(short *)(puVar14 + 0x28);
        iVar13 = (int)sVar1;
        if (0 < iVar13) {
          iVar2 = x012_unit_path_to(iVar13,dVar8,(int)a2,(int)psVar11,(*(int *)((u8 *)pipe_frame + 0x0)),
                                    (*(int *)((u8 *)pipe_frame + 0x4)));
          *(dword *)(iVar2 + 0x2c) = 0xfff80000;
          iVar2 = x012_unit_path_to(iVar13,dVar8,(int)a2,(int)psVar11,(*(int *)((u8 *)pipe_frame + 0x0)),
                                    (*(int *)((u8 *)pipe_frame + 0x4)));
          *(undefined1 *)(iVar2 + 0x61) = 0;
          dVar10 = 0x40000;
          dVar8 = 0x80000;
          x012_unit_path_to_partial
                    (iVar13,0x80000,0x40000,(int)psVar11,(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x4)));
          iVar2 = x012_unit_path_to(iVar13,dVar8,dVar10,(int)psVar11,(*(int *)((u8 *)pipe_frame + 0x0)),
                                    (*(int *)((u8 *)pipe_frame + 0x4)));
          *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
          a2 = (short *)(((*(undefined4 *)((u8 *)pipe_frame + 0x40)) * 0x20 + 0x10) * 0x10000);
          dVar8 = (*(dword *)((u8 *)pipe_frame + 0x44));
          x012_AI(iVar13,(*(dword *)((u8 *)pipe_frame + 0x44)),(int)a2,(int)psVar11,(*(int *)((u8 *)pipe_frame + 0x0)));
          iVar13 = x002_get_unit_record(iVar13);
          *(char *)(iVar13 + 0x7c) = cVar15;
          *(undefined1 *)(iVar13 + 0x7e) = (undefined1)(*(undefined4 *)((u8 *)pipe_frame + 0x40));
          iVar13 = (int)(*(volatile s16 *)0x060666DE);
          (*(volatile s16 *)0x060666DE) = (*(volatile s16 *)0x060666DE) + 1;
          *(short *)(iVar13 * 2 + 0x60666b0) = sVar1;
          (*(int *)((u8 *)pipe_frame + 0x48)) = (*(int *)((u8 *)pipe_frame + 0x48)) + 1;
        }
        cVar15 = cVar15 + '\x01';
        puVar14 = puVar14 + 2;
        iVar12 = iVar12 + 1;
        (*(dword *)((u8 *)pipe_frame + 0x44)) = (*(dword *)((u8 *)pipe_frame + 0x44)) + 0x200000;
      } while (iVar12 < 10);
      if ((*(int *)((u8 *)pipe_frame + 0x48)) != 0) {
        s1st_sound_cmd(0x274);
      }
      return;
    }
  } while( true );
}

ORIG(0x0605FBA4) void f_0605FBA4(undefined4 param_1,int param_2,int param_3,int param_4)
{
  short sVar1;
  int iVar2;
  int iVar3;
  short *psVar4;
  int a0;
  int iVar5;
  int unaff_r12;
  int in_pr;
  
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4444;
  iVar5 = 0;
  if (0 < (*(volatile s16 *)0x060666DE)) {
    do {
      a0 = (int)*(short *)(iVar5 * 2 + 0x60666b0);
      if (a0 == -1) {
        return;
      }
      iVar2 = x002_get_unit_record(a0);
      iVar3 = x012_unit_path_to(a0,param_2,param_3,param_4);
      *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) | 1;
      x012_ai_return_home_ex
                (((uint)*(byte *)(iVar2 + 0x7c) * 0x20 + 0x10) * 0x10000,-1,
                 ((uint)*(byte *)(iVar2 + 0x7e) * 0x20 + 0x10) * 0x10000,1,in_pr,unaff_r12);
      x012_occ_clear();
      psVar4 = (short *)(iVar2 + 0x82);
      sVar1 = *psVar4;
      if (sVar1 < 0xb) {
        iVar2 = 0;
        if (1 < sVar1) {
          iVar2 = (int)(short)(sVar1 + -1);
          *psVar4 = 1;
        }
      }
      else {
        iVar2 = 10;
        *psVar4 = sVar1 + -10;
      }
      x003_msg_arg_set(a0,1);
      x003_msg_arg_set((s16)(iVar2),5);
      param_3 = 0x90;
      param_2 = 0xa0;
      param_4 = 1;
      x003_msg_window(0xa81,0xa0,0x90,1);
      iVar5 = iVar5 + 1;
    } while (iVar5 < (*(volatile s16 *)0x060666DE));
  }
  return;
}

ORIG(0x0605FCBC) __attribute__((optimize("no-tree-switch-conversion", "no-jump-tables"))) void f_0605FCBC(short param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int a4;
  dword a1;
  int iVar5;
  int a1_00;
  int a2;
  int a0;
  int a0_00;
  int in_stack_ffffffd8;
  int iVar6;
  short *psStack_24;
  
  a4 = (int)param_1;
  if ((a4 - 1U & 0xffff) < 5) {
    x002_cutscene_begin();
    a1 = 0x80000;
    x012_ai_follow_order(0x100000,0x80000,param_3,param_4,a4);
    iVar6 = (*(volatile u32 *)0x0603CA80);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x7777;
    *(dword *)(iVar6 + 4) = 0xfd555556;
    x012_cost_fill(0x20,a1,param_3,param_4,a4,in_stack_ffffffd8);
    psStack_24 = (short *)0x60c8000;
    iVar6 = 0;
    do {
      a0 = (int)*psStack_24;
      if (a0 == -1) break;
      switch(a0) {
      case 0x80:
        a0_00 = 0x3e;
        iVar5 = 0x25;
        break;
      case 0x81:
        a0_00 = 0x3d;
        iVar5 = 0x24;
        break;
      case 0x82:
        a0_00 = 0x3f;
        iVar5 = 0x26;
        break;
      case 0x83:
        a0_00 = 0x40;
        iVar5 = 0x27;
        break;
      default:
        param_3 = 0x10;
        a1 = 0xe;
        s1st_debug_print(0x605fcac,0xe,0x10);
        a0_00 = -1;
        iVar5 = -1;
      }
      if (a0_00 != -1) {
        iVar1 = x002_get_unit_record(a0);
        *(undefined1 *)(iVar1 + 0x99) = 1;
        *(undefined1 *)(iVar1 + 0x98) = 2;
        iVar2 = x012_unit_path_to(a0_00,a1,param_3,param_4,a4,iVar6);
        *(undefined1 *)(iVar2 + 0x5c) = 0;
        a2 = ((short)((short)a4 * 4 + 0xd) * 0x20 + 0x10) * 0x10000;
        a1_00 = (iVar5 * 0x20 + 0x10) * 0x10000;
        iVar5 = a1_00;
        iVar2 = a2;
        x012_ai_strategy_item(a0,a1_00,a2,param_4,a4);
        iVar3 = x012_unit_path_to(a0,iVar5,iVar2,param_4,a4,iVar6);
        *(undefined1 *)(iVar3 + 0x5d) = 0;
        *(dword *)(iVar3 + 0x10) = 0xff880000;
        iVar4 = x012_unit_path_to(a0,iVar5,iVar2,param_4,a4,iVar6);
        *(byte *)(iVar4 + 0x62) = *(byte *)(iVar4 + 0x62) | 2;
        iVar5 = x012_unit_path_to(a0,iVar5,iVar2,param_4,a4,iVar6);
        iVar4 = 1;
        *(byte *)(iVar5 + 0x5c) = *(byte *)(iVar5 + 0x5c) | 0x40;
        x012_ai_return_home_ex(a1_00,-1,a2,1,a4,iVar6);
        x012_occ_clear();
        iVar5 = 1;
        x012_ai_strategy_magic(a0,1,a2,iVar4,a4,iVar6);
        x012_cost_fill(0x10,iVar5,a2,iVar4,a4,iVar6);
        s1st_sound_cmd(0x22f);
        *(dword *)(iVar3 + 0x2c) = 0xfff00000;
        *(undefined1 *)(iVar3 + 0x5d) = 3;
        x012_unit_path_to_partial(a0,0x80000,0x40000,iVar4,a4,iVar6);
        iVar2 = ((uint)*(byte *)(iVar1 + 0x7e) * 0x20 + 0x10) * 0x10000;
        iVar5 = ((uint)*(byte *)(iVar1 + 0x7c) * 0x20 + 0x10) * 0x10000;
        x012_AI(a0,iVar5,iVar2,iVar4,a4);
        x012_unit_slot_flags(a0);
        iVar5 = x012_unit_path_to(a0,iVar5,iVar2,iVar4,a4,iVar6);
        *(byte *)(iVar5 + 0x5c) = *(byte *)(iVar5 + 0x5c) & 0xbf;
        x003_msg_arg_set(a0,1);
        param_3 = 0x90;
        param_4 = 1;
        x003_msg_window(0x97c,0xa0,0x90,1);
        a1 = 0x606383c;
        x012_path_dirs(a0_00,0x606383c,param_3,param_4,a4,iVar6);
      }
      iVar6 = iVar6 + 1;
      psStack_24 = psStack_24 + 1;
    } while (iVar6 < 0x20);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605FF40) void f_0605FF40(undefined4 param_1,undefined4 param_2,int param_3,int param_4)
{
  int iVar1;
  int a1;
  int a2;
  int a3;
  int a0;
  short *psVar2;
  int iVar3;
  int unaff_r13;
  int in_pr;
  
  iVar3 = 0;
  x002_cutscene_begin();
  x012_ai_follow_order(0x100000,0x80000,param_3,param_4);
  a3 = 1;
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x1111;
  x012_ai_return_home_ex(0x4b00000,-1,0x3100000,1);
  x012_occ_clear();
  psVar2 = (short *)0x60c8000;
  do {
    a0 = (int)*psVar2;
    psVar2 = psVar2 + 1;
    if (a0 == -1) break;
    iVar1 = x002_get_unit_record(a0);
    *(undefined1 *)(iVar1 + 0x99) = 1;
    *(undefined1 *)(iVar1 + 0x98) = 2;
    a2 = ((*(byte *)(iVar1 + 0x7e) - 0xc) * 0x20 + 0x10) * 0x10000;
    a1 = ((uint)*(byte *)(iVar1 + 0x7c) * 0x20 + 0x10) * 0x10000;
    x012_ai_strategy_item(a0,a1,a2,a3);
    x012_unit_path_to(a0,a1,a2,a3);
    iVar3 = iVar3 + 1;
    s1st_sound_cmd(0x22e);
    x012_unit_path_to_partial(a0,0x80000,0x40000,a3);
    x012_AI(a0,((uint)*(byte *)(iVar1 + 0x7c) * 0x20 + 0x10) * 0x10000,
            ((uint)*(byte *)(iVar1 + 0x7e) * 0x20 + 0x10) * 0x10000,a3,in_pr);
    x012_unit_slot_flags(a0);
    x003_msg_arg_set(a0,1);
    a3 = 1;
    x003_msg_window(0x97c,0xa0,0x90,1);
  } while (iVar3 < 0x20);
  x002_cutscene_end();
  return;
}

ORIG(0x06060090) void f_06060090(void)
{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  do {
    iVar1 = (int)*(short *)(iVar2 * 2 + (*(volatile u32 *)0x0602A054) + 0x2c);
    if (iVar1 == -1) {
      return;
    }
    if ((iVar1 != 0x3c) && (iVar1 = x002_get_unit_record(iVar1), *(char *)(iVar1 + 0x98) == '\x02'))
    {
      *(undefined2 *)(iVar1 + 0x82) = 0;
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 < 100);
  return;
}

ORIG(0x060600E4) void f_060600E4(void)
{
  short sVar1;
  word *pwVar2;
  int iVar3;
  dword dVar4;
  int iVar5;
  int iVar6;
  short *psVar7;
  int in_pr;
  int in_stack_ffffffe4;
  int a4;
  
  x002_flag_set(0x2a0);
  x002_cutscene_begin();
  dVar4 = 0x4f00000;
  iVar5 = 1;
  iVar3 = -1;
  x012_ai_return_home_ex(0x4900000,-1,0x4f00000,1,in_stack_ffffffe4,in_pr);
  pwVar2 = (*(s16 *volatile *)0x0603CA80);
  iVar6 = 0x80;
  (*(s16 *volatile *)0x0603CA80)[1] = 0x71c7;
  *pwVar2 = 0xe650;
  pwVar2[8] = 0;
  pwVar2[9] = 0x20;
  *(dword *)(pwVar2 + 2) = 0xfd000000;
  x012_cost_fill(0x80,iVar3,dVar4,iVar5,in_stack_ffffffe4,in_pr);
  x012_occ_clear();
  iVar5 = 0;
  x012_occ_get(0x80000,0xff780000, 0x80, 0x0);
  *(dword *)((*(s16 *volatile *)0x0603CA80) + 2) = 0xfe000000;
  x005_camera_shake(0x10000,8);
  (*(volatile u32 *)0x06067104) = 0x9999;
  iVar3 = 0;
  psVar7 = (short *)0x60632bc;
  do {
    if ((iVar3 == 0) || (iVar3 == 5)) {
      sVar1 = *psVar7;
      dVar4 = 0x6063944;
    }
    else {
      sVar1 = *psVar7;
      dVar4 = 0x6063984;
    }
    a4 = iVar3;
    f_060611DC((int)sVar1,dVar4);
    iVar3 = a4 + 1;
    psVar7 = psVar7 + 1;
  } while (9 >= iVar3);
  x006_texanim_pause((uint)(9 < iVar3),0);
  s1st_sound_cmd(0x27e);
  dVar4 = 0x60638e4;
  FUN_06070414((*(volatile u32 *)0x06067100), 0x60638e4);
  x012_cost_fill(0xa0,dVar4,iVar6,iVar5,a4,in_pr);
  (*(volatile u32 *)0x06023AF4) = 0x40;
  iVar6 = -0x40;
  x012_unit_clear_status(0xff, -0x40, -0x40);
  s1st_fade_wait();
  s1st_sound_cmd(0);
  s1st_sound_cmd(0xfb);
  iVar3 = 0;
  x005_camera_shake(0,0);
  x012_cost_fill(0x20,iVar3,iVar6,iVar5,a4,in_pr);
  (*(volatile u32 *)0x06023AF4) = 1;
  iVar3 = 1;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),1);
  s1st_fade_wait();
  x002_flag_set(0x113);
  x002_flag_set(0x10f);
  f_06060090();
  x012_cost_fill(0x5a,iVar3,iVar6,iVar5,a4,in_pr);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  (*(volatile u32 *)0x06023AF4) = 0x1e;
  x002_cutscene_end();
  return;
}

ORIG(0x06061B10) undefined4 f_06061B10(short param_1)
{
  int iVar1;
  
  iVar1 = (int)param_1;
  if (iVar1 < 0x84) {
    if (iVar1 < 0x80) {
      return 0;
    }
    if (*(byte *)((*(volatile u32 *)0x0602A054) + 0x11f) < 0xf) {
      if (*(byte *)((*(volatile u32 *)0x0602A054) + 0x11f) == 0) {
        return 0;
      }
      iVar1 = x002_get_unit_record(iVar1);
      if (*(short *)(iVar1 + 0x82) < 1) {
        return 1;
      }
    }
  }
  return 0;
}

ORIG(0x06061B64) undefined4 f_06061B64(short param_1,short param_2,short param_3)
{
  undefined4 uVar1;
  short sVar2;
  
  if (param_1 < (short)0x84) {
    uVar1 = 1;
    if (((short)0x7f < param_1) && (uVar1 = 1, *(char *)((*(volatile u32 *)0x0602A054) + 0x11f) != '\0')) {
      sVar2 = f_06061FAC(0,(s16)((int)param_2),(int)param_3);
      uVar1 = 1;
      if (sVar2 == 0) {
        uVar1 = 0;
      }
    }
  }
  else {
    uVar1 = 1;
  }
  return uVar1;
}

ORIG(0x06061CD0) undefined4 f_06061CD0(void)
{
  int iVar1;
  int a0;
  
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x02') {
    a0 = 0x80;
    do {
      iVar1 = x002_get_unit_record(a0);
      if ((*(char *)(iVar1 + 6) == -1) && (*(short *)(iVar1 + 0x82) < 1)) {
        *(char *)(iVar1 + 6) = *(char *)((*(volatile u32 *)0x0602A054) + 0x11f);
      }
      a0 = (int)(short)((short)a0 + 1);
    } while (a0 < 0x84);
  }
  return 0;
}

ORIG(0x06061E48) uint f_06061E48(short param_1,short param_2)
{
  int iVar1;
  uint uVar2;
  
  iVar1 = x002_get_unit_record((s16)((int)param_2));
  if (((*(char *)(iVar1 + 0x97) == '\0') || (uVar2 = 0, *(char *)(iVar1 + 0x78) != 'Y')) &&
     (uVar2 = 0, *(char *)(iVar1 + 0x97) == '\0')) {
    iVar1 = x002_get_unit_record((s16)((int)param_1));
    uVar2 = 0;
    do {
      if ((uint)*(byte *)(*(int *)((uint)*(byte *)(iVar1 + 0x51) * 4 + 0x6066348) + uVar2) ==
          ((int)param_2 & 0xffU)) {
        return uVar2;
      }
      uVar2 = uVar2 + 1 & 0xff;
    } while (uVar2 < 0x28);
    uVar2 = 0x1c;
  }
  return uVar2;
}

ORIG(0x06061EC4) undefined1 f_06061EC4(short param_1,short param_2)
{
  int iVar1;
  undefined1 uVar2;
  int a0;
  
  a0 = (int)param_2;
  iVar1 = x002_get_unit_record((s16)(a0));
  if ((*(char *)(iVar1 + 0x97) == '\0') || (*(char *)(iVar1 + 0x78) != 'Y')) {
    uVar2 = 3;
    if (a0 < 0x80) {
      if (*(char *)(iVar1 + 0x97) == '\0') {
        iVar1 = x002_get_unit_record((s16)((int)param_1));
        uVar2 = *(undefined1 *)(a0 + *(int *)((uint)*(byte *)(iVar1 + 0x51) * 4 + 0x6066488));
      }
      else {
        uVar2 = 0;
      }
    }
  }
  else {
    uVar2 = 7;
  }
  return uVar2;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_cos ((s32 (*)())0x060057E0)
#define f_0605F2EC ((s32 (*)())0x0605F2EC)
undefined4 f_0605E684(void);
void f_0605EA30(int param_1);
undefined4 f_06061BE8(void);

ORIG(0x0605E684) undefined4 f_0605E684(void)
{
  short sVar1;
  byte bVar2;
  int iVar3;
  short *psVar4;
  int iVar5;
  int iVar6;

  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x02') {
    bVar2 = *(byte *)((*(volatile u32 *)0x0602A054) + 0x11f);
    iVar6 = (int)(short)(bVar2 - 9);
    iVar3 = x002_flag_test(0x290);
    if (iVar3 != 0) {
      s1st_sound_cmd(0x22);
    }
    iVar3 = iVar6;
    if (x002_flag_test(0x114) == 1 && x002_flag_test(0x2a0) == 0) {
      iVar3 = (int)(short)(bVar2 - 10);
    }
    f_0605F230(iVar3);
    iVar5 = 0;
    f_0605F2EC(iVar3);
    psVar4 = (short *)0x60632bc;
    do {
      sVar1 = *psVar4;
      psVar4 = psVar4 + 1;
      f_060611DC((int)sVar1,0x60664c8);
      iVar5 = iVar5 + 1;
    } while (9 >= iVar5);
    x006_texanim_pause(1,1);
    iVar3 = 0;
    x002_flag_set(0x13c);
    do {
      iVar5 = x007_unit_obj(iVar3 + 0x3d);
      if (iVar5 != 0) {
        *(undefined1 *)(iVar5 + 0x5d) = 0;
        *(dword *)(iVar5 + 0x10) = 0xff880000;
        *(dword *)(iVar5 + 0x54) = 0x60670a0;
        if (iVar6 < 1) {
          *(undefined1 *)(iVar5 + 0x5c) = 0;
        }
      }
      iVar3 = iVar3 + 1;
    } while (iVar3 < 4);
  }
  else if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) == '\x04') {
    iVar3 = x002_flag_test(0x290);
    if (iVar3 != 0) {
      s1st_sound_cmd(9);
    }
    x002_flag_clear(0x2a0);
  }
  return 0;
}

ORIG(0x0605EA30) void f_0605EA30(int param_1)
{
  int iVar1;

  iVar1 = s1st_cos((int)(*(s16 *)0x06063568)) + 0x10000;
  *(dword *)(param_1 + 0x1c) = iVar1 / 8 + 0x10000;
  *(ushort *)(param_1 + 6) = ((iVar1 / 0x2000 + 10) & 0x1f) | 0x7200;
  (*(volatile s16 *)0x06063568) = (*(volatile s16 *)0x06063568) + 0x800;
  return;
}

ORIG(0x06061BE8) undefined4 f_06061BE8(void)
{
  s16 list[74];   /* frame 0x94 */
  int iVar1;
  short sVar3;
  int iVar2;
  int iVar4;

  iVar4 = 0x80;
  do {
    iVar1 = x002_get_unit_record(iVar4);
    *(undefined1 *)(iVar1 + 6) = 0xff;
    iVar1 = x002_get_unit_record(iVar4);
    *(undefined1 *)(iVar1 + 0x98) = 2;
    iVar1 = x002_get_unit_record(iVar4);
    *(undefined1 *)(iVar1 + 0x99) = 1;
    iVar4 = (int)(short)((short)iVar4 + 1);
  } while (iVar4 < 0x84);
  sVar3 = (*(code *)0x2431230)(2,list);
  iVar4 = 0;
  iVar1 = 1;
  if (0 < sVar3) {
    do {
      iVar2 = x002_get_unit_record((int)list[iVar4]);
      *(undefined1 *)(iVar2 + 0x98) = 4;
      if (list[iVar4] == 0x1d) {
        *(char *)(iVar2 + 0x7c) = (char)(*(volatile s16 *)0x06066148);
        *(char *)(iVar2 + 0x7e) = (char)(*(volatile s16 *)0x0606614A);
      }
      else {
        *(char *)(iVar2 + 0x7c) = (char)*(undefined2 *)(iVar1 * 4 + 0x6066148);
        *(char *)(iVar2 + 0x7e) = (char)(&(*(volatile s16 *)0x0606614A))[iVar1 * 2];
        iVar1 = (int)(short)((short)iVar1 + 1);
      }
      iVar4 = (int)(short)((short)iVar4 + 1);
    } while (iVar4 < sVar3);
  }
  return 1;
}

