/* X1SAR_C5.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0605F5D8 ((s32 (*)())FN(0x0605F5D8))
#define f_060609C0 ((s32 (*)())FN(0x060609C0))
#define f_06060A38 ((s32 (*)())FN(0x06060A38))
void f_0605E1C0(void);
void f_0605E4CC(void);
int f_0605E6F0(void);
void f_0605E750(void);
void f_0605E818(void);
void f_0605E8DC(void);
void f_0605E9A0(void);
void f_0605EA64(void);
void f_0605EB28(void);
void f_0605EBEC(void);
void f_0605ECB4(void);
void f_0605ED6C(void);
void f_0605EE24(void);
void f_0605EF50(void);
void f_0605F084(void);
void f_0605F168(void);
void f_0605F24C(void);
void f_0605F330(void);
int f_0605F3F4(void);
undefined4 f_0605F468(void);
void f_0605F91C(void);
int f_0605F940(void);
int f_0605F964(void);
int f_0605F990(void);
void f_0605F9BC(void);

ORIG(0x0605E1C0) void f_0605E1C0(void)
{
  int iVar1;
  int iVar2;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x4a,0x14);
  (*(volatile u32 *)0x06023B04) = 0x973;
  x022_say(0x4a,0x80);
  iVar1 = x022_ask_yes_no(0x14,0);
  if (iVar1 == 0) {
    x022_say(0x4a,0x80);
    x022_wait(10);
    x022_join_force(0x23,1);
    x022_wait(10);
    x002_flag_set(0x8d2);
    x002_force_unbench(0x23);
    x022_say(0x4a,0x80);
    x022_wait(3);
    iVar1 = x022_actor_get(0x14);
    iVar2 = x022_actor_get(0x4a);
    *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
    x022_actor_set_anim(0x4a,2);
    x022_actor_walk_to(0x4a,(int)(short)((uint)*(undefined4 *)(iVar1 + 0xc) >> 0x10) << 0x10,
                       (int)(short)((uint)*(undefined4 *)(iVar1 + 0x14) >> 0x10) << 0x10);
    x022_actor_wait_move(0x4a);
    x022_actor_set_anim(0x4a,1);
    x022_wait(1);
    iVar1 = x022_actor_get(0x4a);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
    x022_actor_set_pos(0x4a,0x10000000,0x10000000);
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x976;
    x022_say(0x4a,0x80);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605E4CC) void f_0605E4CC(void)
{
  int iVar1;
  int iVar2;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_wait(5);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x4000000,0x3900000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x022_camera_yaw_to(0xb40000,0x28);
  x022_actor_turn_toward(0x14,0x25);
  iVar1 = x022_actor_get(0x14);
  x022_actor_turn_toward(0x25,0x14);
  (*(volatile u32 *)0x06023B04) = 0x97d;
  x022_say(0x25,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x25,2);
  x022_wait(10);
  x022_say(0x25,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x25,1);
  x022_wait(10);
  x022_say_keep(0x25,0x80);
  iVar2 = x022_ask_yes_no(0x14,0);
  if (iVar2 != 0) {
    (*(volatile u32 *)0x06023B04) = 0x981;
  }
  x022_say(0x25,0x80);
  x022_wait(10);
  (*(volatile u32 *)0x06023B04) = 0x982;
  x022_actor_boing(0x25,2);
  x022_wait(10);
  x022_say(0x25,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x14,2);
  x022_wait(10);
  x022_actor_boing(0x25,1);
  x022_wait(10);
  x022_say(0x25,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x25,2);
  x022_wait(10);
  x022_say_keep(0x25,0x80);
  iVar2 = x022_ask_yes_no(0x14,0);
  if (iVar2 == 0) {
    x022_join_force(0x25,((s32)(iVar2 == 0)));
    x022_say(0x25,0x80);
    iVar2 = x022_actor_get(0x25);
    *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
    x022_actor_set_anim(0x25,2);
    x022_actor_walk_to(0x25,(int)(short)((uint)*(undefined4 *)(iVar1 + 0xc) >> 0x10) << 0x10,
                       (int)(short)((uint)*(undefined4 *)(iVar1 + 0x14) >> 0x10) << 0x10);
    x022_actor_wait_move(0x25);
    x022_actor_set_anim(0x25,1);
    x022_wait(1);
    iVar1 = x022_actor_get(0x25);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
    x022_actor_set_pos(0x25,0x10000000,0x10000000);
    x002_flag_set(0x8db);
    s1st_task_remove(FN(0x0605E6F0));
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x986;
    x022_say(0x25,0x80, -0x10);
  }
  x002_flag_set(0x878);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E6F0) int f_0605E6F0(void)
{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = x022_actor_get(0x14);
  if ((*(int *)(iVar1 + 0xc) + 0xfc1fffffU < 0x3fffff) &&
     (*(int *)(iVar1 + 0x14) + 0xfcbfffffU < 0x1fffff)) {
    iVar1 = x002_flag_test(0x412);
    if (iVar1 == 0) {
      uVar2 = 0x10;
    }
    else {
      uVar2 = 0x11;
    }
    *(*(u32 *volatile *)0x0602A06C) = uVar2;
  }
  return iVar1;
}

ORIG(0x0605E750) void f_0605E750(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(1);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x2000;
  f_060609C0(0x25d,0x6062130);
  f_060609C0(0x25c,0x60620d0);
  f_06060A38(0x25c);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x5c00000,0x5200000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E818) void f_0605E818(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(2);
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  f_060609C0(0x1b1,0x60620d0);
  f_06060A38(0x1b1);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x3500000,0x4cc0000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x002_flag_set(0x302);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E8DC) void f_0605E8DC(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(3);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xe000;
  f_060609C0(0x2c9,0x60620d0);
  f_06060A38(0x2c9);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x2860000,0x3fa0000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x002_flag_set(0x303);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 3;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E9A0) void f_0605E9A0(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(4);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  f_060609C0(0xec,0x60620d0);
  f_06060A38(0xec);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x2500000,0x2700000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x002_flag_set(0x307);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 4;
  x002_cutscene_end();
  return;
}

ORIG(0x0605EA64) void f_0605EA64(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(5);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x2000;
  f_060609C0(0x2ca,0x60620d0);
  f_06060A38(0x2ca);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x5d80000,0x2780000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x002_flag_set(0x30a);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 5;
  x002_cutscene_end();
  return;
}

ORIG(0x0605EB28) void f_0605EB28(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(6);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  f_060609C0(0x120,0x60620d0);
  f_06060A38(0x120);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x2400000,0x2f00000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x002_flag_set(0x30e);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 6;
  x002_cutscene_end();
  return;
}

ORIG(0x0605EBEC) void f_0605EBEC(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(7);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xe000;
  f_060609C0(0x25b,0x6062130);
  f_060609C0(0x25a,0x60620d0);
  f_06060A38(0x25a);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x2400000,0x5200000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 7;
  x002_cutscene_end();
  return;
}

ORIG(0x0605ECB4) void f_0605ECB4(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(8);
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  f_060609C0(0x489,0x60620d0);
  f_06060A38(0x489);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x4a00000,0x4e80000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 8;
  x002_cutscene_end();
  return;
}

ORIG(0x0605ED6C) void f_0605ED6C(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(9);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  f_060609C0(0x1a3,0x60620d0);
  f_06060A38(0x1a3);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x5a80000,0x3f00000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 9;
  x002_cutscene_end();
  return;
}

ORIG(0x0605EE24) void f_0605EE24(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
  f_060609C0(0x1a5,0x60620d0);
  f_06060A38(0x1a5);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x5f00000,0x4100000);
  x022_wait(10);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x1000;
  x022_wait(0xf);
  f_060609C0(0x1a5,0x6062130);
  f_060609C0(0x1a4,0x60620d0);
  f_06060A38(0x1a4);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x5f00000,0x3d00000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x022_actor_turn_to(0x14,0);
  x022_wait(5);
  f_060609C0(0x1a4,0x6062130);
  f_06060A38(0x1a4);
  x022_actor_turn_to(0x14,-0x8000);
  x002_cutscene_end();
  return;
}

ORIG(0x0605EF50) void f_0605EF50(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  f_060609C0(0x1a4,0x60620d0);
  f_06060A38(0x1a4);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x5f00000,0x3f00000);
  x022_wait(10);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x9000;
  x022_wait(0xf);
  f_060609C0(0x1a4,0x6062130);
  f_060609C0(0x1a5,0x60620d0);
  f_06060A38(0x1a5);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x5f00000,0x4300000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x022_actor_turn_to(0x14,-0x8000);
  x022_wait(5);
  f_060609C0(0x1a5,0x6062130);
  f_06060A38(0x1a5);
  x022_actor_turn_to(0x14,0);
  x002_cutscene_end();
  return;
}

ORIG(0x0605F084) void f_0605F084(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x3be);
  if (iVar1 != 0) {
    x002_flag_set(0x138);
    x002_cutscene_begin();
    x002_prefetch_exit(0xc);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x1000;
    f_060609C0(0x2b4,0x6062130);
    f_060609C0(0x2b5,0x60620d0);
    f_06060A38(0x2b5);
    x022_actor_set_speed(0x14,0x20000,0x10000);
    s1st_sound_cmd(0x20c);
    x022_actor_set_anim(0x14,2);
    x022_actor_walk_to(0x14,0x4df0000,0x7030000);
    x022_wait(10);
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xc;
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605F168) void f_0605F168(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x3be);
  if (iVar1 != 0) {
    x002_flag_set(0x138);
    x002_cutscene_begin();
    x002_prefetch_exit(0xd);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xf000;
    f_060609C0(0x2b6,0x6062130);
    f_060609C0(0x2b7,0x60620d0);
    f_06060A38(0x2b7);
    x022_actor_set_speed(0x14,0x20000,0x10000);
    s1st_sound_cmd(0x20c);
    x022_actor_set_anim(0x14,2);
    x022_actor_walk_to(0x14,0x3220000,0x7010000);
    x022_wait(10);
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xd;
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605F24C) void f_0605F24C(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x3be);
  if (iVar1 != 0) {
    x002_flag_set(0x138);
    x002_cutscene_begin();
    x002_prefetch_exit(0xb);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
    f_060609C0(0x3b2,0x6062130);
    f_060609C0(0x3b1,0x60620d0);
    f_06060A38(0x3b1);
    x022_actor_set_speed(0x14,0x20000,0x10000);
    s1st_sound_cmd(0x20c);
    x022_actor_set_anim(0x14,2);
    x022_actor_walk_to(0x14,0x4010000,0x7b10000);
    x022_wait(10);
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xb;
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605F330) void f_0605F330(void)
{
  undefined2 *puVar1;
  undefined2 *puVar2;
  word *pwVar3;
  
  x002_cutscene_begin();
  x022_actor_set_pos(0x14,0x3fd0000,0x7370000);
  x022_camera_move(0x3fd0000,-1,0x7370000,0);
  puVar2 = (*(s16 *volatile *)0x0603CA80);
  pwVar3 = (*(s16 *volatile *)0x0603CA80) + 1;
  *pwVar3 = 0;
  puVar1 = (*(u16 *volatile *)0x0603CA20);
  (*(u16 *volatile *)0x0603CA20)[1] = 0;
  *pwVar3 = 0xb60;
  *puVar1 = *puVar2;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  (*(volatile u32 *)0x06023B04) = 0x9a6;
  x022_say(0x3d,0x80);
  x002_flag_set(0x300);
  x002_cutscene_end();
  return;
}

ORIG(0x0605F3F4) int f_0605F3F4(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x300);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x966;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9a6;
  }
  x022_say(0x3d,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605F468) undefined4 f_0605F468(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  s1st_debug_print(0x605f44c,0,0x14);
  iVar1 = x022_actor_get(0x4b);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x002_flag_test(0x8d2);
  if (iVar1 == 1) {
    x022_actor_set_pos(0x4a,0x10000000,0x10000000);
  }
  iVar1 = x002_flag_test(0x3be);
  if (iVar1 == 1) {
    x022_actor_set_pos(0x3d,0x42e0000,0x7330000);
    x022_actor_set_pos(0x3e,0x4870000,0x6e00000);
    x022_actor_set_pos(0x3f,0x3760000,0x6e10000);
    x022_actor_turn_to(0x3d,-0x8000);
    x022_actor_turn_to(0x3e,-0x3000);
    x022_actor_turn_to(0x3f,0x3000);
    f_0605F9BC();
    iVar1 = x002_flag_test(0x8da);
    if ((iVar1 == 0) && (iVar1 = x002_flag_test(0x8db), iVar1 == 0)) {
      s1st_task_add(FN(0x0605E6F0),0x100);
    }
  }
  else {
    x022_actor_set_pos(0x4c,0x10000000,0x10000000);
    x022_actor_set_pos(0x25,0x10000000,0x10000000);
  }
  iVar1 = x002_flag_test(0x8d9);
  if ((iVar1 == 0) && (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 0xb)) {
    x022_actor_set_pos(0x3d,0x10000000,0x10000000);
    x022_actor_set_pos(0x3e,0x10000000,0x10000000);
    x022_actor_set_pos(0x3f,0x10000000,0x10000000);
    f_0605F5D8();
  }
  x002_cutscene_end();
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 0x14) {
    f_0605F330();
  }
  return 0;
}

ORIG(0x0605F91C) void f_0605F91C(void)
{
  int iVar1;
  
  (*(volatile u16 *)0x0606564C) = 0;
  iVar1 = s1st_task_add(FN(0x0605F964),0x100);
  return;
}

ORIG(0x0605F940) int f_0605F940(void)
{
  int iVar1;
  
  (*(volatile u16 *)0x0606564C) = 0;
  iVar1 = s1st_task_add(FN(0x0605F990),0x100);
  return iVar1;
}

ORIG(0x0605F964) int f_0605F964(void)
{
  int iVar1;
  int pipe_r0;
  
  (*(volatile s16 *)0x0606564C) = (*(volatile s16 *)0x0606564C) + 1;
  iVar1 = (int)(*(volatile s16 *)0x0606564C);
  if (iVar1 == 0x14) {
    (*(volatile s16 *)0x0606564C) = 0;
    pipe_r0 = ((s32 (*)())s1st_sound_cmd)(0x208);
    iVar1 = pipe_r0;
  }
  return iVar1;
}

ORIG(0x0605F990) int f_0605F990(void)
{
  int iVar1;
  int pipe_r0;
  
  (*(volatile s16 *)0x0606564C) = (*(volatile s16 *)0x0606564C) + 1;
  iVar1 = (int)(*(volatile s16 *)0x0606564C);
  if (iVar1 == 10) {
    (*(volatile s16 *)0x0606564C) = 0;
    pipe_r0 = ((s32 (*)())s1st_sound_cmd)(0x208);
    iVar1 = pipe_r0;
  }
  return iVar1;
}

ORIG(0x0605F9BC) void f_0605F9BC(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x412);
  if ((iVar1 == 1) || (iVar1 = x002_flag_test(0x8da), iVar1 == 1)) {
    x022_actor_set_pos(0x4c,0x10000000,0x10000000);
  }
  iVar1 = x002_flag_test(0x412);
  if ((iVar1 == 0) || (iVar1 = x002_flag_test(0x8db), iVar1 == 1)) {
    x022_actor_set_pos(0x25,0x10000000,0x10000000);
  }
  x022_actor_run_script(0x46,0x60615b0);
  x022_actor_set_pos(0x46,0x3b00000,0x3f00000);
  x022_actor_turn_to(0x46,0x4000);
  x022_actor_set_pos(0x40,0x10000000,0x10000000);
  x022_actor_set_pos(0x41,0x10000000,0x10000000);
  x022_actor_set_pos(0x48,0x10000000,0x10000000);
  x022_actor_set_pos(0x49,0x10000000,0x10000000);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#undef f_0605F5D8
void f_0605E2F8(void);
void f_0605F5D8(void);

ORIG(0x0605E2F8) void f_0605E2F8(void)
{
  /* funcdiff: --stub 060701E0=0,06070150=0x060E0000,060701B0=0,060701A4=0,060701F8=0,06070198=0,0607018C=0,0607045C=0,060702B8=0,06070084=0,060700E4=0,060700D8=0,06070000=0,0602A330=0,0602A33C=0 --nargs 060701E0=2,06070150=1,060701B0=2,060701A4=3,060701F8=2,06070198=1,0607018C=3,0607045C=2,060702B8=2,06070084=2,060700E4=2,060700D8=2,06070000=1 */
  /* the cutscene's exports answer 0 so the grid runs it to its end; only the calls and their arguments are compared */
  int iVar1;
  int iVar2;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_wait(5);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x4000000,0x3900000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x022_camera_yaw_to(0xb40000,0x28);
  x022_actor_turn_toward(0x14,0x4c);
  iVar1 = x022_actor_get(0x14);
  x022_actor_turn_toward(0x4c,0x14);
  (*(volatile u32 *)0x06023B04) = 0x977;
  x022_say(0x4c,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x4c,2);
  x022_wait(10);
  x022_say(0x4c,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x4c,2);
  x022_wait(10);
  x022_say(0x4c,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x14,2);
  x022_wait(10);
  x022_actor_boing(0x4c,2);
  x022_say_keep(0x4c,0x80);
  iVar2 = x022_ask_yes_no(0x14,0);
  if (iVar2 == 0) {
    x022_join_force(0x24,((s32)(iVar2 == 0)));
    x022_say(0x4c,0x80);
    x022_wait(0x14);
    iVar2 = x022_actor_get(0x4c);
    *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
    x022_actor_set_anim(0x4c,2);
    x022_actor_walk_to(0x4c,(int)(short)((uint)*(undefined4 *)(iVar1 + 0xc) >> 0x10) << 0x10,
                       (int)(short)((uint)*(undefined4 *)(iVar1 + 0x14) >> 0x10) << 0x10);
    x022_actor_wait_move(0x4c);
    x022_actor_set_anim(0x4c,1);
    x022_wait(1);
    iVar1 = x022_actor_get(0x4c);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
    x022_actor_set_pos(0x4c,0x10000000,0x10000000);
    x002_flag_set(0x8da);
    s1st_task_remove(FN(0x0605E6F0));
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x97c;
    x022_say(0x4c,0x80);
  }
  x002_flag_set(0x877);
  x002_cutscene_end();
  return;
}

ORIG(0x0605F5D8) void f_0605F5D8(void)
{
  /* funcdiff: --stub 060701E0=0,06070150=0x060E0000,06070168=0,060701B0=0,060701A4=0,0607015C=0,06070210=0,060701F8=0,060701BC=0,06070198=0,06070180=0,0607018C=0,0607024C=0,060702A0=0,060700E4=0,06070000=0,0602A330=0,0602A33C=0 --nargs 060701E0=2,06070150=1,06070168=2,060701B0=2,060701A4=3,0607015C=3,06070210=2,060701F8=2,060701BC=1,06070198=1,06070180=1,0607018C=3,0607024C=2,060702A0=4,060700E4=2,06070000=1 */
  /* the cutscene's exports answer 0 so the grid runs it to its end; only the calls and their arguments are compared */
  undefined2 *puVar1;
  int iVar2;
  
  iVar2 = x022_actor_get(0x4b);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  x022_actor_run_script(0x4b,0x6062190);
  x022_actor_set_pos(0x14,0x4010000,0x7b10000);
  (*(volatile u32 *)0x06023B04) = 0x997;
  x022_camera_follow(0x14,1);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  f_060609C0(0x3b2,0x6062130);
  f_060609C0(0x3b1,0x60620d0);
  f_06060A38(0x3b1);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x4000000,0x7700000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  f_060609C0(0x3b2,0x60620d0);
  f_060609C0(0x3b1,0x6062130);
  f_06060A38(0x3b1);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x3f00000,0x7300000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x022_wait(0x14);
  f_0605F91C();
  x022_actor_boing(0x14,2);
  x022_wait(0x14);
  x022_actor_turn_to(0x14,-0x1000);
  x022_wait(10);
  x022_camera_rotate(0x90000,0xffe70000,0x50,0);
  x022_wait(0x1e);
  x022_actor_set_speed(0x4b,0x40000,0x20000);
  x022_actor_walk_to(0x4b,0x3f00000,0x6f00000);
  x022_wait(0x1e);
  x022_actor_run_script(0x4b,0x6062210);
  x022_wait(0x1e);
  x022_camera_rotate(0,0xf0000,0x32,0);
  x022_actor_wait_move(0x4b);
  x022_wait(0x1e);
  s1st_task_remove(FN(0x0605F964));
  x022_actor_turn_toward(0x4b,0x14);
  x022_actor_turn_toward(0x14,0x4b);
  x022_wait(0x1e);
  x022_actor_boing(0x4b,2);
  x022_wait(10);
  x022_say(0x4b,0x80);
  x022_wait(0x14);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_wait(0x14);
  x022_actor_boing(0x4b,2);
  x022_wait(10);
  x022_say(0x4b,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x14,2);
  x022_wait(10);
  x022_say(0x4b,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x4b,2);
  x022_wait(10);
  x022_say(0x4b,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x4b,2);
  x022_wait(10);
  x022_say(0x4b,0x80);
  x022_wait(0x14);
  x022_say(0x4b,0x80);
  f_0605F91C();
  x022_wait(10);
  x022_camera_rotate(0xfff70000,0,0x32,0);
  x022_wait(10);
  x022_actor_run_script(0x4b,0x60621d0);
  x022_actor_wait_script(0x4b);
  x022_actor_set_speed(0x4b,0x30000,0x10000);
  x022_actor_walk_to(0x4b,0x4d00000,0x6100000);
  x022_wait(0x46);
  x022_actor_set_pos(0x4b,0x10000000,0x10000000);
  s1st_task_remove(FN(0x0605F964));
  x022_wait(0x14);
  x002_flag_set(0x8d9);
  return;
}

