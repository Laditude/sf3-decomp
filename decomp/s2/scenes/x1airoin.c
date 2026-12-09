/* X1AIROIN.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#include "rogan_joins.h"    /* OPT_ROGAN_JOINS: ROGAN_ABSENT (the joined flag hides him as flag 0x518 clear does) */

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_0CE84 ((s32 (*)())FN1ST(0x0600CE84))
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define f_0605F530 ((s32 (*)())FN(0x0605F530))
#define f_060602C4 ((s32 (*)())FN(0x060602C4))
#define f_0606035C ((s32 (*)())FN(0x0606035C))
#define f_060603D4 ((s32 (*)())FN(0x060603D4))
#define f_060606E8 ((s32 (*)())FN(0x060606E8))
#define f_06061820 ((s32 (*)())FN(0x06061820))
int f_0605E06C(void);
int f_0605E0FC(void);
void f_0605E18C(void);
void f_0605E1DC(void);
void f_0605E408(void);
undefined4 f_0605E668(void);
void f_0605E6F0(void);
void f_0605E7B8(void);
void f_0605E83C(void);
void f_0605E8C0(void);
void f_0605E944(void);
void f_0605E9C8(void);
void f_0605EA4C(void);
void f_0605EAD0(void);
void f_0605EB54(void);
void f_0605ECD4(void);
void f_0605EE54(void);
void f_0605EFD8(void);
undefined4 f_0605F15C(void);
void f_0605F1A4(undefined1 param_1);
void f_0605F330(char param_1);
void f_060616A0(int param_1,dword param_2);
void f_06061758(uint param_1,short param_2,short param_3);
void f_06061944(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, dword param_5);
int f_06061A44(int param_1);

ORIG(0x0605E06C) int f_0605E06C(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x300);
  if (iVar1 == 0) {
    x002_flag_set(0x137);
    x002_cutscene_begin();
    x022_actor_turn_toward(0x4c,0x14);
    bank_s2_file_load(0x174,0x6078000);
    s1st_load_wait();
    x033_set_class(0x4c,0xb, 0x999, 0x990);
    x022_actor_turn_to(0x4c,0x4000);
    iVar1 = x002_cutscene_end();
  }
  return iVar1;
}

ORIG(0x0605E0FC) int f_0605E0FC(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x300);
  if (iVar1 == 1) {
    x002_flag_set(0x137);
    x002_cutscene_begin();
    x022_actor_turn_toward(0x4d,0x14);
    bank_s2_file_load(0x174,0x6078000);
    s1st_load_wait();
    x033_level_to(0x4d,0x6f, 0x9c6, 0x990);
    x022_actor_turn_to(0x4d,-0x4000);
    iVar1 = x002_cutscene_end();
  }
  return iVar1;
}

ORIG(0x0605E18C) void f_0605E18C(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x97b;
  x022_say(-1,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E1DC) void f_0605E1DC(void)
{
  int iVar1;
  short sVar2;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  sVar2 = 0;
  x002_cutscene_begin();
  do {
    s1st_sound_cmd(0x21d);
    x022_wait(10);
    sVar2 = sVar2 + 1;
  } while (sVar2 < 3);
  iVar1 = x002_flag_test(0x300);
  if (iVar1 == 0) {
    x022_camera_move(0x3100000,-1,0x7500000,1);
    x022_camera_yaw_to(0xb40000,0x28);
    x022_camera_wait();
    x022_wait(0x14);
    x022_actor_balloon(0x4c,0);
    s1st_sound_cmd(0x22f);
    x022_actor_hop(0x4c,3);
    x022_wait(10);
    x022_actor_set_speed(0x4c,0x80000,0x40000);
    x022_actor_set_anim(0x4c,2);
    x022_actor_walk_to(0x4c,0x3500000,0x7500000);
    x022_actor_wait_move(0x4c);
    x022_actor_set_anim(0x4c,1);
    f_0606035C(0x1a6,0x6062e04);
    f_060603D4(0x1a6);
    x022_actor_set_anim(0x4c,2);
    x022_actor_walk_to(0x4c,0x3500000,0x7100000);
    x022_actor_wait_move(0x4c);
    x022_actor_set_anim(0x4c,1);
    f_0606035C(0x1a6,0x6062e64);
    f_060603D4(0x1a6);
    iVar1 = x022_actor_get(0x4c);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x022_actor_turn_to(0x4c,0);
    iVar1 = x022_actor_get(0x4d);
    *(undefined1 *)(iVar1 + 0x5c) = 1;
    f_0606035C(0x1a7,0x6062e04);
    f_060603D4(0x1a7);
    x022_actor_set_speed(0x4d,0x80000,0x40000);
    x022_actor_set_anim(0x4d,2);
    x022_actor_walk_to(0x4d,0x2d00000,0x7500000);
    x022_actor_wait_move(0x4d);
    x022_actor_set_anim(0x4d,1);
    f_0606035C(0x1a7,0x6062e64);
    f_060603D4(0x1a7);
    x022_actor_boing(0x4d,2);
    x022_wait(10);
    x022_actor_set_anim(0x4d,2);
    x022_actor_walk_to(0x4d,0x2d00000,0x7900000);
    x022_actor_wait_move(0x4d);
    x022_actor_set_anim(0x4d,1);
    x022_actor_turn_to(0x4d,-0x4000);
    x002_flag_set(0x300);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605E408) void f_0605E408(void)
{
  int iVar1;
  short sVar2;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  sVar2 = 0;
  x002_cutscene_begin();
  do {
    s1st_sound_cmd(0x21d);
    x022_wait(10);
    sVar2 = sVar2 + 1;
  } while (sVar2 < 3);
  iVar1 = x002_flag_test(0x300);
  if (iVar1 == 1) {
    x022_camera_move(0x3100000,-1,0x7500000,1);
    x022_camera_yaw_to(0xb40000,0x28);
    x022_camera_wait();
    x022_wait(0x14);
    x022_actor_balloon(0x4d,0);
    s1st_sound_cmd(0x22f);
    x022_actor_hop(0x4d,3);
    x022_wait(10);
    x022_actor_set_speed(0x4d,0x80000,0x40000);
    x022_actor_set_anim(0x4d,2);
    x022_actor_walk_to(0x4d,0x2d00000,0x7500000);
    x022_actor_wait_move(0x4d);
    x022_actor_set_anim(0x4d,1);
    f_0606035C(0x1a7,0x6062e04);
    f_060603D4(0x1a7);
    x022_actor_set_anim(0x4d,2);
    x022_actor_walk_to(0x4d,0x2d00000,0x7100000);
    x022_actor_wait_move(0x4d);
    x022_actor_set_anim(0x4d,1);
    f_0606035C(0x1a7,0x6062e64);
    f_060603D4(0x1a7);
    iVar1 = x022_actor_get(0x4d);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x022_actor_turn_to(0x4d,0);
    iVar1 = x022_actor_get(0x4c);
    *(undefined1 *)(iVar1 + 0x5c) = 1;
    f_0606035C(0x1a6,0x6062e04);
    f_060603D4(0x1a6);
    x022_actor_set_speed(0x4c,0x80000,0x40000);
    x022_actor_set_anim(0x4c,2);
    x022_actor_walk_to(0x4c,0x3500000,0x7500000);
    x022_actor_wait_move(0x4c);
    x022_actor_set_anim(0x4c,1);
    f_0606035C(0x1a6,0x6062e64);
    f_060603D4(0x1a6);
    x022_actor_boing(0x4c,2);
    x022_wait(10);
    x022_actor_set_anim(0x4c,2);
    x022_actor_walk_to(0x4c,0x3500000,0x7900000);
    x022_actor_wait_move(0x4c);
    x022_actor_set_anim(0x4c,1);
    x022_actor_turn_to(0x4d,0x4000);
    x002_flag_clear(0x300);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605E668) undefined4 f_0605E668(void)
{
  int iVar1;
  undefined4 uVar2;
  dword dVar3;
  
  iVar1 = x002_flag_test(0x412);
  dVar3 = 0x98e;
  if (iVar1 == 0) {
    dVar3 = 0x98d;
  }
  uVar2 = f_06061A44(dVar3);
  return uVar2;
}

ORIG(0x0605E6F0) void f_0605E6F0(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  f_06061820(3,900,0xb99);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E7B8) void f_0605E7B8(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x201);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0606035C(0x1a4,0x6062e34);
    f_060603D4(0x1a4);
    iVar1 = f_060602C4(0x1a4);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_flag_set(0x201);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E83C) void f_0605E83C(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x202);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0606035C(0x1a5,0x6062e34);
    f_060603D4(0x1a5);
    iVar1 = f_060602C4(0x1a5);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_flag_set(0x202);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E8C0) void f_0605E8C0(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x203);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0606035C(0x1a2,0x6062dd4);
    f_060603D4(0x1a2);
    iVar1 = f_060602C4(0x1a2);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_flag_set(0x203);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E944) void f_0605E944(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x204);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0606035C(0x1a3,0x6062dd4);
    f_060603D4(0x1a3);
    iVar1 = f_060602C4(0x1a3);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_flag_set(0x204);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E9C8) void f_0605E9C8(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x205);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0606035C(0x1a1,0x6062dd4);
    f_060603D4(0x1a1);
    iVar1 = f_060602C4(0x1a1);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_flag_set(0x205);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605EA4C) void f_0605EA4C(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x205);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0606035C(0x1a1,0x6062e34);
    f_060603D4(0x1a1);
    iVar1 = f_060602C4(0x1a1);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_flag_set(0x205);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605EAD0) void f_0605EAD0(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x206);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_0606035C(0x19e,0x6062dd4);
    f_060603D4(0x19e);
    iVar1 = f_060602C4(0x19e);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_flag_set(0x206);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605EB54) void f_0605EB54(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  iVar2 = x002_flag_test(0x207);
  if (iVar2 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    (*(s16 *volatile *)0x0603CA80)[1] = 0;
    f_0606035C(0x1a7,0x6062dd4);
    f_060603D4(0x1a7);
    x022_actor_set_speed(0x14,0x20000,0x10000);
    x022_actor_set_anim(0x14,2);
    x022_actor_walk_to(0x14,0x2d00000,0x7100000);
    s1st_sound_cmd(0x20c);
    x022_wait(10);
    (*(volatile u32 *)0x06023AF4) = 0xf;
    s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xf);
    s1st_fade_wait();
    f_0606035C(0x1a7,0x6061b54);
    s1st_task_remove(FN(0x0605F4D8));
    f_0605F530(6);
    x022_actor_set_pos(0x14,0x2500000,0x5d00000);
    x022_actor_turn_to(0x14,-0x8000);
    x022_camera_follow(0x14,0);
    puVar1 = (*(s16 *volatile *)0x0603CA80);
    (*(s16 *volatile *)0x0603CA80)[1] = 0;
    *(*(u16 *volatile *)0x0603CA20) = *puVar1;
    (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605ECD4) void f_0605ECD4(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  iVar2 = x002_flag_test(0x208);
  if (iVar2 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    (*(s16 *volatile *)0x0603CA80)[1] = 0;
    f_0606035C(0x1a6,0x6062dd4);
    f_060603D4(0x1a6);
    x022_actor_set_speed(0x14,0x20000,0x10000);
    x022_actor_set_anim(0x14,2);
    x022_actor_walk_to(0x14,0x3500000,0x7100000);
    s1st_sound_cmd(0x20c);
    x022_wait(10);
    (*(volatile u32 *)0x06023AF4) = 0xf;
    s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xf);
    s1st_fade_wait();
    f_0606035C(0x1a6,0x6061b54);
    s1st_task_remove(FN(0x0605F4D8));
    f_0605F530(6);
    x022_actor_set_pos(0x14,0x2d00000,0x5d00000);
    x022_actor_turn_to(0x14,-0x8000);
    x022_camera_follow(0x14,0);
    puVar1 = (*(s16 *volatile *)0x0603CA80);
    (*(s16 *volatile *)0x0603CA80)[1] = 0;
    *(*(u16 *volatile *)0x0603CA20) = *puVar1;
    (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605EE54) void f_0605EE54(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  iVar2 = x002_flag_test(0x209);
  if (iVar2 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    (*(s16 *volatile *)0x0603CA80)[1] = 0x8000;
    f_0606035C(0x1b4,0x6062dd4);
    f_060603D4(0x1b4);
    x022_actor_set_speed(0x14,0x20000,0x10000);
    x022_actor_set_anim(0x14,2);
    x022_actor_walk_to(0x14,0x2500000,0x6100000);
    s1st_sound_cmd(0x20c);
    x022_wait(10);
    (*(volatile u32 *)0x06023AF4) = 0xf;
    s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xf);
    s1st_fade_wait();
    f_0606035C(0x1b4,0x6061b54);
    s1st_task_remove(FN(0x0605F4D8));
    f_0605F530(4);
    x022_actor_set_pos(0x14,0x2d00000,0x7500000);
    x022_actor_turn_to(0x14,0);
    x022_camera_follow(0x14,0);
    puVar1 = (*(s16 *volatile *)0x0603CA80);
    puVar1[1] = 0x8000;
    *(*(u16 *volatile *)0x0603CA20) = *puVar1;
    (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605EFD8) void f_0605EFD8(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  iVar2 = x002_flag_test(0x20a);
  if (iVar2 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    (*(s16 *volatile *)0x0603CA80)[1] = 0x8000;
    f_0606035C(0x1b5,0x6062dd4);
    f_060603D4(0x1b5);
    x022_actor_set_speed(0x14,0x20000,0x10000);
    x022_actor_set_anim(0x14,2);
    x022_actor_walk_to(0x14,0x2d00000,0x6100000);
    s1st_sound_cmd(0x20c);
    x022_wait(10);
    (*(volatile u32 *)0x06023AF4) = 0xf;
    s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xf);
    s1st_fade_wait();
    f_0606035C(0x1b5,0x6061b54);
    s1st_task_remove(FN(0x0605F4D8));
    f_0605F530(5);
    x022_actor_set_pos(0x14,0x3500000,0x7500000);
    x022_actor_turn_to(0x14,0);
    x022_camera_follow(0x14,0);
    puVar1 = (*(s16 *volatile *)0x0603CA80);
    puVar1[1] = 0x8000;
    *(*(u16 *volatile *)0x0603CA20) = *puVar1;
    (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605F15C) undefined4 f_0605F15C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0605F530((int)(char)*(undefined2 *)((*(volatile u32 *)0x0602A054) + 0x12));
  iVar1 = x022_actor_get(0x47);
  *(byte *)(iVar1 + 0x61) = *(byte *)(iVar1 + 0x61) | 4;
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605F1A4) void f_0605F1A4(undefined1 param_1)
{
  short sVar1;
  int iVar2;
  int iVar3;
  undefined1 *puVar4;
  char cVar5;
  char *pcVar6;
  undefined4 uVar7;
  int iVar8;
  
  iVar2 = 0;
  puVar4 = (undefined1 *)0x6063100;
  do {
    *puVar4 = 0;
    iVar2 = iVar2 + 1;
    puVar4 = puVar4 + 1;
  } while (iVar2 < 0x10);
  switch(param_1) {
  case 3:
    (*(volatile u8 *)0x0606310C) = 1;
    uVar7 = 3;
    break;
  case 4:
  case 5:
    (*(volatile u8 *)0x06063101) = 1;
    (*(volatile u8 *)0x06063102) = 1;
    uVar7 = 4;
    break;
  case 6:
    (*(volatile u8 *)0x06063105) = 1;
    uVar7 = 6;
    break;
  case 7:
    (*(volatile u8 *)0x06063104) = 1;
    uVar7 = 7;
    break;
  case 8:
    (*(volatile u8 *)0x06063100) = 1;
    uVar7 = 8;
    break;
  case 9:
  case 10:
    (*(volatile u8 *)0x06063108) = 1;
    uVar7 = 9;
    break;
  default:
    goto switchD_0605f1d0_default;
  }
  f_0605F330(uVar7);
switchD_0605f1d0_default:
  (*(volatile s16 *)0x060630FC) = 4;
  (*(volatile s16 *)0x060630F8) = 4;
  (*(volatile s16 *)0x060630FE) = -1;
  (*(volatile s16 *)0x060630FA) = -1;
  iVar2 = 0;
  do {
    iVar8 = 0;
    do {
      iVar3 = iVar2 * 4 + iVar8;
      pcVar6 = (char *)(iVar3 + 0x6063100);
      if (*pcVar6 == '\0') {
        cVar5 = -0x24;
      }
      else {
        if (iVar8 < (*(volatile s16 *)0x060630F8)) {
          (*(volatile s16 *)0x060630F8) = (short)iVar8;
        }
        if ((short)(*(volatile s16 *)0x060630FA) < iVar8) {
          (*(volatile s16 *)0x060630FA) = (short)iVar8;
        }
        if (iVar2 < (*(volatile s16 *)0x060630FC)) {
          (*(volatile s16 *)0x060630FC) = (short)iVar2;
        }
        if ((short)(*(volatile s16 *)0x060630FE) < iVar2) {
          (*(volatile s16 *)0x060630FE) = (short)iVar2;
        }
        cVar5 = (char)iVar3 * '\x04' + -0x40;
      }
      iVar8 = iVar8 + 1;
      *pcVar6 = cVar5;
    } while (iVar8 < 4);
    iVar2 = iVar2 + 1;
  } while (iVar2 < 4);
  if ((*(volatile s16 *)0x060630F8) == 4) {
    (*(volatile s16 *)0x060630FC) = 0;
    (*(volatile s16 *)0x060630F8) = 0;
    (*(volatile s16 *)0x060630FE) = 0x800;
    (*(volatile s16 *)0x060630FA) = 0x800;
  }
  else {
    (*(volatile s16 *)0x060630F8) = (*(volatile s16 *)0x060630F8) * 0x200;
    (*(volatile s16 *)0x060630FA) = ((*(volatile s16 *)0x060630FA) + 1) * 0x200;
    sVar1 = 3 - (*(volatile s16 *)0x060630FE);
    (*(volatile s16 *)0x060630FE) = (4 - (*(volatile s16 *)0x060630FC)) * 0x200;
    (*(volatile s16 *)0x060630FC) = sVar1 * 0x200;
    s1st_0CE84(0x6063100);
  }
  return;
}

ORIG(0x0605F330) void f_0605F330(char param_1)
{
  s32 extraout_r0;
  int iVar1;
  int pipe_r0;
  int extraout_r0_00;
  dword a1;
  int iVar2;
  int *piVar3;
  
  iVar2 = 0;
  do {
    iVar1 = x022_actor_get(*(int *)(iVar2 * 4 + 0x60620e4));
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar2 = (int)(short)((short)iVar2 + 1);
  } while (iVar2 < 0x11);
  if ((int)param_1 - 3U < 8) {
    switch(param_1) {
    case '\x03':
      iVar2 = 10;
      do {
        iVar1 = x022_actor_get(*(int *)(iVar2 * 4 + 0x60620e4));
        *(undefined1 *)(iVar1 + 0x5c) = 1;
        iVar2 = (int)(short)((short)iVar2 + 1);
      } while (iVar2 < 0xf);
      iVar1 = x002_flag_test(0x518);
      ROGAN_ABSENT(iVar1);
      if (iVar1 == 0) {
        pipe_r0 = ((s32 (*)())x022_actor_set_pos)(0x4b,0x10000000,0x10000000);
        return;
      }
      break;
    default:
      iVar2 = x002_flag_test(0x300);
      if (iVar2 == 0) {
        piVar3 = &(*(volatile u32 *)0x06062124);
        iVar2 = x022_actor_get((*(volatile u32 *)0x06062120));
        *(undefined1 *)(iVar2 + 0x5c) = 1;
        iVar2 = x022_actor_get((*(volatile u32 *)0x06062124));
        a1 = 0x2d00000;
        *(undefined1 *)(iVar2 + 0x5c) = 0;
      }
      else {
        iVar2 = x022_actor_get((*(volatile u32 *)0x06062124));
        *(undefined1 *)(iVar2 + 0x5c) = 1;
        piVar3 = &(*(volatile u32 *)0x06062120);
        iVar2 = x022_actor_get((*(volatile u32 *)0x06062120));
        *(undefined1 *)(iVar2 + 0x5c) = 0;
        a1 = 0x3500000;
      }
      extraout_r0 = x022_actor_set_pos(*piVar3,a1,0x7100000);
      x022_actor_turn_to(*piVar3,0);
      return;
    case '\x06':
      break;
    case '\a':
      iVar2 = 4;
      do {
        iVar1 = x022_actor_get(*(int *)(iVar2 * 4 + 0x60620e4));
        *(undefined1 *)(iVar1 + 0x5c) = 1;
        iVar2 = (int)(short)((short)iVar2 + 1);
      } while (iVar2 < 8);
      return;
    case '\b':
      iVar2 = 0;
      do {
        iVar1 = x022_actor_get(*(int *)(iVar2 * 4 + 0x60620e4));
        *(undefined1 *)(iVar1 + 0x5c) = 1;
        iVar2 = (int)(short)((short)iVar2 + 1);
      } while (iVar2 < 4);
      return;
    case '\t':
    case '\n':
      iVar2 = x022_actor_get((*(volatile u32 *)0x06062104));
      *(undefined1 *)(iVar2 + 0x5c) = 1;
      iVar1 = x022_actor_get((*(volatile u32 *)0x06062108));
      *(undefined1 *)(iVar1 + 0x5c) = 1;
    }
  }
  return;
}

ORIG(0x060616A0) void f_060616A0(int param_1,dword param_2)
{
  uint uVar1;
  int iVar2;
  
  if (param_2 == 0xffffffff) {
    uVar1 = s1st_rand16();
    iVar2 = uVar1 + ((int)uVar1 / 0xc + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0)) *
                    -0xc;
    if (iVar2 < 10) {
      param_2 = iVar2 + 0xa47;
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

ORIG(0x06061758) void f_06061758(uint param_1,short param_2,short param_3)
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
    x003_msg_window(0xa46,0xa0,0x90,1);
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
    x003_msg_window((int)param_3 + 0xa45,0xa0,0x90,1);
  }
  return;
}

ORIG(0x06061944) void f_06061944(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, dword param_5)
{
  uint uVar1;
  int iVar2;
  
  if (param_5 == 0xffffffff) {
    uVar1 = s1st_rand16();
    iVar2 = uVar1 + ((int)uVar1 / 0xb + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0)) *
                    -0xb;
    if (iVar2 < 10) {
      param_5 = iVar2 + 0xa47;
    }
    else {
      param_5 = 0x908;
    }
  }
  (*(volatile u32 *)0x060622AC) = 0;
  s1st_task_add(FN(0x06060764),0x100);
  (*(volatile u32 *)0x060630D8) = param_2;
  (*(volatile u32 *)0x060630DC) = param_3;
  (*(volatile u32 *)0x060630E0) = param_4;
  f_060606E8(0x60630d8);
  s1st_sound_cmd(0x207);
  x022_wait(0xc);
  (*(volatile u32 *)0x06023B04) = param_5;
  x022_say(-1,0x80);
  (*(volatile u32 *)0x060630DC) = param_4;
  (*(volatile u32 *)0x060630E0) = param_3;
  f_060606E8(0x60630d8);
  x002_flag_clear(0x141);
  x022_wait(3);
  s1st_sound_cmd(0x216);
  s1st_task_remove(FN(0x06060764));
  return;
}

ORIG(0x06061A44) int f_06061A44(int param_1)
{
  uint uVar1;
  int iVar2;
  
  if (param_1 == -1) {
    uVar1 = s1st_rand16();
    param_1 = *(int *)(uVar1 * 4 +
                       ((int)uVar1 / 3 + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0)) *
                       -0xc + 0x60630ec) + 0xa45;
  }
  (*(volatile u32 *)0x06023B04) = param_1;
  x022_say(-1,0x80);
  iVar2 = x002_flag_clear(0x141);
  return iVar2;
}

