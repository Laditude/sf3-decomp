/* X1HNSN00.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define f_0605E92C ((s32 (*)())0x0605E92C)
#define f_0605F884 ((s32 (*)())0x0605F884)
#define f_06061668 ((s32 (*)())0x06061668)
#define f_060616E0 ((s32 (*)())0x060616E0)
#define f_06062650 ((s32 (*)())0x06062650)
undefined4 f_0605E06C(void);
void f_0605E178(void);
void f_0605E200(void);
void f_0605E358(void);
void f_0605F270(void);
void f_0605F28C(void);
void f_0605F7EC(void);

ORIG(0x0605E06C) undefined4 f_0605E06C(void)
{
  int iVar1;
  code *pcVar2;
  
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 10) {
    pcVar2 = (code *)0x605f7ec;
  }
  else {
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 0xb) {
      return 0;
    }
    f_06062650();
    (*(volatile u32 *)0x06065F00) = x022_actor_get(0x4a);
    (*(volatile u32 *)0x06065F04) = x022_actor_get(0x4b);
    (*(volatile u32 *)0x06065EF0) = x022_actor_get(0x47);
    (*(volatile u32 *)0x06065EF4) = x022_actor_get(0x48);
    (*(volatile u32 *)0x06065EF8) = x022_actor_get(0x49);
    iVar1 = x022_actor_get(0x47);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = x022_actor_get(0x48);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = x022_actor_get(0x49);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    (*(volatile u32 *)0x06065600) = 0;
    (*(volatile u16 *)0x06065ED8) = 0;
    (*(volatile u16 *)0x06065EDA) = 0;
    (*(volatile u16 *)0x06065EDC) = 0;
    *(undefined1 *)((*(volatile u32 *)0x06065F00) + 0x5d) = 0;
    *(undefined1 *)((*(volatile u32 *)0x06065F00) + 0x5c) = 0;
    *(undefined1 *)((*(volatile u32 *)0x06065F04) + 0x5d) = 0;
    *(undefined1 *)((*(volatile u32 *)0x06065F04) + 0x5c) = 0;
    iVar1 = x002_flag_test(0x8c6);
    if (iVar1 != 0) {
      return 0;
    }
    f_06061668(0x2c,0x6063694);
    f_06061668(0x2d,0x6063694);
    f_06061668(0x2e,0x6063694);
    f_06061668(0x2f,0x6063694);
    f_06061668(0x26,0x6063694);
    pcVar2 = (code *)0x605e200;
  }
  (*pcVar2)();
  return 0;
}

ORIG(0x0605E178) void f_0605E178(void)
{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  x002_flag_set(0x13c);
  iVar1 = x022_actor_get(0x14);
  *(dword *)(iVar1 + 0x54) = 0x6066580;
  iVar1 = x022_actor_get(0x15);
  *(dword *)(iVar1 + 0x54) = 0x6066580;
  iVar1 = x022_actor_get(0x1d);
  *(dword *)(iVar1 + 0x54) = 0x6066580;
  iVar1 = x022_actor_get(0x20);
  *(dword *)(iVar1 + 0x54) = 0x6066580;
  do {
    iVar1 = x022_actor_get(iVar2 + 0x3d);
    *(dword *)(iVar1 + 0x54) = 0x6066580;
    iVar2 = iVar2 + 1;
  } while (iVar2 < 5);
  iVar1 = 0;
  do {
    iVar2 = x022_actor_get(iVar1 + 0x42);
    *(dword *)(iVar2 + 0x54) = 0x6066510;
    iVar1 = iVar1 + 1;
  } while (iVar1 < 5);
  return;
}

ORIG(0x0605E200) void f_0605E200(void)
{
  word *pwVar1;
  int iVar2;
  
  x002_cutscene_begin();
  x022_load_char_sprites(0x6063adc,0x254a60);
  x022_actor_set_pos(0x14,0x10000000,0x10000000);
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  pwVar1 = (*(s16 *volatile *)0x0603CA80);
  *(*(s16 *volatile *)0x0603CA80) = 0xec00;
  pwVar1[1] = 0x2eec;
  *(*(u16 *volatile *)0x0603CA20) = *pwVar1;
  pwVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  *(dword *)(pwVar1 + 2) = 0xfe3a0000;
  *(*(u32 *volatile *)0x0603CA2C) = 0xfe3a0000;
  x022_camera_move(0x77c0000,0,0x2680000,0);
  s1st_load_wait();
  x022_actors_add(0x6063a7c);
  x022_portrait_preload(0x43);
  x022_wait(10);
  x022_camera_move(0x3940000,0,0x2680000,0);
  f_0605E178();
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(0x1e);
  (*(volatile u32 *)0x06065F50) = 0;
  (*(volatile u32 *)0x06065F54) = 0;
  (*(volatile u32 *)0x06065F58) = 0;
  f_0605E358();
  f_0605E92C();
  x002_flag_set(0x8c6);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E358) void f_0605E358(void)
{
  word *pwVar1;
  
  f_06061668(0x52,0x6065154);
  f_060616E0(0x52);
  x022_portrait_preload(0x43);
  x022_actor_set_speed(0x14,0x40000,0x20000);
  x022_actor_set_pos(0x14,0x3900000,0x2900000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x3900000,0x2700000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  (*(volatile u32 *)0x06023B04) = 0x966;
  x022_say_face(-1,0x80,0x95);
  s1st_sound_cmd(0xf0);
  x022_actor_balloon(0x14,0);
  x022_wait(10);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x3500000,0x2500000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x022_actor_turn_to(0x14,-0x2000);
  x022_wait(0x1e);
  x022_actor_set_speed(0x15,0x50000,0x20000);
  x022_actor_set_speed(0x3d,0x50000,0x20000);
  x022_actor_set_speed(0x1d,0x50000,0x20000);
  x022_actor_set_speed(0x20,0x50000,0x20000);
  x022_actor_set_pos(0x15,0x3900000,0x2900000);
  x022_actor_run_script(0x15,0x6063aec);
  x022_wait(10);
  x022_actor_set_pos(0x3d,0x3900000,0x2900000);
  x022_actor_run_script(0x3d,0x6063b28);
  x022_wait(10);
  x022_actor_set_pos(0x1d,0x3900000,0x2900000);
  x022_actor_run_script(0x1d,0x6063b8c);
  x022_wait(10);
  x022_actor_set_pos(0x20,0x3900000,0x2900000);
  x022_actor_run_script(0x20,0x6063bdc);
  x022_actor_wait_script(0x20);
  s1st_sound_cmd(0x18);
  x022_actor_run_script_arg(0x3d,-0x2000,0x60648f0);
  x022_actor_run_script_arg(0x1d,-0x2000,0x60648f0);
  x022_actor_run_script_arg(0x20,-0x2000,0x60648f0);
  x022_actor_turn_to(0x15,-0x2000);
  x022_wait(0x14);
  x022_actor_run_script(0x3d,0x60645d0);
  x022_actor_run_script(0x1d,0x60645d0);
  x022_actor_run_script(0x20,0x60645d0);
  x022_actor_run_script(0x15,0x60645d0);
  x022_actors_face_each_other(0x14,0x15);
  x022_actors_face_each_other(0x3d,0x20);
  x022_actor_turn_to(0x1d,0x20);
  x022_wait(0x14);
  x022_actor_run_script_arg(0x14,0,0x60648f0);
  x022_actor_turn_to(0x15,0);
  x022_actor_run_script_arg(0x3d,0,0x60648f0);
  x022_actor_turn_to(0x20,0);
  x022_actor_turn_to(0x1d,0);
  x022_camera_set_speed(0x80000,0x40000);
  x022_camera_follow(0x3e,1);
  x022_camera_wait();
  x022_wait(0x1e);
  x022_actor_run_script(0x14,0x60645d0);
  x022_actor_run_script(0x3d,0x60645d0);
  x022_actor_turn_to(0x3e,-0x2000);
  pwVar1 = (*(u16 *volatile *)0x0603CA80);
  pwVar1[4] = 0;
  pwVar1[5] = 10;
  pwVar1[10] = 0x1000;
  x022_camera_set_speed(0x40000,0x20000);
  pwVar1 = (*(u16 *volatile *)0x0603CA80);
  *(*(u16 *volatile *)0x0603CA80) = 0xffe8;
  pwVar1[1] = 0xe390;
  x022_camera_move(0x1f70000,0xffd00000,0x34b0000,1);
  x022_camera_wait();
  x022_wait(0x1e);
  x022_say(0x3e,0x80);
  x022_camera_set_speed(0xc0000,0x60000);
  pwVar1 = (*(u16 *volatile *)0x0603CA80);
  *(*(u16 *volatile *)0x0603CA80) = 0xfaee;
  pwVar1[1] = 0xeaac;
  x022_camera_move(0xcf0000,0xffd00000,0x48a0000,1);
  x022_camera_wait();
  x022_wait(0x1e);
  x022_actor_boing(0x43,1);
  x022_actor_wait_script(0x43);
  x022_actor_turn_toward(0x43,0x42);
  x022_say(0x43,0x80);
  x022_actor_turn_toward(0x42,0x43);
  x022_say(0x42,0x80);
  x022_actor_boing(0x43,1);
  x022_actor_wait_script(0x43);
  x022_say(0x43,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x42,3);
  x022_actor_wait_anim(0x42);
  x022_actor_set_anim(0x42,2);
  x022_actor_walk_to(0x42,0xd00000,0x4700000);
  x022_actor_wait_move(0x42);
  x022_actor_set_anim(0x42,1);
  x022_actor_turn_to(0x42,0x6000);
  x022_wait(0x14);
  x022_say(0x42,0x80);
  x022_wait(0x3c);
  x022_say(0x3e,0x80);
  x022_wait(10);
  x022_actor_balloon(0x42,0);
  x022_wait(10);
  x022_actor_boing(0x42,1);
  x022_actor_wait_script(0x42);
  x022_actor_turn_toward(0x42,0x43);
  x022_actor_boing(0x43,1);
  x022_actor_wait_script(0x43);
  x022_actor_turn_toward(0x43,0x42);
  x022_say_keep(0x43,0x80);
  x022_actor_turn_toward(0x43,0x44);
  x022_say(0x43,0x80);
  x022_actor_boing(0x44,2);
  x022_actor_wait_script(0x44);
  x022_actor_turn_toward(0x44,0x43);
  x022_say(0x44,0x80);
  x022_actor_set_anim(0x43,4);
  x022_actor_wait_anim(0x43);
  x022_say(0x43,0x80);
  x022_actor_boing(0x44,1);
  x022_actor_wait_script(0x44);
  x022_say(0x44,0x80);
  x022_actor_boing(0x43,1);
  x022_actor_wait_script(0x43);
  x022_say(0x43,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x42,3);
  x022_actor_wait_anim(0x42);
  x022_say(0x42,0x80);
  x022_actor_turn_toward(0x43,0x42);
  x022_wait(10);
  x022_actor_set_anim(0x43,3);
  x022_actor_wait_anim(0x43);
  x022_wait(10);
  x022_actor_turn_toward(0x43,0x45);
  x022_wait(0x14);
  x022_actor_turn_toward(0x43,0x46);
  x022_wait(0x14);
  x022_actor_turn_toward(0x43,0x45);
  x022_wait(0x14);
  x022_say(0x43,0x80);
  s1st_sound_cmd(0x16);
  x022_camera_set_speed(0x20000,0x10000);
  pwVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0xe000;
  *(dword *)(pwVar1 + 2) = 0xfde40000;
  x022_camera_move(0x1200000,0xfff60000,0x4b00000,1);
  x022_camera_wait();
  x022_wait(0x1e);
  x022_actor_boing(0x46,2);
  x022_actor_wait_script(0x46);
  f_06061668(0x1b,0x6063c54);
  f_060616E0(0x1b);
  x022_wait(0x14);
  x022_actor_boing(0x45,2);
  x022_actor_wait_script(0x45);
  f_06061668(0x1a,0x6063c18);
  f_060616E0(0x1a);
  x022_wait(0x14);
  x022_say(0x43,0x80);
  x022_wait(10);
  x022_actor_boing(0x45,1);
  x022_actor_wait_script(0x45);
  x022_actor_boing(0x46,1);
  x022_actor_wait_script(0x46);
  x022_wait(10);
  x022_say(0x15,0x80);
  x022_say(0x3e,0x80);
  x022_wait(0x14);
  x022_say(0x43,0x80);
  return;
}

ORIG(0x0605F270) void f_0605F270(void)
{
  undefined1 *puVar1;
  int iVar2;
  
  iVar2 = 0;
  puVar1 = (undefined1 *)0x6065f40;
  do {
    *puVar1 = 0;
    iVar2 = iVar2 + 1;
    puVar1 = puVar1 + 1;
  } while (iVar2 < 0xc);
  return;
}

ORIG(0x0605F28C) void f_0605F28C(void)
{
  int iVar1;
  uint uVar2;
  int iVar3;
  
  iVar1 = s1st_rand_n(100);
  if (iVar1 < 0x50) {
    uVar2 = s1st_rand16();
    iVar3 = (*(volatile u32 *)0x06065F08) +
            uVar2 + ((int)uVar2 / 0x60 + ((int)uVar2 >> 0x1f) + (uint)((uVar2 & 0x80000000) != 0)) *
                    -0x60 + -0x30;
    uVar2 = s1st_rand16();
    iVar1 = (*(volatile u32 *)0x06065F0C) +
            uVar2 + ((int)uVar2 / 0x18 + ((int)uVar2 >> 0x1f) + (uint)((uVar2 & 0x80000000) != 0)) *
                    -0x18;
    uVar2 = s1st_rand16();
    iVar1 = x005_obj_create(0x1186,((*(volatile u32 *)0x06065EE0) +
                                   uVar2 + ((int)uVar2 / 0x60 + ((int)uVar2 >> 0x1f) +
                                           (uint)((uVar2 & 0x80000000) != 0)) * -0x60 + -0x30) *
                                   0x10000,iVar1 * -0x10000,iVar3 * 0x10000);
    if (iVar1 != 0) {
      x005_obj_set_anim(iVar1,1);
      x005_obj_set_script(iVar1,0x6063cc0);
      *(undefined1 *)(iVar1 + 0x5d) = 0;
      *(undefined1 *)(iVar1 + 0x61) = 0;
      *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
      *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
      iVar1 = s1st_rand_n(100);
      if (iVar1 < 0x32) {
        s1st_sound_cmd(0x223);
      }
    }
  }
  return;
}

ORIG(0x0605F7EC) void f_0605F7EC(void)
{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  x002_cutscene_begin();
  iVar1 = x022_camera_obj();
  *(undefined1 *)(iVar1 + 0x5d) = 0;
  x002_flag_set(0x13c);
  do {
    iVar1 = x022_actor_get(iVar2 + 0x3d);
    *(dword *)(iVar1 + 0x54) = 0x6066580;
    iVar2 = iVar2 + 1;
  } while (iVar2 < 5);
  iVar1 = 1;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  do {
    f_0605F884((s16)((int)(short)iVar1));
    iVar1 = iVar1 + 1;
  } while (iVar1 < 7);
  x002_cutscene_end();
  return;
}

