/* X1IWAOKA.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_DEC0 ((s32 (*)())FN1ST(0x0600DEC0))
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define x022_caminfo_track_off ((s32 (*)())0x0607030C)
#define x022_face_prefetch ((s32 (*)())0x060704A4)
#define x022_face_status ((s32 (*)())0x06070498)
#define f_0606073C ((s32 (*)())FN(0x0606073C))
void f_0605E140(void);
void f_0605E9E0(void);
void f_0605EF3C(void);
void f_0605F074(void);
void f_0605F1FC(void);

ORIG(0x0605E140) void f_0605E140(void)
{
  word *pwVar1;
  int iVar2;
  int a1;
  int a2;
  
  x002_cutscene_begin();
  x022_load_char_sprites(0x606272c,0x240000);
  s1st_load_wait();
  x022_actors_add(0x60626fc);
  x022_actor_set_pos(7,0x3370000,0x7e0000);
  iVar2 = x022_actor_get(7);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  pwVar1 = (*(u16 *volatile *)0x0603CA80);
  *(*(u16 *volatile *)0x0603CA80) = 0xee22;
  pwVar1[1] = 0x31d4;
  *(*(u16 *volatile *)0x0603CA20) = *pwVar1;
  pwVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  *(dword *)(pwVar1 + 2) = 0xfd880000;
  *(*(u32 *volatile *)0x0603CA2C) = 0xfd880000;
  x022_camera_move(0x3330000,0xffe30000,0x1530000,0);
  iVar2 = x002_flag_test(0xc03);
  if (iVar2 == 0) {
    x022_actor_set_pos(0x3d,0x10000000,0x10000000);
    x022_actor_set_pos(0x3e,0x10000000,0x10000000);
    x022_actor_set_pos(0x3f,0x10000000,0x10000000);
  }
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  x022_camera_yaw_to(0xc80000,0xf0);
  x022_wait(0x3c);
  x022_actor_set_speed(7,0x40000,0x20000);
  iVar2 = x022_actor_get(7);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x3370000,0x22c0000);
  x022_wait(0x5a);
  x022_camera_follow(7,1);
  x022_wait(0x3c);
  x022_actor_set_anim(7,1);
  iVar2 = x002_flag_test(0xc03);
  pwVar1 = (*(u16 *volatile *)0x0603CA80);
  if (iVar2 == 0) {
    iVar2 = 10;
    pwVar1[8] = 0;
    pwVar1[9] = 0x28;
    *(dword *)(pwVar1 + 2) = 0xfe700000;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x966;
    x022_say(0x3f,0x80);
    pwVar1 = (*(u16 *volatile *)0x0603CA80);
    (*(u16 *volatile *)0x0603CA80)[10] = 0x2000;
    pwVar1[1] = 0xe7d4;
    x022_camera_move(0x3090000,0xffcd0000,0x3b90000,1);
    x022_camera_wait();
    pwVar1 = (*(u16 *volatile *)0x0603CA80);
    pwVar1[8] = 0;
    pwVar1[9] = 0x28;
    *(dword *)(pwVar1 + 2) = 0xfe700000;
    x022_wait(0x1e);
    x022_actor_boing(0x3d,1);
    x022_actor_wait_script(0x3d);
    x022_say(0x3d,0x80);
    x022_wait(10);
    x022_actor_boing(0x3e,1);
    x022_actor_wait_script(0x3e);
    x022_actor_turn_toward(0x3e,0x3d);
    x022_say(0x3e,0x80);
    x022_actor_boing(0x3f,1);
    x022_actor_wait_script(0x3f);
    x022_actor_turn_toward(0x3f,0x3e);
    x022_wait(5);
    x022_actor_set_anim(0x3f,4);
    x022_say(0x3f,0x80);
    x022_wait(0x14);
    (*(u16 *volatile *)0x0603CA80)[1] = 0x8e40;
    x022_camera_follow(7,1);
    x022_camera_wait();
    iVar2 = 0x28;
  }
  x022_wait(iVar2);
  iVar2 = x022_actor_get(7);
  if (iVar2 != 0) {
    x022_actor_set_pos(0x40,*(int *)(iVar2 + 0xc),*(int *)(iVar2 + 0x14));
  }
  x022_actor_set_anim(0x40,2);
  x022_actor_walk_to(0x40,0x35a0000,0x20c0000);
  x022_actor_wait_move(0x40);
  x022_actor_set_anim(0x40,1);
  x022_actor_turn_to(0x40,0);
  iVar2 = x022_actor_get(7);
  if (iVar2 != 0) {
    x022_actor_set_pos(0x1f,*(int *)(iVar2 + 0xc),*(int *)(iVar2 + 0x14));
  }
  x022_actor_set_anim(0x1f,2);
  x022_actor_walk_to(0x1f,0x3170000,0x20c0000);
  x022_actor_wait_move(0x1f);
  x022_actor_set_anim(0x1f,1);
  x022_actor_turn_to(0x1f,0);
  x022_actor_run_script(0x40,0x60632dc);
  x022_actor_wait_script(0x40);
  x022_actor_turn_toward(0x40,7);
  (*(volatile u32 *)0x06023B04) = 0x96a;
  x022_say(0x40,0x80);
  x022_wait(10);
  iVar2 = x022_face_status(0xda);
  if (iVar2 != -1) {
    x022_face_prefetch(0xda);
  }
  x022_actor_set_anim(7,3);
  x022_actor_set_anim(0x1f,3);
  x022_actor_wait_anim(0x1f);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  x022_say(0x40,0x80);
  s1st_sound_cmd(0xf2);
  x022_fade_color(-0x10,-0x20,0);
  s1st_fade_wait();
  x022_say(-1,0x80);
  x022_portrait_preload(7);
  x022_actor_boing(0x40,2);
  x022_actor_boing(7,2);
  x022_actor_boing(0x1f,2);
  x022_actor_wait_script(0x1f);
  s1st_DEC0(0x100000);
  x022_wait(0x14);
  x022_actor_run_script(0x1f,0x60632dc);
  x022_wait(7);
  x022_actor_run_script(0x40,0x60632dc);
  x022_wait(5);
  x022_actor_run_script(7,0x6062504);
  x022_actor_wait_script(7);
  x022_actor_turn_to(7,-0x8000);
  x022_actor_turn_to(0x40,-0x2000);
  x022_actor_turn_to(0x1f,0x2000);
  x022_wait(10);
  x022_say(7,0x80);
  x022_wait(0x14);
  x022_say(-1,0x80);
  x022_actor_boing(0x40,1);
  x022_actor_boing(0x1f,1);
  x022_actor_boing(7,1);
  x022_actor_wait_script(7);
  x022_actor_run_script(0x1f,0x60632dc);
  x022_wait(3);
  x022_actor_run_script(0x40,0x60632dc);
  x022_wait(7);
  x022_actor_run_script(7,0x6062504);
  x022_actor_wait_script(7);
  x022_wait(10);
  x022_actor_balloon(0x1f,7);
  x022_actor_balloon(0x40,7);
  x022_actor_balloon(7,7);
  x022_wait(0x1e);
  x022_say(-1,0x80);
  x022_fade_color(0,0,0);
  s1st_fade_wait();
  s1st_sound_cmd(0xf3);
  x022_actor_turn_to(7,0);
  x022_actor_turn_to(0x1f,0);
  x022_actor_turn_to(0x40,0);
  (*(volatile u32 *)0x06063B80) = x022_actor_get(0x41);
  (*(volatile u32 *)0x06063B84) = x022_actor_get(0x42);
  x022_camrig_start();
  x022_camrig_bind((*(volatile u32 *)0x06063B80),(*(volatile u32 *)0x06063B84),0);
  *(undefined1 *)((*(volatile u32 *)0x06063B80) + 0x5d) = 0;
  *(undefined1 *)((*(volatile u32 *)0x06063B84) + 0x5d) = 0;
  x022_camrig_hold();
  s1st_wait_frames(1);
  x022_caminfo_track_off();
  x022_obj_move_frames((*(volatile u32 *)0x06063B84),0x27c0000,0xff800000,0x43e0000,0x1e);
  x022_obj_wait_move((*(volatile u32 *)0x06063B84));
  iVar2 = x022_actor_get(0x40);
  if (iVar2 != 0) {
    x022_actor_set_pos(0x43,*(int *)(iVar2 + 0xc),*(int *)(iVar2 + 0x14));
  }
  iVar2 = x022_actor_get(0x40);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x022_actor_get(0x1f);
  if (iVar2 != 0) {
    x022_actor_set_pos(0x44,*(int *)(iVar2 + 0xc),*(int *)(iVar2 + 0x14));
  }
  iVar2 = x022_actor_get(0x1f);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x002_promotion_tier(7);
  if (iVar2 == 0) {
    iVar2 = x022_actor_get(7);
    if (iVar2 == 0) goto LAB_0605e746;
    a2 = *(int *)(iVar2 + 0x14);
    a1 = *(int *)(iVar2 + 0xc);
    iVar2 = 0x45;
  }
  else {
    iVar2 = x022_actor_get(7);
    if (iVar2 == 0) goto LAB_0605e746;
    a2 = *(int *)(iVar2 + 0x14);
    a1 = *(int *)(iVar2 + 0xc);
    iVar2 = 0x46;
  }
  x022_actor_set_pos(iVar2,a1,a2);
LAB_0605e746:
  iVar2 = x022_actor_get(7);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  x022_obj_move_frames((*(volatile u32 *)0x06063B80),0x34b0000,0xffc10000,0x15f0000,0x1e);
  x022_obj_move_frames((*(volatile u32 *)0x06063B84),0x30a0000,0xff990000,0x5500000,0x1e);
  x022_obj_wait_move((*(volatile u32 *)0x06063B84));
  s1st_sound_cmd(0xf0);
  s1st_wait_frames(3);
  s1st_task_add(FN(0x0605EF3C),0x100);
  f_0605F074();
  x022_wait(0xa0);
  s1st_sound_cmd(0xf2);
  x022_fade_color(-0x10,-0x20,0);
  s1st_fade_wait();
  x022_say(-1,0x80);
  x022_fade_color(0,0,0);
  s1st_fade_wait();
  s1st_sound_cmd(0xf3);
  x022_obj_move_frames((*(volatile u32 *)0x06063B80),0x3c00000,0xfe660000,0x3840000,0x14);
  x022_obj_move_frames((*(volatile u32 *)0x06063B84),0x2db0000,0xffe00000,0x36a0000,0x14);
  x022_obj_wait_move((*(volatile u32 *)0x06063B84));
  iVar2 = x022_actor_get(0x40);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  x022_actor_set_pos(0x43,0x10000000,0x10000000);
  iVar2 = x022_actor_get(0x1f);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  x022_actor_set_pos(0x44,0x10000000,0x10000000);
  iVar2 = x022_actor_get(7);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  x022_actor_set_pos(0x45,0x10000000,0x10000000);
  x022_actor_set_pos(0x46,0x10000000,0x10000000);
  x022_obj_move_frames((*(volatile u32 *)0x06063B80),0x3b80000,0xff360000,0x37c0000,10);
  x022_obj_move_frames((*(volatile u32 *)0x06063B84),0x3370000,0xffe00000,0x22a0000,10);
  x022_obj_wait_move((*(volatile u32 *)0x06063B84));
  x022_wait(0x14);
  x022_actors_face_each_other(7,0x1f);
  x022_wait(10);
  x022_say(0x1f,0x80);
  x022_actor_boing(0x40,1);
  x022_actor_wait_script(0x40);
  x022_say(0x40,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x40,7);
  x022_actor_set_anim(0x40,3);
  x022_say(0x40,0x80);
  x002_prefetch_exit(1);
  x022_wait(0x14);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_camrig_stop();
  x002_flag_set(0xc02);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E9E0) void f_0605E9E0(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  x002_cutscene_begin();
  x022_load_char_sprites(0x6062794,0x240000);
  s1st_load_wait();
  x022_actors_add(0x6062734);
  x022_actor_set_pos(7,0x32e0000,0x57f0000);
  iVar2 = x022_actor_get(7);
  *(word *)(iVar2 + 8) = 0x8000;
  x022_actor_set_pos(0x40,0x34e0000,0x55f0000);
  iVar2 = x022_actor_get(0x40);
  *(word *)(iVar2 + 8) = 0xa000;
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0xf334;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  *(dword *)(puVar1 + 2) = 0xfe340000;
  *(*(u32 *volatile *)0x0603CA2C) = 0xfe340000;
  x022_camera_move(0x3400000,-1,0x4f40000,0);
  s1st_wait_frames(0x1e);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(0x3c);
  (*(volatile u32 *)0x06023B04) = 0x974;
  x022_actor_boing(0x20,1);
  x022_actor_wait_script(0x20);
  x022_say(0x20,0x80);
  x022_wait(0x1e);
  x022_actor_boing(0x28,1);
  x022_actor_wait_script(0x28);
  x022_say(0x28,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x1f,4);
  x022_say(0x1f,0x80);
  iVar2 = x022_face_status(0xda);
  if (iVar2 != -1) {
    x022_face_prefetch(0xda);
  }
  s1st_sound_cmd(0xf2);
  s1st_wait_frames(2);
  x022_fade_color(-0x10,-0x20,0);
  s1st_fade_wait();
  x022_say(-1,0x80);
  x022_actor_run_script(7,0x6062504);
  x022_wait(5);
  x022_actor_run_script(0x1f,0x60632dc);
  x022_wait(3);
  x022_actor_run_script(0x20,0x6062504);
  x022_wait(7);
  x022_actor_run_script(0x28,0x60632dc);
  x022_wait(5);
  x022_actor_run_script(0x40,0x6062504);
  x022_actor_wait_script(0x40);
  x022_wait(0x14);
  x022_actors_face_each_other(0x1f,7);
  x022_wait(0x1e);
  x022_say(-1,0x80);
  x022_portrait_preload(0x40);
  x022_wait(0x14);
  x022_actor_boing(0x40,2);
  x022_actor_wait_script(0x40);
  x022_wait(10);
  x022_actor_turn_to(0x40,0);
  x022_say(0x40,0x80);
  x022_actor_run_script_arg(7,0,0x6062fe0);
  x022_actor_run_script_arg(0x1f,0,0x6062fe0);
  x022_actor_run_script_arg(0x20,0,0x6062fe0);
  x022_actor_run_script_arg(0x28,0,0x6062fe0);
  x022_wait(0x28);
  x022_say(-1,0x80);
  s1st_sound_cmd(0xf3);
  x022_fade_color(0,0,0);
  s1st_fade_wait();
  x022_actor_run_script(7,0x6062cc0);
  x022_actor_run_script(0x1f,0x6062cc0);
  x022_actor_run_script(0x20,0x6062cc0);
  x022_actor_run_script(0x28,0x6062cc0);
  x022_wait(0x32);
  x022_actors_face_each_other(7,0x1f);
  x022_wait(10);
  x022_actor_set_anim(7,3);
  x022_actor_set_anim(0x1f,3);
  x022_actor_wait_anim(0x1f);
  x022_wait(10);
  x022_actor_turn_toward(7,0x40);
  x022_actor_turn_toward(0x1f,0x40);
  x022_actor_turn_toward(0x40,7);
  x022_wait(10);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  x022_say(0x40,0x80);
  x002_prefetch_exit(2);
  x022_actor_set_anim(7,3);
  x022_actor_set_anim(0x1f,3);
  x022_actor_wait_anim(0x1f);
  (*(volatile u32 *)0x06063B88) = x022_actor_get(0x41);
  (*(volatile u32 *)0x06063B8C) = x022_actor_get(0x42);
  x022_camrig_start();
  x022_camrig_bind((*(volatile u32 *)0x06063B88),(*(volatile u32 *)0x06063B8C),0);
  *(undefined1 *)((*(volatile u32 *)0x06063B88) + 0x5d) = 0;
  *(undefined1 *)((*(volatile u32 *)0x06063B8C) + 0x5d) = 0;
  x022_camrig_hold();
  s1st_wait_frames(1);
  x022_caminfo_track_off();
  x022_actor_run_script(0x1f,0x60627a4);
  x022_actor_run_script(0x40,0x60627a4);
  x022_actor_run_script(0x20,0x60627a4);
  x022_actor_run_script(0x28,0x60627a4);
  x022_actor_wait_script(0x28);
  x022_actor_turn_to(7,0);
  x022_actor_set_speed(7,0x40000,0x20000);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x32e0000,0x6df0000);
  x022_actor_set_speed(0x42,0x40000,0x20000);
  x022_obj_move_to((*(volatile u32 *)0x06063B8C),0x32e0000,0xff8f0000,0x6df0000);
  x022_wait(0x1e);
  (*(volatile u32 *)0x06023AF4) = 0x78;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0x78);
  s1st_fade_wait();
  x022_camrig_stop();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
  x002_cutscene_end();
  return;
}

ORIG(0x0605EF3C) void f_0605EF3C(void)
{
  int iVar1;
  char cVar2;
  
  if ((*(volatile u32 *)0x060627D8) == 0) {
    iVar1 = f_0606073C(*(undefined4 *)((*(volatile u32 *)0x060627D0) * 4 + 0x6063c40));
    *(int *)(iVar1 + 0xc) = (*(volatile u32 *)0x06063C30) + (*(volatile u32 *)0x06063C80);
    iVar1 = f_0606073C(*(undefined4 *)((*(volatile u32 *)0x060627D0) * 4 + 0x6063c40));
    *(int *)(iVar1 + 0x10) = (*(volatile u32 *)0x06063C34) + (*(volatile u32 *)0x06063C84);
    iVar1 = f_0606073C(*(undefined4 *)((*(volatile u32 *)0x060627D0) * 4 + 0x6063c40));
    *(undefined4 *)(iVar1 + 0x14) = (*(volatile u32 *)0x06063C38);
    iVar1 = f_0606073C(*(undefined4 *)((*(volatile u32 *)0x060627D0) * 4 + 0x6063c40));
    *(dword *)(iVar1 + 0x3c) = 0x80000000;
    iVar1 = f_0606073C(*(undefined4 *)((*(volatile u32 *)0x060627D0) * 4 + 0x6063c40));
    *(dword *)(iVar1 + 0x40) = 0x80000000;
    iVar1 = f_0606073C(*(undefined4 *)((*(volatile u32 *)0x060627D0) * 4 + 0x6063c40));
    *(dword *)(iVar1 + 0x44) = 0x80000000;
    iVar1 = f_0606073C(*(undefined4 *)((*(volatile u32 *)0x060627D4) * 4 + 0x6063c40));
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = f_0606073C(*(undefined4 *)((*(volatile u32 *)0x060627D0) * 4 + 0x6063c40));
    *(undefined1 *)(iVar1 + 0x5c) = 3;
    (*(volatile u32 *)0x060627D4) = (*(volatile u32 *)0x060627D0);
    (*(volatile u32 *)0x060627D0) = (*(volatile u32 *)0x060627D0) + 1;
    if (0xf < (*(volatile s32 *)0x060627D0)) {
      (*(volatile u32 *)0x060627D0) = 0;
    }
  }
  (*(volatile u32 *)0x060627D8) = (*(volatile u32 *)0x060627D8) + 1;
  if (2 < (*(volatile s32 *)0x060627D8)) {
    (*(volatile u32 *)0x060627D8) = 0;
    /* the counter is a signed byte, -1 once the sound has played (mov.b sign-extends; 8 Nov 2026: read as u8 it never
       equalled -1, so the stop and its task came back every 30 frames: 95 sound commands for the original's 1, found
       by lockstep's sound watch) */
    cVar2 = (*(volatile s8 *)0x060627DC) + '\x01';
    if (((*(volatile s8 *)0x060627DC) != -1) && ((*(volatile u8 *)0x060627DC) = cVar2, '\x03' < cVar2)) {
      s1st_sound_cmd(0);
      s1st_task_add(FN(0x0605F1FC),0x100);
      (*(volatile u8 *)0x060627DC) = -1;
    }
  }
  return;
}

ORIG(0x0605F074) void f_0605F074(void)
{
  while( true ) {
    (*(volatile u32 *)0x06063C80) = (*(volatile u32 *)0x06063C80) + 0x8000;
    (*(volatile u32 *)0x06063C84) = (*(volatile u32 *)0x06063C84) - 0xa000;
    if ((*(volatile s32 *)0x06063C84) < (int)0xfe480000) break;
    if (((*(volatile s32 *)0x06063C84) < (int)0xffc40000) && ((*(volatile u8 *)0x060627DD) == '\0')) {
      s1st_sound_cmd(0x39);
      (*(volatile u8 *)0x060627DD) = (*(volatile u8 *)0x060627DD) + '\x01';
    }
    if (((*(volatile s32 *)0x06063C84) < (int)0xff880000) && ((*(volatile u8 *)0x060627DD) == '\x01')) {
      x022_actor_boing(0x1f,3);
      (*(volatile u8 *)0x060627DD) = (*(volatile u8 *)0x060627DD) + '\x01';
    }
    if (((*(volatile s32 *)0x06063C84) < (int)0xff600000) && ((*(volatile u8 *)0x060627DD) == '\x02')) {
      x022_actor_balloon(0x3d,0);
      x022_actor_run_script(0x3d,0x60630c4);
      x022_actor_balloon(0x3e,0);
      x022_actor_run_script(0x3e,0x60630c4);
      x022_actor_hop(0x3f,2);
      x022_actor_run_script(0x3f,0x60630c4);
      (*(volatile u8 *)0x060627DD) = (*(volatile u8 *)0x060627DD) + '\x01';
    }
    if (((*(volatile s32 *)0x06063C84) < (int)0xff3d0000) && ((*(volatile u8 *)0x060627DD) == '\x03')) {
      x022_actor_boing(0x40,3);
      (*(volatile u8 *)0x060627DD) = (*(volatile u8 *)0x060627DD) + '\x01';
    }
    if (((*(volatile s32 *)0x06063C84) < (int)0xff380000) && ((*(volatile u8 *)0x060627DD) == '\x04')) {
      x022_actor_boing(7,2);
      (*(volatile u8 *)0x060627DD) = (*(volatile u8 *)0x060627DD) + '\x01';
    }
    s1st_wait_frames(1);
  }
  s1st_task_add(FN(0x0605F1C0),0x100);
  return;
}

ORIG(0x0605F1FC) void f_0605F1FC(void)
{
  int iVar1;
  
  iVar1 = f_0606073C(0x4000);
  (*(volatile u32 *)0x06063B90) = *(int *)(iVar1 + 0xc);
  iVar1 = f_0606073C(0x4000);
  (*(volatile u32 *)0x06063B94) = *(undefined4 *)(iVar1 + 0x10);
  iVar1 = f_0606073C(0x4000);
  (*(volatile u32 *)0x06063B98) = *(undefined4 *)(iVar1 + 0x14);
  iVar1 = f_0606073C(0x4000);
  (*(volatile u32 *)0x06063B9C) = *(int *)(iVar1 + 0xc);
  iVar1 = f_0606073C(0x4000);
  (*(volatile u32 *)0x06063BA0) = *(undefined4 *)(iVar1 + 0x10);
  iVar1 = f_0606073C(0x4000);
  (*(volatile u32 *)0x06063BA4) = *(undefined4 *)(iVar1 + 0x14);
  if ((*(volatile s32 *)0x06063B90) < (int)0x3e80000) {
    iVar1 = f_0606073C(0x4000);
    *(dword *)(iVar1 + 0xc) = *(int *)(iVar1 + 0xc) + 0x40000;
    iVar1 = f_0606073C(0x4000);
    *(int *)(iVar1 + 0x10) = *(int *)(iVar1 + 0x10) + 0x2000;
    iVar1 = f_0606073C(0x4000);
    *(dword *)(iVar1 + 0x14) = *(int *)(iVar1 + 0x14) - 0x60000;
  }
  if ((*(volatile s32 *)0x06063B9C) < (int)0x3e80000) {
    iVar1 = f_0606073C(0x4001);
    *(dword *)(iVar1 + 0xc) = *(int *)(iVar1 + 0xc) + 0x40000;
    iVar1 = f_0606073C(0x4001);
    *(int *)(iVar1 + 0x10) = *(int *)(iVar1 + 0x10) + 0x2000;
    iVar1 = f_0606073C(0x4001);
    *(dword *)(iVar1 + 0x14) = *(int *)(iVar1 + 0x14) - 0x60000;
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605EE98(void);

ORIG(0x0605EE98) void f_0605EE98(void)
{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 *puVar4;
  
  puVar4 = (undefined4 *)0x6063c40;
  (*(volatile u32 *)0x06063C40) = 0x2e;
  (*(volatile u32 *)0x06063C44) = 0x2f;
  (*(volatile u32 *)0x06063C48) = 0x30;
  (*(volatile u32 *)0x06063C4C) = 0x31;
  (*(volatile u32 *)0x06063C50) = 0x32;
  (*(volatile u32 *)0x06063C54) = 0x33;
  (*(volatile u32 *)0x06063C58) = 0x34;
  (*(volatile u32 *)0x06063C5C) = 0x35;
  (*(volatile u32 *)0x06063C60) = 0x36;
  (*(volatile u32 *)0x06063C64) = 0x37;
  (*(volatile u32 *)0x06063C68) = 0x38;
  (*(volatile u32 *)0x06063C6C) = 0x39;
  (*(volatile u32 *)0x06063C70) = 0x3a;
  (*(volatile u32 *)0x06063C74) = 0x3b;
  (*(volatile u32 *)0x06063C78) = 0x3c;
  (*(volatile u32 *)0x06063C7C) = 0x3d;
  iVar1 = f_0606073C(0x2e);
  (*(volatile u32 *)0x06063C30) = *(undefined4 *)(iVar1 + 0xc);
  iVar1 = f_0606073C((*(volatile u32 *)0x06063C40));
  (*(volatile u32 *)0x06063C34) = *(undefined4 *)(iVar1 + 0x10);
  iVar1 = f_0606073C((*(volatile u32 *)0x06063C40));
  (*(volatile u32 *)0x06063C38) = *(undefined4 *)(iVar1 + 0x14);
  iVar1 = 0;
  do {
    uVar3 = *puVar4;
    puVar4 = puVar4 + 1;
    iVar2 = f_0606073C(uVar3);
    *(undefined1 *)(iVar2 + 0x5c) = 0;
    iVar1 = iVar1 + 1;
  } while (iVar1 < 0x10);
  (*(volatile u32 *)0x06063C80) = 0xfefc0000;
  (*(volatile u32 *)0x06063C84) = 0;
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605F2BC ((s32 (*)())FN(0x0605F2BC))
#define f_060620C0 ((s32 (*)())FN(0x060620C0))
undefined4 f_0605E06C(void);

ORIG(0x0605E06C) undefined4 f_0605E06C(void)
{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = f_0605F2BC(0xe9);
  uVar2 = 0x42;
  if (iVar1 == 0) {
    uVar2 = 0x4c;
  }
  iVar1 = f_0606073C(uVar2);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  f_0605EE98();
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 0) {
    f_060620C0();
    (*(volatile u32 *)0x06063C80) = 0;
    (*(volatile u32 *)0x06063C84) = 0xfe700000;
    s1st_task_add(FN(0x0605EF3C),0x100);
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 4) {
    f_0605E140();
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 5) {
    f_0605E9E0();
  }
  x022_actor_set_pos(0x3d,0x10000000,0x10000000);
  x022_actor_set_pos(0x3e,0x10000000,0x10000000);
  x022_actor_set_pos(0x3f,0x10000000,0x10000000);
  return 0;
}

