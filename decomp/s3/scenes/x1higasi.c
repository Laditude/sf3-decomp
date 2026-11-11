/* X1HIGASI.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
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
#define f_0605F4DC ((s32 (*)())FN(0x0605F4DC))
#define f_0605F5D8 ((s32 (*)())FN(0x0605F5D8))
undefined4 f_0605E06C(void);
void f_0605E0F8(void);
void f_0605E7F4(void);
void f_0605EB04(void);
void f_0605F714(void);

ORIG(0x0605E06C) undefined4 f_0605E06C(void)
{
  int iVar1;
  
  x006_invalidate_stream();
  x006_rebuild_blocks();
  s1st_wait_frames(0x1e);
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 1) {
    iVar1 = x002_flag_test(0xcb3);
    if (iVar1 == 0) {
      f_0605E0F8();
      x002_flag_set(0xcb3);
    }
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 2) {
    f_0605EB04();
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 5) {
    f_0605E7F4();
  }
  return 0;
}

ORIG(0x0605E0F8) void f_0605E0F8(void)
{
  undefined2 *puVar1;
  int iVar2;
  int iVar3;
  
  s1st_sound_cmd(0x15);
  s1st_wait_frames(10);
  x002_cutscene_begin();
  x022_load_char_sprites(0x606271c,0x245000);
  s1st_load_wait();
  x022_actors_add(0x6062674);
  x022_actor_set_pos(7,0x10000000,0x10000000);
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x7000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  x022_camera_move(0x4f00000,0xff380000,0x2900000,0);
  iVar2 = x022_actor_get(0x15);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x022_actor_get(0x3d);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x022_actor_get(0x16);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x022_actor_get(0x17);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x022_actor_get(0x14);
  *(undefined1 *)(iVar2 + 0x5d) = 1;
  iVar2 = x022_actor_get(0x14);
  iVar3 = x022_actor_get(0x3d);
  *(undefined4 *)(iVar2 + 0x50) = *(undefined4 *)(iVar3 + 0x50);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x4f00000,0x2000000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_actor_set_speed(0x14,0x30000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x4f00000,0x2900000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x022_actor_set_speed(0x15,0x30000,0x10000);
  x022_actor_set_speed(0x3d,0x30000,0x10000);
  x022_actor_set_speed(0x16,0x30000,0x10000);
  x022_actor_set_speed(0x17,0x30000,0x10000);
  iVar2 = x022_actor_get(0x15);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  iVar2 = x022_actor_get(0x3d);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  iVar2 = x022_actor_get(0x16);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  iVar2 = x022_actor_get(0x17);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  x022_actor_walk_to(0x15,0x4d00000,0x2800000);
  x022_actor_walk_to(0x3d,0x5100000,0x2800000);
  x022_actor_walk_to(0x16,0x5000000,0x2600000);
  x022_actor_walk_to(0x17,0x4e00000,0x2600000);
  x022_wait(0xe);
  x022_actor_run_script_arg(0x15,0,0x6062d6c);
  x022_actor_run_script_arg(0x3d,0,0x6062d6c);
  x022_actor_run_script_arg(0x16,0,0x6062d6c);
  x022_actor_run_script_arg(0x17,0,0x6062d6c);
  x022_wait(0x1e);
  x022_actor_boing(0x15,2);
  x022_actor_wait_script(0x15);
  (*(volatile u32 *)0x06023B04) = 0x9b4;
  x022_say(0x15,0x80);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_actor_wait_script(0x3d);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_boing(0x17,1);
  x022_actor_wait_script(0x17);
  x022_wait(10);
  x022_actor_run_script_arg(0x17,-0x4000,0x6062d6c);
  x022_wait(10);
  x022_say(0x17,0x80);
  x022_wait(10);
  x022_actor_run_script_tgt(0x16,0x10017,0x6062d58);
  x022_wait(10);
  x022_actor_set_anim(0x16,3);
  x022_actor_wait_anim(0x16);
  x022_say(0x16,0x100);
  x022_wait(10);
  x022_actor_boing(0x17,2);
  x022_actor_wait_script(0x17);
  x022_wait(3);
  x022_actor_run_script_tgt(0x17,0x10016,0x6062d58);
  x022_wait(10);
  x022_actor_set_anim(0x17,4);
  x022_actor_wait_anim(0x17);
  x022_actor_set_anim(0x17,4);
  x022_say(0x17,0x80);
  x022_wait(10);
  x022_actor_boing(0x16,1);
  x022_actor_wait_script(0x16);
  x022_wait(10);
  x022_say(0x16,0x200);
  x022_wait(10);
  x022_actor_boing(0x14,2);
  x022_actor_wait_script(0x14);
  x022_wait(10);
  x022_say(0x14,0x200);
  x022_wait(10);
  x022_actor_run_script_tgt(0x16,0x10014,0x6062d58);
  x022_actor_run_script_tgt(0x17,0x10014,0x6062d58);
  x022_wait(10);
  x022_actor_run_script_arg(0x15,0,0x6062d6c);
  x022_wait(10);
  x022_actor_set_anim(0x15,3);
  x022_actor_wait_anim(0x15);
  x022_say(0x15,0x80);
  x022_wait(10);
  s1st_sound_cmd(0xfb);
  x022_say(0x3e,0x80);
  x022_actor_run_script_tgt(0x14,0x10015,0x6062d58);
  x022_actor_run_script_tgt(0x15,0x10014,0x6062d58);
  x022_actor_run_script_tgt(0x16,0x10017,0x6062d58);
  x022_actor_run_script_tgt(0x17,0x10016,0x6062d58);
  x022_wait(0x1e);
  x022_actor_run_script_arg(0x14,0,0x6062d6c);
  x022_actor_run_script_arg(0x15,0,0x6062d6c);
  x022_actor_run_script_arg(0x17,0,0x6062d6c);
  x022_actor_run_script_arg(0x16,0,0x6062d6c);
  x022_wait(10);
  (*(u16 *volatile *)0x0603CA80)[10] = 0x3000;
  x022_camera_set_speed(0x180000,0xc0000);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x1000;
  x022_camera_follow(0x3e,1);
  x022_camera_wait();
  s1st_sound_cmd(0x3f);
  x022_wait(0x50);
  x022_actor_set_anim(0x3e,4);
  x022_actor_wait_anim(0x3e);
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
  x022_actor_run_script_arg(0x3e,-0x4000,0x6062d6c);
  x022_wait(10);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_wait(10);
  x022_say(0x14,0x100);
  x022_actor_run_script_arg(0x3e,-0x8000,0x6062d6c);
  x022_wait(0x1e);
  x022_actor_boing(0x3e,1);
  x022_actor_wait_script(0x3e);
  x022_say(0x3e,0x80);
  x022_wait(10);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x7000;
  x022_camera_follow(0x14,1);
  x022_camera_wait();
  x022_wait(0x50);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_actor_run_script_tgt(0x3d,0x10014,0x6062d58);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_boing(0x14,1);
  x022_actor_wait_script(0x14);
  x022_say(0x14,0x100);
  x022_wait(10);
  x022_actor_boing(0x15,1);
  x022_actor_wait_script(0x15);
  x022_say(0x15,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x15,4);
  x022_actor_wait_anim(0x15);
  x022_say(0x15,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_wait(10);
  x022_actor_run_script_tgt(0x15,0x1003d,0x6062d58);
  x022_actor_run_script_tgt(0x3d,0x10015,0x6062d58);
  x022_wait(0x14);
  x022_actor_set_anim(0x15,3);
  x022_actor_set_anim(0x3d,3);
  x022_wait(0x1e);
  x022_actor_run_script_arg(0x15,0,0x6062d6c);
  x022_actor_run_script_arg(0x3d,0,0x6062d6c);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_actor_wait_script(0x3d);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x14,3);
  x022_actor_set_anim(0x15,3);
  x022_actor_set_anim(0x3d,3);
  x022_actor_set_anim(0x16,3);
  x022_actor_set_anim(0x17,3);
  x022_wait(0x1e);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  s1st_sound_cmd(0xf0);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E7F4) void f_0605E7F4(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x022_camera_obj();
  *(undefined1 *)(iVar1 + 0x5d) = 0;
  x022_load_char_sprites(0x6062838,0x245000);
  s1st_load_wait();
  x022_actors_add(0x6062730);
  x022_actor_set_pos(7,0x10000000,0x10000000);
  x022_camera_follow(0x3e,0);
  iVar1 = x022_actor_get(0x3f);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  (*(volatile u32 *)0x06023B04) = 0x9c8;
  x022_say(0x3e,0x80);
  x022_wait(10);
  x022_camera_follow(0x3e,0);
  x022_camera_wait();
  x022_wait(10);
  x022_actor_boing(0x3e,2);
  x022_actor_wait_script(0x3e);
  x022_say(0x3e,0x80);
  x022_wait(10);
  x022_actor_run_script_arg(0x3e,-0x4000,0x6062d6c);
  x022_wait(0x14);
  x022_say(0x3e,0x80);
  x022_wait(10);
  x022_actor_boing(0x3e,2);
  x022_actor_wait_script(0x3e);
  x022_say(0x3e,0x80);
  x022_wait(10);
  x022_say(0x14,0x80);
  x022_wait(10);
  x022_actor_boing(0x3e,2);
  x022_actor_wait_script(0x3e);
  x022_say(0x3e,0x80);
  x022_wait(10);
  x022_actor_boing(0x3e,2);
  x022_actor_wait_script(0x3e);
  x022_say(0x3e,0x80);
  x022_wait(10);
  x022_say(0x14,0x80);
  x022_wait(10);
  x022_actor_boing(0x3e,2);
  x022_actor_wait_script(0x3e);
  x022_say(0x3e,0x80);
  x022_wait(10);
  iVar1 = x002_flag_test(0xcb2);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9d1;
    x022_say(0x3d,0x80);
    x022_wait(10);
    iVar1 = x022_actor_get(0x40);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = x022_actor_get(0x41);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    (*(volatile u32 *)0x060638FC) = x022_actor_get(0x40);
    (*(volatile u32 *)0x06063900) = x022_actor_get(0x41);
    x022_camrig_start();
    x022_camrig_bind((*(volatile u32 *)0x060638FC),(*(volatile u32 *)0x06063900),0);
    *(undefined1 *)((*(volatile u32 *)0x060638FC) + 0x5d) = 0;
    *(undefined1 *)((*(volatile u32 *)0x06063900) + 0x5d) = 0;
    x022_camrig_hold();
    s1st_wait_frames(1);
    x022_caminfo_track_off();
    x022_wait(0x14);
    x022_obj_move_frames((*(volatile u32 *)0x060638FC),0x6da0000,0xfe810000,0x4a90000,0x1e);
    x022_obj_move_frames((*(volatile u32 *)0x06063900),0x1c50000,0xff3b0000,0x5f00000,0x1e);
    x022_obj_wait_move((*(volatile u32 *)0x06063900));
    f_0605F5D8(0x2f0,0xffffff40,0x510);
    x022_obj_move_frames((*(volatile u32 *)0x060638FC),0x4b70000,0xfe4a0000,0x3750000,0x1e);
    x022_obj_move_frames((*(volatile u32 *)0x06063900),0x5100000,0xff3b0000,0x5300000,0x1e);
    x022_obj_wait_move((*(volatile u32 *)0x06063900));
    x022_say(0x3d,0x80);
    x022_wait(10);
    x022_say(0x14,0x80);
    x022_wait(10);
    x022_say(0x3d,0x80);
    x022_wait(10);
  }
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
  x002_cutscene_end();
  return;
}

ORIG(0x0605EB04) void f_0605EB04(void)
{
  undefined2 *puVar1;
  int iVar2;
  byte bVar3;
  code *pcVar4;
  dword dVar5;
  dword dVar6;
  
  x002_cutscene_begin();
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x022_load_char_sprites(0x6062954,0x245000);
  s1st_load_wait();
  x022_cutscene_start(0x606284c);
  x022_actor_set_pos(7,0x10000000,0x10000000);
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0xf000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  x022_camera_move(0x4c00000,0xff380000,0x5100000,0);
  s1st_wait_frames(0x14);
  x022_camera_move(0x5100000,0xff380000,0x5100000,0);
  iVar2 = x022_actor_get(0x3f);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  (*(volatile u32 *)0x06023B04) = 0x9d5;
  x022_wait(10);
  x022_actor_boing(0x3e,1);
  x022_actor_wait_script(0x3e);
  x022_say(0x3e,0x80);
  x022_wait(10);
  x022_actor_boing(0x3e,1);
  x022_actor_wait_script(0x3e);
  x022_wait(10);
  x022_say(0x3e,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x3e,2);
  x022_actor_wait_script(0x3e);
  x022_wait(0x14);
  x022_say(0x3e,0x80);
  x022_wait(10);
  x022_actor_boing(0x3e,1);
  x022_actor_wait_script(0x3e);
  x022_wait(0x1e);
  x022_actor_set_anim(0x3e,4);
  x022_say(0x3e,0x80);
  x022_actor_run_script_arg(0x3e,-0x1000,0x6062d6c);
  x022_wait(10);
  x022_actor_boing(0x3e,1);
  x022_actor_wait_script(0x3e);
  x022_say(0x3e,0x80);
  x022_wait(10);
  s1st_sound_cmd(0x21c);
  x022_fade_color(-0x40,-0x40,-0x40);
  s1st_fade_wait();
  x022_wait(0x1e);
  iVar2 = x022_actor_get(0x3f);
  *(dword *)(iVar2 + 0x20) = 0x30000;
  f_0605F4DC(0x3f);
  (*(volatile u32 *)0x06023AF4) = 3;
  s1st_fade_white((*(volatile u32 *)0x06023AF0),3);
  s1st_fade_wait();
  x022_actor_set_pos(0x3e,0x10000000,0x10000000);
  x022_wait(0x14);
  (*(volatile u32 *)0x06023AF4) = 0x78;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),0x78);
  s1st_fade_wait();
  x022_wait(0x1e);
  x022_actor_boing(0x14,3);
  x022_actor_boing(0x15,3);
  x022_actor_boing(0x16,3);
  x022_actor_boing(0x17,3);
  x022_actor_boing(0x3d,3);
  x022_actor_wait_script(0x3d);
  x022_wait(0x28);
  x022_actor_run_script_arg(0x17,0x4000,0x6062d6c);
  x022_wait(10);
  x022_actor_run_script_arg(0x17,0,0x6062d6c);
  x022_wait(2);
  x022_actor_run_script_arg(0x17,-0x4000,0x6062d6c);
  x022_wait(10);
  x022_actor_run_script_arg(0x17,0,0x6062d6c);
  x022_wait(10);
  x022_actor_boing(0x17,2);
  x022_actor_wait_script(0x17);
  x022_say(0x17,0x80);
  x022_wait(10);
  x022_actor_boing(0x16,1);
  x022_actor_wait_script(0x16);
  x022_say(0x16,0x80);
  x022_wait(10);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x15,3);
  x022_actor_wait_anim(0x15);
  x022_say(0x15,0x80);
  x022_wait(10);
  x022_actor_boing(0x14,2);
  x022_actor_wait_script(0x14);
  x022_actor_run_script_arg(0x14,0,0x6062d6c);
  x022_wait(10);
  x022_actor_boing(0x15,1);
  x022_actor_boing(0x3d,1);
  x022_actor_boing(0x16,1);
  x022_actor_boing(0x17,1);
  x022_wait(0x14);
  x022_actor_run_script_arg(0x15,0,0x6062d6c);
  x022_actor_run_script_arg(0x3d,0,0x6062d6c);
  x022_actor_run_script_arg(0x16,0,0x6062d6c);
  x022_actor_run_script_arg(0x17,0,0x6062d6c);
  x022_wait(0x1e);
  x022_actor_set_anim(0x17,3);
  x022_actor_wait_anim(0x17);
  x022_say(0x17,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x16,3);
  x022_actor_wait_anim(0x16);
  x022_say(0x16,0x80);
  x022_wait(10);
  x022_actor_run_script_tgt(0x14,0x10015,0x6062d58);
  x022_actor_run_script_tgt(0x15,0x10014,0x6062d58);
  x022_wait(0x14);
  x022_actor_set_anim(0x15,3);
  x022_actor_wait_anim(0x15);
  x022_say(0x15,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_actor_run_script_arg(0x15,0,0x6062d6c);
  x022_actor_run_script_arg(0x14,0,0x6062d6c);
  x022_wait(10);
  x022_camera_set_speed(0x80000,0x40000);
  x022_camera_move(0x5100000,0xff380000,0x5d00000,1);
  x022_camera_rotate(0xf0000,0xf0000,0x1e,0);
  x022_camera_wait();
  x022_wait(10);
  x022_actor_set_speed(0x15,0x60000,0x30000);
  x022_actor_walk_to(0x15,0x5100000,0x5300000);
  x022_actor_wait_move(0x15);
  x022_actor_walk_to(0x15,0x5100000,0x5700000);
  x022_actor_wait_move(0x15);
  x022_actor_set_anim(0x15,3);
  x022_actor_wait_anim(0x15);
  x022_wait(0x14);
  x022_actor_boing(0x15,1);
  x022_actor_wait_script(0x15);
  s1st_sound_cmd(0x209);
  x022_wait(10);
  x022_actor_run_script_tgt(0x16,0x10017,0x6062d58);
  x022_actor_run_script_tgt(0x17,0x10016,0x6062d58);
  x022_wait(0x1e);
  x022_actor_run_script_arg(0x16,0,0x6062d6c);
  x022_actor_run_script_arg(0x17,0,0x6062d6c);
  x022_wait(0x14);
  s1st_sound_cmd(0x21f);
  x005_camera_shake(0x10000,1);
  x022_wait(0x14);
  x022_actor_balloon(0x14,0);
  x022_actor_balloon(0x15,0);
  x022_actor_balloon(0x17,0);
  x022_actor_balloon(0x16,0);
  x022_actor_balloon(0x3d,0);
  x022_wait(100);
  s1st_sound_cmd(0xfb);
  x005_camera_shake(0,0);
  x022_wait(10);
  x022_camera_move(0x5100000,0xff380000,0x5100000,1);
  x022_camera_rotate(0xfff10000,0xf0000,0x1e,0);
  x022_camera_wait();
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_actor_wait_script(0x3d);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_run_script_tgt(0x14,0x1003d,0x6062d58);
  x022_wait(10);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_actor_run_script_arg(0x15,-0x8000,0x6062d6c);
  x022_wait(10);
  x022_actor_walk_to(0x15,0x5100000,0x5300000);
  x022_actor_wait_move(0x15);
  x022_actor_run_script_arg(0x15,-0x5000,0x6062d6c);
  x022_actor_walk_to(0x15,0x4f00000,0x5100000);
  x022_actor_wait_move(0x15);
  x022_actor_run_script_tgt(0x15,0x10014,0x6062d58);
  x022_wait(10);
  x022_actor_run_script_tgt(0x14,0x10015,0x6062d58);
  x022_wait(10);
  x022_actor_boing(0x14,1);
  x022_actor_wait_script(0x14);
  x022_say(0x14,0x80);
  x022_wait(10);
  x022_actor_boing(0x15,1);
  x022_actor_wait_script(0x15);
  x022_actor_run_script_tgt(0x15,0x10014,0x6062d58);
  x022_wait(10);
  x022_actor_set_anim(0x15,3);
  x022_actor_wait_anim(0x15);
  x022_say(0x15,0x80);
  x022_actor_run_script_arg(0x15,0,0x6062d6c);
  x022_wait(10);
  iVar2 = x022_actor_get(0x40);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x022_actor_get(0x41);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  (*(volatile u32 *)0x06063904) = x022_actor_get(0x40);
  (*(volatile u32 *)0x06063908) = x022_actor_get(0x41);
  x022_camrig_start();
  x022_camrig_bind((*(volatile u32 *)0x06063904),(*(volatile u32 *)0x06063908),0);
  *(undefined1 *)((*(volatile u32 *)0x06063904) + 0x5d) = 0;
  *(undefined1 *)((*(volatile u32 *)0x06063908) + 0x5d) = 0;
  x022_camrig_hold();
  s1st_wait_frames(1);
  x022_caminfo_track_off();
  x022_wait(0x14);
  x022_obj_move_frames((*(volatile u32 *)0x06063904),0x6400000,0xfeb40000,0x36d0000,0x1e);
  x022_obj_move_frames((*(volatile u32 *)0x06063908),0x2aa0000,0xff2e0000,0x7cc0000,0x1e);
  x022_obj_wait_move((*(volatile u32 *)0x06063908));
  x022_wait(0x14);
  f_0605F5D8(0x4d0,0xffffff40,0x530);
  x022_obj_move_frames((*(volatile u32 *)0x06063904),0x4150000,0xfe4d0000,0x3980000,0x1e);
  x022_obj_move_frames((*(volatile u32 *)0x06063908),0x5100000,0xff3e0000,0x5100000,0x1e);
  x022_obj_wait_move((*(volatile u32 *)0x06063908));
  iVar2 = x002_flag_test(0xcb2);
  if (iVar2 == 0) {
    x022_actor_run_script_tgt(0x17,0x10015,0x6062d58);
    x022_wait(10);
    x022_actor_boing(0x17,2);
    x022_actor_wait_script(0x17);
    x022_say(0x17,0x80);
    x022_wait(10);
    x022_actor_run_script_tgt(0x16,0x10017,0x6062d58);
    x022_wait(10);
    x022_actor_boing(0x16,2);
    x022_actor_wait_script(0x16);
    x022_say(0x16,0x80);
    x022_wait(10);
    dVar6 = 0x6062d58;
    dVar5 = 0x10016;
    pcVar4 = (code *)0x60703e4;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9e7;
    x022_actor_run_script_tgt(0x17,0x10016,0x6062d58);
    x022_wait(10);
    x022_actor_boing(0x17,2);
    x022_actor_wait_script(0x17);
    x022_say(0x17,0x80);
    x022_wait(10);
    x022_actor_run_script_tgt(0x16,0x10017,0x6062d58);
    x022_wait(10);
    x022_actor_boing(0x16,2);
    x022_actor_wait_script(0x16);
    x022_say(0x16,0x80);
    x022_wait(10);
    dVar6 = 0x6062d6c;
    dVar5 = 0xffffc000;
    pcVar4 = (code *)0x60703f0;
  }
  (*pcVar4)(0x15,dVar5,dVar6);
  x022_wait(10);
  x022_actor_boing(0x15,2);
  x022_actor_wait_script(0x15);
  x022_say(0x15,0x80);
  x022_wait(10);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  f_0605F714();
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

ORIG(0x0605F714) void f_0605F714(void)
{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  do {
    iVar1 = x002_get_unit_record(iVar2);
    if (*(char *)(iVar1 + 0x98) == '\x02') {
      *(char *)(iVar1 + 0x98) = '\0';
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0x3c);
  iVar2 = 0x80;
  do {
    iVar1 = x002_get_unit_record(iVar2);
    if (*(char *)(iVar1 + 0x98) == '\x02') {
      *(char *)(iVar1 + 0x98) = '\0';
      *(undefined2 *)(iVar1 + 0x82) = 0;
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0xbc);
  iVar2 = x002_flag_test(0xc2f);
  iVar1 = 1;
  if (iVar2 == 0) {
    iVar1 = 3;
  }
  x002_scenario(iVar1);
  iVar2 = (*(volatile u32 *)0x0602A054);
  *(undefined2 *)((*(volatile u32 *)0x0602A054) + 0x2c) = 0xffff;
  *(undefined2 *)(iVar2 + 0x2a) = 0;
  x002_flag_clear(0x22a);
  return;
}

