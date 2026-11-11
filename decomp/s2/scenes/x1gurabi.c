/* X1GURABI.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_0CE84 ((s32 (*)())FN1ST(0x0600CE84))
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0605E420 ((s32 (*)())FN(0x0605E420))
#define f_06062A48 ((s32 (*)())FN(0x06062A48))
undefined4 f_0605E06C(void);
void f_0605E108(void);
void f_0605E22C(void);
undefined4 f_0605E30C(void);
void f_0605EA80(void);
void f_0605FB94(undefined1 param_1);
void f_0605FE30(void);

ORIG(0x0605E06C) undefined4 f_0605E06C(void)
{
  undefined4 uVar1;
  
  uVar1 = f_06062A48(0x9eb);
  return uVar1;
}

ORIG(0x0605E108) void f_0605E108(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  iVar2 = x002_flag_test(0x900);
  if (iVar2 != 0) {
    x002_flag_set(0x138);
    x002_cutscene_begin();
    x022_camera_yaw_to(0x2d0000,0x28);
    x022_actor_set_speed(0x14,0x20000,0x10000);
    x022_wait(0x28);
    s1st_sound_cmd(0x20c);
    x022_actor_set_anim(0x14,2);
    (*(volatile u32 *)0x06023AF4) = 0xc;
    s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xc);
    s1st_fade_wait();
    x022_actor_set_pos(0x14,0x1200000,0x1500000);
    x022_actor_turn_to(0x14,-0x8000);
    x022_camera_follow(0x14,0);
    puVar1 = (*(s16 *volatile *)0x0603CA80);
    (*(s16 *volatile *)0x0603CA80)[1] = 0;
    *(*(u16 *volatile *)0x0603CA20) = *puVar1;
    (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
    x022_wait(10);
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E22C) void f_0605E22C(void)
{
  undefined2 *puVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  s1st_sound_cmd(0x20c);
  (*(volatile u32 *)0x06023AF4) = 0xc;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xc);
  s1st_fade_wait();
  x022_actor_set_pos(0x14,0x1e00000,0x5900000);
  x022_actor_turn_to(0x14,0);
  x022_camera_follow(0x14,0);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x8000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  x022_wait(10);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  return;
}

ORIG(0x0605E30C) undefined4 f_0605E30C(void)
{
  int iVar1;
  
  x005_camera_set_bounds(0x6062f74);
  x005_player_set_bounds(0x6062f7c);
  x002_cutscene_begin();
  f_0605FB94((s8)((int)(char)*(undefined2 *)((*(volatile u32 *)0x0602A054) + 0x12)));
  iVar1 = x002_flag_test(0x8d9);
  if (iVar1 == 1) {
    x022_actor_set_pos(0x3e,0x10000000,0x10000000);
    iVar1 = x002_flag_test(0x900);
    if (iVar1 == 1) {
      x022_actor_set_pos(0x3d,0x10000000,0x10000000);
    }
  }
  if ((((ushort)(*(short *)((*(volatile u32 *)0x0602A054) + 0x12) - 2U) < 2) ||
      (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 4)) && (iVar1 = x002_flag_test(0x8f6), iVar1 == 0)) {
    x022_cutscene_start(0x6062cd4);
    f_0605E420();
  }
  if ((*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 5) && (iVar1 = x002_flag_test(0x3be), iVar1 == 1)) {
    x022_cutscene_start(0x6062ddc);
    f_0605EA80();
  }
  x002_cutscene_end();
  (*(volatile u8 *)0x060B8E0E) = 0x11;
  (*(volatile u8 *)0x060B8E0F) = 0x11;
  return 0;
}

ORIG(0x0605EA80) void f_0605EA80(void)
{
  undefined2 *puVar1;
  int iVar2;
  code *pcVar3;
  undefined4 uVar4;
  
  x022_actor_set_pos(0x14,0x1f00000,0x5500000);
  x022_actor_turn_to(0x14,-0x8000);
  iVar2 = x022_actor_get(0x41);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x022_actor_get(0x44);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x022_actor_get(0x43);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 2;
  iVar2 = x022_actor_get(0x43);
  *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) | 0x40;
  iVar2 = x022_actor_get(0x3d);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 2;
  iVar2 = x022_actor_get(0x3d);
  *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) | 0x40;
  iVar2 = x022_actor_get(0x43);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  x022_actor_run_script(0x43,0x6062b90);
  (*(volatile u32 *)0x06023B04) = 0x9b0;
  x022_camera_move(0x1f00000,-1,0x6900000,0);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x8000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  s1st_sound_cmd(0xf0);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_rotate(0xf0000,0,100,0);
  x022_camera_set_speed(0x30000,0x18000);
  x022_camera_move(0x1e00000,0xffaa0000,0x5100000,1);
  x022_camera_wait();
  x022_wait(0x1e);
  x022_camera_set_speed(0x20000,0x10000);
  x022_camera_move(0x2000000,0xffaa0000,0x5100000,1);
  x022_camera_rotate(0xfff20000,0xffd80000,100,0);
  x022_wait(100);
  x022_actor_boing(0x15,2);
  x022_wait(0x14);
  x022_say(0x15,0x80);
  x022_wait(0x14);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_wait(10);
  x022_actor_turn_toward(0x14,0x3d);
  x022_wait(0x14);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_actor_run_script(0x3d,0x6062b3c);
  x022_say(0x3d,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_actor_run_script(0x3d,0x6062b3c);
  x022_say(0x3d,0x80);
  x022_wait(0x14);
  x022_say(0x41,0x80);
  x022_wait(10);
  x022_camera_rotate(0,0xffa10000,100,0);
  x022_wait(100);
  x022_actor_set_anim(0x41,1);
  x022_wait(0x14);
  x022_actor_boing(0x14,2);
  x022_actor_boing(0x3e,2);
  x022_actor_boing(0x15,2);
  x022_actor_boing(0x3f,2);
  x022_actor_boing(0x40,2);
  x022_actor_boing(0x42,2);
  x022_wait(0x14);
  x022_actor_balloon(0x14,0);
  x022_actor_balloon(0x3e,0);
  x022_actor_balloon(0x15,0);
  x022_actor_balloon(0x3f,0);
  x022_actor_balloon(0x40,0);
  x022_actor_balloon(0x42,0);
  x022_wait(0x1e);
  x022_camera_rotate(0,0xff4c0000,100,0);
  x022_wait(100);
  s1st_sound_cmd(0x222);
  iVar2 = x022_actor_get(0x44);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  x022_actor_set_anim(0x44,0);
  x022_wait(4);
  x022_actor_set_anim(0x41,3);
  x022_actor_set_anim(0x44,1);
  x022_wait(9);
  iVar2 = x022_actor_get(0x41);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  iVar2 = x022_actor_get(0x44);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  x022_wait(0x1e);
  x022_actor_set_anim(0x41,1);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_actor_run_script(0x3d,0x6062b3c);
  x022_say(0x3d,0x80);
  x022_wait(0x14);
  s1st_sound_cmd(0x33);
  x022_actor_boing(0x41,2);
  x022_wait(0x14);
  x022_actor_set_anim(0x41,3);
  x022_wait(10);
  x022_actor_boing(0x3e,2);
  x022_wait(10);
  x022_say(0x3e,0x80);
  x022_wait(0x14);
  x022_actor_set_pos(0x44,0x1f00000,0x5100000);
  s1st_sound_cmd(0x222);
  iVar2 = x022_actor_get(0x44);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  x022_actor_set_anim(0x44,0);
  x022_wait(4);
  iVar2 = x022_actor_get(0x3d);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  x022_actor_set_anim(0x44,1);
  x022_wait(9);
  iVar2 = x022_actor_get(0x44);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  x022_actor_set_pos(0x44,0x10000000,0x10000000);
  x022_actor_set_pos(0x3d,0x10000000,0x10000000);
  x022_wait(10);
  x022_actor_set_anim(0x41,1);
  x022_actor_boing(0x15,2);
  x022_wait(0x14);
  iVar2 = x022_actor_get(0x15);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x15,2);
  x022_actor_walk_to(0x15,0x2100000,0x5500000);
  x022_actor_wait_move(0x15);
  x022_actor_set_anim(0x15,1);
  x022_wait(1);
  iVar2 = x022_actor_get(0x15);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  x022_wait(10);
  x022_say(0x41,0x80);
  x022_wait(10);
  iVar2 = x022_actor_get(0x15);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x15,2);
  x022_actor_walk_to(0x15,0x2100000,0x5600000);
  x022_actor_wait_move(0x15);
  x022_actor_set_anim(0x15,1);
  x022_wait(1);
  iVar2 = x022_actor_get(0x15);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  x022_actor_set_anim(0x41,3);
  x022_wait(0x14);
  x022_actor_set_pos(0x44,0x1f00000,0x4f00000);
  s1st_sound_cmd(0x222);
  iVar2 = x022_actor_get(0x44);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  x022_actor_set_anim(0x44,0);
  x022_wait(4);
  iVar2 = x022_actor_get(0x41);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  x022_actor_set_anim(0x44,1);
  x022_wait(9);
  iVar2 = x022_actor_get(0x44);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  x022_actor_set_pos(0x44,0x10000000,0x10000000);
  x022_actor_set_pos(0x41,0x10000000,0x10000000);
  x022_wait(10);
  s1st_sound_cmd(0xf0);
  x022_actor_boing(0x14,2);
  x022_actor_boing(0x3e,2);
  x022_actor_boing(0x3f,2);
  x022_actor_boing(0x40,2);
  x022_actor_boing(0x41,2);
  x022_actor_boing(0x42,2);
  x022_actor_boing(0x43,2);
  x022_wait(0x14);
  x022_actor_turn_toward(0x15,0x14);
  x022_actor_turn_toward(0x14,0x15);
  x022_wait(0x14);
  x022_say(0x3f,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x14,2);
  x022_actor_boing(0x15,2);
  x022_actor_boing(0x3e,2);
  x022_actor_boing(0x43,2);
  x022_actor_boing(0x40,2);
  x022_actor_turn_toward(0x14,0x3f);
  x022_actor_turn_toward(0x15,0x3f);
  x022_actor_turn_toward(0x3e,0x3f);
  x022_actor_turn_toward(0x43,0x3f);
  x022_actor_turn_toward(0x40,0x3f);
  x022_wait(0x14);
  x002_play_scene_music();
  x022_camera_rotate(0,0x500000,100,0);
  x022_camera_follow(0x3f,1);
  x022_camera_wait();
  x022_wait(100);
  x022_actor_boing(0x3e,2);
  x022_wait(10);
  x022_say(0x3e,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x3f,2);
  x022_wait(0x14);
  x022_say(0x3f,0x80);
  x022_wait(0x14);
  x022_actor_turn_toward(0x15,0x14);
  x022_actor_turn_toward(0x14,0x15);
  x022_wait(0x14);
  x022_actor_turn_toward(0x15,0x3f);
  x022_actor_turn_toward(0x14,0x3f);
  x022_wait(0x14);
  x022_say(0x15,0x80);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3f,0x40);
  x022_actor_turn_toward(0x40,0x3f);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3f,0x15);
  x022_actor_turn_toward(0x40,0x15);
  x022_wait(0x14);
  x022_actor_boing(0x3e,2);
  x022_wait(0x14);
  x022_say(0x3e,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x3f,2);
  x022_wait(0x14);
  x022_say(0x3f,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x15,2);
  x022_wait(0x14);
  x022_say(0x15,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x3f,2);
  x022_wait(0x14);
  x022_say(0x3f,0x80);
  x022_wait(0x14);
  x022_actor_turn_toward(0x15,0x3e);
  x022_actor_turn_toward(0x3e,0x15);
  x022_wait(0x14);
  x022_actor_turn_toward(0x15,0x3f);
  x022_actor_turn_toward(0x3e,0x3f);
  x022_wait(0x14);
  x022_actor_boing(0x3f,2);
  x022_wait(0x14);
  x022_say(0x3f,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x14,2);
  x022_actor_boing(0x15,2);
  x022_actor_boing(0x3e,2);
  x022_wait(0x14);
  x022_actor_boing(0x3f,1);
  x022_wait(10);
  x022_say(0x3f,0x80);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3f,0x40);
  x022_wait(10);
  x022_say(0x3f,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x40,2);
  x022_wait(0x14);
  x022_actor_boing(0x3f,2);
  x022_wait(0x14);
  x022_say(0x3f,0x80);
  x022_wait(0x14);
  x022_actor_turn_toward(0x40,0x42);
  x022_wait(10);
  x022_actor_boing(0x40,2);
  x022_wait(0x14);
  x022_actor_boing(0x42,2);
  x022_wait(10);
  x022_actor_set_anim(0x42,2);
  x022_actor_walk_to(0x42,0x1100000,0x5b00000);
  x022_actor_wait_move(0x42);
  x022_actor_set_anim(0x42,1);
  x022_actor_set_anim(0x42,2);
  x022_actor_walk_to(0x42,0xf00000,0x7300000);
  x022_actor_wait_move(0x42);
  x022_actor_set_anim(0x42,1);
  x022_wait(0x14);
  x022_actor_set_anim(0x42,2);
  x022_actor_walk_to(0x42,0x1f00000,0x7300000);
  x022_actor_wait_move(0x42);
  x022_actor_set_anim(0x42,1);
  x022_actor_set_pos(0x42,0x10000000,0x10000000);
  x022_actor_turn_toward(0x40,0x14);
  x022_actor_turn_toward(0x3f,0x14);
  x022_wait(0x14);
  x022_say_keep(0x3f,0x80);
  iVar2 = x022_ask_yes_no(0x14,0);
  if (iVar2 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9c4;
    x022_actor_boing(0x3f,2);
    x022_wait(10);
    x022_say(0x3f,0x80);
    pcVar3 = (code *)0x602a0a8;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9c5;
    x022_actor_boing(0x3f,2);
    x022_wait(0x14);
    x022_say(0x3f,0x80);
    x022_wait(0x14);
    x022_actor_boing(0x40,2);
    x022_wait(0x14);
    x022_say(0x40,0x80);
    x022_wait(0x14);
    pcVar3 = (code *)0x602a09c;
  }
  (*pcVar3)(0x8fc);
  (*(volatile u32 *)0x06023B04) = 0x9c7;
  x022_actor_turn_toward(0x14,0x15);
  x022_wait(10);
  x022_actor_turn_toward(0x15,0x14);
  x022_wait(0x14);
  x022_actor_turn_toward(0x14,0x3e);
  x022_wait(10);
  x022_actor_turn_toward(0x3e,0x14);
  x022_wait(0x14);
  x022_actor_turn_toward(0x14,0x40);
  x022_wait(0x14);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_wait(10);
  x022_actor_set_speed(0x43,0x20000,0x10000);
  iVar2 = x022_actor_get(0x43);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  x022_actor_walk_to(0x43,0x1b00000,0x5a00000);
  x022_camera_move(0x1a00000,0xffaa0000,0x5a00000,1);
  x022_camera_rotate(0xe0000,0x3c0000,100,0);
  x022_wait(100);
  x022_actor_boing(0x3f,2);
  x022_wait(0x14);
  x022_say(0x3f,0x80);
  x022_actor_balloon(0x14,0);
  x022_actor_balloon(0x3e,0);
  x022_actor_balloon(0x15,0);
  x022_actor_balloon(0x40,0);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3f,0x43);
  x022_actor_turn_toward(0x40,0x43);
  x022_actor_turn_toward(0x14,0x43);
  x022_actor_turn_toward(0x3e,0x43);
  x022_actor_turn_toward(0x15,0x43);
  x022_actor_wait_move(0x43);
  x022_camera_rotate(0xfff10000,0,100,0);
  x022_wait(100);
  x022_actor_turn_toward(0x43,0x3f);
  x022_wait(10);
  x022_actor_boing(0x43,2);
  x022_wait(10);
  x022_say(0x43,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x15,2);
  x022_wait(0x14);
  x022_say(0x15,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x3f,2);
  x022_wait(10);
  x022_actor_turn_toward(0x3f,0x43);
  x022_wait(10);
  x022_say(0x3f,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x43,2);
  x022_wait(0x14);
  x022_say(0x43,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x40,2);
  x022_wait(0x14);
  x022_say(0x40,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x43,2);
  x022_wait(0x14);
  x022_say(0x43,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x14,1);
  x022_actor_boing(0x3e,1);
  x022_actor_boing(0x15,1);
  x022_actor_boing(0x3f,1);
  x022_actor_boing(0x40,1);
  x022_wait(0x14);
  x022_actor_boing(0x43,2);
  x022_wait(0x14);
  x022_say(0x43,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x3f,2);
  x022_actor_boing(0x40,2);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3f,0x40);
  x022_actor_turn_toward(0x40,0x3f);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3f,0x43);
  x022_actor_turn_toward(0x40,0x43);
  x022_wait(0x14);
  x022_say(0x40,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x43,3);
  x022_wait(0x14);
  x022_say(0x43,0x80);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3f,0x40);
  x022_actor_turn_toward(0x40,0x3f);
  x022_wait(0x14);
  x022_actor_boing(0x3f,1);
  x022_actor_boing(0x40,1);
  x022_wait(0x14);
  x022_actor_turn_to(0x3f,-0x8000);
  x022_wait(10);
  x022_actor_boing(0x3f,2);
  x022_wait(0x14);
  x022_say(0x3f,0x100);
  x022_wait(0x14);
  x022_actor_boing(0x43,2);
  x022_wait(0x14);
  x022_actor_boing(0x3f,1);
  x022_wait(10);
  x022_say(0x3f,0x100);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3f,0x43);
  x022_wait(0x14);
  x022_say(0x3f,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x43,2);
  x022_wait(0x14);
  x022_actor_turn_toward(0x43,0x14);
  x022_wait(0x14);
  x022_actor_turn_toward(0x43,0x3f);
  x022_wait(10);
  x022_actor_boing(0x43,2);
  x022_wait(0x14);
  x022_say(0x43,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x3f,2);
  x022_wait(0x14);
  x022_say(0x3f,0x80);
  x022_wait(0x14);
  x022_actor_turn_toward(0x14,0x3f);
  x022_actor_turn_toward(0x3e,0x3f);
  x022_actor_turn_toward(0x15,0x3f);
  x022_camera_rotate(0,0x1e0000,0x28,0);
  x022_actor_set_speed(0x40,0x20000,0x10000);
  x022_actor_set_speed(0x3f,0x40000,0x20000);
  x022_actor_set_anim(0x40,2);
  x022_actor_walk_to(0x40,0x1500000,0x5700000);
  x022_actor_walk_to(0x3f,0x1300000,0x5500000);
  x022_actor_wait_move(0x3f);
  x022_actor_set_anim(0x40,1);
  x022_actor_set_anim(0x3f,1);
  x022_actor_turn_toward(0x3f,0x14);
  x022_actor_turn_toward(0x40,0x14);
  x022_wait(0x1e);
  x022_actor_boing(0x3f,2);
  x022_wait(10);
  x022_say(0x3f,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x14,2);
  x022_wait(0x14);
  x022_actor_boing(0x3e,2);
  x022_wait(0x14);
  x022_say(0x3e,0x80);
  x022_wait(0x14);
  x022_actor_turn_toward(0x40,0x3f);
  x022_actor_turn_toward(0x3f,0x40);
  x022_wait(0x14);
  x022_actor_turn_toward(0x40,0x14);
  x022_actor_turn_toward(0x3f,0x14);
  x022_wait(0x14);
  x022_say_keep(0x3f,0x80);
  iVar2 = x022_ask_yes_no(0x14,0);
  if (iVar2 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9d9;
    pcVar3 = (code *)0x602a0a8;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9da;
    pcVar3 = (code *)0x602a09c;
  }
  (*pcVar3)(0x8fd);
  x022_say(0x3f,0x80);
  x022_wait(0x14);
  (*(volatile u32 *)0x06023B04) = 0x9db;
  x022_actor_boing(0x40,2);
  x022_wait(0x14);
  x022_actor_turn_toward(0x40,0x3f);
  x022_wait(10);
  x022_say(0x40,0x80);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3f,0x40);
  x022_wait(0x14);
  x022_actor_boing(0x3f,2);
  x022_wait(0x14);
  x022_say(0x3f,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x40,2);
  x022_actor_boing(0x3f,2);
  x022_wait(0x14);
  x022_actor_set_speed(0x40,0x40000,0x20000);
  x022_actor_set_speed(0x3f,0x40000,0x20000);
  x022_actor_set_speed(0x43,0x40000,0x20000);
  x022_camera_rotate(0,0x640000,100,0);
  x022_camera_set_speed(0x20000,0x10000);
  iVar2 = x022_actor_get(0x14);
  uVar4 = *(undefined4 *)(iVar2 + 0x14);
  iVar2 = x022_actor_get(0x14);
  x022_camera_move((int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,0xffaa0000,
                   (int)(short)((uint)uVar4 >> 0x10) << 0x10,1);   /* whole: an s16 cast made it 0 */
  x022_actor_set_anim(0x40,2);
  x022_actor_walk_to(0x40,0xf00000,0x5900000);
  x022_actor_wait_move(0x40);
  x022_actor_set_anim(0x40,1);
  x022_actor_turn_toward(0x40,0x3f);
  x022_wait(10);
  x022_actor_walk_to(0x3f,0x1100000,0x5900000);
  x022_actor_walk_to(0x43,0x1500000,0x5d00000);
  x022_actor_wait_move(0x3f);
  x022_actor_turn_to(0x14,-0x1000);
  x022_actor_turn_to(0x3e,-0x1000);
  x022_actor_turn_to(0x15,-0x1000);
  x022_actor_set_anim(0x40,2);
  x022_actor_walk_to(0x40,0xf00000,0x7300000);
  x022_actor_walk_to(0x3f,0xf00000,0x7300000);
  x022_actor_walk_to(0x43,0x1500000,0x7300000);
  x022_actor_wait_move(0x3f);
  x022_actor_set_pos(0x40,0x10000000,0x10000000);
  x022_actor_set_pos(0x3f,0x10000000,0x10000000);
  x022_actor_set_pos(0x43,0x10000000,0x10000000);
  x022_wait(0x28);
  x022_actor_boing(0x15,2);
  x022_wait(0x14);
  x022_actor_turn_toward(0x15,0x14);
  x022_wait(0x14);
  x022_say(0x15,0x80);
  x022_wait(0x14);
  x022_actor_turn_toward(0x14,0x15);
  x022_wait(0x14);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_wait(10);
  x022_actor_boing(0x3e,2);
  x022_wait(0x14);
  x022_actor_turn_toward(0x14,0x3e);
  x022_actor_turn_toward(0x15,0x3e);
  x022_wait(10);
  x022_say(0x3e,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x15,2);
  x022_wait(0x14);
  x022_actor_turn_toward(0x15,0x3e);
  x022_wait(10);
  x022_say(0x15,0x80);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3e,0x14);
  x022_wait(10);
  x022_actor_boing(0x3e,2);
  x022_wait(0x14);
  x022_say(0x3e,0x80);
  x022_wait(0x14);
  x022_actor_turn_toward(0x14,0x15);
  x022_actor_turn_toward(0x15,0x14);
  x022_wait(0x14);
  x022_actor_turn_toward(0x14,0x3e);
  x022_actor_turn_toward(0x15,0x3e);
  x022_wait(0x14);
  x022_actor_boing(0x3e,2);
  x022_wait(0x14);
  x022_say(0x3e,0x80);
  x022_wait(10);
  x002_prefetch_exit(3);
  x022_wait(0x14);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 3;
  return;
}

ORIG(0x0605FB94) void f_0605FB94(undefined1 param_1)
{
  short sVar1;
  int iVar2;
  int iVar3;
  undefined1 *puVar4;
  char cVar5;
  char *pcVar6;
  int iVar7;
  
  iVar2 = 0;
  puVar4 = (undefined1 *)0x6063f7c;
  do {
    *puVar4 = 0;
    iVar2 = iVar2 + 1;
    puVar4 = puVar4 + 1;
  } while (iVar2 < 0x10);
  switch(param_1) {
  case 0:
  case 1:
  case 2:
  case 4:
  case 5:
  case 6:
    (*(volatile u8 *)0x06063F7C) = 1;
    (*(volatile u8 *)0x06063F7D) = 1;
    (*(volatile u8 *)0x06063F80) = 1;
    puVar4 = &(*(volatile u8 *)0x06063F81);
    break;
  default:
    goto switchD_0605fbbe_caseD_3;
  case 10:
    (*(volatile u8 *)0x06063F84) = 1;
    (*(volatile u8 *)0x06063F85) = 1;
    (*(volatile u8 *)0x06063F88) = 1;
    puVar4 = &(*(volatile u8 *)0x06063F89);
  }
  *puVar4 = 1;
switchD_0605fbbe_caseD_3:
  (*(volatile s16 *)0x06063F78) = 4;
  (*(volatile s16 *)0x06063F74) = 4;
  (*(volatile s16 *)0x06063F7A) = -1;
  (*(volatile s16 *)0x06063F76) = -1;
  iVar2 = 0;
  do {
    iVar7 = 0;
    do {
      iVar3 = iVar2 * 4 + iVar7;
      pcVar6 = (char *)(iVar3 + 0x6063f7c);
      if (*pcVar6 == '\0') {
        cVar5 = -0x34;
      }
      else {
        if (iVar7 < (*(volatile s16 *)0x06063F74)) {
          (*(volatile s16 *)0x06063F74) = (short)iVar7;
        }
        if ((short)(*(volatile s16 *)0x06063F76) < iVar7) {
          (*(volatile s16 *)0x06063F76) = (short)iVar7;
        }
        if (iVar2 < (*(volatile s16 *)0x06063F78)) {
          (*(volatile s16 *)0x06063F78) = (short)iVar2;
        }
        if ((short)(*(volatile s16 *)0x06063F7A) < iVar2) {
          (*(volatile s16 *)0x06063F7A) = (short)iVar2;
        }
        cVar5 = (char)iVar3 * '\x04' + -0x40;
      }
      iVar7 = iVar7 + 1;
      *pcVar6 = cVar5;
    } while (iVar7 < 4);
    iVar2 = iVar2 + 1;
  } while (iVar2 < 4);
  if ((*(volatile s16 *)0x06063F74) == 4) {
    (*(volatile s16 *)0x06063F78) = 0;
    (*(volatile s16 *)0x06063F74) = 0;
    (*(volatile s16 *)0x06063F7A) = 0x800;
    (*(volatile s16 *)0x06063F76) = 0x800;
  }
  else {
    (*(volatile s16 *)0x06063F74) = (*(volatile s16 *)0x06063F74) * 0x200;
    (*(volatile s16 *)0x06063F76) = ((*(volatile s16 *)0x06063F76) + 1) * 0x200;
    sVar1 = 3 - (*(volatile s16 *)0x06063F7A);
    (*(volatile s16 *)0x06063F7A) = (4 - (*(volatile s16 *)0x06063F78)) * 0x200;
    (*(volatile s16 *)0x06063F78) = sVar1 * 0x200;
    s1st_0CE84(0x6063f7c);
  }
  return;
}

ORIG(0x0605FE30) void f_0605FE30(void)
{
  short sVar1;
  short sVar2;
  int iVar3;
  ushort *puVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  uint uVar8;
  
  iVar6 = 0;
  uVar8 = (uint)(*(volatile u16 *)0x06065860);
  iVar5 = (*(volatile u32 *)0x06065864);
  if (uVar8 != 0) {
    do {
      iVar7 = 0;
      do {
        iVar3 = *(int *)(iVar5 + iVar7 * 4);
        sVar2 = 0;
        sVar1 = (short)*(undefined4 *)(iVar3 + 0xc);
        if (0 < sVar1) {
          puVar4 = (ushort *)(*(int *)(iVar3 + 0x10) + 4);
          do {
            *puVar4 = *puVar4 & 0xffbf;
            sVar2 = sVar2 + 1;
            puVar4 = puVar4 + 6;
          } while (sVar2 < sVar1);
        }
        iVar7 = (int)(short)((short)iVar7 + 1);
      } while (iVar7 < 8);
      iVar6 = (int)(short)((short)iVar6 + 1);
      iVar5 = iVar5 + 0x3c;
    } while (iVar6 < (int)uVar8);
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-10: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#undef f_0605E420
void f_0605E420(void);

ORIG(0x0605E420) void f_0605E420(void)
{
  u16 *puVar1;
  int iVar2;
  
  iVar2 = x022_actor_get(0x3d);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  x022_actor_set_anim(0x3e,5);
  x022_actor_set_anim(0x46,5);
  (*(volatile u32 *)0x06023B04) = 0x99c;
  iVar2 = x022_actor_get(0x14);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x022_actor_get(0x46);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 2;
  iVar2 = x022_actor_get(0x46);
  *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) | 0x40;
  iVar2 = x022_actor_get(0x3e);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 2;
  iVar2 = x022_actor_get(0x3e);
  *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) | 0x40;
  x022_camera_move(0x1f00000,-1,0x6900000,0);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  puVar1[1] = 0x8000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_rotate(0xf0000,0,100,0);
  x022_camera_set_speed(0x30000,0x18000);
  x022_camera_move(0x1e00000,0xffaa0000,0x5100000,1);
  x022_camera_wait();
  x022_wait(0x1e);
  x022_camera_rotate(0xfff20000,0x320000,100,0);
  x022_wait(100);
  x022_actor_boing(0x46,2);
  x022_wait(10);
  x022_say_face(0x46,0x80,0x7b);
  x022_wait(0x14);
  x022_actor_boing(0x3e,2);
  x022_wait(10);
  x022_say(0x3e,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x46,2);
  x022_wait(0x14);
  x022_say_face(0x46,0x80,0x7b);
  x022_wait(0x14);
  x022_camera_set_speed(0x60000,0x30000);
  x022_camera_move(0x1f00000,0xffa00000,0x4b00000,1);
  x022_camera_wait();
  x022_wait(0x14);
  x022_actor_set_anim(0x3f,4);
  x022_actor_wait_anim(0x3f);
  x022_wait(10);
  x022_say(0x3f,0x80);
  x022_wait(10);
  x022_actor_turn_to(0x3f,0);
  x022_wait(0x14);
  x022_say(0x3f,0x80);
  x022_wait(0x14);
  x022_camera_set_speed(0x20000,0x10000);
  x022_camera_move(0x1c00000,0xffa00000,0x4f00000,1);
  x022_wait(0x3c);
  x022_actor_boing(0x46,2);
  x022_wait(10);
  x022_say_face(0x46,0x80,0x7b);
  x022_wait(0x14);
  x022_actor_boing(0x46,2);
  x022_wait(0x14);
  x022_say_face(0x46,0x80,0x7b);
  x022_wait(0x14);
  x022_actor_boing(0x46,2);
  x022_wait(0x14);
  x022_say_face(0x46,0x80,0x7b);
  x022_wait(0x14);
  x022_actor_boing(0x3e,2);
  x022_wait(0x14);
  x022_say(0x3e,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x46,2);
  x022_wait(10);
  x022_say_face(0x46,0x80,0x7b);
  x022_wait(0x14);
  s1st_sound_cmd(0xf0);
  x022_actor_set_anim(0x3e,6);
  x022_wait(0x14);
  iVar2 = x022_actor_get(0x3e);
  *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) & 0xbf;
  x022_actor_boing(0x3e,2);
  x022_wait(0x14);
  iVar2 = x022_actor_get(0x3e);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x3e,2);
  x022_actor_walk_to(0x3e,0x1f00000,0x5300000);
  x022_actor_wait_move(0x3e);
  x022_actor_set_anim(0x3e,1);
  x022_wait(1);
  iVar2 = x022_actor_get(0x3e);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  x022_say(0x3e,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x46,2);
  x022_wait(0x14);
  iVar2 = x022_actor_get(0x3e);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x3e,2);
  x022_actor_walk_to(0x3e,0x1d00000,0x5300000);
  x022_actor_wait_move(0x3e);
  x022_actor_set_anim(0x3e,1);
  x022_wait(1);
  iVar2 = x022_actor_get(0x3e);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  x022_wait(10);
  x022_say(0x3e,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x3e,2);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3e,0x45);
  x022_wait(10);
  x022_actor_turn_toward(0x3e,0x46);
  x022_wait(10);
  x022_say(0x3e,0x80);
  x022_wait(0x14);
  x022_say_face(0x46,0x80,0x7b);
  x022_wait(0x14);
  x022_camera_rotate(0,0xff9c0000,100,0);
  x022_camera_set_speed(0x20000,0x10000);
  x022_camera_move(0x1d00000,0xffa00000,0x5100000,1);
  x022_wait(100);
  x022_actor_boing(0x45,2);
  x022_wait(0x14);
  x022_say(0x45,0x80);
  x022_wait(0x14);
  s1st_sound_cmd(0xf1);
  s1st_sound_cmd(0x33);
  x022_actor_boing(0x3e,2);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3e,0x3f);
  x022_wait(10);
  x022_actor_turn_toward(0x3f,0x3e);
  x022_wait(0x14);
  x022_actor_boing(0x3f,2);
  x022_wait(0x14);
  x022_say(0x3f,0x80);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3f,0x46);
  x022_wait(0x14);
  x022_actor_boing(0x3f,2);
  x022_wait(10);
  x022_say(0x3f,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x46,2);
  x022_wait(0x14);
  x022_actor_boing(0x3f,1);
  x022_wait(10);
  x022_say(0x3f,0x80);
  x022_wait(0x14);
  x022_camera_follow(0x3e,1);
  x022_camera_wait();
  x022_wait(0x14);
  x022_actor_turn_toward(0x3e,0x46);
  x022_wait(0x14);
  x022_actor_boing(0x46,3);
  x022_wait(10);
  iVar2 = x022_actor_get(0x3e);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x3e,2);
  x022_actor_walk_to(0x3e,0x1f00000,0x5300000);
  x022_actor_wait_move(0x3e);
  x022_actor_set_anim(0x3e,1);
  x022_wait(1);
  iVar2 = x022_actor_get(0x3e);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  iVar2 = x022_actor_get(0x44);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_walk_to(0x44,0x1d00000,0x5200000);
  iVar2 = x022_actor_get(0x40);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x40,2);
  x022_actor_walk_to(0x40,0x1d00000,0x5400000);
  x022_actor_wait_move(0x40);
  x022_actor_set_anim(0x40,1);
  x022_wait(1);
  iVar2 = x022_actor_get(0x40);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  x022_actor_set_anim(0x44,1);
  x022_wait(5);
  x022_actor_turn_to(0x40,-0x4000);
  x022_actor_turn_to(0x44,-0x4000);
  x022_actor_run_script(0x46,0x6062b3c);
  x022_wait(0x1e);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  *(dword *)((u8 *)puVar1 + 4) = 0xfed40000;
  *(undefined4 *)((u8 *)puVar1 + 16) = 0x3c;
  x022_wait(100);
  x022_actor_boing(0x3e,2);
  x022_wait(0x14);
  x022_say(0x3e,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x3e,2);
  x022_wait(0x14);
  x022_say(0x3e,0x80);
  x022_wait(0x1e);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
  return;
}

