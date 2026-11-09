/* X1MAROIN.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_06060BA4 ((s32 (*)())FN(0x06060BA4))
#define f_06060C1C ((s32 (*)())FN(0x06060C1C))
#define f_06061438 ((s32 (*)())FN(0x06061438))
void f_0605E0A0(void);
void f_0605E1C4(void);
void f_0605E5AC(void);
void f_0605E61C(void);
void f_0605E688(void);
void f_0605E6F8(void);
void f_0605E768(void);
void f_0605E7D8(void);
void f_0605E848(void);
void f_0605E8B8(void);
void f_0605E928(void);
void f_0605E998(void);
void f_0605EA08(void);
void f_0605EA78(void);
int f_0605EB0C(void);
int f_0605EB38(void);
int f_0605EB64(void);
int f_0605EB90(void);
undefined4 f_0605EBE4(void);
void f_0605ECE8(void);
void f_0605F55C(void);
void f_0605F5C8(void);
void f_0605F634(void);
void f_0605F6A0(void);
void f_0605F70C(void);
void f_0605F778(void);
void f_0605F7E4(void);
void f_0605F850(void);
void f_0605F8BC(void);
void f_0605F928(void);
void f_0605F9FC(void);
void f_0605FA80(void);
void f_0605FB10(void);
void f_0605FBD8(void);

ORIG(0x0605E0A0) void f_0605E0A0(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x558);
  if ((iVar1 == 0) && (iVar1 = x002_flag_test(0x281), iVar1 == 0)) {
    x002_cutscene_begin();
    x022_camera_move(0x2740000,-1,0x3c50000,1);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xb000;
    x022_camera_wait();
    x022_wait(10);
    x022_actor_set_anim(0x3d,3);
    x022_actor_wait_anim(0x3d);
    x022_wait(10);
    x022_actor_set_anim(0x3d,2);
    x022_actor_walk_to(0x3d,0x1f10000,0x6300000);
    x022_camera_move(0x1fe0000,-1,0x5c20000,1);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xf000;
    x022_actor_set_anim(0x3d,2);
    x022_actor_walk_to(0x3d,0x1f10000,0x6300000);
    x022_actor_wait_move(0x3d);
    x022_actor_set_anim(0x3d,1);
    x022_actor_turn_to(0x3d,-0x8000);
    x022_wait(0x14);
    x002_flag_set(0x281);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E1C4) void f_0605E1C4(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x558);
  if ((iVar1 == 0) && (iVar1 = x002_flag_test(0x282), iVar1 == 0)) {
    x002_cutscene_begin();
    x022_camera_move(0x1fe0000,-1,0x5c20000,1);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xf000;
    x022_camera_wait();
    x022_wait(10);
    f_06060BA4(0x1bb,0x6061500);
    f_06060C1C(0x1bb);
    x022_actor_set_anim(0x3d,3);
    x022_actor_wait_anim(0x3d);
    x022_wait(10);
    x022_actor_set_anim(0x3d,2);
    x022_actor_walk_to(0x3d,0x2510000,0x62d0000);
    x022_actor_wait_move(0x3d);
    x022_actor_set_anim(0x3d,1);
    x022_camera_move(0x2aa0000,-1,0x6e80000,1);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x5000;
    x022_actor_set_anim(0x3d,2);
    x022_actor_walk_to(0x3d,0x2510000,0x6ee0000);
    x022_actor_wait_move(0x3d);
    x022_actor_set_anim(0x3d,1);
    x022_actor_set_anim(0x3d,2);
    x022_actor_walk_to(0x3d,0x2ee0000,0x6f30000);
    x022_actor_wait_move(0x3d);
    x022_actor_set_anim(0x3d,1);
    x022_actor_turn_to(0x3d,-0x4000);
    x022_wait(0x14);
    x002_flag_set(0x282);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E5AC) void f_0605E5AC(void)
{
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = s1st_rand_n(6);
  (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x06023B04) + 0x966;
  x022_actor_turn_toward(0x3e,0);
  x022_wait(10);
  x022_say(0x3e,0x80);
  x022_wait(5);
  x022_actor_turn_to(0x3e,-0x4000);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E61C) void f_0605E61C(void)
{
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = s1st_rand_n(6);
  (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x06023B04) + 0x966;
  x022_actor_turn_toward(0x3f,0);
  x022_wait(10);
  x022_say(0x3f,0x80);
  x022_wait(5);
  x022_actor_turn_to(0x3f,0);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E688) void f_0605E688(void)
{
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = s1st_rand_n(6);
  (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x06023B04) + 0x966;
  x022_actor_turn_toward(0x40,0);
  x022_wait(10);
  x022_say(0x40,0x80);
  x022_wait(5);
  x022_actor_turn_to(0x40,0x4000);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E6F8) void f_0605E6F8(void)
{
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = s1st_rand_n(6);
  (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x06023B04) + 0x966;
  x022_actor_turn_toward(0x41,0);
  x022_wait(10);
  x022_say(0x41,0x80);
  x022_wait(5);
  x022_actor_turn_to(0x41,0x4000);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E768) void f_0605E768(void)
{
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = s1st_rand_n(6);
  (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x06023B04) + 0x966;
  x022_actor_turn_toward(0x42,0);
  x022_wait(10);
  x022_say(0x42,0x80);
  x022_wait(5);
  x022_actor_turn_to(0x42,-0x8000);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E7D8) void f_0605E7D8(void)
{
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = s1st_rand_n(6);
  (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x06023B04) + 0x966;
  x022_actor_turn_toward(0x43,0);
  x022_wait(10);
  x022_say(0x43,0x80);
  x022_wait(5);
  x022_actor_turn_to(0x43,0x4000);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E848) void f_0605E848(void)
{
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = s1st_rand_n(6);
  (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x06023B04) + 0x966;
  x022_actor_turn_toward(0x44,0);
  x022_wait(10);
  x022_say(0x44,0x80);
  x022_wait(5);
  x022_actor_turn_to(0x44,-0x4000);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E8B8) void f_0605E8B8(void)
{
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = s1st_rand_n(6);
  (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x06023B04) + 0x966;
  x022_actor_turn_toward(0x45,0);
  x022_wait(10);
  x022_say(0x45,0x80);
  x022_wait(5);
  x022_actor_turn_to(0x45,-0x4000);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E928) void f_0605E928(void)
{
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = s1st_rand_n(6);
  (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x06023B04) + 0x966;
  x022_actor_turn_toward(0x46,0);
  x022_wait(10);
  x022_say(0x46,0x80);
  x022_wait(5);
  x022_actor_turn_to(0x46,-0x4000);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E998) void f_0605E998(void)
{
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = s1st_rand_n(6);
  (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x06023B04) + 0x966;
  x022_actor_turn_toward(0x47,0);
  x022_wait(10);
  x022_say(0x47,0x80);
  x022_wait(5);
  x022_actor_turn_to(0x47,-0x8000);
  x002_cutscene_end();
  return;
}

ORIG(0x0605EA08) void f_0605EA08(void)
{
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = s1st_rand_n(6);
  (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x06023B04) + 0x966;
  x022_actor_turn_toward(0x48,0);
  x022_wait(10);
  x022_say(0x48,0x80);
  x022_wait(5);
  x022_actor_turn_to(0x48,-0x8000);
  x002_cutscene_end();
  return;
}

ORIG(0x0605EA78) void f_0605EA78(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x9a7;
  x022_actor_turn_toward(0x48,0);
  x022_wait(10);
  x022_say(0x48,0x80);
  x022_wait(10);
  iVar1 = x022_ask_yes_no(0,0);
  if (iVar1 != 0) {
    (*(volatile u32 *)0x06023B04) = 0x9a9;
  }
  x022_say(0x48,0x80);
  x022_wait(10);
  x022_actor_turn_to(0x48,0x4000);
  x002_cutscene_end();
  return;
}

ORIG(0x0605EB0C) int f_0605EB0C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_06061438(0x9f3);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605EB38) int f_0605EB38(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_06061438(0x9f4);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605EB64) int f_0605EB64(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_06061438(0x9f5);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605EB90) int f_0605EB90(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_06061438(0x9f6);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605EBE4) undefined4 f_0605EBE4(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_set_pos(0x49,0x10000000,0x10000000);
  x022_actor_set_pos(1,0x10000000,0x10000000);
  x022_actor_set_pos(0x12,0x10000000,0x10000000);
  iVar1 = x002_flag_test(0x559);
  if (iVar1 != 0) {
    x022_actor_set_pos(0x3d,0x10000000,0x10000000);
  }
  iVar1 = x002_flag_test(0x558);
  if (iVar1 == 0) {
    f_0605ECE8();
    x002_flag_set(0x562);
  }
  iVar1 = x002_flag_test(0x399);
  if ((iVar1 == 1) && (iVar1 = x002_flag_test(0x52f), iVar1 == 0)) {
    x022_cutscene_start(0x6061740);
    x022_set_talk(0x6061ad0);
    x022_actor_set_anim(0x43,2);
    x022_actor_set_anim(0x44,2);
  }
  iVar1 = x002_flag_test(0x52f);
  if (iVar1 != 0) {
    x022_cutscene_start(0x6061740);
    x022_set_talk(0x6061cf8);
    x022_actor_set_anim(0x43,2);
    x022_actor_set_anim(0x44,2);
  }
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605ECE8) void f_0605ECE8(void)
{
  x022_camera_follow(0x3d,1);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x1000;
  x022_camera_wait();
  (*(volatile u32 *)0x06023B04) = 0x96d;
  x022_actor_set_speed(0x3d,0x60000,0x30000);
  x022_camera_set_speed(0x60000,0x30000);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_camera_follow(0x3d,1);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x1000;
  x022_wait(0x14);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_wait(10);
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x2100000,0x3d40000);
  x022_camera_move(0x2740000,-1,0x3c50000,1);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xb000;
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x2100000,0x3d40000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d,1);
  x022_actor_turn_to(0x3d,0x4000);
  x022_wait(0x14);
  x002_flag_set(0x280);
  return;
}

ORIG(0x0605F55C) void f_0605F55C(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x201);
  if (iVar1 == 0) {
    x002_cutscene_begin();
    f_06060BA4(0x1b7,0x60614d0);
    s1st_sound_cmd(0x234);
    f_06060C1C(0x1b7);
    x002_flag_set(0x201);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605F5C8) void f_0605F5C8(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x202);
  if (iVar1 == 0) {
    x002_cutscene_begin();
    f_06060BA4(0x1b8,0x60614d0);
    s1st_sound_cmd(0x234);
    f_06060C1C(0x1b8);
    x002_flag_set(0x202);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605F634) void f_0605F634(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x202);
  if (iVar1 == 0) {
    x002_cutscene_begin();
    f_06060BA4(0x1b8,0x6061500);
    s1st_sound_cmd(0x234);
    f_06060C1C(0x1b8);
    x002_flag_set(0x202);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605F6A0) void f_0605F6A0(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x203);
  if (iVar1 == 0) {
    x002_cutscene_begin();
    f_06060BA4(0x1b9,0x60614d0);
    s1st_sound_cmd(0x234);
    f_06060C1C(0x1b9);
    x002_flag_set(0x203);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605F70C) void f_0605F70C(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x204);
  if (iVar1 == 0) {
    x002_cutscene_begin();
    f_06060BA4(0x1ba,0x60614d0);
    s1st_sound_cmd(0x234);
    f_06060C1C(0x1ba);
    x002_flag_set(0x204);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605F778) void f_0605F778(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x205);
  if (iVar1 == 0) {
    x002_cutscene_begin();
    f_06060BA4(0x1bb,0x6061500);
    s1st_sound_cmd(0x234);
    f_06060C1C(0x1bb);
    x002_flag_set(0x205);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605F7E4) void f_0605F7E4(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x206);
  if (iVar1 == 0) {
    x002_cutscene_begin();
    f_06060BA4(0x1bc,0x60614d0);
    s1st_sound_cmd(0x234);
    f_06060C1C(0x1bc);
    x002_flag_set(0x206);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605F850) void f_0605F850(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x207);
  if (iVar1 == 0) {
    x002_cutscene_begin();
    f_06060BA4(0x1be,0x60614d0);
    s1st_sound_cmd(0x234);
    f_06060C1C(0x1be);
    x002_flag_set(0x207);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605F8BC) void f_0605F8BC(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x208);
  if (iVar1 == 0) {
    x002_cutscene_begin();
    f_06060BA4(0x1bf,0x60614d0);
    s1st_sound_cmd(0x234);
    f_06060C1C(0x1bf);
    x002_flag_set(0x208);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605F928) void f_0605F928(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x209);
  if (iVar1 == 0) {
    x002_cutscene_begin();
    f_06060BA4(0x1c0,0x60614d0);
    f_06060BA4(0x1c1,0x6061500);
    s1st_sound_cmd(0x234);
    f_06060C1C(0x1c0);
    f_06060C1C(0x1c1);
    x002_flag_set(0x209);
    x022_actor_set_speed(0,0x20000,0x10000);
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x3010000,0x2aa0000);
    x022_wait(10);
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605F9FC) void f_0605F9FC(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x210);
  if (iVar1 == 0) {
    x002_cutscene_begin();
    f_06060BA4(0x1c3,0x6061500);
    f_06060BA4(0x1c4,0x60614d0);
    s1st_sound_cmd(0x234);
    f_06060C1C(0x1c3);
    f_06060C1C(0x1c4);
    x002_flag_set(0x210);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605FA80) void f_0605FA80(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x211);
  if (iVar1 == 0) {
    x002_cutscene_begin();
    f_06060BA4(0x1c6,0x60614d0);
    f_06060BA4(0x1c7,0x6061500);
    s1st_sound_cmd(0x234);
    f_06060C1C(0x1c6);
    f_06060C1C(0x1c7);
    x002_flag_set(0x211);
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 6;
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605FB10) void f_0605FB10(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x210);
  if (iVar1 == 0) {
    x002_cutscene_begin();
    f_06060BA4(0x1c3,0x6061500);
    f_06060BA4(0x1c4,0x60614d0);
    s1st_sound_cmd(0x234);
    f_06060C1C(0x1c3);
    f_06060C1C(0x1c4);
    x002_flag_set(0x210);
    x022_actor_set_speed(0,0x30000,0x10000);
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x2ff0000,0x43e0000);
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 7;
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605FBD8) void f_0605FBD8(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x211);
  if (iVar1 == 0) {
    x002_cutscene_begin();
    f_06060BA4(0x1c6,0x60614d0);
    f_06060BA4(0x1c7,0x6061500);
    s1st_sound_cmd(0x234);
    f_06060C1C(0x1c6);
    f_06060C1C(0x1c7);
    x002_flag_set(0x211);
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 6;
    x002_cutscene_end();
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
int f_0605E330(void);
void f_0605EE28(void);

ORIG(0x0605E330) int f_0605E330(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x558);
  if (iVar1 == 0) {
    x002_cutscene_begin();
    x022_camera_move(0x2cb0000,-1,0x65a0000,1);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xd000;
    x022_camera_wait();
    x022_actor_set_anim(0x3d,2);
    x022_actor_walk_to(0x3d,0x2e20000,0x6360000);
    x022_actor_set_speed(0,0x50000,0x20000);
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x2ee0000,0x6f30000);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x2ed0000,0x68c0000);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    x022_actor_set_anim(0x3d,2);
    x022_actor_walk_to(0x3d,0x2e20000,0x6360000);
    x022_actor_wait_move(0x3d);
    x022_actor_set_anim(0x3d,1);
    x022_actor_turn_to(0x3d,0);
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x2d00000,0x64e0000);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    x022_actor_turn_toward(0x3d,0);
    x022_wait(10);
    x022_actor_turn_toward(0,0x3d);
    x022_wait(10);
    (*(volatile u32 *)0x06023B04) = 0x96d;
    x022_say(0x3d,0x80);
    x022_wait(10);
    x022_actor_set_anim(0x3d,3);
    x022_actor_wait_anim(0x3d);
    x022_actor_set_anim(0x3d,2);
    x022_actor_walk_to(0x3d,0x2ee0000,0x6f30000);
    x022_actor_wait_move(0x3d);
    x022_actor_set_anim(0x3d,1);
    f_06060BA4(0x1bb,0x60614d0);
    f_06060C1C(0x1bb);
    s1st_sound_cmd(0x235);
    x022_actor_set_anim(0x3d,2);
    x022_actor_walk_to(0x3d,0x2510000,0x6ee0000);
    x022_actor_wait_move(0x3d);
    x022_actor_set_anim(0x3d,1);
    x022_actor_set_anim(0x3d,2);
    x022_actor_walk_to(0x3d,0x2510000,0x62d0000);
    x022_actor_wait_move(0x3d);
    x022_actor_set_anim(0x3d,1);
    x022_actor_set_anim(0x3d,2);
    x022_actor_walk_to(0x3d,0x1f10000,0x6300000);
    x022_actor_wait_move(0x3d);
    x022_actor_set_anim(0x3d,1);
    x022_actor_set_anim(0x3d,2);
    x022_actor_walk_to(0x3d,0x3020000,0x3cb0000);
    x022_actor_wait_move(0x3d);
    x022_actor_set_anim(0x3d,1);
    x002_flag_set(0x558);
    f_0605EE28();
    iVar1 = x002_cutscene_end();
  }
  return iVar1;
}

ORIG(0x0605EE28) void f_0605EE28(void)
{
  x022_actor_set_speed(0,0x60000,0x30000);
  x022_actor_set_speed(1,0x60000,0x30000);
  x022_actor_set_speed(0x49,0x60000,0x30000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x2eb0000,0x6500000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x022_actor_turn_to(0,0);
  x022_actor_set_pos(1,0x2eb0000,0x6500000);
  x022_actor_set_pos(0x49,0x2eb0000,0x6500000);
  x022_actor_set_anim(1,2);
  x022_actor_walk_to(1,0x2c40000,0x6360000);
  x022_actor_set_anim(0x49,2);
  x022_actor_walk_to(0x49,0x3030000,0x6360000);
  x022_actor_wait_move(0x49);
  x022_actor_set_anim(0x49,1);
  x022_actor_set_anim(1,2);
  x022_actor_walk_to(1,0x2c40000,0x6360000);
  x022_actor_wait_move(1);
  x022_actor_set_anim(1,1);
  x022_actor_turn_to(1,0);
  x022_actor_turn_to(0x49,0);
  x022_wait(10);
  x022_actor_boing(0,2);
  x022_wait(10);
  x022_actor_boing(1,1);
  x022_actor_boing(0x49,1);
  x022_wait(10);
  x022_say(1,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0,1);
  x022_wait(10);
  x022_actor_set_anim(0,3);
  x022_actor_wait_anim(0);
  x022_say(0,0x80);
  x022_wait(10);
  s1st_sound_cmd(0xf0);
  x022_say(0x12,0x80);
  x022_wait(10);
  x022_actor_boing(1,2);
  x022_wait(10);
  x022_actor_turn_to(1,-0x8000);
  x022_wait(10);
  x022_say(1,0x80);
  x022_wait(10);
  x022_actor_set_pos(0x12,0x2eb0000,0x60f0000);
  x022_actor_run_script(0x12,0x60624a4);
  s1st_sound_cmd(0x22d);
  x022_actor_wait_script(0x12);
  s1st_sound_cmd(2);
  x022_actor_set_anim(0x12,3);
  x022_actor_wait_anim(0x12);
  x022_say(0x12,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0,0x49);
  x022_actor_turn_toward(0x49,0);
  x022_wait(10);
  x022_actor_turn_toward(0,0x12);
  x022_actor_turn_toward(0x49,0x12);
  x022_wait(10);
  x022_say(0,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x12,4);
  x022_actor_wait_anim(0x12);
  x022_say(0x12,0x80);
  x022_wait(10);
  x022_actor_boing(0,2);
  x022_actor_boing(1,2);
  x022_wait(10);
  x022_actor_turn_toward(1,0x49);
  x022_wait(10);
  x022_say(1,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x49,3);
  x022_actor_wait_anim(0x49);
  x022_say(0x49,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0,1);
  x022_actor_turn_toward(1,0);
  x022_wait(10);
  x022_actor_boing(0x12,1);
  x022_wait(10);
  x022_say(0x12,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0,0x49);
  x022_actor_turn_toward(1,0x49);
  x022_wait(10);
  x022_actor_set_anim(0x49,4);
  x022_actor_wait_anim(0x49);
  x022_say(0x49,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x12,3);
  x022_actor_wait_anim(0x12);
  x022_actor_set_anim(0x49,3);
  x022_actor_wait_anim(0x49);
  x022_say(0x49,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x12,3);
  x022_actor_wait_anim(0x12);
  x022_wait(10);
  x022_actor_turn_toward(0,1);
  x022_actor_turn_toward(1,0);
  x022_wait(10);
  x022_actor_boing(0x12,2);
  x022_actor_turn_toward(0x12,0x49);
  x022_wait(10);
  s1st_sound_cmd(0xf0);
  x022_say(0x12,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x49,3);
  x022_actor_wait_anim(0x49);
  x022_actor_turn_toward(0,0x12);
  x022_actor_turn_toward(1,0x12);
  x022_wait(10);
  x022_actor_set_anim(0x12,3);
  x022_actor_wait_anim(0x12);
  s1st_sound_cmd(0xf);
  x022_say(0x12,0x80);
  x022_wait(10);
  x022_actor_boing(0,1);
  x022_actor_boing(1,1);
  x022_wait(10);
  x022_actor_set_anim(0x12,4);
  x022_actor_wait_anim(0x12);
  x022_say(0x12,0x80);
  x022_wait(10);
  x022_actor_boing(1,2);
  x022_wait(10);
  x022_actor_turn_toward(0,0x49);
  x022_actor_turn_toward(1,0x49);
  x022_wait(10);
  x022_say(1,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x49,4);
  x022_actor_wait_anim(0x49);
  x022_say(0x49,0x80);
  x022_wait(10);
  x022_actor_boing(0,1);
  x022_actor_boing(1,1);
  x022_wait(10);
  x022_say(0,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x12,3);
  x022_actor_wait_anim(0x12);
  x022_say(0x12,0x80);
  x022_wait(10);
  x022_actor_boing(1,3);
  x022_wait(0x14);
  x022_actor_turn_toward(0,0x12);
  x022_actor_turn_toward(1,0x12);
  x022_wait(10);
  x022_say(1,0x80);
  x022_wait(10);
  x022_actor_boing(0x12,2);
  x022_wait(10);
  x022_say(0x12,0x80);
  x022_wait(10);
  x022_actor_boing(0,1);
  x022_wait(10);
  x022_say(0,0x80);
  x022_wait(10);
  x022_actor_boing(0x12,2);
  x022_wait(10);
  x022_actor_set_anim(0x12,4);
  x022_actor_wait_anim(0x12);
  x022_say(0x12,0x80);
  x022_wait(10);
  x022_actor_boing(0,1);
  x022_actor_boing(1,1);
  x022_wait(10);
  x022_actor_boing(1,1);
  x022_say(0x12,0x80);
  x022_wait(10);
  x022_actor_boing(1,1);
  x022_wait(10);
  x022_say(1,0x80);
  x022_wait(10);
  s1st_sound_cmd(0xf0);
  x022_actor_boing(0,1);
  x022_actor_boing(1,1);
  x022_wait(10);
  x022_actor_boing(0x12,1);
  x022_wait(10);
  x002_play_scene_music();
  x022_say(0x12,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x49,3);
  x022_actor_wait_anim(0x49);
  x022_say(0x49,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x12,3);
  x022_actor_wait_anim(0x12);
  x022_actor_set_anim(0x49,4);
  x022_actor_wait_anim(0x49);
  x022_say(0x49,0x80);
  x022_wait(10);
  x022_actor_boing(1,2);
  x022_wait(10);
  x022_actor_turn_toward(1,0x49);
  x022_wait(10);
  x022_say(1,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x12,3);
  x022_actor_wait_anim(0x12);
  x022_say(0x12,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0,1);
  x022_actor_turn_toward(1,0);
  x022_wait(10);
  x022_actor_turn_toward(0,0x12);
  x022_actor_turn_toward(1,0x12);
  x022_wait(10);
  x022_actor_set_anim(0x49,3);
  x022_actor_wait_anim(0x49);
  x022_say(0x49,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x12,3);
  x022_actor_wait_anim(0x12);
  x022_say(0x12,0x80);
  x022_wait(10);
  x022_actor_run_script(0x12,0x6062364);
  s1st_sound_cmd(0x22d);
  x022_actor_wait_script(0x12);
  x022_actor_turn_toward(0,0x49);
  x022_actor_turn_toward(1,0x49);
  x022_wait(10);
  x022_say(0,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x49,3);
  x022_actor_wait_anim(0x49);
  x022_say(0x49,0x80);
  x022_wait(10);
  x022_actor_boing(0,1);
  x022_actor_boing(1,1);
  x022_wait(10);
  x022_say(0x49,0x80);
  x022_wait(10);
  x022_actor_boing(0,1);
  x022_actor_boing(1,1);
  x022_wait(10);
  x022_actor_set_anim(0x49,3);
  x022_actor_wait_anim(0x49);
  x022_say(0x49,0x80);
  x022_wait(10);
  x022_actor_boing(1,2);
  x022_wait(10);
  x022_say(1,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x49,3);
  x022_actor_wait_anim(0x49);
  x022_actor_turn_toward(0,1);
  x022_actor_turn_toward(1,0);
  x022_wait(10);
  x022_actor_boing(0,1);
  x022_actor_boing(1,1);
  x022_wait(10);
  x022_actor_turn_toward(0,0x49);
  x022_actor_turn_toward(1,0x49);
  x022_wait(10);
  x022_say(0x49,0x80);
  x022_wait(10);
  x022_actor_set_anim(0,3);
  x022_actor_wait_anim(0);
  x022_camera_follow(0,1);
  x022_wait(0x14);
  x022_actor_set_anim(0x49,2);
  x022_actor_walk_to(0x49,0x2eb0000,0x6500000);
  x022_actor_set_anim(1,2);
  x022_actor_walk_to(1,0x2eb0000,0x6500000);
  x022_actor_wait_move(1);
  x022_actor_set_anim(1,1);
  x022_actor_set_pos(0x49,0x10000000,0x10000000);
  x022_actor_set_pos(1,0x10000000,0x10000000);
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  x022_wait(0x14);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x2ff0000,0x6170000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  f_06060BA4(0x1c6,0x60614d0);
  f_06060BA4(0x1c7,0x6061500);
  f_06060C1C(0x1c6);
  f_06060C1C(0x1c7);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 5;
  return;
}

