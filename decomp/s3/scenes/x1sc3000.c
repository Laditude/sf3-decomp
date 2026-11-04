/* X1SC3000.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_0CE84 ((s32 (*)())0x0600CE84)
#define f_0605FBA0 ((s32 (*)())0x0605FBA0)
#define f_0605FDC4 ((s32 (*)())0x0605FDC4)
undefined4 f_0605E06C(void);
undefined4 f_0605E09C(void);
void f_0605E0B8(void);
void f_0605E150(void);
void f_0605E1B8(void);
void f_0605E338(void);
void f_0605E440(void);

ORIG(0x0605E06C) undefined4 f_0605E06C(void)
{
  undefined4 uVar1;
  
  uVar1 = f_0605FDC4(0x98c);
  return uVar1;
}

ORIG(0x0605E09C) undefined4 f_0605E09C(void)
{
  undefined4 uVar1;
  
  uVar1 = f_0605FBA0(1,0x4b0,0xf95);
  return uVar1;
}

ORIG(0x0605E0B8) void f_0605E0B8(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x980;
  x022_actor_turn_toward(0x41,7);
  x022_wait(5);
  x022_say(0x41,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x41,0x40);
  x022_wait(10);
  x022_say(0x41,0x80);
  x022_actor_turn_to(0x41,0x3000);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E150) void f_0605E150(void)
{
  x002_flag_set(0x137);
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x97f;
  x022_actors_face_each_other(0x40,7);
  x022_wait(5);
  x022_say(0x40,0x80);
  x002_flag_set(0xceb);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E1B8) void f_0605E1B8(void)
{
  x002_flag_set(0x137);
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x982;
  x022_actors_face_each_other(0x42,7);
  x022_wait(5);
  x022_say(0x42,0x80);
  x002_flag_set(0xcec);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E338) void f_0605E338(void)
{
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 1) {
    x022_actor_set_pos(0x42,0x10000000,0x10000000);
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 2) {
    x022_actor_set_pos(0x41,0x10000000,0x10000000);
    x022_actor_set_pos(0x40,0x10000000,0x10000000);
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 3) {
    x022_actor_set_pos(0x3d,0x10000000,0x10000000);
    x022_actor_set_pos(0x3e,0x10000000,0x10000000);
    x022_actor_set_pos(0x3f,0x10000000,0x10000000);
  }
  return;
}

ORIG(0x0605E440) void f_0605E440(void)
{
  short sVar1;
  undefined1 *puVar2;
  char cVar3;
  char *pcVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  iVar5 = 0;
  puVar2 = (undefined1 *)0x6062654;
  do {
    *puVar2 = 0;
    iVar5 = iVar5 + 1;
    puVar2 = puVar2 + 1;
  } while (iVar5 < 0x10);
  switch(*(undefined2 *)((*(volatile u32 *)0x0602A054) + 0x12)) {
  case 1:
    puVar2 = (undefined1 *)0x606265d;
    break;
  case 2:
    puVar2 = (undefined1 *)0x6062661;
    break;
  case 3:
    (*(volatile u8 *)0x0606265C) = 1;
    (*(volatile u8 *)0x06062660) = 1;
    goto LAB_0605e4b2;
  case 4:
    puVar2 = (undefined1 *)0x6062658;
    break;
  default:
    iVar5 = 0;
    puVar2 = (undefined1 *)0x6062654;
    do {
      *puVar2 = 1;
      iVar5 = iVar5 + 1;
      puVar2 = puVar2 + 1;
    } while (iVar5 < 0x10);
    goto LAB_0605e4b2;
  }
  *puVar2 = 1;
LAB_0605e4b2:
  (*(volatile u16 *)0x06062650) = 4;
  (*(volatile u16 *)0x0606264C) = 4;
  (*(volatile u16 *)0x06062652) = -1;
  (*(volatile u16 *)0x0606264E) = -1;
  iVar5 = 0;
  do {
    iVar7 = 0;
    do {
      iVar6 = iVar5 * 4 + iVar7;
      pcVar4 = (char *)(iVar6 + 0x6062654);
      if (*pcVar4 == '\0') {
        cVar3 = -4;
      }
      else {
        if (iVar7 < (*(volatile u16 *)0x0606264C)) {
          (*(volatile u16 *)0x0606264C) = (short)iVar7;
        }
        if ((short)(*(volatile u16 *)0x0606264E) < iVar7) {
          (*(volatile u16 *)0x0606264E) = (short)iVar7;
        }
        if (iVar5 < (*(volatile u16 *)0x06062650)) {
          (*(volatile u16 *)0x06062650) = (short)iVar5;
        }
        if ((short)(*(volatile u16 *)0x06062652) < iVar5) {
          (*(volatile u16 *)0x06062652) = (short)iVar5;
        }
        cVar3 = (char)iVar6 * '\x04' + -0x40;
      }
      iVar7 = iVar7 + 1;
      *pcVar4 = cVar3;
    } while (iVar7 < 4);
    iVar5 = iVar5 + 1;
  } while (iVar5 < 4);
  if ((*(volatile u16 *)0x0606264C) == 4) {
    (*(volatile u16 *)0x06062650) = 0;
    (*(volatile u16 *)0x0606264C) = 0;
    (*(volatile u16 *)0x06062652) = 0x800;
    (*(volatile u16 *)0x0606264E) = 0x800;
  }
  else {
    (*(volatile u16 *)0x0606264C) = (*(volatile u16 *)0x0606264C) * 0x200;
    (*(volatile u16 *)0x0606264E) = ((*(volatile u16 *)0x0606264E) + 1) * 0x200;
    sVar1 = 3 - (*(volatile u16 *)0x06062652);
    (*(volatile u16 *)0x06062652) = (4 - (*(volatile u16 *)0x06062650)) * 0x200;
    (*(volatile u16 *)0x06062650) = sVar1 * 0x200;
    s1st_0CE84(0x6062654);
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605E220(void);

ORIG(0x0605E220) void f_0605E220(void)
{
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x002_flag_set(0xceb);
  x022_actor_turn_toward(0x40,7);
  s1st_file_load(0x1d8,0x6078000);
  s1st_load_wait();
  x033_set_class(0x40,9,0x99a,0x991);
  x002_cutscene_end();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605E298(void);

ORIG(0x0605E298) void f_0605E298(void)
{
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x002_flag_set(0xcec);
  x022_actor_turn_toward(0x42,7);
  s1st_file_load(0x1d8,0x6078000);
  s1st_load_wait();
  x033_level_to(0x42,0x6d,0x9c7,0x991);
  x002_cutscene_end();
  return;
}

