/* X1KUNIEI.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x002_scenario ((s32 (*)())0x0602A3E4)
#define x005_camera_shake ((s32 (*)())0x0603CAB0)
#define x006_invalidate_stream ((s32 (*)())0x06043DC0)
#define x006_rebuild_blocks ((s32 (*)())0x06043DB4)
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define x022_caminfo_track_off ((s32 (*)())0x0607030C)
#define f_0605F740 ((s32 (*)())FN(0x0605F740))
#define f_060607EC ((s32 (*)())FN(0x060607EC))
#define f_06060DC0 ((s32 (*)())FN(0x06060DC0))
#define f_0606102C ((s32 (*)())FN(0x0606102C))
undefined4 f_0605E06C(void);
void f_0605E224(void);
void f_0605E9AC(void);
void f_0605ECFC(void);
void f_0605EE60(void);
void f_0605F02C(void);
void f_0605F1FC(void);
void f_0605F62C(void);
void f_0605F774(void);

ORIG(0x0605E06C) undefined4 f_0605E06C(void)
{
  short sVar1;
  int iVar2;
  code *pcVar3;
  
  x006_invalidate_stream();
  x006_rebuild_blocks();
  s1st_wait_frames(0x1e);
  sVar1 = *(short *)((*(volatile u32 *)0x0602A054) + 0x12);
  if (sVar1 == 1) {
    f_0605E9AC();
  }
  else if (sVar1 == 5) {
    f_0605E224();
  }
  else if (sVar1 == 6) {
    f_0605ECFC();
    iVar2 = x002_flag_test(0xc26);
    if (iVar2 == 0) {
      iVar2 = x002_flag_test(0xc33);
      if (iVar2 == 0) {
        pcVar3 = (code *)FN(0x0605F02C);
      }
      else {
        pcVar3 = (code *)FN(0x0605EE60);
      }
    }
    else {
      pcVar3 = (code *)FN(0x0605EE60);
    }
    (*pcVar3)();
    f_0605F1FC();
    x002_scenario(3);
    x002_flag_clear(0xcb1);
    x002_flag_clear(0xcb2);
    x002_flag_clear(0xcb4);
    x002_flag_clear(0xcb5);
    x002_flag_clear(0xcb7);
    x002_flag_clear(0xcb8);
    x002_flag_clear(0xcb9);
    x002_flag_clear(0xcba);
    x002_flag_clear(0xcbb);
    x002_flag_clear(0xcf5);
    x002_flag_clear(0xcf6);
    x002_flag_clear(0xcf7);
    x002_flag_clear(0xcf8);
    x002_flag_clear(0xcf9);
    x002_flag_clear(0xc1e);
    x002_flag_clear(0xc21);
    x002_flag_clear(0xc23);
    x002_flag_clear(0xc24);
    x002_flag_clear(0xc25);
    x002_flag_clear(0xc26);
    x002_flag_clear(0xc2b);
    x002_flag_clear(0xc2c);
    x002_flag_clear(0xc2f);
    x002_flag_clear(0xc33);
    x002_flag_clear(0xc34);
    x002_flag_clear(0xc35);
    x002_flag_clear(0xc36);
    x002_flag_clear(0xc37);
    x002_flag_clear(0xc38);
    x002_flag_clear(0xc39);
    x002_flag_clear(0xc3f);
    x002_flag_clear(0xc54);
  }
  return 0;
}

ORIG(0x0605E224) void f_0605E224(void)
{
  word *pwVar1;
  int iVar2;
  int iVar3;
  
  x002_cutscene_begin();
  s1st_sound_cmd(0x21b);
  s1st_wait_frames(3);
  x022_load_char_sprites(0x60612c4,0x23f000);
  s1st_load_wait();
  x022_actors_add(0x6061234);
  iVar2 = x022_actor_get(7);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  iVar2 = x022_actor_get(7);
  iVar3 = x022_actor_get(0x1f);
  *(undefined4 *)(iVar2 + 0x50) = *(undefined4 *)(iVar3 + 0x50);
  iVar2 = x022_actor_get(7);
  *(undefined1 *)(iVar2 + 0x5d) = 1;
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x3f00000,0x5100000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  iVar2 = x022_actor_get(7);
  *(undefined2 *)(iVar2 + 8) = 0;
  iVar2 = 0x14;
  while( true ) {
    (*(volatile u16 *)0x060612DE) = (undefined2)iVar2;
    (*(volatile u16 *)0x060612E4) = (*(volatile u16 *)0x060612DE);
    (*(volatile u16 *)0x060612EA) = (*(volatile u16 *)0x060612DE);
    f_06060DC0(0x60612da);
    if (iVar2 < 4) break;
    iVar2 = iVar2 + -1;
  }
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  pwVar1 = (*(u16 *volatile *)0x0603CA80);
  *(*(u16 *volatile *)0x0603CA80) = 0xf044;
  pwVar1[1] = 0xd82;
  x022_camera_move(0x3e40000,0xffb40000,0x5110000,0);
  iVar2 = f_060607EC(0x4000);
  *(dword *)(iVar2 + 0x10) = 0xc80000;
  iVar2 = f_060607EC(0x4000);
  *(dword *)(iVar2 + 0x40) = 0x80000000;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(0x1e);
  (*(volatile u32 *)0x06023B04) = 0xa22;
  x022_actor_boing(0x20,2);
  x022_actor_wait_script(0x20);
  x022_wait(10);
  x022_say(0x20,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x3d,0x20);
  x022_wait(10);
  x022_actor_set_anim(0x3d,4);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_boing(0x28,2);
  x022_actor_wait_script(0x28);
  x022_actor_turn_toward(0x28,0x3d);
  x022_actor_set_anim(0x28,4);
  x022_say(0x28,0x80);
  x022_wait(10);
  x022_actor_turn_to(0x3d,0x6000);
  x022_wait(10);
  x022_say(0x3d,0x200);
  x022_wait(10);
  x022_actor_set_anim(0x2b,3);
  x022_actor_wait_anim(0x2b);
  x022_wait(0x14);
  x022_say(0x2b,0x80);
  x022_actor_turn_toward(0x20,0x2b);
  x022_actor_set_anim(0x20,3);
  x022_say(0x20,0x80);
  (*(volatile u32 *)0x06023B04) = 0xa28;
  x022_actor_turn_toward(0x2b,0x20);
  x022_actor_turn_toward(0x28,0x20);
  x022_wait(10);
  x022_actor_set_anim(0x2b,3);
  x022_actor_set_anim(0x28,3);
  x022_actor_wait_anim(0x28);
  x022_wait(0x1e);
  x022_actors_face_each_other(0x1f,7);
  x022_wait(0x14);
  x022_actor_set_anim(0x1f,3);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_wait(0xf);
  x022_say(0x1f,0x80);
  x022_wait(10);
  x022_actor_run_script_arg(0x3d,0,0x6061894);
  x022_actor_run_script_arg(0x28,0,0x6061894);
  x022_actor_run_script_arg(0x2b,0,0x6061894);
  x022_actor_run_script_arg(0x1f,0,0x6061894);
  x022_actor_run_script_arg(7,0,0x6061894);
  (*(volatile u32 *)0x060622DC) = x022_actor_get(0x3e);
  (*(volatile u32 *)0x060622D8) = x022_actor_get(0x3f);
  *(undefined1 *)((*(volatile u32 *)0x060622DC) + 0x5d) = 0;
  *(undefined1 *)((*(volatile u32 *)0x060622D8) + 0x5d) = 0;
  x022_camrig_start();
  x022_camrig_bind((*(volatile u32 *)0x060622DC),(*(volatile u32 *)0x060622D8),0);
  x022_camrig_hold();
  s1st_wait_frames(1);
  x022_caminfo_track_off();
  x022_obj_move_frames((*(volatile u32 *)0x060622DC),0x44e0000,0xffdd0000,0x3b90000,0x3c);
  x022_obj_move_frames((*(volatile u32 *)0x060622D8),0x3ef0000,0xff660000,0x57e0000,0x3c);
  x022_obj_wait_move((*(volatile u32 *)0x060622D8));
  x022_wait(0x1e);
  x022_actor_run_script(0x3d,0x6061574);
  x022_actor_run_script(0x28,0x6061574);
  x022_actor_run_script(0x2b,0x6061574);
  x022_actor_run_script(0x1f,0x6061574);
  x022_actor_run_script(7,0x6061574);
  x022_actor_boing(0x28,2);
  x022_actor_wait_script(0x28);
  x022_wait(0x14);
  x022_say(0x28,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x1f,3);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_wait(0x1e);
  x022_actor_boing(0x1f,2);
  x022_actor_wait_script(0x1f);
  x022_wait(0xf);
  x022_say(0x1f,0x80);
  x022_wait(10);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say_keep(0x3d,0x80);
  x022_ask_yes_no(7,0);
  s1st_wait_frames(0x1e);
  s1st_sound_cmd(0x21f);
  x005_camera_shake(0x10000,1);
  x022_wait(0x14);
  x022_actor_balloon(0x3d,0);
  x022_actor_balloon(0x1f,0);
  x022_actor_balloon(7,0);
  x022_actor_balloon(0x28,0);
  x022_actor_balloon(0x2b,0);
  x022_actor_balloon(0x20,0);
  x022_actor_run_script_arg(7,0,0x6061894);
  x022_actor_run_script_arg(0x1f,0,0x6061894);
  x022_actor_run_script_arg(0x28,0,0x6061894);
  x022_actor_run_script_arg(0x2b,0,0x6061894);
  x022_actor_run_script_arg(0x20,0,0x6061894);
  x022_actor_run_script_arg(0x3d,0,0x6061894);
  x022_wait(0x1e);
  x022_actor_run_script(7,0x6061574);
  x022_actor_run_script(0x1f,0x6061574);
  x022_actor_run_script(0x28,0x6061574);
  x022_actor_run_script(0x2b,0x6061574);
  x022_actor_run_script(0x20,0x6061574);
  x022_actor_run_script(0x3d,0x6061574);
  x022_actors_face_each_other(7,0x1f);
  x022_actors_face_each_other(0x28,0x2b);
  x022_wait(0x14);
  x022_actor_run_script_arg(7,0,0x6061894);
  x022_actor_run_script_arg(0x1f,0,0x6061894);
  x022_actor_run_script_arg(0x28,0,0x6061894);
  x022_actor_run_script_arg(0x2b,0,0x6061894);
  x022_actor_run_script_arg(0x20,0,0x6061894);
  x022_actor_run_script_arg(0x3d,0,0x6061894);
  x022_wait(10);
  x022_actor_boing(0x1f,2);
  x022_actor_wait_script(0x1f);
  x022_wait(10);
  x022_say(0x1f,0x80);
  x022_wait(10);
  x022_actor_run_script(7,0x6061574);
  x022_actor_run_script(0x1f,0x6061574);
  x022_actor_run_script(0x28,0x6061574);
  x022_actor_run_script(0x2b,0x6061574);
  x022_actor_run_script(0x20,0x6061574);
  x022_actor_run_script(0x3d,0x6061574);
  x022_actor_boing(0x3d,2);
  x022_actor_wait_script(0x3d);
  x022_wait(10);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_wait(0x1e);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_say(7,0x80);
  x022_wait(0xf);
  x022_actors_face_each_other(0x28,0x2b);
  x022_wait(0x14);
  x022_actor_turn_to(0x28,0);
  x022_actor_turn_to(0x2b,0);
  x022_wait(10);
  x022_actor_set_anim(0x28,3);
  x022_actor_wait_anim(0x28);
  x022_actor_set_anim(0x2b,3);
  x022_actor_wait_anim(0x2b);
  x022_wait(10);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_actor_set_anim(0x1f,3);
  x022_actor_wait_anim(0x1f);
  x022_wait(0xf);
  x022_actor_set_anim(0x3d,3);
  x022_actor_set_anim(0x20,3);
  x022_actor_set_anim(0x28,3);
  x022_actor_set_anim(0x2b,3);
  x022_actor_wait_anim(0x2b);
  x022_wait(0x14);
  x022_actor_set_speed(0x3d,0x40000,0x20000);
  x022_actor_set_speed(0x28,0x40000,0x20000);
  x022_actor_set_speed(0x2b,0x40000,0x20000);
  x022_actor_set_speed(0x1f,0x40000,0x20000);
  x022_actor_set_speed(0x20,0x40000,0x20000);
  x022_actor_run_script(0x3d,0x6061164);
  x022_actor_run_script(0x28,0x6061164);
  x022_actor_run_script(0x2b,0x6061164);
  x022_actor_run_script(0x1f,0x6061164);
  x022_actor_run_script(0x20,0x6061164);
  x022_actor_wait_script(0x20);
  x022_wait(0x14);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x3f00000,0x7d00000);
  x022_wait(0x96);
  (*(volatile u32 *)0x06023AF4) = 0xa0;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xa0);
  s1st_fade_wait();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 5;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E9AC) void f_0605E9AC(void)
{
  word *pwVar1;
  int iVar2;
  int iVar3;
  
  x002_cutscene_begin();
  s1st_sound_cmd(0x21b);
  s1st_wait_frames(3);
  x022_load_char_sprites(0x6061380,0x23f000);
  s1st_load_wait();
  x022_actors_add(0x60612f0);
  iVar2 = x022_actor_get(7);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  iVar2 = x022_actor_get(7);
  iVar3 = x022_actor_get(0x1f);
  *(undefined4 *)(iVar2 + 0x50) = *(undefined4 *)(iVar3 + 0x50);
  iVar2 = x022_actor_get(7);
  *(undefined1 *)(iVar2 + 0x5d) = 1;
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x3f00000,0x5100000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  iVar2 = x022_actor_get(7);
  *(undefined2 *)(iVar2 + 8) = 0;
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  pwVar1 = (*(u16 *volatile *)0x0603CA80);
  *(*(u16 *volatile *)0x0603CA80) = 0xf044;
  pwVar1[1] = 0xd82;
  x022_camera_move(0x3e40000,0xffb40000,0x5110000,0);
  iVar2 = f_060607EC(0x4000);
  *(dword *)(iVar2 + 0x10) = 0xc80000;
  iVar2 = f_060607EC(0x4000);
  *(dword *)(iVar2 + 0x40) = 0x80000000;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(0x1e);
  (*(volatile u32 *)0x06023B04) = 0xa22;
  x022_actor_boing(0x20,2);
  x022_actor_wait_script(0x20);
  x022_wait(10);
  x022_say(0x20,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x3d,0x20);
  x022_wait(10);
  x022_actor_set_anim(0x3d,4);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_boing(0x28,2);
  x022_actor_wait_script(0x28);
  x022_actor_turn_toward(0x28,0x3d);
  x022_actor_set_anim(0x28,4);
  x022_say(0x28,0x80);
  x022_wait(10);
  x022_actor_turn_to(0x3d,0x6000);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x2b,3);
  x022_actor_wait_anim(0x2b);
  x022_wait(0x14);
  x022_say(0x2b,0x80);
  x022_actor_turn_toward(0x20,0x2b);
  x022_actor_set_anim(0x20,3);
  x022_say(0x20,0x80);
  (*(volatile u32 *)0x06023B04) = 0xa30;
  x022_actor_turn_toward(0x2b,0x20);
  x022_actor_turn_toward(0x28,0x20);
  x022_wait(10);
  x022_actor_set_anim(0x2b,3);
  x022_actor_set_anim(0x28,3);
  x022_actor_wait_anim(0x28);
  x022_wait(0x1e);
  x022_actor_turn_toward(0x1f,7);
  x022_wait(10);
  x022_actor_boing(0x1f,2);
  x022_actor_wait_script(0x1f);
  x022_say(0x1f,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x3d,0x1f);
  x022_wait(10);
  x022_actor_set_anim(0x3d,4);
  x022_say(0x3d,0x80);
  x022_wait(5);
  x022_actors_face_each_other(7,0x1f);
  x022_wait(0xf);
  x022_actor_turn_toward(7,0x3d);
  x022_actor_turn_toward(0x1f,0x3d);
  x022_wait(10);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  f_0605F774();
  x002_flag_set(0x147);
  x002_flag_set(0x109);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 999;
  iVar2 = (*(volatile u32 *)0x0602A054);
  *(undefined2 *)((*(volatile u32 *)0x0602A054) + 0x10) = 0x1f;
  *(undefined2 *)(iVar2 + 0x12) = 0;
  x002_cutscene_end();
  return;
}

ORIG(0x0605ECFC) void f_0605ECFC(void)
{
  word *pwVar1;
  int iVar2;
  int iVar3;
  
  x002_cutscene_begin();
  s1st_sound_cmd(0x21b);
  s1st_wait_frames(3);
  x022_load_char_sprites(0x6061428,0x23f000);
  s1st_load_wait();
  x022_actors_add(0x6061398);
  iVar2 = x022_actor_get(7);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  iVar2 = x022_actor_get(7);
  iVar3 = x022_actor_get(0x1f);
  *(undefined4 *)(iVar2 + 0x50) = *(undefined4 *)(iVar3 + 0x50);
  iVar2 = x022_actor_get(7);
  *(undefined1 *)(iVar2 + 0x5d) = 1;
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x3f00000,0x5100000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  iVar2 = x022_actor_get(7);
  *(undefined2 *)(iVar2 + 8) = 0;
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  pwVar1 = (*(u16 *volatile *)0x0603CA80);
  *(*(u16 *volatile *)0x0603CA80) = 0xf044;
  pwVar1[1] = 0xd82;
  x022_camera_move(0x3e40000,0xffb40000,0x5110000,0);
  iVar2 = f_060607EC(0x4000);
  *(dword *)(iVar2 + 0x10) = 0xc80000;
  iVar2 = f_060607EC(0x4000);
  *(dword *)(iVar2 + 0x40) = 0x80000000;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(0x1e);
  return;
}

ORIG(0x0605EE60) void f_0605EE60(void)
{
  (*(volatile u32 *)0x06023B04) = 0xa33;
  x022_actor_balloon(0x3d,0);
  x022_actor_boing(0x3d,2);
  x022_actor_wait_script(0x3d);
  x022_actor_turn_to(0x3d,-0x4000);
  x022_wait(0x1e);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_run_script_arg(7,-0x4000,0x6061894);
  x022_actor_run_script_arg(0x1f,-0x4000,0x6061894);
  x022_actor_run_script_arg(0x2b,-0x4000,0x6061894);
  x022_actor_run_script_arg(0x28,-0x4000,0x6061894);
  x022_actor_run_script_arg(0x20,-0x4000,0x6061894);
  (*(volatile u32 *)0x060622DC) = x022_actor_get(0x3e);
  (*(volatile u32 *)0x060622D8) = x022_actor_get(0x3f);
  *(undefined1 *)((*(volatile u32 *)0x060622DC) + 0x5d) = 0;
  *(undefined1 *)((*(volatile u32 *)0x060622D8) + 0x5d) = 0;
  x022_camrig_start();
  x022_camrig_bind((*(volatile u32 *)0x060622DC),(*(volatile u32 *)0x060622D8),0);
  x022_camrig_hold();
  s1st_wait_frames(1);
  x022_caminfo_track_off();
  x022_wait(0xf);
  x022_obj_move_frames((*(volatile u32 *)0x060622DC),0x4430000,0xff450000,0x31e0000,0x28);
  x022_obj_move_frames((*(volatile u32 *)0x060622D8),0x2380000,0xff560000,0x4650000,0x28);
  x022_obj_wait_move((*(volatile u32 *)0x060622D8));
  x022_wait(0x28);
  x022_actor_run_script(7,0x6061574);
  x022_actor_run_script(0x1f,0x6061574);
  x022_actor_run_script(0x2b,0x6061574);
  x022_actor_run_script(0x28,0x6061574);
  x022_actor_run_script(0x20,0x6061574);
  f_0606102C(0x9c,0xffffffa1,0x4a7);
  x022_wait(0x28);
  x022_say(7,0x80);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_say(0x1f,0x80);
  x022_say(0x3d,0x80);
  f_0605F62C();
  x022_wait(0x3c);
  x022_say(0x3d,0x80);
  return;
}

ORIG(0x0605F02C) void f_0605F02C(void)
{
  (*(volatile u32 *)0x06023B04) = 0xa39;
  x022_actor_balloon(0x3d,0);
  x022_actor_boing(0x3d,2);
  x022_actor_wait_script(0x3d);
  x022_actor_turn_to(0x3d,0x4000);
  x022_wait(0x1e);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_run_script_arg(7,0x4000,0x6061894);
  x022_actor_run_script_arg(0x1f,0x4000,0x6061894);
  x022_actor_run_script_arg(0x2b,0x4000,0x6061894);
  x022_actor_run_script_arg(0x28,0x4000,0x6061894);
  x022_actor_run_script_arg(0x20,0x4000,0x6061894);
  (*(volatile u32 *)0x060622DC) = x022_actor_get(0x3e);
  (*(volatile u32 *)0x060622D8) = x022_actor_get(0x3f);
  *(undefined1 *)((*(volatile u32 *)0x060622DC) + 0x5d) = 0;
  *(undefined1 *)((*(volatile u32 *)0x060622D8) + 0x5d) = 0;
  x022_camrig_start();
  x022_camrig_bind((*(volatile u32 *)0x060622DC),(*(volatile u32 *)0x060622D8),0);
  x022_camrig_hold();
  s1st_wait_frames(1);
  x022_caminfo_track_off();
  x022_wait(0xf);
  x022_obj_move_frames((*(volatile u32 *)0x060622DC),0x3840000,0xff410000,0x2780000,0x28);
  x022_obj_move_frames((*(volatile u32 *)0x060622D8),0x51d0000,0xff5a0000,0x37f0000,0x28);
  x022_obj_wait_move((*(volatile u32 *)0x060622D8));
  x022_wait(0x28);
  x022_actor_run_script(7,0x6061574);
  x022_actor_run_script(0x1f,0x6061574);
  x022_actor_run_script(0x2b,0x6061574);
  x022_actor_run_script(0x28,0x6061574);
  x022_actor_run_script(0x20,0x6061574);
  f_0606102C(0x708,0xffffffa0,0x458);
  x022_wait(0x28);
  x022_say(7,0x80);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_say(0x1f,0x80);
  x022_wait(10);
  x022_say(0x3d,0x80);
  f_0605F62C();
  x022_wait(0x3c);
  x022_say(0x3d,0x80);
  return;
}

ORIG(0x0605F1FC) void f_0605F1FC(void)
{
  f_0605F740();
  x022_actors_face_each_other(0x2b,0x28);
  x022_wait(0x14);
  x022_actor_turn_to(0x2b,0);
  x022_actor_turn_to(0x28,0);
  x022_wait(10);
  x022_actor_boing(0x2b,2);
  x022_actor_wait_script(0x2b);
  (*(volatile u32 *)0x06023B04) = 0xa3f;
  x022_say(0x2b,0x80);
  x022_wait(10);
  x022_actors_face_each_other(7,0x1f);
  x022_wait(0xf);
  x022_actor_turn_to(7,0);
  x022_actor_turn_to(0x1f,0);
  x022_wait(10);
  x022_actor_boing(0x28,2);
  x022_actor_wait_script(0x28);
  x022_wait(0x14);
  x022_say(0x28,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x1f,3);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_wait(0x1e);
  x022_actor_boing(0x1f,2);
  x022_actor_wait_script(0x1f);
  x022_wait(0xf);
  x022_say(0x1f,0x80);
  x022_wait(10);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say_keep(0x3d,0x80);
  x022_ask_yes_no(7,0);
  s1st_wait_frames(0x1e);
  s1st_sound_cmd(0x21f);
  x005_camera_shake(0x10000,1);
  x022_wait(10);
  x022_actor_balloon(0x3d,0);
  x022_actor_balloon(0x1f,0);
  x022_actor_balloon(7,0);
  x022_actor_balloon(0x28,0);
  x022_actor_balloon(0x2b,0);
  x022_actor_balloon(0x20,0);
  x022_actor_run_script_arg(0x3d,0,0x6061894);
  x022_actor_run_script_arg(0x1f,0,0x6061894);
  x022_actor_run_script_arg(7,0,0x6061894);
  x022_actor_run_script_arg(0x28,0,0x6061894);
  x022_actor_run_script_arg(0x2b,0,0x6061894);
  x022_actor_run_script_arg(0x20,0,0x6061894);
  x022_wait(0x1e);
  x022_actor_run_script(7,0x6061574);
  x022_actor_run_script(0x1f,0x6061574);
  x022_actor_run_script(0x28,0x6061574);
  x022_actor_run_script(0x2b,0x6061574);
  x022_actor_run_script(0x20,0x6061574);
  x022_actor_run_script(0x3d,0x6061574);
  x022_actor_turn_toward(7,0x1f);
  x022_actors_face_each_other(0x28,0x2b);
  x022_wait(0x14);
  x022_actor_run_script_arg(7,0,0x6061894);
  x022_actor_run_script_arg(0x1f,0,0x6061894);
  x022_actor_run_script_arg(0x28,0,0x6061894);
  x022_actor_run_script_arg(0x2b,0,0x6061894);
  x022_actor_run_script_arg(0x20,0,0x6061894);
  x022_actor_run_script_arg(0x3d,0,0x6061894);
  x022_wait(10);
  x022_actor_boing(0x1f,2);
  x022_actor_wait_script(0x1f);
  x022_wait(10);
  x022_say(0x1f,0x80);
  x022_wait(10);
  x022_actor_run_script(7,0x6061574);
  x022_actor_run_script(0x1f,0x6061574);
  x022_actor_run_script(0x28,0x6061574);
  x022_actor_run_script(0x2b,0x6061574);
  x022_actor_run_script(0x20,0x6061574);
  x022_actor_run_script(0x3d,0x6061574);
  x022_actor_boing(0x3d,2);
  x022_actor_wait_script(0x3d);
  x022_wait(10);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_wait(0x1e);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_say(7,0x80);
  x022_wait(0xf);
  x022_actors_face_each_other(0x28,0x2b);
  x022_wait(0x14);
  x022_actor_turn_to(0x28,0);
  x022_actor_turn_to(0x2b,0);
  x022_wait(10);
  x022_actor_set_anim(0x28,3);
  x022_actor_wait_anim(0x28);
  x022_actor_set_anim(0x2b,3);
  x022_actor_wait_anim(0x2b);
  x022_wait(10);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_actor_set_anim(0x1f,3);
  x022_actor_wait_anim(0x1f);
  x022_wait(0xf);
  x022_actor_set_anim(0x3d,3);
  x022_actor_set_anim(0x20,3);
  x022_actor_set_anim(0x28,3);
  x022_actor_set_anim(0x2b,3);
  x022_actor_wait_anim(0x2b);
  x022_wait(0x14);
  x022_actor_set_speed(0x3d,0x40000,0x20000);
  x022_actor_set_speed(0x28,0x40000,0x20000);
  x022_actor_set_speed(0x2b,0x40000,0x20000);
  x022_actor_set_speed(0x1f,0x40000,0x20000);
  x022_actor_set_speed(0x20,0x40000,0x20000);
  x022_actor_run_script(0x3d,0x6061164);
  x022_actor_run_script(0x28,0x6061164);
  x022_actor_run_script(0x2b,0x6061164);
  x022_actor_run_script(0x1f,0x6061164);
  x022_actor_run_script(0x20,0x6061164);
  x022_actor_wait_script(0x20);
  x022_wait(0x14);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x3f00000,0x7d00000);
  x022_wait(0x96);
  (*(volatile u32 *)0x06023AF4) = 0xa0;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xa0);
  s1st_fade_wait();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 5;
  x002_cutscene_end();
  return;
}

ORIG(0x0605F62C) void f_0605F62C(void)
{
  bool bVar1;
  int iVar2;
  
  s1st_sound_cmd(0x21f);
  x005_camera_shake(0x10000,1);
  x022_wait(0x3c);
  x022_obj_move_frames((*(volatile u32 *)0x060622DC),0x44e0000,0xffdd0000,0x3b90000,0x3c);
  x022_obj_move_frames((*(volatile u32 *)0x060622D8),0x3ef0000,0xff660000,0x57e0000,0x3c);
  x022_obj_wait_move((*(volatile u32 *)0x060622D8));
  x022_wait(0x1e);
  iVar2 = 0x14;
  do {
    (*(volatile u16 *)0x06061442) = (undefined2)iVar2;
    (*(volatile u16 *)0x06061448) = (*(volatile u16 *)0x06061442);
    (*(volatile u16 *)0x0606144E) = (*(volatile u16 *)0x06061442);
    s1st_sound_cmd(0x270);
    f_06060DC0(0x606143e);
    s1st_wait_frames(6);
    if (iVar2 == 0x12) {
      x022_actor_run_script_arg(0x3d,0,0x6061894);
      x022_actor_run_script_arg(7,0,0x6061894);
      x022_actor_run_script_arg(0x1f,0,0x6061894);
      x022_actor_run_script_arg(0x28,0,0x6061894);
      x022_actor_run_script_arg(0x2b,0,0x6061894);
      x022_actor_run_script_arg(0x20,0,0x6061894);
    }
    bVar1 = 3 < iVar2;
    iVar2 = iVar2 + -1;
  } while (bVar1);
  return;
}

ORIG(0x0605F774) void f_0605F774(void)
{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  do {
    iVar1 = x002_get_unit_record(iVar2);
    if (*(char *)(iVar1 + 0x98) == '\x03') {
      *(char *)(iVar1 + 0x98) = '\0';
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0x3c);
  iVar2 = 0x80;
  do {
    iVar1 = x002_get_unit_record(iVar2);
    if (*(char *)(iVar1 + 0x98) == '\x03') {
      *(char *)(iVar1 + 0x98) = '\0';
      *(undefined2 *)(iVar1 + 0x82) = 0;
    }
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0xbc);
  iVar1 = x002_flag_test(0xcb2);
  iVar2 = 2;
  if (iVar1 == 0) {
    iVar2 = 1;
  }
  x002_scenario(iVar2);
  iVar2 = (*(volatile u32 *)0x0602A054);
  *(undefined2 *)((*(volatile u32 *)0x0602A054) + 0x2c) = 0xffff;
  *(undefined2 *)(iVar2 + 0x2a) = 0;
  x002_flag_clear(0x22a);
  return;
}

