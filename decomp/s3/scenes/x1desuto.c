/* X1DESUTO.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_cos ((s32 (*)())FN1ST(0x060057E0))
#define s1st_fade_white ((s32 (*)())FN1ST(0x06014284))
#define x005_camera_shake ((s32 (*)())0x0603CAB0)
#define x006_invalidate_stream ((s32 (*)())0x06043DC0)
#define x006_rebuild_blocks ((s32 (*)())0x06043DB4)
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define x022_caminfo_track_off ((s32 (*)())0x0607030C)
#define x022_face_prefetch ((s32 (*)())0x060704A4)
#define x022_face_status ((s32 (*)())0x06070498)
#define f_06061C34 ((s32 (*)())FN(0x06061C34))
#define f_06061CCC ((s32 (*)())FN(0x06061CCC))
#define f_06061D44 ((s32 (*)())FN(0x06061D44))
#define f_060623BC ((s32 (*)())FN(0x060623BC))
#define f_060626FC ((s32 (*)())FN(0x060626FC))
#define f_06062A60 ((s32 (*)())FN(0x06062A60))
#define f_06062E6C ((s32 (*)())FN(0x06062E6C))
#define f_06063118 ((s32 (*)())FN(0x06063118))
#define f_0606352C ((s32 (*)())FN(0x0606352C))
undefined4 f_0605E114(void);
void f_0605E3C4(void);
void f_0605E58C(void);
void f_0605E97C(void);
undefined4 f_0605F288(int param_1);
void f_0605F30C(void);
void f_0605F4D4(void);
void f_0605FDD8(void);
void f_06060C6C(void);
void f_06060D1C(void);
void f_06060E80(void);

ORIG(0x0605E114) undefined4 f_0605E114(void)
{
  short sVar1;
  int iVar2;
  code *pcVar3;
  
  iVar2 = x002_flag_test(0xc0f);
  if (iVar2 != 0) {
    f_060623BC(0x32,0x16,0xb,0x16,3,3);
    f_060623BC(0x31,0x19,10,0x19,5,0x16);
    f_060623BC(0x30,0x2f,9,0x2f,7,7);
    f_060623BC(0x2f,0x31,8,0x31,1,3);
    f_060623BC(0x32,0x36,0xb,0x36,3,1);
    f_060623BC(0x37,0x31,0x10,0x31,1,3);
    f_06062A60(0x32,0x16,0xb,0x16,3,3);
    f_06062A60(0x31,0x19,10,0x19,5,0x16);
    f_06062A60(0x30,0x2f,9,0x2f,7,7);
    f_06062A60(0x2f,0x31,8,0x31,1,3);
    f_06062A60(0x32,0x36,0xb,0x36,3,1);
    f_06062A60(0x37,0x31,0x10,0x31,1,3);
    f_060626FC(0x32,0x16,0xb,0x16,3,3);
    f_060626FC(0x31,0x19,10,0x19,5,0x16);
    f_060626FC(0x30,0x2f,9,0x2f,7,7);
    f_060626FC(0x2f,0x31,8,0x31,1,3);
    f_060626FC(0x32,0x36,0xb,0x36,3,1);
    f_060626FC(0x37,0x31,0x10,0x31,1,3);
  }
  x002_cutscene_begin();
  iVar2 = x022_actor_get(0x3f);
  *(int *)(iVar2 + 0x18) =
       (int)(*(uint *)(iVar2 + 0x18) + (uint)((*(uint *)(iVar2 + 0x18) & 0x80000000) != 0)) >> 1;
  iVar2 = x022_actor_get(0x3f);
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  iVar2 = x022_actor_get(0x3f);
  *(dword *)(iVar2 + 0x10) = 0xffd00000;
  s1st_task_add(FN(0x06060E80),0x100);
  (*(volatile u32 *)0x06064178) = f_06061C34(0x4000);
  x002_cutscene_end();
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 5) {
    f_06061CCC(0x4000,0x6063578);
  }
  else {
    f_06063118(0x1900000,0xffe00000,0x19c0000,0x180000);
    s1st_task_add(FN(0x06060CD0),0x100);
  }
  sVar1 = *(short *)((*(volatile u32 *)0x0602A054) + 0x12);
  if (sVar1 == 5) {
    (*(volatile u8 *)0x06065E5C) = 0xff;
    pcVar3 = (code *)FN(0x0605F30C);
  }
  else if (sVar1 < 6) {
    if (sVar1 != 4) {
      return 0;
    }
    pcVar3 = (code *)FN(0x0605E58C);
  }
  else {
    if (sVar1 != 6) {
      return 0;
    }
    pcVar3 = (code *)FN(0x0605E97C);
  }
  (*pcVar3)();
  return 0;
}

ORIG(0x0605E3C4) void f_0605E3C4(void)
{
  u32 pipe_frame[28];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int a0;
  
  f_0606352C(((undefined1 *)((u8 *)pipe_frame + 0x0)),0x605e37c,0xe);
  x002_cutscene_begin();
  x022_cutscene_start((int)((undefined1 *)((u8 *)pipe_frame + 0x0)));
  x022_camrig_start();
  iVar1 = x022_actor_get(0x41);
  a0 = x022_actor_get(0x40);
  x022_camrig_bind(a0,iVar1,0);
  iVar1 = x022_actor_get(0x40);
  *(undefined1 *)(iVar1 + 0x5d) = 0;
  iVar1 = x022_actor_get(0x41);
  *(undefined1 *)(iVar1 + 0x5d) = 0;
  iVar1 = x022_actor_get(0x40);
  x022_obj_set_pos3(iVar1,0xf00000,0xff6f0000,0x1f00000);
  iVar1 = x022_actor_get(0x41);
  x022_obj_set_pos3(iVar1,0x1b90000,0xffcc0000,0x5db0000);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(0x1e);
  (*(volatile u32 *)0x06023AF4) = 0xf;
  s1st_sound_cmd(0x280);
  s1st_fade_white((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  x022_wait(10);
  iVar1 = x022_actor_get(0x41);
  x022_obj_move_frames(iVar1,0x1980000,0xffcc0000,0x9d0000,0x20);
  x022_wait(0x10);
  iVar1 = x022_actor_get(0x40);
  x022_obj_move_frames(iVar1,0x1f0000,0xff6f0000,0x4000000,0x30);
  x022_wait(0x10);
  s1st_sound_cmd(0x281);
  x005_camera_shake(0x50000,0x10);
  (*(volatile u32 *)0x06023AF4) = 0x2d;
  s1st_fade_white((*(volatile u32 *)0x06023AF0),0x2d);
  s1st_fade_wait();
  x005_camera_shake(0,0);
  x022_wait(0x5a);
  (*(volatile u32 *)0x06023AF4) = 0x1e;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),0x1e);
  s1st_fade_wait();
  x022_camrig_stop();
  x002_cutscene_end();
  return;
}

ORIG(0x0605E58C) void f_0605E58C(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  x002_cutscene_begin();
  s1st_sound_cmd(0x284);
  (*(volatile u8 *)0x06065E5C) = 1;
  x022_load_char_sprites(0x6063a34,0x248000);
  s1st_load_wait();
  x022_actors_add(0x6063a04);
  x022_actor_set_pos(7,0x1900000,0x55c0000);
  iVar2 = x022_actor_get(7);
  *(word *)(iVar2 + 8) = 0x8000;
  iVar2 = x022_actor_get(7);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  s1st_wait_frames(0x1e);
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x1110;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  x022_camera_move(0x18b0000,0xffe00000,0x4b00000,0);
  x006_invalidate_stream();
  x006_rebuild_blocks();
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(0x1e);
  (*(volatile u32 *)0x06023B04) = 0x985;
  iVar2 = x022_face_status(0xd2);
  if (iVar2 != -1) {
    x022_face_prefetch(0xd2);
  }
  x022_actor_set_speed(7,0x40000,0x20000);
  iVar2 = x022_actor_get(7);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x1900000,0x4b00000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  x022_say_face(-1,0x80,0xd2);
  x002_prefetch_exit(4);
  x022_wait(10);
  iVar2 = x022_actor_get(7);
  if (iVar2 != 0) {
    x022_actor_set_pos(0x1f,*(int *)(iVar2 + 0xc),*(int *)(iVar2 + 0x14));
  }
  x022_actor_set_speed(0x1f,0x60000,0x30000);
  x022_actor_set_anim(0x1f,2);
  x022_actor_walk_to(0x1f,0x1b00000,0x4d00000);
  x022_actor_wait_move(0x1f);
  x022_actor_set_anim(0x1f,1);
  x022_actor_turn_to(0x1f,-0x8000);
  iVar2 = x022_actor_get(7);
  if (iVar2 != 0) {
    x022_actor_set_pos(0x3d,*(int *)(iVar2 + 0xc),*(int *)(iVar2 + 0x14));
  }
  x022_actor_set_speed(0x3d,0x80000,0x40000);
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x1700000,0x4d00000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d,1);
  x022_actor_turn_to(0x3d,-0x8000);
  x022_wait(10);
  x022_actors_face_each_other(0x3d,0x1f);
  x022_wait(0x14);
  x022_actor_boing(0x3d,1);
  x022_actor_boing(0x1f,1);
  x022_actor_wait_script(0x1f);
  x022_wait(5);
  x022_actor_turn_to(0x3d,-0x8000);
  x022_actor_turn_to(0x1f,-0x8000);
  (*(volatile u32 *)0x060640B0) = x022_actor_get(0x40);
  (*(volatile u32 *)0x060640B4) = x022_actor_get(0x41);
  *(undefined1 *)((*(volatile u32 *)0x060640B0) + 0x5d) = 0;
  *(undefined1 *)((*(volatile u32 *)0x060640B4) + 0x5d) = 0;
  x022_camrig_start();
  x022_camrig_bind((*(volatile u32 *)0x060640B0),(*(volatile u32 *)0x060640B4),0);
  x022_camrig_hold();
  s1st_wait_frames(1);
  x022_caminfo_track_off();
  x022_obj_move_frames((*(volatile u32 *)0x060640B0),0x13c0000,0xff380000,0x29d0000,0x3c);
  x022_obj_move_frames((*(volatile u32 *)0x060640B4),0x1980000,0xffe00000,0xdf0000,0x3c);
  x022_obj_wait_move((*(volatile u32 *)0x060640B4));
  x022_obj_move_frames((*(volatile u32 *)0x060640B0),0x15c0000,0xffbf0000,0x2050000,0x28);
  x022_obj_wait_move((*(volatile u32 *)0x060640B0));
  x022_obj_move_frames((*(volatile u32 *)0x060640B0),0x1980000,0xfff60000,0xe10000,0x1e);
  x022_obj_move_frames((*(volatile u32 *)0x060640B4),0x1980000,0xfef00000,0xdf0000,0x3c);
  x022_wait(10);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_camrig_stop();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 4;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E97C) void f_0605E97C(void)
{
  undefined2 *puVar1;
  int iVar2;
  int iVar3;
  undefined4 *puVar4;
  
  x002_cutscene_begin();
  x022_load_char_sprites(0x6063a6c,0x248000);
  s1st_load_wait();
  x022_actors_add(0x6063a3c);
  x022_actor_set_pos(7,0x1900000,0x4b00000);
  iVar2 = x022_actor_get(7);
  *(word *)(iVar2 + 8) = 0x8000;
  x022_actor_set_pos(0x3d,0x1700000,0x4d00000);
  iVar2 = x022_actor_get(0x3d);
  *(word *)(iVar2 + 8) = 0x8000;
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x1110;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  x022_camera_move(0x18b0000,0xffe00000,0x4b00000,0);
  x022_portrait_preload(0x3d);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(0x1e);
  x022_actor_boing(0x3d,2);
  x022_actor_wait_script(0x3d);
  (*(volatile u32 *)0x06023B04) = 0x98e;
  x022_say(0x3d,0x80);
  x022_portrait_preload(0x3e);
  x022_portrait_preload(7);
  s1st_sound_cmd(0xf2);
  x022_fade_color(-0x20,-0x40,0);
  s1st_fade_wait();
  x022_say(-1,0x80);
  x022_say(7,0x80);
  x022_wait(0x14);
  iVar2 = x022_actor_get(0x42);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 2;
  iVar2 = x022_actor_get(0x42);
  *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) | 0x40;
  iVar2 = x022_actor_get(0x42);
  (*(volatile u32 *)0x06064188) = iVar2;
  *(undefined4 *)(iVar2 + 0x1c) = 0;
  *(undefined4 *)(iVar2 + 0x20) = 0;
  *(undefined4 *)(iVar2 + 0x24) = 0;
  x022_actor_set_pos(0x42,0x1900000,0x4520000);
  *(undefined1 *)((*(volatile u32 *)0x06064188) + 0x5d) = 5;
  iVar3 = x022_actor_get(0x42);
  iVar2 = (*(volatile u32 *)0x06064188);
  *(dword *)((*(volatile u32 *)0x06064188) + 0x50) = *(int *)(iVar3 + 0x10) + 0xc0000;
  *(undefined4 *)(iVar2 + 0x48) = 8;
  (*(volatile u32 *)0x0606417C) = x022_actor_get(0x3e);
  *(undefined1 *)((*(volatile u32 *)0x0606417C) + 0x5d) = *(undefined1 *)((*(volatile u32 *)0x06064188) + 0x5d);
  iVar2 = (*(volatile u32 *)0x0606417C);
  puVar4 = (undefined4 *)((*(volatile u32 *)0x06064188) + 0x48);
  *(dword *)((*(volatile u32 *)0x0606417C) + 0x50) = *(int *)((*(volatile u32 *)0x06064188) + 0x50) + 0x50000;
  *(undefined4 *)(iVar2 + 0x48) = *puVar4;
  *(undefined4 *)(iVar2 + 0x1c) = 0;
  *(undefined4 *)(iVar2 + 0x20) = 0;
  *(undefined4 *)(iVar2 + 0x24) = 0;
  s1st_wait_frames(3);
  s1st_sound_cmd(0x25c);
  s1st_wait_frames(3);
  s1st_task_add(FN(0x0605F17C),0x100);
  x022_wait(0x1e);
  x022_actor_run_script(0x42,0x6063a74);
  x022_actor_wait_script(0x42);
  x022_actor_run_script(0x42,0x6063ae4);
  x022_wait(0x3c);
  x022_actor_sprite_mode(0x3e,1);
  iVar3 = (*(volatile u32 *)0x06064188);
  iVar2 = (*(volatile u32 *)0x0606417C);
  *(undefined4 *)((*(volatile u32 *)0x0606417C) + 0xc) = *(undefined4 *)((*(volatile u32 *)0x06064188) + 0xc);
  *(dword *)(iVar2 + 0x14) = *(int *)(iVar3 + 0x14) - 0x20000;
  *(dword *)(iVar2 + 0x3c) = 0x80000000;
  *(dword *)(iVar2 + 0x44) = 0x80000000;
  x022_actor_run_script(0x3e,0x6063a74);
  x022_actor_wait_script(0x3e);
  x022_wait(0x1e);
  s1st_task_remove(FN(0x0605F17C));
  x022_wait(0x1e);
  s1st_sound_cmd(0x25d);
  s1st_wait_frames(3);
  x022_fade_color(0,0,0);
  x022_actor_run_script(0x42,0x6063b60);
  x022_actor_wait_script(0x42);
  x022_wait(0x1e);
  s1st_sound_cmd(0xf3);
  s1st_wait_frames(3);
  x022_actor_sprite_mode(0x3e,0);
  x022_portrait_preload(0x3d);
  x022_wait(0x3c);
  x022_portrait_preload(0x3e);
  x022_camera_yaw_to(0xaa0000,0x3c);
  x022_camera_set_speed(0x20000,0x10000);
  x022_camera_move(0x18b0000,0xffe00000,0x4640000,1);
  x022_wait(0x50);
  x022_actor_set_anim(0x3e,4);
  x022_actor_wait_anim(0x3e);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_actor_wait_script(0x3d);
  x022_actor_turn_toward(0x3d,0x3e);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x3e,0x3d);
  x022_actor_set_anim(0x3e,4);
  x022_say(0x3e,0x80);
  x022_portrait_preload(7);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_actor_balloon(0x3d,8);
  x022_wait(0x14);
  x022_actors_face_each_other(0x3d,7);
  x022_wait(10);
  x022_actor_set_anim(0x3d,3);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_wait(10);
  x022_actor_turn_toward(0x3d,0x3e);
  x022_actor_turn_toward(7,0x3e);
  x022_wait(10);
  x022_actor_set_anim(7,3);
  x022_say(7,0x80);
  x022_actor_boing(0x3e,2);
  x022_actor_wait_script(0x3e);
  x022_say(0x3e,0x80);
  x022_portrait_preload(0x1f);
  x022_actor_boing(0x1f,2);
  x022_actor_wait_script(0x1f);
  x022_wait(0xf);
  x022_say(0x1f,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x3e,0x1f);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_actor_boing(7,1);
  x022_actor_wait_script(7);
  x022_wait(10);
  x022_actor_turn_toward(7,0x1f);
  x022_actor_balloon(7,7);
  x022_wait(0x14);
  x022_actor_turn_toward(0x1f,7);
  x022_wait(0x14);
  x022_actor_turn_toward(0x1f,0x3e);
  x022_actor_balloon(0x1f,8);
  x022_wait(0x14);
  x022_actor_set_anim(0x1f,4);
  x022_actor_wait_anim(0x1f);
  x022_say(0x1f,0x80);
  iVar2 = x022_face_status(0xd2);
  if (iVar2 != -1) {
    x022_face_prefetch(0xd2);
  }
  x022_actor_boing(0x3e,3);
  x022_actor_wait_script(0x3e);
  x022_wait(0x14);
  x022_actor_set_anim(0x3e,4);
  x022_actor_wait_anim(0x3e);
  x022_actor_set_anim(0x3e,4);
  x022_actor_wait_anim(0x3e);
  x022_actor_set_anim(0x3e,4);
  x022_say(0x3e,0x80);
  x022_say_face(-1,0x80,0xd2);
  x022_portrait_preload(0x3d);
  x022_actor_boing(7,2);
  x022_actor_boing(0x3d,2);
  x022_actor_boing(0x1f,2);
  x022_actor_boing(0x3e,2);
  x022_actor_wait_script(0x3e);
  x022_wait(10);
  x022_actor_turn_to(7,-0x8000);
  x022_actor_turn_to(0x3d,-0x8000);
  x022_actor_turn_to(0x1f,-0x8000);
  x022_actor_turn_to(0x3e,-0x8000);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3d,7);
  x022_say(0x3d,0x80);
  x022_portrait_preload(0x1f);
  x022_actor_turn_toward(7,0x3d);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_actor_boing(0x1f,2);
  x022_actor_wait_script(0x1f);
  x022_actor_turn_toward(0x1f,0x3d);
  x022_say(0x1f,0x80);
  x022_actor_sprite_mode(0x3e,1);
  s1st_sound_cmd(0x221);
  x022_actor_run_script(0x3e,0x6063bc0);
  x022_actor_wait_script(0x3e);
  f_06060D1C();
  s1st_sound_cmd(599);
  x022_wait(0x14);
  x022_actor_boing(0x1f,1);
  x022_actor_wait_script(0x1f);
  x022_wait(0x1e);
  x022_actor_turn_toward(0x1f,0x3e);
  x022_wait(0x28);
  x022_actor_boing(0x1f,1);
  x022_actor_wait_script(0x1f);
  x022_say(0x1f,0x80);
  (*(volatile u8 *)0x06065E5C) = 1;
  x022_wait(0x1e);
  x022_actor_turn_toward(0x1f,0x3d);
  x022_say(0x1f,0x80);
  x022_actor_turn_toward(0x3d,0x1f);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(0xf);
  x022_actor_set_anim(0x1f,3);
  x022_actor_wait_anim(0x1f);
  x022_wait(10);
  x022_actor_turn_to(0x1f,-0x8000);
  x022_say(0x1f,0x80);
  x022_wait(10);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[10] = 0x4000;
  puVar1[1] = 0x7000;
  x022_camera_set_speed(0x240000,0x120000);
  x022_camera_move(0x1960000,0xffe00000,0x1950000,1);
  x022_camera_wait();
  x022_wait(0x1e);
  x022_say(0x3d,0x80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x1110;
  x022_camera_move(0x18b0000,0xffe00000,0x4b00000,1);
  x022_camera_wait();
  x022_wait(0x1e);
  x022_actor_boing(0x1f,2);
  x022_actor_wait_script(0x1f);
  x022_actor_turn_toward(0x1f,7);
  x022_say(0x1f,0x80);
  x002_prefetch_exit(3);
  x022_wait(10);
  x022_actor_turn_toward(7,0x1f);
  x022_wait(10);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_wait(10);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_flag_set(0xc04);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 3;
  x002_cutscene_end();
  return;
}

ORIG(0x0605F288) undefined4 f_0605F288(int param_1)
{
  x005_obj_move_to(param_1,*(int *)((*(volatile u32 *)0x06064188) + 0xc),0xffc00000,*(int *)((*(volatile u32 *)0x06064188) + 0x14));
  return 0;
}

ORIG(0x0605F30C) void f_0605F30C(void)
{
  undefined2 *puVar1;
  int iVar2;
  uint uVar3;
  
  x002_cutscene_begin();
  x022_load_char_sprites(0x6063cec,0x248000);
  s1st_load_wait();
  x022_actors_add(0x6063c5c);
  x022_actor_set_pos(7,0x1900000,0x16c0000);
  iVar2 = x022_actor_get(7);
  *(word *)(iVar2 + 8) = 0x8000;
  x022_actor_set_pos(0x3d,0x1700000,0x16c0000);
  iVar2 = x022_actor_get(0x3d);
  *(word *)(iVar2 + 8) = 0x6000;
  x022_actor_set_pos(0x43,0x1900000,0x12c0000);
  x022_actor_set_pos(0x3f,0x1900000,0x1ac0000);
  uVar3 = x002_force_nibble_get(0xa8);
  if ((uVar3 & 7) == 0) {
    x022_actor_set_pos(0x2a,0x10000000,0x10000000);
  }
  uVar3 = x002_force_nibble_get(0xac);
  if ((uVar3 & 7) == 0) {
    x022_actor_set_pos(0x2b,0x10000000,0x10000000);
  }
  iVar2 = x022_actor_get(0x44);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 2;
  iVar2 = x022_actor_get(0x44);
  *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) | 0x40;
  iVar2 = x022_actor_get(0x45);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 2;
  iVar2 = x022_actor_get(0x45);
  *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) | 0x40;
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x8000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  x022_camera_move(0x1900000,0xffe00000,0x1460000,0);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(0x1e);
  f_0605F4D4();
  f_0605FDD8();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 5;
  x002_cutscene_end();
  return;
}

ORIG(0x0605F4D4) void f_0605F4D4(void)
{
  int iVar1;
  
  (*(volatile u32 *)0x06023B04) = 0x9af;
  x022_actor_boing(0x43,2);
  x022_actor_wait_script(0x43);
  x022_wait(0x14);
  iVar1 = x002_flag_test(0xc09);
  if (iVar1 != 0) {
    x022_say(0x43,0x80);
    x022_wait(0x14);
  }
  iVar1 = x022_actor_get(0x44);
  *(dword *)(iVar1 + 0x1c) = 0x18000;
  iVar1 = x022_actor_get(0x44);
  *(dword *)(iVar1 + 0x20) = 0x30000;
  iVar1 = x022_actor_get(0x44);
  *(dword *)(iVar1 + 0x24) = 0x18000;
  x022_actor_set_anim(0x44,0);
  iVar1 = x022_actor_get(0x3f);
  if (iVar1 != 0) {
    x022_actor_set_pos(0x44,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
  }
  x022_actor_set_anim(0x44,1);
  s1st_sound_cmd(0x21f);
  x022_wait(10);
  x022_actor_set_pos(0x3f,0x10000000,0x10000000);
  x022_wait(0x14);
  s1st_sound_cmd(0x220);
  x022_actor_set_pos(0x44,0x10000000,0x10000000);
  x022_actor_boing(0x28,2);
  x022_actor_wait_script(0x28);
  x022_actor_turn_to(0x28,-0x1000);
  x022_wait(0x1e);
  x022_actor_boing(0x28,1);
  x022_actor_wait_script(0x28);
  (*(volatile u32 *)0x06023B04) = 0x9b0;
  x022_say(0x28,0x80);
  x022_actor_run_script_arg(7,0,0x606357c);
  x022_actor_run_script_arg(0x20,-0x2000,0x606357c);
  x022_actor_run_script_arg(0x2a,0x1000,0x606357c);
  x022_actor_run_script_arg(0x2b,0x1000,0x606357c);
  x022_actor_run_script_arg(0x1f,-0x2000,0x606357c);
  x022_actor_run_script_arg(0x3d,0x1000,0x606357c);
  x022_wait(0x14);
  x022_actor_run_script(7,0x6063578);
  x022_actor_run_script(0x20,0x6063578);
  x022_actor_run_script(0x2a,0x6063578);
  x022_actor_run_script(0x2b,0x6063578);
  x022_actor_run_script(0x1f,0x6063578);
  x022_actor_run_script(0x3d,0x6063578);
  s1st_sound_cmd(0x284);
  s1st_task_add(FN(0x06060CD0),0x100);
  f_06061CCC(0x4000,0x6063d04);
  x022_wait(0x1e);
  x022_actor_boing(7,2);
  x022_actor_boing(0x1f,2);
  x022_actor_boing(0x20,2);
  x022_actor_boing(0x28,2);
  x022_actor_boing(0x2a,2);
  x022_actor_boing(0x2b,2);
  x022_actor_boing(0x3d,2);
  x022_wait(0xaa);
  s1st_task_add(FN(0x06060C6C),0x100);
  x022_wait(0x3c);
  x022_actor_run_script_arg(7,0x6000,0x606357c);
  x022_actor_run_script_arg(0x20,0x6000,0x606357c);
  x022_actor_run_script_arg(0x2a,0x6000,0x606357c);
  x022_actor_run_script_arg(0x2b,0x6000,0x606357c);
  x022_actor_run_script_arg(0x1f,0x6000,0x606357c);
  x022_actor_run_script_arg(0x3d,0x6000,0x606357c);
  x022_actor_run_script_arg(0x28,0x6000,0x606357c);
  x022_wait(0x96);
  x022_actor_run_script(7,0x6063578);
  x022_actor_run_script(0x20,0x6063578);
  x022_actor_run_script(0x2a,0x6063578);
  x022_actor_run_script(0x2b,0x6063578);
  x022_actor_run_script(0x1f,0x6063578);
  x022_actor_run_script(0x3d,0x6063578);
  x022_actor_run_script(0x28,0x6063578);
  x022_actor_boing(0x20,2);
  x022_actor_wait_script(0x20);
  x022_say(0x20,0x80);
  x022_say_face(-1,0x80,0xda);
  x022_actor_run_script(7,0x60637c0);
  x022_wait(7);
  x022_actor_run_script(0x20,0x6063590);
  x022_wait(5);
  x022_actor_run_script(0x2a,0x60637c0);
  x022_actor_run_script(0x2b,0x60637c0);
  x022_wait(3);
  x022_actor_run_script(0x1f,0x6063590);
  x022_wait(7);
  x022_actor_run_script(0x28,0x60637c0);
  x022_wait(5);
  x022_actor_run_script(0x3d,0x6063590);
  x022_actor_wait_script(0x3d);
  x022_actor_set_pos(0x3e,0x1b00000,0x12c0000);
  s1st_sound_cmd(0xfb);
  s1st_sound_cmd(0x22d);
  x022_actor_run_script(0x3e,0x606360c);
  x022_actor_wait_script(0x3e);
  x022_wait(10);
  x022_actor_run_script_tgt(7,0x1003e,0x60636ec);
  x022_actor_run_script_tgt(0x20,0x1003e,0x60636ec);
  x022_actor_run_script_tgt(0x2a,0x1003e,0x60636ec);
  x022_actor_run_script_tgt(0x2b,0x1003e,0x60636ec);
  x022_actor_run_script_tgt(0x1f,0x1003e,0x60636ec);
  x022_actor_run_script_tgt(0x3d,0x1003e,0x60636ec);
  x022_actor_run_script_tgt(0x28,0x1003e,0x60636ec);
  x022_wait(0x14);
  x022_actor_run_script(7,0x6063578);
  x022_actor_run_script(0x20,0x6063578);
  x022_actor_run_script(0x2a,0x6063578);
  x022_actor_run_script(0x2b,0x6063578);
  x022_actor_run_script(0x1f,0x6063578);
  x022_actor_run_script(0x3d,0x6063578);
  x022_actor_run_script(0x28,0x6063578);
  x022_actor_boing(7,1);
  x022_actor_boing(0x20,1);
  x022_actor_boing(0x2a,1);
  x022_actor_boing(0x2b,1);
  x022_actor_boing(0x1f,1);
  x022_actor_boing(0x28,1);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_wait(0x14);
  x022_actor_boing(0x43,2);
  x022_actor_wait_script(0x43);
  x022_wait(0x14);
  x022_say(0x43,0x80);
  x022_wait(5);
  x022_actor_boing(0x3e,1);
  x022_actor_wait_script(0x3e);
  x022_wait(10);
  x022_actor_turn_toward(0x3e,0x43);
  x022_say(0x3e,0x200);
  x022_wait(10);
  x022_actor_boing(0x43,2);
  x022_actor_wait_script(0x43);
  x022_wait(0x14);
  x022_say(0x43,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x3e,4);
  x022_say(0x3e,0x80);
  x022_wait(0x14);
  x022_actor_set_speed(0x3e,0x20000,0x10000);
  x022_actor_turn_toward(0x3e,0x43);
  x022_actor_set_anim(0x3e,5);
  x022_actor_wait_anim(0x3e);
  x022_wait(10);
  x022_actor_boing(0x20,2);
  x022_actor_wait_script(0x20);
  x022_say(0x20,0x80);
  x022_wait(10);
  x022_actor_boing(0x3e,1);
  x022_actor_wait_script(0x3e);
  x022_wait(10);
  x022_actor_set_anim(0x3e,7);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_wait(10);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_wait(5);
  x022_actor_turn_toward(0x3d,7);
  x022_wait(5);
  x022_say_keep(0x3d,0x80);
  iVar1 = x022_ask_yes_no(7,0);
  if (iVar1 == 0) {
    x022_say(0x3e,0x80);
    x022_wait(10);
    x022_actor_set_anim(0x3e,9);
    x022_actor_wait_anim(0x3e);
    x022_wait(10);
    s1st_sound_cmd(0x24b);
    (*(volatile u32 *)0x06023AF4) = 3;
    x022_fade_color(0xff,0xff,0xff);
    s1st_fade_wait();
    s1st_sound_cmd(0);
    x022_actor_set_pos(0x3e,0x10000000,0x10000000);
    x022_actor_set_pos(0x43,0x10000000,0x10000000);
    (*(volatile u32 *)0x06023AF4) = 10;
    x022_fade_color(0,0,0);
    s1st_fade_wait();
    x002_flag_set(0xc05);
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9bb;
    x022_actor_boing(0x3e,1);
    x022_actor_wait_script(0x3e);
    x022_wait(10);
    x022_say(0x3e,0x80);
    iVar1 = x022_actor_get(0x45);
    *(dword *)(iVar1 + 0x1c) = 0x20000;
    iVar1 = x022_actor_get(0x45);
    *(dword *)(iVar1 + 0x20) = 0x40000;
    iVar1 = x022_actor_get(0x45);
    *(dword *)(iVar1 + 0x24) = 0x20000;
    x022_actor_set_anim(0x45,0);
    s1st_sound_cmd(0x25c);
    x022_actor_sprite_mode(0x3e,1);
    (*(volatile u32 *)0x06023AF4) = 0x3c;
    x022_fade_color(0x40,-0x20,0);
    s1st_fade_wait();
    x022_wait(0x3c);
    x022_actor_set_pos(0x45,0x1a00000,0x14c0000);
    x022_actor_set_anim(0x45,1);
    s1st_sound_cmd(0x21f);
    x022_actor_sprite_mode(0x3e,0);
    x022_wait(5);
    x022_actor_set_speed(0x1f,0xc0000,0x60000);
    x022_actor_set_speed(7,0xc0000,0x60000);
    iVar1 = x022_actor_get(0x1f);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
    x022_actor_set_anim(0x1f,2);
    x022_actor_walk_to(0x1f,0x1c00000,0x17e0000);
    x022_actor_wait_move(0x1f);
    x022_actor_set_anim(0x1f,1);
    x022_wait(1);
    iVar1 = x022_actor_get(0x1f);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
    iVar1 = x022_actor_get(7);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
    x022_actor_set_anim(7,2);
    x022_actor_walk_to(7,0x1800000,0x17e0000);
    x022_actor_wait_move(7);
    x022_actor_set_anim(7,1);
    x022_wait(1);
    iVar1 = x022_actor_get(7);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
    x022_wait(0x3c);
    x022_actor_set_anim(0x3e,9);
    x022_actor_wait_anim(0x3e);
    x022_wait(10);
    s1st_sound_cmd(0xfb);
    s1st_sound_cmd(0x24b);
    (*(volatile u32 *)0x06023AF4) = 3;
    x022_fade_color(0xff,0xff,0xff);
    s1st_fade_wait();
    s1st_sound_cmd(0);
    x022_actor_set_pos(0x3e,0x10000000,0x10000000);
    x022_actor_set_pos(0x43,0x10000000,0x10000000);
    x022_actor_set_pos(0x45,0x10000000,0x10000000);
    (*(volatile u32 *)0x06023AF4) = 10;
    x022_fade_color(0,0,0);
    s1st_fade_wait();
    x022_wait(0x3c);
    x022_actor_set_speed(7,0x20000,0x10000);
    x022_actor_set_anim(7,2);
    x022_actor_walk_to(7,0x1900000,0x16c0000);
    x022_actor_wait_move(7);
    x022_actor_set_anim(7,1);
    x022_actor_set_speed(0x1f,0x20000,0x10000);
    x022_actor_set_anim(0x1f,2);
    x022_actor_walk_to(0x1f,0x1b00000,0x16c0000);
    x022_actor_wait_move(0x1f);
    x022_actor_set_anim(0x1f,1);
  }
  s1st_sound_cmd(0xf3);
  x022_wait(0x28);
  (*(volatile u32 *)0x06023B04) = 0x9bc;
  x022_actor_boing(0x28,1);
  x022_actor_wait_script(0x28);
  x022_wait(10);
  x022_say(0x28,0x80);
  x022_say_face(-1,0x80,0xce);
  s1st_sound_cmd(0);
  x022_wait(10);
  x022_actor_boing(7,1);
  x022_actor_boing(0x20,1);
  x022_actor_boing(0x3d,1);
  x022_actor_boing(0x1f,1);
  x022_actor_boing(0x28,1);
  x022_actor_boing(0x2a,1);
  x022_actor_boing(0x2b,1);
  x022_actor_wait_script(0x2b);
  x022_wait(10);
  x022_say_face(-1,0x80,0xfd);
  return;
}

ORIG(0x0605FDD8) void f_0605FDD8(void)
{
  int iVar1;
  uint uVar2;
  
  x022_actor_run_script_arg(7,-0x8000,0x606357c);
  x022_actor_run_script_arg(0x3d,-0x8000,0x606357c);
  x022_actor_run_script_arg(0x1f,-0x8000,0x606357c);
  x022_actor_run_script_arg(0x2a,0x6000,0x606357c);
  x022_actor_run_script_arg(0x2b,0x6000,0x606357c);
  x022_actor_run_script_arg(0x28,-0x8000,0x606357c);
  x022_actor_run_script_arg(0x20,-0x8000,0x606357c);
  x022_wait(10);
  x022_actor_run_script(7,0x6063578);
  x022_actor_run_script(0x3d,0x6063578);
  x022_actor_run_script(0x1f,0x6063578);
  x022_actor_run_script(0x2a,0x6063578);
  x022_actor_run_script(0x2b,0x6063578);
  x022_actor_run_script(0x28,0x6063578);
  x022_actor_run_script(0x20,0x6063578);
  s1st_sound_cmd(0x21f);
  f_06061CCC(0x15e,0x6063d90);
  f_06061CCC(0x15d,0x6063dc0);
  f_06061D44(0x15d);
  s1st_sound_cmd(0x220);
  x022_wait(0x1e);
  x022_actor_set_speed(0x46,0x30000,0x10000);
  x022_actor_set_speed(0x47,0x30000,0x10000);
  x022_actor_set_speed(0x48,0x30000,0x10000);
  x022_actor_set_speed(0x49,0x30000,0x10000);
  x022_actor_run_script(0x46,0x6063df0);
  x022_actor_run_script(0x47,0x6063df0);
  x022_actor_run_script(0x48,0x6063df0);
  x022_actor_run_script(0x49,0x6063df0);
  x022_actor_wait_script(0x49);
  s1st_sound_cmd(0x24);
  x022_wait(0x3c);
  x022_actor_turn_toward(0x46,0x3d);
  x022_say(0x46,0x80);
  x022_wait(0xf);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_wait(10);
  x022_actor_boing(0x46,1);
  x022_actor_wait_script(0x46);
  x022_say(0x46,0x80);
  x022_wait(5);
  x022_actor_turn_toward(0x3d,0x46);
  x022_actor_set_anim(0x3d,3);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x46,3);
  x022_say(0x46,0x80);
  x022_actor_turn_toward(0x46,0x1f);
  x022_actors_face_each_other(7,0x1f);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3d,0x1f);
  x022_wait(0x14);
  x022_say(0x3d,0x80);
  x022_actor_set_anim(7,3);
  x022_actor_set_anim(0x1f,3);
  x022_actor_wait_anim(0x1f);
  x022_wait(10);
  x022_actor_turn_to(7,-0x8000);
  x022_actor_turn_to(0x1f,-0x8000);
  x022_actors_face_each_other(0x46,0x47);
  x022_wait(0x14);
  x022_actor_turn_toward(0x46,0x1f);
  x022_actor_turn_to(0x47,0);
  iVar1 = x002_flag_test(0xc09);
  if (iVar1 != 0) {
    x022_say(0x46,0x80);
  }
  x022_wait(10);
  x022_actor_set_anim(0x3d,3);
  (*(volatile u32 *)0x06023B04) = 0x9c5;
  x022_say(0x3d,0x80);
  x022_wait(0x14);
  x022_actor_set_anim(0x46,3);
  x022_say(0x46,0x80);
  x022_wait(10);
  x022_actor_set_anim(7,3);
  x022_actor_set_anim(0x3d,3);
  x022_actor_set_anim(0x1f,3);
  x022_actor_wait_anim(0x1f);
  x022_wait(0x28);
  x022_actor_boing(0x47,1);
  x022_actor_wait_script(0x47);
  x022_actor_set_anim(0x47,4);
  x022_say(0x47,0x80);
  x022_wait(5);
  x022_actor_boing(7,1);
  x022_actor_boing(0x3d,1);
  x022_actor_boing(0x1f,1);
  x022_actor_boing(0x20,1);
  x022_actor_boing(0x28,1);
  x022_actor_boing(0x2a,1);
  x022_actor_boing(0x2b,1);
  x022_actor_wait_script(0x2b);
  x022_wait(10);
  x022_actor_boing(0x46,1);
  x022_actor_wait_script(0x46);
  x022_wait(10);
  x022_actor_turn_toward(0x46,0x47);
  x022_say(0x46,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x47,0x46);
  x022_wait(10);
  x022_actor_set_anim(0x47,3);
  x022_actor_wait_anim(0x47);
  x022_say(0x47,0x80);
  x022_wait(5);
  x022_actor_boing(0x46,2);
  x022_actor_wait_script(0x46);
  x022_wait(10);
  x022_actor_turn_to(0x46,0);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_wait(10);
  x022_actor_balloon(0x3d,9);
  x022_wait(0xf);
  x022_actor_turn_toward(0x3d,0x47);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x47,0x3d);
  x022_wait(0x14);
  x022_actor_set_anim(0x47,4);
  x022_say(0x47,0x80);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_wait(0x14);
  x022_actor_boing(0x47,1);
  x022_actor_wait_script(0x47);
  x022_say(0x47,0x80);
  x022_wait(5);
  x022_actor_boing(0x20,1);
  x022_actor_wait_script(0x20);
  x022_wait(0x14);
  uVar2 = x002_force_nibble_get(0xa8);
  if ((uVar2 & 7) != 0) {
    x022_actor_set_anim(0x47,4);
    x022_say(0x47,0x80);
  }
  x022_actor_set_anim(0x47,4);
  (*(volatile u32 *)0x06023B04) = 0x9ce;
  x022_say(0x47,0x80);
  x022_wait(5);
  x022_actor_boing(7,1);
  x022_actor_boing(0x1f,1);
  x022_actor_boing(0x3d,1);
  x022_actor_boing(0x20,1);
  x022_actor_boing(0x28,1);
  x022_actor_boing(0x2a,1);
  x022_actor_boing(0x2b,1);
  x022_actor_wait_script(0x2b);
  x022_wait(0x28);
  x022_actor_set_anim(0x47,3);
  x022_actor_wait_anim(0x47);
  x022_say(0x47,0x80);
  x022_wait(5);
  x022_actor_boing(7,1);
  x022_actor_wait_script(7);
  x022_wait(0x14);
  x022_actor_turn_toward(0x47,0x46);
  x022_wait(0x14);
  x022_actor_turn_to(0x47,0);
  x022_wait(10);
  x022_actor_boing(0x47,1);
  x022_actor_wait_script(0x47);
  x022_wait(5);
  x022_say(0x47,0x80);
  x022_wait(0xf);
  x022_actor_boing(0x46,1);
  x022_actor_wait_script(0x46);
  x022_wait(10);
  x022_actor_turn_toward(0x46,0x47);
  x022_say(0x46,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x47,0x46);
  x022_actor_set_anim(0x47,3);
  x022_say(0x47,0x80);
  x022_wait(10);
  x022_actor_boing(0x46,1);
  x022_actor_wait_script(0x46);
  x022_wait(10);
  x022_actor_set_anim(0x46,3);
  x022_actor_wait_anim(0x46);
  x022_actor_set_anim(0x47,4);
  x022_actor_turn_toward(0x47,7);
  x022_actor_boing(0x47,2);
  x022_actor_wait_script(0x47);
  x022_say(0x47,0x80);
  x022_wait(10);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_actor_set_anim(0x3d,4);
  x022_say(0x3d,0x80);
  x022_actor_turn_toward(0x47,0x3d);
  x022_say(0x47,0x80);
  x022_actor_turn_toward(0x28,0x20);
  iVar1 = x002_flag_test(0xc09);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0xa0a;
  }
  x022_say(0x28,0x80);
  x022_wait(10);
  x022_actor_boing(0x47,1);
  x022_actor_wait_script(0x47);
  x022_actor_turn_to(0x47,0);
  (*(volatile u32 *)0x06023B04) = 0x9d7;
  x022_say(0x47,0x80);
  x022_portrait_preload(0x20);
  x022_actor_boing(0x20,1);
  x022_actor_boing(0x28,1);
  x022_actor_wait_script(0x28);
  x022_actor_run_script_tgt(0x20,0x10047,0x60636ec);
  x022_actor_run_script_tgt(0x28,0x10047,0x60636ec);
  x022_actor_balloon(0x20,9);
  x022_wait(0x1e);
  x022_say(0x20,0x80);
  x022_actor_set_speed(0x48,0xc0000,0x60000);
  x022_actor_set_speed(0x49,0xc0000,0x60000);
  x022_actor_run_script(0x48,0x6063e18);
  x022_actor_run_script(0x49,0x6063e18);
  x022_actor_wait_script(0x49);
  x022_wait(0x14);
  x022_say_keep(0x47,0x80);
  iVar1 = x022_ask_yes_no(7,0);
  if (iVar1 == 0) {
    x022_actor_set_anim(0x1f,4);
    x022_say(0x1f,0x80);
    x002_flag_set(0xc06);
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9db;
    x022_actor_set_anim(0x1f,4);
    x022_say(0x1f,0x80);
  }
  x022_wait(0xf);
  x022_actor_set_speed(0x48,0x30000,0x10000);
  x022_actor_set_speed(0x49,0x30000,0x10000);
  x022_actor_run_script(0x48,0x6063e40);
  x022_actor_run_script(0x49,0x6063e40);
  x022_actor_wait_script(0x49);
  (*(volatile u32 *)0x06023B04) = 0x9dc;
  x022_actor_turn_toward(0x3d,0x1f);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_actor_set_anim(0x3d,4);
  x022_say(0x3d,0x80);
  x022_actor_run_script(0x20,0x6063578);
  x022_actor_run_script(0x28,0x6063578);
  x022_wait(10);
  x022_actor_boing(0x20,1);
  x022_actor_wait_script(0x20);
  x022_actor_turn_toward(0x20,0x3d);
  x022_say(0x20,0x80);
  x022_actors_face_each_other(7,0x1f);
  x022_wait(10);
  x022_actor_set_anim(7,3);
  x022_actor_set_anim(0x1f,3);
  x022_actor_wait_anim(0x1f);
  x022_wait(10);
  x022_say(0x1f,0x80);
  x022_portrait_preload(0x46);
  x022_wait(5);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_actor_turn_toward(0x46,7);
  x022_actor_set_anim(0x46,3);
  x022_say(0x46,0x80);
  x022_actor_turn_toward(0x47,0x46);
  x022_say(0x47,0x80);
  x022_actor_boing(0x46,2);
  x022_actor_wait_script(0x46);
  x022_actor_turn_toward(0x46,0x47);
  x022_say(0x46,0x80);
  x022_actor_set_anim(0x47,3);
  x022_actor_wait_anim(0x47);
  x022_wait(0x14);
  x022_say(0x46,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x47,4);
  x022_actor_boing(0x47,1);
  x022_actor_wait_script(0x47);
  x022_say(0x47,0x80);
  x022_actor_boing(0x46,1);
  x022_actor_wait_script(0x46);
  x022_actor_balloon(0x46,8);
  x022_wait(0x1e);
  x022_actor_set_anim(0x47,3);
  x022_say(0x47,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x46,3);
  x022_say(0x46,0x80);
  x022_actor_set_anim(0x47,3);
  x022_actor_wait_anim(0x47);
  x022_say(0x47,0x80);
  x022_actor_balloon(0x46,6);
  x022_wait(0x3c);
  x022_actor_set_anim(0x46,3);
  x022_say(0x46,0x80);
  x022_actor_set_anim(0x47,4);
  x022_say(0x47,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x46,3);
  x022_actor_wait_anim(0x46);
  x022_wait(10);
  x022_actor_turn_to(0x46,0);
  x022_say(0x46,0x80);
  x022_portrait_preload(0x3d);
  x022_actors_face_each_other(0x46,0x47);
  x022_wait(0xf);
  x022_actor_set_anim(0x46,3);
  x022_actor_set_anim(0x47,3);
  x022_actor_wait_anim(0x47);
  x022_actor_turn_to(0x46,-0x8000);
  x022_actor_turn_to(0x47,-0x8000);
  x022_actor_set_speed(0x46,0x20000,0x10000);
  x022_actor_set_speed(0x47,0x20000,0x10000);
  x022_actor_run_script(0x46,0x6063e80);
  x022_actor_run_script(0x47,0x6063e80);
  x022_wait(3);
  x022_actor_set_speed(0x3d,0x80000,0x40000);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x1700000,0x14c0000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d,1);
  x022_actor_turn_toward(0x3d,0x47);
  x022_say(0x3d,0x80);
  x022_actor_run_script_tgt(7,0x10047,0x60636ec);
  x022_actor_run_script_tgt(0x1f,0x10047,0x60636ec);
  x022_actor_run_script_tgt(0x20,0x10047,0x60636ec);
  x022_actor_run_script_tgt(0x28,0x10047,0x60636ec);
  x022_actor_run_script_tgt(0x2a,0x10047,0x60636ec);
  x022_actor_run_script_tgt(0x2b,0x10047,0x60636ec);
  x022_actor_boing(0x47,1);
  x022_actor_wait_script(0x47);
  x022_wait(0xf);
  x022_say(0x47,0x80);
  x022_actor_run_script(7,0x6063578);
  x022_actor_run_script(0x1f,0x6063578);
  x022_actor_run_script(0x20,0x6063578);
  x022_actor_run_script(0x28,0x6063578);
  x022_actor_run_script(0x2a,0x6063578);
  x022_actor_run_script(0x2b,0x6063578);
  x022_actors_face_each_other(7,0x1f);
  x022_wait(10);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_actor_turn_to(0x47,-0x2000);
  x022_wait(10);
  x022_say(0x47,0x80);
  x022_actor_balloon(0x3d,8);
  x022_wait(0x28);
  x022_say(0x3d,0x80);
  x022_actor_turn_toward(0x46,0x1f);
  x022_actor_run_script_tgt(7,0x10047,0x60636ec);
  x022_actor_run_script_tgt(0x1f,0x10047,0x60636ec);
  x022_wait(10);
  x022_actor_set_anim(0x47,3);
  x022_actor_wait_anim(0x47);
  x022_wait(5);
  x022_say(0x47,0x80);
  x022_actor_boing(0x3d,2);
  x022_actor_wait_script(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_run_script(7,0x6063578);
  x022_actor_run_script(0x1f,0x6063578);
  x022_wait(10);
  x022_actor_set_anim(0x47,3);
  x022_actor_wait_anim(0x47);
  x022_say(0x47,0x80);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x1880000,0x12c0000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d,1);
  x022_say(0x3d,0x80);
  x022_actor_set_anim(0x47,3);
  x022_say(0x47,0x80);
  x022_actor_turn_toward(0x46,0x47);
  x022_wait(10);
  x022_actor_set_anim(0x46,3);
  x022_say(0x46,0x80);
  x022_wait(0xf);
  uVar2 = x002_force_nibble_get(0xac);
  if ((uVar2 & 7) != 0) {
    x022_actor_turn_toward(0x47,0x46);
    x022_say(0x47,0x80);
    x022_wait(10);
    x022_say(0x46,0x80);
  }
  x022_actor_turn_to(0x46,-0x8000);
  x022_actor_run_script(0x46,0x6063ea8);
  x022_actor_wait_script(0x46);
  x022_actor_turn_to(0x47,-0x2000);
  x022_actor_set_anim(0x47,3);
  (*(volatile u32 *)0x06023B04) = 0x9f6;
  x022_say(0x47,0x80);
  x022_actor_set_anim(0x47,2);
  x022_actor_walk_to(0x47,0x1a00000,0xdc0000);
  x022_actor_wait_move(0x47);
  x022_actor_set_anim(0x47,1);
  x022_actor_turn_toward(0x47,0x3d);
  x022_say(0x47,0x80);
  x022_actor_run_script(0x47,0x6063ea8);
  x022_actor_wait_script(0x47);
  x022_actor_turn_to(0x48,-0x6000);
  x022_actor_turn_to(0x49,0x2000);
  x022_wait(0xf);
  s1st_sound_cmd(0x21f);
  f_06061CCC(0x15e,0x6063dc0);
  f_06061CCC(0x15d,0x6063d90);
  f_06061D44(0x15d);
  s1st_sound_cmd(0xfb);
  s1st_sound_cmd(0x233);
  x022_actor_turn_to(0x48,0);
  x022_actor_turn_to(0x49,0);
  x022_wait(0x28);
  x022_actors_face_each_other(0x20,7);
  x022_actors_face_each_other(0x1f,0x28);
  x022_wait(0x14);
  x022_actor_turn_to(0x3d,-0x8000);
  x022_actor_set_anim(0x3d,5);
  (*(volatile u32 *)0x060640B8) = x022_actor_get(0x40);
  (*(volatile u32 *)0x060640BC) = x022_actor_get(0x41);
  *(undefined1 *)((*(volatile u32 *)0x060640B8) + 0x5d) = 0;
  *(undefined1 *)((*(volatile u32 *)0x060640BC) + 0x5d) = 0;
  x022_camrig_start();
  x022_camrig_bind((*(volatile u32 *)0x060640B8),(*(volatile u32 *)0x060640BC),0);
  x022_camrig_hold();
  s1st_wait_frames(1);
  x022_caminfo_track_off();
  x022_obj_move_frames((*(volatile u32 *)0x060640B8),0x1360000,0xff0b0000,0x2f0000,0x3c);
  x022_obj_move_frames((*(volatile u32 *)0x060640BC),0x1910000,0xfffc0000,0x1680000,0x3c);
  x022_obj_wait_move((*(volatile u32 *)0x060640BC));
  x022_actor_turn_toward(0x20,0x3d);
  x022_actor_turn_toward(7,0x3d);
  x022_actor_turn_toward(0x1f,0x3d);
  x022_actor_turn_toward(0x28,0x3d);
  x022_actor_turn_toward(0x2a,0x3d);
  x022_actor_turn_toward(0x2b,0x3d);
  x022_wait(0x14);
  x022_say(0x28,0x80);
  x022_portrait_preload(0x3d);
  x022_wait(0x14);
  x022_wait(10);
  x022_say(0x3d,0x200);
  x002_prefetch_exit(5);
  x022_wait(0x14);
  (*(volatile u32 *)0x06023AF4) = 0x78;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0x78);
  s1st_fade_wait();
  x022_camrig_stop();
  x002_flag_set(0x113);
  x002_flag_set(0x10f);
  s1st_sound_cmd(0xf0);
  (*(volatile u32 *)0x06023AF4) = 0x1e;
  x022_fade_color(0,0,0);
  s1st_fade_wait();
  x022_wait(0x1e);
  x003_msg_window(0xa09,0xa0,100,0x101);
  x022_wait(0x1e);
  /* (18 Dec 2026, syc12) the Synchronology (the owner's SYC11 "A)"): no S3 "Chapter 1 End" card or jingle;
   * the summary above shows, and what the card leaves is done (scene.h SYNC_OWN_END_CARD: flag 0x119, the heal and the save offer) */
  if (bank_sync_on()) SYNC_OWN_END_CARD(); else f_06062E6C(1,1);
  return;
}

ORIG(0x06060C6C) void f_06060C6C(void)
{
  int iVar1;
  
  iVar1 = (*(volatile u32 *)0x06064178);
  *(dword *)((*(volatile u32 *)0x06064178) + 0xc) = *(int *)((*(volatile u32 *)0x06064178) + 0xc) + 0x8000;
  *(int *)(iVar1 + 0x14) = *(int *)(iVar1 + 0x14) + -0x8000;
  *(dword *)(iVar1 + 0x3c) = 0x80000000;
  *(dword *)(iVar1 + 0x44) = 0x80000000;
  if ((int)0x3e80000 < *(int *)(iVar1 + 0xc)) {
    s1st_task_remove(FN(0x06060C6C));
    iVar1 = f_06061C34(0x4000);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
  }
  return;
}

ORIG(0x06060D1C) void f_06060D1C(void)
{
  int a0;
  int iVar1;
  
  iVar1 = 0;
  do {
    a0 = x005_obj_create(0x10c8,*(int *)((*(volatile u32 *)0x0606417C) + 0xc),*(int *)((*(volatile u32 *)0x0606417C) + 0x10),
                         *(int *)((*(volatile u32 *)0x0606417C) + 0x14));
    if (a0 != 0) {
      *(undefined1 *)(a0 + 0x5d) = 0;
      *(undefined1 *)(a0 + 0x61) = 0;
      *(byte *)(a0 + 0x62) = *(byte *)(a0 + 0x62) | 2;
      *(byte *)(a0 + 0x5c) = *(byte *)(a0 + 0x5c) | 0x40;
      *(dword *)(a0 + 0x34) = 0xa0000;
      *(dword *)(a0 + 0x38) = 0x20000;
      *(undefined2 *)(a0 + 0x68) = 0;
      x005_obj_set_script(a0,0x6063ed0);
      iVar1 = iVar1 + 1;
    }
  } while (iVar1 < 0x31);
  return;
}

ORIG(0x06060E80) void f_06060E80(void)
{
  int iVar1;
  int iVar2;
  
  iVar1 = x022_actor_get(0x3f);
  iVar2 = s1st_cos((int)(*(volatile u16 *)0x060640C2));
  iVar2 = s1st_slMulFX(iVar2,0xfff80000);
  *(dword *)(iVar1 + 0x10) = iVar2 - 0x300000;
  iVar1 = x022_actor_get(0x3f);
  iVar2 = x022_actor_get(0x3f);
  *(undefined4 *)(iVar1 + 0x40) = *(undefined4 *)(iVar2 + 0x10);
  (*(volatile u16 *)0x060640C2) = (*(volatile u16 *)0x060640C2) + 0x222;
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605F17C(void);

ORIG(0x0605F17C) void f_0605F17C(void)
{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar1 = s1st_rand_n(100);
  if (iVar1 < 0x50) {
    iVar1 = s1st_rand16();
    iVar4 = (iVar1 % 0x80 + 0x3f0) * 0x10000;
    iVar1 = s1st_rand16();
    iVar3 = (iVar1 % 0x80 + -0x98) * 0x10000;
    iVar1 = s1st_rand16();
    iVar1 = x005_obj_create(0x1191,(iVar1 % 0x80 + 0x138) * 0x10000,iVar3,iVar4);
    if (iVar1 != 0) {
      *(undefined1 *)(iVar1 + 0x5d) = 0;
      *(undefined1 *)(iVar1 + 0x61) = 0;
      *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
      *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
      *(dword *)(iVar1 + 0x34) = 0x80000;
      *(dword *)(iVar1 + 0x38) = 0x10000;
      *(undefined2 *)(iVar1 + 0x68) = 0;
      *(dword *)(iVar1 + 0x70) = FN(0x0605F2D8);
      x005_obj_set_script(iVar1,0x6063c20);
    }
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_06060CD0(void);

ORIG(0x06060CD0) void f_06060CD0(void)
{
  int iVar1;
  int iVar2;
  
  iVar2 = s1st_cos((int)(*(volatile s16 *)0x060640C0));
  iVar1 = (*(volatile u32 *)0x06064178);
  if (iVar2 < 0) {
    iVar2 = iVar2 + 3;
  }
  *(int *)((*(volatile u32 *)0x06064178) + 0x10) = *(int *)((*(volatile u32 *)0x06064178) + 0x10) + (iVar2 >> 2);
  *(dword *)(iVar1 + 0x40) = 0x80000000;
  (*(volatile u16 *)0x060640C0) = (*(volatile u16 *)0x060640C0) + 0x200;
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
undefined4 f_06060DA0(int param_1);

ORIG(0x06060DA0) undefined4 f_06060DA0(int param_1)
{
  int iVar1;
  int iVar7;
  int iVar8;
  
  iVar1 = s1st_rand16();
  iVar7 = *(int *)((*(volatile u32 *)0x0606417C) + 0x14) + (iVar1 % 0x80 + -0x60) * 0x10000;
  iVar1 = s1st_rand16();
  iVar8 = *(int *)((*(volatile u32 *)0x0606417C) + 0x10) + (iVar1 % 0x80 + -0x40) * 0x10000;
  iVar1 = s1st_rand16();
  x005_obj_move_to(param_1,*(int *)((*(volatile u32 *)0x0606417C) + 0xc) + (iVar1 % 0x80 + -0x40) * 0x10000,
                   iVar8,iVar7);
  return 0;
}


/* tasks drawing one of the file's VDP1 command lists, each with its own list (the title card's stile and "End"
 * mark: lib_town3.c's sc_card_task adds them), so the scene's own code rather than a library block */

ORIG(0x06062DE8) void sc_card_stile_draw(void)
{
    s1st_05544(0x06064138, MEM32(0x06023A18) + 0xA0000);
}

ORIG(0x06062E10) void sc_card_end_draw(void)
{
    s1st_05544(0x06064158, MEM32(0x06023A18) + 0xA0000);
}
