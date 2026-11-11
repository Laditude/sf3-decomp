/* X1A_RM02.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_0CE84 ((s32 (*)())FN1ST(0x0600CE84))
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0605F488 ((s32 (*)())FN(0x0605F488))
#define f_0605F500 ((s32 (*)())FN(0x0605F500))
#define f_0605F5B8 ((s32 (*)())FN(0x0605F5B8))
void f_0605E09C(void);
int f_0605E114(void);
void f_0605E168(void);
void f_0605E1E4(void);
void f_0605E25C(void);
void f_0605E2D4(void);
void f_0605E350(void);
int f_0605E420(void);
int f_0605E44C(void);
undefined4 f_0605E478(void);
void f_0605E4A0(void);
void f_0605E704(void);
void f_0605FA30(uint param_1,short param_2,short param_3);
void f_0605FD1C(int param_1);

ORIG(0x0605E09C) void f_0605E09C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3d,0);
  (*(volatile u32 *)0x06023B04) = 0x975;
  x022_say_keep(0x3d,0x80);
  iVar1 = x022_ask_yes_no(0,0);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x976;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x977;
  }
  x022_say(0x3d,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E114) int f_0605E114(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actors_face_each_other(0x40,0);
  (*(volatile u32 *)0x06023B04) = 0x97a;
  x022_say(0x40,0x80);
  x022_actor_turn_to(0x40,-0x8000);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E168) void f_0605E168(void)
{
  x002_cutscene_begin();
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  s1st_sound_cmd(0x234);
  f_0605F488(0x300,0x60608b4);
  f_0605F500(0x300);
  f_0605F5B8(0x300,0x10000000,0x10000000);
  x002_flag_set(0x201);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E1E4) void f_0605E1E4(void)
{
  x002_cutscene_begin();
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  s1st_sound_cmd(0x234);
  f_0605F488(0x2ff,0x60608b4);
  f_0605F500(0x2ff);
  f_0605F5B8(0x2ff,0x10000000,0x10000000);
  x002_flag_set(0x202);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E25C) void f_0605E25C(void)
{
  x002_cutscene_begin();
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  s1st_sound_cmd(0x234);
  f_0605F488(0x2fe,0x60608b4);
  f_0605F500(0x2fe);
  f_0605F5B8(0x2fe,0x10000000,0x10000000);
  x002_flag_set(0x203);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E2D4) void f_0605E2D4(void)
{
  x002_cutscene_begin();
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  s1st_sound_cmd(0x234);
  f_0605F488(0x302,0x60608b4);
  f_0605F500(0x302);
  f_0605F5B8(0x302,0x10000000,0x10000000);
  x002_flag_set(0x204);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E350) void f_0605E350(void)
{
  x002_cutscene_begin();
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  s1st_sound_cmd(0x234);
  f_0605F488(0x301,0x60608b4);
  f_0605F500(0x301);
  f_0605F5B8(0x301,0x10000000,0x10000000);
  x002_flag_set(0x205);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E420) int f_0605E420(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0605FD1C(0x984);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E44C) int f_0605E44C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0605FD1C(0x985);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E478) undefined4 f_0605E478(void)
{
  int iVar1;
  
  iVar1 = x022_actor_get(0x40);
  *(byte *)(iVar1 + 0x61) = *(byte *)(iVar1 + 0x61) | 4;
  f_0605E4A0();
  return 0;
}

ORIG(0x0605E4A0) void f_0605E4A0(void)
{
  short sVar1;
  
  sVar1 = *(short *)((*(volatile u32 *)0x0602A054) + 0x12);
  if (sVar1 != 0) {
    if ((1 < (ushort)(sVar1 - 1U)) && (sVar1 != 3)) {
      x022_actor_set_pos(0x3d,0x10000000,0x10000000);
      x022_actor_set_pos(0x3e,0x10000000,0x10000000);
      x022_actor_set_pos(0x3f,0x10000000,0x10000000);
      x022_actor_set_pos(0x40,0x10000000,0x10000000);
    }
    if (1 < (ushort)(*(short *)((*(volatile u32 *)0x0602A054) + 0x12) - 5U)) {
      x022_actor_set_pos(0x41,0x10000000,0x10000000);
      x022_actor_set_pos(0x42,0x10000000,0x10000000);
      x022_actor_set_pos(0x43,0x10000000,0x10000000);
      x022_actor_set_pos(0x44,0x10000000,0x10000000);
      x022_actor_set_pos(0x45,0x10000000,0x10000000);
      x022_actor_set_pos(0x46,0x10000000,0x10000000);
      x022_actor_set_pos(0x47,0x10000000,0x10000000);
      x022_actor_set_pos(0x48,0x10000000,0x10000000);
    }
  }
  return;
}

ORIG(0x0605E704) void f_0605E704(void)
{
  short sVar1;
  undefined1 *puVar2;
  char cVar3;
  char *pcVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  iVar5 = 0;
  puVar2 = (undefined1 *)0x6060a68;
  do {
    *puVar2 = 0;
    iVar5 = iVar5 + 1;
    puVar2 = puVar2 + 1;
  } while (iVar5 < 0x10);
  switch(*(undefined2 *)((*(volatile u32 *)0x0602A054) + 0x12)) {
  case 1:
  case 2:
  case 3:
    (*(volatile u8 *)0x06060A68) = 1;
    (*(volatile u8 *)0x06060A69) = 1;
    break;
  case 4:
    (*(volatile u8 *)0x06060A6C) = 1;
    break;
  case 5:
  case 6:
    (*(volatile u8 *)0x06060A70) = 1;
    (*(volatile u8 *)0x06060A71) = 1;
    (*(volatile u8 *)0x06060A74) = 1;
    break;
  default:
    iVar5 = 0;
    puVar2 = (undefined1 *)0x6060a68;
    do {
      *puVar2 = 1;
      iVar5 = iVar5 + 1;
      puVar2 = puVar2 + 1;
    } while (iVar5 < 0x10);
  }
  (*(volatile s16 *)0x06060A64) = 4;
  (*(volatile s16 *)0x06060A60) = 4;
  (*(volatile s16 *)0x06060A66) = -1;
  (*(volatile s16 *)0x06060A62) = -1;
  iVar5 = 0;
  do {
    iVar7 = 0;
    do {
      iVar6 = iVar5 * 4 + iVar7;
      pcVar4 = (char *)(iVar6 + 0x6060a68);
      if (*pcVar4 == '\0') {
        cVar3 = -0x34;
      }
      else {
        if (iVar7 < (*(volatile s16 *)0x06060A60)) {
          (*(volatile s16 *)0x06060A60) = (short)iVar7;
        }
        if ((short)(*(volatile s16 *)0x06060A62) < iVar7) {
          (*(volatile s16 *)0x06060A62) = (short)iVar7;
        }
        if (iVar5 < (*(volatile s16 *)0x06060A64)) {
          (*(volatile s16 *)0x06060A64) = (short)iVar5;
        }
        if ((short)(*(volatile s16 *)0x06060A66) < iVar5) {
          (*(volatile s16 *)0x06060A66) = (short)iVar5;
        }
        cVar3 = (char)iVar6 * '\x04' + -0x40;
      }
      iVar7 = iVar7 + 1;
      *pcVar4 = cVar3;
    } while (iVar7 < 4);
    iVar5 = iVar5 + 1;
  } while (iVar5 < 4);
  if ((*(volatile s16 *)0x06060A60) == 4) {
    (*(volatile s16 *)0x06060A64) = 0;
    (*(volatile s16 *)0x06060A60) = 0;
    (*(volatile s16 *)0x06060A66) = 0x800;
    (*(volatile s16 *)0x06060A62) = 0x800;
  }
  else {
    (*(volatile s16 *)0x06060A60) = (*(volatile s16 *)0x06060A60) * 0x200;
    (*(volatile s16 *)0x06060A62) = ((*(volatile s16 *)0x06060A62) + 1) * 0x200;
    sVar1 = 3 - (*(volatile s16 *)0x06060A66);
    (*(volatile s16 *)0x06060A66) = (4 - (*(volatile s16 *)0x06060A64)) * 0x200;
    (*(volatile s16 *)0x06060A64) = sVar1 * 0x200;
    s1st_0CE84(0x6060a68);
  }
  return;
}

ORIG(0x0605FA30) void f_0605FA30(uint param_1,short param_2,short param_3)
{
  undefined1 uVar1;
  int a0;
  int iVar2;
  int iVar3;
  
  a0 = (int)param_2;
  uVar1 = *(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x100);
  iVar2 = x002_flag_test(a0);
  if (iVar2 == 0) {
    s1st_sound_cmd(0x108);
    x003_msg_arg_set((int)uVar1,1);
    x003_msg_arg_set(param_1 & 0xfff,5);
    x003_msg_window(0x987,0xa0,0x90,1);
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
    x003_msg_window((int)param_3 + 0x986,0xa0,0x90,1);
  }
  return;
}

ORIG(0x0605FD1C) void f_0605FD1C(int param_1)
{
  uint uVar1;
  int iVar2;
  
  if (param_1 == -1) {
    uVar1 = s1st_rand16();
    param_1 = *(int *)(uVar1 * 4 +
                       ((int)uVar1 / 3 + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0)) *
                       -0xc + 0x6060a54) + 0x986;
  }
  (*(volatile u32 *)0x06023B04) = param_1;
  x022_say(-1,0x80);
  iVar2 = x002_flag_clear(0x141);
  return;
}

