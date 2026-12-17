/* X1BTLA3.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605E0E4(void);

ORIG(0x0605E0E4) void f_0605E0E4(void)
{
  s32 ret5;
  s32 ret9;
  s32 ret10;
  s32 ret11;
  s32 ret12;
  s32 ret13;
  s32 ret14;
  s32 ret17;
  s32 ret31;
  s32 ret32;
  s32 ret33;
  s32 ret34;
  s32 ret35;
  x002_cutscene_begin();
  ((s32 (*)())FN1ST(0x0600DEC0))(0x10000);
  /* (17 Dec 2026, sycl2) the Synchronology (the owner's SYC8 "A)": the games' own start cards after its chapter 4 are left
   * out too, until its order has chapters after 4): no S3 "Chapter 6" card here (S3 plays in the Synchronology after
   * switch 37) */
  if (!bank_sync_on()) ((s32 (*)())FN(0x060604F4))(6, 0);
  ((s32 (*)())FN1ST(0x0600DEC0))(1);
  ret5 = x022_camera_obj();
  *(u8 *)((ret5 + 93)) = 0;
  x022_load_char_sprites(0x60620A8, 0x220000);
  s1st_load_wait();
  x022_cutscene_start(0x6061FD0);
  ret9 = x022_actor_get(7);
  *(u8 *)((ret9 + 92)) = 0;
  ret10 = x022_actor_get(0x20);
  *(u8 *)((ret10 + 92)) = 0;
  ret11 = x022_actor_get(0x28);
  *(u8 *)((ret11 + 92)) = 0;
  ret12 = x022_actor_get(0x1F);
  *(u8 *)((ret12 + 92)) = 0;
  ret13 = x022_actor_get(0x2B);
  *(u8 *)((ret13 + 92)) = 0;
  ret14 = x022_actor_get(0x3D);
  *(u8 *)((ret14 + 92)) = 0;
  *(u32 *)(0x6023AF0 + 20) = 0x966;
  s1st_fade_in(*(s32 *)(0x6023AF0), *(s32 *)(0x6023AF4));
  s1st_fade_wait();
  ret17 = x022_actor_get(7);
  *(u8 *)((ret17 + 92)) = 1;
  x022_actor_set_speed(7, 0x20000, 0x10000);
  x022_actor_set_anim(7, 2);
  x022_actor_walk_to(7, 0x2B00000, 0x4F00000);
  x022_actor_run_script(7, 0x6061E48);
  x022_actor_wait_script(7);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7, 1);
  x022_wait(0xA);
  x022_actor_set_speed(0x20, 0x30000, 0x10000);
  x022_actor_set_speed(0x28, 0x30000, 0x10000);
  x022_actor_set_speed(0x1F, 0x30000, 0x10000);
  x022_actor_set_speed(0x2B, 0x30000, 0x10000);
  x022_actor_set_speed(0x3D, 0x30000, 0x10000);
  ret31 = x022_actor_get(0x20);
  *(u8 *)((ret31 + 92)) = 1;
  ret32 = x022_actor_get(0x28);
  *(u8 *)((ret32 + 92)) = 1;
  ret33 = x022_actor_get(0x1F);
  *(u8 *)((ret33 + 92)) = 1;
  ret34 = x022_actor_get(0x2B);
  *(u8 *)((ret34 + 92)) = 1;
  ret35 = x022_actor_get(0x3D);
  *(u8 *)((ret35 + 92)) = 1;
  x022_actor_walk_to(0x20, 0x2900000, 0x4D00000);
  x022_actor_walk_to(0x28, 0x2900000, 0x5100000);
  x022_actor_walk_to(0x1F, 0x2B00000, 0x5100000);
  x022_actor_walk_to(0x2B, 0x2900000, 0x4F00000);
  x022_actor_walk_to(0x3D, 0x2B00000, 0x4D00000);
  x022_wait(0xE);
  x022_actor_run_script_arg(0x20, 0x4000, 0x606249C);
  x022_actor_run_script_arg(0x28, 0x4000, 0x606249C);
  x022_actor_run_script_arg(0x1F, 0x4000, 0x606249C);
  x022_actor_run_script_arg(0x2B, 0x4000, 0x606249C);
  x022_actor_run_script_arg(0x3D, 0x4000, 0x606249C);
  x022_wait(0x1E);
  x022_actor_set_anim(0x28, 3);
  x022_actor_wait_anim(0x28);
  x022_say(0x28, 0x80);
  x022_wait(0xA);
  x022_actor_set_anim(0x2B, 3);
  x022_actor_wait_anim(0x2B);
  x022_say(0x2B, 0x80);
  x022_wait(0xA);
  x022_actor_boing(0x20, 1);
  x022_actor_wait_script(0x20);
  x022_actor_run_script_arg(0x20, 0x1000, 0x606249C);
  x022_wait(0x14);
  x022_actor_run_script_arg(0x20, 0x7000, 0x606249C);
  x022_wait(0x14);
  x022_actor_set_anim(0x20, 4);
  x022_actor_wait_anim(0x20);
  x022_say(0x20, 0x80);
  x022_wait(0xA);
  x022_actor_turn_toward(7, 0x1F);
  x022_actor_run_script_tgt(0x1F, 0x10007, 0x6062488);
  x022_wait(0x14);
  x022_actor_boing(0x1F, 2);
  x022_actor_wait_script(0x1F);
  x022_say(0x1F, 0x80);
  x022_wait(0xA);
  x022_actor_set_anim(7, 3);
  x022_actor_wait_anim(7);
  x022_wait(0x14);
  x022_actor_set_anim(0x3D, 4);
  x022_actor_wait_anim(0x3D);
  x022_say(0x3D, 0x80);
  x022_wait(0xA);
  x022_actor_turn_toward(7, 0x3D);
  x022_actor_run_script_tgt(0x1F, 0x1003D, 0x6062488);
  x022_wait(0x14);
  x022_actor_run_script_tgt(0x3D, 0x10007, 0x6062488);
  x022_wait(0x14);
  x022_actor_set_anim(0x3D, 3);
  x022_actor_wait_anim(0x3D);
  x022_say(0x3D, 0x80);
  x022_wait(0xA);
  x022_actor_boing(7, 1);
  x022_actor_boing(0x1F, 1);
  x022_wait(0x14);
  x022_actor_set_anim(0x3D, 3);
  x022_actor_wait_anim(0x3D);
  x022_say(0x3D, 0x80);
  x022_actor_turn_to(7, 0x4000);
  x022_actor_run_script_arg(0x20, 0x4000, 0x606249C);
  x022_actor_run_script_arg(0x28, 0x4000, 0x606249C);
  x022_actor_run_script_arg(0x1F, 0x4000, 0x606249C);
  x022_actor_run_script_arg(0x2B, 0x4000, 0x606249C);
  x022_actor_run_script_arg(0x3D, 0x4000, 0x606249C);
  x022_wait(0xA);
  x022_camera_set_speed(0x40000, 0x20000);
  x022_camera_rotate(0, 0x780000, 0x78, 0);
  x022_camera_move(0x3700000, -0x1, 0x5D00000, 1);
  x022_wait(0x3C);
  x022_camera_move(0x4300000, -0x1, 0x5500000, 1);
  x022_camera_wait();
  x022_wait(0x14);
  x022_say(0x1F, 0x80);
  x022_wait(0xA);
  x022_camera_set_speed(0x80000, 0x40000);
  x022_camera_rotate(0, -0x780000, 0x3C, 0);
  x022_camera_follow(7, 1);
  x022_camera_wait();
  x022_wait(0x32);
  x022_actor_turn_toward(7, 0x1F);
  x022_actor_run_script_tgt(0x1F, 0x10007, 0x6062488);
  x022_wait(0x14);
  x022_actor_set_anim(7, 3);
  x022_actor_set_anim(0x1F, 3);
  x022_wait(0x1E);
  x022_actor_turn_toward(7, 0x3D);
  x022_actor_run_script_tgt(0x1F, 0x1003D, 0x6062488);
  x022_wait(0x14);
  x022_actor_run_script_tgt(0x3D, 0x10020, 0x6062488);
  x022_wait(0x14);
  x022_say(0x3D, 0x80);
  ((s32 (*)())0x06070474)(0x20, 7);
  x022_wait(0x1E);
  x022_actor_set_anim(0x3D, 4);
  x022_actor_wait_anim(0x3D);
  x022_say(0x3D, 0x80);
  x022_wait(0xA);
  x022_actor_boing(0x20, 1);
  x022_actor_wait_script(0x20);
  x022_actor_set_anim(0x20, 4);
  x022_actor_wait_anim(0x20);
  x022_say(0x20, 0x80);
  x022_wait(0xA);
  x022_actor_set_anim(0x3D, 3);
  x022_actor_wait_anim(0x3D);
  x022_wait(0x14);
  x022_actor_set_anim(0x20, 3);
  x022_actor_wait_anim(0x20);
  x022_wait(0xA);
  x022_actor_set_speed(0x20, 0xA0000, 0x50000);
  x022_wait(0xE);
  x022_actor_run_script_arg(0x3D, 0x4000, 0x606249C);
  x022_actor_run_script_arg(0x20, 0x7000, 0x606249C);
  x022_actor_set_anim(0x20, 2);
  x022_actor_walk_to(0x20, 0x2B00000, 0x4B00000);
  x022_actor_wait_move(0x20);
  x022_actor_set_anim(0x20, 1);
  x022_actor_run_script_arg(0x20, 0x5000, 0x606249C);
  x022_actor_set_anim(0x20, 2);
  x022_actor_walk_to(0x20, 0x2D00000, 0x4B00000);
  x022_actor_wait_move(0x20);
  x022_actor_set_anim(0x20, 1);
  x022_actor_run_script_arg(0x20, 0x1000, 0x606249C);
  x022_actor_set_anim(0x20, 2);
  x022_actor_walk_to(0x20, 0x2D00000, 0x5300000);
  x022_actor_wait_move(0x20);
  x022_actor_set_anim(0x20, 1);
  x022_actor_run_script_arg(0x20, 0x5000, 0x606249C);
  x022_actor_set_anim(0x20, 2);
  x022_actor_walk_to(0x20, 0x3100000, 0x5700000);
  x022_actor_wait_move(0x20);
  x022_actor_set_anim(0x20, 1);
  x022_actor_run_script_arg(0x20, 0x7000, 0x606249C);
  x022_actor_set_anim(0x20, 2);
  x022_actor_walk_to(0x20, 0x3700000, 0x5700000);
  x022_actor_wait_move(0x20);
  x022_actor_set_anim(0x20, 1);
  x022_actor_set_anim(0x20, 2);
  x022_actor_walk_to(0x20, 0x3B00000, 0x5100000);
  x022_actor_wait_move(0x20);
  x022_actor_set_anim(0x20, 1);
  x022_actor_set_anim(0x20, 2);
  x022_actor_walk_to(0x20, 0x3F00000, 0x4F00000);
  x022_actor_wait_move(0x20);
  x022_actor_set_anim(0x20, 1);
  x022_actor_run_script_arg(0x20, 0x5000, 0x606249C);
  x022_actor_set_anim(0x20, 2);
  x022_actor_walk_to(0x20, 0x4100000, 0x4F00000);
  x022_actor_wait_move(0x20);
  x022_actor_set_anim(0x20, 1);
  x022_actor_set_anim(0x20, 2);
  x022_actor_walk_to(0x20, 0x4300000, 0x5100000);
  x022_actor_wait_move(0x20);
  x022_actor_set_anim(0x20, 1);
  x022_actor_set_anim(0x20, 2);
  x022_actor_walk_to(0x20, 0x4700000, 0x5100000);
  x022_actor_wait_move(0x20);
  x022_actor_set_anim(0x20, 1);
  x022_actor_set_anim(0x20, 2);
  x022_actor_walk_to(0x20, 0x4700000, 0x5300000);
  x022_actor_wait_move(0x20);
  x022_actor_set_anim(0x20, 1);
  x022_actor_set_anim(0x20, 2);
  x022_actor_walk_to(0x20, 0x4500000, 0x5300000);
  x022_actor_wait_move(0x20);
  x022_actor_set_anim(0x20, 1);
  x022_actor_set_pos(0x20, 0x10000000, 0x10000000);
  x022_actor_run_script_tgt(0x3D, 0x10007, 0x6062488);
  x022_wait(0x14);
  x022_actor_boing(0x3D, 2);
  x022_actor_wait_script(0x3D);
  x022_say(0x3D, 0x80);
  x022_wait(0xA);
  x022_actor_set_anim(7, 3);
  x022_actor_wait_anim(7);
  x022_wait(0x14);
  x022_actor_run_script_tgt(0x28, 0x10007, 0x6062488);
  x022_actor_run_script_tgt(0x1F, 0x10007, 0x6062488);
  x022_actor_run_script_tgt(0x2B, 0x10007, 0x6062488);
  x022_actor_run_script_tgt(0x3D, 0x10007, 0x6062488);
  x022_wait(0x14);
  x022_actor_set_anim(0x28, 3);
  x022_actor_set_anim(0x1F, 3);
  x022_actor_set_anim(0x2B, 3);
  x022_actor_set_anim(0x3D, 3);
  x022_wait(0x1E);
  x022_actor_walk_to(0x28, 0x2B00000, 0x4F00000);
  x022_actor_walk_to(0x1F, 0x2B00000, 0x4F00000);
  x022_actor_walk_to(0x2B, 0x2B00000, 0x4F00000);
  x022_actor_walk_to(0x3D, 0x2B00000, 0x4F00000);
  x022_wait(0xA);
  x022_actor_set_pos(0x28, 0x10000000, 0x10000000);
  x022_actor_set_pos(0x1F, 0x10000000, 0x10000000);
  x022_actor_set_pos(0x2B, 0x10000000, 0x10000000);
  x022_actor_set_pos(0x3D, 0x10000000, 0x10000000);
  x022_wait(0xA);
  x022_camera_set_speed(0x40000, 0x20000);
  x022_camera_rotate(0, 0x780000, 0x78, 0);
  x022_camera_move(0x4300000, -0x1, 0x5500000, 1);
  x022_actor_set_speed(7, 0x50000, 0x20000);
  x022_actor_set_anim(7, 2);
  x022_actor_walk_to(7, 0x2B00000, 0x5300000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7, 1);
  x022_actor_set_anim(7, 2);
  x022_actor_walk_to(7, 0x2D00000, 0x5300000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7, 1);
  x022_actor_set_anim(7, 2);
  x022_actor_walk_to(7, 0x3100000, 0x5700000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7, 1);
  x022_actor_set_anim(7, 2);
  x022_actor_walk_to(7, 0x3700000, 0x5700000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7, 1);
  x022_actor_set_anim(7, 2);
  x022_actor_walk_to(7, 0x3B00000, 0x5100000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7, 1);
  x022_actor_set_anim(7, 2);
  x022_actor_walk_to(7, 0x3F00000, 0x4F00000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7, 1);
  x022_actor_set_anim(7, 2);
  x022_actor_walk_to(7, 0x3F00000, 0x4F00000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7, 1);
  x022_actor_set_anim(7, 2);
  x022_actor_walk_to(7, 0x4300000, 0x5100000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7, 1);
  x022_actor_set_anim(7, 2);
  x022_actor_walk_to(7, 0x4700000, 0x5100000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7, 1);
  x022_actor_set_anim(7, 2);
  x022_actor_walk_to(7, 0x4700000, 0x5300000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7, 1);
  x022_actor_set_anim(7, 2);
  x022_actor_walk_to(7, 0x4500000, 0x5300000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7, 1);
  s1st_fade_to_black(*(s32 *)(0x6023AF0), *(s32 *)(0x6023AF4));
  s1st_fade_wait();
  *(u32 *)(*(s32 *)(0x602A06C) + 4) = 3;
  x002_cutscene_end();
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605EB0C(void);

ORIG(0x0605EB0C) void f_0605EB0C(void)
{
  s32 ret2;
  x002_cutscene_begin();
  ret2 = x022_camera_obj();
  *(u8 *)((ret2 + 93)) = 0;
  *(u16 *)((*(s32 *)(0x603CA80) + 2)) = -0x8000;
  x022_actor_set_speed(7, 0x40000, 0x20000);
  x022_actor_set_anim(7, 2);
  x022_actor_walk_to(7, 0x3300000, 0x2500000);
  x022_wait(0x10);
  x022_actor_run_script(7, 0x6061EAC);
  x022_wait(0xA);
  s1st_sound_cmd(0x20C);
  *(u32 *)(*(s32 *)(0x602A06C) + 4) = 2;
  x002_cutscene_end();
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605FC80 ((s32 (*)())FN(0x0605FC80))
void f_0605EBBC(void);

ORIG(0x0605EBBC) void f_0605EBBC(void)
{
  s32 ret1;
  s32 ret2;
  s32 ret3;
  s32 arg;
  x002_cutscene_begin();
  ret1 = x022_camera_obj();
  *(u8 *)(ret1 + 93) = 0;
  ret2 = f_0605FC80(58);
  *(u8 *)(ret2 + 92) = 0;
  if (x002_flag_test(0xC94) != 0) {
    arg = 59;
  } else {
    arg = 57;
  }
  ret3 = f_0605FC80(arg);
  *(u8 *)(ret3 + 92) = 0;
  s1st_fade_in(*(s32 *)0x06023AF0, *(s32 *)0x06023AF4);
  s1st_fade_wait();
  x022_actor_set_speed(7, 0x30000, 0x10000);
  x022_actor_set_anim(7, 2);
  x022_actor_walk_to(7, 0x4700000, 0x5300000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7, 1);
  x002_cutscene_end();
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605EC84(void);

ORIG(0x0605EC84) void f_0605EC84(void)
{
  s32 ret2;
  x002_cutscene_begin();
  ret2 = x022_camera_obj();
  *(u8 *)((ret2 + 93)) = 0;
  s1st_fade_in(*(s32 *)(0x6023AF0), *(s32 *)(0x6023AF4));
  s1st_fade_wait();
  x022_actor_set_speed(7, 0x30000, 0x10000);
  x022_actor_set_anim(7, 2);
  x022_actor_walk_to(7, 0x4500000, 0x5900000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7, 1);
  x022_wait(0xF);
  x022_actor_turn_to(7, 0x2000);
  x022_wait(0x18);
  x022_actor_turn_to(7, -0x2000);
  x022_wait(0x18);
  x022_actor_turn_to(7, 0);
  x022_wait(0xF);
  x022_actor_set_anim(7, 3);
  x022_actor_wait_anim(7);
  x022_wait(0xF);
  x022_actor_set_anim(7, 2);
  x022_actor_walk_to(7, 0x4500000, 0x6300000);
  x022_wait(0x1E);
  *(u32 *)(*(s32 *)(0x602A06C) + 4) = 4;
  x002_cutscene_end();
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605ED98(void);

ORIG(0x0605ED98) void f_0605ED98(void)
{
  s32 ret1;
  x002_cutscene_begin();
  ret1 = x022_camera_obj();
  *(u8 *)(ret1 + 93) = 0;
  if (x002_flag_test(0xC94) == 0) {
    *(u32 *)(0x06023AF0 + 20) = 0x97C;
  } else {
    *(u32 *)(0x06023AF0 + 20) = 0x97D;
  }
  x022_say(-1, 0x80);
  x002_cutscene_end();
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
s32 f_0605E078(void);

ORIG(0x0605E078) s32 f_0605E078(void)
{
  if (*(s16 *)(*(s32 *)0x0602A054 + 0x18) == 1) {
    if (x002_flag_test(0xC95) == 0) {
      f_0605E0E4();
      x002_flag_set(0xC95);
    }
  }
  if (*(s16 *)(*(s32 *)0x0602A054 + 0x18) == 2) {
    f_0605EBBC();
  }
  if (*(s16 *)(*(s32 *)0x0602A054 + 0x18) == 4) {
    f_0605EC84();
  }
  return 0;
}


/* tasks drawing one of the file's VDP1 command lists, each with its own list (the title card's stile and "End"
 * mark: lib_town3.c's sc_card_task adds them), so the scene's own code rather than a library block */

ORIG(0x06060470) void sc_card_stile_draw(void)
{
    s1st_05544(0x060630A4, MEM32(0x06023A18) + 0xA0000);
}

ORIG(0x06060498) void sc_card_end_draw(void)
{
    s1st_05544(0x060630C4, MEM32(0x06023A18) + 0xA0000);
}
