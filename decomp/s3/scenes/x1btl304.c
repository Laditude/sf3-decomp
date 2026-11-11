/* X1BTL304.BIN: the scene's own code (draft from Ghidra by tools/decomp/ghidra2c.py; to be named and read) */
#include "scene.h"
#include "ghidra.h"

#define s1st_cos ((s32 (*)())FN1ST(0x060057E0))
#define x007_unit_obj ((s32 (*)())0x0605450C)
#define x022_unit_sync_grid ((s32 (*)())0x06070480)   /* X022 export 96 (its code 0x06071A10): the original
                                                       * calls the slot */
#define FUN_060631f4 ((s32 (*)())FN(0x060631F4))
#define f_0605EEA4 ((s32 (*)())FN(0x0605EEA4))
#define f_0605F150 ((s32 (*)())FN(0x0605F150))
#define f_06060254 ((s32 (*)())FN(0x06060254))
#define f_060603F0 ((s32 (*)())FN(0x060603F0))
#define f_06060488 ((s32 (*)())FN(0x06060488))
#define f_06061CBC ((s32 (*)())FN(0x06061CBC))
#define f_06061DA4 ((s32 (*)())FN(0x06061DA4))
#define f_06062848 ((s32 (*)())FN(0x06062848))
#define f_06062974 ((s32 (*)())FN(0x06062974))
#define f_06062ABC ((s32 (*)())FN(0x06062ABC))
#define f_06062B34 ((s32 (*)())FN(0x06062B34))
#define f_06062EB4 ((s32 (*)())FN(0x06062EB4))
#define f_06063558 ((s32 (*)())FN(0x06063558))
#define B4_RECTS 0x06064EF4      /* five records of four s16 that f_06062974 is called with: data, which the
                                   function finder took for a function until 10 Nov 2026 (its C, an empty
                                   function, wrote `rts; nop` over the first record) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 f_0605E24C(void);
undefined4 f_0605E754(int param_1);
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool f_0605E774(undefined4 param_1);
undefined4 f_0605E8F0(void);
undefined4 f_0605E93C(void);
undefined4 f_0605E970(void);
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 f_0605E9AC(void);
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 f_0605EA24(void);
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool f_0605ED64(int param_1);
void f_0605EDDC(void);
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void f_0605F018(ushort param_1,short param_2,short param_3,ushort param_4);
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void f_0605F28C(char param_1);
undefined1
f_06062158(short param_1,undefined4 param_2,undefined4 param_3,undefined2 *param_4,
          undefined2 *param_5);
undefined4 f_060622F8(short param_1);
undefined4 f_06062344(short param_1,short param_2,short param_3);
undefined4 f_060623AC(void);
int f_060623DC(short param_1,int param_2,int param_3,int param_4,short param_5,int param_6,word *param_7,int param_8);
int f_060624C8(undefined4 param_1,short param_2,int param_3);
void f_06062590(word param_1,undefined4 param_2,short param_3);

ORIG(0x0605E24C) /* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 f_0605E24C(void)

{
  int iVar1;
  undefined4 uVar2;
  int a0;
  
  iVar1 = x002_flag_test(0x301);
  if ((iVar1 != 0) && (iVar1 = x002_flag_test(0x114), iVar1 != 0)) {
    a0 = 0x311;
    iVar1 = x002_flag_test(0x311);
    if (iVar1 == 0) {
      s1st_debug_print(0x605e224,0xc,10);
    }
    else {
      a0 = 0x312;
      iVar1 = x002_flag_test(0x312);
      if (iVar1 == 0) {
        s1st_debug_print(0x605e22c,0xc,0xb);
      }
      else {
        a0 = 0x313;
        iVar1 = x002_flag_test(0x313);
        if (iVar1 == 0) {
          s1st_debug_print(0x605e234,0xc,0xc);
        }
        else {
          a0 = 0x314;
          iVar1 = x002_flag_test(0x314);
          if (iVar1 == 0) {
            s1st_debug_print(0x605e23c,0xc,0xd);
          }
          else {
            s1st_debug_print(0x605e244,0xc,0xe);
            a0 = 0x315;
          }
        }
      }
    }
    x002_flag_set(a0);
  }
  iVar1 = x002_flag_test(0xc07);
  if ((iVar1 == 0) && (iVar1 = x002_flag_test(0x300), iVar1 != 0)) {
    x002_cutscene_begin();
    x002_flag_set(0xc07);
    x002_flag_set(0x11a);
    x002_flag_set(0x10b);
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 999;
    iVar1 = (*(volatile u32 *)0x0602A054);
    *(undefined2 *)((*(volatile u32 *)0x0602A054) + 0x10) = 0x7f;
    *(undefined2 *)(iVar1 + 0x12) = 1;
    x002_cutscene_end();
    uVar2 = 0x3d;
  }
  else {
    iVar1 = x002_flag_test(0xc07);
    if ((iVar1 != 0) && (iVar1 = x002_flag_test(0xc08), iVar1 == 0)) {
      x002_cutscene_begin();
      *(word *)((*(volatile u32 *)0x0603CA80) + 0x14) = 0x4000;
      x022_camera_set_speed(0x200000,0x100000);
      *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x7000;
      x022_camera_move(0x1900000,-1,0x1300000,1);
      x022_camera_wait();
      x022_wait(0x1e);
      x022_actor_set_pos(0x80,0x1900000,0x1100000);
      x022_unit_sync_grid(0x80);
      iVar1 = x022_actor_get(0x80);
      *(undefined1 *)(iVar1 + 0x5c) = 0;
      s1st_sound_cmd(0x22f);
      x022_wait(0x1e);
      iVar1 = x022_actor_get(0x80);
      *(dword *)(iVar1 + 0x10) = *(int *)(iVar1 + 0x10) - 0xa00000;
      iVar1 = x022_actor_get(0x80);
      *(dword *)(iVar1 + 0x40) = 0x80000000;
      iVar1 = x022_actor_get(0x80);
      *(undefined1 *)(iVar1 + 0x5d) = 3;
      iVar1 = x022_actor_get(0x80);
      *(undefined1 *)(iVar1 + 0x5c) = 1;
      x022_wait(0x1e);
      x022_actor_set_anim(0x80,3);
      x022_wait(5);
      (*(volatile u32 *)0x06023B04) = 0x9a8;
      x022_say(0x80,0x80);
      x022_actor_set_anim(0x80,4);
      x022_say(0x80,0x80);
      x002_cutscene_end();
      x002_flag_set(0xc08);
      x002_flag_set(0x316);
    }
    iVar1 = x002_flag_test(0x301);
    if (((iVar1 != 0) && (iVar1 = x002_flag_test(0x114), iVar1 != 0)) &&
       (iVar1 = x002_flag_test(0x302), iVar1 == 0)) {
      x002_cutscene_begin();
      *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x6d7c;
      x022_camera_move(0x1a70000,-1,0x1300000,1);
      x022_camera_wait();
      x022_wait(0x1e);
      x022_actor_boing(0x80,1);
      x022_actor_wait_script(0x80);
      x022_actor_turn_to(0x80,0);
      (*(volatile u32 *)0x06023B04) = 0x9ab;
      x022_say(0x80,0x80);
      x022_wait(0x14);
      f_0605F28C(0);
      x022_actor_boing(0x80,1);
      x022_actor_wait_script(0x80);
      x022_actor_set_anim(0x80,4);
      x022_actor_wait_anim(0x80);
      x022_say(0x80,0x80);
      x002_flag_set(0x302);
      x002_cutscene_end();
    }
    iVar1 = x002_flag_test(0x315);
    uVar2 = 0;
    if (iVar1 != 0) {
      x002_cutscene_begin();
      *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x6d7c;
      x022_camera_move(0x1a70000,-1,0x1300000,1);
      x022_camera_wait();
      x022_wait(0x1e);
      (*(volatile u32 *)0x06023B04) = 0x9ad;
      s1st_sound_cmd(0x211);
      f_06061DA4(0x1900000,0xffe00000,0x1b00000,0x180000);
      (*(volatile u8 *)0x06066A3C) = 1;
      x022_wait(0x78);
      x022_actor_boing(0x80,2);
      x022_actor_wait_script(0x80);
      x022_actor_turn_to(0x80,0);
      x022_say(0x80,0x80);
      x022_wait(0x14);
      f_0605F28C(1);
      x022_wait(0x14);
      (*(volatile u8 *)0x06065FA4) = 0xfe;
      f_0605F150(1);
      s1st_sound_cmd(0x284);
      (*(volatile u8 *)0x06065FA4) = 1;
      s1st_task_add(FN(0x0605EE40),0x100);
      x022_wait(0x3c);
      x022_actor_set_anim(0x80,3);
      x022_actor_wait_anim(0x80);
      x022_say(0x80,0x80);
      x002_flag_clear(0x301);
      x002_flag_clear(0x302);
      x002_flag_clear(0x311);
      x002_flag_clear(0x312);
      x002_flag_clear(0x313);
      x002_flag_clear(0x314);
      x002_flag_clear(0x315);
      x002_flag_set(0x316);
      x002_cutscene_end();
      uVar2 = 0;
    }
  }
  return uVar2;
}

ORIG(0x0605E754) undefined4 f_0605E754(int param_1)

{
  if (param_1 == 0x8e) {
    x002_flag_set(0xc0f);
  }
  return 0;
}

ORIG(0x0605E774) /* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool f_0605E774(undefined4 param_1)

{
  int iVar1;
  
  iVar1 = x002_flag_test(0x301);
  if ((iVar1 == 0) && (iVar1 = f_06061CBC(param_1,0xffffffff,1,9,0xffffffff,0x8d), iVar1 != 0)) {
    x002_cutscene_begin();
    x022_camera_follow(0x3d,1);
    x022_camera_yaw_to(0x9a0000,0x78);
    x022_wait(0x78);
    (*(volatile u8 *)0x06066A3C) = 0;
    s1st_sound_cmd(0x212);
    x022_wait(0x3c);
    (*(volatile u32 *)0x06023B04) = 0x9aa;
    x022_camera_set_speed(0x30000,0x18000);
    x022_camera_move(0x1a70000,-1,0x1300000,1);
    x022_camera_wait();
    x022_wait(0x1e);
    s1st_sound_cmd(0xfb);
    s1st_task_remove(FN(0x0605EE40));
    f_06060488(0x4000,0x6065284);
    (*(volatile u8 *)0x06065FA4) = 0xfe;
    f_0605F150(0);
    (*(volatile u8 *)0x06065FA4) = 0xff;
    x022_wait(0x3c);
    x022_say_face(-1,0x80,0xd9);
    x002_flag_set(0x301);
    x002_flag_set(0xc09);
    x002_cutscene_end();
    x002_flag_clear(0x316);
  }
  iVar1 = x002_get_unit_record(0x80);
  return *(short *)(iVar1 + 0x82) < 1;
}

ORIG(0x0605E8F0) undefined4 f_0605E8F0(void)

{
  x002_cutscene_begin();
  s1st_sound_cmd(0xf0);
  x022_wait(0x1e);
  s1st_sound_cmd(0);
  x002_flag_set(0x11a);
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E93C) undefined4 f_0605E93C(void)

{
  x002_flag_clear(0xc09);
  x002_flag_clear(0xc0f);
  x002_flag_clear(0xc07);
  x002_flag_clear(0xc08);
  return 0;
}

ORIG(0x0605E970) undefined4 f_0605E970(void)

{
  x002_flag_clear(0xc09);
  x002_flag_clear(0xc0f);
  x002_flag_clear(0xc07);
  x002_flag_clear(0xc08);
  return 0;
}

ORIG(0x0605E9AC) /* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 f_0605E9AC(void)

{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0xc09);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9fd;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9fe;
    iVar1 = x002_flag_test(0x302);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x9ff;
    }
  }
  x022_say(0x3c,0x80);
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605EA24) /* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 f_0605EA24(void)

{
  int iVar1;
  
  iVar1 = x002_flag_test(0xc0f);
  if (iVar1 != 0) {
    f_06062EB4(0x32,0x16,0xb,0x16,3,3);
    f_06062EB4(0x31,0x19,10,0x19,5,0x16);
    f_06062EB4(0x30,0x2f,9,0x2f,7,7);
    f_06062EB4(0x2f,0x31,8,0x31,1,3);
    f_06062EB4(0x32,0x36,0xb,0x36,3,1);
    f_06062EB4(0x37,0x31,0x10,0x31,1,3);
    f_06063558(0x32,0x16,0xb,0x16,3,3);
    f_06063558(0x31,0x19,10,0x19,5,0x16);
    f_06063558(0x30,0x2f,9,0x2f,7,7);
    f_06063558(0x2f,0x31,8,0x31,1,3);
    f_06063558(0x32,0x36,0xb,0x36,3,1);
    f_06063558(0x37,0x31,0x10,0x31,1,3);
    FUN_060631f4(0x32,0x16,0xb,0x16,3,3);
    FUN_060631f4(0x31,0x19,10,0x19,5,0x16);
    FUN_060631f4(0x30,0x2f,9,0x2f,7,7);
    FUN_060631f4(0x2f,0x31,8,0x31,1,3);
    FUN_060631f4(0x32,0x36,0xb,0x36,3,1);
    FUN_060631f4(0x37,0x31,0x10,0x31,1,3);
  }
  iVar1 = x007_unit_obj(0x3d);
  if (iVar1 != 0) {
    *(int *)(iVar1 + 0x18) =
         (int)(*(uint *)(iVar1 + 0x18) + (uint)((*(uint *)(iVar1 + 0x18) & 0x80000000) != 0)) >> 1;
    *(undefined1 *)(iVar1 + 0x5d) = 0;
    s1st_task_add(FN(0x0605EDDC),0x100);
  }
  iVar1 = x002_flag_test(0x301);
  if (iVar1 == 0) {
    s1st_sound_cmd(0x284);
    f_06061DA4(0x1900000,0xffe00000,0x1b00000,0x180000);
    (*(volatile u8 *)0x06066A3C) = 1;
  }
  iVar1 = f_060603F0(0x4000);
  *(dword *)(iVar1 + 0x14) = 0x1b00000;
  iVar1 = f_060603F0(0x4000);
  *(dword *)(iVar1 + 0x44) = 0x80000000;
  iVar1 = x002_flag_test(0x301);
  if (iVar1 == 0) {
    s1st_task_add(FN(0x0605EE40),0x100);
  }
  iVar1 = x007_unit_obj(0x8d);
  if (iVar1 != 0) {
    *(undefined1 *)(iVar1 + 0x5c) = 0;
  }
  f_0605EEA4();
  f_06060254(1,0x19a,2,8);
  f_0605F018(0,0x19a,2,8);
  f_0605F018(1,0x19a,4,4);
  iVar1 = (*(volatile u32 *)0x06065FA0);
  if ((*(volatile s32 *)0x06065FA0) < 0) {
    iVar1 = (*(volatile u32 *)0x06065FA0) + 7;
  }
  f_0605F018(1,0x19a,6,iVar1 >> 3 & 0xffff);
  iVar1 = x002_flag_test(0x301);
  if (iVar1 == 0) {
    (*(volatile u8 *)0x06065FA4) = 1;
  }
  else {
    (*(volatile u8 *)0x06065FA4) = 0xff;
    f_06060488(0x4000,0x6065284);
  }
  s1st_task_add(FN(0x0605EEFC),0x100);
  s1st_task_add(FN(0x0605EFE8),0);
  (*(volatile u32 *)0x06065FB0) = x007_unit_obj(0x3e);
  (*(volatile u32 *)0x06065FB4) = x007_unit_obj(0x3f);
  (*(volatile u32 *)0x06065FB8) = x007_unit_obj(0x40);
  (*(volatile u32 *)0x06065FBC) = x007_unit_obj(0x41);
  *(undefined4 *)((*(volatile u32 *)0x06065FB0) + 0x1c) = 0;
  *(undefined4 *)((*(volatile u32 *)0x06065FB0) + 0x20) = 0;
  *(undefined4 *)((*(volatile u32 *)0x06065FB0) + 0x24) = 0;
  *(undefined1 *)((*(volatile u32 *)0x06065FB0) + 0x5c) = 0;
  *(undefined4 *)((*(volatile u32 *)0x06065FB4) + 0x1c) = 0;
  *(undefined4 *)((*(volatile u32 *)0x06065FB4) + 0x20) = 0;
  *(undefined4 *)((*(volatile u32 *)0x06065FB4) + 0x24) = 0;
  *(undefined1 *)((*(volatile u32 *)0x06065FB4) + 0x5c) = 0;
  *(undefined4 *)((*(volatile u32 *)0x06065FB8) + 0x1c) = 0;
  *(undefined4 *)((*(volatile u32 *)0x06065FB8) + 0x20) = 0;
  *(undefined4 *)((*(volatile u32 *)0x06065FB8) + 0x24) = 0;
  *(undefined1 *)((*(volatile u32 *)0x06065FB8) + 0x5c) = 0;
  *(undefined4 *)((*(volatile u32 *)0x06065FBC) + 0x1c) = 0;
  *(undefined4 *)((*(volatile u32 *)0x06065FBC) + 0x20) = 0;
  *(undefined4 *)((*(volatile u32 *)0x06065FBC) + 0x24) = 0;
  *(undefined1 *)((*(volatile u32 *)0x06065FBC) + 0x5c) = 0;
  return 0;
}

ORIG(0x0605ED64) /* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool f_0605ED64(int param_1)

{
  if (param_1 == 1) {
    x002_cutscene_begin();
    x022_actor_set_pos(0x80,0,0);
    x022_unit_sync_grid(0x80);
    (*(volatile u32 *)0x06023B04) = 0x9a1;
    x022_say_face(-1,0x80,0xd2);
    x002_flag_set(0x300);
    x002_cutscene_end();
  }
  return param_1 == 1;
}

ORIG(0x0605EDDC) void f_0605EDDC(void)

{
  int iVar1;
  int iVar2;
  
  iVar1 = x007_unit_obj(0x3d);
  if (iVar1 != 0) {
    iVar2 = s1st_cos((int)(*(volatile u16 *)0x060639B8));
    iVar2 = s1st_slMulFX(iVar2,0xfff80000);
    *(dword *)(iVar1 + 0x10) = iVar2 - 0x300000;
    *(dword *)(iVar1 + 0x40) = 0x80000000;
  }
  (*(volatile u16 *)0x060639B8) = (*(volatile u16 *)0x060639B8) + 0x222;
  return;
}

ORIG(0x0605F018) void f_0605F018(ushort param_1,short param_2,short param_3,ushort param_4)

{
  ushort uVar1;
  ushort uVar2;
  ushort *puVar3;
  byte *pbVar4;
  ushort *puVar5;
  ushort *puVar6;
  byte *pbVar7;
  int iVar8;
  ushort *puVar9;
  ushort *puVar10;
  int iVar11;
  int local_24;
  uint *puStack_20;
  
  uVar1 = ~param_4;
  param_1 = param_1 & 0x7fff;
  if (param_2 <= (s16)(*(volatile u16 *)0x06066020)) {
    local_24 = 0;
    puStack_20 = (uint *)((*(volatile u32 *)0x06066024) + param_2 * 0x3c);
    do {
      iVar8 = 0;
      iVar11 = (int)(short)*(undefined4 *)((*puStack_20 & 0x7fffffff) + 0xc);
      pbVar4 = *(byte **)((*puStack_20 & 0x7fffffff) + 0x10);
      if (0 < iVar11) {
        puVar3 = (ushort *)(pbVar4 + 10);
        puVar10 = (ushort *)(pbVar4 + 8);
        puVar9 = (ushort *)(pbVar4 + 6);
        puVar6 = (ushort *)(pbVar4 + 4);
        puVar5 = (ushort *)(pbVar4 + 2);
        pbVar7 = pbVar4 + 1;
        do {
          if (*puVar5 == 0x54) {
            if (param_3 == 1) {
              if (param_1 == 0) {
                *pbVar4 = *pbVar4 & (byte)uVar1;
              }
              else {
                *pbVar4 = *pbVar4 | (byte)param_4;
              }
            }
            else if (param_3 == 2) {
              if (param_1 == 0) {
                *pbVar7 = *pbVar7 & (byte)uVar1;
              }
              else {
                *pbVar7 = *pbVar7 | (byte)param_4;
              }
            }
            else if (param_3 == 3) {
              if (param_1 == 0) {
                *puVar5 = param_4 + 0x54;
              }
              else {
                *puVar5 = param_4;
              }
            }
            else if (param_3 == 4) {
              if (param_1 == 0) {
                *puVar6 = *puVar6 & uVar1;
              }
              else {
                *puVar6 = *puVar6 | param_4;
              }
            }
            else if (param_3 == 5) {
              *puVar9 = param_4;
            }
            else if (param_3 == 6) {
              *puVar10 = param_4;
            }
            else if (param_3 == 7) {
              if (param_1 == 0) {
                uVar2 = *puVar3 & uVar1;
              }
              else {
                uVar2 = *puVar3 | param_4;
              }
              *puVar3 = uVar2;
            }
          }
          iVar8 = iVar8 + 1;
          puVar3 = puVar3 + 6;
          puVar10 = puVar10 + 6;
          puVar9 = puVar9 + 6;
          puVar6 = puVar6 + 6;
          puVar5 = puVar5 + 6;
          pbVar7 = pbVar7 + 0xc;
          pbVar4 = pbVar4 + 0xc;
        } while (iVar8 < iVar11);
      }
      puStack_20 = puStack_20 + 1;
      local_24 = local_24 + 1;
    } while (local_24 < 8);
  }
  return;
}

ORIG(0x0605F28C) /* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void f_0605F28C(char param_1)

{
  int iVar1;
  
  x022_actor_sprite_mode(0x80,1);
  x022_actor_set_anim(0x80,5);
  x022_actor_wait_anim(0x80);
  x022_wait(0x14);
  (*(volatile u32 *)0x06023AF4) = 0x80;
  x022_fade_color(-0x10,-0x30,-0x10);
  x022_actor_set_speed(0x3e,0x60000,0x30000);
  *(undefined1 *)((*(volatile u32 *)0x06065FB0) + 0x5d) = 0;
  iVar1 = x022_actor_get(0x80);
  *(undefined4 *)((*(volatile u32 *)0x06065FB0) + 0xc) = *(undefined4 *)(iVar1 + 0xc);
  iVar1 = x022_actor_get(0x80);
  *(dword *)((*(volatile u32 *)0x06065FB0) + 0x10) = *(int *)(iVar1 + 0x10) - 0x3c0000;
  iVar1 = x022_actor_get(0x80);
  *(undefined4 *)((*(volatile u32 *)0x06065FB0) + 0x14) = *(undefined4 *)(iVar1 + 0x14);
  *(dword *)((*(volatile u32 *)0x06065FB0) + 0x3c) = 0x80000000;
  *(dword *)((*(volatile u32 *)0x06065FB0) + 0x40) = 0x80000000;
  *(dword *)((*(volatile u32 *)0x06065FB0) + 0x44) = 0x80000000;
  iVar1 = 0;
  *(undefined1 *)((*(volatile u32 *)0x06065FB0) + 0x5c) = 0x41;
  *(byte *)((*(volatile u32 *)0x06065FB0) + 0x62) = *(byte *)((*(volatile u32 *)0x06065FB0) + 0x62) | 2;
  s1st_wait_frames(1);
  s1st_sound_cmd(0x25c);
  x022_actor_run_script(0x3e,0x60639c0);
  x022_actor_wait_script(0x3e);
  x022_wait(0x28);
  x022_actor_set_anim(0x80,7);
  x022_actor_wait_anim(0x80);
  x022_actor_sprite_mode(0x80,0);
  x022_actor_run_script(0x3e,0x60639fc);
  x022_actor_wait_script(0x3e);
  if (param_1 == '\0') {
    x022_actor_set_speed(0x3e,0x180000,0x180000);
    *(dword *)((*(volatile u32 *)0x06065FB0) + 0x1c) = 0x8000;
    *(dword *)((*(volatile u32 *)0x06065FB0) + 0x20) = 0x8000;
    *(dword *)((*(volatile u32 *)0x06065FB0) + 0x24) = 0x8000;
    x022_actor_set_speed(0x3f,0x180000,0x180000);
    *(undefined1 *)((*(volatile u32 *)0x06065FB4) + 0x5d) = 0;
    *(undefined4 *)((*(volatile u32 *)0x06065FB4) + 0xc) = *(undefined4 *)((*(volatile u32 *)0x06065FB0) + 0xc);
    *(undefined4 *)((*(volatile u32 *)0x06065FB4) + 0x10) = *(undefined4 *)((*(volatile u32 *)0x06065FB0) + 0x10);
    *(undefined4 *)((*(volatile u32 *)0x06065FB4) + 0x14) = *(undefined4 *)((*(volatile u32 *)0x06065FB0) + 0x14);
    *(dword *)((*(volatile u32 *)0x06065FB4) + 0x3c) = 0x80000000;
    *(dword *)((*(volatile u32 *)0x06065FB4) + 0x40) = 0x80000000;
    *(dword *)((*(volatile u32 *)0x06065FB4) + 0x44) = 0x80000000;
    *(undefined4 *)((*(volatile u32 *)0x06065FB4) + 0x28) = 0;
    *(undefined4 *)((*(volatile u32 *)0x06065FB4) + 0x2c) = 0;
    *(undefined4 *)((*(volatile u32 *)0x06065FB4) + 0x30) = 0;
    *(dword *)((*(volatile u32 *)0x06065FB4) + 0x1c) = 0x8000;
    *(dword *)((*(volatile u32 *)0x06065FB4) + 0x20) = 0x8000;
    *(dword *)((*(volatile u32 *)0x06065FB4) + 0x24) = 0x8000;
    *(undefined1 *)((*(volatile u32 *)0x06065FB4) + 0x5c) = 0x41;
    *(byte *)((*(volatile u32 *)0x06065FB4) + 0x62) = *(byte *)((*(volatile u32 *)0x06065FB4) + 0x62) | 2;
    x022_actor_set_speed(0x40,0x180000,0x180000);
    *(undefined1 *)((*(volatile u32 *)0x06065FB8) + 0x5d) = 0;
    *(undefined4 *)((*(volatile u32 *)0x06065FB8) + 0xc) = *(undefined4 *)((*(volatile u32 *)0x06065FB0) + 0xc);
    *(undefined4 *)((*(volatile u32 *)0x06065FB8) + 0x10) = *(undefined4 *)((*(volatile u32 *)0x06065FB0) + 0x10);
    *(undefined4 *)((*(volatile u32 *)0x06065FB8) + 0x14) = *(undefined4 *)((*(volatile u32 *)0x06065FB0) + 0x14);
    *(dword *)((*(volatile u32 *)0x06065FB8) + 0x3c) = 0x80000000;
    *(dword *)((*(volatile u32 *)0x06065FB8) + 0x40) = 0x80000000;
    *(dword *)((*(volatile u32 *)0x06065FB8) + 0x44) = 0x80000000;
    *(undefined4 *)((*(volatile u32 *)0x06065FB8) + 0x28) = 0;
    *(undefined4 *)((*(volatile u32 *)0x06065FB8) + 0x2c) = 0;
    *(undefined4 *)((*(volatile u32 *)0x06065FB8) + 0x30) = 0;
    *(dword *)((*(volatile u32 *)0x06065FB8) + 0x1c) = 0x8000;
    *(dword *)((*(volatile u32 *)0x06065FB8) + 0x20) = 0x8000;
    *(dword *)((*(volatile u32 *)0x06065FB8) + 0x24) = 0x8000;
    *(undefined1 *)((*(volatile u32 *)0x06065FB8) + 0x5c) = 0x41;
    *(byte *)((*(volatile u32 *)0x06065FB8) + 0x62) = *(byte *)((*(volatile u32 *)0x06065FB8) + 0x62) | 2;
    x022_actor_set_speed(0x41,0x180000,0x180000);
    *(undefined1 *)((*(volatile u32 *)0x06065FBC) + 0x5d) = 0;
    *(undefined4 *)((*(volatile u32 *)0x06065FBC) + 0xc) = *(undefined4 *)((*(volatile u32 *)0x06065FB0) + 0xc);
    *(undefined4 *)((*(volatile u32 *)0x06065FBC) + 0x10) = *(undefined4 *)((*(volatile u32 *)0x06065FB0) + 0x10);
    *(undefined4 *)((*(volatile u32 *)0x06065FBC) + 0x14) = *(undefined4 *)((*(volatile u32 *)0x06065FB0) + 0x14);
    *(dword *)((*(volatile u32 *)0x06065FBC) + 0x3c) = 0x80000000;
    *(dword *)((*(volatile u32 *)0x06065FBC) + 0x40) = 0x80000000;
    *(dword *)((*(volatile u32 *)0x06065FBC) + 0x44) = 0x80000000;
    *(undefined4 *)((*(volatile u32 *)0x06065FBC) + 0x28) = 0;
    *(undefined4 *)((*(volatile u32 *)0x06065FBC) + 0x2c) = 0;
    *(undefined4 *)((*(volatile u32 *)0x06065FBC) + 0x30) = 0;
    *(dword *)((*(volatile u32 *)0x06065FBC) + 0x1c) = 0x8000;
    *(dword *)((*(volatile u32 *)0x06065FBC) + 0x20) = 0x8000;
    *(dword *)((*(volatile u32 *)0x06065FBC) + 0x24) = 0x8000;
    *(undefined1 *)((*(volatile u32 *)0x06065FBC) + 0x5c) = 0x41;
    *(byte *)((*(volatile u32 *)0x06065FBC) + 0x62) = *(byte *)((*(volatile u32 *)0x06065FBC) + 0x62) | 2;
    s1st_sound_cmd(0xfb);
    s1st_wait_frames(2);
    s1st_sound_cmd(0x24b);
    x005_obj_move_to((*(volatile u32 *)0x06065FB0),(*(volatile u32 *)0x06023AE0) - 0xa0000,(*(volatile u32 *)0x06023AE4) + 0x300000,(*(volatile u32 *)0x06023AE8));
    x005_obj_move_to((*(volatile u32 *)0x06065FB4),0x4100000,0xfe580000,0x3900000);
    x005_obj_move_to((*(volatile u32 *)0x06065FB8),0x100000,0xff180000,0x5100000);
    x005_obj_move_to((*(volatile u32 *)0x06065FBC),0x100000,0xfe580000,0xff100000);
    do {
      *(int *)((*(volatile u32 *)0x06065FB0) + 0x1c) = *(int *)((*(volatile u32 *)0x06065FB0) + 0x1c) + 0x2000;
      *(int *)((*(volatile u32 *)0x06065FB0) + 0x20) = *(int *)((*(volatile u32 *)0x06065FB0) + 0x20) + 0x2000;
      *(int *)((*(volatile u32 *)0x06065FB0) + 0x24) = *(int *)((*(volatile u32 *)0x06065FB0) + 0x24) + 0x2000;
      s1st_wait_frames(1);
      iVar1 = iVar1 + 1;
    } while (iVar1 < 0x28);
    x022_actor_run_script(0x3e,0x6063a14);
    x022_actor_run_script(0x3f,0x6063a14);
    x022_actor_run_script(0x40,0x6063a14);
    x022_actor_run_script(0x41,0x6063a14);
  }
  else {
    s1st_sound_cmd(0xfb);
    s1st_wait_frames(2);
    s1st_sound_cmd(0x220);
    do {
      *(dword *)((*(volatile u32 *)0x06065FB0) + 0x10) = *(int *)((*(volatile u32 *)0x06065FB0) + 0x10) - 0x10000;
      *(dword *)((*(volatile u32 *)0x06065FB0) + 0x40) = 0x80000000;
      *(int *)((*(volatile u32 *)0x06065FB0) + 0x1c) = *(int *)((*(volatile u32 *)0x06065FB0) + 0x1c) + -0x1000;
      *(int *)((*(volatile u32 *)0x06065FB0) + 0x20) = *(int *)((*(volatile u32 *)0x06065FB0) + 0x20) + -0x1000;
      *(int *)((*(volatile u32 *)0x06065FB0) + 0x24) = *(int *)((*(volatile u32 *)0x06065FB0) + 0x24) + -0x1000;
      s1st_wait_frames(1);
      iVar1 = iVar1 + 1;
    } while (iVar1 < 0x10);
    *(undefined1 *)((*(volatile u32 *)0x06065FB0) + 0x5c) = 0;
  }
  x022_actor_set_anim(0x80,1);
  (*(volatile u32 *)0x06023AF4) = 0x1e;
  x022_fade_color(0,0,0);
  s1st_fade_wait();
  return;
}

ORIG(0x06062158) undefined1
f_06062158(short param_1,undefined4 param_2,undefined4 param_3,undefined2 *param_4,
          undefined2 *param_5)

{
  short sVar1;
  short *psVar2;
  int iVar3;
  int iVar4;
  bool bVar5;
  word local_b4 [76];
  
  iVar4 = (int)param_1;
  if (iVar4 == 0x85) {
    bVar5 = *(char *)((*(volatile u32 *)0x0602A054) + 0x11f) == '\x03';
  }
  else {
    if (0x85 < iVar4) {
      if (iVar4 != 0x8d) {
        return 0;
      }
      iVar4 = x002_flag_test(0x316);
      iVar3 = 0;
      if (iVar4 != 0) {
        iVar4 = 0;
        do {
          /* sc_units_in_rect (lib_battle1.c): the rectangle's units into the list, as the original calls it (10 Nov
           * 2026: the draft passed 3 of its 10 arguments, the third a byte of the table); the unit is 0x8D */
          sVar1 = f_06062974((int)param_1,(int)*(short *)(iVar4 * 8 + B4_RECTS),
                             (int)*(short *)(iVar4 * 8 + B4_RECTS + 2),
                             (int)*(short *)(iVar4 * 8 + B4_RECTS + 4),
                             (int)*(short *)(iVar4 * 8 + B4_RECTS + 6),
                             local_b4 + iVar3,0,3,1,1);
          iVar3 = (int)(short)((short)iVar3 + sVar1);
          iVar4 = (int)(short)((short)iVar4 + 1);
        } while (iVar4 < 5);
        *param_4 = 1;
        param_4[1] = 0x3d;
        param_4[2] = 2;
        psVar2 = param_4 + 3;
        iVar4 = 0;
        *psVar2 = 0;
        if (0 < iVar3) {
          do {
            if (local_b4[iVar4] != 0x8d) {
              param_4[*psVar2 + 4] = local_b4[iVar4];
              *psVar2 = *psVar2 + 1;
            }
            iVar4 = (int)(short)((short)iVar4 + 1);
          } while (iVar4 < iVar3);
        }
        param_4[(short)param_4[3] + 4] = 0xffff;
        *param_5 = 0xffff;
        param_5[1] = 0xffff;
        return 1;
      }
      *param_4 = 99;
      param_4[1] = 0;
      param_4[2] = 0;
      param_4[3] = 0;
      *param_5 = 0xffff;
      param_5[1] = 0xffff;
      return 1;
    }
    if (iVar4 != 0x83) {
      return 0;
    }
    bVar5 = *(char *)((*(volatile u32 *)0x0602A054) + 0x11f) == '\x04';
  }
  if (bVar5) {
    x022_actor_wait_anim(iVar4);
  }
  return 0;
}

ORIG(0x060622F8) undefined4 f_060622F8(short param_1)

{
  int iVar1;
  
  iVar1 = x002_get_unit_record((int)param_1);
  if (0x7f < *(byte *)(iVar1 + 0x98)) {
    if (1 < ((int)param_1 - 0x81U & 0xffff)) {
      return 0;
    }
    iVar1 = x002_flag_test(0xc08);
    if (iVar1 != 0) {
      return 1;
    }
  }
  return 0;
}

ORIG(0x06062344) undefined4 f_06062344(short param_1,short param_2,short param_3)

{
  short sVar2;
  undefined4 uVar1;
  
  if ((ushort)(param_1 - 0x81U) < 2) {
    sVar2 = f_06062848(6,(int)param_2,(int)param_3);
    uVar1 = 1;
    if (sVar2 == 0) {
      uVar1 = 0;
    }
  }
  else {
    uVar1 = 1;
  }
  return uVar1;
}

ORIG(0x060623AC) undefined4 f_060623AC(void)

{
  int iVar1;
  
  iVar1 = x002_get_unit_record(0x8d);
  *(undefined1 *)(iVar1 + 0x19) = 0x21;
  x002_unit_recalc(0x8d);
  return 1;
}

ORIG(0x060623DC) int f_060623DC(short param_1,int param_2,int param_3,int param_4,short param_5,int param_6,word *param_7,int param_8)

{
  short sVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  word local_b4 [76];

  if (param_5 == 6) {
    iVar4 = 0;
    x022_begin(param_8);
    iVar2 = 0;
    do {
      sVar1 = f_06062974((int)param_1,(int)*(short *)(iVar2 * 8 + B4_RECTS),
                         (int)*(short *)(iVar2 * 8 + B4_RECTS + 2),
                         (int)*(short *)(iVar2 * 8 + B4_RECTS + 4),
                         (int)*(short *)(iVar2 * 8 + B4_RECTS + 6),
                         local_b4 + iVar4,param_8,3,1,0);
      iVar4 = (int)(short)((short)iVar4 + sVar1);
      iVar2 = (int)(short)((short)iVar2 + 1);
    } while (iVar2 < 5);
    iVar2 = 0;
    iVar3 = 0;
    if (0 < iVar4) {
      do {
        if (local_b4[iVar3] != 0x8d) {
          param_7[iVar2] = local_b4[iVar3];
          iVar2 = (int)(short)((short)iVar2 + 1);
        }
        iVar3 = (int)(short)((short)iVar3 + 1);
      } while (iVar3 < iVar4);
    }
  }
  else {
    iVar2 = -1;
  }
  return iVar2;
}

ORIG(0x060624C8) int f_060624C8(undefined4 param_1,short param_2,int param_3)

{
  short sVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  word local_ac [76];
  
  if (param_2 == 6) {
    iVar4 = 0;
    iVar2 = 0;
    do {
      /* sc_units_in_rect, as the original calls it (10 Nov 2026: the draft passed 3 of its 10 arguments) */
      sVar1 = f_06062974(0x8e,(int)*(short *)(iVar2 * 8 + B4_RECTS),
                         (int)*(short *)(iVar2 * 8 + B4_RECTS + 2),
                         (int)*(short *)(iVar2 * 8 + B4_RECTS + 4),
                         (int)*(short *)(iVar2 * 8 + B4_RECTS + 6),
                         local_ac + iVar4,0,3,1,0);
      iVar4 = (int)(short)((short)iVar4 + sVar1);
      iVar2 = (int)(short)((short)iVar2 + 1);
    } while (iVar2 < 5);
    iVar2 = 0;
    iVar3 = 0;
    if (0 < iVar4) {
      do {
        if (local_ac[iVar3] != 0x8d) {
          *(word *)(param_3 + iVar2 * 2) = local_ac[iVar3];
          iVar2 = (int)(short)((short)iVar2 + 1);
        }
        iVar3 = (int)(short)((short)iVar3 + 1);
      } while (iVar3 < iVar4);
    }
  }
  else {
    iVar2 = -1;
  }
  return iVar2;
}

ORIG(0x06062590) void f_06062590(word param_1,undefined4 param_2,short param_3)

{
  int iVar1;
  
  iVar1 = x002_flag_test(0x248);
  if ((iVar1 != 0) && (param_1 == 0x80)) {
    if (param_3 == 1) {
      f_06062B34(param_2,0,0,0x40,0x40);
      f_06062ABC(param_2,0xb,7,3,3);
    }
    else {
      f_06062ABC(param_2,0,0,0x40,0x40);
    }
  }
  return;
}

