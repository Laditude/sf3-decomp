/* X1HEYA2.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_0CE84 ((s32 (*)())FN1ST(0x0600CE84))
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
undefined4 f_0605E118(void);
void f_0605E184(void);
void f_0605E22C(void);
void f_0605E2E8(void);
void f_0605E3DC(void);

ORIG(0x0605E118) undefined4 f_0605E118(void)
{
  uint uVar1;
  int iVar2;
  
  uVar1 = x002_force_nibble_get(0x1c);
  if ((uVar1 & 7) == 0) {
    x022_actor_set_pos(7,0x1000000,0x2b00000);
  }
  f_0605E184();
  iVar2 = x002_flag_test(0x41c);
  if (iVar2 != 0) {
    x022_actor_set_pos(0x40,0x10000000,0x10000000);
    x022_actor_set_pos(0x41,0x10000000,0x10000000);
  }
  return 0;
}

ORIG(0x0605E184) void f_0605E184(void)
{
  if (1 < (ushort)(*(short *)((*(volatile u32 *)0x0602A054) + 0x12) - 1U)) {
    x022_actor_set_pos(0x3d,0x10000000,0x10000000);
    x022_actor_set_pos(0x3e,0x10000000,0x10000000);
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 3) {
    x022_actor_set_pos(0x3f,0x10000000,0x10000000);
  }
  if (1 < (ushort)(*(short *)((*(volatile u32 *)0x0602A054) + 0x12) - 4U)) {
    x022_actor_set_pos(0x40,0x10000000,0x10000000);
    x022_actor_set_pos(0x41,0x10000000,0x10000000);
    x022_actor_set_pos(0x42,0x10000000,0x10000000);
    x022_actor_set_pos(0x43,0x10000000,0x10000000);
    x022_actor_set_pos(0x44,0x10000000,0x10000000);
    x022_actor_set_pos(0x45,0x10000000,0x10000000);
    x022_actor_set_pos(7,0x10000000,0x10000000);
  }
  return;
}

ORIG(0x0605E22C) void f_0605E22C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x97e;
  x022_actor_turn_toward(7,0);
  x022_actor_set_anim(7,0);
  x022_say_keep(7,0x80);
  iVar1 = x022_ask_yes_no(0,0);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x980;
    x022_say_keep(7,0x80);
    iVar1 = x022_ask_yes_no(0,0);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x981;
    }
    else {
      (*(volatile u32 *)0x06023B04) = 0x982;
    }
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x97f;
  }
  x022_say(7,0x80);
  x022_actor_turn_to(7,-0x8000);
  x022_actor_set_anim(7,1);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E2E8) void f_0605E2E8(void)
{
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x983;
  x022_say(0x40,0x80);
  x022_wait(0x1e);
  x022_actor_boing(0x40,2);
  x022_wait(0x1e);
  x022_actor_turn_toward(0x40,0);
  x022_say(0x40,0x80);
  x022_actor_turn_to(0x40,-0x4000);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E3DC) void f_0605E3DC(void)
{
  short sVar1;
  undefined1 *puVar2;
  char cVar3;
  char *pcVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  iVar5 = 0;
  puVar2 = (undefined1 *)0x6060700;
  do {
    *puVar2 = 0;
    iVar5 = iVar5 + 1;
    puVar2 = puVar2 + 1;
  } while (iVar5 < 0x10);
  switch(*(undefined2 *)((*(volatile u32 *)0x0602A054) + 0x12)) {
  case 1:
  case 2:
    puVar2 = (undefined1 *)0x6060700;
    break;
  case 3:
    puVar2 = (undefined1 *)0x6060704;
    break;
  case 4:
  case 5:
    (*(volatile u8 *)0x06060708) = 1;
    (*(volatile u8 *)0x06060709) = 1;
    goto LAB_0605e452;
  case 6:
    puVar2 = (undefined1 *)0x606070e;
    break;
  default:
    iVar5 = 0;
    puVar2 = (undefined1 *)0x6060700;
    do {
      *puVar2 = 1;
      iVar5 = iVar5 + 1;
      puVar2 = puVar2 + 1;
    } while (iVar5 < 0x10);
    goto LAB_0605e452;
  }
  *puVar2 = 1;
LAB_0605e452:
  (*(volatile s16 *)0x060606FC) = 4;
  (*(volatile s16 *)0x060606F8) = 4;
  (*(volatile s16 *)0x060606FE) = -1;
  (*(volatile s16 *)0x060606FA) = -1;
  iVar5 = 0;
  do {
    iVar7 = 0;
    do {
      iVar6 = iVar5 * 4 + iVar7;
      pcVar4 = (char *)(iVar6 + 0x6060700);
      if (*pcVar4 == '\0') {
        cVar3 = -0x34;
      }
      else {
        if (iVar7 < (*(volatile s16 *)0x060606F8)) {
          (*(volatile s16 *)0x060606F8) = (short)iVar7;
        }
        if ((short)(*(volatile s16 *)0x060606FA) < iVar7) {
          (*(volatile s16 *)0x060606FA) = (short)iVar7;
        }
        if (iVar5 < (*(volatile s16 *)0x060606FC)) {
          (*(volatile s16 *)0x060606FC) = (short)iVar5;
        }
        if ((short)(*(volatile s16 *)0x060606FE) < iVar5) {
          (*(volatile s16 *)0x060606FE) = (short)iVar5;
        }
        cVar3 = (char)iVar6 * '\x04' + -0x40;
      }
      iVar7 = iVar7 + 1;
      *pcVar4 = cVar3;
    } while (iVar7 < 4);
    iVar5 = iVar5 + 1;
  } while (iVar5 < 4);
  if ((*(volatile s16 *)0x060606F8) == 4) {
    (*(volatile s16 *)0x060606FC) = 0;
    (*(volatile s16 *)0x060606F8) = 0;
    (*(volatile s16 *)0x060606FE) = 0x800;
    (*(volatile s16 *)0x060606FA) = 0x800;
  }
  else {
    (*(volatile s16 *)0x060606F8) = (*(volatile s16 *)0x060606F8) * 0x200;
    (*(volatile s16 *)0x060606FA) = ((*(volatile s16 *)0x060606FA) + 1) * 0x200;
    sVar1 = 3 - (*(volatile s16 *)0x060606FE);
    (*(volatile s16 *)0x060606FE) = (4 - (*(volatile s16 *)0x060606FC)) * 0x200;
    (*(volatile s16 *)0x060606FC) = sVar1 * 0x200;
    s1st_0CE84(0x6060700);
  }
  return;
}

