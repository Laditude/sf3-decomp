/* X1ASCASL.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_060601C4 ((s32 (*)())FN(0x060601C4))
void f_0605E07C(void);
void f_0605E0F4(void);
void f_0605E168(void);
void f_0605E1E0(void);
void f_0605E25C(void);
int f_0605E6C4(void);
int f_0605E6F0(void);
int f_0605E71C(void);
int f_0605E748(void);
int f_0605E774(void);
int f_0605E7A0(void);
int f_0605E7CC(void);
int f_0605E7F8(void);
int f_0605E824(void);
int f_0605E850(void);
int f_0605E87C(void);
int f_0605E8A8(void);
int f_0605E8D4(void);
undefined4 f_0605E92C(void);
void f_0605E9BC(void);
void f_0605EFB4(void);
void f_0606063C(uint param_1,short param_2,short param_3);
void f_06060928(int param_1);

ORIG(0x0605E07C) void f_0605E07C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x990;
  x022_actor_turn_toward(0x40,0);
  x022_say_keep(0x40,0x80);
  iVar1 = x022_ask_yes_no(0,0);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x991;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x992;
  }
  x022_say(0x40,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E0F4) void f_0605E0F4(void)
{
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x996;
  x022_actor_turn_toward(0x44,0);
  x022_say(0x44,0x80);
  x022_actor_boing(0,2);
  x022_wait(0xf);
  x022_actor_boing(0x44,2);
  x022_say(0x44,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E168) void f_0605E168(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x99b;
  x022_actor_turn_toward(0x48,0);
  x022_say_keep(0x48,0x80);
  iVar1 = x022_ask_yes_no(0,0);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x99c;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x99d;
  }
  x022_say(0x48,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E1E0) void f_0605E1E0(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x9a4;
  x022_actor_turn_toward(0x4f,0);
  x022_say_keep(0x4f,0x80);
  iVar1 = x022_ask_yes_no(0,0);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9a5;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9a6;
  }
  x022_say(0x4f,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E25C) void f_0605E25C(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x468);
  if (iVar1 == 0) {
    f_0605EFB4();
    x002_flag_set(0x468);
  }
  return;
}

ORIG(0x0605E6C4) int f_0605E6C4(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_06060928(0x9ca);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E6F0) int f_0605E6F0(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_06060928(0x9cb);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E71C) int f_0605E71C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_06060928(0x9cc);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E748) int f_0605E748(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_06060928(0x9cd);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E774) int f_0605E774(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_06060928(0x9ce);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E7A0) int f_0605E7A0(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_06060928(0x9cf);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E7CC) int f_0605E7CC(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_06060928(0x9d0);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E7F8) int f_0605E7F8(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_06060928(0x9d1);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E824) int f_0605E824(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_06060928(0x9d2);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E850) int f_0605E850(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_06060928(0x9d3);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E87C) int f_0605E87C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_06060928(0x9d4);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E8A8) int f_0605E8A8(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_06060928(0x9d5);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E8D4) int f_0605E8D4(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_06060928(0x9d6);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E92C) undefined4 f_0605E92C(void)
{
  uint uVar1;
  int iVar2;
  
  x002_cutscene_begin();
  x022_actor_set_anim(0x3f,2);
  x022_actor_set_anim(0x46,1);
  x022_actor_set_anim(0x47,1);
  x022_actor_set_anim(0x48,1);
  x022_actor_set_anim(0x4a,1);
  x022_actor_set_anim(0x4c,1);
  x022_actor_set_anim(0x4e,1);
  x002_cutscene_end();
  uVar1 = x002_force_nibble_get(0x18);
  if ((uVar1 & 7) == 0) {
    x022_actor_set_pos(0x48,0x10000000,0x10000000);
  }
  iVar2 = x002_flag_test(0x468);
  if (iVar2 == 0) {
    f_0605E9BC();
  }
  return 0;
}

ORIG(0x0605E9BC) void f_0605E9BC(void)
{
  undefined2 *puVar1;
  
  x002_cutscene_begin();
  x022_load_char_sprites(0x6060fc4,0x278000);
  (*(volatile u32 *)0x06023B04) = 0x966;
  x022_actor_set_pos(0,0x4000000,0x4900000);
  x022_actor_turn_to(0,0);
  x022_camera_follow(0,0);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x9000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  f_060601C4(0x9b,0x10000000,0x10000000);
  f_060601C4(0x9a,0x10000000,0x10000000);
  x002_flag_set(0x201);
  s1st_load_wait();
  x022_actors_add(0x6060ca0);
  x022_actor_set_pos(1,0x3e00000,0x4800000);
  x022_actor_turn_to(1,0);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_actor_boing(0x56,2);
  x022_say(0x56,0x80);
  x022_actor_turn_toward(0x57,0x56);
  x022_say(0x57,0x80);
  x022_actor_set_anim(0x55,4);
  x022_actor_wait_anim(0x55);
  x022_say(0x55,0x80);
  x022_actors_face_each_other(0,1);
  x022_wait(0xf);
  x022_actor_set_anim(0,3);
  x022_actor_set_anim(1,3);
  x022_actor_wait_anim(1);
  x022_wait(0xf);
  x022_actor_turn_toward(0,0x55);
  x022_actor_turn_toward(1,0x55);
  x022_actor_turn_toward(0x56,0x55);
  x022_say(0x56,0x80);
  x022_actor_boing(0x57,2);
  x022_wait(0xf);
  x022_actor_turn_toward(0x57,0x55);
  x022_say(0x57,0x80);
  x022_actor_turn_toward(0x55,0x57);
  x022_wait(0xf);
  x022_actor_set_anim(0x55,3);
  x022_actor_wait_anim(0x55);
  x022_say(0x55,0x80);
  x022_actor_set_anim(0,4);
  x022_actor_wait_anim(0);
  x022_say(0,0x80);
  x022_actor_set_anim(0,3);
  x022_actor_wait_anim(0);
  x022_say(0x55,0x80);
  x022_actor_boing(1,2);
  x022_say(1,0x80);
  x022_actor_boing(0x57,2);
  x022_wait(0xf);
  x022_actor_turn_toward(0x57,0x56);
  x022_say(0x57,0x80);
  x022_actor_boing(0x56,2);
  x022_wait(0xf);
  x022_actor_set_anim(0x56,4);
  x022_actor_wait_anim(0x56);
  x022_say(0x56,0x80);
  x022_actor_boing(0x57,1);
  x022_actor_boing(0x55,1);
  x022_wait(0xf);
  x022_actors_face_each_other(0x55,0x57);
  x022_say(0x57,0x80);
  x022_actor_set_anim(0x55,4);
  x022_actor_wait_anim(0x55);
  x022_wait(0xf);
  x022_actor_turn_toward(0x55,0x56);
  x022_say(0x55,0x80);
  x022_actor_boing(0x56,2);
  x022_wait(0x1e);
  x022_say(0x56,0x80);
  x022_actors_face_each_other(0x55,0x57);
  x022_actors_face_each_other(0,1);
  x022_wait(0xf);
  x022_actor_turn_toward(0,0x56);
  x022_actor_turn_toward(1,0x56);
  x022_actor_turn_toward(0x55,0x56);
  x022_actor_turn_toward(0x57,0x56);
  x022_wait(0xf);
  x022_actor_set_anim(0x57,4);
  x022_actor_wait_anim(0x57);
  x022_say(0x57,0x80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0xd000;
  x022_actor_set_pos(0x58,0x4100000,0x2f00000);
  x022_actor_set_anim(0x58,2);
  x022_actor_walk_to(0x58,0x4100000,0x4700000);
  x022_actor_wait_move(0x58);
  x022_actor_set_anim(0x58,1);
  x022_actors_face_each_other(0x57,0x55);
  x022_wait(0xf);
  x022_actor_turn_toward(0x55,0);
  x022_actor_turn_toward(0x57,0);
  x022_wait(0xf);
  x022_actor_set_anim(0x55,3);
  x022_actor_wait_anim(0x55);
  x022_say(0x55,0x80);
  x022_actor_boing(0x58,2);
  x022_wait(0xf);
  x022_actor_set_anim(0x57,3);
  x022_actor_wait_anim(0x57);
  x022_say(0x57,0x80);
  x022_say(0x58,0x80);
  x022_actor_boing(0,1);
  x022_actor_boing(1,1);
  x022_actor_boing(0x55,1);
  x022_actor_boing(0x57,1);
  x022_actor_boing(0x56,1);
  x022_wait(0xf);
  x022_actors_face_each_other(0,1);
  x022_actor_boing(0x57,2);
  x022_wait(0xf);
  x022_actor_turn_toward(0x57,0x56);
  x022_say(0x57,0x80);
  x022_actor_boing(0x56,2);
  x022_wait(0xf);
  x022_actor_set_anim(0x56,4);
  x022_actor_wait_anim(0x56);
  x022_wait(0xf);
  x022_actor_set_anim(0,3);
  x022_actor_wait_anim(0);
  x022_wait(0xf);
  x022_actor_turn_toward(0,0x55);
  x022_say(0,0x80);
  x022_actor_set_anim(0x55,3);
  x022_actor_wait_anim(0x55);
  x022_say(0x55,0x80);
  x022_actor_boing(0x57,2);
  x022_wait(0xf);
  x022_actor_turn_toward(0x57,0x55);
  x022_say(0x57,0x80);
  x022_actor_set_anim(0x55,4);
  x022_actor_wait_anim(0x55);
  x022_say(0x55,0x80);
  x022_actor_turn_toward(0x55,0x56);
  x022_wait(0xf);
  x022_actor_turn_toward(0x56,0x55);
  x022_wait(0xf);
  x022_actor_set_anim(0x56,4);
  x022_actor_wait_anim(0x56);
  x022_wait(0xf);
  x022_actor_boing(0,1);
  x022_actor_boing(1,1);
  x022_wait(0xf);
  x022_actors_face_each_other(0,1);
  x022_wait(0xf);
  x022_actor_set_anim(0,3);
  x022_actor_set_anim(1,3);
  x022_actor_wait_anim(1);
  x022_say(1,0x80);
  x022_actor_turn_toward(0,0x55);
  x022_say(0,0x80);
  x022_actor_boing(0x55,2);
  x022_wait(0xf);
  x022_actor_boing(0x57,2);
  x022_wait(0xf);
  x022_actor_turn_toward(0x57,0x55);
  x022_wait(0xf);
  x022_actor_set_anim(0x57,3);
  x022_actor_wait_anim(0x57);
  x022_wait(0xf);
  x022_actor_boing(0x55,2);
  x022_wait(0xf);
  x022_actor_set_anim(0x55,4);
  x022_actor_wait_anim(0x55);
  x022_wait(0xf);
  x022_actor_boing(0,1);
  x022_actor_boing(1,1);
  x022_wait(0xf);
  x022_actors_face_each_other(0,1);
  x022_wait(0xf);
  x022_actor_set_anim(0,3);
  x022_actor_set_anim(1,3);
  x022_actor_wait_anim(1);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x4000000,0x4b00000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x022_wait(0xf);
  x022_actor_set_anim(0,3);
  x022_actor_set_anim(1,3);
  x022_actor_wait_anim(1);
  x022_wait(0xf);
  x022_actor_boing(0x55,2);
  x022_wait(0xf);
  x022_actor_turn_toward(0x55,0x57);
  x022_wait(0xf);
  x022_actor_set_anim(0x57,4);
  x022_actor_wait_anim(0x57);
  x022_wait(0xf);
  x022_actor_set_anim(0x55,4);
  x022_actor_wait_anim(0x55);
  x022_wait(0xf);
  x022_actor_turn_toward(0x55,0);
  x022_wait(0xf);
  x022_actor_set_anim(0x55,3);
  x022_actor_wait_anim(0x55);
  x022_say(0x55,0x80);
  x022_actor_boing(0x58,2);
  x022_actor_set_anim(0x58,2);
  x022_actor_walk_to(0x58,0x4100000,0x2f00000);
  x022_wait(0x1e);
  x022_actors_face_each_other(0,1);
  x022_wait(0xf);
  x022_actor_set_anim(0,3);
  x022_actor_set_anim(1,3);
  x022_actor_wait_anim(1);
  x022_wait(0xf);
  x022_actor_set_anim(1,2);
  x022_actor_walk_to(1,0x4000000,0x4b00000);
  x022_actor_wait_move(1);
  x022_actor_set_anim(1,1);
  x022_actor_set_pos(1,0x10000000,0x10000000);
  x022_actor_set_pos(0x58,0x10000000,0x10000000);
  x002_cutscene_end();
  return;
}

ORIG(0x0605EFB4) void f_0605EFB4(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(u16 *volatile *)0x0603CA80)[1] = 0;
  (*(volatile u32 *)0x06023B04) = 0x983;
  x022_say(0x59,0x80);
  x022_wait(0xf);
  x022_actor_set_speed(0x59,0x40000,0x20000);
  x022_actor_set_pos(0x59,0x4900000,0x2e00000);
  x022_camera_move(0x4000000,-1,0x2d00000,1);
  *(*(u16 *volatile *)0x0603CA80) = 0xf000;
  x022_actor_set_anim(0x59,2);
  x022_actor_walk_to(0x59,0x4000000,0x2e00000);
  x022_actor_wait_move(0x59);
  x022_actor_set_anim(0x59,1);
  x022_actor_turn_toward(0x59,0);
  x022_actor_boing(0,2);
  x022_wait(0xf);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x4100000,0x2500000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x022_actor_turn_toward(0,0x59);
  x022_actor_set_pos(1,0x4100000,0x2500000);
  x022_actor_set_anim(1,2);
  x022_actor_walk_to(1,0x3f00000,0x2300000);
  x022_actor_wait_move(1);
  x022_actor_set_anim(1,1);
  x022_actor_turn_toward(1,0x59);
  x022_wait(0xf);
  x022_actor_set_anim(0x59,3);
  x022_actor_wait_anim(0x59);
  x022_say(0x59,0x80);
  x022_actors_face_each_other(0,1);
  x022_say(0x59,0x80);
  x022_actor_turn_toward(0,0x59);
  x022_actor_turn_toward(1,0x59);
  x022_actor_boing(1,2);
  x022_say(1,0x80);
  x022_actor_set_anim(0x59,3);
  x022_actor_wait_anim(0x59);
  x022_say(0x59,0x80);
  x022_actor_set_speed(0x59,0x20000,0x10000);
  x022_actor_turn_to(0x59,0);
  x022_wait(0xf);
  x022_actor_set_anim(0x59,2);
  x022_actor_walk_to(0x59,0x4000000,0x3000000);
  x022_actor_wait_move(0x59);
  x022_actor_set_anim(0x59,1);
  x022_wait(0x1e);
  x022_actor_set_anim(0x59,5);
  x022_wait(0xf);
  x022_say_keep(0x59,0x80);
  iVar1 = x022_ask_yes_no(0,0);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x989;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x98a;
  }
  x022_say(0x59,0x80);
  (*(volatile u32 *)0x06023B04) = 0x98b;
  x022_say(0,0x80);
  x022_actor_set_anim(0x59,6);
  x022_wait(0xf);
  x022_actor_set_anim(0x59,3);
  x022_actor_wait_anim(0x59);
  x022_wait(0xf);
  x022_actor_set_anim(0x59,2);
  x022_actor_walk_to(0x59,0x4000000,0x3200000);
  x022_actor_wait_move(0x59);
  x022_actor_set_anim(0x59,1);
  x022_wait(0x1e);
  x022_actor_set_anim(0x59,5);
  x022_wait(0xf);
  x022_say(0x59,0x80);
  x022_actor_set_anim(0x59,6);
  x022_wait(0xf);
  x022_actor_set_anim(0x59,2);
  x022_actor_walk_to(0x59,0x4000000,0x4700000);
  x022_wait(0x3c);
  *(*(u16 *volatile *)0x0603CA80) = 0xec00;
  x022_camera_follow(0,1);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x8000;
  x022_wait(0x3c);
  x022_actors_face_each_other(0,1);
  x022_wait(0x1e);
  x022_actor_set_anim(1,2);
  x022_actor_walk_to(1,0x4100000,0x2500000);
  x022_actor_wait_move(1);
  x022_actor_set_anim(1,1);
  x022_actor_set_pos(1,0x10000000,0x10000000);
  x022_actor_set_pos(0x59,0x10000000,0x10000000);
  x002_cutscene_end();
  return;
}

ORIG(0x0606063C) void f_0606063C(uint param_1,short param_2,short param_3)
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
    x003_msg_window(0x9da,0xa0,0x90,1);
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
    x003_msg_window((int)param_3 + 0x9d9,0xa0,0x90,1);
  }
  return;
}

ORIG(0x06060928) void f_06060928(int param_1)
{
  uint uVar1;
  int iVar2;
  
  if (param_1 == -1) {
    uVar1 = s1st_rand16();
    param_1 = *(int *)(uVar1 * 4 +
                       ((int)uVar1 / 3 + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0)) *
                       -0xc + 0x60619b0) + 0x9d9;
  }
  (*(volatile u32 *)0x06023B04) = param_1;
  x022_say(-1,0x80);
  iVar2 = x002_flag_clear(0x141);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_06060094 ((s32 (*)())FN(0x06060094))
#define f_0606010C ((s32 (*)())FN(0x0606010C))
void f_0605E294(void);
void f_0605E330(void);
void f_0605E3C0(void);
void f_0605E450(void);
void f_0605E4BC(void);
void f_0605E528(void);
void f_0605E594(void);
void f_0605E600(void);

ORIG(0x0605E294) void f_0605E294(void)
{
  x002_cutscene_begin();
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  f_06060094(0xf8,0x60617ac);
  f_06060094(0xf9,0x606177c);
  f_0606010C(0xf9);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x6200000,0x2e00000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E330) void f_0605E330(void)
{
  x002_cutscene_begin();
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  f_06060094(0x9b,0x60617ac);
  f_06060094(0x9a,0x606177c);
  f_0606010C(0x9a);
  f_060601C4(0x9b,0x10000000,0x10000000);
  f_060601C4(0x9a,0x10000000,0x10000000);
  x002_flag_set(0x201);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E3C0) void f_0605E3C0(void)
{
  x002_cutscene_begin();
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  f_06060094(0x15e,0x60617ac);
  f_06060094(0x15f,0x606177c);
  f_0606010C(0x15f);
  f_060601C4(0x15e,0x10000000,0x10000000);
  f_060601C4(0x15f,0x10000000,0x10000000);
  x002_flag_set(0x202);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E450) void f_0605E450(void)
{
  x002_cutscene_begin();
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  f_06060094(0x98,0x606177c);
  f_0606010C(0x98);
  f_060601C4(0x98,0x10000000,0x10000000);
  x002_flag_set(0x203);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E4BC) void f_0605E4BC(void)
{
  x002_cutscene_begin();
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  f_06060094(0x99,0x606177c);
  f_0606010C(0x99);
  f_060601C4(0x99,0x10000000,0x10000000);
  x002_flag_set(0x204);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E528) void f_0605E528(void)
{
  x002_cutscene_begin();
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
  f_06060094(0x8f,0x60617ac);
  f_0606010C(0x8f);
  f_060601C4(0x8f,0x10000000,0x10000000);
  x002_flag_set(0x205);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E594) void f_0605E594(void)
{
  x002_cutscene_begin();
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
  f_06060094(0xd3,0x60617ac);
  f_0606010C(0xd3);
  f_060601C4(0xd3,0x10000000,0x10000000);
  x002_flag_set(0x206);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E600) void f_0605E600(void)
{
  x002_cutscene_begin();
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  f_06060094(0xd5,0x60617ac);
  f_0606010C(0xd5);
  f_060601C4(0xd5,0x10000000,0x10000000);
  x002_flag_set(0x207);
  x002_cutscene_end();
  return;
}

