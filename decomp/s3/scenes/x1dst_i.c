/* X1DST_I.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0605FE74 ((s32 (*)())FN(0x0605FE74))
#define f_0605FF0C ((s32 (*)())FN(0x0605FF0C))
#define f_0605FF84 ((s32 (*)())FN(0x0605FF84))
#define f_06060740 ((s32 (*)())FN(0x06060740))
#define f_06060964 ((s32 (*)())FN(0x06060964))
#define f_06060C68 ((s32 (*)())FN(0x06060C68))
#define f_06060DA4 ((s32 (*)())FN(0x06060DA4))
#define f_06060DF8 ((s32 (*)())FN(0x06060DF8))
void f_0605E06C(void);
void f_0605E0EC(void);
void f_0605E174(void);
void f_0605E2E8(void);
undefined4 f_0605E39C(void);
undefined4 f_0605E5B4(void);
undefined4 f_0605E5F8(void);
undefined4 f_0605E628(void);
undefined4 f_0605E65C(void);
undefined4 f_0605E674(void);
undefined4 f_0605E68C(void);
void f_0605E6A4(undefined4 param_1,undefined4 param_2);
void f_0605EBD4(void);
void f_0605ED24(void);
void f_0605EE88(void);

ORIG(0x0605E06C) void f_0605E06C(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x40,7);
  (*(volatile u32 *)0x06023B04) = 0x969;
  x022_say_keep(0x40,0x80);
  iVar1 = x022_ask_yes_no(7,0);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x96a;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x96b;
  }
  x022_say(0x40,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E0EC) void f_0605E0EC(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x971;
  x022_actor_boing(0x46,2);
  x022_actor_wait_script(0x46);
  x022_say_keep(0x46,0x80);
  iVar1 = x022_ask_yes_no(7,0);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x972;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x973;
  }
  x022_say(0x46,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E174) void f_0605E174(void)
{
  int iVar1;
  code *pcVar2;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x48,7);
  iVar1 = x002_flag_test(0x3d4);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x975;
    x022_say_keep(0x48,0x80);
    iVar1 = x022_ask_yes_no(7,0);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x976;
    }
    else {
      (*(volatile u32 *)0x06023B04) = 0x977;
    }
    pcVar2 = (code *)0x60700e4;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x975;
    pcVar2 = (code *)0x60700d8;
  }
  (*pcVar2)(0x48,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E2E8) void f_0605E2E8(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x43,7);
  iVar1 = x002_flag_test(0xc18);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x98c;
    x022_say(0x43,0x80);
    iVar1 = x022_give_item_force(0x5e,0);
    if (iVar1 == -1) {
      (*(volatile u32 *)0x06023B04) = 0x991;
      x022_say(0x43,0x80);
      goto LAB_0605e356;
    }
    x002_flag_set(0xc18);
  }
  (*(volatile u32 *)0x06023B04) = 0x98e;
  x022_say(0x43,0x80);
LAB_0605e356:
  x002_cutscene_end();
  return;
}

ORIG(0x0605E39C) undefined4 f_0605E39C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  s1st_task_add(FN(0x0605EE20),0x100);
  f_06060DA4();
  f_0605EE88();
  iVar1 = x002_flag_test(0x3d4);
  if (iVar1 == 0) {
    f_06060C68((int)(char)*(undefined2 *)((*(volatile u32 *)0x0602A054) + 0x12));
    iVar1 = x022_actor_get(0x46);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
    iVar1 = x022_actor_get(0x46);
    *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
    iVar1 = x022_actor_get(0x54);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
    iVar1 = x022_actor_get(0x54);
    *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
  }
  else {
    x022_cutscene_start(0x6062a50);
    x022_set_talk(0x60630c4);
    f_06060C68((int)(char)*(undefined2 *)((*(volatile u32 *)0x0602A054) + 0x12));
  }
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E5B4) undefined4 f_0605E5B4(void)
{
  undefined4 uVar1;
  
  uVar1 = f_06060740(2,300,0xf8b);
  return uVar1;
}

ORIG(0x0605E5F8) undefined4 f_0605E5F8(void)
{
  undefined4 uVar1;
  
  uVar1 = f_06060740(5,200,0xf8c);
  return uVar1;
}

ORIG(0x0605E628) undefined4 f_0605E628(void)
{
  undefined4 uVar1;
  
  uVar1 = f_06060740(7,500,0xf8d);
  return uVar1;
}

ORIG(0x0605E65C) undefined4 f_0605E65C(void)
{
  undefined4 uVar1;
  
  uVar1 = f_06060964(0x9a2);
  return uVar1;
}

ORIG(0x0605E674) undefined4 f_0605E674(void)
{
  undefined4 uVar1;
  
  uVar1 = f_06060964(0x9a3);
  return uVar1;
}

ORIG(0x0605E68C) undefined4 f_0605E68C(void)
{
  undefined4 uVar1;
  
  uVar1 = f_06060964(0x9a4);
  return uVar1;
}

ORIG(0x0605E6A4) void f_0605E6A4(undefined4 param_1,undefined4 param_2)
{
  int iVar1;
  
  /* 2026-12-08 (wc1): the original hands its r4 and r5 straight on to f_0605FF0C (0x0605E6A8: mov r4,r8 in the delay slot, r5 untouched; FF0C does mov r5,r8). The draft took one parameter and called it with none, so r5 reached FF0C only while GCC happened to leave it in place (on the PC: garbage). All 14 callers already pass two. */
  f_0605FF0C(param_1,param_2);
  f_0605FF84(param_1);
  iVar1 = f_0605FE74(param_1);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  return;
}

ORIG(0x0605EBD4) void f_0605EBD4(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023AF4) = 0xf;
  s1st_sound_cmd(0x20c);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  s1st_task_remove(FN(0x06060C10));
  f_06060C68(8);
  x022_actor_set_pos(7,0xf00000,0x7d00000);
  x022_actor_turn_to(7,0x4000);
  x022_wait(10);
  f_06060DF8();
  iVar2 = x002_flag_test(0x3d4);
  if (iVar2 == 0) {
    iVar2 = x022_actor_get(0x46);
    *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 2;
    iVar2 = x022_actor_get(0x46);
    *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) | 0x40;
    iVar2 = x022_actor_get(0x54);
    *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 2;
    iVar2 = x022_actor_get(0x54);
    *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) | 0x40;
  }
  x022_camera_follow(7,0);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x2000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  return;
}

ORIG(0x0605ED24) void f_0605ED24(void)
{
  undefined2 *puVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023AF4) = 0xf;
  s1st_sound_cmd(0x20c);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  s1st_task_remove(FN(0x06060C10));
  f_06060C68(7);
  x022_actor_set_pos(7,0x900000,0x5b00000);
  x022_actor_turn_to(7,0x4000);
  x022_wait(10);
  f_06060DF8();
  x022_camera_follow(7,0);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0xe000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  return;
}

ORIG(0x0605EE88) void f_0605EE88(void)
{
  (*(volatile u8 *)0x060B8257) = 0x11;
  (*(volatile u8 *)0x060B8645) = 0x12;
  (*(volatile u8 *)0x060B8264) = 0x13;
  (*(volatile u8 *)0x060B8655) = 0x14;
  (*(volatile u8 *)0x060B8244) = 0x15;
  (*(volatile u8 *)0x060B85E9) = 0x16;
  (*(volatile u8 *)0x060B89C3) = 0x17;
  (*(volatile u8 *)0x060B8103) = 0x31;
  (*(volatile u8 *)0x060B8624) = 0x32;
  (*(volatile u8 *)0x060B88CB) = 0x33;
  (*(volatile u8 *)0x060B8A42) = 0x34;
  (*(volatile u8 *)0x060B81CA) = 0xb1;
  (*(volatile u8 *)0x060B820A) = 0xb1;
  (*(volatile u8 *)0x060B8211) = 0xb2;
  (*(volatile u8 *)0x060B8212) = 0xb2;
  (*(volatile u8 *)0x060B8445) = 0xb3;
  (*(volatile u8 *)0x060B8485) = 0xb3;
  (*(volatile u8 *)0x060B8558) = 0xb4;
  (*(volatile u8 *)0x060B8559) = 0xb4;
  (*(volatile u8 *)0x060B8461) = 0xb5;
  (*(volatile u8 *)0x060B8462) = 0xb5;
  (*(volatile u8 *)0x060B8ACB) = 0xb6;
  (*(volatile u8 *)0x060B8B0B) = 0xb6;
  (*(volatile u8 *)0x060B8D0A) = 0xb7;
  (*(volatile u8 *)0x060B8D0B) = 0xb7;
  (*(volatile u8 *)0x060B8092) = 0xbe;
  (*(volatile u8 *)0x060B80D2) = 0xbe;
  (*(volatile u8 *)0x060B8455) = 0xbd;
  (*(volatile u8 *)0x060B8495) = 0xbd;
  (*(volatile u8 *)0x060B8AC9) = 0xbe;
  (*(volatile u8 *)0x060B8B09) = 0xbe;
  (*(volatile u8 *)0x060B8D8A) = 0xbf;
  (*(volatile u8 *)0x060B8D8B) = 0xbf;
  (*(volatile u8 *)0x060B8164) = 0x81;
  (*(volatile u8 *)0x060B8165) = 0x81;
  (*(volatile u8 *)0x060B8546) = 0x82;
  (*(volatile u8 *)0x060B8547) = 0x82;
  (*(volatile u8 *)0x060B8ECA) = 0x83;
  (*(volatile u8 *)0x060B8ECB) = 0x83;
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
int f_0605E214(void);
int f_0605E284(void);
int f_0605EE20(void);

ORIG(0x0605E214) int f_0605E214(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x47,7);
  iVar1 = x002_flag_test(0x3d4);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x974;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x992;
  }
  x022_say(0x47,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E284) int f_0605E284(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x3d4);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x978;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x994;
  }
  x022_say(0x49,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605EE20) int f_0605EE20(void)
{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = x022_actor_get(7);
  if ((*(int *)(iVar1 + 0xc) - 0x200001U < 0x1fffff) &&
     (*(int *)(iVar1 + 0x14) + 0xfa5fffffU < 0x1fffff)) {
    uVar2 = 0x14;
  }
  else {
    if (0x1ffffe < *(int *)(iVar1 + 0xc) - 0x800001U) {
      return iVar1;
    }
    if (0x1ffffe < *(int *)(iVar1 + 0x14) + 0xf83fffffU) {
      return iVar1;
    }
    uVar2 = 0x15;
  }
  *(*(u32 *volatile *)0x0602A06C) = uVar2;
  return iVar1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605E47C(void);

ORIG(0x0605E47C) void f_0605E47C(void)
{
  int iVar1;
  int a1;
  
  a1 = 0x66;
  iVar1 = x002_flag_test(0x3d4);
  if (iVar1 != 0) {
    a1 = 0x67;
  }
  x002_flag_set(0x137);
  x002_cutscene_begin();
  s1st_file_load(0x1d8,0x6078000);
  x022_actor_turn_toward(0x56,7);
  s1st_load_wait();
  x033_level_to(0x56,a1,0x9db,0x9a5);
  x022_actor_turn_to(0x56,0x4000);
  x002_cutscene_end();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605E6D4(void);

ORIG(0x0605E6D4) void f_0605E6D4(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x201);
  if (iVar1 == 0) {
    x002_flag_set(0x137);
    x002_cutscene_begin();
    ((void (*)(int,int))f_0605E6A4)(0x27,0x60642c8);
    x002_flag_set(0x201);
    x002_cutscene_end();
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605E72C(void);

ORIG(0x0605E72C) void f_0605E72C(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x202);
  if (iVar1 == 0) {
    x002_flag_set(0x137);
    x002_cutscene_begin();
    ((void (*)(int,int))f_0605E6A4)(0x28,0x6064268);
    x002_flag_set(0x202);
    x002_cutscene_end();
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605E784(void);

ORIG(0x0605E784) void f_0605E784(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x203);
  if (iVar1 == 0) {
    x002_flag_set(0x137);
    x002_cutscene_begin();
    ((void (*)(int,int))f_0605E6A4)(0xa8,0x6064268);
    x002_flag_set(0x203);
    x002_cutscene_end();
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605E7E0(void);

ORIG(0x0605E7E0) void f_0605E7E0(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x204);
  if (iVar1 == 0) {
    x002_flag_set(0x137);
    x002_cutscene_begin();
    ((void (*)(int,int))f_0605E6A4)(0xa9,0x60642c8);
    x002_flag_set(0x204);
    x002_cutscene_end();
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605E510(void);

ORIG(0x0605E510) void f_0605E510(void)
{
  int iVar1;
  int a1;
  
  a1 = 2;
  iVar1 = x002_flag_test(0x3d4);
  if (iVar1 != 0) {
    a1 = 3;
  }
  x002_flag_set(0x137);
  x002_cutscene_begin();
  s1st_file_load(0x1d8,0x6078000);
  x022_actor_turn_toward(0x55,7);
  s1st_load_wait();
  x033_set_class(0x55,a1,0x9ae,0x9a5);
  x022_actor_turn_to(0x55,0);
  x002_cutscene_end();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605E83C(void);

ORIG(0x0605E83C) void f_0605E83C(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x205);
  if (iVar1 == 0) {
    x002_flag_set(0x137);
    x002_cutscene_begin();
    ((void (*)(int,int))f_0605E6A4)(0x140,0x60642c8);
    x002_flag_set(0x205);
    x002_cutscene_end();
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605E898(void);

ORIG(0x0605E898) void f_0605E898(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x206);
  if (iVar1 == 0) {
    x002_flag_set(0x137);
    x002_cutscene_begin();
    ((void (*)(int,int))f_0605E6A4)(0x141,0x6064268);
    x002_flag_set(0x206);
    x002_cutscene_end();
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605E8F4(void);

ORIG(0x0605E8F4) void f_0605E8F4(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x207);
  if (iVar1 == 0) {
    x002_flag_set(0x137);
    x002_cutscene_begin();
    ((void (*)(int,int))f_0605E6A4)(0x112,0x60642c8);
    x002_flag_set(0x207);
    x002_cutscene_end();
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605E950(void);

ORIG(0x0605E950) void f_0605E950(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x208);
  if (iVar1 == 0) {
    x002_flag_set(0x137);
    x002_cutscene_begin();
    ((void (*)(int,int))f_0605E6A4)(0xde,0x60642c8);
    x002_flag_set(0x208);
    x002_cutscene_end();
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605E9AC(void);

ORIG(0x0605E9AC) void f_0605E9AC(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x209);
  if (iVar1 == 0) {
    x002_flag_set(0x137);
    x002_cutscene_begin();
    ((void (*)(int,int))f_0605E6A4)(0xdf,0x60642c8);
    x002_flag_set(0x209);
    x002_cutscene_end();
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605EA08(void);

ORIG(0x0605EA08) void f_0605EA08(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x20a);
  if (iVar1 == 0) {
    x002_flag_set(0x137);
    x002_cutscene_begin();
    ((void (*)(int,int))f_0605E6A4)(0x1ab,0x6064268);
    x002_flag_set(0x20a);
    x002_cutscene_end();
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605EA64(void);

ORIG(0x0605EA64) void f_0605EA64(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x20b);
  if (iVar1 == 0) {
    x002_flag_set(0x137);
    x002_cutscene_begin();
    ((void (*)(int,int))f_0605E6A4)(0x1aa,0x6064268);
    x002_flag_set(0x20b);
    x002_cutscene_end();
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605EAC0(void);

ORIG(0x0605EAC0) void f_0605EAC0(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x20c);
  if (iVar1 == 0) {
    x002_flag_set(0x137);
    x002_cutscene_begin();
    ((void (*)(int,int))f_0605E6A4)(0x232,0x60642c8);
    x002_flag_set(0x20c);
    x002_cutscene_end();
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605EB1C(void);

ORIG(0x0605EB1C) void f_0605EB1C(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x20d);
  if (iVar1 == 0) {
    x002_flag_set(0x137);
    x002_cutscene_begin();
    ((void (*)(int,int))f_0605E6A4)(0x231,0x60642c8);
    x002_flag_set(0x20d);
    x002_cutscene_end();
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605EB78(void);

ORIG(0x0605EB78) void f_0605EB78(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x20e);
  if (iVar1 == 0) {
    x002_flag_set(0x137);
    x002_cutscene_begin();
    ((void (*)(int,int))f_0605E6A4)(0x230,0x60642c8);
    x002_flag_set(0x20e);
    x002_cutscene_end();
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605F158 ((s32 (*)())FN(0x0605F158))
#define f_0605FAE0 ((s32 (*)())FN(0x0605FAE0))
#define f_0605FB60 ((s32 (*)())FN(0x0605FB60))
#define f_060601A4 ((s32 (*)())FN(0x060601A4))
#define f_06061028 ((s32 (*)())FN(0x06061028))
undefined4 f_0605EFE8(void);

ORIG(0x0605EFE8) undefined4 f_0605EFE8(void)
{
  undefined4 uVar1;
  
  (*(u32 *volatile *)0x06064888) = (char *)*(*(u32 *volatile *)0x00290000);
  if (((*(*(s8 *volatile *)0x06064888) & 2) == 0) || ((*(*(s8 *volatile *)0x06064888) & 0x80) != 0)) {
    (*(volatile u32 *)0x06064884) = 0x29210c;
    (*(volatile u16 *)0x06064880) = (*(volatile u16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)0x06064884) = 0x60a000c;
    (*(volatile u16 *)0x06064880) = (*(volatile u16 *)0x060A0008);
  }
  f_0605FAE0();
  f_0605FB60(0x6063544);
  f_060601A4((int)(char)*(undefined2 *)(*(int *)((*(char *volatile *)0x06064888) + 0xc) + 0xc));
  f_06061028();
  uVar1 = f_0605F158(2,1,2);
  return uVar1;
}

