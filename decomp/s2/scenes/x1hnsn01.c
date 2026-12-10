/* X1HNSN01.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#include "map_header.h"   /* MAPHDR_S12: the header offsets the original code names, on the converted maps (wtr1) */

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_0A274 ((s32 (*)())FN1ST(0x0600A274))
#define s1st_15620 ((s32 (*)())0x06015620)
#define s1st_15650 ((s32 (*)())0x06015650)
#define s1st_1568A ((s32 (*)())0x0601568A)
#define s1st_C91C ((s32 (*)())FN1ST(0x0600C91C))
#define s1st_CC60 ((s32 (*)())FN1ST(0x0600CC60))
#define s1st_DEC0 ((s32 (*)())FN1ST(0x0600DEC0))
#define s1st_FAE8 ((s32 (*)())FN1ST(0x0600FAE8))
#define s1st_dsp_job_chain ((s32 (*)())FN1ST(0x060152A0))
#define s1st_dsp_job_new ((s32 (*)())FN1ST(0x06015174))
#define s1st_tex_addr ((s32 (*)())FN1ST(0x06013BEC))
#define x005_camera_shake ((s32 (*)())0x0603CAB0)
#define x006_4851C ((s32 (*)())0x06043E8C)
#define x006_light_set_vector ((s32 (*)())0x06043E44)
#define x006_map_get_block ((s32 (*)())0x06043D90)
#define x006_set_hooks ((s32 (*)())0x06043D24)
#define x006_set_rect ((s32 (*)())0x06043E08)
#define x006_stream_busy ((s32 (*)())0x06043DA8)
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_06060370 ((s32 (*)())FN(0x06060370))
#define f_06061414 ((s32 (*)())FN(0x06061414))
#define f_0606147C ((s32 (*)())FN(0x0606147C))
#define f_060614FC ((s32 (*)())FN(0x060614FC))
#define f_06061648 ((s32 (*)())FN(0x06061648))
#define f_06061810 ((s32 (*)())FN(0x06061810))
#define f_060619D8 ((s32 (*)())FN(0x060619D8))
#define f_06061EEC ((s32 (*)())FN(0x06061EEC))
#define f_06062120 ((s32 (*)())FN(0x06062120))
#define f_06062220 ((s32 (*)())FN(0x06062220))
undefined4 f_0605E06C(void);
void f_0605E0EC(void);
void f_0605E78C(void);
void f_0605E83C(void);
void f_0605EA08(void);
int f_0605FE54(int param_1,int param_2);
void f_0605FEA4(void);
void f_0605FF44(void);
int f_060607EC(void);
void f_060610E8(short *param_1,int param_2);
void f_06061284(short *param_1,int param_2);
void f_06062038(void);

ORIG(0x0605E06C) undefined4 f_0605E06C(void)
{
  code *pcVar1;
  
  f_06062220();
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 1) {
    x002_flag_set(0x281);
    (*(volatile u16 *)0x06063CAC) = 0x21c;
    f_060619D8(0x58,0x10000000,0x10000000);
    f_060619D8(0x73,0x10000000,0x10000000);
    pcVar1 = (code *)FN(0x0605E0EC);
  }
  else {
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 3) {
      return 0;
    }
    (*(volatile u16 *)0x06063CAC) = 0;
    pcVar1 = (code *)FN(0x0605EA08);
  }
  (*pcVar1)();
  return 0;
}

ORIG(0x0605E0EC) void f_0605E0EC(void)
{
  word *pwVar1;
  int iVar2;
  
  x002_cutscene_begin();
  x022_load_char_sprites(0x606270c,0x247000);
  x022_actor_set_pos(0x14,0x2b00000,0x3080000);
  x022_actor_turn_to(0x14,-0x4000);
  x022_actor_set_pos(0x3d,0x2b00000,0x3280000);
  x022_actor_turn_to(0x3d,-0x6000);
  x022_actor_set_pos(0x3e,0x2700000,0x3080000);
  x022_actor_turn_to(0x3e,0x4000);
  x022_actor_set_pos(0x3f,0x2900000,0x2f80000);
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  pwVar1 = (*(s16 *volatile *)0x0603CA80);
  *(*(s16 *volatile *)0x0603CA80) = 0xec00;
  pwVar1[1] = 0x327a;
  *(*(u16 *volatile *)0x0603CA20) = *pwVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  x022_camera_move(0x2920000,0xffe60000,0x31b0000,0);
  s1st_load_wait();
  x022_actors_add(0x60626ac);
  x022_portrait_preload(0x3f);
  f_0605E78C();
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(0x1e);
  x022_portrait_preload(0x3e);
  x022_actor_boing(0x3f,2);
  x022_actor_wait_script(0x3f);
  (*(volatile u32 *)0x06023B04) = 0x986;
  x022_say(0x3f,0x80);
  x022_wait(10);
  x022_actor_boing(0x3e,1);
  x022_actor_wait_script(0x3e);
  x022_wait(10);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_actor_turn_toward(0x3e,0x3f);
  x022_say(0x3e,0x80);
  x022_wait(0x1e);
  x022_portrait_preload(0x3d);
  x022_actor_boing(0x3f,2);
  x022_actor_wait_script(0x3f);
  x022_wait(0x14);
  x022_say(0x3f,0x80);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_say(0x3d,0x80);
  x022_wait(0x14);
  (*(volatile u8 *)0x06063CA8) = 0xf;
  (*(volatile u8 *)0x06063CA9) = 0xf;
  (*(volatile u8 *)0x06063CAA) = 0;
  s1st_task_add(FN(0x0605E83C),0x100);
  x022_actor_boing(0x3f,1);
  x022_actor_wait_script(0x3f);
  x022_say(0x3f,0x80);
  x022_actor_run_script(0x3f,0x6063094);
  x022_wait(0x14);
  x022_say(0x3f,0x80);
  x022_actor_vanish_fx(0x3f);
  x022_wait(0x14);
  s1st_sound_cmd(6);
  s1st_sound_cmd(0x223);
  (*(volatile u32 *)0x06023AF4) = 3;
  x022_fade_color(0xff,0,0);
  x005_camera_shake(0xa0000,1);
  (*(volatile u32 *)0x06023AF4) = 0x1e;
  x022_fade_color(0,0,0);
  s1st_fade_wait();
  x005_camera_shake(0,0x28);
  x022_wait(0xf);
  x022_actor_balloon(0x14,0);
  x022_actor_balloon(0x15,0);
  x022_actor_balloon(0x3d,0);
  x022_actor_balloon(0x1d,0);
  x022_actor_balloon(0x20,0);
  x022_actor_balloon(0x3e,0);
  x022_wait(10);
  x022_actor_run_script_arg(0x14,0,0x6062fb4);
  x022_actor_run_script_arg(0x15,0,0x6062fb4);
  x022_actor_turn_to(0x3e,0x1000);
  x022_actor_run_script_arg(0x3d,0,0x6062fb4);
  x022_actor_run_script_arg(0x1d,0x1000,0x6062fb4);
  x022_actor_turn_to(0x20,0x1000);
  pwVar1 = (*(s16 *volatile *)0x0603CA80);
  *(*(s16 *volatile *)0x0603CA80) = 0x2c0;
  pwVar1[1] = 0x16c0;
  *(dword *)(pwVar1 + 2) = 0xfd440000;
  x022_camera_move(0x2810000,0xff600000,0x4530000,1);
  x022_wait(0x5a);
  s1st_sound_cmd(0x223);
  (*(volatile u32 *)0x06023AF4) = 3;
  x022_fade_color(0xff,0,0);
  x005_camera_shake(0xa0000,1);
  (*(volatile u8 *)0x06063CAA) = 1;
  (*(volatile u32 *)0x06023AF4) = 0x1e;
  x022_fade_color(0,0,0);
  s1st_fade_wait();
  x005_camera_shake(0,0x28);
  x022_actor_run_script(0x14,0x6062c94);
  x022_actor_run_script(0x15,0x6062c94);
  x022_actor_run_script(0x3d,0x6062c94);
  x022_actor_run_script(0x1d,0x6062c94);
  x022_wait(0xb4);
  pwVar1 = (*(s16 *volatile *)0x0603CA80);
  *(*(s16 *volatile *)0x0603CA80) = 0xec00;
  pwVar1[1] = 0x327a;
  *(*(u16 *volatile *)0x0603CA20) = *pwVar1;
  pwVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  *(dword *)(pwVar1 + 2) = 0xfe000000;
  *(*(u32 *volatile *)0x0603CA2C) = 0xfe000000;
  x022_camera_move(0x2920000,0xffe60000,0x31b0000,0);
  x022_wait(0x3c);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_actor_turn_toward(0x3d,0x14);
  x022_say(0x3d,0x80);
  x022_actor_boing(0x20,1);
  x022_actor_wait_script(0x20);
  x022_actor_turn_toward(0x20,0x1d);
  x022_say(0x20,0x80);
  x022_wait(10);
  x022_actor_boing(0x1d,1);
  x022_actor_wait_script(0x1d);
  x022_actor_turn_toward(0x1d,0x14);
  x022_say(0x1d,0x80);
  x022_wait(10);
  x022_actors_face_each_other(0x1d,0x20);
  x022_actors_face_each_other(0x14,0x3e);
  x022_actor_turn_toward(0x3d,0x14);
  x022_actor_turn_toward(0x15,0x14);
  x022_actor_set_anim(0x1d,3);
  x022_actor_set_anim(0x20,3);
  x022_actor_wait_anim(0x20);
  x022_actor_set_anim(0x14,3);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_actor_set_anim(0x3d,3);
  x022_actor_set_anim(0x15,3);
  x022_actor_wait_anim(0x15);
  x022_actor_set_speed(0x20,0x30000,0x10000);
  x022_actor_set_speed(0x1d,0x30000,0x10000);
  x022_actor_set_speed(0x3d,0x30000,0x10000);
  x022_actor_set_speed(0x14,0x30000,0x10000);
  x022_actor_set_speed(0x15,0x30000,0x10000);
  x022_actor_set_speed(0x3e,0x30000,0x10000);
  x022_actor_run_script(0x20,0x606271c);
  x022_wait(10);
  x022_actor_run_script(0x1d,0x606271c);
  x022_actor_run_script(0x3d,0x6062788);
  x022_wait(10);
  x022_actor_run_script(0x14,0x6062788);
  x022_wait(5);
  x022_actor_run_script(0x15,0x6062788);
  x022_wait(10);
  x002_prefetch_exit(1);
  (*(s16 *volatile *)0x0603CA80)[10] = 0x400;
  x022_camera_set_speed(0x10000,0x8000);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x2000;
  x022_camera_move(0x2500000,0,0x4500000,1);
  x022_actor_set_anim(0x3e,2);
  x022_actor_walk_to(0x3e,0x2b00000,0x3100000);
  x022_actor_wait_move(0x3e);
  x022_actor_run_script(0x3e,0x6062788);
  x022_wait(0x28);
  s1st_sound_cmd(0x234);
  f_060619D8(0x50,0x10000000,0x10000000);
  x022_wait(0xa0);
  s1st_sound_cmd(0xf0);
  (*(volatile u32 *)0x06023AF4) = 0x78;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0x78);
  s1st_fade_wait();
  x002_flag_set(0x11a);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E78C) void f_0605E78C(void)
{
  int iVar1;
  
  x002_flag_set(0x13c);
  iVar1 = x022_actor_get(0x14);
  *(dword *)(iVar1 + 0x54) = 0x60640a0;
  iVar1 = x022_actor_get(0x3d);
  *(dword *)(iVar1 + 0x54) = 0x60640a0;
  iVar1 = x022_actor_get(0x15);
  *(dword *)(iVar1 + 0x54) = 0x60640a0;
  iVar1 = x022_actor_get(0x1d);
  *(dword *)(iVar1 + 0x54) = 0x60640a0;
  iVar1 = x022_actor_get(0x20);
  *(dword *)(iVar1 + 0x54) = 0x60640a0;
  iVar1 = x022_actor_get(0x3f);
  *(dword *)(iVar1 + 0x54) = 0x60640a0;
  iVar1 = x022_actor_get(0x3e);
  *(dword *)(iVar1 + 0x54) = 0x60640a0;
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 3) {
    iVar1 = x022_actor_get(0x40);
    *(dword *)(iVar1 + 0x54) = 0x60640a0;
    iVar1 = x022_actor_get(0x41);
    *(dword *)(iVar1 + 0x54) = 0x60640a0;
    iVar1 = x022_actor_get(0x42);
    *(dword *)(iVar1 + 0x54) = 0x60640a0;
    iVar1 = x022_actor_get(7);
    *(dword *)(iVar1 + 0x54) = 0x60640a0;
    iVar1 = x022_actor_get(0x1b);
    *(dword *)(iVar1 + 0x54) = 0x60640a0;
  }
  return;
}

ORIG(0x0605E83C) void f_0605E83C(void)
{
  int iVar1;
  
  if ((((*(volatile u8 *)0x06063CA8) == 0xf) && ((*(volatile u8 *)0x06063CAA) != '\0')) &&
     (iVar1 = x005_obj_create(0x1188,0x2940000,0xffba0000,0x4470000), iVar1 != 0)) {
    x005_obj_set_anim(iVar1,1);
    x005_obj_set_script(iVar1,0x6062808);
    *(undefined1 *)(iVar1 + 0x5d) = 0;
    *(undefined1 *)(iVar1 + 0x61) = 0;
    *(dword *)(iVar1 + 0x70) = FN(0x0605E970);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
    *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
    (*(volatile u8 *)0x06063CA8) = 0;
  }
  if (((*(volatile u8 *)0x06063CA9) == 0xf) &&
     (iVar1 = x005_obj_create(0x1188,0x27b0000,0xffba0000,0x4a30000), iVar1 != 0)) {
    x005_obj_set_anim(iVar1,1);
    x005_obj_set_script(iVar1,0x6062808);
    *(undefined1 *)(iVar1 + 0x5d) = 0;
    *(undefined1 *)(iVar1 + 0x61) = 0;
    *(dword *)(iVar1 + 0x70) = FN(0x0605E970);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
    *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
    (*(volatile u8 *)0x06063CA9) = 0;
  }
  if ((*(volatile u8 *)0x06063CA8) < 0xf) {
    (*(volatile u8 *)0x06063CA8) = (*(volatile u8 *)0x06063CA8) + 1;
  }
  if ((*(volatile u8 *)0x06063CA9) < 0xf) {
    (*(volatile u8 *)0x06063CA9) = (*(volatile u8 *)0x06063CA9) + 1;
  }
  return;
}

ORIG(0x0605EA08) void f_0605EA08(void)
{
  bool bVar1;
  word *pwVar2;
  int iVar3;
  
  x002_cutscene_begin();
  x022_load_char_sprites(0x60628a4,0x247000);
  x022_actor_set_pos(0x14,0x2700000,0x5100000);
  x022_actor_turn_to(0x14,-0x4000);
  x022_actor_set_pos(0x3d,0x2800000,0x5300000);
  x022_actor_turn_to(0x3d,-0x4000);
  x022_actor_set_pos(0x40,0x3d00000,0x5300000);
  x022_actor_turn_to(0x40,-0x4000);
  x022_actor_set_pos(0x42,0x2300000,0x5100000);
  x022_actor_turn_to(0x42,0x4000);
  iVar3 = f_06061810(0x2c);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  iVar3 = f_06061810(0x2d);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  iVar3 = f_06061810(0x2e);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  iVar3 = f_06061810(0x2f);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  iVar3 = x022_camera_obj();
  *(undefined1 *)(iVar3 + 0x5d) = 0;
  pwVar2 = (*(s16 *volatile *)0x0603CA80);
  *(*(s16 *volatile *)0x0603CA80) = 0xe59a;
  pwVar2[1] = 0xab66;
  *(*(u16 *volatile *)0x0603CA20) = *pwVar2;
  pwVar2 = (*(s16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  *(dword *)(pwVar2 + 2) = 0xfc7c0000;
  *(*(u32 *volatile *)0x0603CA2C) = 0xfc7c0000;
  x022_camera_move(0x14d0000,0xffe00000,0x5100000,0);
  f_06062120(0xef);
  iVar3 = f_0605FE54(0x1b,0xf2);
  if (iVar3 != -1) {
    x002_remove_item(0x1b,iVar3);
    x002_depot_add(0xf2);
  }
  iVar3 = f_0605FE54(0x1f,0xf2);
  if (iVar3 != -1) {
    x002_remove_item(7,iVar3);
    x002_depot_add(0xf2);
  }
  iVar3 = f_0605FE54(0x20,0xf2);
  if (iVar3 != -1) {
    x002_remove_item(0x20,0xf2);
    x002_depot_add(0xf2);
  }
  s1st_load_wait();
  x022_actors_add(0x6062814);
  f_0605E78C();
  (*(volatile u32 *)0x06023AF4) = 0x5a;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),0x5a);
  x022_wait(0x1e);
  pwVar2 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[10] = 0x40;
  pwVar2[8] = 0;
  pwVar2[9] = 0x1e;
  x022_camera_set_speed(0x40000,0x20000);
  pwVar2 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0xafaa;
  *(dword *)(pwVar2 + 2) = 0xfe000000;
  x022_camera_move(0x2ac0000,0,0x5120000,1);
  x022_camera_wait();
  x022_wait(0x1e);
  (*(volatile u32 *)0x06023B04) = 0x98f;
  x022_actor_set_anim(0x15,4);
  x022_actor_wait_anim(0x15);
  x022_say(0x15,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x3d,0x15);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x42,3);
  x022_actor_wait_anim(0x42);
  x022_wait(10);
  x022_say(0x42,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_boing(0x1b,1);
  x022_actor_wait_script(0x1b);
  x022_wait(10);
  x022_actor_set_anim(0x1b,4);
  x022_actor_wait_anim(0x1b);
  x022_say(0x1b,0x80);
  x022_portrait_preload(0x1d);
  x022_actor_boing(0x1d,1);
  x022_actor_wait_script(0x1d);
  x022_wait(10);
  x022_actor_turn_to(0x1d,0x5000);
  x022_say(0x1d,0x80);
  x022_actor_set_anim(0x1b,4);
  x022_actor_wait_anim(0x1b);
  x022_say_keep(0x1b,0x80);
  x022_actor_run_script_tgt(0x14,0x1003d,0x6062fa0);
  x022_actor_run_script_tgt(0x3d,0x10014,0x6062fa0);
  iVar3 = x022_ask_yes_no(0x14,0);
  if (iVar3 == 0) {
    x022_actor_set_anim(0x3d,3);
    x022_actor_wait_anim(0x3d);
    (*(volatile u32 *)0x06023B04) = 0x996;
  }
  else {
    x022_actor_set_anim(0x3d,3);
    x022_actor_wait_anim(0x3d);
    (*(volatile u32 *)0x06023B04) = 0x997;
  }
  x022_say(0x3d,0x80);
  x022_wait(0x1e);
  x022_actor_run_script(0x14,0x6062c94);
  x022_actor_run_script(0x3d,0x6062c94);
  (*(volatile u32 *)0x06023B04) = 0x998;
  x022_say_face(0x40,0x80,0x1f);
  x022_actor_balloon(0x42,0);
  x022_wait(10);
  x022_actor_boing(0x42,1);
  x022_actor_wait_script(0x42);
  x022_actor_run_script_tgt(0x14,0x10040,0x6062fa0);
  x022_actor_run_script_tgt(0x15,0x10040,0x6062fa0);
  x022_actor_run_script_tgt(0x20,0x10040,0x6062fa0);
  x022_wait(10);
  x022_actor_run_script_tgt(0x3d,0x10040,0x6062fa0);
  x022_actor_run_script_tgt(0x1d,0x10040,0x6062fa0);
  x022_actor_run_script_tgt(0x1b,0x10040,0x6062fa0);
  x022_actor_run_script_tgt(0x42,0x10040,0x6062fa0);
  pwVar2 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[10] = 0x6000;
  pwVar2[8] = 0;
  pwVar2[9] = 0x1e;
  x022_camera_set_speed(0x80000,0x40000);
  pwVar2 = (*(s16 *volatile *)0x0603CA80);
  *(*(s16 *volatile *)0x0603CA80) = 0xec00;
  pwVar2[1] = 0x421e;
  *(dword *)(pwVar2 + 2) = 0xfe300000;
  x022_camera_move(0x2c50000,0,0x51b0000,1);
  x022_camera_wait();
  x022_wait(0x1e);
  x022_actor_set_speed(0x40,0x20000,0x10000);
  x022_actor_set_anim(0x40,2);
  x022_actor_walk_to(0x40,0x3100000,0x5300000);
  x022_actor_wait_move(0x40);
  x022_actor_set_anim(0x40,1);
  x022_actor_turn_toward(0x40,0x42);
  x022_wait(10);
  x022_actor_set_anim(0x40,4);
  x022_actor_wait_anim(0x40);
  x022_say_face(0x40,0x80,0x1f);
  x022_wait(10);
  x022_actor_run_script(0x14,0x6062c94);
  x022_actor_run_script(0x15,0x6062c94);
  x022_actor_run_script(0x20,0x6062c94);
  x022_actor_run_script(0x3d,0x6062c94);
  x022_actor_run_script(0x1d,0x6062c94);
  x022_actor_run_script(0x1b,0x6062c94);
  x022_actor_run_script(0x42,0x6062c94);
  x022_actor_balloon(0x42,0);
  x022_wait(0x14);
  x022_actor_boing(0x42,2);
  x022_actor_wait_script(0x42);
  x022_wait(0x14);
  x022_actor_turn_to(0x42,0x1000);
  x022_wait(10);
  x022_actor_boing(0x42,2);
  x022_actor_wait_script(0x42);
  x022_wait(0x14);
  x022_actor_turn_to(0x42,0x6000);
  x022_wait(10);
  x022_actor_boing(0x42,2);
  x022_actor_wait_script(0x42);
  x022_wait(0x14);
  x022_actor_turn_toward(0x42,0x40);
  x022_wait(0x14);
  x022_say(0x42,0x80);
  x022_wait(10);
  x022_portrait_preload(0x3d);
  x022_actors_face_each_other(0x3d,0x15);
  x022_wait(0x28);
  x022_actor_turn_toward(0x3d,0x42);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_boing(0x42,3);
  x022_actor_wait_script(0x42);
  x022_wait(10);
  x022_actor_turn_to(0x42,0x2000);
  x022_wait(0x1e);
  x022_actor_turn_to(0x42,0x3000);
  x022_wait(0x14);
  x022_actor_balloon(0x40,7);
  x022_wait(0x1e);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  x022_wait(0x14);
  x022_actor_balloon(0x15,6);
  x022_wait(0x14);
  x022_actor_turn_toward(0x15,0x40);
  x022_wait(10);
  x022_say(0x15,0x80);
  x022_wait(10);
  x022_say_face(0x40,0x80,0x1f);
  x022_actor_turn_toward(0x3d,0x40);
  x022_wait(10);
  x022_camera_set_speed(0x30000,0x18000);
  x022_camera_follow(0x40,1);
  x022_camera_wait();
  x022_wait(0x1e);
  x022_actor_set_anim(0x40,5);
  x022_wait(0x1e);
  x022_say_face(0x40,0x200,0x1f);
  x022_actor_set_anim(0x40,6);
  x022_wait(0x14);
  x022_camera_set_speed(0x80000,0x40000);
  x022_camera_move(0x2c50000,0,0x51b0000,1);
  x022_camera_wait();
  x022_wait(0x1e);
  x022_actor_set_anim(0x15,4);
  x022_actor_wait_anim(0x15);
  x022_actor_set_anim(0x15,4);
  x022_actor_wait_anim(0x15);
  x022_wait(10);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  x022_say_face(0x40,0x80,0x1f);
  x022_actor_turn_toward(0x40,0x42);
  x022_wait(10);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  x022_say_face(0x40,0x80,0x1f);
  x022_wait(0x14);
  x022_actor_set_anim(0x42,3);
  x022_actor_wait_anim(0x42);
  x022_wait(0x14);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  x022_wait(0x14);
  x022_actor_turn_toward(0x40,0x14);
  x022_wait(10);
  x022_say_face(0x40,0x80,0x28);
  x022_wait(10);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_wait(10);
  x022_actor_turn_toward(0x14,0x15);
  x022_wait(0x14);
  x022_actor_balloon(0x15,5);
  x022_wait(10);
  x022_actor_boing(0x15,1);
  x022_actor_wait_script(0x15);
  x022_wait(10);
  x022_actor_set_anim(0x15,4);
  x022_actor_wait_anim(0x15);
  x022_wait(10);
  x022_actor_turn_toward(0x14,0x40);
  x022_wait(10);
  x022_actor_turn_to(0x40,-0x5000);
  x022_wait(10);
  x022_actor_turn_to(0x3d,0x3000);
  x022_wait(0x14);
  x022_actor_balloon(0x3d,5);
  x022_wait(0x14);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_wait(10);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_wait(0x1e);
  s1st_sound_cmd(0xf0);
  x022_actor_set_pos(7,0x4700000,0x4f00000);
  x022_say(7,0x80);
  x022_actor_balloon(0x42,0);
  x022_actor_balloon(0x14,0);
  x022_actor_balloon(0x3d,0);
  x022_actor_balloon(0x15,0);
  x022_actor_balloon(0x1d,0);
  x022_actor_balloon(0x20,0);
  x022_actor_balloon(0x40,0);
  x022_actor_balloon(0x1b,0);
  x022_wait(10);
  x022_actor_run_script_tgt(0x42,0x1001f,0x6062fa0);
  x022_actor_run_script_tgt(0x14,0x1001f,0x6062fa0);
  x022_actor_run_script_tgt(0x3d,0x1001f,0x6062fa0);
  x022_actor_run_script_tgt(0x15,0x1001f,0x6062fa0);
  x022_wait(10);
  x022_actor_run_script_tgt(0x1d,0x1001f,0x6062fa0);
  x022_actor_run_script_tgt(0x20,0x1001f,0x6062fa0);
  x022_actor_run_script_tgt(0x40,0x1001f,0x6062fa0);
  x022_actor_run_script_tgt(0x1b,0x1001f,0x6062fa0);
  s1st_sound_cmd(0x28);
  x022_actor_set_speed(7,0x30000,0x10000);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x3100000,0x4f00000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  x022_wait(0x1e);
  x022_actor_set_anim(7,4);
  x022_actor_wait_anim(7);
  x022_say_keep(7,0x80);
  x022_actor_turn_toward(7,0x40);
  x022_say(7,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_actor_turn_toward(7,0x14);
  x022_say_keep(7,0x80);
  x022_actor_set_anim(7,4);
  x022_actor_wait_anim(7);
  x022_say(7,0x80);
  x022_wait(0x14);
  x022_actor_run_script(0x42,0x6062c94);
  x022_actor_run_script(0x14,0x6062c94);
  x022_actor_run_script(0x3d,0x6062c94);
  x022_actor_run_script(0x15,0x6062c94);
  x022_actor_run_script(0x1d,0x6062c94);
  x022_actor_run_script(0x20,0x6062c94);
  x022_actor_run_script(0x40,0x6062c94);
  x022_actor_run_script(0x1b,0x6062c94);
  x022_actor_balloon(0x20,0);
  x022_wait(10);
  x022_actor_boing(0x20,1);
  x022_actor_wait_script(0x20);
  x022_wait(10);
  x022_say(0x20,0x80);
  x022_wait(10);
  x022_actor_run_script_tgt(0x42,0x10020,0x6062fa0);
  x022_actor_run_script_tgt(0x14,0x10020,0x6062fa0);
  x022_actor_run_script_tgt(0x3d,0x10020,0x6062fa0);
  x022_actor_run_script_tgt(0x15,0x10020,0x6062fa0);
  x022_wait(10);
  x022_actor_run_script_tgt(0x1d,0x10020,0x6062fa0);
  x022_actor_run_script_tgt(0x40,0x10020,0x6062fa0);
  x022_actor_run_script_tgt(0x1b,0x10020,0x6062fa0);
  x022_actor_run_script_tgt(7,0x10020,0x6062fa0);
  x022_wait(0x1e);
  x022_actor_set_speed(0x20,0x30000,0x10000);
  x022_actor_set_anim(0x20,2);
  x022_actor_walk_to(0x20,0x2c00000,0x5000000);
  x022_actor_wait_move(0x20);
  x022_actor_set_anim(0x20,1);
  x022_actor_set_speed(0x1b,0x30000,0x10000);
  x022_actor_set_anim(0x1b,2);
  x022_actor_walk_to(0x1b,0x2b00000,0x5100000);
  x022_actor_wait_move(0x1b);
  x022_actor_set_anim(0x1b,1);
  x022_actor_set_anim(0x20,2);
  x022_actor_walk_to(0x20,0x2f00000,0x5100000);
  x022_actor_wait_move(0x20);
  x022_actor_set_anim(0x20,1);
  x022_actor_turn_toward(0x20,0x40);
  x022_wait(10);
  x022_actor_set_anim(0x20,3);
  x022_actor_wait_anim(0x20);
  x022_say(0x20,0x80);
  x022_wait(0x14);
  x022_actor_run_script(0x42,0x6062c94);
  x022_actor_run_script(0x14,0x6062c94);
  x022_actor_run_script(0x3d,0x6062c94);
  x022_actor_run_script(0x15,0x6062c94);
  x022_actor_run_script(0x1d,0x6062c94);
  x022_actor_run_script(0x40,0x6062c94);
  x022_actor_run_script(0x1b,0x6062c94);
  x022_actor_run_script(7,0x6062c94);
  x022_actor_turn_to(0x40,-0x5000);
  x022_wait(10);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  x022_wait(10);
  x022_actor_boing(0x20,1);
  x022_actor_wait_script(0x20);
  x022_wait(10);
  x022_say(0x20,0x80);
  iVar3 = x002_flag_test(0x81b);
  if (iVar3 == 0) {
    x022_actor_set_pos(0x41,0x4700000,0x4f00000);
    (*(volatile u32 *)0x06023B04) = 0x9ab;
    x022_say(0x41,0x80);
    x022_actor_balloon(0x1b,0);
    x022_actor_balloon(7,0);
    x022_wait(10);
    x022_actor_balloon(0x1b,0);
    x022_actor_balloon(7,0);
    x022_actor_balloon(0x42,0);
    x022_actor_balloon(0x14,0);
    x022_actor_balloon(0x3d,0);
    x022_actor_balloon(0x15,0);
    x022_actor_balloon(0x1d,0);
    x022_actor_balloon(0x40,0);
    x022_wait(10);
    x022_actor_run_script_tgt(7,0x10041,0x6062fa0);
    x022_actor_run_script_tgt(0x1b,0x10041,0x6062fa0);
    x022_wait(10);
    x022_actor_run_script_tgt(0x14,0x10041,0x6062fa0);
    x022_actor_run_script_tgt(0x15,0x10041,0x6062fa0);
    x022_actor_run_script_tgt(0x3d,0x10041,0x6062fa0);
    x022_wait(10);
    x022_actor_run_script_tgt(0x42,0x10041,0x6062fa0);
    x022_actor_run_script_tgt(0x1d,0x10041,0x6062fa0);
    x022_actor_run_script_tgt(0x20,0x10041,0x6062fa0);
    x022_actor_run_script_tgt(0x40,0x10041,0x6062fa0);
    x022_actor_set_anim(7,2);
    x022_actor_walk_to(7,0x2f00000,0x4f00000);
    x022_actor_wait_move(7);
    x022_actor_set_anim(7,2);
    x022_actor_walk_to(7,0x2f00000,0x4d00000);
    x022_actor_wait_move(7);
    x022_actor_set_anim(7,1);
    x022_actor_set_speed(0x41,0x30000,0x10000);
    x022_actor_set_anim(0x41,2);
    x022_actor_walk_to(0x41,0x3100000,0x4f00000);
    x022_actor_wait_move(0x41);
    x022_actor_set_anim(0x41,1);
    x022_wait(0x1e);
    x022_actor_set_anim(0x41,3);
    x022_actor_wait_anim(0x41);
    x022_wait(10);
    x022_say_keep(0x41,0x80);
    x022_wait(10);
    x022_actor_set_anim(0x41,4);
    x022_actor_wait_anim(0x41);
    x022_wait(10);
    x022_say_keep(0x41,0x80);
    x022_wait(0x14);
    x022_actor_turn_toward(0x41,0x40);
    x022_wait(0x14);
    x022_actor_set_anim(0x41,5);
    x022_wait(0x28);
    x022_say(0x41,0x200);
    x022_wait(0x1e);
    x022_actor_run_script(0x14,0x6062c94);
    x022_actor_run_script(0x3d,0x6062c94);
    x022_actor_run_script(0x15,0x6062c94);
    x022_actor_run_script(0x1d,0x6062c94);
    x022_actor_run_script(0x20,0x6062c94);
    x022_actor_run_script(0x1b,0x6062c94);
    x022_actor_run_script(7,0x6062c94);
    x022_actor_run_script(0x40,0x6062c94);
    x022_actor_run_script(0x42,0x6062c94);
    x022_actor_set_anim(0x40,3);
    x022_actor_wait_anim(0x40);
    x022_wait(0x1e);
    x022_actor_set_anim(0x41,6);
    x022_wait(0x28);
    x022_actor_turn_toward(0x40,0x14);
    x022_wait(10);
    x022_actor_turn_toward(0x41,0x14);
    x022_wait(0x14);
  }
  x022_actor_balloon(7,5);
  x022_wait(0x14);
  x022_actors_face_each_other(0x20,7);
  x022_wait(0x14);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_actor_set_anim(0x20,3);
  x022_actor_wait_anim(0x20);
  x022_actor_turn_toward(7,0x14);
  x022_wait(0x14);
  (*(volatile u32 *)0x06023B04) = 0x9af;
  x022_say_keep(7,0x80);
  x022_actor_run_script_tgt(0x14,0x1001f,0x6062fa0);
  iVar3 = x022_ask_yes_no(0x14,0);
  if (iVar3 == 0) {
    x022_wait(10);
    x022_actor_set_anim(7,3);
    x022_actor_wait_anim(7);
    x022_say(7,0x80);
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9b1;
    x022_say(7,0x80);
    x022_wait(0x14);
    x022_actor_set_anim(0x14,3);
    x022_actor_wait_anim(0x14);
  }
  x022_actor_run_script(0x14,0x6062c94);
  x022_wait(10);
  x022_actor_set_anim(0x40,2);
  x022_actor_walk_to(0x40,0x2f00000,0x5300000);
  x022_actor_wait_move(0x40);
  x022_actor_set_anim(0x40,1);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  (*(volatile u32 *)0x06023B04) = 0x9b2;
  x022_say_face(0x40,0x80,0x1f);
  x022_wait(10);
  x022_actors_face_each_other(0x14,0x15);
  x022_wait(0x14);
  x022_actor_set_anim(0x14,3);
  x022_actor_set_anim(0x15,3);
  x022_actor_wait_anim(0x15);
  x022_actor_boing(0x42,1);
  x022_actor_wait_script(0x42);
  x022_wait(10);
  x022_actor_turn_toward(0x42,0x14);
  x022_wait(10);
  x022_actor_balloon(0x42,8);
  x022_wait(0x14);
  x022_actor_set_anim(0x42,3);
  x022_actor_wait_anim(0x42);
  x022_wait(10);
  x022_say(0x42,0x80);
  x022_actor_boing(0x1b,1);
  x022_actor_wait_script(0x1b);
  x022_wait(10);
  x022_actor_turn_toward(0x1b,0x14);
  x022_wait(10);
  x022_actor_set_anim(0x1b,3);
  x022_actor_wait_anim(0x1b);
  x022_say(0x1b,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x3d,0x1b);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x1b,0x3d);
  x022_wait(0x14);
  x022_actor_set_anim(0x1b,3);
  x022_actor_wait_anim(0x1b);
  x022_wait(10);
  x022_actor_turn_toward(0x1b,0x14);
  x022_wait(0x14);
  x022_actor_set_anim(0x1b,3);
  x022_actor_wait_anim(0x1b);
  x022_wait(0x14);
  x022_actor_turn_toward(0x1b,0x40);
  x022_wait(10);
  x022_actor_set_anim(0x1b,3);
  x022_actor_wait_anim(0x1b);
  x022_wait(10);
  x022_actor_run_script_tgt(0x14,0x1001b,0x6062fa0);
  x022_actor_run_script_tgt(0x15,0x1001b,0x6062fa0);
  x022_actor_run_script_tgt(0x3d,0x1001b,0x6062fa0);
  x022_actor_run_script_tgt(0x1d,0x1001b,0x6062fa0);
  x022_actor_run_script_tgt(0x20,0x1001b,0x6062fa0);
  x022_actor_run_script_tgt(0x40,0x1001b,0x6062fa0);
  iVar3 = x002_flag_test(0x81b);
  if (iVar3 == 0) {
    x022_actor_run_script_tgt(0x41,0x1001b,0x6062fa0);
  }
  x022_actor_run_script_tgt(7,0x1001b,0x6062fa0);
  x022_actor_run_script_tgt(0x42,0x1001b,0x6062fa0);
  x022_actor_turn_to(0x1b,0x4000);
  iVar3 = x022_actor_get(0x1b);
  *(undefined1 *)(iVar3 + 0x5d) = 0;
  x022_actor_set_speed(0x1b,0xc0000,0x10000);
  x022_actor_run_script(0x1b,0x60628bc);
  x022_actor_wait_script(0x1b);
  x022_wait(100);
  x022_actor_run_script(0x14,0x6062c94);
  x022_actor_run_script(0x15,0x6062c94);
  x022_actor_run_script(0x3d,0x6062c94);
  x022_actor_run_script(0x1d,0x6062c94);
  x022_actor_run_script(0x20,0x6062c94);
  x022_actor_run_script(0x40,0x6062c94);
  iVar3 = x002_flag_test(0x81b);
  if (iVar3 == 0) {
    x022_actor_run_script(0x41,0x6062c94);
  }
  x022_actor_run_script(7,0x6062c94);
  x022_actor_run_script(0x42,0x6062c94);
  x022_actor_turn_to(0x42,-0x4000);
  x022_actor_set_speed(0x42,0x30000,0x10000);
  x022_wait(0x14);
  x022_actor_set_anim(0x42,2);
  x022_actor_walk_to(0x42,0x900000,0x5100000);
  x022_wait(0x1e);
  x022_actor_turn_to(0x40,-0x4000);
  x022_actor_turn_to(7,-0x4000);
  x022_actor_turn_to(0x20,-0x4000);
  iVar3 = x002_flag_test(0x81b);
  if (iVar3 == 0) {
    x022_actor_turn_to(0x41,-0x4000);
  }
  x022_wait(0x14);
  x022_actor_run_script(7,0x6062a18);
  x022_wait(10);
  x022_actor_run_script(0x20,0x606299c);
  x022_wait(10);
  iVar3 = x002_flag_test(0x81b);
  if (iVar3 == 0) {
    x022_actor_run_script(0x41,0x6062a94);
  }
  x022_actor_run_script(0x40,0x6062920);
  x022_actor_run_script_tgt(0x15,0x10020,0x6062fa0);
  x022_actor_run_script_tgt(0x1d,0x10040,0x6062fa0);
  x022_actor_run_script_tgt(0x3d,0x10040,0x6062fa0);
  x022_actor_run_script_tgt(0x14,0x10040,0x6062fa0);
  while( true ) {
    iVar3 = x022_actor_get(0x40);
    bVar1 = (int)0x1cfffff < *(int *)(iVar3 + 0xc);
    if (!bVar1) break;
    s1st_wait_frames((uint)bVar1);
  }
  x022_actor_run_script(0x15,0x6062c94);
  x022_actor_run_script(0x1d,0x6062c94);
  x022_actor_run_script(0x3d,0x6062c94);
  x022_actor_run_script(0x14,0x6062c94);
  x022_wait(0x1e);
  x022_actor_boing(0x15,1);
  x022_actor_wait_script(0x15);
  x022_wait(10);
  x022_actor_turn_toward(0x15,0x14);
  x022_wait(0x14);
  x022_say(0x15,0x80);
  x002_prefetch_exit(2);
  x022_wait(10);
  x022_actor_turn_toward(0x14,0x15);
  x022_wait(10);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_wait(0x14);
  x022_actor_turn_to(0x14,0x4000);
  x022_actor_turn_to(0x15,0x4000);
  x022_actor_turn_to(0x3d,0x4000);
  x022_actor_turn_to(0x1d,0x4000);
  x022_actor_set_speed(0x14,0x30000,0x10000);
  x022_actor_set_speed(0x3d,0x30000,0x10000);
  x022_actor_set_speed(0x15,0x30000,0x10000);
  x022_actor_set_speed(0x1d,0x30000,0x10000);
  x022_actor_run_script(0x14,0x6062b10);
  x022_actor_run_script(0x3d,0x6062b10);
  x022_actor_run_script(0x15,0x6062b10);
  x022_actor_run_script(0x1d,0x6062b10);
  s1st_sound_cmd(0xf0);
  (*(volatile u32 *)0x06023AF4) = 0x3c;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0x3c);
  s1st_fade_wait();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
  x002_cutscene_end();
  return;
}

ORIG(0x0605FE54) int f_0605FE54(int param_1,int param_2)
{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar1 = x002_get_unit_record(param_1);
  iVar2 = 0;
  iVar3 = iVar1;
  do {
    if (*(short *)(iVar3 + 0x30) == param_2) {
      return iVar2;
    }
    iVar2 = iVar2 + 1;
    iVar3 = iVar3 + 2;
  } while (iVar2 < 4);
  iVar3 = 0;
  do {
    if (*(short *)(iVar1 + 0x2c) == param_2) {
      return iVar3 + 4;
    }
    iVar3 = iVar3 + 1;
    iVar1 = iVar1 + 2;
  } while (iVar3 < 2);
  return -1;
}

ORIG(0x0605FEA4) void f_0605FEA4(void)
{
  int iVar1;
  
  (*(volatile s16 *)0x06062C44) = (*(volatile s16 *)0x06062C44) + 1;
  x006_light_set_vector
            ((int)*(short *)((*(volatile u32 *)0x06063EC4) + MAPHDR_S12(0x48)) << 0x10,
             (int)*(short *)((*(volatile u32 *)0x06063EC4) + MAPHDR_S12(0x46)) << 0x10,(*(volatile s32 *)0x06062C4C));
  (*(volatile s32 *)0x06062C4C) = (*(volatile s32 *)0x06062C4C) + (*(volatile s32 *)0x060625B8);
  iVar1 = (*(volatile s32 *)0x06062C48) + 0x2666;
  if ((int)0x1ffffff < (*(volatile s32 *)0x06062C4C)) {
    iVar1 = (*(volatile s32 *)0x06062C48) + -0x3ffd99a;
  }
  (*(volatile s32 *)0x06062C48) = iVar1;
  if ((int)0x75300000 < (*(volatile s32 *)0x06062C48)) {
    (*(volatile s32 *)0x06062C48) = 0;
  }
  if ((int)0x75300000 < (*(volatile s32 *)0x06062C4C)) {
    (*(volatile s32 *)0x06062C4C) = 0;
  }
  return;
}

ORIG(0x0605FF44) void f_0605FF44(void)
{
  int iVar1;
  
  (*(char *volatile *)0x06063EC4) = (char *)*(*(u32 *volatile *)0x00290000);
  if ((((int)*(*(char *volatile *)0x06063EC4) & 2U) == 0) || (((int)*(*(char *volatile *)0x06063EC4) & 0x80U) != 0)) {
    (*(volatile u32 *)0x06063EC0) = 0x29210c;
    (*(volatile u16 *)0x06063CB0) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)0x06063EC0) = 0x60a000c;
    (*(volatile u16 *)0x06063CB0) = (*(volatile s16 *)0x060A0008);
  }
  f_0606147C();
  f_060614FC(0x6062ba4);
  x006_set_hooks(0x6062c50);
  iVar1 = x005_obj_alloc();
  (*(volatile u32 *)0x06064110) = iVar1;
  if (iVar1 == 0) {
    s1st_debug_print(0x605ff2c,0x18,0x18);
  }
  else {
    *(undefined4 *)(iVar1 + 0x58) = 0;
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = (*(volatile u32 *)0x06064110);
    *(dword *)((*(volatile u32 *)0x06064110) + 0xc) = 0xd00000;
    *(dword *)(iVar1 + 0x10) = 0x400000;
    *(dword *)(iVar1 + 0x14) = 0x6ce0000;
    *(dword *)(iVar1 + 0x3c) = 0x80000000;
    *(dword *)(iVar1 + 0x40) = 0x80000000;
    *(dword *)(iVar1 + 0x3c) = 0x80000000;
    *(undefined4 *)(iVar1 + 0x28) = 0;
    *(undefined4 *)(iVar1 + 0x2c) = 0;
    *(undefined4 *)(iVar1 + 0x30) = 0;
    *(dword *)(iVar1 + 0x1c) = 0x10000;
    *(dword *)(iVar1 + 0x20) = 0x10000;
    *(dword *)(iVar1 + 0x24) = 0x10000;
    x005_obj_set_script(iVar1,0x6062c94);
  }
  iVar1 = x005_obj_alloc();
  (*(volatile u32 *)0x060640D0) = iVar1;
  if (iVar1 == 0) {
    s1st_debug_print(0x605ff2c,0x18,0x18);
  }
  else {
    *(undefined4 *)(iVar1 + 0x58) = 0;
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = (*(volatile u32 *)0x060640D0);
    *(undefined4 *)((*(volatile u32 *)0x060640D0) + 0xc) = 0;
    *(undefined4 *)(iVar1 + 0x10) = 0;
    *(undefined4 *)(iVar1 + 0x14) = 0;
    *(dword *)(iVar1 + 0x3c) = 0x80000000;
    *(dword *)(iVar1 + 0x40) = 0x80000000;
    *(dword *)(iVar1 + 0x3c) = 0x80000000;
    *(undefined4 *)(iVar1 + 0x28) = 0;
    *(undefined4 *)(iVar1 + 0x2c) = 0;
    *(undefined4 *)(iVar1 + 0x30) = 0;
    *(dword *)(iVar1 + 0x1c) = 0x10000;
    *(dword *)(iVar1 + 0x20) = 0x10000;
    *(dword *)(iVar1 + 0x24) = 0x10000;
    x005_obj_set_script(iVar1,0x6062c94);
  }
  x006_set_rect(1,-0x88,-1000,0x569,3000);
  f_06061648(1,0xffffff78,0xfffffc18,0x569,3000);
  s1st_DEC0(1);
  return;
}

ORIG(0x060607EC) int f_060607EC(void)
{
  u32 pipe_frame[18];   /* the stack locals at Ghidra's offsets */
  short sVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  short *psVar5;
  dword dVar6;
  dword a0;
  int iVar7;
  
  iVar2 = x006_4851C();
  ((dword *)((u8 *)pipe_frame + 0xC))[0] = 0x10000;
  ((dword *)((u8 *)pipe_frame + 0xC))[1] = 0x10000;
  ((dword *)((u8 *)pipe_frame + 0xC))[2] = 0x10000;
  (*(undefined2 *)((u8 *)pipe_frame + 0x18)) = 0;
  (*(undefined2 *)((u8 *)pipe_frame + 0x1A)) = 0;
  (*(undefined2 *)((u8 *)pipe_frame + 0x1C)) = 0;
  iVar7 = 0;
  a0 = 0x2beee0;
  dVar6 = 0x2be7d8;
  psVar5 = (short *)0x2bfa98;
  do {
    if (-1 < *psVar5) {
      (*(int *)((u8 *)pipe_frame + 0x0)) = (int)psVar5[1] << 0x10;
      (*(int *)((u8 *)pipe_frame + 0x4)) = (int)psVar5[2] << 0x10;
      (*(int *)((u8 *)pipe_frame + 0x8)) = (int)psVar5[3] << 0x10;
      iVar2 = x002_flag_test(0x282);
      if ((iVar2 == 0) || ((*(int *)((u8 *)pipe_frame + 0x0)) <= (*(volatile s32 *)0x06062C7C))) {
        s1st_CC60(0x60640a0);
        iVar3 = s1st_C91C((int)&(*(int *)((u8 *)pipe_frame + 0x0)),0x500000);
        iVar4 = x006_stream_busy();
        iVar2 = 0;
        if (iVar4 != 0) {
          iVar2 = (int)psVar5[3];
          if (iVar2 < 0) {
            iVar2 = iVar2 + 0x1f;
          }
          iVar4 = (int)psVar5[1];
          if (iVar4 < 0) {
            iVar4 = iVar4 + 0x1f;
          }
          iVar2 = x006_map_get_block((s16)((int)(short)(iVar4 >> 5)),(int)(short)(iVar2 >> 5));
          if (iVar2 == 0) goto LAB_0606091e;
          *(undefined2 *)(dVar6 + 8) = *(undefined2 *)(iVar2 + 8);
          *(undefined2 *)(dVar6 + 4) = *(undefined2 *)(iVar2 + 4);
          *(undefined2 *)(dVar6 + 2) = *(undefined2 *)(iVar2 + 2);
        }
        sVar1 = psVar5[1];
        if (((((*(volatile s16 *)0x06063CAC) <= sVar1) && (sVar1 < (short)0x5dd)) &&
            ((iVar2 = x002_flag_test(0x282), iVar2 == 0 || (psVar5[1] <= (*(volatile s16 *)0x06063CAE))))) &&
           ((-1 < iVar3 && (*(short *)(dVar6 + 2) != 0xff)))) {
          f_06060370(&(*(int *)((u8 *)pipe_frame + 0x0)),((dword *)((u8 *)pipe_frame + 0xC)),&(*(undefined2 *)((u8 *)pipe_frame + 0x18)));
          iVar2 = s1st_slPutPolygon(a0);
        }
      }
    }
LAB_0606091e:
    a0 = a0 + 0x14;
    dVar6 = dVar6 + 0xc;
    iVar7 = iVar7 + 1;
    psVar5 = psVar5 + 4;
    if (0x95 < iVar7) {
      return iVar2;
    }
  } while( true );
}

ORIG(0x060610E8) void f_060610E8(short *param_1,int param_2)
{
  u32 pipe_frame[18];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  short sVar2;
  undefined4 *puVar3;
  int iVar4;
  dword a0;
  int iVar5;
  
  iVar1 = s1st_slAtan((*(volatile u32 *)0x06023AE8) - (*(volatile u32 *)0x06023AD8),(*(volatile u32 *)0x06023AE0) - (*(volatile u32 *)0x06023AD0));
  s1st_1568A(0);
  s1st_slLookAt(0x6023ae0,0x6023ad0,(int)(*(volatile s16 *)0x06023A1C));
  s1st_15620();
  s1st_FAE8();
  s1st_0A274(0x6064130);
  s1st_15650();
  if (*param_1 != -1) {
    sVar2 = *param_1;
    iVar5 = param_2;
    do {
      if (sVar2 != -3) {
        if (*(char *)((int)param_1 + 3) == '\x01') {
          puVar3 = *(undefined4 **)(iVar5 + 0x34);
          (*(undefined4 *)((u8 *)pipe_frame + 0x0)) = *puVar3;
          (*(undefined4 *)((u8 *)pipe_frame + 0x4)) = puVar3[1];
          (*(undefined4 *)((u8 *)pipe_frame + 0x8)) = puVar3[2];
          (*(undefined2 *)((u8 *)pipe_frame + 0x18)) = *(undefined2 *)(puVar3 + 3);
          (*(short *)((u8 *)pipe_frame + 0x1A)) = *(short *)((int)puVar3 + 0xe);
          (*(undefined2 *)((u8 *)pipe_frame + 0x1C)) = *(undefined2 *)(puVar3 + 4);
          (*(undefined4 *)((u8 *)pipe_frame + 0xC)) = puVar3[5];
          (*(undefined4 *)((u8 *)pipe_frame + 0x10)) = puVar3[6];
          (*(undefined4 *)((u8 *)pipe_frame + 0x14)) = puVar3[7];
        }
        else {
          iVar4 = *(int *)(iVar5 + 0x34);
          (*(undefined4 *)((u8 *)pipe_frame + 0x0)) = *(undefined4 *)(iVar4 + 0xc);
          (*(undefined4 *)((u8 *)pipe_frame + 0x4)) = *(undefined4 *)(iVar4 + 0x10);
          (*(undefined4 *)((u8 *)pipe_frame + 0x8)) = *(undefined4 *)(iVar4 + 0x14);
          (*(undefined2 *)((u8 *)pipe_frame + 0x18)) = *(undefined2 *)(iVar4 + 6);
          (*(short *)((u8 *)pipe_frame + 0x1A)) = *(short *)(iVar4 + 8);
          (*(undefined2 *)((u8 *)pipe_frame + 0x1C)) = *(undefined2 *)(iVar4 + 10);
          (*(undefined4 *)((u8 *)pipe_frame + 0xC)) = *(undefined4 *)(iVar4 + 0x1c);
          (*(undefined4 *)((u8 *)pipe_frame + 0x10)) = *(undefined4 *)(iVar4 + 0x20);
          (*(undefined4 *)((u8 *)pipe_frame + 0x14)) = *(undefined4 *)(iVar4 + 0x24);
        }
        s1st_15620();
        if (*(char *)(iVar5 + 2) == -1) {
          a0 = 0x60640a0;
        }
        else {
          a0 = param_2 + *(char *)(iVar5 + 2) * 0x38 + 4;
        }
        s1st_CC60(a0);
        if (*(char *)(iVar5 + 3) != '\0') {
          (*(short *)((u8 *)pipe_frame + 0x1A)) = (*(short *)((u8 *)pipe_frame + 0x1A)) + (short)iVar1;
        }
        f_06061414(&(*(undefined4 *)((u8 *)pipe_frame + 0x0)),&(*(undefined2 *)((u8 *)pipe_frame + 0x18)),&(*(undefined4 *)((u8 *)pipe_frame + 0xC)));
        s1st_0A274(iVar5 + 4);
        s1st_15650();
      }
      param_1 = param_1 + 4;
      sVar2 = *param_1;
      iVar5 = iVar5 + 0x38;
    } while (sVar2 != -1);
  }
  return;
}

ORIG(0x06061284) void f_06061284(short *param_1,int param_2)
{
  u32 pipe_frame[20];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar1 = x002_flag_test(0x113);
  if (iVar1 != 1) {
    s1st_15620();
    iVar1 = *(short *)((*(volatile u32 *)0x06063EC4) + 0x10) * 0x20000;
    (*(int *)((u8 *)pipe_frame + 0x18)) = (int)(*(volatile s16 *)0x06064120) << 0x10;
    (*(int *)((u8 *)pipe_frame + 0x1C)) = (int)(*(volatile s16 *)0x06064164) << 0x10;
    (*(int *)((u8 *)pipe_frame + 0x20)) = (int)(*(volatile s16 *)0x06064128) << 0x10;
    (*(int *)((u8 *)pipe_frame + 0x24)) = (int)(*(volatile s16 *)0x0606412A) << 0x10;
    if (*param_1 != -1) {
      do {
        if (-1 < *param_1) {
          s1st_CC60(param_2 + 4);
          if ((*(volatile s8 *)0x06064168) == '\x01') {
            s1st_15620();
            s1st_slCalcPoint(0,0,0,(int)&(*(int *)((u8 *)pipe_frame + 0xC)));
            s1st_CC60(0x6064130);
            s1st_slCalcPoint((*(int *)((u8 *)pipe_frame + 0xC)),(*(int *)((u8 *)pipe_frame + 0x10)),(*(int *)((u8 *)pipe_frame + 0x14)),(int)&(*(int *)((u8 *)pipe_frame + 0xC)));
            s1st_15650();
            if (((((*(int *)((u8 *)pipe_frame + 0xC)) < (*(int *)((u8 *)pipe_frame + 0x18))) || ((*(int *)((u8 *)pipe_frame + 0x14)) < (*(int *)((u8 *)pipe_frame + 0x1C)))) || ((*(int *)((u8 *)pipe_frame + 0x20)) < (*(int *)((u8 *)pipe_frame + 0xC)))) ||
               ((*(int *)((u8 *)pipe_frame + 0x24)) < (*(int *)((u8 *)pipe_frame + 0x14)))) goto LAB_060613dc;
          }
          (*(undefined4 *)((u8 *)pipe_frame + 0x0)) = 0;
          (*(undefined4 *)((u8 *)pipe_frame + 0x4)) = 0;
          (*(undefined4 *)((u8 *)pipe_frame + 0x8)) = 0;
          if (*(char *)((int)param_1 + 3) == '\x01') {
            iVar2 = s1st_C91C((int)&(*(undefined4 *)((u8 *)pipe_frame + 0x0)),iVar1);
            if (-1 < iVar2) {
              iVar2 = *(int *)(*(int *)(param_2 + 0x34) + 0x20);
LAB_060613c2:
              if (iVar2 != 0) {
                if (*param_1 == 0x1a) {
                  s1st_debug_print(0x6061278,10,10);
                }
                s1st_slPutPolygon(iVar2);
              }
            }
          }
          else {
            iVar2 = *(int *)(param_2 + 0x34);
            if (((*(byte *)(iVar2 + 0x5c) & 0xf) == 3) &&
               (iVar3 = s1st_C91C((int)&(*(undefined4 *)((u8 *)pipe_frame + 0x0)),iVar1), -1 < iVar3)) {
              iVar2 = *(int *)(iVar2 + 0x58);
              goto LAB_060613c2;
            }
          }
        }
LAB_060613dc:
        param_1 = param_1 + 4;
        param_2 = param_2 + 0x38;
      } while (*param_1 != -1);
    }
    s1st_15650();
  }
  return;
}

ORIG(0x06062038) void f_06062038(void)
{
  int iVar1;
  int iVar2;
  
  s1st_dsp_job_new(0x11,0x6063878,FN(0x06061FA4),3);
  (*(volatile u32 *)0x060638D0) = s1st_tex_addr(0xf2);
  s1st_dsp_job_chain(0x22,0x60638a0,0);
  (*(volatile u32 *)0x06063C64) = (*(volatile u32 *)0x060638D0);
  (*(volatile u32 *)0x06063C60) = s1st_tex_addr(0xef);
  (*(volatile u32 *)0x06063C68) = s1st_tex_addr(4);
  (*(volatile u32 *)0x06063C6C) = 0x100;
  (*(volatile u32 *)0x06063C70) = 3;
  (*(volatile u32 *)0x06063C74) = 0;
  (*(volatile u32 *)0x06063C7C) = (*(volatile u32 *)0x060638D0);
  (*(volatile u32 *)0x06063C78) = s1st_tex_addr(0xf0);
  (*(volatile u32 *)0x06063C80) = s1st_tex_addr(0xf);
  (*(volatile u32 *)0x06063C80) = (*(volatile u32 *)0x06063C80) + 0x600;
  (*(volatile u32 *)0x06063C84) = 0x100;
  (*(volatile u32 *)0x06063C88) = 3;
  (*(volatile u32 *)0x06063C8C) = 0;
  (*(volatile u32 *)0x06063C94) = (*(volatile u32 *)0x060638D0);
  (*(volatile u32 *)0x06063C90) = s1st_tex_addr(0xf1);
  (*(volatile u32 *)0x06063C98) = s1st_tex_addr(0x83);
  (*(volatile u32 *)0x06063C9C) = 0x100;
  (*(volatile u32 *)0x06063CA0) = 3;
  (*(volatile u32 *)0x06063CA4) = 0;
  iVar2 = 0;
  iVar1 = 0;
  do {
    s1st_dsp_job_chain(0x33,iVar1 + 0x6063c60,0);
    iVar2 = iVar2 + 1;
    iVar1 = iVar1 + 0x18;
  } while (iVar2 < 3);
  f_06061EEC();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605E970(int param_1);

ORIG(0x0605E970) void f_0605E970(int param_1)
{
  int pipe_sh0;
  int iVar1;
  int iVar2;

  
  iVar2 = *(int *)(param_1 + 0x1c);
  *(dword *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) - 0x18000;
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
  *(dword *)(param_1 + 0x28) = *(int *)(param_1 + 0x28) + 0x10000U + (iVar2 - iVar1) * 2;
  iVar2 = s1st_rand16();
  iVar1 = s1st_rand16();
  *(int *)(param_1 + 0x30) = *(int *)(param_1 + 0x30) + (iVar2 - iVar1) * 2;
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_09ADC ((s32 (*)())0x06009ADC)
#define s1st_cos ((s32 (*)())FN1ST(0x060057E0))
#define s1st_sin ((s32 (*)())FN1ST(0x06005804))
#define x006_gouraud_build ((s32 (*)())0x06043D84)
void f_060603D8(void);
void f_060606AC(void);
void f_06060990(void);

ORIG(0x060603D8) void f_060603D8(void)
{
  u32 pipe_frame[19];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  char *pcVar3;
  short sVar4;
  int *piVar5;
  ushort *puVar6;
  int *piVar7;
  int *piVar8;
  short *psVar9;
  
  f_06060990();
  (*(int *)((u8 *)pipe_frame + 0x20)) = *(short *)((*(volatile u32 *)0x06063EC4) + 0x10) * 0x20000;
  iVar1 = s1st_slAtan((*(volatile u32 *)0x06023AE8) - (*(volatile u32 *)0x06023AD8),(*(volatile u32 *)0x06023AE0) - (*(volatile u32 *)0x06023AD0));
  (*(int *)((u8 *)pipe_frame + 0x1C)) = (int)(short)iVar1;
  iVar1 = 0;
  pcVar3 = ((char *)((u8 *)pipe_frame + 0x14));
  sVar4 = 0;
  do {
    if ((ushort)((sVar4 - (short)(*(int *)((u8 *)pipe_frame + 0x1C))) + 0x4cccU) < 0x9999) {
      *pcVar3 = '\x01';
    }
    else {
      *pcVar3 = '\0';
    }
    sVar4 = sVar4 + 0x2000;
    iVar1 = iVar1 + 1;
    pcVar3 = pcVar3 + 1;
  } while (iVar1 < 8);
  s1st_15620();
  s1st_09ADC((int)*(short *)((*(volatile u32 *)0x06063EC4) + 0x30));
  piVar5 = (*(volatile u32 *)0x06063EC0);
  if ((*(volatile u32 *)0x06063EC0) < 0x6000000) {
    piVar5 = (int *)((uint)(*(volatile u32 *)0x06063EC0) | 0x20000000);
  }
  (*(int *)((u8 *)pipe_frame + 0x24)) = (*(volatile s16 *)0x06064120) * -0x10000;
  (*(int *)((u8 *)pipe_frame + 0x28)) = (*(volatile s16 *)0x06064164) * -0x10000;
  (*(int *)((u8 *)pipe_frame + 0x2C)) = (*(volatile s16 *)0x06064128) * -0x10000;
  (*(int *)((u8 *)pipe_frame + 0x30)) = (*(volatile s16 *)0x0606412A) * -0x10000;
  iVar1 = (int)(*(volatile s16 *)0x06063CB0);
  if (iVar1 != 0) {
    (*(undefined2 * *)((u8 *)pipe_frame + 0x34)) = &(*(undefined2 *)((u8 *)pipe_frame + 0xC));
    (*(short * *)((u8 *)pipe_frame + 0x38)) = &(*(short *)((u8 *)pipe_frame + 0xE));
    puVar6 = (ushort *)((int)piVar5 + 0x3a);
    (*(undefined2 * *)((u8 *)pipe_frame + 0x3C)) = (undefined2 *)((int)piVar5 + 0x2a);
    (*(int * *)((u8 *)pipe_frame + 0x40)) = piVar5 + 10;
    (*(undefined2 * *)((u8 *)pipe_frame + 0x44)) = (undefined2 *)((int)piVar5 + 0x26);
    psVar9 = (short *)((int)piVar5 + 0x22);
    piVar8 = piVar5 + 9;
    piVar7 = piVar5 + 8;
    do {
      (*(int *)((u8 *)pipe_frame + 0x0)) = (int)*(short *)piVar7 << 0x10;
      (*(int *)((u8 *)pipe_frame + 0x4)) = (int)*psVar9 << 0x10;
      (*(int *)((u8 *)pipe_frame + 0x8)) = (int)*(short *)piVar8 << 0x10;
      iVar2 = x002_flag_test(0x282);
      if ((((iVar2 == 0) || ((*(int *)((u8 *)pipe_frame + 0x0)) <= (*(volatile s32 *)0x06062C7C))) && (0 < *piVar5)) &&
         (((*(volatile s8 *)0x06064168) != '\x01' ||
          ((((*(int *)((u8 *)pipe_frame + 0x0)) <= (*(int *)((u8 *)pipe_frame + 0x24)) && ((*(int *)((u8 *)pipe_frame + 0x8)) <= (*(int *)((u8 *)pipe_frame + 0x28)))) &&
           (((*(int *)((u8 *)pipe_frame + 0x2C)) <= (*(int *)((u8 *)pipe_frame + 0x0)) && ((*(int *)((u8 *)pipe_frame + 0x30)) <= (*(int *)((u8 *)pipe_frame + 0x8)))))))))) {
        *(*(undefined2 * *)((u8 *)pipe_frame + 0x34)) = *(*(undefined2 * *)((u8 *)pipe_frame + 0x44));
        *(*(short * *)((u8 *)pipe_frame + 0x38)) = *(short *)(*(int * *)((u8 *)pipe_frame + 0x40));
        (*(undefined2 *)((u8 *)pipe_frame + 0x10)) = *(*(undefined2 * *)((u8 *)pipe_frame + 0x3C));
        iVar2 = x002_flag_test(0x282);
        if ((iVar2 == 0) || ((*(int *)((u8 *)pipe_frame + 0x0)) <= (*(volatile s32 *)0x06062C7C))) {
          s1st_CC60(0x60640a0);
          s1st_09ADC((int)*(short *)((*(volatile u32 *)0x06063EC4) + 0x30));
          iVar2 = s1st_C91C((int)&(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x20)));
          if (-1 < iVar2) {
            if ((*puVar6 & 8) != 0) {
              *(*(short * *)((u8 *)pipe_frame + 0x38)) = *(*(short * *)((u8 *)pipe_frame + 0x38)) + (short)(*(int *)((u8 *)pipe_frame + 0x1C));
            }
            (*(int *)((u8 *)pipe_frame + 0x48)) = iVar2;
            f_06060370(&(*(int *)((u8 *)pipe_frame + 0x0)),piVar5 + 0xb,(*(undefined2 * *)((u8 *)pipe_frame + 0x34)));
            iVar2 = (*(int *)((u8 *)pipe_frame + 0x48)) >> 0x17;
            if (7 < iVar2) {
              iVar2 = 7;
            }
            if ((((int)(short)*puVar6 & 0x10U) == 0) || (((char *)((u8 *)pipe_frame + 0x14))[(int)(short)*puVar6 & 7] != '\0'))
            {
              s1st_slPutPolygon(piVar5[iVar2]);
            }
          }
        }
      }
      iVar1 = iVar1 + -1;
      puVar6 = puVar6 + 0x1e;
      psVar9 = psVar9 + 0x1e;
      piVar8 = piVar8 + 0xf;
      piVar7 = piVar7 + 0xf;
      (*(undefined2 * *)((u8 *)pipe_frame + 0x3C)) = (*(undefined2 * *)((u8 *)pipe_frame + 0x3C)) + 0x1e;
      piVar5 = piVar5 + 0xf;
      (*(int * *)((u8 *)pipe_frame + 0x40)) = (*(int * *)((u8 *)pipe_frame + 0x40)) + 0xf;
      (*(undefined2 * *)((u8 *)pipe_frame + 0x44)) = (*(undefined2 * *)((u8 *)pipe_frame + 0x44)) + 0x1e;
    } while (iVar1 != 0);
  }
  s1st_15650();
  return;
}

ORIG(0x060606AC) void f_060606AC(void)
{
  u32 pipe_frame[21];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  short *psVar3;
  short *psVar4;
  dword a0;
  
  f_06060990();
  iVar1 = x002_flag_test(0x111);
  if (iVar1 == 1) {
    x006_gouraud_build();
  }
  ((dword *)((u8 *)pipe_frame + 0xC))[0] = 0x10000;
  ((dword *)((u8 *)pipe_frame + 0xC))[1] = 0x10000;
  ((dword *)((u8 *)pipe_frame + 0xC))[2] = 0x10000;
  (*(undefined2 *)((u8 *)pipe_frame + 0x18)) = 0;
  (*(undefined2 *)((u8 *)pipe_frame + 0x1A)) = 0;
  (*(undefined2 *)((u8 *)pipe_frame + 0x1C)) = 0;
  iVar1 = 0;
  a0 = X006_WIN_MODELS;
  psVar4 = (short *)X006_WIN_PLACES;
  do {
    if (-1 < *psVar4) {
      psVar3 = psVar4 + 1;
      ((int *)((u8 *)pipe_frame + 0x0))[0] = (int)*psVar3 << 0x10;
      (*(int *)((u8 *)pipe_frame + 0x24)) = (int)psVar4[2] << 0x10;
      ((int *)((u8 *)pipe_frame + 0x0))[2] = (int)psVar4[3] << 0x10;
      ((int *)((u8 *)pipe_frame + 0x0))[1] = 0;
      (*(int *)((u8 *)pipe_frame + 0x20)) = ((int *)((u8 *)pipe_frame + 0x0))[0];
      (*(int *)((u8 *)pipe_frame + 0x28)) = ((int *)((u8 *)pipe_frame + 0x0))[2];
      iVar2 = x002_flag_test(0x282);
      if ((iVar2 == 0) || (((int *)((u8 *)pipe_frame + 0x0))[0] <= (*(volatile s32 *)0x06062C7C))) {
        s1st_CC60(0x60640a0);
        if ((((*(volatile s16 *)0x06063CAC) <= *psVar3) && (*psVar3 < (short)0x5dd)) &&
           (((iVar2 = x002_flag_test(0x282), iVar2 == 0 || (*psVar3 <= (*(volatile s16 *)0x06063CAE))) &&
            (iVar2 = s1st_C91C((int)&(*(int *)((u8 *)pipe_frame + 0x20)),0xb40000), -1 < iVar2)))) {
          f_06060370(((int *)((u8 *)pipe_frame + 0x0)),((dword *)((u8 *)pipe_frame + 0xC)),&(*(undefined2 *)((u8 *)pipe_frame + 0x18)));
          s1st_slPutPolygon(a0);
        }
      }
    }
    a0 = a0 + 0x14;
    iVar1 = iVar1 + 1;
    psVar4 = psVar4 + 5;
  } while (iVar1 < X006_N);
  return;
}

ORIG(0x06060990) void f_06060990(void)
{
  int iVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  int iVar8;
  
  s1st_15620();
  s1st_1568A(0);
  s1st_slLookAt(0x6023ae0,0x6023ad0,(int)(*(volatile s16 *)0x06023A1C));
  iVar1 = s1st_sin((int)(*(volatile s16 *)0x06062C7A));
  iVar1 = s1st_slMulFX(iVar1,0x18000);
  iVar5 = *(int *)((*(volatile u32 *)0x060640D0) + 0x14);
  iVar2 = s1st_sin((int)(*(volatile s16 *)0x06062C78));
  iVar2 = s1st_slMulFX(iVar2,0x19999);
  iVar8 = *(int *)((*(volatile u32 *)0x060640D0) + 0x10);
  iVar3 = s1st_cos((int)(*(volatile s16 *)0x06062C78));
  iVar3 = s1st_slMulFX(iVar3,0x18000);
  s1st_slTranslate(*(int *)((*(volatile u32 *)0x060640D0) + 0xc) + iVar3,iVar8 + iVar2,iVar1 - iVar5);
  s1st_0A274(0x60640a0);
  s1st_15650();
  uVar4 = s1st_rand16();
  (*(volatile s16 *)0x06062C78) = (*(volatile s16 *)0x06062C78) + ((int)uVar4 % 3 * 0x10000) / 360;
  uVar4 = s1st_rand16();
  (*(volatile s16 *)0x06062C7A) = (*(volatile s16 *)0x06062C7A) + ((int)uVar4 % 3 * 0x10000) / 360;
  (*(volatile s16 *)0x06062C80) = (*(volatile s16 *)0x06062C80) + 0xda;
}

