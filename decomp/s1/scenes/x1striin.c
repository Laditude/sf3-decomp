/* X1STRIIN.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_0CE84 ((s32 (*)())FN1ST(0x0600CE84))
#define x008_object_clear92 ((s32 (*)())0x06054548)
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0605F458 ((s32 (*)())FN(0x0605F458))
#define f_0605F4D0 ((s32 (*)())FN(0x0605F4D0))
#define f_0605F588 ((s32 (*)())FN(0x0605F588))
#define f_0605FAC8 ((s32 (*)())FN(0x0605FAC8))
void f_0605E0A0(void);
void f_0605E118(void);
void f_0605E190(void);
int f_0605E214(void);
void f_0605E258(void);
void f_0605E2D0(void);
void f_0605E348(void);
int f_0605E3C4(void);
void f_0605E4AC(void);
int f_0605E5A8(void);
int f_0605E5FC(void);
void f_0605E6C4(void);
void f_0605FA00(uint param_1,short param_2,short param_3);
void f_0605FCEC(int param_1);

ORIG(0x0605E0A0) void f_0605E0A0(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3f,0);
  (*(volatile u32 *)0x06023B04) = 0x968;
  x022_say_keep(0x3f,0x80);
  iVar1 = x022_ask_yes_no(0,0);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x969;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x96a;
  }
  x022_say(0x3f,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E118) void f_0605E118(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x44,0);
  (*(volatile u32 *)0x06023B04) = 0x96f;
  x022_say_keep(0x44,0x80);
  iVar1 = x022_ask_yes_no(0,0);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x970;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x971;
  }
  x022_say(0x44,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E190) void f_0605E190(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x47,0);
  (*(volatile u32 *)0x06023B04) = 0x974;
  x022_say_keep(0x47,0x80);
  iVar1 = x022_ask_yes_no(0,0);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x975;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x976;
  }
  x022_say(0x47,0x80);
  x022_actor_turn_to(0x47,-0x4000);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E214) int f_0605E214(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x49,0);
  (*(volatile u32 *)0x06023B04) = 0x978;
  x022_say(0x49,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E258) void f_0605E258(void)
{
  x002_cutscene_begin();
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  s1st_sound_cmd(0x234);
  f_0605F458(0xe3,0x6060b18);
  f_0605F4D0(0xe3);
  f_0605F588(0xe3,0x10000000,0x10000000);
  x002_flag_set(0x201);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E2D0) void f_0605E2D0(void)
{
  x002_cutscene_begin();
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  s1st_sound_cmd(0x234);
  f_0605F458(0xe4,0x6060b18);
  f_0605F4D0(0xe4);
  f_0605F588(0xe4,0x10000000,0x10000000);
  x002_flag_set(0x202);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E348) void f_0605E348(void)
{
  x002_cutscene_begin();
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  s1st_sound_cmd(0x234);
  f_0605F458(0xe5,0x6060b18);
  f_0605F4D0(0xe5);
  f_0605F588(0xe5,0x10000000,0x10000000);
  x002_flag_set(0x203);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E3C4) int f_0605E3C4(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0605FAC8(1,0x32,0x7aa);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E4AC) void f_0605E4AC(void)
{
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 0) {
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 1) {
      x022_actor_set_pos(0x3d,0x10000000,0x10000000);
      x022_actor_set_pos(0x3e,0x10000000,0x10000000);
      x008_object_clear92(0xc);
    }
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 2) {
      x022_actor_set_pos(0x3f,0x10000000,0x10000000);
      x022_actor_set_pos(0x40,0x10000000,0x10000000);
    }
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 3) {
      x022_actor_set_pos(0x41,0x10000000,0x10000000);
      x022_actor_set_pos(0x42,0x10000000,0x10000000);
      x008_object_clear92(0xd);
    }
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 4) {
      x022_actor_set_pos(0x4a,0x10000000,0x10000000);
      x022_actor_set_pos(0x4b,0x10000000,0x10000000);
    }
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 5) {
      x022_actor_set_pos(0x43,0x10000000,0x10000000);
      x022_actor_set_pos(0x44,0x10000000,0x10000000);
      x022_actor_set_pos(0x45,0x10000000,0x10000000);
      x022_actor_set_pos(0x46,0x10000000,0x10000000);
      x022_actor_set_pos(0x47,0x10000000,0x10000000);
      x022_actor_set_pos(0x48,0x10000000,0x10000000);
      x022_actor_set_pos(0x49,0x10000000,0x10000000);
      x022_actor_set_pos(0x4c,0x10000000,0x10000000);
    }
  }
  return;
}

ORIG(0x0605E5A8) int f_0605E5A8(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(code *)0x2431250)(0x15d,0x6078000);
  s1st_load_wait();
  x033_set_class(0x4a,8, 0x98e, 0x985);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E5FC) int f_0605E5FC(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(code *)0x2431250)(0x15d,0x6078000);
  s1st_load_wait();
  x033_level_to(0x4b,0x6c, 0x9bb, 0x985);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E6C4) void f_0605E6C4(void)
{
  short sVar1;
  undefined1 *puVar2;
  char cVar3;
  char *pcVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  iVar5 = 0;
  puVar2 = (undefined1 *)0x6060b80;
  do {
    *puVar2 = 0;
    iVar5 = iVar5 + 1;
    puVar2 = puVar2 + 1;
  } while (iVar5 < 0x10);
  switch(*(undefined2 *)((*(volatile u32 *)0x0602A054) + 0x12)) {
  case 1:
    puVar2 = (undefined1 *)0x6060b84;
    break;
  case 2:
    puVar2 = (undefined1 *)0x6060b88;
    break;
  case 3:
    puVar2 = (undefined1 *)0x6060b8c;
    break;
  case 4:
    (*(volatile u8 *)0x06060B8D) = 1;
    (*(volatile u8 *)0x06060B8E) = 1;
    goto LAB_0605e748;
  case 5:
    (*(volatile u8 *)0x06060B89) = 1;
    (*(volatile u8 *)0x06060B8A) = 1;
    goto LAB_0605e748;
  default:
    iVar5 = 0;
    puVar2 = (undefined1 *)0x6060b80;
    do {
      *puVar2 = 1;
      iVar5 = iVar5 + 1;
      puVar2 = puVar2 + 1;
    } while (iVar5 < 0x10);
    goto LAB_0605e748;
  }
  *puVar2 = 1;
LAB_0605e748:
  (*(volatile s16 *)0x06060B7C) = 4;
  (*(volatile s16 *)0x06060B78) = 4;
  (*(volatile s16 *)0x06060B7E) = -1;
  (*(volatile s16 *)0x06060B7A) = -1;
  iVar5 = 0;
  do {
    iVar7 = 0;
    do {
      iVar6 = iVar5 * 4 + iVar7;
      pcVar4 = (char *)(iVar6 + 0x6060b80);
      if (*pcVar4 == '\0') {
        cVar3 = -0x34;
      }
      else {
        if (iVar7 < (*(volatile s16 *)0x06060B78)) {
          (*(volatile s16 *)0x06060B78) = (short)iVar7;
        }
        if ((short)(*(volatile s16 *)0x06060B7A) < iVar7) {
          (*(volatile s16 *)0x06060B7A) = (short)iVar7;
        }
        if (iVar5 < (*(volatile s16 *)0x06060B7C)) {
          (*(volatile s16 *)0x06060B7C) = (short)iVar5;
        }
        if ((short)(*(volatile s16 *)0x06060B7E) < iVar5) {
          (*(volatile s16 *)0x06060B7E) = (short)iVar5;
        }
        cVar3 = (char)iVar6 * '\x04' + -0x40;
      }
      iVar7 = iVar7 + 1;
      *pcVar4 = cVar3;
    } while (iVar7 < 4);
    iVar5 = iVar5 + 1;
  } while (iVar5 < 4);
  if ((*(volatile s16 *)0x06060B78) == 4) {
    (*(volatile s16 *)0x06060B7C) = 0;
    (*(volatile s16 *)0x06060B78) = 0;
    (*(volatile s16 *)0x06060B7E) = 0x800;
    (*(volatile s16 *)0x06060B7A) = 0x800;
  }
  else {
    (*(volatile s16 *)0x06060B78) = (*(volatile s16 *)0x06060B78) * 0x200;
    (*(volatile s16 *)0x06060B7A) = ((*(volatile s16 *)0x06060B7A) + 1) * 0x200;
    sVar1 = 3 - (*(volatile s16 *)0x06060B7E);
    (*(volatile s16 *)0x06060B7E) = (4 - (*(volatile s16 *)0x06060B7C)) * 0x200;
    (*(volatile s16 *)0x06060B7C) = sVar1 * 0x200;
    s1st_0CE84(0x6060b80);
  }
  return;
}

ORIG(0x0605FA00) void f_0605FA00(uint param_1,short param_2,short param_3)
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
    x003_msg_window(0xa3a,0xa0,0x90,1);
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
    x003_msg_window((int)param_3 + 0xa39,0xa0,0x90,1);
  }
  return;
}

ORIG(0x0605FCEC) void f_0605FCEC(int param_1)
{
  uint uVar1;
  int iVar2;
  
  if (param_1 == -1) {
    uVar1 = s1st_rand16();
    param_1 = *(int *)(uVar1 * 4 +
                       ((int)uVar1 / 3 + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0)) *
                       -0xc + 0x606035c) + 0xa39;
  }
  (*(volatile u32 *)0x06023B04) = param_1;
  x022_say(-1,0x80);
  iVar2 = x002_flag_clear(0x141);
  return;
}

