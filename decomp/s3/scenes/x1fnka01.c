/* X1FNKA01.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x008_texts_free ((s32 (*)())0x06054590)
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0605E06C ((s32 (*)())FN(0x0605E06C))
#define f_0605E450 ((s32 (*)())FN(0x0605E450))
#define f_060601B0 ((s32 (*)())FN(0x060601B0))
#define f_06060248 ((s32 (*)())FN(0x06060248))
#define f_060602C0 ((s32 (*)())FN(0x060602C0))
#define f_060608D8 ((s32 (*)())FN(0x060608D8))
#define f_060609B0 ((s32 (*)())FN(0x060609B0))
#define f_06061B7C ((s32 (*)())FN(0x06061B7C))
#define f_06062E0C ((s32 (*)())FN(0x06062E0C))
#define f_06063110 ((s32 (*)())FN(0x06063110))
#define f_06063138 ((s32 (*)())FN(0x06063138))
#define f_0606324C ((s32 (*)())FN(0x0606324C))
undefined4 f_0605E0F0(void);
undefined4 f_0605E438(void);
void f_0605E488(void);
void f_0605E50C(void);
void f_0605E590(void);
void f_0605E624(void);
void f_0605E6A8(void);
void f_0605E738(void);
void f_0605E7C0(void);
void f_0605E84C(void);
void f_0605E958(void);
void f_0605EA0C(void);
void f_0605EA98(void);
void f_0605EB1C(void);
void f_0605EC3C(void);
int f_0605ECDC(void);
void f_0605F29C(void);
void f_06060904(int param_1,int param_2);
undefined4 f_06060DD8(int param_1);
int f_06061D24(int param_1,int param_2);
void f_060626F4(int param_1,int param_2);

ORIG(0x0605E0F0) undefined4 f_0605E0F0(void)
{
  short sVar1;
  int iVar2;
  
  x002_cutscene_begin();
  s1st_sound_cmd(0x285);
  iVar2 = x002_flag_test(0xc11);
  if (iVar2 != 0) {
    x022_set_talk(0x6063a3c);
  }
  sVar1 = *(short *)((*(volatile u32 *)0x0602A054) + 0x12);
  if ((sVar1 == 0xc) || (sVar1 == 0xe)) {
    f_0605E06C(0);
    s1st_sound_cmd(0x1c);
    x002_flag_set(0x301);
    iVar2 = x002_flag_test(0x3d2);
    if (iVar2 == 0) {
      f_06061B7C(0x6063744,*(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x102));
    }
  }
  else {
    if ((sVar1 == 1) || (6 < sVar1)) {
      f_0605E06C(1);
    }
    iVar2 = x002_flag_test(0x301);
    if ((iVar2 != 0) && (iVar2 = x002_flag_test(0x302), iVar2 == 0)) {
      (*(volatile u8 *)0x060B8298) = 0x2c;
    }
    (*(volatile u8 *)0x060B81DA) = 0x2b;
    f_0606324C();
    iVar2 = f_060601B0(3);
    *(undefined1 *)(iVar2 + 0x5c) = 0;
  }
  f_06063110((int)(char)*(undefined2 *)((*(volatile u32 *)0x0602A054) + 0x12));
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 2) {
    s1st_sound_cmd(0x13);
    iVar2 = x002_flag_test(0x3d1);
    if (iVar2 == 0) {
      x002_flag_set(0x220);
      x022_actor_set_pos(0x3e,0x10000000,0x10000000);
      x022_actor_set_pos(0x3f,0x10000000,0x10000000);
    }
  }
  iVar2 = x002_flag_test(0x3d2);
  if (iVar2 != 0) {
    x022_set_talk(0x6063c04);           /* the talk table (data, below f_060626F4) */
    x022_actor_set_pos(0x3d,0x10000000,0x10000000);
    x022_actor_set_pos(0x3e,0x10000000,0x10000000);
    x022_actor_set_pos(0x3f,0x10000000,0x10000000);
    x022_actor_set_pos(0x40,0x10000000,0x10000000);
    x022_actor_set_pos(0x41,0x10000000,0x10000000);
    x022_actor_set_pos(0x42,0x10000000,0x10000000);
    x022_actor_set_pos(0x43,0x10000000,0x10000000);
    x022_actor_set_pos(0x44,0x10000000,0x10000000);
  }
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E438) undefined4 f_0605E438(void)
{
  undefined4 uVar1;
  
  uVar1 = f_06062E0C(0x99a);
  return uVar1;
}

ORIG(0x0605E488) void f_0605E488(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_camera_yaw_to(0xb40000,0x32);
  f_0605E450(0xa2);
  x022_actor_run_script(7,0x6063398);
  x022_actor_wait_script(7);
  f_06063138(4);
  f_0605E06C(0);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E50C) void f_0605E50C(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_camera_yaw_to(0x10e0000,0x32);
  f_0605E450(0xa3);
  x022_actor_run_script(7,0x6063360);
  x022_actor_wait_script(7);
  f_06063138(6);
  f_0605E06C(0);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E590) void f_0605E590(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_camera_yaw_to(0x5a0000,0x32);
  f_0605E450(0xa4);
  s1st_sound_cmd(0);
  x022_actor_run_script(7,0x6063328);
  x022_actor_wait_script(7);
  s1st_sound_cmd(0x13);
  f_06063138(3);
  f_0605E06C(0);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E624) void f_0605E624(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_camera_yaw_to(0x10e0000,0x32);
  f_0605E450(0xda);
  x022_actor_run_script(7,0x6063360);
  x022_actor_wait_script(7);
  f_06063138(5);
  f_0605E06C(0);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E6A8) void f_0605E6A8(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_camera_set_speed(0x80000,0x40000);
  x022_camera_yaw_to(0,0x32);
  f_0605E450(0xa5);
  x022_actor_run_script(7,0x60633d0);
  x022_actor_wait_script(7);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E738) void f_0605E738(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_camera_set_speed(0x80000,0x40000);
  x022_camera_yaw_to(0,0x32);
  x022_actor_run_script(7,0x60633d0);
  x022_actor_wait_script(7);
  f_06063138(8);
  f_0605E06C(1);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E7C0) void f_0605E7C0(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_camera_set_speed(0x80000,0x40000);
  x022_camera_yaw_to(0x5a0000,0x32);
  x022_actor_run_script(7,0x6063328);
  x022_actor_wait_script(7);
  f_06063138(10);
  f_0605E06C(1);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E84C) void f_0605E84C(void)
{
  x022_actor_run_script(7,0x6063360);
  x022_actor_wait_script(7);
  f_06063138(0xd);
  x002_play_scene_music();
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x3300000,0xf00000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x3700000,0xf00000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x3700000,0x1100000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x3500000,0x1200000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x3900000,0x1300000);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 7;
  x022_wait(0x14);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E958) void f_0605E958(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_camera_set_speed(0x80000,0x40000);
  iVar1 = x002_flag_test(0x220);
  if (iVar1 == 0) {
    x022_camera_yaw_to(0x10e0000,0x32);
    x022_actor_run_script(7,0x6063360);
    x022_actor_wait_script(7);
    f_06063138(7);
    x002_play_scene_music();
    f_0605E06C(1);
  }
  else {
    f_0605E84C();
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605EA0C) void f_0605EA0C(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_camera_set_speed(0x80000,0x40000);
  x022_camera_yaw_to(0x5a0000,0x32);
  x022_actor_run_script(7,0x6063328);
  x022_actor_wait_script(7);
  f_06063138(9);
  f_0605E06C(1);
  x002_cutscene_end();
  return;
}

ORIG(0x0605EA98) void f_0605EA98(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_camera_set_speed(0x80000,0x40000);
  x022_camera_yaw_to(0xb40000,0x32);
  x022_actor_run_script(7,0x6063398);
  x022_actor_wait_script(7);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 3;
  x002_cutscene_end();
  return;
}

ORIG(0x0605EB1C) void f_0605EB1C(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_set_speed(7,0x30000,0x10000);
  x022_camera_set_speed(0x80000,0x40000);
  x022_camera_yaw_to(0x5a0000,0x14);
  x022_wait(0x14);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x3700000,0xf00000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x3700000,0x1100000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x3600000,0x1300000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x3900000,0x1300000);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  x022_wait(0x14);
  x002_cutscene_end();
  return;
}

ORIG(0x0605EC3C) void f_0605EC3C(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actors_face_each_other(0x44,7);
  iVar1 = f_06061D24(0x44,0x9ed);
  if (iVar1 == 0) {
    iVar1 = x002_flag_test(0xc11);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x98a;
    }
    else {
      iVar1 = x002_flag_test(0xc9f);
      if (iVar1 == 0) {
        (*(volatile u32 *)0x06023B04) = 0x9a7;
      }
      else {
        (*(volatile u32 *)0x06023B04) = 0x9a8;
      }
    }
    x022_say(0x44,0x80);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605ECDC) int f_0605ECDC(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0xc10);
  if (iVar1 == 0) {
    x002_flag_set(0xc10);
    x002_cutscene_begin();
    x022_actor_set_pos(0x44,0x3300000,0x2300000);
    x022_load_char_sprites(0x6063d18,0x240000);
    x022_actor_set_anim(7,2);
    x022_actor_walk_to(7,0x3100000,0x1200000);
    (*(volatile u32 *)0x06023B04) = 0x98f;
    f_06060248(0xa5,0x6064c3c);
    s1st_load_wait();
    x022_actors_add(0x6063d24);
    f_060602C0(0xa5);
    iVar1 = f_060601B0(0xa5);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = x022_actor_get(0x1f);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x022_portrait_preload(0x20);
    x022_portrait_preload(0x1f);
    x022_portrait_preload(0x44);
    x022_actor_turn_toward(7,0x20);
    x022_actor_set_anim(0x20,2);
    x022_actor_walk_to(0x20,0x3100000,0x1f00000);
    x022_actor_wait_move(0x20);
    x022_actor_set_anim(0x20,1);
    x022_actor_turn_toward(7,0x20);
    x022_actor_set_anim(0x20,4);
    x022_say(0x20,0x80);
    x022_actor_wait_anim_id(0x20,4);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x2000;
    x022_actor_set_anim(0x20,2);
    x022_actor_walk_to(0x20,0x3100000,0x15a0000);
    x022_actor_wait_move(0x20);
    x022_actor_set_anim(0x20,1);
    iVar1 = x022_actor_get(7);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
    x022_actor_set_anim(7,2);
    x022_actor_walk_to(7,0x2f00000,0x1200000);
    x022_actor_wait_move(7);
    x022_actor_set_anim(7,1);
    x022_wait(1);
    iVar1 = x022_actor_get(7);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
    x022_actors_face_each_other(7,0x20);
    x022_actor_boing(0x20,2);
    x022_say(0x20,0x80);
    x022_actor_set_anim(7,4);
    x022_actor_wait_anim(7);
    x022_actor_set_anim(0x20,4);
    x022_say(0x20,0x80);
    x022_actor_wait_anim_id(0x20,4);
    x022_actor_set_anim(0x20,2);
    x022_actor_walk_to(0x20,0x3100000,0xf00000);
    x022_wait(8);
    x022_actor_turn_to(7,0x4000);
    x022_wait(0xf);
    x022_actor_set_anim(7,2);
    x022_actor_walk_to(7,0x2f00000,0x1100000);
    x022_actor_wait_move(0x20);
    x022_actor_set_anim(0x20,2);
    x022_actor_walk_to(0x20,0x3240000,0xf00000);
    x022_actor_wait_move(7);
    x022_actor_wait_move(0x20);
    x022_actor_set_anim(7,1);
    x022_say(-1,0x80);
    x022_actor_boing(7,1);
    x022_actor_boing(0x20,1);
    x022_actor_wait_script(0x20);
    x022_actor_balloon(7,0);
    x022_actor_balloon(0x20,0);
    x022_wait(10);
    x022_actors_face_each_other(0x20,7);
    x022_wait(10);
    x022_say(0x20,0x80);
    x022_actor_set_anim(7,3);
    x022_actor_boing(0x20,1);
    x022_actor_wait_script(0x20);
    x022_actor_set_anim(0x20,2);
    x022_actor_walk_to(0x20,0x3700000,0xf00000);
    x022_actor_wait_move(0x20);
    x022_actor_set_anim(0x20,1);
    x022_actor_set_anim(0x20,2);
    x022_actor_walk_to(0x20,0x3500000,0x1240000);
    x022_actor_wait_move(0x20);
    x022_actor_set_anim(0x20,1);
    iVar1 = x022_actor_get(0x44);
    *(undefined1 *)(iVar1 + 0x5c) = 1;
    x022_actor_set_anim(0x44,2);
    x022_actor_walk_to(0x44,0x3180000,0x1900000);
    iVar1 = x022_actor_get(0x1f);
    *(undefined1 *)(iVar1 + 0x5c) = 1;
    x022_actor_set_anim(0x1f,2);
    x022_actor_walk_to(0x1f,0x3000000,0x1b00000);
    x022_actor_set_anim(0x20,2);
    x022_actor_walk_to(0x20,0x3b00000,0x1300000);
    x022_actor_turn_toward(7,0x44);
    x022_actor_wait_move(0x1f);
    x022_actor_set_anim(0x1f,1);
    x022_actor_set_anim(0x44,1);
    x022_say(0x1f,0x80);
    x022_say(0x44,0x80);
    x022_actor_set_anim(7,3);
    x022_actor_set_anim(0x44,2);
    x022_actor_walk_to(0x44,0x3100000,0x1200000);
    x022_actor_set_anim(0x1f,2);
    x022_actor_walk_to(0x1f,0x3100000,0x1500000);
    x022_actor_wait_move(0x1f);
    x022_actor_set_anim(0x1f,1);
    x022_say(0x20,0x80);
    x022_actor_boing(7,1);
    x022_actor_boing(0x1f,1);
    x022_actor_boing(0x44,1);
    x022_actor_wait_script(0x44);
    x022_actor_balloon(0x44,0);
    x022_actor_balloon(0x1f,0);
    x022_actor_turn_toward(0x44,0x20);
    x022_actor_turn_toward(0x1f,0x20);
    x022_actor_turn_toward(7,0x20);
    x022_say(0x44,0x80);
    x022_actors_face_each_other(0x44,0x1f);
    x022_actor_set_anim(0x44,3);
    x022_actor_wait_anim(0x44);
    x022_actor_turn_toward(0x44,7);
    x022_actor_set_anim(0x44,3);
    x022_actor_wait_anim(0x44);
    x022_actor_set_anim(0x44,2);
    x022_actor_walk_to(0x44,0x3100000,0xf00000);
    x022_actor_wait_move(0x44);
    x022_actor_set_anim(0x44,1);
    x022_actor_set_anim(0x44,2);
    x022_actor_walk_to(0x44,0x3700000,0xf00000);
    x022_actor_set_anim(0x1f,2);
    x022_actor_walk_to(0x1f,0x3100000,0x1100000);
    x022_actor_wait_move(0x1f);
    x022_actor_set_anim(0x1f,1);
    x022_actor_wait_move(0x44);
    x022_actor_set_anim(0x44,2);
    x022_actor_walk_to(0x44,0x3580000,0x1200000);
    x022_actor_wait_move(0x44);
    x022_actor_set_anim(0x44,1);
    x022_actor_set_anim(0x44,2);
    x022_actor_walk_to(0x44,0x3500000,0x1300000);
    x022_actor_wait_move(0x44);
    x022_actor_set_anim(0x44,1);
    x022_actor_wait_move(0x1f);
    x022_actors_face_each_other(0x1f,7);
    x022_actor_set_anim(0x44,2);
    x022_actor_walk_to(0x44,0x3b00000,0x1300000);
    x022_actor_set_anim(0x1f,3);
    x022_say(0x1f,0x80);
    x022_actor_wait_anim_id(0x1f,3);
    x022_actor_set_anim(7,3);
    x022_actor_set_anim(0x1f,3);
    x022_actor_wait_anim(0x1f);
    x022_actor_set_anim(0x1f,2);
    x022_actor_walk_to(0x1f,0x3100000,0xf00000);
    x022_actor_wait_move(0x1f);
    x022_actor_set_anim(0x1f,1);
    x022_actor_set_anim(0x1f,2);
    x022_actor_walk_to(0x1f,0x3700000,0xf00000);
    x022_actor_set_anim(7,2);
    x022_actor_walk_to(7,0x3100000,0xf00000);
    x022_actor_wait_move(7);
    x022_actor_set_anim(7,1);
    x022_actor_wait_move(0x1f);
    x022_actor_set_anim(0x1f,2);
    x022_actor_walk_to(0x1f,0x3580000,0x1200000);
    x022_wait(5);
    x022_actor_set_anim(7,2);
    x022_actor_walk_to(7,0x3500000,0xf00000);
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 4;
    iVar1 = x002_cutscene_end();
  }
  return iVar1;
}

ORIG(0x0605F29C) void f_0605F29C(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3d,7);
  (*(volatile u32 *)0x06023B04) = 0x99f;
  x022_say_keep(0x3d,0x80);
  iVar1 = x022_ask_yes_no(7,0);
  if (iVar1 != 0) {
    (*(volatile u32 *)0x06023B04) = 0x9a1;
  }
  x022_say(0x3d,0x80);
  x022_actor_turn_to(0x3d,0);
  x002_cutscene_end();
  return;
}

ORIG(0x06060904) void f_06060904(int param_1,int param_2)
{
  if ((*(volatile u32 *)0x06064D90) != 0) {
    x003_window_close_se((*(volatile u32 *)0x06064D90));
    (*(volatile u32 *)0x06064D90) = 0;
  }
  (*(volatile u32 *)0x06064D90) = x003_window_open_se(param_1,param_2,0x54,0x1c,0);
  x003_print_msg(0xa11,(*(volatile u32 *)0x06064D90),0,-1);
  x003_print_msg(0xa12,(*(volatile u32 *)0x06064D90),0x48,0xf);
  x003_print_number(*(int *)((*(volatile u32 *)0x0602A054) + 0xc),6,(*(volatile u32 *)0x06064D90),8,0xf);
  return;
}

ORIG(0x06060DD8) undefined4 f_06060DD8(int param_1)
{
  u32 pipe_frame[44];   /* the stack locals at Ghidra's offsets */
  ushort uVar1;
  ushort uVar2;
  short sVar3;
  bool bVar4;
  int iVar5;
  int iVar6;
  ushort *puVar7;
  short *psVar8;
  int iVar9;
  int a1;
  
  psVar8 = ((short *)((u8 *)pipe_frame + 0x0));
  bVar4 = false;
  (*(code *)0x28c00c)(1);
  (*(code *)0x28c048)(0xa0e,0xa0e);
  iVar5 = x002_force_list(0,(int)((short *)((u8 *)pipe_frame + 0x0)));
  iVar9 = 0;
  if (0 < iVar5) {
    do {
      iVar6 = x002_get_unit_record((int)*psVar8);
      iVar9 = iVar9 + 1;
      if (*(short *)(iVar6 + 0x36) == 0) {
        bVar4 = true;
        break;
      }
      psVar8 = psVar8 + 1;
    } while (iVar9 < iVar5);
  }
  f_060609B0(1);
  iVar5 = 0;
  do {
    iVar9 = x002_get_unit_record(param_1);
    uVar1 = *(ushort *)(iVar9 + iVar5 * 2 + 0x2c);
    a1 = (int)(short)uVar1;
    iVar6 = (int)(short)(uVar1 & 0x1ff);
    puVar7 = (ushort *)x002_item_data(iVar6);
    uVar2 = *puVar7;
    iVar9 = x002_item_data(iVar6);
    if ((*(byte *)(iVar9 + 3) & 1) != 0) {
      iVar9 = x002_give_item(param_1,a1);
      if (iVar9 == -1) {
        if (!bVar4) {
          x003_msg_window((*(volatile u32 *)0x06067020) + 4,0x57,0x14,0x81);
          x003_msg_arg_set(iVar6,2);
          x003_msg_window((*(volatile u32 *)0x06067020) + 7,0x57,0x14,0x81);
          iVar9 = x002_get_unit_record(param_1);
          *(undefined2 *)(iVar9 + iVar5 * 2 + 0x2c) = 0;
          x002_depot_add(a1);
          f_060608D8(-(uint)(uVar2 >> 2));
          break;
        }
        x003_msg_window((*(volatile u32 *)0x06067020) + 4,0x57,0x14,0x81);
        x003_msg_arg_set(iVar6,2);
        x003_msg_window((*(volatile u32 *)0x06067020) + 5,0x57,0x14,0x81);
        while( true ) {
          iVar9 = (*(code *)0x28c018)(1,0,uVar1 & 0x1ff);
          x003_windows_close_all();
          if (iVar9 == -1) {
            (*(code *)0x28c024)(1);
            x003_msg_window((*(volatile u32 *)0x06067020) + 6,0x57,0x14,0x81);
            x003_windows_close_all();
            return 0xffffffff;
          }
          sVar3 = ((short *)((u8 *)pipe_frame + 0x0))[iVar9];
          iVar9 = x002_get_unit_record((int)sVar3);
          if (*(short *)(iVar9 + 0x36) == 0) break;
          x008_texts_free();
          s1st_sound_cmd(0x202);
        }
        (*(code *)0x28c024)(1);
        x002_give_item((int)sVar3,a1);
      }
      iVar9 = x002_get_unit_record(param_1);
      *(undefined2 *)(iVar5 * 2 + iVar9 + 0x2c) = 0;
      f_060608D8(-(uint)(uVar2 >> 2));
    }
    iVar5 = iVar5 + 1;
  } while (iVar5 < 2);
  iVar5 = x002_get_unit_record(param_1);
  *(undefined1 *)(iVar5 + 0xa6) = 0;
  x002_unit_recalc(param_1);
  s1st_sound_cmd(0x101);
  f_06060904(0xf0,0x98);
  x003_msg_arg_set(param_1,1);
  s1st_jingle_wait();
  x003_msg_window((*(volatile u32 *)0x06067020) + 3,0x57,0x14,0x81);
  return 0;
}

ORIG(0x06061D24) int f_06061D24(int param_1,int param_2)
{
  int iVar1;
  
  x022_portrait_open(param_1,0x2c,0x34,0x80);
  s1st_file_load_wait(0x1db,0x6078000);
  iVar1 = 0x5a;
  x003_msg_window(param_2,0x5a,0x14,0x81);
  s1st_load_wait();
  do {
    iVar1 = x033_set_class(0,iVar1);
    x003_windows_close_all();
    switch(iVar1) {
    case 1:
      x033_apply_pending_exp(param_2 + 1,0x9e4);
      break;
    case 2:
      x033_level_to(param_2 + 7,0x9e4);
      break;
    case 3:
      x002_force_party_resize(0xc);
      iVar1 = x002_force_list(2,0);
      if (iVar1 == 0) {
        x003_msg_window(param_2 + 0x12,0x5a,0x14,0x81);
      }
      else {
        x022_portrait_close(param_1);
        x033_new_game();
        x022_portrait_open(param_1,0x2c,0x34,0x80);
      }
      break;
    case -1:
    case 0:
      x022_portrait_close(param_1);
      return iVar1;
    }
    iVar1 = 0x5a;
    x003_msg_window(param_2,0x5a,0x14,0x81);
  } while( true );
}

ORIG(0x060626F4) void f_060626F4(int param_1,int param_2)
{
  bool bVar1;
  int iVar2;
  
  iVar2 = x002_flag_test(0x103);
  if ((iVar2 != 0) && (bVar1 = param_2 < 5, param_2 = 1, bVar1)) {
    param_2 = 0;
  }
  (*(volatile u32 *)0x06023B04) = param_2 + 0xa09;
  x022_say(param_1,0x80);
  return;
}

/* 0x06063C04 is data, not a function: the late story's talk table (12-byte records {key, who, condition, 0,
 * handler}, f_0605E0F0 hands it to X022 export 10 once flag 0x3D2 is set; X008's examine and talk read it). Its first
 * record's key is 0x000B, an rts to the finder, so the drafts had it as an empty function: written over the record
 * (who 0xC801 became 0x0009 in the packed build), and in the relinked one the pointer moved with that "function"
 * into code, so examining a cell read code as events (game_lockstep row 45, 11 Nov 2026: "It's a gorgeous door"
 * where the original opened the field menu, flag 0x141) */

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_06061894 ((s32 (*)())FN(0x06061894))
int f_0605E358(void);
int f_0605E3A0(void);

ORIG(0x0605E358) int f_0605E358(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x982;
  x022_say(-1,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E3A0) int f_0605E3A0(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_06061894(0x3d,0xa17);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
int f_0605E2C8(void);

ORIG(0x0605E2C8) int f_0605E2C8(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x3d2);
  if (iVar1 == 0) {
    x002_flag_set(0x137);
    x002_cutscene_begin();
    x022_actor_turn_toward(0x43,7);
    s1st_file_load(0x1d8,0x6078000);
    s1st_load_wait();
    x033_level_to(0x43,0x65,0x9b6,0x9ad);
    x022_actor_turn_to(0x43,0x4000);
    iVar1 = x002_cutscene_end();
  }
  return iVar1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x008_item_count ((s32 (*)())0x060545D8)
#define f_0606244C ((s32 (*)())FN(0x0606244C))
#define f_06062478 ((s32 (*)())FN(0x06062478))
#define f_060624B4 ((s32 (*)())FN(0x060624B4))
#define f_06062534 ((s32 (*)())FN(0x06062534))
#define f_0606264C ((s32 (*)())FN(0x0606264C))
#define f_0606267C ((s32 (*)())FN(0x0606267C))
#define f_060626AC ((s32 (*)())FN(0x060626AC))
int f_06062740(int param_1);

ORIG(0x06062740) int f_06062740(int param_1)
{
  word wVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  
  iVar6 = 0x80;
  do {
    iVar2 = x002_get_unit_record(iVar6);
    if (((*(short *)(iVar2 + 0x82) == 0) && (*(char *)(iVar2 + 0x99) != '\0')) &&
       (((int)*(char *)(iVar2 + 0xf) & 0x80U) != 0)) {
      f_0606267C(iVar6);
    }
    iVar6 = iVar6 + 1;
  } while (iVar6 < 0xbc);
  iVar6 = f_0606244C();
  if (((param_1 == iVar6) && (*(*(short **)0x060545E4) == 0)) && (0 < (*(short **)0x060545E4)[3])) {
    iVar6 = (int)(*(short **)0x060545E4)[4];
    if (iVar6 < 0x80) {
      return 0;
    }
    iVar2 = x002_get_unit_record(iVar6);
    if (*(short *)(iVar2 + 0x82) < 1) {
      iVar2 = f_06062478(*(undefined1 *)(iVar2 + 0x78));
      if (iVar2 == 0) {
        return 0;
      }
      iVar3 = f_06062534();
      iVar4 = f_060626AC(0);
      if (iVar3 <= iVar4) {
        return 0;
      }
      iVar3 = f_0606264C(iVar6);
      if (iVar3 != -1) {
        x002_cutscene_begin();
        x022_actor_balloon(iVar6,0);
        x022_wait(0xf);
        x022_camera_follow(iVar6,1);
        x022_actor_turn_toward(iVar6,param_1);
        x022_wait(0xf);
        uVar5 = f_060624B4(iVar2);
        f_060626F4(iVar6,uVar5);
        x003_msg_arg_set(iVar6,1);
        (*(volatile u32 *)0x06023B04) = 0xa08;
        x022_say(-1,0x80);
        while ((*(volatile u16 *)0x060214AC) != 0) {
          s1st_wait_frames(1);
        }
        iVar2 = (*(code *)0x606809c)(0);
        x003_windows_close_all();
        if (iVar2 == 0) {
          iVar2 = x022_actor_get(param_1, 0x1);
          x022_actor_walk_to(iVar6,*(int *)(iVar2 + 0xc),*(int *)(iVar2 + 0x14));
          x022_actor_wait_move(iVar6);
          x022_camera_follow(param_1,1);
          x022_actor_set_pos(iVar6,0x10000000,0x10000000);
          x003_msg_arg_set(param_1,1);
          x003_msg_arg_set(iVar6,1);
          (*(volatile u32 *)0x06023B04) = 0xa08;
          iVar2 = 0x80;
          x022_say(-1,0x80);
          wVar1 = 0x107;
        }
        else {
          x022_camera_follow(param_1,1);
          x022_actor_set_pos(iVar6,0x10000000,0x10000000);
          x003_msg_arg_set(iVar6,1);
          (*(volatile u32 *)0x06023B04) = 0xa09;
          iVar2 = 0x80;
          x022_say(-1,0x80);
          f_0606267C(iVar6);
          wVar1 = 0x103;
        }
        s1st_sound_cmd((int)(short)wVar1);
        s1st_jingle_wait();
        s1st_wait_frames(2);
        x003_windows_close_all();
        x008_item_count(iVar6,iVar2);
        iVar2 = x002_get_unit_record(iVar6);
        *(undefined1 *)(iVar2 + 0x99) = 0;
        iVar2 = x002_get_unit_record(iVar6);
        *(undefined1 *)(iVar2 + 0x98) = 0;
        x002_cutscene_end();
        return iVar6;
      }
    }
  }
  return 0;
}

