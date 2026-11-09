/* X1HNSN00.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define f_0605E92C ((s32 (*)())FN(0x0605E92C))
#define f_0605F884 ((s32 (*)())FN(0x0605F884))
#define f_06061668 ((s32 (*)())FN(0x06061668))
#define f_060616E0 ((s32 (*)())FN(0x060616E0))
#define f_06062650 ((s32 (*)())FN(0x06062650))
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
    pcVar2 = (code *)FN(0x0605F7EC);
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
    pcVar2 = (code *)FN(0x0605E200);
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

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_cos ((s32 (*)())0x060057E0)
#define x006_invalidate_stream ((s32 (*)())0x06043DC0)
#define x006_rebuild_blocks ((s32 (*)())0x06043DB4)
#define f_0605F3B8 ((s32 (*)())FN(0x0605F3B8))
#define f_060615D0 ((s32 (*)())FN(0x060615D0))
#define f_06062B9C ((s32 (*)())FN(0x06062B9C))
#define f_06062ED4 ((s32 (*)())FN(0x06062ED4))
#define f_06063238 ((s32 (*)())FN(0x06063238))
#undef f_0605E92C
#undef f_0605F884
void f_0605E92C(void);
void f_0605F07C(void);
void f_0605F884(short param_1);

ORIG(0x0605E92C) void f_0605E92C(void)
{
  /* funcdiff: --stub 06070474=0,060701E0=0,060701D4=0,06070168=0,060703E4=0,060701B0=0,06070210=0,060701F8=0,060701BC=0,06070180=0,0607018C=0,06070204=0,0607024C=0,0607027C=0,06070264=0,06070288=0,06070354=0,060700E4=0,06070000=0,060111C0=0,06061668=0,060615D0=0x060E0000,0605F270=0,0605F3B8=0,06010C64=0,06010D14=0 --nargs 060111C0=1,06061668=2,060615D0=1,0605F270=0,0605F3B8=0,06010C64=2,06010D14=1,06070474=2,060701E0=2,060701D4=2,06070168=2,060703E4=3,060701B0=2,06070210=2,060701F8=2,060701BC=1,06070180=1,0607018C=3,06070204=2,0607024C=2,0607027C=4,06070264=2,06070288=0,06070354=3,060700E4=2,06070000=1  */  /* cutscene exports, waits and in-file helpers answered, so the grid runs the whole sequence and compares the calls */
  word *pwVar1;
  uint uVar2;
  int iVar3;
  
  pwVar1 = (*(u16 *volatile *)0x0603CA80);
  pwVar1[4] = 0;
  pwVar1[5] = 5;
  pwVar1[10] = 0x800;
  pwVar1[8] = 0;
  pwVar1[9] = 0x3c;
  x022_camera_set_speed(0x40000,0x20000);
  pwVar1 = (*(u16 *volatile *)0x0603CA80);
  *(*(u16 *volatile *)0x0603CA80) = 0x376;
  pwVar1[1] = 0xeaac;
  *(dword *)(pwVar1 + 2) = 0xfd4c0000;
  x022_camera_move(0x3060000,0xffa00000,0x1e90000,0);
  x022_wait(0x1e);
  s1st_sound_cmd(0x26b);
  x022_actor_run_script(0x4a,0x6063820);
  x022_wait(0xf);
  s1st_sound_cmd(0x26b);
  x022_actor_run_script(0x4b,0x606386c);
  x022_wait(0x14);
  s1st_sound_cmd(0x270);
  x022_actor_run_script(0x47,0x60636d8);
  (*(volatile u32 *)0x06065F50) = 0x96;
  iVar3 = 0;
  do {
    if (((*(volatile u32 *)0x06065F50) == 0x96) &&
       ((*(volatile s16 *)0x06065ED8) = (*(volatile s16 *)0x06065ED8) + 0x100, (short)0x1fff < (*(volatile s16 *)0x06065ED8))) {
      (*(volatile s16 *)0x06065ED8) = 0;
      (*(volatile u32 *)0x06065F50) = 0;
    }
    uVar2 = s1st_cos((int)(*(volatile s16 *)0x06065ED8));
    (*(volatile u32 *)0x06065600) = (int)uVar2 / 100 + ((int)uVar2 >> 0x1f) + (uint)((uVar2 & 0x80000000) != 0);
    s1st_wait_frames(1);
    iVar3 = iVar3 + 1;
  } while (iVar3 < 0xf);
  iVar3 = 0;
  s1st_sound_cmd(0x270);
  x022_actor_run_script(0x49,0x60636d8);
  (*(volatile u32 *)0x06065F58) = 0x96;
  do {
    if (((*(volatile u32 *)0x06065F50) == 0x96) &&
       ((*(volatile s16 *)0x06065ED8) = (*(volatile s16 *)0x06065ED8) + 0x100, (short)0x1fff < (*(volatile s16 *)0x06065ED8))) {
      (*(volatile s16 *)0x06065ED8) = 0;
      (*(volatile u32 *)0x06065F50) = 0;
    }
    if (((*(volatile u32 *)0x06065F58) == 0x96) &&
       ((*(volatile s16 *)0x06065EDC) = (*(volatile s16 *)0x06065EDC) + 0x100, (short)0x1fff < (*(volatile s16 *)0x06065EDC))) {
      (*(volatile s16 *)0x06065EDC) = 0;
      (*(volatile u32 *)0x06065F58) = 0;
    }
    uVar2 = s1st_cos((s16)((int)(short)((*(volatile s16 *)0x06065ED8) + (*(volatile s16 *)0x06065EDC))));
    (*(volatile u32 *)0x06065600) = (int)uVar2 / 100 + ((int)uVar2 >> 0x1f) + (uint)((uVar2 & 0x80000000) != 0);
    s1st_wait_frames(1);
    iVar3 = iVar3 + 1;
  } while (iVar3 < 0x1e);
  (*(volatile u8 *)0x06065F10) = 1;
  s1st_task_add(FN(0x0605F07C),0x100);
  x022_wait(0x3c);
  pwVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[10] = 0x4000;
  pwVar1[8] = 0;
  pwVar1[9] = 0x1e;
  x022_camera_set_speed(0x100000,0x80000);
  pwVar1 = (*(u16 *volatile *)0x0603CA80);
  *(*(u16 *volatile *)0x0603CA80) = 0xf5f5;
  pwVar1[1] = 0x2000;
  *(dword *)(pwVar1 + 2) = 0xfe000000;
  x022_camera_follow(0x41,1);
  x022_camera_wait();
  x022_wait(0x5a);
  f_06061668(0x2c,0x6063c90);
  f_06061668(0x2d,0x6063c90);
  f_06061668(0x2e,0x6063c90);
  f_06061668(0x2f,0x6063c90);
  f_06061668(0x26,0x6063c90);
  iVar3 = 0;
  do {
    (*(volatile u32 *)0x06063D1C) = (*(volatile u32 *)0x06063D1C) + -0xc00;
    s1st_wait_frames(1);
    iVar3 = iVar3 + 1;
  } while (iVar3 < 0x40);
  iVar3 = f_060615D0(0x4000);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  iVar3 = f_060615D0(0x4001);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  iVar3 = f_060615D0(0x4002);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  iVar3 = f_060615D0(0x4003);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  x022_wait(0x1e);
  x022_actor_balloon(0x3e,0);
  x022_wait(10);
  x022_actor_turn_toward(0x3e,0x3f);
  x022_say(0x3e,0x80);
  x022_wait(0xf);
  iVar3 = f_060615D0(0x4000);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  iVar3 = f_060615D0(0x4001);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  iVar3 = f_060615D0(0x4002);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  iVar3 = f_060615D0(0x4003);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  x022_actor_boing(0x3f,2);
  x022_actor_wait_script(0x3f);
  x022_wait(10);
  x022_say(0x3f,0x80);
  x022_wait(10);
  x022_actor_boing(0x3e,1);
  x022_actor_wait_script(0x3e);
  x022_wait(10);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_wait(0x1e);
  s1st_sound_cmd(0x223);
  (*(volatile u32 *)0x06023AF4) = 3;
  x022_fade_color(200,0x96,0x96);
  x022_actor_set_anim(0x40,0);
  x022_actor_set_anim(0x41,0);
  x022_actor_hop(0x3e,3);
  x022_actor_walk_to(0x3e,0x3600000,0x2f00000);
  x022_actor_set_anim(0x3e,0);
  (*(volatile u32 *)0x06065EE0) = 0x356;
  (*(volatile u32 *)0x06065F0C) = 0;
  (*(volatile u32 *)0x06065F08) = 0x36f;
  f_0605F270();
  s1st_task_add(FN(0x0605F28C),0x100);
  x022_wait(10);
  f_0605F3B8();
  (*(volatile u32 *)0x06023AF4) = 0x5a;
  x022_fade_color(0,0,0);
  x022_wait(0x28);
  (*(volatile u8 *)0x06065EE4) = 0xff;
  s1st_task_remove(FN(0x0605F28C));
  x022_say(0x14,0x80);
  x022_say(0x43,0x80);
  x022_actor_boing(0x3e,3);
  x022_actor_wait_script(0x3e);
  x022_wait(0x14);
  x022_actor_hop(0x3e,2);
  x022_actor_set_anim(0x3e,1);
  x022_wait(0x14);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x7000;
  x022_camera_follow(0x15,1);
  x022_camera_wait();
  x022_wait(0x1e);
  x022_say(0x15,0x80);
  x022_actor_turn_toward(0x3e,0x15);
  x022_wait(10);
  x022_actor_set_anim(0x3e,4);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_turn_to(0x3e,0);
  x022_wait(10);
  x022_actor_balloon(0x3e,0);
  x022_actor_boing(0x3e,2);
  x022_actor_wait_script(0x3e);
  x022_wait(0x14);
  (*(volatile u8 *)0x06065F10) = 0;
  x022_actor_turn_to(0x3e,-0x8000);
  x022_say(0x3e,0x80);
  (*(u16 *volatile *)0x0603CA80)[10] = 0x2000;
  x022_camera_set_speed(0x80000,0x40000);
  pwVar1 = (*(u16 *volatile *)0x0603CA80);
  *(*(u16 *volatile *)0x0603CA80) = 0xec00;
  pwVar1[1] = 0x3000;
  *(dword *)(pwVar1 + 2) = 0xfe700000;
  x022_camera_follow(0x14,1);
  x022_camera_wait();
  x022_wait(0x1e);
  x022_actors_face_each_other(0x3d,0x15);
  x022_actors_face_each_other(0x1d,0x20);
  x022_wait(0x14);
  x022_actor_run_script_tgt(0x3d,0x10014,0x60648dc);
  x022_actor_run_script_tgt(0x15,0x10014,0x60648dc);
  x022_actor_run_script_tgt(0x1d,0x10014,0x60648dc);
  x022_actor_turn_toward(0x20,0x14);
  x022_say(0x1d,0x80);
  x022_actor_run_script(0x3d,0x60645d0);
  x022_actor_run_script(0x15,0x60645d0);
  x022_actor_run_script(0x1d,0x60645d0);
  x022_actor_run_script(0x20,0x6064ba0);
  x022_actor_wait_script(0x20);
  x022_wait(10);
  x022_actor_boing(0x20,1);
  x022_actor_wait_script(0x20);
  x022_wait(10);
  x022_actor_turn_toward(0x20,0x1d);
  x022_say(0x20,0x80);
  x022_wait(10);
  x022_actor_boing(0x15,1);
  x022_actor_wait_script(0x15);
  x022_actor_turn_toward(0x15,0x20);
  x022_wait(10);
  x022_actor_set_anim(0x15,3);
  x022_actor_wait_anim(0x15);
  x022_actor_turn_toward(0x15,0x14);
  x022_say(0x15,0x80);
  x022_actor_set_anim(0x15,3);
  x022_actor_wait_anim(0x15);
  x022_say(0x15,0x80);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(0x14);
  x022_actors_face_each_other(0x3d,0x14);
  x022_wait(0x14);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_say(0x3d,0x80);
  x002_prefetch_exit(1);
  x022_wait(10);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  s1st_task_remove(FN(0x0605F07C));
  (*(volatile u32 *)0x06065600) = 0;
  (*(volatile s16 *)0x06065ED8) = 0;
  (*(volatile u16 *)0x06065EDA) = 0;
  (*(volatile s16 *)0x06065EDC) = 0;
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  return;
}

ORIG(0x0605F07C) void f_0605F07C(void)
{
  short sVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  uint *puVar5;
  short *psVar6;
  int *piVar7;
  uint uVar8;
  
  uVar8 = 0;
  do {
    piVar7 = (int *)(uVar8 * 4 + 0x6065f50);
    iVar4 = *piVar7;
    if (iVar4 == 0) {
      iVar4 = s1st_rand_n(100);
      if (iVar4 < 1) {
        *piVar7 = 1;
        s1st_sound_cmd(0x26b);
        if ((*(volatile u8 *)0x06065F10) != '\0') {
          iVar4 = s1st_rand16();
          if ((iVar4 % 2 & 0xff) == 0) {
            x005_obj_set_script((*(volatile u32 *)0x06065F00),0x6063820);
          }
          else {
            x005_obj_set_script((*(volatile u32 *)0x06065F04),0x606386c);
          }
        }
      }
    }
    else {
      if (iVar4 == 0x28) {
        s1st_sound_cmd(0x270);
        if ((*(volatile u8 *)0x06065F10) != '\0') {
          iVar4 = (*(volatile u32 *)0x06065EF0);
          if ((uVar8 != 0) && (iVar4 = (*(volatile u32 *)0x06065EF8), uVar8 == 1)) {
            iVar4 = (*(volatile u32 *)0x06065EF4);
          }
          x005_obj_set_script(iVar4,0x60636d8);
        }
      }
      puVar5 = (uint *)(uVar8 * 4 + 0x6065f50);
      uVar2 = *puVar5;
      if (uVar2 < 0x78) {
        *puVar5 = uVar2 + 1;
      }
      else {
        if (uVar8 == 0) {
          x005_obj_set_script((*(volatile u32 *)0x06065EF0),0x60645d0);
          iVar4 = (*(volatile u32 *)0x06065EF0);
        }
        else {
          if (uVar8 == 1) {
            piVar7 = (int *)0x6065ef4;
          }
          else {
            piVar7 = (int *)0x6065ef8;
          }
          x005_obj_set_script(*piVar7,0x60645d0);
          iVar4 = *piVar7;
        }
        *(undefined1 *)(iVar4 + 0x5c) = 0;
      }
      puVar5 = (uint *)(uVar8 * 4 + 0x6065f50);
      if (0x28 < *puVar5) {
        psVar6 = (short *)(uVar8 * 2 + 0x6065ed8);
        sVar1 = *psVar6;
        *psVar6 = sVar1 + 0x200U;
        if ((short)0x7dff < (short)(sVar1 + 0x200U)) {
          *psVar6 = 0;
          *puVar5 = 0;
        }
      }
    }
    uVar8 = uVar8 + 1 & 0xff;
  } while (uVar8 < 3);
  iVar4 = s1st_cos((int)(*(volatile s16 *)0x06065ED8));
  iVar3 = s1st_cos((int)(*(volatile s16 *)0x06065EDA));
  iVar5 = s1st_cos((int)(*(volatile s16 *)0x06065EDC));
  (*(volatile u32 *)0x06065600) = iVar4 / 64 + iVar3 / 64 + iVar5 / 64;
}

ORIG(0x0605F884) void f_0605F884(short param_1)
{
  /* funcdiff: --stub 06070000=0,06070150=0x060E0000,0607027C=0,060702B8=0,06070288=0,060702AC=0,06070450=0,06070414=0,0607042C=0,06043DC0=0,06043DB4=0,06063238=0,06062ED4=0,06062B9C=0 --nargs 06070000=1,0607027C=4,060702B8=2,06070288=0,060702AC=0,06070450=3,06070414=2,0607042C=1,06043DC0=0,06043DB4=0,06063238=6,06062ED4=6,06062B9C=6 */  /* cutscene exports and the three map-fill helpers answered, so the grid runs the whole sequence and compares the calls */
  int iVar1;
  int iVar2;
  int iVar3;
  int k = 0x60;
  
  asm volatile("" : "+r"(k));
  x022_camera_move(0x3900000,0,(param_1 * k + 0x3a8) * 0x10000,1);
  x022_camera_yaw_to(0x960000,0x40);
  iVar2 = 0;
  x022_camera_wait();
  x022_camera_wait_rotate();
  x022_wait(0x1e);
  do {
    iVar1 = x022_actor_get(iVar2 + 0x3d);
    *(undefined1 *)(iVar1 + 0x5d) = 0;
    iVar2 = iVar2 + 1;
  } while (iVar2 < 5);
  iVar3 = (s16)((param_1 + -1) * 3);
  iVar1 = (s16)(0x1c - iVar3);
  iVar2 = (s16)(0x1f - iVar3);
  f_06063238(0x19,iVar2,0x19,iVar1,7,0x17);
  f_06062ED4(0x19,iVar2,0x19,iVar1,7,0x17);
  f_06062B9C(0x19,iVar2,0x19,iVar1,7,0x17);
  x022_obj_place_xz((*(volatile u32 *)0x06066570),0,0x600000);
  iVar2 = 0;
  do {
    iVar1 = x022_actor_get(iVar2 + 0x3d);
    *(dword *)(iVar1 + 0x14) = *(int *)(iVar1 + 0x14) + 0x600000;
    iVar1 = x022_actor_get(iVar2 + 0x3d);
    *(undefined1 *)(iVar1 + 0x5d) = 3;
    iVar2 = iVar2 + 1;
  } while (iVar2 < 5);
  x006_invalidate_stream();
  x006_rebuild_blocks();
  x022_obj_set_script((*(volatile u32 *)0x06066570),0x6063cec);
  x022_obj_set_script((*(volatile u32 *)0x060665B4),0x6063cec);
  x022_obj_wait_script((*(volatile u32 *)0x06066570));
  x022_obj_wait_script((*(volatile u32 *)0x060665B4));
}

