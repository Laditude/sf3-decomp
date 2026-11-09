/* X1CHUR01.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0606017C ((s32 (*)())FN(0x0606017C))
void f_0605E088(void);
void f_0605E180(void);
void f_0605E20C(void);
void f_0605E298(void);
void f_0605E358(void);
undefined4 f_0605E490(void);

ORIG(0x0605E088) void f_0605E088(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3d,(u8)((int)*(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x100)));
  iVar1 = x022_actor_get(0x3d);
  if (*(short *)(iVar1 + 8) + -0x4000 < 0) {
    iVar1 = x022_actor_get(0x3d);
    iVar1 = 0x4000 - *(short *)(iVar1 + 8);
  }
  else {
    iVar1 = x022_actor_get(0x3d);
    iVar1 = *(short *)(iVar1 + 8) + -0x4000;
  }
  if (iVar1 < 0x2001) {
    f_0606017C(0x3d,0xa08);
  }
  else {
    iVar1 = x002_flag_test(0x382);
    if (iVar1 == 0) {
      iVar1 = x002_flag_test(0x430);
      if (iVar1 == 0) {
        (*(volatile u32 *)0x06023B04) = 0x966;
      }
      else {
        (*(volatile u32 *)0x06023B04) = 0x96c;
      }
    }
    else {
      (*(volatile u32 *)0x06023B04) = 0x971;
    }
    x022_say(0x3d,0x80);
  }
  x022_actor_turn_to(0x3d,0x4000);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E180) void f_0605E180(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x40,0);
  iVar1 = x002_flag_test(0x382);
  if (iVar1 == 0) {
    iVar1 = x002_flag_test(0x430);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x96a;
    }
    else {
      (*(volatile u32 *)0x06023B04) = 0x96f;
    }
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x972;
  }
  x022_say(0x40,0x80);
  x022_actor_turn_to(0x40,-0x4000);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E20C) void f_0605E20C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x41,0);
  iVar1 = x002_flag_test(0x382);
  if (iVar1 == 0) {
    iVar1 = x002_flag_test(0x430);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x96b;
    }
    else {
      (*(volatile u32 *)0x06023B04) = 0x970;
    }
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x973;
  }
  x022_say(0x41,0x80);
  x022_actor_turn_to(0x41,-0x4000);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E298) void f_0605E298(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x430);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x967;
    x022_say(0x3e,0x80);
    x022_wait(10);
    x022_actor_boing(0x3e,1);
    x022_actor_turn_toward(0x3e,0);
    x022_wait(10);
    x022_say(0x3e,0x80);
  }
  else {
    x022_actor_turn_toward(0x3e,0);
    x022_wait(10);
    (*(volatile u32 *)0x06023B04) = 0x96d;
    x022_say(0x3e,0x80);
  }
  x022_wait(10);
  x022_actor_turn_to(0x3e,-0x4000);
  x022_wait(10);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E358) void f_0605E358(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3f,0);
  x022_wait(10);
  iVar1 = x002_flag_test(0x430);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x969;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x96e;
  }
  x022_say(0x3f,0x80);
  x022_wait(10);
  x022_actor_turn_to(0x3f,-0x4000);
  x022_wait(10);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E490) undefined4 f_0605E490(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x382);
  if (iVar1 != 0) {
    x022_actor_set_pos(0x3e,0x10000000,0x10000000);
    x022_actor_set_pos(0x3f,0x10000000,0x10000000);
  }
  return 0;
}

