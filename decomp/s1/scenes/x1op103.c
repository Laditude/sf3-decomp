/* X1OP103.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_06060E34 ((s32 (*)())FN(0x06060E34))
#define f_06060EAC ((s32 (*)())FN(0x06060EAC))
#define f_06060F64 ((s32 (*)())FN(0x06060F64))
void f_0605E0D8(void);
void f_0605E1E0(void);
void f_0605E2B4(void);
void f_0605E388(void);
void f_0605E454(void);
void f_0605E4C0(void);
void f_0605E52C(void);
void f_0605E598(void);
void f_0605E604(void);
undefined4 f_0605E758(void);
void f_0605F984(void);
void f_060613DC(uint param_1,short param_2,short param_3);
void f_060616C8(int param_1);

ORIG(0x0605E0D8) void f_0605E0D8(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x022_actor_get(0);
  if (0xdffe < (ushort)(*(short *)(iVar1 + 8) + 0xefffU)) {
    *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
    f_06060E34(0x1f5,0x606234c);
    f_06060E34(0x1f7,0x606231c);
    f_06060EAC(0x1f7);
    f_06060F64(0x1f5,0x10000000,0x10000000);
    f_06060F64(0x1f7,0x10000000,0x10000000);
    x002_flag_set(0x201);
  }
  if ((ushort)(*(short *)(iVar1 + 8) + 0x9000U) < 0x2001) {
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
    f_06060E34(0x1f5,0x606231c);
    f_06060E34(0x1f7,0x606234c);
    f_06060EAC(0x1f7);
    f_06060F64(0x1f5,0x10000000,0x10000000);
    f_06060F64(0x1f7,0x10000000,0x10000000);
    x002_flag_set(0x201);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605E1E0) void f_0605E1E0(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x022_actor_get(0);
  if ((ushort)(*(short *)(iVar1 + 8) + 0xd000U) < 0x2001) {
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
    f_06060E34(0x1fb,0x606234c);
    f_06060EAC(0x1fb);
    f_06060F64(0x1fb,0x10000000,0x10000000);
    x002_flag_set(0x202);
  }
  if ((ushort)(*(short *)(iVar1 + 8) + 0x5000U) < 0x2001) {
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
    f_06060E34(0x1fb,0x606231c);
    f_06060EAC(0x1fb);
    f_06060F64(0x1fb,0x10000000,0x10000000);
    x002_flag_set(0x202);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605E2B4) void f_0605E2B4(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x022_actor_get(0);
  if ((ushort)(*(short *)(iVar1 + 8) + 0xd000U) < 0x2001) {
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
    f_06060E34(0x1f9,0x606234c);
    f_06060EAC(0x1f9);
    f_06060F64(0x1f9,0x10000000,0x10000000);
    x002_flag_set(0x203);
  }
  if ((ushort)(*(short *)(iVar1 + 8) + 0x5000U) < 0x2001) {
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
    f_06060E34(0x1f9,0x606231c);
    f_06060EAC(0x1f9);
    f_06060F64(0x1f9,0x10000000,0x10000000);
    x002_flag_set(0x203);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605E388) void f_0605E388(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x022_actor_get(0);
  if (0xdffe < (ushort)(*(short *)(iVar1 + 8) + 0xefffU)) {
    *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
    f_06060E34(0x1fd,0x606234c);
    f_06060EAC(0x1fd);
    f_06060F64(0x1fd,0x10000000,0x10000000);
    x002_flag_set(0x204);
  }
  if ((ushort)(*(short *)(iVar1 + 8) + 0x9000U) < 0x2001) {
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
    (*(volatile u32 *)0x06023B04) = 0x9c8;
    x022_say(-1,0x80);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605E454) void f_0605E454(void)
{
  x002_cutscene_begin();
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  f_06060E34(0x1ed,0x606234c);
  f_06060EAC(0x1ed);
  f_06060F64(0x1ed,0x10000000,0x10000000);
  x002_flag_set(0x205);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E4C0) void f_0605E4C0(void)
{
  x002_cutscene_begin();
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
  f_06060E34(0x1e6,0x606234c);
  f_06060EAC(0x1e6);
  f_06060F64(0x1e6,0x10000000,0x10000000);
  x002_flag_set(0x206);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E52C) void f_0605E52C(void)
{
  x002_cutscene_begin();
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  f_06060E34(0x1ef,0x606234c);
  f_06060EAC(0x1ef);
  f_06060F64(0x1ef,0x10000000,0x10000000);
  x002_flag_set(0x207);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E598) void f_0605E598(void)
{
  x002_cutscene_begin();
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  f_06060E34(499,0x606234c);
  f_06060EAC(499);
  f_06060F64(499,0x10000000,0x10000000);
  x002_flag_set(0x208);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E604) void f_0605E604(void)
{
  x002_cutscene_begin();
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  f_06060E34(0x1f0,0x606234c);
  f_06060EAC(0x1f0);
  f_06060F64(0x1f0,0x10000000,0x10000000);
  x002_flag_set(0x209);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E758) undefined4 f_0605E758(void)
{
  int iVar1;
  
  x002_flag_clear(0x201);
  x002_flag_clear(0x202);
  x002_flag_clear(0x203);
  x002_flag_clear(0x204);
  x002_flag_clear(0x205);
  x002_flag_clear(0x206);
  x002_flag_clear(0x207);
  x002_flag_clear(0x208);
  x002_flag_clear(0x209);
  x002_flag_set(0x300);
  x002_cutscene_begin();
  x022_camera_follow(1,0);
  x022_wait(1);
  x022_portrait_preload(0x3d);
  x022_portrait_preload(0x3f);
  x022_portrait_preload(0x3e);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  s1st_sound_cmd(0x248);
  x022_actor_run_script(1,0x60619b8);
  (*(volatile u32 *)0x06023B04) = 0x966;
  x022_say(0x3d,0x80);
  x022_actor_stop(1);
  x022_actor_hop(1,1);
  x022_actor_turn_toward(1,0x3d);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xe800;
  x022_camera_follow(0x3f,1);
  x022_actor_set_anim(1,3);
  x022_actor_wait_anim(1);
  x022_wait(0xf);
  x022_actor_turn_toward(0x3f,0x3d);
  x022_wait(10);
  x022_say(0x3f,0x80);
  x022_actor_set_anim(0x3f,4);
  x022_actor_wait_anim(0x3f);
  x022_say(0x3f,0x80);
  x022_wait(0x1e);
  x022_actor_set_anim(0x3e,4);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_turn_toward(0x3f,0x3e);
  x022_actor_set_anim(0x3f,4);
  x022_actor_wait_anim(0x3f);
  x022_say(0x3f,0x80);
  x022_actor_boing(0x3d,2);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3d,0x3f);
  x022_say(0x3d,0x80);
  x022_actor_set_anim(0x3e,3);
  x022_wait(2);
  x022_actor_set_anim(0x3f,3);
  x022_actor_wait_anim(0x3f);
  x022_wait(0x14);
  x022_actors_face_each_other(1,0);
  x022_wait(0x1d);
  x022_actor_turn_toward(1,0x3f);
  x022_actor_turn_toward(0,0x3f);
  x022_say(1,0x80);
  x022_actor_turn_toward(0x3e,1);
  x022_wait(0x14);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_actor_turn_to(0x3e,-0x8000);
  x022_say(0x3e,0x80);
  x022_actor_set_anim(0x3e,4);
  x022_actor_wait_anim(0x3e);
  x022_actor_turn_toward(0,0x3e);
  x022_actor_turn_toward(1,0x3e);
  x022_say(0x3e,0x80);
  x022_actor_set_anim(0x3f,4);
  x022_actor_wait_anim(0x3f);
  x022_actor_turn_toward(0x3f,0x3e);
  x022_say(0x3f,0x80);
  x022_actor_set_anim(0x3e,3);
  x022_wait(2);
  x022_actor_set_anim(1,3);
  x022_wait(4);
  x022_actor_set_anim(0,3);
  x022_wait(3);
  x022_actor_set_anim(0x3e,3);
  x022_wait(10);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_boing(0x3e,1);
  x022_wait(5);
  x022_actor_turn_toward(0x3e,0x3d);
  x022_say(0x3e,0x80);
  x022_actor_boing(0x3f,2);
  x022_wait(10);
  x022_actor_turn_toward(0x3f,0x3d);
  x022_actor_boing(0x3d,1);
  x022_wait(5);
  x022_say(0x3d,0x80);
  x022_actor_set_anim(0x3f,3);
  x022_actor_wait_anim(0x3f);
  x022_say(0x3f,0x80);
  x022_actor_turn_toward(0x3d,0x3f);
  x022_wait(0x14);
  x022_actor_set_anim(0x3d,3);
  x022_wait(2);
  x022_actor_set_anim(0x3f,3);
  x022_actor_wait_anim(0x3f);
  x022_wait(0x19);
  x022_actors_face_each_other(1,0);
  x022_wait(0x1d);
  x022_actor_turn_toward(1,0x3f);
  x022_actor_turn_toward(0,0x3f);
  x022_wait(0xe);
  x022_say(0x40,0x80);
  x022_camera_set_speed(0x10000,0x8000);
  x022_camera_move(0xa00000,-1,0x7600000,1);
  iVar1 = (*(volatile u32 *)0x0603CA80);
  *(word *)((*(volatile u32 *)0x0603CA80) + 0x14) = 0x800;
  *(word *)(iVar1 + 2) = 0x2800;
  x022_actor_run_script_tgt(0x3e,0x10040,0x6061c9c);
  x022_actor_run_script_tgt(0x3d,0x10040,0x6061c9c);
  x022_actor_run_script_tgt(0x3f,0x10040,0x6061c9c);
  x022_actor_run_script_tgt(1,0x10040,0x6061c9c);
  x022_actor_run_script_tgt(0,0x10040,0x6061c9c);
  f_06060E34(0x1fb,0x606234c);
  f_06060EAC(0x1fb);
  f_06060F64(0x1fb,0x10000000,0x10000000);
  x022_actor_set_speed(0x40,0x16666,0xb333);
  x022_actor_set_anim(0x40,2);
  x022_actor_walk_to(0x40,0x10e0000,0x7ad0000);
  x022_actor_wait_move(0x40);
  x022_actor_set_anim(0x40,1);
  x022_actor_set_anim(0x40,2);
  x022_actor_walk_to(0x40,0xf20000,0x7730000);
  x022_actor_wait_move(0x40);
  x022_actor_set_anim(0x40,1);
  x022_actor_set_anim(0x3e,3);
  x022_wait(10);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  x022_wait(0x14);
  x022_actor_set_speed(0x3d,0x19999,0xcccc);
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0xc00000,0x7310000);
  x022_wait(2);
  x022_actor_set_anim(0x40,2);
  x022_actor_walk_to(0x40,0xbf0000,0x7650000);
  x022_wait(0xf);
  x022_actor_set_speed(0x3f,0x18000,0xc000);
  x022_actor_set_anim(0x3f,2);
  x022_actor_walk_to(0x3f,0x800000,0x7310000);
  x022_wait(3);
  x022_actor_set_anim(0x3d,1);
  x022_actor_wait_move(0x40);
  x022_actor_set_anim(0x40,1);
  x022_actor_set_anim(0x3f,1);
  x022_actor_turn_toward(0x40,0x3d);
  x022_wait(10);
  x022_actor_set_anim(0x3d,3);
  x022_wait(10);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  x022_wait(10);
  x022_actor_set_speed(0x3e,0x13333,0x9999);
  x022_actor_set_anim(0x3e,2);
  x022_actor_walk_to(0x3e,0xf00000,0x74f0000);
  x022_actor_wait_move(0x3e);
  x022_actor_set_anim(0x3e,1);
  x022_wait(5);
  x022_actor_set_anim(0x40,2);
  x022_actor_walk_to(0x40,0xa00000,0x7600000);
  x022_actor_wait_move(0x40);
  x022_actor_set_anim(0x40,1);
  x022_actor_turn_toward(0x40,0);
  x022_wait(10);
  x022_actor_set_anim(0,3);
  x022_wait(3);
  x022_actor_set_anim(1,3);
  x022_wait(10);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  x022_wait(0x14);
  (*(volatile u32 *)0x06023B04) = 0x975;
  x022_say(0x40,0x80);
  x022_actor_boing(0,1);
  x022_wait(10);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  x022_say(0x40,0x80);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_boing(0,1);
  x022_wait(5);
  x022_actor_turn_toward(0x40,0x3d);
  x022_say(0x40,0x80);
  x022_actor_boing(0,1);
  x022_wait(10);
  x022_actor_set_anim(0x3f,4);
  x022_actor_wait_anim(0x3f);
  x022_say(0x3f,0x80);
  x022_actor_turn_toward(0x40,0x3f);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  x022_wait(0xf);
  x022_actor_turn_toward(0x40,0x3d);
  x022_say(0x40,0x80);
  x022_actor_set_anim(0x3e,3);
  x022_actor_set_anim(0x3f,3);
  x022_actor_wait_anim(0x3f);
  x022_wait(5);
  x022_actor_boing(0x3d,1);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_actor_set_anim(0x40,4);
  x022_actor_wait_anim(0x40);
  x022_say(0x40,0x80);
  x022_actor_turn_toward(0x40,1);
  x022_actor_set_anim(1,4);
  x022_actor_wait_anim(1);
  x022_actor_stop(1);
  x022_actor_turn_toward(1,0x3d);
  x022_say(1,0x80);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  x022_actor_set_anim(1,3);
  x022_actor_wait_anim(1);
  x022_actor_turn_toward(1,0);
  x022_wait(10);
  x022_actor_set_anim(0,3);
  x022_actor_wait_anim(0);
  x022_say(0,0x80);
  x022_actor_turn_to(0x40,0);
  x022_say(0x40,0x80);
  x022_actor_boing(0x3f,1);
  x022_wait(6);
  x022_say(0x3f,0x80);
  x022_actor_turn_toward(0x40,0x3d);
  x022_wait(3);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  x022_say(0x40,0x80);
  x022_actor_set_anim(0x3e,4);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_boing(0x40,1);
  x022_wait(1);
  x022_actor_boing(0,1);
  x022_wait(6);
  x022_actor_stop(0);
  x022_actor_turn_toward(0,1);
  x022_say(0,0x80);
  x022_actor_turn_toward(1,0);
  x022_say(1,0x80);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  x022_actor_boing(0x40,1);
  x022_wait(6);
  x022_say(0x40,0x80);
  x022_actor_set_anim(0x40,4);
  x022_actor_wait_anim(0x40);
  x022_wait(0x1e);
  x022_actor_set_anim(0x40,2);
  x022_actor_walk_to(0x40,0xa40000,0x7800000);
  x022_actor_wait_move(0x40);
  x022_actor_set_anim(0x40,1);
  x022_actor_set_anim(0x40,7);
  x022_actor_set_speed(0x40,0x6666,0x3333);
  x022_actor_walk_to(0x40,0xa40000,0x78a0000);
  x022_actor_wait_move(0x40);
  x022_actor_set_anim(1,4);
  x022_actor_wait_anim(1);
  x022_wait(6);
  x022_actor_turn_toward(1,0);
  x022_say(1,0x80);
  x022_actor_set_anim(0x3e,4);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_boing(1,1);
  x022_wait(6);
  x022_actor_turn_toward(1,0x40);
  x022_say(1,0x80);
  x022_actor_boing(0x40,1);
  x022_wait(6);
  x022_say(0x40,0x80);
  x022_actor_boing(0,1);
  x022_wait(5);
  x022_actor_turn_toward(0,0x40);
  x022_say(0,0x80);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_turn_toward(0x3f,0);
  x022_actor_set_anim(0x3f,4);
  x022_actor_wait_anim(0x3f);
  x022_say(0x3f,0x80);
  x022_actor_set_anim(0x40,9);
  x022_actor_wait_anim(0x40);
  x022_say(0x40,0x80);
  x022_actor_boing(0x3d,1);
  x022_actor_boing(0x3e,1);
  x022_wait(1);
  x022_actor_boing(0,1);
  x022_actor_boing(1,1);
  x022_wait(5);
  x022_actor_boing(0x3f,1);
  x022_wait(5);
  x022_actor_stop(0x3f);
  x022_actor_turn_toward(0x3f,0x3d);
  x022_wait(10);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_stop(0x3d);
  x022_actor_stop(0x3e);
  x022_actor_turn_toward(0x3d,0x3e);
  x022_wait(10);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_wait(10);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_actor_turn_toward(0x3e,0x40);
  x022_say(0x3e,0x80);
  x022_actor_set_anim(0x3f,3);
  x022_actor_set_anim(0x3d,3);
  x022_actor_set_anim(0,3);
  x022_actor_set_anim(1,3);
  x022_actor_set_anim(0x40,8);
  x022_actor_wait_anim(0x40);
  x022_actor_run_script_tgt(0x3d,0x1003e,0x6061c9c);
  x022_actor_run_script_tgt(0x3f,0x1003e,0x6061c9c);
  x022_actor_run_script_tgt(1,0x1003e,0x6061c9c);
  x022_actor_run_script_tgt(0,0x1003e,0x6061c9c);
  s1st_sound_cmd(0x236);
  x022_wait(10);
  x022_actor_stop(0x3f);
  x022_actor_turn_toward(0x3f,0x40);
  x022_wait(0x1e);
  x022_actor_turn_to(0x3f,-0x8000);
  x022_say(0x3f,0x80);
  x022_say(2,0x80);
  x022_actor_stop(0);
  x022_actor_stop(1);
  x022_actors_face_each_other(0,1);
  x022_wait(0x1e);
  x022_say(2,0x80);
  x022_actor_stop(0x3d);
  x022_actors_face_each_other(0x3d,0x3e);
  x022_actor_turn_toward(0x3f,0x40);
  x022_wait(10);
  x022_actor_set_anim(0x3f,4);
  x022_actor_wait_anim(0x3f);
  x022_say(0x3f,0x80);
  x022_actor_set_anim(0x40,8);
  x022_actor_wait_anim(0x40);
  x022_wait(5);
  x022_actor_walk_to(0x40,0xa40000,0x77e0000);
  x022_actor_set_anim(0x40,10);
  x022_actor_wait_move(0x40);
  x022_say(0x40,0x80);
  x022_actor_run_script_tgt(0x3e,0x10041,0x6061c9c);
  x022_actor_run_script_tgt(0x3d,0x10041,0x6061c9c);
  x022_actor_run_script_tgt(0x3f,0x10041,0x6061c9c);
  x022_actor_run_script_tgt(1,0x10041,0x6061c9c);
  x022_actor_run_script_tgt(0,0x10041,0x6061c9c);
  x022_camera_move(0x940000,-1,0x7160000,1);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x6e00;
  x022_wait(0x1e);
  f_06060E34(0x1f5,0x606231c);
  f_06060E34(0x1f7,0x606234c);
  f_06060EAC(0x1f7);
  f_06060F64(0x1f5,0x10000000,0x10000000);
  f_06060F64(0x1f7,0x10000000,0x10000000);
  x022_actor_set_speed(2,0x1b333,0xd999);
  x022_actor_set_anim(2,2);
  x022_actor_walk_to(2,0xa00000,0x6cc0000);
  x022_actor_wait_move(2);
  x022_actor_set_anim(2,1);
  x022_wait(10);
  x022_actor_set_anim(2,3);
  x022_actor_wait_anim(2);
  x022_wait(10);
  x022_actor_run_script_tgt(2,0x10041,0x6061c9c);
  x022_wait(0x14);
  x022_actor_set_anim(2,2);
  x022_actor_walk_to(2,0xd00000,0x6cc0000);
  x022_actor_set_speed(0x41,0x18000,0xc000);
  x022_actor_set_anim(0x41,2);
  x022_actor_walk_to(0x41,0xa00000,0x6ea0000);
  x022_actor_wait_move(0x41);
  x022_actor_set_anim(0x41,1);
  x022_actor_set_speed(2,0x20000,0x10000);
  x022_actor_stop(2);
  x022_actor_turn_toward(2,0x40);
  x022_wait(10);
  x022_actor_set_anim(2,3);
  x022_actor_wait_anim(2);
  x022_wait(0x14);
  x022_actor_run_script(2,0x6061a44);
  x022_wait(0x1e);
  x022_actor_set_anim(0x41,3);
  x022_actor_wait_anim(0x41);
  (*(volatile u32 *)0x06023B04) = 0x997;
  x022_say(0x41,0x80);
  x022_actor_stop(0x40);
  x022_actor_stop(0x3f);
  x022_actors_face_each_other(0x40,0x3f);
  x022_wait(0x14);
  x022_actor_turn_toward(0x40,0x41);
  x022_actor_turn_toward(0x3f,0x41);
  x022_say(0x3f,0x80);
  x022_actor_set_anim(0x41,3);
  x022_actor_wait_anim(0x41);
  x022_say(0x41,0x80);
  x022_actor_set_anim(0x41,3);
  x022_actor_wait_anim(0x41);
  x022_actor_turn_toward(0x3f,0x40);
  x022_actor_set_anim(0x3f,4);
  x022_actor_wait_anim(0x3f);
  x022_actor_turn_toward(0x3f,0x41);
  x022_say(0x3f,0x80);
  x022_actor_boing(0x3d,1);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_actor_set_anim(0x40,4);
  x022_actor_wait_anim(0x40);
  x022_say(0x40,0x80);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  x022_say(0x40,0x80);
  x022_actor_run_script_tgt(0x41,0x10040,0x6061c9c);
  x022_actor_set_speed(0x40,0x20000,0x10000);
  x022_actor_set_anim(0x40,2);
  x022_actor_walk_to(0x40,0xaa0000,0x73e0000);
  x022_wait(0x1e);
  x022_actor_boing(0x3f,2);
  x022_wait(10);
  x022_actor_run_script_tgt(0x3f,0x10040,0x6061c9c);
  x022_say(0x3f,0x80);
  x022_actor_set_anim(0x40,1);
  x022_actor_boing(0x40,1);
  x022_wait(0x14);
  x022_actor_turn_toward(0x40,0x3f);
  x022_wait(0x14);
  x022_actor_turn_toward(0x40,0x3e);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  x022_say(0x40,0x80);
  x022_actor_boing(0x3e,1);
  x022_wait(2);
  x022_actor_boing(0x3d,1);
  x022_wait(5);
  x022_actor_set_speed(0x3d,0x20000,0x10000);
  x022_actor_turn_toward(0x3d,0x40);
  x022_say(0x3d,0x80);
  x022_actor_turn_toward(0x40,0x3d);
  x022_actor_set_anim(0x40,4);
  x022_actor_wait_anim(0x40);
  x022_say(0x40,0x80);
  x022_actor_boing(0x3d,1);
  x022_wait(0x1e);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_actor_run_script_tgt(0x3d,0x10040,0x6061c9c);
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0xc60000,0x71c0000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d,1);
  x022_actor_turn_toward(0x40,0x3e);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  x022_wait(10);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_actor_set_anim(0x40,2);
  x022_actor_walk_to(0x40,0xc00000,0x6f40000);
  x022_actor_wait_move(0x40);
  x022_actor_set_anim(0x40,1);
  x022_wait(0x1e);
  x022_actor_turn_toward(0x40,0);
  x022_say(0x40,0x80);
  x022_actor_stop(0);
  x022_actor_stop(1);
  x022_actors_face_each_other(0,1);
  x022_wait(0xf);
  x022_actor_turn_toward(0,0x40);
  x022_actor_turn_toward(1,0x40);
  x022_say(0x40,0x80);
  x022_actor_boing(0,1);
  x022_wait(10);
  x022_say(0,0x80);
  x022_say(0x40,0x80);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  x022_say(0x40,0x80);
  x022_actor_turn_toward(0,1);
  x022_actor_turn_toward(1,0);
  x022_actor_set_anim(1,3);
  x022_actor_wait_anim(1);
  x022_wait(0x14);
  x022_actor_turn_toward(0,0x40);
  x022_wait(0xf);
  x022_actor_set_anim(0,3);
  x022_actor_wait_anim(0);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  x022_wait(10);
  x022_actor_set_anim(0x40,2);
  x022_actor_walk_to(0x40,0xb90000,0x6c00000);
  x022_actor_wait_move(0x40);
  x022_actor_set_anim(0x40,1);
  x022_actor_boing(0x40,1);
  x022_wait(10);
  x022_actor_turn_toward(0x40,1);
  x022_say(0x40,0x80);
  x022_actor_boing(1,1);
  x022_wait(5);
  x022_actor_turn_toward(1,0x40);
  x022_say(0x40,0x80);
  x022_actor_set_anim(1,3);
  x022_actor_wait_anim(1);
  x022_say(1,0x80);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  x022_say(0x40,0x80);
  x022_actor_set_anim(1,3);
  x022_actor_wait_anim(1);
  x022_wait(0x1e);
  x022_actor_turn_toward(0x40,0x41);
  x022_actor_stop(0x41);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  x022_say(0x40,0x80);
  x022_actor_set_anim(0x41,3);
  x022_actor_wait_anim(0x41);
  x022_actor_run_script(0x40,0x6061aa0);
  x022_wait(0x28);
  x022_actor_run_script(0x41,0x6061aa0);
  x022_wait(10);
  x022_actor_run_script(0x3e,0x6061afc);
  x022_wait(0x3c);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x1800;
  x022_wait(0xb4);
  x022_actor_stop(0x3f);
  x022_actor_set_anim(0x3f,3);
  x022_actor_wait_anim(0x3f);
  x022_say(0x3f,0x80);
  x022_actor_stop(0x3d);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_set_anim(0x3f,3);
  x022_actor_wait_anim(0x3f);
  x022_say(0x3f,0x80);
  x022_actor_turn_toward(0x3f,0);
  x022_wait(10);
  x022_say(0x3f,0x80);
  x022_wait(10);
  x022_actors_face_each_other(0,1);
  x022_wait(0x14);
  x022_actor_set_anim(0x3f,3);
  x022_actor_wait_anim(0x3f);
  x022_wait(0x14);
  x022_actor_turn_toward(0,0x3f);
  x022_wait(0x14);
  x022_actor_set_anim(0x3f,3);
  x022_actor_wait_anim(0x3f);
  x022_wait(10);
  x022_actor_set_anim(0,3);
  x022_actor_wait_anim(0);
  x022_actor_set_pos(2,0x10000000,0x10000000);
  x022_actor_set_speed(1,0x20000,0x10000);
  x022_actor_set_anim(1,2);
  x022_actor_walk_to(1,0x500000,0x7500000);
  x022_actor_wait_move(1);
  x022_actor_set_anim(1,1);
  x022_actor_set_pos(1,0x10000000,0x10000000);
  bank_s1_x022_join(1,0);
  x022_actor_set_pos(0x40,0x10000000,0x10000000);
  x022_actor_set_pos(0x3e,0x10000000,0x10000000);
  x022_actor_set_pos(0x41,0x10000000,0x10000000);
  x022_actor_set_anim(0x40,0);
  x022_actor_set_anim(0x3e,0);
  x022_actor_set_anim(0x41,0);
  x002_flag_set(0x201);
  x002_flag_set(0x202);
  x002_cutscene_end();
  bank_s1_file_load_whole_cb(0x48b,0x260000,FN(0x0605E744),0x260000);
  x002_flag_clear(0x12f);
  s1st_load_wait();
  return 0;
}

ORIG(0x0605F984) void f_0605F984(void)
{
  int iVar1;
  
  x002_flag_set(0x280);
  x002_cutscene_begin();
  iVar1 = x022_actor_get(2);
  x005_obj_set_sprite(iVar1,-1);
  iVar1 = x022_actor_get(3);
  x005_obj_set_sprite(iVar1,-1);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x1800;
  (*(volatile u32 *)0x06023B04) = 0x9b2;
  x022_say(3,0x80);
  x022_actor_set_pos(2,0x20d0000,0x6360000);
  iVar1 = x022_actor_get(0);
  if (iVar1 != 0) {
    x022_actor_set_pos(1,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
  }
  x022_actor_set_speed(1,0x20000,0x10000);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(1,2);
  x022_actor_walk_to(1,0xd20000,0x6600000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0xe80000,0x6400000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x022_actor_set_anim(1,1);
  x022_actor_turn_toward(1,0);
  x022_actor_set_anim(3,2);
  x022_actor_walk_to(3,0x14a0000,0x6920000);
  x022_wait(10);
  x022_actor_turn_to(0,0x2000);
  x022_actor_turn_to(1,0x4000);
  x022_actor_wait_move(3);
  x022_actor_set_anim(3,2);
  x022_actor_walk_to(3,0x1130000,0x6700000);
  x022_actor_wait_move(3);
  x022_actor_turn_toward(3,0);
  x022_actor_set_anim(3,3);
  x022_actor_wait_anim(3);
  x022_wait(10);
  x022_actor_turn_toward(1,3);
  x022_actor_set_anim(1,4);
  x022_actor_wait_anim(1);
  x022_say(1,0x80);
  x022_actor_turn_to(1,0x2000);
  x022_wait(10);
  x022_actor_turn_to(1,0x6000);
  x022_wait(10);
  x022_actor_turn_toward(1,3);
  x022_actor_boing(1,1);
  x022_wait(10);
  x022_say(1,0x80);
  x022_actor_set_anim(3,4);
  x022_actor_wait_anim(3);
  x022_say(3,0x80);
  x022_actor_boing(1,1);
  x022_wait(10);
  x022_say(1,0x80);
  x022_actor_set_anim(3,4);
  x022_actor_wait_anim(3);
  x022_say(3,0x80);
  x022_say(0,0x80);
  x022_actor_boing(1,1);
  x022_wait(10);
  x022_actor_turn_toward(1,0);
  x022_say(1,0x80);
  x022_actor_turn_toward(0,1);
  x022_actor_set_anim(0,3);
  x022_actor_wait_anim(0);
  x022_wait(0x1e);
  x022_actor_set_anim(1,3);
  x022_actor_wait_anim(1);
  x022_say(1,0x80);
  x022_actor_turn_toward(0,3);
  x022_actor_set_anim(3,3);
  x022_actor_wait_anim(3);
  x022_wait(0x1e);
  x022_actor_run_script_tgt(3,0x10002,0x6061c9c);
  x022_say(3,0x80);
  x022_camera_set_speed(0x1cccc,0xe666);
  x022_actor_set_speed(2,0x20000,0x10000);
  x022_camera_follow(2,1);
  x022_actor_turn_toward(0,2);
  x022_wait(0x1e);
  x022_actor_set_anim(2,7);
  x022_actor_walk_to(2,0x1150000,0x6500000);
  x022_wait(0x5a);
  x022_actor_wait_move(2);
  x022_actor_set_anim(2,6);
  x022_wait(10);
  x022_say(0x1002,0x80);
  x022_actor_boing(1,1);
  x022_wait(10);
  x022_actor_set_anim(1,2);
  x022_actor_walk_to(1,0xf30000,0x6600000);
  x022_actor_wait_move(1);
  x022_actor_set_anim(1,1);
  x022_actor_boing(1,3);
  x022_say(1,0x80);
  x022_actor_set_anim(2,7);
  x022_actor_walk_to(2,0x1100000,0x6500000);
  x022_actor_wait_move(2);
  x022_actor_set_anim(2,6);
  x022_actor_turn_toward(2,1);
  x022_wait(10);
  x022_actor_set_anim(2,9);
  x022_actor_wait_anim(2);
  x022_actor_boing(1,1);
  x022_wait(10);
  x022_say(1,0x80);
  x022_actor_set_anim(2,10);
  x022_actor_wait_anim(2);
  x022_say(0x1002,0x80);
  x022_actor_set_anim(1,4);
  x022_actor_wait_anim(1);
  x022_say(1,0x80);
  x022_actor_boing(2,1);
  x022_wait(0x1e);
  x022_actor_set_anim(2,7);
  x022_actor_walk_to(2,0x1100000,0x64a0000);
  x022_actor_wait_move(2);
  x022_actor_set_anim(2,6);
  x022_actor_turn_toward(2,0);
  x022_wait(10);
  x022_actor_set_anim(2,9);
  x022_actor_wait_anim(2);
  x022_say(0x1002,0x80);
  x022_actor_turn_toward(0,2);
  x022_actor_turn_toward(1,2);
  x022_actor_boing(1,3);
  x022_wait(10);
  x022_say(1,0x80);
  x022_actor_set_anim(0,3);
  x022_actor_wait_anim(0);
  x022_actor_set_anim(2,10);
  x022_actor_wait_anim(2);
  x022_wait(0x14);
  x022_actor_set_anim(2,1);
  x022_say(-1,0x80);
  x022_give_item_force(0xde,-1);
  x022_actor_set_anim(0,3);
  x022_actor_wait_anim(0);
  x022_wait(10);
  x022_actor_set_anim(2,3);
  x022_actor_wait_anim(2);
  x022_wait(0x14);
  x022_actor_turn_toward(2,1);
  x022_say(0x1002,0x80);
  x022_actor_set_anim(1,4);
  x022_actor_wait_anim(1);
  x022_say(1,0x80);
  x022_actor_stop(3);
  x022_actor_turn_toward(2,3);
  x022_actor_set_anim(3,3);
  x022_actor_wait_anim(3);
  x022_say(0x1002,0x80);
  x022_actor_turn_toward(0,1);
  x022_wait(10);
  x022_actor_set_anim(0,3);
  x022_wait(10);
  x022_actor_turn_toward(1,0);
  x022_actor_set_anim(1,3);
  x022_actor_wait_anim(1);
  x022_say(1,0x80);
  x022_actors_face_each_other(3,2);
  x022_wait(0x1e);
  x022_actor_turn_toward(3,0);
  x022_actor_turn_toward(2,0);
  x022_join_force2(2,3);
  x022_actor_turn_toward(0,2);
  x022_wait(0x14);
  x022_actor_set_anim(0,3);
  x022_actor_wait_anim(0);
  x022_wait(0x1e);
  x022_camera_set_speed(0x30000,0x18000);
  x022_camera_follow(0,1);
  iVar1 = x022_actor_get(0);
  if (iVar1 != 0) {
    x022_actor_walk_to(1,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
  }
  iVar1 = x022_actor_get(0);
  if (iVar1 != 0) {
    x022_actor_walk_to(2,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
  }
  iVar1 = x022_actor_get(0);
  if (iVar1 != 0) {
    x022_actor_walk_to(3,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
  }
  x022_actor_wait_move(2);
  x022_actor_set_pos(2,0x10000000,0x10000000);
  x022_actor_wait_move(1);
  x022_actor_set_pos(1,0x10000000,0x10000000);
  x022_actor_wait_move(3);
  x022_actor_set_pos(3,0x10000000,0x10000000);
  x002_cutscene_end();
  return;
}

ORIG(0x060613DC) void f_060613DC(uint param_1,short param_2,short param_3)
{
  undefined1 uVar1;
  int a0;
  int iVar2;
  int iVar3;
  
  a0 = (int)param_2;
  uVar1 = *(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x100);
  iVar2 = x002_flag_test((s16)(a0));
  if (iVar2 == 0) {
    s1st_sound_cmd(0x108);
    x003_msg_arg_set((u8)((int)uVar1),1);
    x003_msg_arg_set(param_1 & 0xfff,5);
    x003_msg_window(0x9cb,0xa0,0x90,1);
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
    x003_msg_window((int)param_3 + 0x9ca,0xa0,0x90,1);
  }
  return;
}

ORIG(0x060616C8) void f_060616C8(int param_1)
{
  uint uVar1;
  int iVar2;
  
  if (param_1 == -1) {
    uVar1 = s1st_rand16();
    param_1 = *(int *)(uVar1 * 4 +
                       ((int)uVar1 / 3 + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0)) *
                       -0xc + 0x6062568) + 0x9ca;
  }
  (*(volatile u32 *)0x06023B04) = param_1;
  x022_say(-1,0x80);
  iVar2 = x002_flag_clear(0x141);
  return;
}

