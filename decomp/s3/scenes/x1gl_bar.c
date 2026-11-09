/* X1GL_BAR.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define FUN_06020e00 ((s32 (*)())0x06020E00)
#define f_0605F460 ((s32 (*)())FN(0x0605F460))
#define f_0605F4F8 ((s32 (*)())FN(0x0605F4F8))
#define f_0605F570 ((s32 (*)())FN(0x0605F570))
#define f_0605FF2C ((s32 (*)())FN(0x0605FF2C))
void f_0605E06C(void);
void f_0605E0D4(void);
void f_0605E118(void);
void f_0605E15C(void);
void f_0605E1E0(void);
void f_0605E2EC(void);
void f_0605E32C(void);
void f_0605E504(undefined1 param_1);
void f_0605E64C(short param_1,short param_2,short param_3,short param_4);

ORIG(0x0605E06C) void f_0605E06C(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x979;
  x022_actor_turn_toward(0x3d,7);
  x022_wait(5);
  x022_say(0x3d,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E0D4) void f_0605E0D4(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  f_0605FF2C(0x9bb);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E118) void f_0605E118(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  f_0605FF2C(0x9bc);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E15C) void f_0605E15C(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x201);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0605F4F8(0x86,0x606255c);
    f_0605F570(0x86);
    iVar1 = f_0605F460(0x86);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_flag_set(0x201);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E1E0) void f_0605E1E0(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x202);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0605F4F8(0x88,0x606255c);
    f_0605F570(0x88);
    iVar1 = f_0605F460(0x88);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_flag_set(0x202);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E2EC) void f_0605E2EC(void)
{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 0;
  do {
    iVar2 = f_0605F460(*(undefined4 *)(iVar3 * 4 + 0x60617c8));
    iVar1 = iVar3 * 2;
    iVar3 = iVar3 + 1;
    *(undefined2 *)(iVar1 + 0x60628f8) = *(undefined2 *)(iVar2 + 8);
  } while (iVar3 < 2);
  return;
}

ORIG(0x0605E32C) void f_0605E32C(void)
{
  int iVar1;
  undefined4 *puVar2;
  int iVar3;
  int iVar4;
  
  iVar3 = 0;
  do {
    iVar4 = iVar3 * 4;
    puVar2 = (undefined4 *)(iVar4 + 0x60617c8);
    iVar1 = f_0605F460(*puVar2);
    *(undefined2 *)(iVar1 + 8) = *(undefined2 *)(iVar3 * 2 + 0x60628f8);
    iVar1 = f_0605F460(*puVar2);
    *(undefined1 *)(iVar1 + 0x5c) = 3;
    iVar3 = iVar3 + 1;
    x002_flag_clear(*(int *)(iVar4 + 0x60617d0));
  } while (iVar3 < 2);
  return;
}

ORIG(0x0605E504) void f_0605E504(undefined1 param_1)
{
  int iVar1;
  int iVar2;
  
  x002_cutscene_begin();
  iVar2 = 0;
  do {
    iVar1 = x022_actor_get(*(int *)(iVar2 * 4 + 0x60618bc));
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar2 = (int)(short)((short)iVar2 + 1);
  } while (iVar2 < 8);
  switch(param_1) {
  case 1:
  case 3:
    iVar2 = 0;
    do {
      iVar1 = x022_actor_get(*(int *)(iVar2 * 4 + 0x60618bc));
      *(undefined1 *)(iVar1 + 0x5c) = 1;
      iVar2 = (int)(short)((short)iVar2 + 1);
    } while (iVar2 < 5);
    iVar2 = x022_actor_get((*(volatile u32 *)0x060618D8));
    break;
  case 2:
  case 4:
    iVar2 = x022_actor_get((*(volatile u32 *)0x060618D0));
    *(undefined1 *)(iVar2 + 0x5c) = 1;
    iVar2 = x022_actor_get((*(volatile u32 *)0x060618D4));
    break;
  default:
    goto switchD_0605e54a_default;
  }
  *(undefined1 *)(iVar2 + 0x5c) = 1;
switchD_0605e54a_default:
  x002_cutscene_end();
  return;
}

ORIG(0x0605E64C) void f_0605E64C(short param_1,short param_2,short param_3,short param_4)
{
  ushort uVar1;
  uint uVar2;
  ushort *puVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  
  uVar6 = 0;
  do {
    uVar7 = uVar6;
    FUN_06020e00();
    uVar2 = 0;
    iVar4 = uVar6 << 2;
    iVar5 = (uVar7 & 0x3f) << 6;
    do {
      if ((int)uVar7 < (int)param_2) {
LAB_0605e68e:
        uVar6 = uVar2;
        uVar2 = FUN_06020e00();
        puVar3 = (ushort *)
                 ((short)((short)iVar4 + (short)uVar6) * 0x2000 + 0x25e60000U +
                 ((uVar2 & 0x3f) + iVar5) * 2);
        uVar1 = *puVar3;
        if ((uVar1 & 0xfff) != 0) {
          *puVar3 = uVar1 & 0xf000;
        }
      }
      else {
        if ((int)param_4 < (int)uVar7) goto LAB_0605e68e;
        if (((int)uVar2 < (int)param_1) || ((int)param_3 < (int)uVar2)) goto LAB_0605e68e;
      }
      uVar2 = uVar2 + 1;
    } while ((int)uVar2 < 0x100);
    uVar6 = uVar7 + 1;
    if (0xff < (int)uVar6) {
      return;
    }
  } while( true );
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
int f_0605E264(void);
int f_0605E2A8(void);

ORIG(0x0605E264) int f_0605E264(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  s1st_sound_cmd(0x20c);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 4;
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E2A8) int f_0605E2A8(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  s1st_sound_cmd(0x20c);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 3;
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605E3D8(s8 param_1);

ORIG(0x0605E3D8) void f_0605E3D8(s8 param_1)
{
  undefined1 *puVar2;
  int iVar3;
  
  iVar3 = 0;
  puVar2 = (undefined1 *)0x606283c;
  do {
    *puVar2 = 0;
    iVar3 = iVar3 + 1;
    puVar2 = puVar2 + 1;
  } while (iVar3 < 0x10);
  (*(volatile u16 *)0x06062834) = 0;
  (*(volatile u16 *)0x06062836) = 0x100;
  (*(volatile u16 *)0x06062838) = 0;
  (*(volatile u16 *)0x0606283A) = 0x100;
  switch(param_1) {
  case 1:
  case 3:
    (*(volatile u8 *)0x06062844) = 1;
    (*(volatile u8 *)0x06062845) = 1;
    (*(volatile u8 *)0x06062848) = 1;
    (*(volatile u8 *)0x06062849) = 1;
    f_0605E504(1);
    (*(volatile u16 *)0x0606282C) = 0;
    (*(volatile u16 *)0x0606282E) = 0x2a8;
    (*(volatile u16 *)0x06062830) = 0;
    (*(volatile u16 *)0x06062832) = 0x800;
    (*(volatile u16 *)0x06062834) = 0;
    (*(volatile u16 *)0x06062836) = 0x58;
    (*(volatile u16 *)0x06062838) = 0;
    (*(volatile u16 *)0x0606283A) = 0x100;
    break;
  case 2:
  case 4:
    (*(volatile u8 *)0x06062845) = 1;
    (*(volatile u8 *)0x06062849) = 1;
    (*(volatile u8 *)0x06062846) = 1;
    (*(volatile u8 *)0x0606284A) = 1;
    f_0605E504(2);
    (*(volatile u16 *)0x0606282C) = 0x2a8;
    (*(volatile u16 *)0x0606282E) = 0x800;
    (*(volatile u16 *)0x06062830) = 0;
    (*(volatile u16 *)0x06062832) = 0x800;
    (*(volatile u16 *)0x06062834) = 0x59;
    (*(volatile u16 *)0x06062836) = 0x100;
    (*(volatile u16 *)0x06062838) = 0;
    (*(volatile u16 *)0x0606283A) = 0x100;
  }
  f_0605E64C((*(volatile s16 *)0x06062834),(*(volatile s16 *)0x06062838),(*(volatile s16 *)0x06062836),(*(volatile s16 *)0x0606283A));
  __asm__ volatile("");
}

