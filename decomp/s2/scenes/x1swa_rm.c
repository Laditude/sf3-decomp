/* X1SWA_RM.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_0CE84 ((s32 (*)())FN1ST(0x0600CE84))
#define f_0605E338 ((s32 (*)())FN(0x0605E338))
#define f_0605E430 ((s32 (*)())FN(0x0605E430))
#define f_0605E458 ((s32 (*)())FN(0x0605E458))
#define f_0605F880 ((s32 (*)())FN(0x0605F880))
#define f_0605F918 ((s32 (*)())FN(0x0605F918))
#define f_0605F990 ((s32 (*)())FN(0x0605F990))
#define f_0605FCA4 ((s32 (*)())FN(0x0605FCA4))
#define f_060600E0 ((s32 (*)())FN(0x060600E0))
int f_0605E06C(void);
int f_0605E0D0(void);
int f_0605E134(void);
int f_0605E168(void);
undefined4 f_0605E19C(void);
__attribute__((optimize("no-tree-switch-conversion", "no-jump-tables"))) void f_0605E1C4(undefined1 param_1);
void f_0605E56C(void);
void f_0605E5AC(void);
int f_0605E620(void);
int f_0605E690(void);
void f_0605E824(void);
void f_0605E96C(void);
void f_0605EA44(void);
void f_0605EAB4(void);
void f_0605FF60(int param_1,dword param_2);
void f_06060018(uint param_1,short param_2,short param_3);
void f_06060204(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, dword param_5);
int f_06060304(int param_1);

ORIG(0x0605E06C) int f_0605E06C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x41,0x14);
  iVar1 = x002_flag_test(0x489);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x976;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x974;
  }
  x022_say(0x41,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E0D0) int f_0605E0D0(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x42,0x14);
  iVar1 = x002_flag_test(0x489);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x977;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x975;
  }
  x022_say(0x42,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E134) int f_0605E134(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  s1st_sound_cmd(0x20c);
  f_0605E458(7);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E168) int f_0605E168(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  s1st_sound_cmd(0x20c);
  f_0605E458(6);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E19C) undefined4 f_0605E19C(void)
{
  f_0605E56C();
  f_0605E430((s8)((int)(char)*(undefined2 *)((*(volatile u32 *)0x0602A054) + 0x12)));
  return 0;
}

ORIG(0x0605E1C4) __attribute__((optimize("no-tree-switch-conversion", "no-jump-tables"))) void f_0605E1C4(undefined1 param_1)
{
  short sVar1;
  int iVar2;
  int iVar3;
  undefined1 *puVar4;
  char cVar5;
  char *pcVar6;
  int iVar7;
  
  iVar2 = 0;
  puVar4 = (undefined1 *)0x60624cc;
  do {
    *puVar4 = 0;
    iVar2 = iVar2 + 1;
    puVar4 = puVar4 + 1;
  } while (iVar2 < 0x10);
  switch(param_1) {
  case 1:
    puVar4 = (undefined1 *)0x60624cc;
    break;
  case 2:
    puVar4 = (undefined1 *)0x60624ce;
    break;
  case 3:
    puVar4 = (undefined1 *)0x60624d1;
    break;
  case 4:
    puVar4 = (undefined1 *)0x60624d3;
    break;
  case 5:
    puVar4 = (undefined1 *)0x60624d4;
    break;
  case 6:
    puVar4 = (undefined1 *)0x60624d6;
    break;
  case 7:
    puVar4 = (undefined1 *)0x60624d9;
    break;
  default:
    goto switchD_0605e1f2_default;
  }
  *puVar4 = 1;
switchD_0605e1f2_default:
  f_0605E338((s8)param_1);
  (*(volatile s16 *)0x060624C8) = 4;
  (*(volatile s16 *)0x060624C4) = 4;
  (*(volatile s16 *)0x060624CA) = -1;
  (*(volatile s16 *)0x060624C6) = -1;
  iVar2 = 0;
  do {
    iVar7 = 0;
    do {
      iVar3 = iVar2 * 4 + iVar7;
      pcVar6 = (char *)(iVar3 + 0x60624cc);
      if (*pcVar6 == '\0') {
        cVar5 = -0x3c;
      }
      else {
        if (iVar7 < (*(volatile s16 *)0x060624C4)) {
          (*(volatile s16 *)0x060624C4) = (short)iVar7;
        }
        if ((short)(*(volatile s16 *)0x060624C6) < iVar7) {
          (*(volatile s16 *)0x060624C6) = (short)iVar7;
        }
        if (iVar2 < (*(volatile s16 *)0x060624C8)) {
          (*(volatile s16 *)0x060624C8) = (short)iVar2;
        }
        if ((short)(*(volatile s16 *)0x060624CA) < iVar2) {
          (*(volatile s16 *)0x060624CA) = (short)iVar2;
        }
        cVar5 = (char)iVar3 * '\x04' + -0x40;
      }
      iVar7 = iVar7 + 1;
      *pcVar6 = cVar5;
    } while (iVar7 < 4);
    iVar2 = iVar2 + 1;
  } while (iVar2 < 4);
  if ((*(volatile s16 *)0x060624C4) == 4) {
    (*(volatile s16 *)0x060624C8) = 0;
    (*(volatile s16 *)0x060624C4) = 0;
    (*(volatile s16 *)0x060624CA) = 0x800;
    (*(volatile s16 *)0x060624C6) = 0x800;
  }
  else {
    (*(volatile s16 *)0x060624C4) = (*(volatile s16 *)0x060624C4) * 0x200;
    (*(volatile s16 *)0x060624C6) = ((*(volatile s16 *)0x060624C6) + 1) * 0x200;
    sVar1 = 3 - (*(volatile s16 *)0x060624CA);
    (*(volatile s16 *)0x060624CA) = (4 - (*(volatile s16 *)0x060624C8)) * 0x200;
    (*(volatile s16 *)0x060624C8) = sVar1 * 0x200;
    s1st_0CE84(0x60624cc);
  }
  return;
}

ORIG(0x0605E56C) void f_0605E56C(void)
{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 0;
  do {
    iVar2 = f_0605F880(*(undefined4 *)(iVar3 * 4 + 0x60612ec));
    iVar1 = iVar3 * 2;
    iVar3 = iVar3 + 1;
    *(undefined2 *)(iVar1 + 0x6062568) = *(undefined2 *)(iVar2 + 8);
  } while (iVar3 < 3);
  return;
}

ORIG(0x0605E5AC) void f_0605E5AC(void)
{
  int iVar1;
  undefined4 *puVar2;
  int iVar3;
  
  iVar3 = 0;
  do {
    puVar2 = (undefined4 *)(iVar3 * 4 + 0x60612ec);
    iVar1 = f_0605F880(*puVar2);
    *(undefined2 *)(iVar1 + 8) = *(undefined2 *)(iVar3 * 2 + 0x6062568);
    iVar1 = f_0605F880(*puVar2);
    *(undefined1 *)(iVar1 + 0x5c) = 3;
    if (iVar3 < 3) {
      x002_flag_clear(*(int *)(iVar3 * 4 + 0x60612f8));
    }
    iVar3 = iVar3 + 1;
  } while (iVar3 < 3);
  return;
}

ORIG(0x0605E620) int f_0605E620(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x4b,0x14);
  bank_s2_file_load(0x174,0x6078000);
  s1st_load_wait();
  x033_set_class(0x4b,0xc, 0x99b, 0x992);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E690) int f_0605E690(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x4c,0x14);
  bank_s2_file_load(0x174,0x6078000);
  s1st_load_wait();
  x033_level_to(0x4c,0x70, 0x9c8, 0x992);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E824) void f_0605E824(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  f_060600E0(3,500,0xb9b);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E96C) void f_0605E96C(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x202);
  if (iVar1 == 0) {
    x002_cutscene_begin();
    f_0605F918(0x5e,0x60621a0);
    f_0605F990(0x5e);
    iVar1 = f_0605F880(0x5e);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_flag_set(0x202);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605EA44) void f_0605EA44(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x205);
  if (iVar1 == 0) {
    x002_cutscene_begin();
    f_0605F918(0x196,0x6062200);
    f_0605F990(0x196);
    iVar1 = f_0605F880(0x196);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_flag_set(0x205);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605EAB4) void f_0605EAB4(void)
{
  x002_cutscene_begin();
  x022_actor_boing(0x44,1);
  x022_actor_wait_script(0x44);
  (*(volatile u32 *)0x06023B04) = 0x979;
  x022_say(0x44,0x80);
  x022_actor_boing(0x44,1);
  x022_actor_wait_script(0x44);
  x002_cutscene_end();
  return;
}

ORIG(0x0605FF60) void f_0605FF60(int param_1,dword param_2)
{
  uint uVar1;
  int iVar2;
  
  if (param_2 == 0xffffffff) {
    uVar1 = s1st_rand16();
    iVar2 = uVar1 + ((int)uVar1 / 0xc + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0)) *
                    -0xc;
    if (iVar2 < 10) {
      param_2 = iVar2 + 0xa49;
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

ORIG(0x06060018) void f_06060018(uint param_1,short param_2,short param_3)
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
    x003_msg_window(0xa48,0xa0,0x90,1);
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
    x003_msg_window((int)param_3 + 0xa47,0xa0,0x90,1);
  }
  return;
}

ORIG(0x06060204) void f_06060204(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, dword param_5)
{
  uint uVar1;
  int iVar2;
  
  if (param_5 == 0xffffffff) {
    uVar1 = s1st_rand16();
    iVar2 = uVar1 + ((int)uVar1 / 0xb + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0)) *
                    -0xb;
    if (iVar2 < 10) {
      param_5 = iVar2 + 0xa49;
    }
    else {
      param_5 = 0x908;
    }
  }
  (*(volatile u32 *)0x06061678) = 0;
  s1st_task_add(FN(0x0605FD20),0x100);
  (*(volatile u32 *)0x06062274) = param_2;
  (*(volatile u32 *)0x06062278) = param_3;
  (*(volatile u32 *)0x0606227C) = param_4;
  f_0605FCA4(0x6062274);
  s1st_sound_cmd(0x207);
  x022_wait(0xc);
  (*(volatile u32 *)0x06023B04) = param_5;
  x022_say(-1,0x80);
  (*(volatile u32 *)0x06062278) = param_4;
  (*(volatile u32 *)0x0606227C) = param_3;
  f_0605FCA4(0x6062274);
  x002_flag_clear(0x141);
  x022_wait(3);
  s1st_sound_cmd(0x216);
  s1st_task_remove(FN(0x0605FD20));
  return;
}

ORIG(0x06060304) int f_06060304(int param_1)
{
  uint uVar1;
  int iVar2;
  
  if (param_1 == -1) {
    uVar1 = s1st_rand16();
    param_1 = *(int *)(uVar1 * 4 +
                       ((int)uVar1 / 3 + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0)) *
                       -0xc + 0x6062288) + 0xa47;
  }
  (*(volatile u32 *)0x06023B04) = param_1;
  x022_say(-1,0x80);
  iVar2 = x002_flag_clear(0x141);
  return iVar2;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-10: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#undef f_0605E458
void f_0605E458(int param_1);

ORIG(0x0605E458) void f_0605E458(int param_1)
{
  /* funcdiff: --args 0;1;2;3;4 */  /* the room index selects a 16-byte record of the table at 06061098; the grid's -1 reads the file's own literal pool before the table, which the C build rewrites (junk table), so only the real indices 0 to 4 are run */
  short sVar1;
  short sVar2;
  short sVar3;
  undefined2 uVar4;
  undefined2 *puVar5;
  int iVar6;
  
  iVar6 = param_1 * 0x10;
  sVar1 = *(short *)(((u8 *)0x0606109C) + iVar6);
  sVar2 = *(short *)(((u8 *)0x060610A0) + iVar6);
  sVar3 = *(short *)(((u8 *)0x060610A2) + iVar6);
  uVar4 = *(undefined2 *)(((u8 *)0x060610A4) + iVar6);
  (*(volatile u32 *)0x06023AF4) = 0xf;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xf);
  s1st_fade_wait();
  s1st_task_remove(FN(0x0605E3D8));
  f_0605E430((s8)((int)(char)param_1));
  x022_actor_set_pos(0x14,(int)sVar1 << 0x10,(int)sVar2 << 0x10);
  x022_actor_turn_to(0x14,(int)sVar3);
  f_0605E5AC();
  iVar6 = x022_camera_obj();
  *(undefined1 *)(iVar6 + 0x5d) = 0;
  x022_camera_follow(0x14,0);
  puVar5 = (*(s16 *volatile *)0x0603CA80);
  puVar5[1] = uVar4;
  *(*(u16 *volatile *)0x0603CA20) = *puVar5;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(10);
  return;
}

