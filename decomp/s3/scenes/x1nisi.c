/* X1NISI.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_fade_white ((s32 (*)())FN1ST(0x06014284))
#define x002_scenario ((s32 (*)())0x0602A3E4)
#define x005_camera_shake ((s32 (*)())0x0603CAB0)
#define x006_invalidate_stream ((s32 (*)())0x06043DC0)
#define x006_rebuild_blocks ((s32 (*)())0x06043DB4)
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define x022_caminfo_track_off ((s32 (*)())0x0607030C)
#define f_0605E0F8 ((s32 (*)())FN(0x0605E0F8))
#define f_0605F2A4 ((s32 (*)())FN(0x0605F2A4))
#define f_0605F3A0 ((s32 (*)())FN(0x0605F3A0))
undefined4 f_0605E06C(void);
void f_0605E704(void);
void f_0605E9AC(void);
void f_0605F4DC(void);

ORIG(0x0605E06C) undefined4 f_0605E06C(void)
{
  int iVar1;
  
  x006_invalidate_stream();
  x006_rebuild_blocks();
  s1st_wait_frames(0x1e);
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 1) {
    iVar1 = x002_flag_test(0xcb0);
    if (iVar1 == 0) {
      f_0605E0F8();
      x002_flag_set(0xcb0);
    }
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 2) {
    f_0605E9AC();
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 5) {
    f_0605E704();
  }
  return 0;
}

ORIG(0x0605E704) void f_0605E704(void)
{
  int iVar1;
  int a2;
  
  x002_cutscene_begin();
  iVar1 = x022_camera_obj();
  *(undefined1 *)(iVar1 + 0x5d) = 0;
  x022_load_char_sprites(0x6062600,0x245000);
  s1st_load_wait();
  x022_cutscene_start(0x60624f8);
  x022_actor_set_pos(7,0x10000000,0x10000000);
  iVar1 = x022_actor_get(0x3e);
  a2 = *(int *)(iVar1 + 0x14);
  iVar1 = x022_actor_get(0x3e);
  x022_camera_move(*(int *)(iVar1 + 0xc),0xff380000,a2,0);
  iVar1 = x022_actor_get(0x3f);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  (*(volatile u32 *)0x06023B04) = 0x995;
  x022_say(0x3e,0x80);
  x022_wait(10);
  x022_camera_set_speed(0xa0000,0x50000);
  x022_camera_follow(0x3e,1);
  x022_camera_wait();
  x022_wait(10);
  x022_actor_boing(0x3e,2);
  x022_actor_wait_script(0x3e);
  x022_say(0x3e,0x80);
  x022_wait(10);
  x022_actor_boing(0x3e,2);
  x022_actor_wait_script(0x3e);
  x022_say(0x3e,0x80);
  x022_wait(10);
  x022_say(0,0x80);
  x022_wait(10);
  x022_say(0x3e,0x80);
  x022_wait(10);
  (*(volatile u32 *)0x06023B04) = 0x99a;
  x022_say(0x3d,0x80);
  iVar1 = x022_actor_get(0x40);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x022_actor_get(0x41);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  (*(volatile u32 *)0x060636C4) = x022_actor_get(0x40);
  (*(volatile u32 *)0x060636C8) = x022_actor_get(0x41);
  x022_camrig_start();
  x022_camrig_bind((*(volatile u32 *)0x060636C4),(*(volatile u32 *)0x060636C8),0);
  *(undefined1 *)((*(volatile u32 *)0x060636C4) + 0x5d) = 0;
  *(undefined1 *)((*(volatile u32 *)0x060636C8) + 0x5d) = 0;
  x022_camrig_hold();
  s1st_wait_frames(1);
  x022_caminfo_track_off();
  x022_wait(0x14);
  x022_obj_move_frames((*(volatile u32 *)0x060636C4),0x1440000,0xfe850000,0x47e0000,0x1e);
  x022_obj_move_frames((*(volatile u32 *)0x060636C8),0x56e0000,0xff430000,0x5d00000,0x1e);
  x022_obj_wait_move((*(volatile u32 *)0x060636C8));
  f_0605F3A0(0x4f0,0xffffff40,0x510);
  x022_obj_move_frames((*(volatile u32 *)0x060636C4),0x3280000,0xfe4e0000,0x3550000,0x1e);
  x022_obj_move_frames((*(volatile u32 *)0x060636C8),0x2d00000,0xff3f0000,0x5100000,0x1e);
  x022_obj_wait_move((*(volatile u32 *)0x060636C8));
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_say(0,0x80);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  return;
}

ORIG(0x0605E9AC) void f_0605E9AC(void)
{
  undefined2 *puVar1;
  int iVar2;
  byte bVar3;
  
  x002_cutscene_begin();
  x022_load_char_sprites(0x606271c,0x245000);
  s1st_load_wait();
  x022_cutscene_start(0x6062614);
  x022_actor_set_pos(7,0x10000000,0x10000000);
  iVar2 = x022_actor_get(0x3f);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x1000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  x022_camera_move(0x2a40000,0xff380000,0x5100000,0);
  s1st_wait_frames(0x14);
  x022_camera_move(0x2cf0000,0xff380000,0x5100000,0);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  (*(volatile u32 *)0x06023B04) = 0x99e;
  x022_wait(10);
  x022_actor_boing(0x3e,1);
  x022_actor_wait_script(0x3e);
  x022_say(0x3e,0x80);
  x022_wait(10);
  x022_actor_boing(0x3e,2);
  x022_actor_wait_script(0x3e);
  x022_say(0x3e,0x80);
  x022_wait(10);
  x022_actor_boing(0x3e,1);
  x022_actor_wait_script(0x3e);
  x022_wait(10);
  x022_actor_run_script_arg(0x3e,0x1000,0x6062b34);
  x022_wait(0x1e);
  x022_say(0x3e,0x80);
  x022_wait(0x14);
  x022_say(0x3e,0x80);
  x022_wait(10);
  s1st_sound_cmd(0x21c);
  x022_fade_color(-0x40,-0x40,-0x40);
  s1st_fade_wait();
  x022_wait(0x1e);
  iVar2 = x022_actor_get(0x3f);
  *(dword *)(iVar2 + 0x20) = 0x30000;
  f_0605F2A4(0x3f);
  (*(volatile u32 *)0x06023AF4) = 3;
  s1st_fade_white((*(volatile u32 *)0x06023AF0),3);
  s1st_fade_wait();
  x022_wait(0x14);
  x022_actor_set_pos(0x3e,0x10000000,0x10000000);
  (*(volatile u32 *)0x06023AF4) = 0x78;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),0x78);
  s1st_fade_wait();
  x022_wait(0x1e);
  x022_actor_boing(0,3);
  x022_actor_boing(1,3);
  x022_actor_boing(2,3);
  x022_actor_boing(3,3);
  x022_actor_boing(0x3d,3);
  x022_actor_wait_script(0x3d);
  x022_wait(0x28);
  x022_actor_boing(3,2);
  x022_actor_wait_script(3);
  x022_say(3,0x80);
  x022_wait(10);
  x022_actor_boing(2,2);
  x022_actor_wait_script(2);
  x022_actor_run_script_tgt(2,0x10003,0x6062b20);
  x022_say(2,0x80);
  x022_wait(10);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_run_script_tgt(3,0x1003d,0x6062b20);
  x022_actor_run_script_tgt(2,0x1003d,0x6062b20);
  x022_wait(0x14);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_boing(1,1);
  x022_actor_wait_script(1);
  x022_wait(10);
  x022_actor_run_script_tgt(1,0x1003d,0x6062b20);
  x022_say(1,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_wait(0x14);
  x022_actor_boing(0,1);
  x022_actor_wait_script(0);
  x022_say(0,0x80);
  x022_wait(10);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_run_script_tgt(0,0x10001,0x6062b20);
  x022_actor_run_script_tgt(1,0x10000,0x6062b20);
  x022_wait(0x1e);
  x022_actor_run_script_arg(0,0,0x6062b34);
  x022_actor_run_script_arg(1,0,0x6062b34);
  x022_actor_run_script_arg(2,0,0x6062b34);
  x022_actor_run_script_arg(3,0,0x6062b34);
  x022_actor_run_script_arg(0x3d,0,0x6062b34);
  x022_wait(10);
  x022_actor_boing(1,1);
  x022_actor_wait_script(1);
  x022_say(1,0x80);
  x022_wait(10);
  x022_actor_set_anim(0,3);
  x022_actor_set_anim(0x3d,3);
  x022_actor_set_anim(3,3);
  x022_actor_set_anim(2,3);
  x022_wait(0x1e);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_set_anim(1,3);
  x022_actor_wait_anim(1);
  x022_wait(10);
  x022_camera_set_speed(0x80000,0x40000);
  x022_camera_move(0x2d00000,0xff380000,0x5d00000,1);
  x022_camera_rotate(0xf0000,0xffe20000,0x1e,0);
  x022_camera_wait();
  x022_wait(10);
  x022_actor_set_speed(1,0x60000,0x30000);
  x022_actor_walk_to(1,0x2d00000,0x5300000);
  x022_actor_wait_move(1);
  x022_actor_walk_to(1,0x2d00000,0x5700000);
  x022_actor_wait_move(1);
  x022_wait(10);
  x022_actor_boing(1,1);
  x022_actor_wait_script(1);
  s1st_sound_cmd(0x209);
  x022_wait(0x3c);
  s1st_sound_cmd(0x21f);
  x005_camera_shake(0x10000,1);
  x022_wait(0x14);
  x022_actor_balloon(0,0);
  x022_actor_balloon(1,0);
  x022_actor_balloon(2,0);
  x022_actor_balloon(3,0);
  x022_actor_balloon(0x3d,0);
  x022_wait(100);
  s1st_sound_cmd(0xfb);
  x005_camera_shake(0,0);
  x022_wait(0x28);
  x022_camera_move(0x2d00000,0xff380000,0x5100000,1);
  x022_camera_rotate(0xfff10000,0xffe20000,0x1e,0);
  x022_camera_wait();
  x022_wait(0x14);
  x022_actor_run_script_tgt(0,0x1003d,0x6062b20);
  x022_actor_run_script_tgt(0x3d,0x10000,0x6062b20);
  x022_wait(0x14);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_set_anim(0,3);
  x022_actor_wait_anim(0);
  x022_wait(10);
  x022_actor_run_script_arg(1,-0x8000,0x6062b34);
  x022_wait(10);
  x022_actor_walk_to(1,0x2d00000,0x5300000);
  x022_actor_wait_move(1);
  x022_actor_run_script_arg(1,-0x5000,0x6062b34);
  x022_actor_walk_to(1,0x2b00000,0x5100000);
  x022_actor_wait_move(1);
  x022_actor_run_script_tgt(1,0x10000,0x6062b20);
  x022_wait(10);
  x022_actor_boing(3,1);
  x022_actor_wait_script(3);
  x022_actor_run_script_tgt(3,0x10000,0x6062b20);
  x022_wait(10);
  x022_say(3,0x80);
  x022_wait(10);
  x022_actor_boing(0,1);
  x022_actor_wait_script(0);
  x022_actor_run_script_tgt(0,0x1003d,0x6062b20);
  x022_wait(10);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_run_script_arg(0x3d,0,0x6062b34);
  iVar2 = x022_actor_get(0x40);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x022_actor_get(0x41);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  (*(volatile u32 *)0x060636CC) = x022_actor_get(0x40);
  (*(volatile u32 *)0x060636D0) = x022_actor_get(0x41);
  x022_camrig_start();
  x022_camrig_bind((*(volatile u32 *)0x060636CC),(*(volatile u32 *)0x060636D0),0);
  *(undefined1 *)((*(volatile u32 *)0x060636CC) + 0x5d) = 0;
  *(undefined1 *)((*(volatile u32 *)0x060636D0) + 0x5d) = 0;
  x022_camrig_hold();
  s1st_wait_frames(1);
  x022_caminfo_track_off();
  s1st_wait_frames(1);
  x022_obj_move_frames((*(volatile u32 *)0x060636CC),0x1940000,0xfed20000,0x3890000,0x1e);
  x022_obj_move_frames((*(volatile u32 *)0x060636D0),0x5370000,0xff170000,0x7ec0000,0x1e);
  x022_obj_wait_move((*(volatile u32 *)0x060636D0));
  x022_wait(0x14);
  f_0605F3A0(0x310,0xffffff40,0x530);
  x022_obj_move_frames((*(volatile u32 *)0x060636CC),0x3280000,0xfe4e0000,0x3550000,0x1e);
  x022_obj_move_frames((*(volatile u32 *)0x060636D0),0x2d00000,0xff3f0000,0x5100000,0x1e);
  x022_obj_wait_move((*(volatile u32 *)0x060636D0));
  iVar2 = x002_flag_test(0xcb5);
  if (iVar2 != 0) {
    (*(volatile u32 *)0x06023B04) = 0x9b1;
  }
  x022_actor_boing(2,2);
  x022_actor_wait_script(2);
  x022_say(2,0x80);
  x022_wait(10);
  x022_actor_run_script_tgt(1,0x10002,0x6062b20);
  x022_wait(10);
  x022_actor_boing(1,2);
  x022_actor_wait_script(1);
  x022_say(1,0x80);
  x022_wait(10);
  x022_actor_run_script_tgt(0x3d,0x10001,0x6062b20);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_actor_wait_script(0x3d);
  x022_say(0x3d,0x80);
  x022_wait(10);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  f_0605F4DC();
  iVar2 = x002_flag_test(0xcb2);
  bVar3 = iVar2 != 0;
  iVar2 = x002_flag_test(0xcb5);
  if (iVar2 != 0) {
    bVar3 = bVar3 + 1;
  }
  iVar2 = x002_flag_test(0xc2f);
  if (iVar2 != 0) {
    bVar3 = bVar3 + 1;
  }
  if (bVar3 < 3) {
    x002_flag_set(0x147);
    x002_flag_set(0x109);
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 999;
    iVar2 = (*(volatile u32 *)0x0602A054);
    *(undefined2 *)((*(volatile u32 *)0x0602A054) + 0x10) = 0x1f;
    *(undefined2 *)(iVar2 + 0x12) = 0;
  }
  else {
    x002_flag_set(0xc54);
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 3;
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605F4DC) void f_0605F4DC(void)
{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  do {
    iVar1 = x002_get_unit_record(iVar2);
    if (*(char *)(iVar1 + 0x98) == '\x01') {
      *(char *)(iVar1 + 0x98) = '\0';
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0x3c);
  iVar2 = 0x80;
  do {
    iVar1 = x002_get_unit_record(iVar2);
    if (*(char *)(iVar1 + 0x98) == '\x01') {
      *(char *)(iVar1 + 0x98) = '\0';
      *(undefined2 *)(iVar1 + 0x82) = 0;
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0xbc);
  iVar2 = x002_flag_test(0xcb5);
  iVar1 = 3;
  if (iVar2 == 0) {
    iVar1 = 2;
  }
  x002_scenario(iVar1);
  iVar2 = (*(volatile u32 *)0x0602A054);
  *(undefined2 *)((*(volatile u32 *)0x0602A054) + 0x2c) = 0xffff;
  *(undefined2 *)(iVar2 + 0x2a) = 0;
  x002_flag_clear(0x22a);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#undef f_0605E0F8
void f_0605E0F8(void);

ORIG(0x0605E0F8) void f_0605E0F8(void)
{
  undefined2 *puVar1;
  int iVar2;
  int iVar3;
  
  s1st_sound_cmd(0x33);
  s1st_wait_frames(10);
  x002_cutscene_begin();
  x022_load_char_sprites(0x60624e4,0x245000);
  s1st_load_wait();
  x022_actors_add(0x606243c);
  x022_actor_set_pos(7,0x10000000,0x10000000);
  iVar2 = x022_actor_get(0x3d);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x022_actor_get(1);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x022_actor_get(2);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x022_actor_get(3);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x022_actor_get(0);
  *(undefined1 *)(iVar2 + 0x5d) = 1;
  iVar2 = x022_actor_get(0);
  iVar3 = x022_actor_get(0x3d);
  *(undefined4 *)(iVar2 + 0x50) = *(undefined4 *)(iVar3 + 0x50);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x2f00000,0x1d00000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x9000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  x022_camera_move(0x2f00000,0xff380000,0x2900000,0);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  x022_actor_set_speed(0,0x30000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x2f00000,0x2900000,0x2900000); /* r7 left over from the camera/fade calls in the original */
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x022_actor_set_speed(0x3d,0x30000,0x10000);
  x022_actor_set_speed(1,0x30000,0x10000);
  x022_actor_set_speed(2,0x30000,0x10000);
  x022_actor_set_speed(3,0x30000,0x10000);
  iVar2 = x022_actor_get(0x3d);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  iVar2 = x022_actor_get(1);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  iVar2 = x022_actor_get(2);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  iVar2 = x022_actor_get(3);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  x022_actor_walk_to(0x3d,0x3100000,0x2800000);
  x022_actor_walk_to(1,0x2d00000,0x2800000);
  x022_actor_walk_to(2,0x2e00000,0x2600000);
  x022_actor_walk_to(3,0x3000000,0x2600000);
  x022_wait(0xe);
  x022_actor_run_script_arg(0x3d,0,0x6062b34);
  x022_actor_run_script_arg(1,0,0x6062b34);
  x022_actor_run_script_arg(2,0,0x6062b34);
  x022_actor_run_script_arg(3,0,0x6062b34);
  x022_wait(0x1e);
  x022_actor_boing(2,1);
  x022_actor_wait_script(2);
  x022_actor_run_script_tgt(2,0x10003,0x6062b20);
  x022_wait(10);
  (*(volatile u32 *)0x06023B04) = 0x985;
  x022_say(2,0x80);
  x022_wait(10);
  x022_actor_run_script_tgt(3,0x10002,0x6062b20);
  x022_wait(10);
  x022_actor_set_anim(3,3);
  x022_actor_wait_anim(3);
  x022_say(3,0x80);
  x022_wait(10);
  x022_actor_set_anim(2,3);
  x022_actor_set_anim(3,3);
  x022_wait(0x1e);
  x022_actor_run_script_tgt(1,0x10000,0x6062b20);
  x022_wait(10);
  x022_actor_boing(1,1);
  x022_actor_wait_script(1);
  x022_say(1,0x80);
  x022_portrait_preload(0x3d);
  x022_actor_run_script_tgt(0,0x10001,0x6062b20);
  x022_wait(0xf);
  x022_actor_set_anim(0,3);
  x022_actor_wait_anim(0);
  x022_wait(10);
  x022_actor_run_script_tgt(0x3d,0x10001,0x6062b20);
  x022_actor_set_anim(0x3d,4);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_boing(0,1);
  x022_actor_boing(1,1);
  x022_actor_wait_script(1);
  x022_wait(5);
  x022_actor_run_script_tgt(0,0x1003d,0x6062b20);
  x022_actor_run_script_tgt(1,0x1003d,0x6062b20);
  x022_wait(0x14);
  x022_actor_set_anim(0,3);
  x022_wait(5);
  x022_actor_set_anim(1,3);
  x022_wait(0x1e);
  x022_actor_run_script_arg(0x3d,0,0x6062b34);
  x022_wait(10);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_say(0x3d,0x80);
  s1st_sound_cmd(0x23);
  x022_wait(10);
  x022_actor_run_script_arg(0,0,0x6062b34);
  x022_actor_run_script_arg(1,0,0x6062b34);
  x022_actor_run_script_arg(2,0,0x6062b34);
  x022_actor_run_script_arg(3,0,0x6062b34);
  x022_wait(10);
  (*(u16 *volatile *)0x0603CA80)[10] = 0x3000;
  x022_camera_set_speed(0x180000,0xc0000);
  (*(u16 *volatile *)0x0603CA80)[1] = 0xf000;
  x022_camera_follow(0x3e,1);
  x022_camera_wait();
  x022_wait(0x50);
  x022_actor_boing(0x3e,1);
  x022_actor_wait_script(0x3e);
  x022_say(0x3e,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x3e,4);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x3e,3);
  x022_say(0x3e,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x3e,4);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x200);
  x022_wait(0x14);
  x022_actor_boing(0x3e,1);
  x022_actor_wait_script(0x3e);
  x022_wait(10);
  x022_say(0x3e,0x80);
  x022_wait(10);
  x022_say(0,0x100);
  x022_wait(0x28);
  x022_actor_set_anim(0x3e,3);
  x022_say(0x3e,0x80);
  x022_wait(10);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x9000;
  x022_camera_follow(0,1);
  x022_camera_wait();
  x022_wait(0x46);
  x022_actor_boing(1,1);
  x022_actor_wait_script(1);
  x022_actor_run_script_tgt(1,0x10000,0x6062b20);
  x022_wait(10);
  x022_say(1,0x80);
  x022_wait(10);
  x022_actor_run_script_tgt(0,0x10001,0x6062b20);
  x022_wait(10);
  x022_actor_boing(0,1);
  x022_actor_wait_script(0);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_actor_wait_script(0x3d);
  x022_actor_set_anim(0x3d,4);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_run_script_tgt(0,0x1003d,0x6062b20);
  x022_actor_run_script_tgt(0x3d,0x10000,0x6062b20);
  x022_wait(0x1e);
  x022_actor_run_script_arg(0,0,0x6062b34);
  x022_actor_run_script_arg(0x3d,0,0x6062b34);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_actor_wait_script(0x3d);
  x022_say(0x3d,0x80);
  x022_wait(0x1e);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  s1st_sound_cmd(0xf0);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  x002_cutscene_end();
  return;
}

