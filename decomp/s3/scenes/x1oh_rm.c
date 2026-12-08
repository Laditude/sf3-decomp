/* X1OH_RM.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#include "blacksmith.h"   /* OPT_BLACKSMITH: BS_BACK_OF (the Gamble from behind the counter) */

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_0CE84 ((s32 (*)())FN1ST(0x0600CE84))
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define x022_face_load ((s32 (*)())0x060704B0)
#define x022_portrait_open_face ((s32 (*)())0x060704BC)
#define f_0605F540 ((s32 (*)())FN(0x0605F540))
#define f_0605F5D8 ((s32 (*)())FN(0x0605F5D8))
#define f_0605F650 ((s32 (*)())FN(0x0605F650))
#define f_0605F708 ((s32 (*)())FN(0x0605F708))
#define f_0605FDE8 ((s32 (*)())FN(0x0605FDE8))
#define f_0606000C ((s32 (*)())FN(0x0606000C))
void f_0605E06C(void);
void f_0605E120(void);
undefined4 f_0605E1C8(void);
undefined4 f_0605E20C(void);
undefined4 f_0605E228(void);
void f_0605E258(void);
void f_0605E3AC(void);
undefined4 f_0605E43C(void);
void f_0605E4B8(void);
void f_0605E66C(void);

ORIG(0x0605E06C) void f_0605E06C(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x982;
  x022_actors_face_each_other(0x43,7);
  x022_wait(5);
  x022_say(0x43,0x80);
  iVar1 = x022_ask_yes_no(7,0);
  if (iVar1 == 0) {
    x022_say(0x43,0x80);
    x022_wait(10);
    iVar1 = x022_ask_yes_no(7,0);
    if (iVar1 != 0) {
      (*(volatile u32 *)0x06023B04) = 0x985;
    }
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x986;
  }
  x022_say(0x43,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E120) void f_0605E120(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x98d;
  x022_actors_face_each_other(0x4a,7);
  x022_wait(5);
  x022_say(0x4a,0x80);
  iVar1 = x022_ask_yes_no(7,0);
  if (iVar1 != 0) {
    (*(volatile u32 *)0x06023B04) = 0x98f;
  }
  x022_say(0x4a,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E1C8) undefined4 f_0605E1C8(void)
{
  undefined4 uVar1;
  
  uVar1 = f_0606000C(0x99c);
  return uVar1;
}

ORIG(0x0605E20C) undefined4 f_0605E20C(void)
{
  undefined4 uVar1;
  
  uVar1 = f_0605FDE8(2,0x578,0xf97);
  return uVar1;
}

ORIG(0x0605E228) undefined4 f_0605E228(void)
{
  undefined4 uVar1;
  
  uVar1 = f_0605FDE8(3,0x514,0xf96);
  return uVar1;
}

ORIG(0x0605E258) void f_0605E258(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  f_0605F5D8(0x238,0x606174c);
  f_0605F650(0x238);
  x002_flag_set(0xc5b);
  x002_flag_set(0x201);
  x002_flag_clear(0x202);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E3AC) void f_0605E3AC(void)
{
  s32 bs_arg = BS_BACK_OF(0x4000);   /* the Blacksmith mod: spoken to from behind the counter */
  x002_flag_set(0x137);
  x002_cutscene_begin();
  s1st_file_load_wait(0x1dc,0x6078000);
  x022_actor_turn_toward(0x50,7);
  x022_face_load(0x118);
  x022_portrait_open_face(0x118,0x2a,0x34,1,0x880);
  s1st_load_wait();
  x027_blacksmith(0xA31 | bs_arg);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E43C) undefined4 f_0605E43C(void)
{
  word wVar1;
  int iVar2;
  
  x002_cutscene_begin();
  iVar2 = x002_flag_test(0xc5b);
  if (iVar2 == 0) {
    wVar1 = 0x202;
  }
  else {
    iVar2 = f_0605F540(0x238);
    f_0605F708(0x238,((short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) + 0x32) * 0x10000,
               (int)(short)((uint)*(undefined4 *)(iVar2 + 0x14) >> 0x10) << 0x10);
    wVar1 = 0x201;
  }
  x002_flag_set((int)(short)wVar1);
  f_0605E4B8();
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E4B8) void f_0605E4B8(void)
{
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 6) {
    x022_actor_set_pos(0x50,0x10000000,0x10000000);
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 7) {
    x022_actor_set_pos(0x4e,0x10000000,0x10000000);
    x022_actor_set_pos(0x4f,0x10000000,0x10000000);
  }
  if ((1 < (ushort)(*(short *)((*(volatile u32 *)0x0602A054) + 0x12) - 8U)) &&
     (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 10)) {
    x022_actor_set_pos(0x43,0x10000000,0x10000000);
    x022_actor_set_pos(0x44,0x10000000,0x10000000);
    x022_actor_set_pos(0x45,0x10000000,0x10000000);
    x022_actor_set_pos(0x46,0x10000000,0x10000000);
    x022_actor_set_pos(0x47,0x10000000,0x10000000);
    x022_actor_set_pos(0x48,0x10000000,0x10000000);
    x022_actor_set_pos(0x49,0x10000000,0x10000000);
    x022_actor_set_pos(0x4a,0x10000000,0x10000000);
    x022_actor_set_pos(0x4b,0x10000000,0x10000000);
    x022_actor_set_pos(0x4c,0x10000000,0x10000000);
    x022_actor_set_pos(0x4d,0x10000000,0x10000000);
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 0xb) {
    x022_actor_set_pos(0x3d,0x10000000,0x10000000);
    x022_actor_set_pos(0x3e,0x10000000,0x10000000);
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 0xc) {
    x022_actor_set_pos(0x3f,0x10000000,0x10000000);
    x022_actor_set_pos(0x40,0x10000000,0x10000000);
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 0xd) {
    x022_actor_set_pos(0x41,0x10000000,0x10000000);
    x022_actor_set_pos(0x42,0x10000000,0x10000000);
  }
  return;
}

ORIG(0x0605E66C) void f_0605E66C(void)
{
  short sVar1;
  undefined1 *puVar2;
  char cVar3;
  char *pcVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  iVar5 = 0;
  puVar2 = (undefined1 *)0x6062c48;
  do {
    *puVar2 = 0;
    iVar5 = iVar5 + 1;
    puVar2 = puVar2 + 1;
  } while (iVar5 < 0x10);
  switch(*(undefined2 *)((*(volatile u32 *)0x0602A054) + 0x12)) {
  case 6:
    puVar2 = (undefined1 *)0x6062c51;
    break;
  case 7:
    puVar2 = (undefined1 *)0x6062c55;
    break;
  case 8:
  case 9:
  case 10:
    (*(volatile u8 *)0x06062C52) = 1;
    (*(volatile u8 *)0x06062C56) = 1;
    goto LAB_0605e6f2;
  case 0xb:
    puVar2 = (undefined1 *)0x6062c54;
    break;
  case 0xc:
    puVar2 = (undefined1 *)0x6062c50;
    break;
  case 0xd:
    puVar2 = (undefined1 *)0x6062c4c;
    break;
  default:
    iVar5 = 0;
    puVar2 = (undefined1 *)0x6062c48;
    do {
      *puVar2 = 1;
      iVar5 = iVar5 + 1;
      puVar2 = puVar2 + 1;
    } while (iVar5 < 0x10);
    goto LAB_0605e6f2;
  }
  *puVar2 = 1;
LAB_0605e6f2:
  (*(volatile u16 *)0x06062C44) = 4;
  (*(volatile u16 *)0x06062C40) = 4;
  (*(volatile u16 *)0x06062C46) = -1;
  (*(volatile u16 *)0x06062C42) = -1;
  iVar5 = 0;
  do {
    iVar7 = 0;
    do {
      iVar6 = iVar5 * 4 + iVar7;
      pcVar4 = (char *)(iVar6 + 0x6062c48);
      if (*pcVar4 == '\0') {
        cVar3 = -4;
      }
      else {
        if (iVar7 < (*(volatile s16 *)0x06062C40)) {
          (*(volatile u16 *)0x06062C40) = (short)iVar7;
        }
        if ((short)(*(volatile u16 *)0x06062C42) < iVar7) {
          (*(volatile u16 *)0x06062C42) = (short)iVar7;
        }
        if (iVar5 < (*(volatile s16 *)0x06062C44)) {
          (*(volatile u16 *)0x06062C44) = (short)iVar5;
        }
        if ((short)(*(volatile u16 *)0x06062C46) < iVar5) {
          (*(volatile u16 *)0x06062C46) = (short)iVar5;
        }
        cVar3 = (char)iVar6 * '\x04' + -0x40;
      }
      iVar7 = iVar7 + 1;
      *pcVar4 = cVar3;
    } while (iVar7 < 4);
    iVar5 = iVar5 + 1;
  } while (iVar5 < 4);
  if ((*(volatile u16 *)0x06062C40) == 4) {
    (*(volatile u16 *)0x06062C44) = 0;
    (*(volatile u16 *)0x06062C40) = 0;
    (*(volatile u16 *)0x06062C46) = 0x800;
    (*(volatile u16 *)0x06062C42) = 0x800;
  }
  else {
    (*(volatile u16 *)0x06062C40) = (*(volatile u16 *)0x06062C40) * 0x200;
    (*(volatile u16 *)0x06062C42) = ((*(volatile u16 *)0x06062C42) + 1) * 0x200;
    sVar1 = 3 - (*(volatile u16 *)0x06062C46);
    (*(volatile u16 *)0x06062C46) = (4 - (*(volatile u16 *)0x06062C44)) * 0x200;
    (*(volatile u16 *)0x06062C44) = sVar1 * 0x200;
    s1st_0CE84(0x6062c48);
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
undefined4 f_0605E1B0(void);

ORIG(0x0605E1B0) undefined4 f_0605E1B0(void)
{
  undefined4 uVar1;
  
  uVar1 = f_0606000C(0x99b);
  return uVar1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
int f_0605E2CC(void);

ORIG(0x0605E2CC) int f_0605E2CC(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x4e,7);
  s1st_file_load(0x1d8,0x6078000);
  s1st_load_wait();
  x033_set_class(0x4e,8,0x9a6,0x99d);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
int f_0605E33C(void);

ORIG(0x0605E33C) int f_0605E33C(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x4f,7);
  s1st_file_load(0x1d8,0x6078000);
  s1st_load_wait();
  x033_level_to(0x4f,0x6c,0x9d3,0x99d);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

