/* X1DST_C.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x008_texts_free ((s32 (*)())0x06054590)
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0605FA54 ((s32 (*)())FN(0x0605FA54))
#define f_0605FF38 ((s32 (*)())FN(0x0605FF38))
#define f_06060010 ((s32 (*)())FN(0x06060010))
#define f_06060EF4 ((s32 (*)())FN(0x06060EF4))
#define f_06061E90 ((s32 (*)())FN(0x06061E90))
#define f_06061F08 ((s32 (*)())FN(0x06061F08))
#define f_06061F40 ((s32 (*)())FN(0x06061F40))
#define f_06061F88 ((s32 (*)())FN(0x06061F88))
int f_0605E06C(void);
void f_0605E168(void);
void f_0605E25C(void);
undefined4 f_0605E2CC(void);
void f_0605E480(void);
int f_0605F234(void);
void f_0605FB28(int *param_1,int param_2);
void f_0605FB78(void);
void f_0605FD54(void);
void f_0605FF64(int param_1,int param_2);
undefined4 f_06060438(int param_1);

ORIG(0x0605E06C) int f_0605E06C(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3d,7);
  f_06060EF4(0x3d,0x9f1);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E168) void f_0605E168(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actors_face_each_other(7,0x43);
  (*(volatile u32 *)0x06023B04) = 0x9b4;
  x022_say_keep(0x43,0x80);
  iVar1 = x022_ask_yes_no(7,0);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9b5;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9b6;
  }
  x022_say(0x43,0x80);
  x022_actor_turn_to(0x43,-0x8000);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E25C) void f_0605E25C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actors_face_each_other(0x2b,7);
  (*(volatile u32 *)0x06023B04) = 0x9e5;
  x022_say_keep(0x2b,0x80);
  iVar1 = x022_ask_yes_no(7,0);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9e6;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9e7;
  }
  x022_say(0x2b,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E2CC) undefined4 f_0605E2CC(void)
{
  word wVar1;
  int iVar2;
  uint uVar3;
  code *pcVar4;
  
  x002_cutscene_begin();
  (*(volatile u8 *)0x060B88DF) = 0x31;
  (*(volatile u8 *)0x060B849F) = 0x11;
  (*(volatile u8 *)0x060B84A0) = 0x11;
  f_06061E90(0x39,0x6063cb8);
  f_06061F08(0x39);
  iVar2 = x002_flag_test(0x3d4);
  if (iVar2 == 0) {
    wVar1 = 0x202;
LAB_0605e35e:
    x002_flag_set((int)(short)wVar1);
  }
  else {
    iVar2 = x002_flag_test(0xc15);
    if (iVar2 != 0) {
      x022_set_talk(0x6063ed4);
      (*(volatile u8 *)0x060B87DF) = 0x15;
      f_06061E90(0x39,0x6063c90);
      f_06061F08(0x39);
      f_06061F40(0x15f,0x4400000,0x3f00000);
      f_06061F40(0x160,0x4300000,0x3f00000);
      f_06061F40(0x161,0x4500000,0x3f00000);
      f_06061F40(0x162,0x4400000,0x3f00000);
      f_06061F88(0x162);
      wVar1 = 0x201;
      goto LAB_0605e35e;
    }
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 3) {
    pcVar4 = (code *)FN(0x0605E480);
  }
  else {
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 4) {
      iVar2 = x022_actor_get(0x3e);
      *(undefined1 *)(iVar2 + 0x5c) = 0;
      uVar3 = x002_force_nibble_get(0xac);
      if ((uVar3 & 7) != 0) {
        x022_actor_set_pos(0x2b,0x10000000,0x10000000);
      }
      uVar3 = x002_force_nibble_get(0xb4);
      if ((uVar3 & 7) != 0) {
        x022_actor_set_pos(0x2d,0x10000000,0x10000000);
      }
      goto LAB_0605e3ea;
    }
    f_06061F40(0x15f,0x4400000,0x3f00000);
    f_06061F40(0x160,0x4300000,0x3f00000);
    f_06061F40(0x161,0x4500000,0x3f00000);
    f_06061F40(0x162,0x4400000,0x3f00000);
    pcVar4 = (code *)FN(0x0605F234);
  }
  (*pcVar4)();
  *(undefined2 *)((*(volatile u32 *)0x0602A054) + 0x12) = 2;
LAB_0605e3ea:
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E480) void f_0605E480(void)
{
  u32 pipe_frame[27];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  uint uVar2;
  
  (*(dword *)((u8 *)pipe_frame + 0x3C)) = 0x97d;
  (*(int *)((u8 *)pipe_frame + 0x40)) = 4;
  (*(undefined4 *)((u8 *)pipe_frame + 0x0)) = 0x1f;
  (*(undefined4 *)((u8 *)pipe_frame + 0x4)) = 0x3e;
  (*(undefined4 *)((u8 *)pipe_frame + 0x8)) = 0x20;
  (*(undefined4 *)((u8 *)pipe_frame + 0xC)) = 0x28;
  (*(undefined4 *)((u8 *)pipe_frame + 0x10)) = 0x2c;
  (*(undefined4 *)((u8 *)pipe_frame + 0x14)) = 0x2b;
  (*(undefined4 * *)((u8 *)pipe_frame + 0x44)) = &(*(undefined4 *)((u8 *)pipe_frame + 0x18));
  (*(undefined4 *)((u8 *)pipe_frame + 0x30)) = 0x400;
  (*(undefined4 *)((u8 *)pipe_frame + 0x20)) = 0x420;
  (*(undefined4 *)((u8 *)pipe_frame + 0x18)) = 0x400;
  (*(undefined4 *)((u8 *)pipe_frame + 0x1C)) = 0x3b0;
  (*(undefined4 *)((u8 *)pipe_frame + 0x28)) = 0x3e0;
  (*(undefined4 *)((u8 *)pipe_frame + 0x34)) = 0x390;
  (*(undefined4 *)((u8 *)pipe_frame + 0x38)) = 0;
  (*(undefined4 *)((u8 *)pipe_frame + 0x24)) = (*(undefined4 *)((u8 *)pipe_frame + 0x1C));
  (*(undefined4 *)((u8 *)pipe_frame + 0x2C)) = (*(undefined4 *)((u8 *)pipe_frame + 0x1C));
  iVar1 = x002_flag_test(0xc14);
  if (iVar1 == 0) {
    x002_flag_set(0xc14);
    x022_load_char_sprites(0x6063f70,0x25d000);
    s1st_load_wait();
    x022_actors_add(0x6063f84);
    x022_actor_set_pos(0x3d,0x3f00000,0x4500000);
    x022_actor_set_pos(0x2d,0x4100000,0x4500000);
    x022_actor_set_pos(0x2b,0x3500000,0x4500000);
    x022_portrait_preload(0x3d);
    x022_portrait_preload(0x3e);
    x022_portrait_preload(0x20);
    (*(volatile u32 *)0x06023B04) = 0x966;
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    x022_say(0x3d,0x80);
    x022_actor_set_anim(7,3);
    x022_actor_wait_anim(7);
    x022_camera_yaw_to(0x14a0000,0x3c);
    x022_camera_move(0x3f00000,-1,0x4100000,1);
    x022_actor_set_anim(7,2);
    x022_actor_walk_to(7,0x4000000,0x3d00000);
    x022_actor_wait_move(7);
    x022_actor_set_anim(7,1);
    x022_wait(0x14);
    x022_camera_wait_rotate();
    x022_camera_set_speed(0x20000,0x10000);
    f_0605FA54((*(undefined4 * *)((u8 *)pipe_frame + 0x44)),&(*(undefined4 *)((u8 *)pipe_frame + 0x0)),0,(*(int *)((u8 *)pipe_frame + 0x40)));
    x022_wait(0x14);
    x022_actor_set_anim(0x3e,3);
    x022_say(0x3e,0x80);
    x022_actor_wait_anim_id(0x3e,3);
    x022_actor_set_anim(0x3d,3);
    x022_say(0x3d,0x80);
    x022_actor_wait_anim_id(0x3d,3);
    x022_actor_balloon(0x28,8);
    x022_actor_set_anim(0x3e,(*(int *)((u8 *)pipe_frame + 0x40)));
    x022_say(0x3e,0x80);
    x022_actor_wait_anim_id(0x3e,(*(int *)((u8 *)pipe_frame + 0x40)));
    x022_wait(0x14);
    x022_actor_boing(0x28,1);
    x022_actor_wait_script(0x28);
    x022_actor_boing(0x28,1);
    x022_say(0x28,0x80);
    x022_actor_wait_script(0x28);
    x022_actor_boing(0x20,1);
    x022_actor_wait_script(0x20);
    x022_actor_set_anim(0x20,(*(int *)((u8 *)pipe_frame + 0x40)));
    x022_actor_wait_anim(0x20);
    x022_actor_turn_toward(0x20,7);
    x022_say_keep(0x20,0x80);
    iVar1 = x022_ask_yes_no(7,0);
    if (iVar1 == 0) {
      x022_actor_set_anim(0x3d,3);
      x022_say(0x3d,0x80);
      x022_actor_wait_anim_id(0x3d,3);
      (*(volatile u32 *)0x06023B04) = 0x96e;
    }
    else {
      (*(volatile u32 *)0x06023B04) = 0x96d;
      x022_actor_set_anim(0x3d,(*(int *)((u8 *)pipe_frame + 0x40)));
      x022_say(0x3d,0x80);
      x022_actor_wait_anim_id(0x3d,(*(int *)((u8 *)pipe_frame + 0x40)));
    }
    x022_actor_boing(0x1f,1);
    x022_actor_wait_script(0x1f);
    x022_actor_turn_toward(0x1f,0x3e);
    x022_actor_balloon(0x1f,8);
    x022_actor_turn_toward(0x3e,0x1f);
    x022_actor_boing(0x3e,1);
    x022_actor_wait_script(0x3e);
    x022_actor_balloon(0x3e,8);
    x022_wait(0x14);
    x022_actor_turn_toward(0x3e,0x3d);
    x022_actor_turn_toward(0x1f,0x3d);
    x022_say(0x3e,0x80);
    x022_actor_set_anim(0x3d,3);
    x022_actor_wait_anim(0x3d);
    x022_actor_turn_to(0x3d,-0x2000);
    x022_wait(0x1e);
    x022_actor_turn_to(0x3d,-0x8000);
    x022_wait(5);
    x022_actor_turn_to(0x3d,0x2000);
    x022_wait(0x1e);
    x022_actor_turn_toward(0x3d,0x3e);
    x022_actor_set_anim(0x3d,3);
    x022_say(0x3d,0x80);
    x022_actor_wait_anim_id(0x3d,3);
    x022_actor_boing(0x1f,1);
    x022_say(0x1f,0x80);
    x022_actor_wait_script(0x1f);
    x022_actor_set_anim(0x3d,3);
    x022_say(0x3d,0x80);
    x022_actor_wait_anim_id(0x3d,3);
    x022_actor_boing(0x3e,1);
    x022_actor_wait_script(0x3e);
    x022_actor_set_anim(0x3e,4);
    x022_say(0x3e,0x80);
    x022_actor_wait_anim_id(0x3e,4);
    x022_actor_boing(0x3d,2);
    x022_actor_wait_script(0x3d);
    x022_say(0x3d,0x80);
    x022_actor_boing(0x28,1);
    x022_say(0x28,0x80);
    x022_actor_wait_script(0x28);
    x022_actor_set_anim(0x3d,3);
    x022_say(0x3d,0x80);
    x022_actor_wait_anim_id(0x3d,3);
    x022_actor_boing(0x20,1);
    x022_actor_wait_script(0x20);
    x022_actor_set_anim(0x20,4);
    x022_say(0x20,0x80);
    x022_actor_wait_anim_id(0x20,4);
    x022_actor_set_anim(0x1f,4);
    x022_say(0x1f,0x80);
    x022_actor_wait_anim_id(0x1f,4);
    x022_actor_turn_toward(0x3d,0x1f);
    x022_actor_set_anim(0x3d,3);
    x022_actor_wait_anim(0x3d);
    x022_actor_turn_toward(0x3d,0x2d);
    x022_wait(0x14);
    x022_actor_turn_toward(0x2d,0x3d);
    x022_actor_set_anim(0x2d,3);
    x022_actor_wait_anim(0x2d);
    x022_actor_turn_toward(0x2d,0x1f);
    x022_say(0x2d,0x80);
    x022_wait(0x14);
    x022_actors_face_each_other(0x1f,7);
    x022_wait(0x14);
    x022_actor_turn_toward(7,0x2d);
    x022_actor_turn_toward(0x1f,0x2d);
    x022_actor_set_anim(7,3);
    x022_actor_set_anim(0x1f,3);
    x022_actor_wait_anim(0x1f);
    x022_actors_face_each_other(0x3d,0x2d);
    x022_wait(0x14);
    x022_actor_turn_toward(0x2d,7);
    x022_actor_turn_toward(0x3d,7);
    x022_actor_boing(0x3d,1);
    x022_say_keep(0x3d,0x80);
    iVar1 = x022_ask_yes_no(7,0);
    if (iVar1 == 0) {
      x022_say(0x3d,0x80);
      (*(volatile u32 *)0x06023B04) = 0x97c;
    }
    else {
      (*(volatile u32 *)0x06023B04) = 0x97b;
      x022_say(0x3d,0x80);
    }
    x022_actors_face_each_other(0x1f,7);
    x022_wait(10);
    x022_actor_set_anim(7,3);
    x022_actor_set_anim(0x1f,3);
    x022_actor_wait_anim(0x1f);
    x022_wait(10);
    x022_actor_turn_toward(7,0x3d);
    x022_actor_turn_toward(0x1f,0x3d);
    x022_wait(0x14);
    x022_actor_turn_toward(0x3d,0x2d);
    x022_actor_set_anim(0x3d,4);
    x022_actor_wait_anim(0x3d);
    x022_actor_turn_toward(0x2d,0x3d);
    x022_actor_set_anim(0x2d,4);
    x022_actor_wait_anim(0x2d);
    x022_say(0x2d,0x80);
    x022_actor_turn_toward(0x2d,7);
    s1st_sound_cmd(0xf0);
    x022_actor_set_anim(0x2b,2);
    x022_actor_walk_to(0x2b,0x3500000,0x4100000);
    x022_wait(2);
    x022_actor_set_anim(0x2c,2);
    x022_actor_walk_to(0x2c,0x3500000,0x4100000);
    x022_actor_wait_move(0x2b);
    x022_actor_set_anim(0x2b,2);
    x022_actor_walk_to(0x2b,0x3b00000,0x4100000);
    x022_actor_wait_move(0x2c);
    x022_actor_set_anim(0x2c,2);
    x022_actor_walk_to(0x2c,0x3900000,0x3f00000);
    x022_wait(0x14);
    x022_actor_boing(0x3d,1);
    x022_actor_wait_script(0x3d);
    x022_camera_wait();
    x022_actor_wait_move(0x2b);
    x022_actor_turn_toward(0x2b,0x3d);
    x022_actor_wait_move(0x2c);
    x022_actor_turn_toward(0x2c,0x2b);
    x022_actor_set_anim(0x2b,1);
    x022_actor_set_anim(0x2c,1);
    x022_actor_turn_toward(0x3d,0x2b);
    uVar2 = x002_force_nibble_get(0xa8);
    if ((uVar2 & 7) != 0) {
      (*(volatile u32 *)0x06023B04) = 0x991;
      (*(dword *)((u8 *)pipe_frame + 0x3C)) = 0x991;
    }
    s1st_sound_cmd(0x37);
    x022_actor_boing(0x2b,1);
    x022_say(0x2b,0x80);
    x022_actor_wait_script(0x2b);
    x022_actor_set_speed(0x3d,0x80000,0x40000);
    x022_actor_set_anim(0x3d,2);
    x022_actor_walk_to(0x3d,0x3f00000,0x42a0000);
    x022_actor_wait_move(0x3d);
    x022_actor_set_anim(0x3d,1);
    x022_actor_set_speed(0x3d,0x40000,0x20000);
    x022_actor_boing(0x3d,1);
    x022_say(0x3d,0x80);
    x022_actor_wait_script(0x3d);
    x022_actor_turn_toward(7,0x2b);
    x022_actor_turn_toward(0x1f,0x2b);
    x022_actor_turn_toward(0x3e,0x2b);
    x022_actor_turn_toward(0x20,0x2b);
    x022_actor_turn_toward(0x28,0x2b);
    x022_actor_balloon(0x2d,0);
    x022_actor_set_anim(0x2d,2);
    x022_actor_walk_to(0x2d,0x4100000,0x42a0000);
    x022_actor_wait_move(0x2d);
    x022_actor_set_anim(0x2d,1);
    x022_actor_boing(0x2d,1);
    x022_actor_wait_script(0x2d);
    x022_actor_turn_toward(0x2d,0x2b);
    x022_actor_set_anim(0x2d,4);
    x022_actor_wait_anim(0x2d);
    x022_wait(0x10);
    x022_actor_turn_toward(0x2d,0x3d);
    x022_say(0x2d,0x80);
    x022_actor_boing(0x2b,1);
    x022_actor_wait_script(0x2b);
    x022_actor_set_anim(0x2b,4);
    x022_say(0x2b,0x80);
    x022_actor_wait_anim_id(0x2b,4);
    x022_camera_move(0x3f00000,-1,0x4100000,1);
    x022_actor_balloon(7,8);
    x022_actor_balloon(0x20,8);
    x022_actor_balloon(0x3e,8);
    x022_actor_balloon(0x1f,8);
    x022_actor_balloon(0x28,8);
    x022_wait(0x14);
    x022_actor_boing(0x3e,1);
    x022_actor_wait_script(0x3e);
    x022_actor_turn_toward(0x3e,0x3d);
    x022_say(0x3e,0x80);
    x022_actor_turn_toward(0x2d,0x2b);
    x022_actor_set_anim(0x2d,4);
    x022_say(0x2d,0x80);
    x022_actor_wait_anim_id(0x2d,4);
    x022_actor_turn_toward(0x2b,0x2c);
    x022_wait(0x1e);
    x022_actor_turn_toward(0x2b,0x3d);
    x022_actor_set_anim(0x2b,4);
    x022_say(0x2b,0x80);
    x022_actor_wait_anim_id(0x2b,4);
    x022_actor_boing(0x20,2);
    x022_actor_boing(7,2);
    x022_actor_boing(0x1f,2);
    x022_actor_boing(0x28,2);
    x022_actor_boing(0x3e,2);
    x022_actor_wait_script(0x3e);
    x022_actor_turn_toward(7,0x3d);
    x022_actor_turn_toward(0x1f,0x3d);
    x022_actor_turn_toward(0x20,0x3d);
    x022_actor_turn_toward(0x3e,0x3d);
    x022_actor_turn_toward(0x28,0x3d);
    x022_say(0x1f,0x80);
    x022_actor_turn_toward(0x3d,0x1f);
    x022_actor_set_anim(0x3d,3);
    x022_actor_wait_anim(0x3d);
    x022_actor_boing(0x20,1);
    x022_say(0x20,0x80);
    x022_actor_wait_script(0x20);
    x022_actor_balloon(0x2c,9);
    x022_actor_set_anim(0x2c,2);
    x022_actor_walk_to(0x2c,0x3b00000,0x3f00000);
    x022_actor_wait_move(0x2c);
    x022_actor_set_anim(0x2c,1);
    x022_actor_turn_toward(0x2c,0x20);
    x022_actor_turn_toward(0x2b,0x20);
    x022_actor_boing(0x2c,1);
    x022_say(0x2c,0x80);
    x022_actor_wait_script(0x2c);
    x022_actor_boing(0x20,2);
    x022_actor_wait_script(0x20);
    x022_actor_set_anim(0x3d,4);
    x022_say(0x3d,0x80);
    x022_actor_wait_anim_id(0x3d,4);
    x022_actor_boing(0x2b,1);
    x022_actor_wait_script(0x2b);
    x022_actor_turn_toward(0x2b,0x3d);
    x022_say(0x2b,0x80);
    x022_actor_turn_toward(0x3d,0x2b);
    x022_actor_set_anim(0x3d,4);
    x022_say(0x3d,0x80);
    x022_actor_wait_anim_id(0x3d,4);
    x022_wait(10);
    x022_actor_set_anim(0x3d,3);
    x022_actor_wait_anim(0x3d);
    x022_wait(0x14);
    x022_actor_turn_toward(0x3d,7);
    x022_say_keep(0x3d,0x80);
    iVar1 = x022_ask_yes_no(7,0);
    if (iVar1 == 0) {
      x022_actor_set_anim(0x3d,3);
      x022_actor_wait_anim(0x3d);
      x022_actor_turn_toward(0x3d,0x2b);
      x022_say(0x3d,0x80);
      x022_actor_set_anim(0x2b,3);
      x022_actor_wait_anim(0x2b);
      (*(volatile u32 *)0x06023B04) = (*(dword *)((u8 *)pipe_frame + 0x3C)) + 0x12;
    }
    else {
      (*(volatile u32 *)0x06023B04) = (*(dword *)((u8 *)pipe_frame + 0x3C)) + 0xf;
      x022_actor_set_anim(0x3d,4);
      x022_actor_wait_anim(0x3d);
      x022_actor_turn_toward(0x3d,0x2b);
      x022_say(0x3d,0x80);
      x022_actor_set_anim(0x2b,3);
      x022_actor_wait_anim(0x2b);
      x022_actor_boing(0x2c,1);
      x022_say(0x2c,0x80);
      x022_actor_wait_script(0x2c);
      x022_actors_face_each_other(7,0x1f);
      x022_wait(0x14);
      x022_actor_set_anim(0x1f,4);
      x022_say(0x1f,0x80);
      x022_actor_wait_anim_id(0x1f,4);
      x022_wait(10);
      x022_actor_turn_toward(7,0x2b);
      x022_actor_set_anim(7,3);
      x022_actor_wait_anim(7);
    }
    x022_actor_turn_toward(0x3d,7);
    x022_actor_turn_toward(0x2d,7);
    s1st_sound_cmd(0);
    (*(int *)((u8 *)pipe_frame + 0x40)) = 5;
    uVar2 = x002_force_nibble_get(0xa8);
    if ((uVar2 & 7) == 0) {
      x022_actor_turn_toward(0x2b,7);
      x022_join_force(0x2b,1);
      (*(volatile u32 *)0x06023B04) = (*(dword *)((u8 *)pipe_frame + 0x3C)) + 0x13;
      x022_actor_turn_to(0x2b,-0x1000);
      x022_say(0x2b,0x80);
      x022_actor_turn_toward(0x2b,7);
      (*(int *)((u8 *)pipe_frame + 0x40)) = 6;
      (*(volatile u32 *)0x06023B04) = (*(dword *)((u8 *)pipe_frame + 0x3C)) + 0x12;
    }
    x022_actor_turn_toward(0x2c,7);
    x022_join_force(0x2c,1);
    x022_actor_turn_toward(0x2c,0x20);
    x022_say(0x2c,0x80);
    x002_play_scene_music();
    (*(volatile u32 *)0x06023B04) = 0x9a4;
    x022_actor_turn_toward(0x3e,0x3d);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x1000;
    x022_actor_boing(0x3e,1);
    x022_say(0x3e,0x80);
    x022_actor_wait_script(0x3e);
    x022_actor_turn_toward(0x3d,0x3e);
    x022_actor_turn_toward(7,0x3d);
    x022_actor_set_anim(0x3d,3);
    x022_say(0x3d,0x80);
    x022_actor_wait_anim_id(0x3d,3);
    x022_actor_turn_toward(0x1f,0x3d);
    x022_actor_boing(0x1f,1);
    x022_actor_wait_script(0x1f);
    x022_actor_set_anim(0x1f,3);
    x022_say(0x1f,0x80);
    x022_actor_wait_anim_id(0x1f,3);
    x022_actor_set_anim(0x2d,3);
    x022_say(0x2d,0x80);
    x022_actor_wait_anim_id(0x2d,3);
    x022_actors_face_each_other(7,0x1f);
    x022_wait(0x14);
    x022_actor_set_anim(7,3);
    x022_actor_set_anim(0x1f,3);
    x022_actor_wait_anim(0x1f);
    x022_actor_set_anim(0x2d,4);
    x022_say(0x2d,0x80);
    x022_actor_wait_anim_id(0x2d,4);
    x022_actor_turn_toward(7,0x3d);
    x022_actor_balloon(0x1f,6);
    x022_actor_boing(0x1f,1);
    x022_say(0x1f,0x80);
    x022_actor_wait_script(0x1f);
    x022_actor_turn_toward(0x1f,0x3e);
    x022_actor_set_anim(0x1f,3);
    x022_actor_wait_anim(0x1f);
    x022_actor_set_anim(0x3e,3);
    x022_say(0x3e,0x80);
    x022_actor_wait_anim_id(0x3e,3);
    x022_actor_set_anim(0x1f,3);
    x022_actor_wait_anim(0x1f);
    x022_actors_face_each_other(0x3e,7);
    x022_say(0x3e,0x80);
    x022_actor_boing(0x3d,1);
    x022_say(0x3d,0x80);
    x022_actor_wait_script(0x3d);
    x022_actor_turn_toward(0x3e,0x3d);
    x022_actor_set_anim(0x3e,3);
    x022_actor_wait_anim(0x3e);
    x022_actor_boing(0x28,1);
    x022_actor_set_anim(0x2b,3);
    x022_actor_set_anim(0x20,3);
    x022_actor_set_anim(0x3e,3);
    x022_actor_set_anim(7,3);
    x022_actor_set_anim(0x1f,3);
    x022_actor_wait_anim(0x1f);
    x022_wait(10);
    f_0605FB28(&(*(undefined4 *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x40)));
    x022_wait(0x14);
    x022_actor_set_anim(0x3d,3);
    x022_actor_wait_anim(0x3d);
    x022_actor_set_anim(0x3d,2);
    x022_actor_walk_to(0x3d,0x3f80000,0x4500000);
    x022_actor_walk_to(0x2d,0x4180000,0x4500000);
    x022_actor_wait_move(0x3d);
    x022_actor_set_anim(0x3d,2);
    x022_actor_walk_to(0x3d,0x3d00000,0x4500000);
    x022_actor_wait_move(0x3d);
    x022_actor_set_anim(0x3d,1);
    x022_actor_set_anim(0x3d,2);
    x022_actor_walk_to(0x3d,0x3d00000,0x4900000);
    x022_actor_wait_move(0x3d);
    x022_actor_set_anim(0x3d,1);
    x022_actor_set_anim(0x3d,2);
    x022_actor_walk_to(0x3d,0x3f00000,0x4900000);
    x022_actor_wait_move(0x3d);
    x022_actor_set_anim(0x3d,1);
    x022_actor_turn_to(0x3d,-0x8000);
    x022_actor_turn_to(0x2d,-0x8000);
    x022_actor_set_anim(0x3d,3);
    x022_actor_wait_anim(0x3d);
  }
  return;
}

ORIG(0x0605F234) int f_0605F234(void)
{
  u32 pipe_frame[27];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  uint uVar2;
  int pipe_r0;
  code *pcVar3;
  
  (*(undefined4 *)((u8 *)pipe_frame + 0x40)) = 0;
  (*(undefined4 *)((u8 *)pipe_frame + 0x0)) = 0x1f;
  (*(undefined4 *)((u8 *)pipe_frame + 0x4)) = 0x3e;
  (*(undefined4 *)((u8 *)pipe_frame + 0x8)) = 0x20;
  (*(undefined4 *)((u8 *)pipe_frame + 0xC)) = 0x2b;
  (*(undefined4 *)((u8 *)pipe_frame + 0x10)) = 0x2c;
  (*(undefined4 *)((u8 *)pipe_frame + 0x14)) = 0x3f0;
  (*(undefined4 *)((u8 *)pipe_frame + 0x18)) = 0x370;
  (*(undefined4 *)((u8 *)pipe_frame + 0x1C)) = 0x430;
  (*(undefined4 *)((u8 *)pipe_frame + 0x20)) = 0x360;
  (*(undefined4 *)((u8 *)pipe_frame + 0x24)) = 0x3d0;
  (*(undefined4 *)((u8 *)pipe_frame + 0x30)) = 0x340;
  (*(undefined4 *)((u8 *)pipe_frame + 0x34)) = 0x410;
  (*(undefined4 *)((u8 *)pipe_frame + 0x3C)) = 0;
  (*(undefined4 *)((u8 *)pipe_frame + 0x28)) = (*(undefined4 *)((u8 *)pipe_frame + 0x20));
  (*(undefined4 *)((u8 *)pipe_frame + 0x2C)) = (*(undefined4 *)((u8 *)pipe_frame + 0x14));
  (*(undefined4 *)((u8 *)pipe_frame + 0x38)) = (*(undefined4 *)((u8 *)pipe_frame + 0x30));
  iVar1 = x002_flag_test(0xc15);
  if (iVar1 == 0) {
    x002_flag_set(0xc15);
    iVar1 = x022_actor_get(0x3f);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = x022_actor_get(0x40);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = x022_actor_get(0x41);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = x022_actor_get(0x42);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x022_load_char_sprites(0x6063ffc,0x25d000);
    s1st_load_wait();
    x022_actors_add(0x606400c);
    uVar2 = x002_force_nibble_get(0xac);
    if ((uVar2 & 7) == 0) {
      x022_actor_set_pos(0x2b,0x4300000,0x3d00000);
      x022_actor_turn_to(0x2b,-0x8000);
      x022_actor_set_pos(0x2c,0x10000000,0x10000000);
      (*(undefined4 *)((u8 *)pipe_frame + 0x40)) = 3;
    }
    else {
      x022_actor_set_pos(0x2b,0x5100000,0x5100000);
      x022_actor_turn_to(0x2b,0);
      (*(undefined4 *)((u8 *)pipe_frame + 0x40)) = 5;
    }
    x022_actor_set_pos(0x3d,0x4100000,0x3d00000);
    x022_actor_set_pos(0x2d,0x3f00000,0x3d00000);
    x022_actor_turn_to(0x2d,-0x8000);
    x022_portrait_preload(0x3d);
    x022_portrait_preload(0x3e);
    x022_portrait_preload(0x20);
    (*(volatile u32 *)0x06023B04) = 0x9b8;
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    x022_say(0x3d,0x80);
    x022_camera_yaw_to(0x1400000,0x3c);
    x022_camera_move(0x3f00000,-1,0x3b00000,1);
    x022_wait(0x14);
    x022_actor_set_anim(7,2);
    x022_actor_walk_to(7,0x4100000,0x3700000);
    x022_actor_wait_move(7);
    x022_actor_set_anim(7,1);
    x022_camera_wait();
    x022_camera_wait_rotate();
    x022_camera_set_speed(0x20000,0x10000);
    f_0605FA54(&(*(undefined4 *)((u8 *)pipe_frame + 0x14)),&(*(undefined4 *)((u8 *)pipe_frame + 0x0)),0,(*(undefined4 *)((u8 *)pipe_frame + 0x40)));
    x022_wait(0x14);
    x022_actor_turn_to(0x3e,0x4000);
    x022_wait(0x1e);
    x022_actor_turn_to(0x3e,-0x2000);
    x022_actor_balloon(0x3e,7);
    x022_wait(0x1e);
    x022_actor_turn_to(0x3e,0);
    x022_wait(10);
    x022_actor_boing(0x3e,1);
    x022_say(0x3e,0x80);
    x022_actor_wait_script(0x3e);
    x022_actor_turn_toward(0x3d,0x2d);
    x022_actor_set_anim(0x3d,3);
    x022_actor_turn_toward(0x2d,0x3d);
    x022_actor_wait_anim(0x3d);
    x022_actor_set_anim(0x2d,3);
    x022_actor_wait_anim(0x2d);
    x022_actor_turn_to(0x2d,0);
    x022_actor_boing(0x2d,2);
    x022_wait(0x14);
    s1st_sound_cmd(0x235);
    x022_wait(0x14);
    s1st_sound_cmd(0x20d);
    f_06061E90(0x39,0x6063c90);
    f_06061F08(0x39);
    iVar1 = x022_actor_get(0x2d);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
    x022_actor_set_anim(0x2d,2);
    x022_actor_walk_to(0x2d,0x3d00000,0x3d00000);
    x022_actor_wait_move(0x2d);
    x022_actor_set_anim(0x2d,1);
    x022_wait(1);
    iVar1 = x022_actor_get(0x2d);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
    x022_actor_turn_toward(0x2d,7);
    x022_camera_move(0x4000000,-1,0x3900000,1);
    *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
    x022_camera_wait();
    x022_wait(0x14);
    x022_actor_turn_toward(0x3d,0x3e);
    x022_say(0x3d,0x80);
    x022_actors_face_each_other(7,0x1f);
    x022_wait(0x14);
    x022_actor_set_anim(7,3);
    x022_actor_set_anim(0x1f,3);
    x022_actor_wait_anim(0x1f);
    x022_actor_boing(0x3e,1);
    x022_say(0x3e,0x80);
    x022_actor_wait_script(0x3e);
    x022_actor_turn_toward(7,0x3d);
    x022_actor_turn_toward(0x1f,0x3d);
    x022_actor_set_anim(0x3d,4);
    x022_say(0x3d,0x80);
    x022_actor_wait_anim_id(0x3d,4);
    x022_actor_set_anim(0x3e,3);
    x022_actor_wait_anim(0x3e);
    x022_actor_set_anim(0x3d,3);
    x022_say(0x3d,0x80);
    x022_actor_wait_anim_id(0x3d,3);
    x022_actor_balloon(0x20,8);
    x022_actor_turn_toward(0x20,0x3e);
    x022_actor_set_anim(0x20,4);
    x022_say(0x20,0x80);
    x022_actor_wait_anim_id(0x20,4);
    x022_actor_turn_toward(0x3e,0x20);
    x022_actor_set_anim(0x3e,4);
    x022_say(0x3e,0x80);
    x022_actor_wait_anim_id(0x3e,4);
    x022_actor_balloon(7,8);
    x022_actor_balloon(0x1f,8);
    x022_actor_set_anim(0x20,3);
    x022_actor_wait_anim(0x20);
    x022_actor_set_anim(0x3d,3);
    x022_say(0x3d,0x80);
    x022_actor_wait_anim_id(0x3d,3);
    x022_wait(0x14);
    x022_actor_boing(0x3e,1);
    x022_actor_wait_script(0x3e);
    x022_actor_turn_toward(0x3e,0x3d);
    x022_actor_turn_toward(0x20,0x3d);
    x022_say(0x3e,0x80);
    x022_actor_set_anim(0x3d,3);
    x022_say(0x3d,0x80);
    x022_actor_wait_anim_id(0x3d,3);
    x022_actors_face_each_other(7,0x1f);
    x022_wait(0x14);
    x022_actor_turn_toward(7,0x3d);
    x022_actor_turn_toward(0x1f,0x3d);
    x022_say(0x1f,0x80);
    x022_actor_turn_toward(0x3d,0x1f);
    x022_actor_set_anim(0x3d,4);
    x022_say(0x3d,0x80);
    x022_actor_wait_anim_id(0x3d,4);
    x022_actor_balloon(7,8);
    x022_actor_balloon(0x1f,8);
    x022_actor_balloon(0x20,8);
    x022_actor_balloon(0x3e,8);
    x022_wait(0x14);
    x022_actor_boing(0x3d,1);
    x022_actor_wait_script(0x3d);
    x022_actor_set_anim(0x3d,4);
    x022_say(0x3d,0x80);
    x022_actor_wait_anim_id(0x3d,4);
    x022_actor_turn_toward(0x3d,0x2d);
    x022_actor_turn_toward(7,0x2d);
    x022_actor_turn_toward(0x1f,0x2d);
    x022_actor_turn_toward(0x20,0x2d);
    x022_actor_turn_toward(0x3e,0x2d);
    x022_wait(0x14);
    x022_actor_set_anim(0x2d,2);
    x022_actor_walk_to(0x2d,0x3f00000,0x3b00000);
    x022_actor_wait_move(0x2d);
    x022_actor_set_anim(0x2d,1);
    x022_actor_turn_toward(0x2d,7);
    x022_actor_turn_toward(0x3d,0x2d);
    x022_actor_set_anim(0x2d,3);
    x022_actor_wait_anim(0x2d);
    x022_actor_turn_toward(0x20,0x3d);
    x022_actor_set_anim(0x20,4);
    x022_say(0x20,0x80);
    x022_actor_wait_anim_id(0x20,4);
    x022_actor_turn_toward(0x3d,0x20);
    x022_actor_set_anim(0x3d,3);
    x022_say(0x3d,0x80);
    x022_actor_wait_anim_id(0x3d,3);
    x022_actor_boing(0x3e,1);
    x022_actor_wait_script(0x3e);
    x022_say(0x3e,0x80);
    x022_actor_set_anim(0x3d,4);
    x022_say(0x3d,0x80);
    x022_actor_wait_anim_id(0x3d,4);
    x022_actor_turn_toward(0x2d,0x3d);
    x022_actor_set_anim(0x2d,4);
    x022_say(0x2d,0x80);
    x022_actor_wait_anim_id(0x2d,4);
    x022_actor_turn_toward(0x2d,7);
    x022_wait(0x14);
    x022_actor_turn_toward(7,0x2d);
    x022_actor_turn_toward(0x1f,0x2d);
    x022_actor_set_anim(0x1f,3);
    x022_actor_set_anim(7,3);
    x022_actor_wait_anim(7);
    x022_join_force(0x2d,1);
    x022_actor_set_anim(0x3d,3);
    x022_say(0x3d,0x80);
    x022_actor_wait_anim_id(0x3d,3);
    x022_wait(0x1e);
    x022_actor_turn_toward(0x1f,7);
    x022_wait(10);
    x022_actor_set_anim(0x1f,3);
    x022_say(0x1f,0x80);
    x022_actor_wait_anim_id(0x1f,3);
    x022_actor_turn_toward(7,0x1f);
    x022_actor_set_anim(7,3);
    x022_actor_wait_anim(7);
    x022_wait(0x14);
    x022_actor_turn_toward(7,0x2d);
    x022_actor_turn_toward(0x1f,0x2d);
    x022_wait(10);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x9000;
    x022_actor_turn_toward(0x3d,0x2d);
    x022_actor_set_anim(0x3d,3);
    x022_actor_wait_anim(0x3d);
    x022_actor_turn_toward(0x3d,7);
    uVar2 = x002_force_nibble_get(0xac);
    if ((uVar2 & 7) == 0) {
      pcVar3 = (code *)FN(0x0605FD54);
    }
    else {
      pcVar3 = (code *)FN(0x0605FB78);
    }
    (*pcVar3)();
    (*(volatile u32 *)0x06023B04) = 0x9dd;
    x022_wait(0x1e);
    x022_actor_boing(0x3e,1);
    x022_say(0x3e,0x80);
    x022_actor_wait_script(0x3e);
    x022_actor_set_anim(0x20,3);
    x022_actor_set_anim(0x3e,3);
    x022_actor_set_anim(7,3);
    x022_actor_set_anim(0x1f,3);
    x022_actor_wait_anim(0x1f);
    x022_wait(10);
    f_0605FB28(&(*(undefined4 *)((u8 *)pipe_frame + 0x0)),(*(undefined4 *)((u8 *)pipe_frame + 0x40)));
    x022_actor_set_anim(0x3d,3);
    x022_actor_wait_anim(0x3d);
    x022_actor_set_anim(0x2d,2);
    x022_actor_walk_to(0x2d,0x4000000,0x3a00000);
    x022_actor_wait_move(0x2d);
    x022_actor_set_anim(0x2d,1);
    x022_actors_face_each_other(7,0x2d);
    x022_actor_set_anim(7,3);
    x022_actor_set_anim(0x2d,3);
    x022_actor_wait_anim(0x2d);
    x022_actor_set_anim(0x2d,2);
    x022_actor_walk_to(0x2d,0x3f00000,0x3f00000);
    x022_actor_set_anim(7,2);
    x022_actor_walk_to(7,0x3f00000,0x3f00000);
    pipe_r0 = ((s32 (*)())x022_wait)(10);
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 5;
    iVar1 = pipe_r0;
  }
  return iVar1;
}

ORIG(0x0605FB28) void f_0605FB28(int *param_1,int param_2)
{
  int iVar1;
  int iVar2;
  
  iVar1 = x022_actor_get(7);
  (*(volatile u32 *)0x06064070) = *(undefined4 *)(iVar1 + 0xc);
  (*(volatile u32 *)0x06064074) = *(undefined4 *)(iVar1 + 0x10);
  iVar2 = 0;
  (*(volatile u32 *)0x06064078) = *(undefined4 *)(iVar1 + 0x14);
  if (0 < param_2) {
    do {
      iVar1 = *param_1;
      param_1 = param_1 + 1;
      x022_actor_run_script(iVar1,0x606406c);
      iVar2 = iVar2 + 1;
    } while (iVar2 < param_2);
  }
  return;
}

ORIG(0x0605FB78) void f_0605FB78(void)
{
  (*(volatile u32 *)0x06023B04) = 0x9cd;
  x022_say(0x3d,0x80);
  x022_actor_boing(0x2b,1);
  x022_say(0x2b,0x80);
  x022_actor_wait_script(0x2b);
  x022_actor_turn_toward(0x3d,0x2b);
  x022_wait(0x14);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_actor_turn_toward(0x2b,0x2c);
  x022_wait(0x14);
  x022_actor_turn_toward(0x2c,0x2b);
  x022_actor_boing(0x2c,1);
  x022_actor_wait_script(0x2c);
  x022_actor_turn_toward(0x2c,0x3d);
  x022_say(0x2c,0x80);
  x022_actor_turn_toward(0x2b,0x3d);
  x022_wait(0x14);
  x022_say(0x2b,0x80);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_boing(0x2d,1);
  x022_actor_wait_script(0x2d);
  x022_actor_turn_toward(0x2d,0x3d);
  x022_wait(0x14);
  x022_say(0x2d,0x80);
  x022_actor_turn_toward(0x3d,0x2d);
  x022_wait(0x32);
  x022_actor_turn_to(0x3d,0);
  x022_actor_turn_toward(0x2b,0x2d);
  x022_actor_turn_toward(0x2c,0x2d);
  x022_actor_set_anim(0x2b,4);
  x022_actor_set_anim(0x2c,4);
  x022_actor_wait_anim(0x2c);
  x022_wait(0x14);
  x022_actor_set_anim(0x2d,3);
  x022_actor_wait_anim(0x2d);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_turn_toward(0x2d,0x3d);
  x022_actor_turn_toward(0x2c,0x3d);
  x022_actor_turn_toward(0x2b,0x3d);
  x022_actor_set_anim(0x3d,3);
  x022_say(0x3d,0x80);
  x022_actor_wait_anim_id(0x3d,3);
  x022_actor_boing(0x2b,1);
  x022_actor_boing(0x2d,1);
  x022_actor_wait_script(0x2d);
  x022_say(0x2b,0x80);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_actor_turn_toward(0x3d,0x2b);
  x022_say(0x3d,0x80);
  x022_actor_set_speed(0x2b,0x20000,0x10000);
  x022_actor_set_anim(0x2b,3);
  x022_actor_wait_anim(0x2b);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_actor_set_speed(0x2b,0x40000,0x20000);
  return;
}

ORIG(0x0605FD54) void f_0605FD54(void)
{
  (*(volatile u32 *)0x06023B04) = 0x9d7;
  x022_say(0x3d,0x80);
  x022_actors_face_each_other(7,0x1f);
  x022_actors_face_each_other(0x20,0x3e);
  x022_wait(0x1e);
  x022_actor_turn_toward(7,0x3d);
  x022_actor_turn_toward(0x1f,0x3d);
  x022_actor_turn_toward(0x3e,0x3d);
  x022_actor_turn_toward(0x20,0x3d);
  x022_wait(0x1e);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_turn_toward(7,0x2b);
  x022_actor_turn_toward(0x1f,0x2b);
  x022_actor_turn_toward(0x3e,0x2b);
  x022_actor_turn_toward(0x20,0x2b);
  x022_wait(0x14);
  x022_actor_boing(0x2b,2);
  x022_actor_wait_script(0x2b);
  x022_actor_set_anim(0x2b,3);
  x022_actor_wait_anim(0x2b);
  x022_actor_turn_toward(0x3d,0x2b);
  x022_say(0x3d,0x80);
  x022_actor_balloon(7,0);
  x022_actor_balloon(0x1f,0);
  x022_actor_balloon(0x3e,0);
  x022_actor_balloon(0x20,0);
  x022_wait(0x10);
  x022_actor_boing(7,1);
  x022_actor_boing(0x1f,1);
  x022_actor_boing(0x3e,1);
  x022_actor_boing(0x20,1);
  x022_actor_wait_script(0x20);
  x022_wait(10);
  x022_actor_boing(0x2b,1);
  x022_say(0x2b,0x80);
  x022_actor_wait_script(0x2b);
  x022_actor_set_anim(7,3);
  x022_actor_set_anim(0x1f,3);
  x022_actor_set_anim(0x3e,3);
  x022_actor_set_anim(0x20,3);
  x022_actor_wait_anim(0x20);
  x022_actor_set_anim(0x3d,4);
  x022_say(0x3d,0x80);
  x022_actor_wait_anim_id(0x3d,4);
  x022_actor_boing(0x20,1);
  x022_actor_wait_script(0x20);
  x022_actor_set_anim(0x20,3);
  x022_actor_wait_anim(0x20);
  x022_actor_turn_toward(0x20,7);
  x022_wait(0x14);
  x022_actor_turn_toward(7,0x20);
  x022_say(0x20,0x80);
  x022_actor_turn_toward(7,0x2b);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_actors_face_each_other(0x2b,0x3d);
  x022_actor_set_anim(0x2b,3);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_actors_face_each_other(7,0x1f);
  x022_actor_set_anim(7,3);
  x022_actor_set_anim(0x1f,3);
  x022_actor_wait_anim(0x1f);
  return;
}

ORIG(0x0605FF64) void f_0605FF64(int param_1,int param_2)
{
  if ((*(volatile u32 *)0x0606418C) != 0) {
    x003_window_close_se((*(volatile u32 *)0x0606418C));
    (*(volatile u32 *)0x0606418C) = 0;
  }
  (*(volatile u32 *)0x0606418C) = x003_window_open_se(param_1,param_2,0x54,0x1c,0);
  x003_print_msg(0x9eb,(*(volatile u32 *)0x0606418C),0,-1);
  x003_print_msg(0x9ec,(*(volatile u32 *)0x0606418C),0x48,0xf);
  x003_print_number(*(int *)((*(volatile u32 *)0x0602A054) + 0xc),6,(*(volatile u32 *)0x0606418C),8,0xf);
  return;
}

ORIG(0x06060438) undefined4 f_06060438(int param_1)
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
  (*(code *)0x28c048)(0x9e8,0x9e8);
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
  f_06060010(1);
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
          x003_msg_window((*(volatile u32 *)0x060651B4) + 4,0x57,0x14,0x81);
          x003_msg_arg_set(iVar6,2);
          x003_msg_window((*(volatile u32 *)0x060651B4) + 7,0x57,0x14,0x81);
          iVar9 = x002_get_unit_record(param_1);
          *(undefined2 *)(iVar9 + iVar5 * 2 + 0x2c) = 0;
          x002_depot_add(a1);
          f_0605FF38(-(uint)(uVar2 >> 2));
          break;
        }
        x003_msg_window((*(volatile u32 *)0x060651B4) + 4,0x57,0x14,0x81);
        x003_msg_arg_set(iVar6,2);
        x003_msg_window((*(volatile u32 *)0x060651B4) + 5,0x57,0x14,0x81);
        while( true ) {
          iVar9 = (*(code *)0x28c018)(1,0,uVar1 & 0x1ff);
          x003_windows_close_all();
          if (iVar9 == -1) {
            (*(code *)0x28c024)(1);
            x003_msg_window((*(volatile u32 *)0x060651B4) + 6,0x57,0x14,0x81);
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
      f_0605FF38(-(uint)(uVar2 >> 2));
    }
    iVar5 = iVar5 + 1;
  } while (iVar5 < 2);
  iVar5 = x002_get_unit_record(param_1);
  *(undefined1 *)(iVar5 + 0xa6) = 0;
  x002_unit_recalc(param_1);
  s1st_sound_cmd(0x101);
  f_0605FF64(0xf0,0x98);
  x003_msg_arg_set(param_1,1);
  s1st_jingle_wait();
  x003_msg_window((*(volatile u32 *)0x060651B4) + 3,0x57,0x14,0x81);
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
int f_0605E0B4(void);
int f_0605E0F4(void);
int f_0605E1E8(void);

ORIG(0x0605E0B4) int f_0605E0B4(void)
{
  int iVar1;
  
  x002_prefetch_exit(1);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  iVar1 = x002_cutscene_end();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  return iVar1;
}

ORIG(0x0605E0F4) int f_0605E0F4(void)
{
  uint uVar1;
  int iVar2;
  
  x002_cutscene_begin();
  x022_actors_face_each_other(7,0x2d);
  uVar1 = x002_force_nibble_get(0xac);
  if ((uVar1 & 7) == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9b3;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9b2;
  }
  x022_say(0x2d,0x80);
  x022_actor_turn_to(0x2d,-0x8000);
  iVar2 = x002_cutscene_end();
  return iVar2;
}

ORIG(0x0605E1E8) int f_0605E1E8(void)
{
  uint uVar1;
  int iVar2;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3d,7);
  uVar1 = x002_force_nibble_get(0xac);
  if ((uVar1 & 7) == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9df;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9de;
  }
  x022_say(0x3d,0x80);
  x022_actor_turn_to(0x3d,-0x8000);
  iVar2 = x002_cutscene_end();
  return iVar2;
}

