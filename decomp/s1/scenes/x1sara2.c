/* X1SARA2.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0605FDA4 ((s32 (*)())FN(0x0605FDA4))
#define f_0605FE1C ((s32 (*)())FN(0x0605FE1C))
#define f_0605FED4 ((s32 (*)())FN(0x0605FED4))
void f_0605E0B8(void);
void f_0605E170(void);
void f_0605E228(void);
void f_0605E2D4(void);
void f_0605E364(void);
int f_0605E3F0(void);
int f_0605E460(void);
int f_0605E4C4(void);
int f_0605E528(void);
int f_0605E58C(void);
int f_0605E604(void);
void f_0605E710(void);
void f_0605E80C(void);
void f_0605EA40(void);
void f_0605EAEC(void);
void f_0605EBA4(void);
void f_0605EC5C(void);
void f_0605ED14(void);
void f_0605EDCC(void);
void f_0605EE88(void);
undefined4 f_0605EF40(void);

ORIG(0x0605E0B8) void f_0605E0B8(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3d,0);
  iVar1 = x002_flag_test(0x382);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x97b;
    x022_say(0x3d,0x80);
    iVar1 = x022_ask_yes_no(0,0);
    x003_windows_close_all();
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x97c;
    }
    else {
      (*(volatile u32 *)0x06023B04) = 0x97d;
    }
    x022_say(0x3d,0x80);
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x99e;
    x022_say(0x3d,0x80);
  }
  x022_actor_turn_to(0x3d,-0x8000);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E170) void f_0605E170(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3f,0);
  iVar1 = x002_flag_test(0x417);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x97f;
    x022_say(0x3f,0x80);
    iVar1 = x022_ask_yes_no(0,0);
    x003_windows_close_all();
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x980;
    }
    else {
      (*(volatile u32 *)0x06023B04) = 0x981;
    }
    x022_say(0x3f,0x80);
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9a0;
    x022_say(0x3f,0x80);
  }
  x022_actor_turn_to(0x3f,-0x2000);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E228) void f_0605E228(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x47,0);
  iVar1 = x002_flag_test(0x417);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x989;
    x022_say(0x47,0x80);
    iVar1 = x022_ask_yes_no(0,0);
    x003_windows_close_all();
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x98a;
    }
    else {
      (*(volatile u32 *)0x06023B04) = 0x98b;
    }
    x022_say(0x47,0x80);
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9a6;
    x022_say(0x47,0x80);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605E2D4) void f_0605E2D4(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x48,0);
  (*(volatile u32 *)0x06023B04) = 0x98c;
  x022_say(0x48,0x80);
  iVar1 = x022_ask_yes_no(0,0);
  x003_windows_close_all();
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x98d;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x98e;
  }
  x022_say(0x48,0x80);
  x022_actor_turn_to(0x48,-0x4000);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E364) void f_0605E364(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x417);
  if (iVar1 == 0) {
    x022_actor_turn_toward(0x4a,0);
    (*(volatile u32 *)0x06023B04) = 0x990;
    x022_say(0x4a,0x80);
    iVar1 = x022_ask_yes_no(0,0);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x991;
    }
    else {
      (*(volatile u32 *)0x06023B04) = 0x992;
    }
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9a7;
  }
  x022_say(0x4a,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E3F0) int f_0605E3F0(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3e,0);
  iVar1 = x002_flag_test(0x417);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x97e;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x99f;
  }
  x022_say(0x3e,0x80);
  x022_actor_turn_to(0x3e,0x2000);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E460) int f_0605E460(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x42,0);
  iVar1 = x002_flag_test(0x417);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x984;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9a1;
  }
  x022_say(0x42,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E4C4) int f_0605E4C4(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x43,0);
  iVar1 = x002_flag_test(0x417);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x985;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9a2;
  }
  x022_say(0x43,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E528) int f_0605E528(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x417);
  if (iVar1 == 0) {
    x022_actor_turn_toward(0x44,0);
    (*(volatile u32 *)0x06023B04) = 0x986;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9a3;
  }
  x022_say(0x44,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E58C) int f_0605E58C(void)
{
  word wVar1;
  int iVar2;
  code *pcVar3;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x45,0);
  iVar2 = x002_flag_test(0x417);
  if (iVar2 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x987;
    x022_say(0x45,0x80);
    wVar1 = 0x4000;
    pcVar3 = (code *)0x6070210;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9a4;
    wVar1 = 0x80;
    pcVar3 = (code *)0x60700e4;
  }
  (*pcVar3)(0x45,wVar1);
  iVar2 = x002_cutscene_end();
  return iVar2;
}

ORIG(0x0605E604) int f_0605E604(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x46,0);
  iVar1 = x002_flag_test(0x417);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x988;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9a5;
  }
  x022_say(0x46,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E710) void f_0605E710(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x382);
  if (iVar1 == 0) {
    x002_prefetch_exit(2);
    x002_cutscene_begin();
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x2000;
    f_0605FDA4(0x25d,0x6061034);
    f_0605FDA4(0x25c,0x6061004);
    f_0605FE1C(0x25c);
    x022_actor_set_speed(0,0x20000,0x10000);
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x5c00000,0x5200000);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    x002_cutscene_end();
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
  }
  else {
    x002_cutscene_begin();
    (*(volatile u32 *)0x06023B04) = 0x9b5;
    x022_say(0x9ad,0x80);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E80C) void f_0605E80C(void)
{
  x002_cutscene_begin();
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
  f_0605FDA4(0x1a5,0x6061004);
  f_0605FE1C(0x1a5);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x5f00000,0x4100000);
  x022_wait(10);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x1000;
  x022_wait(0xf);
  f_0605FDA4(0x1a5,0x6061034);
  f_0605FDA4(0x1a4,0x6061004);
  f_0605FE1C(0x1a4);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x5f00000,0x3d00000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x022_actor_turn_to(0,0);
  x022_wait(5);
  f_0605FDA4(0x1a4,0x6061034);
  f_0605FE1C(0x1a4);
  x022_actor_turn_to(0,-0x8000);
  x002_cutscene_end();
  return;
}

ORIG(0x0605EA40) void f_0605EA40(void)
{
  x002_prefetch_exit(9);
  x002_cutscene_begin();
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  f_0605FDA4(0x1a3,0x6061004);
  f_0605FE1C(0x1a3);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x5a80000,0x3f00000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x002_cutscene_end();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 9;
  return;
}

ORIG(0x0605EAEC) void f_0605EAEC(void)
{
  x002_prefetch_exit(3);
  x002_cutscene_begin();
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x2000;
  f_0605FDA4(0x2ca,0x6061004);
  f_0605FE1C(0x2ca);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x5d80000,0x2780000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x002_cutscene_end();
  x002_flag_set(0x30a);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 3;
  return;
}

ORIG(0x0605EBA4) void f_0605EBA4(void)
{
  x002_prefetch_exit(4);
  x002_cutscene_begin();
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  f_0605FDA4(0xec,0x6061004);
  f_0605FE1C(0xec);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x2500000,0x2700000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x002_cutscene_end();
  x002_flag_set(0x307);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 4;
  return;
}

ORIG(0x0605EC5C) void f_0605EC5C(void)
{
  x002_prefetch_exit(5);
  x002_cutscene_begin();
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  f_0605FDA4(0x120,0x6061004);
  f_0605FE1C(0x120);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x2400000,0x2f00000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x002_cutscene_end();
  x002_flag_set(0x30e);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 5;
  return;
}

ORIG(0x0605ED14) void f_0605ED14(void)
{
  x002_prefetch_exit(6);
  x002_cutscene_begin();
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xe000;
  f_0605FDA4(0x2c9,0x6061004);
  f_0605FE1C(0x2c9);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x2860000,0x3fa0000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x002_cutscene_end();
  x002_flag_set(0x303);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 6;
  return;
}

ORIG(0x0605EDCC) void f_0605EDCC(void)
{
  x002_prefetch_exit(1);
  x002_cutscene_begin();
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xe000;
  f_0605FDA4(0x25b,0x6061034);
  f_0605FDA4(0x25a,0x6061004);
  f_0605FE1C(0x25a);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x2400000,0x5200000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x002_cutscene_end();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  return;
}

ORIG(0x0605EE88) void f_0605EE88(void)
{
  x002_prefetch_exit(7);
  x002_cutscene_begin();
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  f_0605FDA4(0x1b1,0x6061004);
  f_0605FE1C(0x1b1);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x3500000,0x4cc0000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x002_cutscene_end();
  x002_flag_set(0x302);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 7;
  return;
}

ORIG(0x0605EF40) undefined4 f_0605EF40(void)
{
  int iVar1;
  
  x002_flag_set(0x201);
  f_0605FED4(0x4af,0x10000000,0x10000000);
  f_0605FED4(0x4b0,0x10000000,0x10000000);
  iVar1 = x002_flag_test(0x417);
  if (iVar1 != 0) {
    x022_actor_set_pos(0x40,0x10000000,0x10000000);
    x022_actor_set_pos(0x41,0x10000000,0x10000000);
    x022_actor_set_pos(0x48,0x10000000,0x10000000);
    x022_actor_set_pos(0x49,0x10000000,0x10000000);
    x022_actor_run_script(0x45,0x6060868);
    x022_actor_set_pos(0x47,0x4500000,0x3c00000);
    x022_actor_turn_to(0x47,0);
  }
  return 0;
}

