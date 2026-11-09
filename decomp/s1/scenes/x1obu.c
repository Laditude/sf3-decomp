/* X1OBU.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0605F46C ((s32 (*)())FN(0x0605F46C))
#define f_0605F4E4 ((s32 (*)())FN(0x0605F4E4))
int f_0605E0A0(void);
int f_0605E130(void);
int f_0605E1D0(void);
int f_0605E274(void);
int f_0605E318(void);
int f_0605E3BC(void);
int f_0605E45C(void);
int f_0605E500(void);
void f_0605E5A4(void);
void f_0605E634(void);
undefined4 f_0605E714(void);

ORIG(0x0605E0A0) int f_0605E0A0(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_set_anim(0,1);
  iVar1 = x002_flag_test(0x396);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x982;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x983;
  }
  x022_say(1,0x80);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x2ea0000,0x1db0000);
  x022_actor_wait_move(0);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E130) int f_0605E130(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x002_prefetch_exit(4);
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  f_0605F46C(0x61,0x605f74c);
  s1st_sound_cmd(0x234);
  f_0605F4E4(0x61);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x2800000,0x3410000);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 4;
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E1D0) int f_0605E1D0(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x002_prefetch_exit(5);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  f_0605F46C(0x3f,0x605f74c);
  s1st_sound_cmd(0x234);
  f_0605F4E4(0x3f);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x2210000,0x2e00000);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 5;
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E274) int f_0605E274(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x002_prefetch_exit(6);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
  f_0605F46C(0x5e,0x605f74c);
  s1st_sound_cmd(0x234);
  f_0605F4E4(0x5e);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x3ae0000,0x33e0000);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 6;
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E318) int f_0605E318(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x002_prefetch_exit(7);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  f_0605F46C(0x5c,0x605f74c);
  s1st_sound_cmd(0x234);
  f_0605F4E4(0x5c);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x3820000,0x25c0000);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 7;
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E3BC) int f_0605E3BC(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x002_prefetch_exit(8);
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  f_0605F46C(0x60,0x605f74c);
  s1st_sound_cmd(0x234);
  f_0605F4E4(0x60);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x4af0000,0x3ff0000);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 8;
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E45C) int f_0605E45C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x002_prefetch_exit(6);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
  f_0605F46C(0x5f,0x605f74c);
  s1st_sound_cmd(0x234);
  f_0605F4E4(0x5f);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x48f0000,0x35f0000);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 9;
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E500) int f_0605E500(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x002_prefetch_exit(7);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  f_0605F46C(0x5d,0x605f74c);
  s1st_sound_cmd(0x234);
  f_0605F4E4(0x5d);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x5010000,0x39e0000);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 10;
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E5A4) void f_0605E5A4(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x96e;
  x022_actor_turn_toward(0x45,0);
  x022_wait(10);
  x022_say(0x45,0x80);
  x022_wait(10);
  iVar1 = x022_ask_yes_no(0,0);
  if (iVar1 != 0) {
    (*(volatile u32 *)0x06023B04) = 0x970;
  }
  x022_say(0x45,0x80);
  x022_actor_turn_to(0x45,-0x8000);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E634) void f_0605E634(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x97a;
  x022_actor_turn_toward(0x45,0);
  x022_wait(10);
  x022_say(0x45,0x80);
  x022_wait(10);
  iVar1 = x022_ask_yes_no(0,0);
  if (iVar1 == 0) {
    iVar1 = x002_flag_test(0x555);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x980;
    }
    else {
      iVar1 = x002_flag_test(0x554);
      if (iVar1 == 1) {
        (*(volatile u32 *)0x06023B04) = 0x97d;
      }
    }
  }
  else {
    iVar1 = x002_flag_test(0x555);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x981;
    }
    else {
      iVar1 = x002_flag_test(0x554);
      if (iVar1 == 1) {
        (*(volatile u32 *)0x06023B04) = 0x97e;
      }
      else {
        (*(volatile u32 *)0x06023B04) = 0x97c;
      }
    }
  }
  x022_say(0x45,0x80);
  x022_actor_turn_to(0x45,-0x8000);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E714) undefined4 f_0605E714(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x396);
  if (iVar1 != 0) {
    x022_set_talk(0x605fab4);
    x022_actor_set_pos(0x46,0x10000000,0x10000000);
  }
  return 0;
}

