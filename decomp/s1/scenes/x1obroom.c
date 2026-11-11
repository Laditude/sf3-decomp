/* X1OBROOM.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_0CE84 ((s32 (*)())FN1ST(0x0600CE84))
#define f_0605E46C ((s32 (*)())FN(0x0605E46C))
#define f_0605F208 ((s32 (*)())FN(0x0605F208))
#define f_0605F280 ((s32 (*)())FN(0x0605F280))
#define f_0605F338 ((s32 (*)())FN(0x0605F338))
#define f_0605F9C0 ((s32 (*)())FN(0x0605F9C0))
int f_0605E0F0(void);
int f_0605E174(void);
int f_0605E1A0(void);
int f_0605E1CC(void);
int f_0605E1F8(void);
int f_0605E224(void);
int f_0605E2A0(void);
void f_0605E2F4(void);
undefined4 f_0605E360(void);
void f_0605E3AC(void);
void f_0605E4D8(void);
undefined4 f_0605E644(void);
void f_0605F8F8(uint param_1,short param_2,short param_3);
void f_0605FBE4(int param_1);

ORIG(0x0605E0F0) int f_0605E0F0(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0605F9C0(3,0x5dc,0x7ac);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E174) int f_0605E174(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0605FBE4(0x980);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E1A0) int f_0605E1A0(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0605FBE4(0x97d);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E1CC) int f_0605E1CC(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0605FBE4(0x97e);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E1F8) int f_0605E1F8(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0605FBE4(0x97f);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E224) int f_0605E224(void)
{
  int iVar1;
  int iVar2;
  
  iVar1 = x002_flag_test(0x396);
  iVar2 = 0;
  if (iVar1 != 0) {
    x002_cutscene_begin();
    x022_actor_turn_toward(0x45,0);
    x022_wait(10);
    (*(code *)0x2431250)(0x15d,0x6078000);
    s1st_load_wait();
    x033_set_class(0x45,10, 0x98a, 0x981);
    iVar2 = x002_cutscene_end();
  }
  return iVar2;
}

ORIG(0x0605E2A0) int f_0605E2A0(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(code *)0x2431250)(0x15d,0x6078000);
  s1st_load_wait();
  x033_level_to(0x3e,0x6e, 0x9b7, 0x981);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E2F4) void f_0605E2F4(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x201);
  if (iVar1 == 0) {
    x002_cutscene_begin();
    f_0605F208(0x184,0x605fc7c);
    s1st_sound_cmd(0x234);
    f_0605F280(0x184);
    x002_flag_set(0x201);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E360) undefined4 f_0605E360(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x396);
  if (iVar1 == 0) {
    x022_actor_set_pos(0x45,0x10000000,0x10000000);
  }
  else {
    x022_set_talk(0x605ffbc);
  }
  f_0605E3AC();
  return 0;
}

ORIG(0x0605E3AC) void f_0605E3AC(void)
{
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 0) {
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 1) {
      x022_actor_set_pos(0x3f,0x10000000,0x10000000);
      x022_actor_set_pos(0x40,0x10000000,0x10000000);
    }
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 2) {
      x022_actor_set_pos(0x41,0x10000000,0x10000000);
      x022_actor_set_pos(0x42,0x10000000,0x10000000);
    }
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 4) {
      x022_actor_set_pos(0x43,0x10000000,0x10000000);
      x022_actor_set_pos(0x44,0x10000000,0x10000000);
    }
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 5) {
      x022_actor_set_pos(0x3d,0x10000000,0x10000000);
      x022_actor_set_pos(0x45,0x10000000,0x10000000);
      f_0605F338(0x184,0x10000000,0x10000000);
    }
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 6) {
      x022_actor_set_pos(0x3e,0x10000000,0x10000000);
    }
  }
  return;
}

ORIG(0x0605E4D8) void f_0605E4D8(void)
{
  undefined4 pipe_r0;
  undefined1 *puVar1;
  int iVar2;
  
  (*(volatile u16 *)0x060609C0) = 0;
  (*(volatile u16 *)0x060609C4) = 0;
  (*(volatile u16 *)0x060609C6) = 0x800;
  (*(volatile u16 *)0x060609C2) = 0x800;
  iVar2 = 0;
  puVar1 = (undefined1 *)0x60609c8;
  do {
    *puVar1 = 0xfc;
    iVar2 = iVar2 + 1;
    puVar1 = puVar1 + 1;
  } while (iVar2 < 0x10);
  switch(*(undefined2 *)((*(volatile u32 *)0x0602A054) + 0x12)) {
  case 1:
    (*(volatile u8 *)0x060609C8) = 0xc0;
    (*(volatile u16 *)0x060609C2) = 0x1ff;
    (*(volatile u16 *)0x060609C0) = 0;
    goto LAB_0605e532;
  case 2:
    (*(volatile u8 *)0x060609C9) = 0xc4;
    (*(volatile u16 *)0x060609C0) = 0x200;
    (*(volatile u16 *)0x060609C2) = 0x3ff;
LAB_0605e532:
    (*(volatile u16 *)0x060609C4) = 0x600;
    (*(volatile u16 *)0x060609C6) = 0x7ff;
    goto LAB_0605e590;
  case 3:
    (*(volatile u16 *)0x060609C0) = 0x400;
    (*(volatile u16 *)0x060609C2) = 0x5ff;
    (*(volatile u8 *)0x060609CE) = 0xd8;
    break;
  case 4:
    (*(volatile u8 *)0x060609D0) = 0xe0;
    (*(volatile u8 *)0x060609D4) = 0xf0;
    (*(volatile u16 *)0x060609C0) = 0;
    (*(volatile u16 *)0x060609C2) = 0x1ff;
    (*(volatile u16 *)0x060609C6) = 0x3ff;
    (*(volatile u16 *)0x060609C4) = 0;
    goto LAB_0605e590;
  case 5:
    (*(volatile u8 *)0x060609CC) = 0xd0;
    (*(volatile u16 *)0x060609C2) = 0x1ff;
    (*(volatile u16 *)0x060609C0) = 0;
    break;
  case 6:
    (*(volatile u8 *)0x060609CD) = 0xd4;
    (*(volatile u16 *)0x060609C0) = 0x200;
    (*(volatile u16 *)0x060609C2) = 0x3ff;
    break;
  default:
    iVar2 = 0;
    puVar1 = (undefined1 *)0x60609c8;
    do {
      *puVar1 = 0xcc;
      iVar2 = iVar2 + 1;
      puVar1 = puVar1 + 1;
    } while (iVar2 < 0x10);
    goto LAB_0605e590;
  }
  (*(volatile u16 *)0x060609C4) = 0x400;
  (*(volatile u16 *)0x060609C6) = 0x5ff;
LAB_0605e590:
  pipe_r0 = ((s32 (*)())s1st_0CE84)(0x60609c8);
  return;
}

ORIG(0x0605E644) undefined4 f_0605E644(void)
{
  f_0605E46C();
  f_0605E4D8();
  s1st_task_add(FN(0x0605F068),0x100);
  s1st_task_add(FN(0x0605E5EC),0x100);
  return 0;
}

ORIG(0x0605F8F8) void f_0605F8F8(uint param_1,short param_2,short param_3)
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

ORIG(0x0605FBE4) void f_0605FBE4(int param_1)
{
  uint uVar1;
  int iVar2;
  
  if (param_1 == -1) {
    uVar1 = s1st_rand16();
    param_1 = *(int *)(uVar1 * 4 +
                       ((int)uVar1 / 3 + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0)) *
                       -0xc + 0x60609b4) + 0xa35;
  }
  (*(volatile u32 *)0x06023B04) = param_1;
  x022_say(-1,0x80);
  iVar2 = x002_flag_clear(0x141);
  return;
}

