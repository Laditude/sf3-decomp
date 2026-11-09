/* X1BTL89.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605E0FC ((s32 (*)())FN(0x0605E0FC))
#define f_0605E92C ((s32 (*)())FN(0x0605E92C))
#define f_0605ECAC ((s32 (*)())FN(0x0605ECAC))
#define f_0605FEF8 ((s32 (*)())FN(0x0605FEF8))
s32 f_0605E06C(void);

#define f_0605FEF8 ((s32 (*)())FN(0x0605FEF8))
#define f_0605E0FC ((s32 (*)())FN(0x0605E0FC))
#define f_0605E92C ((s32 (*)())FN(0x0605E92C))
#define f_0605ECAC ((s32 (*)())FN(0x0605ECAC))
ORIG(0x0605E06C) s32 f_0605E06C(void)
{
  f_0605FEF8(-2, 0x10000000, 0x10000000);
  if (*(s16 *)((*(volatile u32 *)0x0602A054) + 0x12) == 1) {
    if (x002_flag_test(0xC2D) == 0) {
      f_0605E0FC();
      x002_flag_set(0xC2D);
    }
    else {
      *(volatile u32 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
    }
  }
  if (*(s16 *)((*(volatile u32 *)0x0602A054) + 0x12) == 2) {
    f_0605E92C();
  }
  if (*(s16 *)((*(volatile u32 *)0x0602A054) + 0x12) == 3) {
    f_0605ECAC();
  }
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605EDE0(void);

ORIG(0x0605EDE0) void f_0605EDE0(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_set_speed(7, 0x00040000, 0x00020000);
  x022_actor_set_anim(7, 2);
  x022_actor_walk_to(7, 0x03700000, 0x01B00000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7, 1);
  s1st_sound_cmd(0x20C);
  *(volatile u32 *)((*(volatile u32 *)0x0602A06C) + 4) = 3;
  x002_cutscene_end();
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#undef f_0605ECAC
void f_0605ECAC(void);

ORIG(0x0605ECAC) void f_0605ECAC(void)
{
  x002_cutscene_begin();
  *(u8 *)(x022_camera_obj() + 0x5D) = 0;
  x022_camera_follow(7, 0);
  x022_camera_move(0x03900000, 0xFF400000, 0x02500000, 1);
  x022_actor_set_speed(7, 0x00030000, 0x00010000);
  x022_actor_set_anim(7, 2);
  x022_actor_walk_to(7, 0x04300000, 0x02B00000);
  s1st_fade_in(*(volatile u32 *)0x06023AF0, *(volatile u32 *)0x06023AF4);
  x022_camera_set_speed(0x00030000, 0x00018000);
  x022_camera_move(0x04300000, 0xFF400000, 0x02B00000, 1);
  x022_camera_wait();
  x022_wait(10);
  s1st_fade_in(*(volatile u32 *)0x06023AF0, *(volatile u32 *)0x06023AF4);
  s1st_fade_wait();
  x022_actor_set_speed(7, 0x00030000, 0x00010000);
  x022_actor_set_anim(7, 2);
  x022_actor_walk_to(7, 0x04300000, 0x02B00000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7, 1);
  x002_cutscene_end();
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#undef f_0605E92C
void f_0605E92C(void);

ORIG(0x0605E92C) void f_0605E92C(void)
{
  x002_cutscene_begin();
  x022_load_char_sprites(0x6061EE4, 0x238000);
  s1st_load_wait();
  x022_cutscene_start(0x6061E24);
  *(u8 *)(x022_camera_obj() + 0x5D) = 0;
  s1st_fade_in(*(volatile u32 *)0x6023AF0, *(volatile u32 *)0x6023AF4);
  s1st_fade_wait();
  *(volatile u32 *)(0x06023AF4 + 16) = 0x975;
  x022_wait(0x1E);
  x022_actor_run_script_tgt(0x40, 0x10007, 0x6062240);
  x022_actor_boing(0x40, 0x2);
  x022_actor_wait_script(0x40);
  x022_say(0x3F, 0x80);
  x022_wait(0xA);
  x022_actor_boing(0x40, 0x2);
  x022_actor_wait_script(0x40);
  x022_say(0x3F, 0x80);
  x022_wait(0xA);
  x022_actor_boing(0x40, 0x2);
  x022_actor_wait_script(0x40);
  x022_actor_vanish_fx(0x3F);
  x022_actor_vanish_fx(0x40);
  x022_wait(0x14);
  x022_actor_boing(0x20, 0x2);
  x022_actor_wait_script(0x20);
  x022_say(0x20, 0x80);
  x022_wait(0xA);
  x022_actor_boing(0x3D, 0x2);
  x022_actor_wait_script(0x3D);
  x022_actor_run_script_tgt(0x3D, 0x10007, 0x6062240);
  x022_wait(0xA);
  x022_say(0x3D, 0x80);
  x022_wait(0xA);
  x022_actor_turn_toward(0x7, 0x1F);
  x022_actor_run_script_tgt(0x1F, 0x10007, 0x6062240);
  x022_wait(0x1E);
  x022_actor_turn_toward(0x7, 0x3D);
  x022_actor_run_script_tgt(0x1F, 0x1003D, 0x6062240);
  x022_actor_run_script_tgt(0x20, 0x1003D, 0x6062240);
  x022_actor_run_script_tgt(0x28, 0x1003D, 0x6062240);
  x022_actor_run_script_tgt(0x3E, 0x1003D, 0x6062240);
  x022_wait(0x14);
  x022_actor_boing(0x3D, 0x2);
  x022_actor_wait_script(0x3D);
  x022_say(0x3D, 0x80);
  x022_wait(0xA);
  x022_actor_boing(0x7, 0x2);
  x022_actor_boing(0x1F, 0x2);
  x022_actor_boing(0x28, 0x2);
  x022_actor_boing(0x20, 0x2);
  x022_actor_boing(0x3E, 0x2);
  x022_wait(0x14);
  x022_actor_boing(0x3D, 0x2);
  x022_actor_wait_script(0x3D);
  x022_say(0x3D, 0x80);
  x022_wait(0xA);
  x022_actor_set_anim(0x1F, 0x4);
  x022_actor_wait_anim(0x1F);
  x022_say(0x1F, 0x80);
  x022_wait(0xA);
  x022_actor_boing(0x3D, 0x2);
  x022_actor_wait_script(0x3D);
  x022_say(0x3D, 0x80);
  x022_wait(0xA);
  x022_actor_run_script_tgt(0x20, 0x10007, 0x6062240);
  x022_actor_run_script_tgt(0x28, 0x10007, 0x6062240);
  x022_actor_run_script_tgt(0x1F, 0x10007, 0x6062240);
  x022_actor_run_script_tgt(0x3D, 0x10007, 0x6062240);
  x022_wait(0xA);
  x022_actor_set_anim(0x20, 0x3);
  x022_actor_set_anim(0x28, 0x3);
  x022_actor_set_anim(0x1F, 0x3);
  x022_wait(0x14);
  x022_actor_set_speed(0x20, 0x60000, 0x30000);
  x022_actor_set_speed(0x28, 0x40000, 0x20000);
  x022_actor_set_speed(0x1F, 0x40000, 0x20000);
  x022_actor_set_speed(0x3D, 0x40000, 0x20000);
  x022_actor_walk_to(0x20, 0x3D00000, 0x5900000);
  x022_actor_walk_to(0x28, 0x3D00000, 0x5900000);
  x022_actor_walk_to(0x1F, 0x3D00000, 0x5900000);
  x022_actor_walk_to(0x3D, 0x3D00000, 0x5900000);
  x022_wait(0xE);
  x022_actor_set_pos(0x20, 0x10000000, 0x10000000);
  x022_actor_set_pos(0x28, 0x10000000, 0x10000000);
  x022_actor_set_pos(0x1F, 0x10000000, 0x10000000);
  x022_actor_set_pos(0x3D, 0x10000000, 0x10000000);
  x022_wait(0xA);
  x022_actor_set_speed(0x7, 0x30000, 0x10000);
  x022_actor_set_anim(0x7, 0x2);
  x022_actor_walk_to(0x7, 0x4100000, 0x6100000);
  x022_wait(0xE);
  x022_actor_set_speed(0x3E, 0x30000, 0x10000);
  x022_actor_set_anim(0x3E, 0x2);
  x022_actor_walk_to(0x3E, 0x4100000, 0x5F00000);
  x022_wait(0x14);
  s1st_fade_to_black(*(volatile u32 *)0x6023AF0, *(volatile u32 *)0x6023AF4);
  s1st_fade_wait();
  *(volatile u32 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
  x002_cutscene_end();
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#undef f_0605E0FC
void f_0605E0FC(void);

ORIG(0x0605E0FC) void f_0605E0FC(void)
{
  x002_cutscene_begin();
  x022_load_char_sprites(0x6061E14, 0x238000);
  s1st_load_wait();
  x022_cutscene_start(0x6061CC4);
  *(u8 *)(x022_camera_obj() + 0x5D) = 0;
  x022_camera_follow(0x7, 0x0);
  x022_camera_move(0x3900000, 0xFF400000, 0x2500000, 0x1);
  *(u8 *)(x022_actor_get(0x20) + 0x5C) = 0;
  *(u8 *)(x022_actor_get(0x28) + 0x5C) = 0;
  *(u8 *)(x022_actor_get(0x1F) + 0x5C) = 0;
  *(u8 *)(x022_actor_get(0x3D) + 0x5C) = 0;
  *(u8 *)(x022_actor_get(0x2B) + 0x5C) = 0;
  *(u8 *)(x022_actor_get(0x40) + 0x5C) = 0;
  *(u8 *)(x022_actor_get(0x41) + 0x5C) = 0;
  *(u8 *)(x022_actor_get(0x42) + 0x5C) = 0;
  *(u8 *)(x022_actor_get(0x43) + 0x5C) = 0;
  *(u8 *)(x022_actor_get(0x44) + 0x5C) = 0;
  *(u8 *)(x022_actor_get(0x45) + 0x5C) = 0;
  x022_actor_set_speed(0x7, 0x30000, 0x10000);
  x022_actor_set_anim(0x7, 0x2);
  x022_actor_walk_to(0x7, 0x4300000, 0x2B00000);
  x022_wait(0x18);
  x022_actor_set_speed(0x3E, 0x30000, 0x10000);
  x022_actor_set_anim(0x3E, 0x2);
  x022_actor_walk_to(0x3E, 0x4300000, 0x2900000);
  s1st_fade_in(*(volatile u32 *)0x6023AF0, *(volatile u32 *)0x6023AF4);
  x022_camera_set_speed(0x30000, 0x18000);
  x022_camera_move(0x4300000, 0xFF400000, 0x2F00000, 0x1);
  x022_camera_wait();
  x022_wait(0xA);
  *(volatile u32 *)(0x06023AF4 + 16) = 0x966;
  x022_actor_wait_move(0x7);
  x022_actor_set_anim(0x7, 0x1);
  x022_actor_turn_to(0x7, 0x0);
  x022_actor_wait_move(0x3E);
  x022_actor_set_anim(0x3E, 0x1);
  x022_actor_turn_to(0x3E, 0x0);
  x022_wait(0xA);
  x022_say(0x3F, 0x80);
  x022_actor_boing(0x7, 0x2);
  x022_actor_wait_script(0x7);
  x022_wait(0xA);
  x022_actor_set_speed(0x20, 0x40000, 0x20000);
  x022_actor_set_speed(0x28, 0x40000, 0x20000);
  x022_actor_set_speed(0x1F, 0x40000, 0x20000);
  x022_actor_set_speed(0x3D, 0x40000, 0x20000);
  x022_actor_set_speed(0x2B, 0x40000, 0x20000);
  *(u8 *)(x022_actor_get(0x20) + 0x5C) = 1;
  *(u8 *)(x022_actor_get(0x28) + 0x5C) = 1;
  *(u8 *)(x022_actor_get(0x1F) + 0x5C) = 1;
  *(u8 *)(x022_actor_get(0x3D) + 0x5C) = 1;
  *(u8 *)(x022_actor_get(0x2B) + 0x5C) = 1;
  x022_actor_walk_to(0x20, 0x4500000, 0x2900000);
  x022_actor_walk_to(0x28, 0x4100000, 0x2900000);
  x022_actor_walk_to(0x1F, 0x4100000, 0x2B00000);
  x022_actor_walk_to(0x3D, 0x4500000, 0x2B00000);
  x022_actor_walk_to(0x2B, 0x3F00000, 0x2900000);
  x022_wait(0xA);
  x022_actor_run_script_arg(0x20, 0x0, 0x6062254);
  x022_actor_run_script_arg(0x28, 0x0, 0x6062254);
  x022_actor_run_script_arg(0x1F, 0x0, 0x6062254);
  x022_actor_run_script_arg(0x3D, 0x0, 0x6062254);
  x022_actor_run_script_arg(0x3E, 0x0, 0x6062254);
  x022_actor_run_script_arg(0x2B, 0x0, 0x6062254);
  x022_wait(0x14);
  x022_actor_set_pos(0x3F, 0x4300000, 0x3300000);
  x022_actor_run_script(0x3F, 0x60626EC);
  x022_wait(0x1E);
  x022_actor_boing(0x7, 0x2);
  x022_actor_boing(0x20, 0x2);
  x022_actor_boing(0x28, 0x2);
  x022_actor_boing(0x1F, 0x2);
  x022_actor_boing(0x3D, 0x2);
  x022_actor_boing(0x3E, 0x2);
  x022_actor_boing(0x2B, 0x2);
  x022_wait(0x14);
  x022_actor_set_anim(0x28, 0x4);
  x022_actor_wait_anim(0x28);
  x022_say(0x28, 0x80);
  x022_wait(0xA);
  x022_actor_boing(0x3F, 0x2);
  x022_actor_wait_script(0x3F);
  x022_say(0x3F, 0x80);
  x022_wait(0xA);
  x022_actor_set_anim(0x20, 0x4);
  x022_actor_wait_anim(0x20);
  x022_say(32, 0x80);
  x022_wait(0xA);
  x022_actor_boing(0x3F, 0x2);
  x022_actor_wait_script(0x3F);
  x022_say(0x3F, 0x80);
  x022_wait(0xA);
  x022_actor_turn_toward(0x7, 0x1F);
  x022_actor_run_script_tgt(0x1F, 0x10007, 0x6062240);
  x022_actor_run_script_tgt(0x28, 0x1002B, 0x6062240);
  x022_actor_run_script_tgt(0x2B, 0x10028, 0x6062240);
  x022_actor_run_script_tgt(0x20, 0x1003D, 0x6062240);
  x022_actor_run_script_tgt(0x3D, 0x10020, 0x6062240);
  x022_wait(0x1E);
  x022_actor_turn_to(0x7, 0x0);
  x022_actor_run_script_arg(0x20, 0x0, 0x6062254);
  x022_actor_run_script_arg(0x28, 0x0, 0x6062254);
  x022_actor_run_script_arg(0x1F, 0x0, 0x6062254);
  x022_actor_run_script_arg(0x3D, 0x0, 0x6062254);
  x022_actor_run_script_arg(0x3E, 0x0, 0x6062254);
  x022_actor_run_script_arg(0x2B, 0x0, 0x6062254);
  x022_wait(0xA);
  x022_actor_run_script_arg(0x3F, 0x0, 0x6062254);
  x022_wait(0xA);
  x022_actor_boing(0x3F, 0x2);
  x022_actor_wait_script(0x3F);
  x022_say(0x3F, 0x80);
  x022_wait(0xA);
  x022_camera_set_speed(0x80000, 0x40000);
  x022_camera_rotate(0x0, 0xFF790000, 0x2D, 0x0);
  x022_camera_move(0x3F00000, 0xFF400000, 0x4300000, 0x1);
  x022_camera_wait();
  x022_wait(0xA);
  x022_actor_set_speed(0x40, 0xA0000, 0x50000);
  *(u8 *)(x022_actor_get(0x40) + 0x5C) = 1;
  x022_actor_run_script(0x40, 0x6061B00);
  x022_actor_wait_script(0x40);
  x022_actor_set_speed(0x41, 0xA0000, 0x50000);
  *(u8 *)(x022_actor_get(0x41) + 0x5C) = 1;
  x022_actor_run_script(0x41, 0x6061B00);
  x022_actor_wait_script(0x41);
  x022_wait(0x1E);
  x022_camera_move(0x4700000, 0xFF400000, 0x4300000, 0x1);
  x022_camera_wait();
  x022_wait(0xA);
  x022_actor_set_speed(0x42, 0xA0000, 0x50000);
  *(u8 *)(x022_actor_get(0x42) + 0x5C) = 1;
  x022_actor_run_script(0x42, 0x6061B00);
  x022_actor_wait_script(0x42);
  x022_actor_set_speed(0x43, 0xA0000, 0x50000);
  *(u8 *)(x022_actor_get(0x43) + 0x5C) = 1;
  x022_actor_run_script(0x43, 0x6061B00);
  x022_actor_wait_script(0x43);
  x022_wait(0x1E);
  x022_say(0x2B, 0x80);
  x022_wait(0xA);
  x022_camera_rotate(0, 0xFFD30000, 0x1E, 0x0);
  x022_camera_move(0x4D00000, 0xFF400000, 0x4900000, 0x1);
  x022_camera_wait();
  x022_wait(0xA);
  x022_actor_set_speed(0x44, 0xA0000, 0x50000);
  *(u8 *)(x022_actor_get(0x44) + 0x5C) = 1;
  x022_actor_run_script(0x44, 0x6061B00);
  x022_actor_wait_script(0x44);
  x022_wait(0x1E);
  x022_camera_rotate(0x0, 0x5A0000, 0x3C, 0x0);
  x022_camera_move(0x3B00000, 0xFF400000, 0x4B00000, 0x1);
  x022_camera_wait();
  x022_wait(0xA);
  x022_actor_set_speed(0x45, 0xA0000, 0x50000);
  *(u8 *)(x022_actor_get(0x45) + 0x5C) = 1;
  x022_actor_run_script(0x45, 0x6061B00);
  x022_actor_wait_script(0x45);
  x022_wait(0x1E);
  x022_say(0x3E, 0x80);
  x022_wait(0xA);
  x022_camera_rotate(0x0, 0x5A0000, 0x3C, 0x0);
  x022_camera_move(0x4300000, 0xFF400000, 0x2F00000, 0x1);
  x022_camera_wait();
  x022_wait(0x14);
  x022_actor_run_script_arg(0x3F, -0x8000, 0x6062254);   /* mov.w: sign-extended */
  x022_wait(0xA);
  x022_actor_boing(0x3F, 0x2);
  x022_actor_wait_script(0x3F);
  x022_say(0x3F, 0x80);
  x022_wait(0xA);
  x022_actor_run_script(0x3F, 0x6062688);
  x022_wait(0x1E);
  x022_actor_set_pos(0x3F, 0x10000000, 0x10000000);
  x022_wait(0xA);
  x022_actor_run_script_tgt(0x1F, 0x10007, 0x6062240);
  x022_wait(0xA);
  x022_actor_boing(0x1F, 0x2);
  x022_actor_wait_script(0x1F);
  x022_say(0x1F, 0x80);
  x022_wait(0xA);
  x022_actor_set_anim(0x7, 0x3);
  x022_actor_wait_anim(0x7);
  x022_wait(0xA);
  x022_actor_boing(0x3E, 0x2);
  x022_actor_wait_script(0x3E);
  x022_say(0x3E, 0x80);
  x022_wait(0xA);
  x022_actor_run_script_tgt(0x3D, 0x1003E, 0x6062240);
  x022_wait(0xA);
  x022_actor_boing(0x3D, 0x2);
  x022_actor_wait_script(0x3D);
  x022_wait(0x14);
  x022_actor_run_script_tgt(0x3D, 0x10007, 0x6062240);
  x022_wait(0xA);
  x022_actor_boing(0x3D, 0x2);
  x022_actor_wait_script(0x3D);
  x022_say(0x3D, 0x80);
  x022_wait(0xA);
  x022_actor_set_anim(0x7, 0x3);
  x022_actor_wait_anim(0x7);
  x022_wait(0x14);
  *(volatile u32 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  x002_cutscene_end();
}

