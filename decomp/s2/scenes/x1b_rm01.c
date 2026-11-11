/* X1B_RM01.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_0CE84 ((s32 (*)())FN1ST(0x0600CE84))
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0605F7A4 ((s32 (*)())FN(0x0605F7A4))
#define f_0605F83C ((s32 (*)())FN(0x0605F83C))
#define f_0605F8B4 ((s32 (*)())FN(0x0605F8B4))
#define f_06060D00 ((s32 (*)())FN(0x06060D00))
int f_0605E06C(void);
int f_0605E0E8(void);
int f_0605E148(void);
int f_0605E1C4(void);
void f_0605E224(void);
undefined4 f_0605E2D0(void);
undefined4 f_0605E2E8(void);
undefined4 f_0605E300(void);
void f_0605E39C(void);
void f_0605E3E4(void);
void f_0605E468(void);
void f_0605E4EC(void);
void f_0605E570(void);
void f_0605E5F4(void);
void f_0605E678(void);
void f_0605E6FC(void);
void f_0605E780(void);
__attribute__((optimize("no-tree-switch-conversion", "no-jump-tables"))) void f_0605E8EC(void);
void f_06060B80(int param_1,dword param_2);
void f_06060C38(uint param_1,short param_2,short param_3);
int f_06060F24(int param_1);

ORIG(0x0605E06C) int f_0605E06C(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x46,0x14);
  (*(code *)0x2431210)(0x174,0x6078000);
  s1st_load_wait();
  x033_set_class(0x46,7, 0x989, 0x980);
  x022_actor_turn_to(0x46,-0x4000);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E0E8) int f_0605E0E8(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x46,0x14);
  (*(volatile u32 *)0x06023B04) = 0x97d;
  x022_say(0x46,0x80);
  x022_actor_turn_to(0x46,-0x4000);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E148) int f_0605E148(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x45,0x14);
  (*(code *)0x2431210)(0x174,0x6078000);
  s1st_load_wait();
  x033_level_to(0x45,0x6b, 0x9b6, 0x980);
  x022_actor_turn_to(0x45,0x4000);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E1C4) int f_0605E1C4(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x45,0x14);
  (*(volatile u32 *)0x06023B04) = 0x97e;
  x022_say(0x45,0x80);
  x022_actor_turn_to(0x45,0x4000);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E224) void f_0605E224(void)
{
  int iVar1;
  dword dVar2;
  
  iVar1 = x002_flag_test(0x81b);
  dVar2 = 0x976;
  if (iVar1 == 1) {
    dVar2 = 0x96c;
  }
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x43,0x14);
  (*(volatile u32 *)0x06023B04) = dVar2;
  x022_say(0x43,0x80);
  iVar1 = x022_ask_yes_no(0x14,0);
  if (iVar1 != 0) {
    (*(volatile u32 *)0x06023B04) = dVar2 + 2;
  }
  x022_say(0x43,0x80);
  x022_actor_turn_to(0x43,0x4000);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E2D0) undefined4 f_0605E2D0(void)
{
  undefined4 uVar1;
  
  uVar1 = f_06060F24(0x97a);
  return uVar1;
}

ORIG(0x0605E2E8) undefined4 f_0605E2E8(void)
{
  undefined4 uVar1;
  
  uVar1 = f_06060F24(0x97b);
  return uVar1;
}

ORIG(0x0605E300) undefined4 f_0605E300(void)
{
  undefined4 uVar1;
  
  uVar1 = f_06060F24(0x97c);
  return uVar1;
}

ORIG(0x0605E39C) void f_0605E39C(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  f_06060D00(2,300,0xb94);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E3E4) void f_0605E3E4(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x201);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0605F83C(0x81,0x6061f54);
    f_0605F8B4(0x81);
    iVar1 = f_0605F7A4(0x81);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_flag_set(0x201);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E468) void f_0605E468(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x202);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0605F83C(0xda,0x6061fb4);
    f_0605F8B4(0xda);
    iVar1 = f_0605F7A4(0xda);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x202);
  }
  return;
}

ORIG(0x0605E4EC) void f_0605E4EC(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x203);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0605F83C(0x135,0x6061fb4);
    f_0605F8B4(0x135);
    iVar1 = f_0605F7A4(0x135);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x203);
  }
  return;
}

ORIG(0x0605E570) void f_0605E570(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x204);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0605F83C(0x17b,0x6061fb4);
    f_0605F8B4(0x17b);
    iVar1 = f_0605F7A4(0x17b);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x204);
  }
  return;
}

ORIG(0x0605E5F4) void f_0605E5F4(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x205);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0605F83C(0x1dc,0x6061f54);
    f_0605F8B4(0x1dc);
    iVar1 = f_0605F7A4(0x1dc);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x205);
  }
  return;
}

ORIG(0x0605E678) void f_0605E678(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x206);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0605F83C(0x1de,0x6061fb4);
    f_0605F8B4(0x1de);
    iVar1 = f_0605F7A4(0x1de);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x206);
  }
  return;
}

ORIG(0x0605E6FC) void f_0605E6FC(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x207);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0605F83C(0x1da,0x6061fb4);
    f_0605F8B4(0x1da);
    iVar1 = f_0605F7A4(0x1da);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_cutscene_end();
    x002_flag_set(0x207);
  }
  return;
}

ORIG(0x0605E780) void f_0605E780(void)
{
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 0) {
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 1) {
      x022_actor_set_pos(0x3d,0x10000000,0x10000000);
      x022_actor_set_pos(0x3e,0x10000000,0x10000000);
    }
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 2) {
      x022_actor_set_pos(0x3f,0x10000000,0x10000000);
      x022_actor_set_pos(0x40,0x10000000,0x10000000);
    }
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 3) {
      x022_actor_set_pos(0x41,0x10000000,0x10000000);
      x022_actor_set_pos(0x42,0x10000000,0x10000000);
    }
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 4) {
      x022_actor_set_pos(0x43,0x10000000,0x10000000);
      x022_actor_set_pos(0x44,0x10000000,0x10000000);
    }
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 5) {
      x022_actor_set_pos(0x45,0x10000000,0x10000000);
      x022_actor_set_pos(0x46,0x10000000,0x10000000);
    }
  }
  return;
}

ORIG(0x0605E8EC) __attribute__((optimize("no-tree-switch-conversion", "no-jump-tables"))) void f_0605E8EC(void)
{
  short sVar1;
  undefined1 *puVar2;
  char cVar3;
  char *pcVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  iVar5 = 0;
  puVar2 = (undefined1 *)0x6062280;
  do {
    *puVar2 = 0;
    iVar5 = iVar5 + 1;
    puVar2 = puVar2 + 1;
  } while (iVar5 < 0x10);
  switch(*(undefined2 *)((*(volatile u32 *)0x0602A054) + 0x12)) {
  case 1:
    puVar2 = (undefined1 *)0x6062280;
    break;
  case 2:
    puVar2 = (undefined1 *)0x6062282;
    break;
  case 3:
    puVar2 = (undefined1 *)0x6062285;
    break;
  case 4:
    puVar2 = (undefined1 *)0x6062287;
    break;
  case 5:
    puVar2 = (undefined1 *)0x6062288;
    break;
  default:
    iVar5 = 0;
    puVar2 = (undefined1 *)0x6062280;
    do {
      *puVar2 = 1;
      iVar5 = iVar5 + 1;
      puVar2 = puVar2 + 1;
    } while (iVar5 < 0x10);
    goto LAB_0605e95c;
  }
  *puVar2 = 1;
LAB_0605e95c:
  (*(volatile s16 *)0x0606227C) = 4;
  (*(volatile s16 *)0x06062278) = 4;
  (*(volatile s16 *)0x0606227E) = -1;
  (*(volatile s16 *)0x0606227A) = -1;
  iVar5 = 0;
  do {
    iVar7 = 0;
    do {
      iVar6 = iVar5 * 4 + iVar7;
      pcVar4 = (char *)(iVar6 + 0x6062280);
      if (*pcVar4 == '\0') {
        cVar3 = -0x34;
      }
      else {
        if (iVar7 < (*(volatile s16 *)0x06062278)) {
          (*(volatile s16 *)0x06062278) = (short)iVar7;
        }
        if ((short)(*(volatile s16 *)0x0606227A) < iVar7) {
          (*(volatile s16 *)0x0606227A) = (short)iVar7;
        }
        if (iVar5 < (*(volatile s16 *)0x0606227C)) {
          (*(volatile s16 *)0x0606227C) = (short)iVar5;
        }
        if ((short)(*(volatile s16 *)0x0606227E) < iVar5) {
          (*(volatile s16 *)0x0606227E) = (short)iVar5;
        }
        cVar3 = (char)iVar6 * '\x04' + -0x40;
      }
      iVar7 = iVar7 + 1;
      *pcVar4 = cVar3;
    } while (iVar7 < 4);
    iVar5 = iVar5 + 1;
  } while (iVar5 < 4);
  if ((*(volatile s16 *)0x06062278) == 4) {
    (*(volatile s16 *)0x0606227C) = 0;
    (*(volatile s16 *)0x06062278) = 0;
    (*(volatile s16 *)0x0606227E) = 0x800;
    (*(volatile s16 *)0x0606227A) = 0x800;
  }
  else {
    (*(volatile s16 *)0x06062278) = (*(volatile s16 *)0x06062278) * 0x200;
    (*(volatile s16 *)0x0606227A) = ((*(volatile s16 *)0x0606227A) + 1) * 0x200;
    sVar1 = 3 - (*(volatile s16 *)0x0606227E);
    (*(volatile s16 *)0x0606227E) = (4 - (*(volatile s16 *)0x0606227C)) * 0x200;
    (*(volatile s16 *)0x0606227C) = sVar1 * 0x200;
    s1st_0CE84(0x6062280);
  }
  return;
}

ORIG(0x06060B80) void f_06060B80(int param_1,dword param_2)
{
  uint uVar1;
  int iVar2;
  
  if (param_2 == 0xffffffff) {
    uVar1 = s1st_rand16();
    iVar2 = uVar1 + ((int)uVar1 / 0xc + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0)) *
                    -0xc;
    if (iVar2 < 10) {
      param_2 = iVar2 + 0xa37;
    }
    else {
      param_2 = 0x908;
    }
  }
  x002_flag_set(param_1 + 0x2c0);
  s1st_sound_cmd(0x24e);
  x022_wait(0xc);
  (*(volatile u32 *)0x06023B04) = param_2;
  x022_say(-1,0x80);
  x002_flag_clear(param_1 + 0x2c0);
  s1st_sound_cmd(0x20e);
  x002_flag_clear(0x141);
  return;
}

ORIG(0x06060C38) void f_06060C38(uint param_1,short param_2,short param_3)
{
  undefined1 uVar1;
  int a0;
  int iVar2;
  int iVar3;
  
  a0 = (int)param_2;
  uVar1 = *(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x100);
  iVar2 = x002_flag_test((s16)(a0));
  if (iVar2 == 0) {
    s1st_sound_cmd(0x108);
    x003_msg_arg_set((u8)((int)uVar1),1);
    x003_msg_arg_set(param_1 & 0xfff,5);
    x003_msg_window(0xa36,0xa0,0x90,1);
    iVar2 = (*(volatile u32 *)0x0602A054);
    iVar3 = *(int *)((*(volatile u32 *)0x0602A054) + 0xc) + (param_1 & 0xffff);
    *(int *)((*(volatile u32 *)0x0602A054) + 0xc) = iVar3;
    if (iVar3 < 0) {
      *(undefined4 *)(iVar2 + 0xc) = 0;
    }
    if ((int)999999 < *(int *)((*(volatile u32 *)0x0602A054) + 0xc)) {
      *(dword *)((*(volatile u32 *)0x0602A054) + 0xc) = 999999;
    }
    if (a0 != -1) {
      x002_flag_set(a0);
    }
  }
  else {
    x003_msg_window((int)param_3 + 0xa35,0xa0,0x90,1);
  }
  return;
}

ORIG(0x06060F24) int f_06060F24(int param_1)
{
  uint uVar1;
  int iVar2;
  
  if (param_1 == -1) {
    uVar1 = s1st_rand16();
    param_1 = *(int *)(uVar1 * 4 +
                       ((int)uVar1 / 3 + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0)) *
                       -0xc + 0x606226c) + 0xa35;
  }
  (*(volatile u32 *)0x06023B04) = param_1;
  x022_say(-1,0x80);
  iVar2 = x002_flag_clear(0x141);
  return iVar2;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605FBC8 ((s32 (*)())FN(0x0605FBC8))
void f_06060E24(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, dword param_5);

ORIG(0x06060E24) void f_06060E24(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, dword param_5)
{
  uint uVar1;
  int iVar2;
  
  if (param_5 == 0xffffffff) {
    uVar1 = s1st_rand16();
    iVar2 = uVar1 + ((int)uVar1 / 0xb + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0)) *
                    -0xb;
    if (iVar2 < 10) {
      param_5 = iVar2 + 0xa37;
    }
    else {
      param_5 = 0x908;
    }
  }
  (*(volatile u32 *)0x0606142C) = 0;
  s1st_task_add(FN(0x0605FC44),0x100);
  (*(volatile u32 *)0x06062258) = param_2;
  (*(volatile u32 *)0x0606225C) = param_3;
  (*(volatile u32 *)0x06062260) = param_4;
  f_0605FBC8(0x6062258);
  s1st_sound_cmd(0x207);
  x022_wait(0xc);
  (*(volatile u32 *)0x06023B04) = param_5;
  x022_say(-1,0x80);
  (*(volatile u32 *)0x0606225C) = param_4;
  (*(volatile u32 *)0x06062260) = param_3;
  f_0605FBC8(0x6062258);
  x002_flag_clear(0x141);
  x022_wait(3);
  s1st_sound_cmd(0x216);
  s1st_task_remove(FN(0x0605FC44));
  return;
}

