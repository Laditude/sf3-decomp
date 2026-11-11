/* X1MARY.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0605F404 ((s32 (*)())FN(0x0605F404))
#define f_06060640 ((s32 (*)())FN(0x06060640))
#define f_060606B8 ((s32 (*)())FN(0x060606B8))
void f_0605E104(void);
void f_0605E1A0(void);
void f_0605E23C(void);
void f_0605E2D8(void);
void f_0605E374(void);
void f_0605E410(void);
void f_0605E4AC(void);
void f_0605E548(void);
void f_0605E5E4(void);
void f_0605E680(void);
void f_0605E71C(void);
void f_0605E7B8(void);
void f_0605E86C(void);
void f_0605E904(void);
void f_0605EA78(void);
void f_0605EB4C(void);
void f_0605ECD4(void);
void f_0605ED68(void);
int f_0605EDFC(void);
int f_0605EE68(void);
int f_0605EED4(void);
int f_0605EF40(void);
int f_0605EFAC(void);
int f_0605F018(void);
int f_0605F084(void);
int f_0605F0F0(void);
int f_0605F15C(void);
void f_0605F1C8(void);
void f_0605F248(void);
undefined4 f_0605F2C8(void);
void f_0605F760(void);
void f_0605F840(void);

ORIG(0x0605E104) void f_0605E104(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(1);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xf000;
  f_06060640(0x29e,0x6060b30);
  f_060606B8(0x29e);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x3790000,0x41f0000);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E1A0) void f_0605E1A0(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(2);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  f_06060640(0x29d,0x6060b30);
  f_060606B8(0x29d);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x3a20000,0x1d00000);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E23C) void f_0605E23C(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(3);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
  f_06060640(0x2a7,0x6060b30);
  f_060606B8(0x2a7);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x5af0000,0x33f0000);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 3;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E2D8) void f_0605E2D8(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(4);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x9000;
  f_06060640(0x2a1,0x6060b30);
  f_060606B8(0x2a1);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x55a0000,0x23f0000);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 4;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E374) void f_0605E374(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(5);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x1000;
  f_06060640(0x2a0,0x6060b30);
  f_060606B8(0x2a0);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x55c0000,0x1be0000);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 5;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E410) void f_0605E410(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(6);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x9000;
  f_06060640(0x29f,0x6060b30);
  f_060606B8(0x29f);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x24c0000,0x46d0000);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 6;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E4AC) void f_0605E4AC(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(7);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  f_06060640(0x2a3,0x6060b30);
  f_060606B8(0x2a3);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x4be0000,0x2b00000);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 7;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E548) void f_0605E548(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(8);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  f_06060640(0x2a4,0x6060b30);
  f_060606B8(0x2a4);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x43d0000,0x1ef0000);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 8;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E5E4) void f_0605E5E4(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(9);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  f_06060640(0x2a2,0x6060b30);
  f_060606B8(0x2a2);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x4c50000,0x2320000);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 9;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E680) void f_0605E680(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(10);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
  f_06060640(0x2a6,0x6060b30);
  f_060606B8(0x2a6);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x2500000,0x33e0000);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 10;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E71C) void f_0605E71C(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(0xb);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  f_06060640(0x2a5,0x6060b30);
  f_060606B8(0x2a5);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x2a10000,0x2310000);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xb;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E7B8) void f_0605E7B8(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(0xc);
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  f_06060640(0x31a,0x6060b60);
  f_06060640(0x319,0x6060b30);
  f_060606B8(0x31a);
  f_060606B8(0x319);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x4b00000,0x37f0000);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xc;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E86C) void f_0605E86C(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(0xf);
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  f_06060640(0x3d2,0x6060b30);
  f_060606B8(0x3d2);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x6090000,0x5a20000);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xf;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E904) void f_0605E904(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x52f);
  if (iVar1 == 0) {
    iVar1 = x002_flag_test(0x557);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x969;
      x022_actor_turn_toward(0x40,0);
      x022_say(0x40,0x80);
      x022_wait(10);
      iVar1 = x022_ask_yes_no(0,0);
      if (iVar1 == 0) {
        x022_say(0x40,0x80);
        x022_wait(10);
      }
      else {
        (*(volatile u32 *)0x06023B04) = 0x96b;
        x022_say(0x40,0x80);
        x022_wait(10);
        iVar1 = x022_ask_yes_no(0,0);
        if (iVar1 == 0) {
          x002_flag_set(0x557);
          f_0605F404();
        }
        else {
          x022_say(0x40,0x80);
        }
      }
      x022_actor_turn_to(0x40,-0x8000);
      goto LAB_0605ea18;
    }
    iVar1 = x002_flag_test(0x399);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x983;
    }
    iVar1 = x002_flag_test(0x399);
    if ((iVar1 == 1) && (iVar1 = x002_flag_test(0x52f), iVar1 == 0)) {
      (*(volatile u32 *)0x06023B04) = 0x981;
    }
    iVar1 = x002_flag_test(0x52f);
    if (iVar1 == 1) {
      (*(volatile u32 *)0x06023B04) = 0x985;
    }
    x022_actor_turn_toward(0x40,0);
    x022_wait(10);
  }
  else {
    x022_actor_turn_toward(0x40,0);
    x022_wait(10);
    (*(volatile u32 *)0x06023B04) = 0x985;
  }
  x022_say(0x40,0x80);
  x022_wait(10);
  x022_actor_turn_to(0x40,-0x8000);
  x022_wait(10);
LAB_0605ea18:
  x002_cutscene_end();
  return;
}

ORIG(0x0605EA78) void f_0605EA78(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x557);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x968;
  }
  iVar1 = x002_flag_test(0x557);
  if ((iVar1 == 1) && (iVar1 = x002_flag_test(0x399), iVar1 == 0)) {
    (*(volatile u32 *)0x06023B04) = 0x982;
  }
  iVar1 = x002_flag_test(0x399);
  if ((iVar1 == 1) && (iVar1 = x002_flag_test(0x52f), iVar1 == 0)) {
    (*(volatile u32 *)0x06023B04) = 0x980;
  }
  iVar1 = x002_flag_test(0x52f);
  if (iVar1 != 0) {
    (*(volatile u32 *)0x06023B04) = 0x984;
  }
  x022_actor_turn_toward(0x3f,0);
  x022_wait(10);
  x022_say(0x3f,0x80);
  x022_wait(10);
  x022_actor_turn_to(0x3f,-0x8000);
  x022_wait(10);
  x002_cutscene_end();
  return;
}

ORIG(0x0605EB4C) void f_0605EB4C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x972;
  x022_actor_turn_toward(0x4c,0);
  x022_wait(10);
  x022_say_keep(0x4c,0x80);
  x022_wait(10);
  iVar1 = x022_ask_yes_no(0,0);
  if (iVar1 == 0) {
    x022_say(0x4c,0x80);
    x022_wait(10);
    x022_actor_set_speed(0x4c,0x20000,0x10000);
    x022_actor_set_anim(0x3f,2);
    x022_actor_walk_to(0x3f,0x3d00000,0x4d00000);
    x022_actor_wait_move(0x3f);
    x022_actor_set_anim(0x3f,1);
    x022_actor_turn_to(0x3f,-0x8000);
    iVar1 = x002_flag_test(0x201);
    if (iVar1 == 0) {
      f_06060640(0x3c7,0x6060b60);
      f_06060640(0x3c6,0x6060b30);
      f_060606B8(0x3c7);
      f_060606B8(0x3c6);
      x002_flag_set(0x201);
    }
    x022_actor_set_anim(0x4c,2);
    x022_actor_walk_to(0x4c,0x4100000,0x5500000);
    x022_actor_wait_move(0x4c);
    x022_actor_set_anim(0x4c,1);
    x022_actor_set_pos(0x4c,0x10000000,0x10000000);
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x971;
    x022_say(0x4c,0x80);
    x022_wait(10);
    x022_actor_turn_to(0x4c,-0x8000);
    x022_wait(10);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605ECD4) void f_0605ECD4(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x399);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x966;
  }
  iVar1 = x002_flag_test(0x399);
  if ((iVar1 == 1) && (iVar1 = x002_flag_test(0x52f), iVar1 == 0)) {
    (*(volatile u32 *)0x06023B04) = 0x97e;
  }
  x022_actor_turn_toward(0x3d,0);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_turn_to(0x3d,0);
  x002_cutscene_end();
  return;
}

ORIG(0x0605ED68) void f_0605ED68(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x399);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x967;
  }
  iVar1 = x002_flag_test(0x399);
  if ((iVar1 == 1) && (iVar1 = x002_flag_test(0x52f), iVar1 == 0)) {
    (*(volatile u32 *)0x06023B04) = 0x97f;
  }
  x022_actor_turn_toward(0x3e,0);
  x022_wait(10);
  x022_say(0x3e,0x80);
  x022_wait(10);
  x022_actor_turn_to(0x3e,0);
  x002_cutscene_end();
  return;
}

ORIG(0x0605EDFC) int f_0605EDFC(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x41,0);
  x022_wait(10);
  iVar1 = x002_flag_test(0x52f);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x974;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x986;
  }
  x022_say(0x41,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605EE68) int f_0605EE68(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x42,0);
  x022_wait(10);
  iVar1 = x002_flag_test(0x52f);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x975;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x987;
  }
  x022_say(0x42,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605EED4) int f_0605EED4(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x43,0);
  x022_wait(10);
  iVar1 = x002_flag_test(0x52f);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x976;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x988;
  }
  x022_say(0x43,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605EF40) int f_0605EF40(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x44,0);
  x022_wait(10);
  iVar1 = x002_flag_test(0x52f);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x977;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x989;
  }
  x022_say(0x44,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605EFAC) int f_0605EFAC(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x45,0);
  x022_wait(10);
  iVar1 = x002_flag_test(0x52f);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x978;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x98a;
  }
  x022_say(0x45,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605F018) int f_0605F018(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x46,0);
  x022_wait(10);
  iVar1 = x002_flag_test(0x52f);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x979;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x98b;
  }
  x022_say(0x46,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605F084) int f_0605F084(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x47,0);
  x022_wait(10);
  iVar1 = x002_flag_test(0x52f);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x97a;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x98c;
  }
  x022_say(0x47,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605F0F0) int f_0605F0F0(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x48,0);
  x022_wait(10);
  iVar1 = x002_flag_test(0x52f);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x97b;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x98d;
  }
  x022_say(0x48,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605F15C) int f_0605F15C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x49,0);
  x022_wait(10);
  iVar1 = x002_flag_test(0x52f);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x97c;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x98e;
  }
  x022_say(0x49,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605F1C8) void f_0605F1C8(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x52f);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x98f;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x991;
  }
  x022_actor_turn_toward(0x4d,0);
  x022_wait(10);
  x022_say(0x4d,0x80);
  x022_wait(10);
  x022_actor_turn_to(0x4d,-0x8000);
  x002_cutscene_end();
  return;
}

ORIG(0x0605F248) void f_0605F248(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x52f);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x990;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x992;
  }
  x022_actor_turn_toward(0x4e,0);
  x022_wait(10);
  x022_say(0x4e,0x80);
  x022_wait(10);
  x022_actor_turn_to(0x4e,-0x8000);
  x002_cutscene_end();
  return;
}

ORIG(0x0605F2C8) undefined4 f_0605F2C8(void)
{
  int iVar1;
  dword a1;
  
  x002_cutscene_begin();
  x022_actor_set_pos(1,0x10000000,0x10000000);
  x022_actor_set_pos(0x4b,0x10000000,0x10000000);
  x022_actor_set_pos(0x4c,0x10000000,0x10000000);
  iVar1 = x002_flag_test(0x557);
  if (((iVar1 == 1) && (iVar1 = x002_flag_test(0x558), iVar1 == 0)) &&
     (iVar1 = x002_flag_test(0x562), iVar1 == 0)) {
    x022_actor_set_pos(0x4c,0x4100000,0x4d00000);
    x022_actor_turn_to(0x4c,-0x8000);
    a1 = 0x3f00000;
  }
  else {
    iVar1 = x002_flag_test(0x557);
    if ((iVar1 != 1) || (iVar1 = x002_flag_test(0x562), iVar1 != 1)) {
      iVar1 = x002_flag_test(0x557);
      if ((iVar1 != 1) || (iVar1 = x002_flag_test(0x558), iVar1 != 1)) goto LAB_0605f368;
    }
    a1 = 0x3d00000;
  }
  x022_actor_set_pos(0x3f,a1,0x4d00000);
  x022_actor_set_pos(0x40,0x4300000,0x4d00000);
LAB_0605f368:
  iVar1 = x002_flag_test(0x52f);
  if (iVar1 != 0) {
    x022_actor_set_pos(0x3d,0x10000000,0x10000000);
    x022_actor_set_pos(0x3e,0x10000000,0x10000000);
    x022_actor_set_pos(0x4a,0x10000000,0x10000000);
    x022_actor_set_pos(0x3f,0x3d00000,0x4d00000);
    x022_actor_set_pos(0x40,0x4300000,0x4d00000);
    x022_actor_run_script(0x47,0x6061174);
    x022_actor_run_script(0x48,0x6061138);
  }
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605F760) void f_0605F760(void)
{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = x002_flag_test(0x201);
  if (iVar1 == 0) {
    x002_cutscene_begin();
    f_06060640(0x3c7,0x6060b60);
    f_06060640(0x3c6,0x6060b30);
    f_060606B8(0x3c7);
    f_060606B8(0x3c6);
    x002_flag_set(0x201);
    x022_actor_set_speed(0,0x20000,0x10000);
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x3fb0000,0x5040000);
    iVar1 = x002_flag_test(0x559);
    if ((iVar1 == 1) && (iVar1 = x002_flag_test(0x399), iVar1 == 0)) {
      uVar2 = 0x11;
    }
    else {
      uVar2 = 0xe;
    }
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = uVar2;
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605F840) void f_0605F840(void)
{
  x002_cutscene_begin();
  f_06060640(0x3c4,0x6060b60);
  f_06060640(0x3c5,0x6060b30);
  f_060606B8(0x3c4);
  f_060606B8(0x3c5);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x3fe0000,0xfe0000);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0x10;
  x002_cutscene_end();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#undef f_0605F404
void f_0605F404(void);

ORIG(0x0605F404) void f_0605F404(void)
{
  /* funcdiff: --stub 060701E0=0,060701B0=0,060701A4=0,0607015C=0,06070210=0,060701F8=0,060701BC=0,06070198=0,0607018C=0,0607045C=0,060700E4=0,060700D8=0,06070000=0 --nargs 060701E0=2,060701B0=2,060701A4=3,0607015C=3,06070210=2,060701F8=2,060701BC=1,06070198=1,0607018C=3,0607045C=2,060700E4=2,060700D8=2,06070000=1 */  /* cutscene stubs: the calls' arguments are compared; the waits would run both versions to the step limit at different places */
  int iVar1;
  
  x002_flag_set(0x201);
  x022_actor_set_pos(0x4c,0x4100000,0x5500000);
  x022_actor_set_speed(0x40,0x30000,0x10000);
  x022_actor_set_speed(0x4c,0x20000,0x10000);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_speed(1,0x20000,0x10000);
  x022_actor_set_speed(0x4b,0x20000,0x10000);
  (*(volatile u32 *)0x06023B04) = 0x96d;
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x1000;
  x022_wait(10);
  f_06060640(0x3c7,0x6060b60);
  f_06060640(0x3c6,0x6060b30);
  f_060606B8(0x3c7);
  f_060606B8(0x3c6);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x4100000,0x4b00000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x022_actor_set_pos(1,0x4100000,0x4b00000);
  x022_actor_set_pos(0x4b,0x4100000,0x4b00000);
  x022_actor_set_anim(1,2);
  x022_actor_walk_to(1,0x3f00000,0x4900000);
  x022_actor_set_anim(0x4b,2);
  x022_actor_walk_to(0x4b,0x4300000,0x4900000);
  x022_actor_wait_move(0x4b);
  x022_actor_set_anim(0x4b,1);
  x022_actor_turn_to(0,0);
  x022_actor_turn_to(1,0);
  x022_actor_set_anim(1,1);
  x022_actor_turn_to(0x4b,0);
  x022_wait(10);
  x022_actor_boing(0x3f,2);
  x022_actor_boing(0x40,2);
  x022_wait(10);
  x022_actor_turn_to(0x3f,0);
  x022_actor_turn_to(0x40,0);
  x022_wait(10);
  x022_actor_set_anim(0x4c,2);
  x022_actor_walk_to(0x4c,0x4100000,0x4f00000);
  x022_actor_wait_move(0x4c);
  x022_actor_set_anim(0x4c,1);
  x022_actor_set_anim(0x40,4);
  x022_actor_wait_anim(0x40);
  x022_actor_set_anim(0x40,2);
  x022_actor_walk_to(0x40,0x4300000,0x4d00000);
  x022_actor_wait_move(0x40);
  x022_actor_set_anim(0x40,1);
  x022_actor_turn_toward(0x40,0x4c);
  x022_actor_turn_toward(0x3f,0x4c);
  x022_wait(10);
  x022_actor_set_anim(0x4c,2);
  x022_actor_walk_to(0x4c,0x4100000,0x4d00000);
  x022_actor_wait_move(0x4c);
  x022_actor_set_anim(0x4c,1);
  x022_actor_turn_to(0x3f,-0x8000);
  x022_actor_turn_to(0x40,-0x8000);
  x022_wait(10);
  x022_actor_set_anim(0x4c,3);
  x022_actor_wait_anim(0x4c);
  x022_say(0x4c,0x80);
  x022_wait(10);
  x022_say(0x4c,0x80);
  x022_wait(10);
  x022_say(0x4c,0x80);
  x022_wait(10);
  x022_say_keep(1,0x80);
  x022_wait(10);
  iVar1 = x022_ask_yes_no(0,0);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x973;
    x022_say(0x4c,0x80);
    x022_wait(10);
    x022_actor_set_anim(0x3f,2);
    x022_actor_walk_to(0x3f,0x3d00000,0x4d00000);
    x022_actor_wait_move(0x3f);
    x022_actor_set_anim(0x3f,1);
    x022_actor_turn_to(0x3f,-0x8000);
    x022_actor_set_anim(0x4c,2);
    x022_actor_walk_to(0x4c,0x4100000,0x5500000);
    x022_actor_wait_move(0x4c);
    x022_actor_set_anim(0x4c,1);
    x022_actor_set_pos(0x4c,0x10000000,0x10000000);
  }
  else {
    x022_say(0x4c,0x80);
    x022_wait(10);
  }
  x022_actor_set_anim(1,2);
  x022_actor_walk_to(1,0x4100000,0x4b00000);
  x022_actor_set_anim(0x4b,2);
  x022_actor_walk_to(0x4b,0x4100000,0x4b00000);
  x022_actor_wait_move(0x4b);
  x022_actor_set_anim(0x4b,1);
  x022_actor_set_pos(0x4b,0x10000000,0x10000000);
  x022_actor_set_pos(1,0x10000000,0x10000000);
  return;
}

