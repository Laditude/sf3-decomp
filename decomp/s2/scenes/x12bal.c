/* X12BAL.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x005_camera_shake ((s32 (*)())0x0603CAB0)
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0605FF34 ((s32 (*)())FN(0x0605FF34))
#define f_0605FFAC ((s32 (*)())FN(0x0605FFAC))
void f_0605E074(void);
void f_0605E128(void);
void f_0605E1DC(void);
void f_0605E294(void);
void f_0605E34C(void);
void f_0605E400(void);
void f_0605E4B8(void);
void f_0605E570(void);
int f_0605E624(void);
void f_0605E650(void);
void f_0605E6F4(void);
void f_0605E798(void);
void f_0605E850(void);
void f_0605E908(void);
uint f_0605EA2C(void);
undefined4 f_0605EAC0(void);
void f_0605EAF4(void);
int f_0605EE70(void);
void f_0605EEC4(void);
int f_0605EF44(void);
void f_0605EF98(void);
int f_0605F018(void);
int f_0605F06C(void);
int f_0605F0DC(void);

ORIG(0x0605E074) void f_0605E074(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(2);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  s1st_sound_cmd(0x234);
  f_0605FF34(0x5b,0x6061278);
  f_0605FFAC(0x5b);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x5580000,0x3700000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E128) void f_0605E128(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(4);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  s1st_sound_cmd(0x234);
  f_0605FF34(0x39,0x6061278);
  f_0605FFAC(0x39);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x5800000,0x4d00000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 4;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E1DC) void f_0605E1DC(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(3);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xe000;
  s1st_sound_cmd(0x234);
  f_0605FF34(0x9a,0x6061278);
  f_0605FFAC(0x9a);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x3100000,0x3c00000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 3;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E294) void f_0605E294(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(0x10);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  s1st_sound_cmd(0x234);
  f_0605FF34(0x117,0x6061278);
  f_0605FFAC(0x117);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x2c00000,0x4100000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0x10;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E34C) void f_0605E34C(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(7);
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  s1st_sound_cmd(0x234);
  f_0605FF34(0x2e,0x6061278);
  f_0605FFAC(0x2e);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x4100000,0x4800000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 7;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E400) void f_0605E400(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(8);
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  s1st_sound_cmd(0x234);
  f_0605FF34(0x96,0x606129c);
  f_0605FFAC(0x96);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x3100000,0x2d00000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 8;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E4B8) void f_0605E4B8(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(9);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xe000;
  s1st_sound_cmd(0x234);
  f_0605FF34(0xa1,0x606129c);
  f_0605FFAC(0xa1);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x2c00000,0x2b00000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 9;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E570) void f_0605E570(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(10);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  s1st_sound_cmd(0x234);
  f_0605FF34(0x49,0x6061278);
  f_0605FFAC(0x49);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x5600000,0x4100000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 10;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E624) int f_0605E624(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  s1st_sound_cmd(0x236);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E650) void f_0605E650(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(0xb);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
  x022_wait(0x1e);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x2a00000,0x4a00000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  s1st_sound_cmd(0x20c);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xb;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E6F4) void f_0605E6F4(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(0xc);
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  x022_wait(0x1e);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x5b00000,0x2800000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  s1st_sound_cmd(0x20c);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xc;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E798) void f_0605E798(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(0xd);
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  s1st_sound_cmd(0x234);
  f_0605FF34(0x9e,0x6061278);
  f_0605FFAC(0x9e);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x3d00000,0x2800000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xd;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E850) void f_0605E850(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(0xe);
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  s1st_sound_cmd(0x234);
  f_0605FF34(0x9f,0x6061278);
  f_0605FFAC(0x9f);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x4700000,0x2a00000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xe;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E908) void f_0605E908(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x824);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x96d;
    x022_say(0x44,0x80);
    x022_actor_set_anim(0x14,2);
    x022_actor_walk_to(0x14,0x4200000,0x2100000);
    x022_actor_wait_move(0x14);
    x022_actor_set_anim(0x14,1);
  }
  else {
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605EA2C) uint f_0605EA2C(void)
{
  uint uVar1;
  int a0;
  
  uVar1 = s1st_rand_n(100);
  if (((int)uVar1 < 10) &&
     (a0 = x005_obj_create(0x1188,0x2700000,0xfff00000,0x3cb0000), uVar1 = 0, a0 != 0)) {
    x005_obj_set_anim(a0,1);
    x005_obj_set_script(a0,0x60617d0);
    *(undefined1 *)(a0 + 0x5d) = 0;
    *(undefined1 *)(a0 + 0x61) = 0;
    *(dword *)(a0 + 0x70) = FN(0x0605E998);
    *(byte *)(a0 + 0x62) = *(byte *)(a0 + 0x62) | 2;
    uVar1 = (int)*(char *)(a0 + 0x5c) | 0x40;
    *(char *)(a0 + 0x5c) = (char)uVar1;
  }
  return uVar1;
}

ORIG(0x0605EAC0) undefined4 f_0605EAC0(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x820);
  if (iVar1 == 0) {
    f_0605EAF4();
    x002_flag_set(0x820);
  }
  return 0;
}

ORIG(0x0605EAF4) void f_0605EAF4(void)
{
  x002_cutscene_begin();
  x022_load_char_sprites(0x60617dc,0x278000);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  s1st_load_wait();
  x022_portrait_preload(0x14);
  x022_portrait_preload(0x15);
  x022_portrait_preload(0x44);
  s1st_task_add(FN(0x0605EA2C),0x100);
  s1st_sound_cmd(0x223);
  x022_fade_color(0xff,0,0);
  x005_camera_shake(0x30000,3);
  x022_wait(1);
  x022_fade_color(0,0,0);
  x022_wait(0xf);
  x005_camera_shake(0,0);
  x022_actor_boing(0x14,2);
  x022_wait(0x14);
  x022_actors_add(0x60615a8);
  x022_actor_set_pos(0x15,0x4200000,0x1f00000);
  x022_actor_set_pos(0x44,0x4200000,0x1f00000);
  x022_actor_set_anim(0x15,2);
  x022_actor_walk_to(0x15,0x4000000,0x1d00000);
  x022_actor_set_anim(0x44,2);
  x022_actor_walk_to(0x44,0x4400000,0x1d00000);
  x022_actor_wait_move(0x44);
  x022_actor_set_anim(0x44,1);
  x022_actor_run_script_tgt(0x15,0x10014,0x6061c78);
  x022_actor_run_script_tgt(0x44,0x10014,0x6061c78);
  x022_wait(5);
  x022_actor_run_script_tgt(0x14,0x10044,0x6061c78);
  x022_wait(10);
  x022_actor_run_script_tgt(0x14,0x10015,0x6061c78);
  x022_wait(0x14);
  x022_actor_run_script_tgt(0x14,0x10045,0x6061c78);
  x022_actor_run_script_tgt(0x15,0x10045,0x6061c78);
  x022_actor_run_script_tgt(0x44,0x10045,0x6061c78);
  x022_wait(10);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xf000;
  x022_camera_move(0x2700000,-1,0x3cb0000,1);
  x022_camera_wait();
  x022_wait(0x3c);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8800;
  x022_camera_move(0x4200000,-1,0x1f00000,1);
  x022_camera_wait();
  (*(volatile u32 *)0x06023B04) = 0x966;
  x022_say(0x14,0x80);
  x022_actor_set_anim(0x44,4);
  x022_actor_wait_anim(0x44);
  x022_say(0x44,0x80);
  x022_actor_run_script_tgt(0x14,0x10015,0x6061c78);
  x022_actor_run_script_tgt(0x15,0x10014,0x6061c78);
  x022_wait(0x1e);
  x022_actor_run_script_tgt(0x14,0x10045,0x6061c78);
  x022_actor_run_script_tgt(0x15,0x10045,0x6061c78);
  x022_say(0x15,0x80);
  x022_actor_boing(0x44,1);
  x022_wait(10);
  x022_say(0x44,0x80);
  x022_actor_run_script_tgt(0x15,0x10014,0x6061c78);
  x022_wait(0xf);
  x022_actor_set_anim(0x15,4);
  x022_actor_wait_anim(0x15);
  x022_say(0x15,0x80);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_say(0x14,0x80);
  x022_actor_set_anim(0x44,3);
  x022_actor_wait_anim(0x44);
  x022_say(0x44,0x80);
  x022_actor_stop(0x14);
  x022_actor_stop(0x15);
  x022_actor_stop(0x44);
  x022_actor_set_anim(0x15,2);
  x022_actor_walk_to(0x15,0x4200000,0x1f00000);
  x022_actor_wait_move(0x15);
  x022_actor_set_anim(0x15,1);
  x022_actor_set_pos(0x15,0x10000000,0x10000000);
  x022_actor_set_anim(0x44,2);
  x022_actor_walk_to(0x44,0x4200000,0x1f00000);
  x022_actor_wait_move(0x44);
  x022_actor_set_anim(0x44,1);
  x022_actor_set_pos(0x44,0x10000000,0x10000000);
  x002_cutscene_end();
  x002_play_scene_music();
  return;
}

ORIG(0x0605EE70) int f_0605EE70(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x96e;
  x022_actors_face_each_other(0x3d,0x14);
  x022_say(0x3d,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605EEC4) void f_0605EEC4(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x96f;
  x022_actors_face_each_other(0x3e,0x14);
  x022_say_keep(0x3e,0x80);
  iVar1 = x022_ask_yes_no(0x14,0);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x970;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x971;
  }
  x022_say(0x3e,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605EF44) int f_0605EF44(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x972;
  x022_actors_face_each_other(0x3f,0x14);
  x022_say(0x3f,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605EF98) void f_0605EF98(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x973;
  x022_actors_face_each_other(0x40,0x14);
  x022_say_keep(0x40,0x80);
  iVar1 = x022_ask_yes_no(0x14,0);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x974;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x975;
  }
  x022_say(0x40,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605F018) int f_0605F018(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x976;
  x022_actors_face_each_other(0x41,0x14);
  x022_say(0x41,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605F06C) int f_0605F06C(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x405);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x978;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x977;
  }
  x022_actors_face_each_other(0x42,0x14);
  x022_say(0x42,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605F0DC) int f_0605F0DC(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x979;
  x022_actors_face_each_other(0x43,0x14);
  x022_say(0x43,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605E998(int param_1);

ORIG(0x0605E998) void f_0605E998(int param_1)
{
  int pipe_sh0;
  int iVar1;
  int iVar2;

  
  iVar2 = *(int *)(param_1 + 0x1c);
  *(dword *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) - 0x10000;
  pipe_sh0 = iVar2;
  if (iVar2 < 0) {
    iVar2 = iVar2 + 0x7f;
  }
  iVar2 = (s32)(iVar2) >> 7;
  *(int *)(param_1 + 0x1c) = pipe_sh0 + iVar2;
  *(int *)(param_1 + 0x20) = *(int *)(param_1 + 0x20) + iVar2;
  *(int *)(param_1 + 0x24) = *(int *)(param_1 + 0x24) + iVar2;
  iVar2 = s1st_rand16();
  if (iVar2 < 0) {
    iVar2 = iVar2 + 0x1f;
  }
  *(short *)(param_1 + 10) = *(short *)(param_1 + 10) + (short)(iVar2 >> 5);
  iVar2 = s1st_rand16();
  iVar1 = s1st_rand16();
  *(int *)(param_1 + 0x28) = *(int *)(param_1 + 0x28) + 0x2000 + (iVar2 - iVar1) * 2;
  iVar2 = s1st_rand16();
  iVar1 = s1st_rand16();
  *(int *)(param_1 + 0x30) = *(int *)(param_1 + 0x30) + (iVar2 - iVar1) * 2;
  return;
}

