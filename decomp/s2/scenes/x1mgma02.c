/* X1MGMA02.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x005_camera_shake ((s32 (*)())0x0603CAB0)
#define x006_invalidate_stream ((s32 (*)())0x06043DC0)
#define x006_rebuild_blocks ((s32 (*)())0x06043DB4)
#define x006_request_refresh ((s32 (*)())0x06043D48)
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0605F054 ((s32 (*)())FN(0x0605F054))
#define f_0605F1A8 ((s32 (*)())FN(0x0605F1A8))
#define f_0605F22C ((s32 (*)())FN(0x0605F22C))
#define f_0605F87C ((s32 (*)())FN(0x0605F87C))
#define f_060605E4 ((s32 (*)())FN(0x060605E4))
undefined4 f_0605E06C(void);
int f_0605E0C8(void);
void f_0605E628(void);
void f_0605E75C(void);
void f_0605E890(void);
void f_0605EBC8(void);
void f_0605F2BC(void);

ORIG(0x0605E06C) undefined4 f_0605E06C(void)
{
  int iVar1;
  code *pcVar2;
  
  x022_actor_set_anim(0x3d,2);
  iVar1 = f_060605E4(0x15a);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  f_0605F054();
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 10) {
    pcVar2 = (code *)FN(0x0605E0C8);
  }
  else {
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 0xb) {
      return 0;
    }
    pcVar2 = (code *)FN(0x0605F2BC);
  }
  (*pcVar2)();
  return 0;
}

ORIG(0x0605E0C8) int f_0605E0C8(void)
{
  u32 pipe_frame[12];   /* the stack locals at Ghidra's offsets */
  word *pwVar1;
  word *pwVar2;
  int iVar3;
  code *pcVar4;
  word *pwVar5;
  
  (*(undefined2 *)((u8 *)pipe_frame + 0x0)) = 0x15;
  (*(undefined2 *)((u8 *)pipe_frame + 0x2)) = 1;
  (*(undefined2 *)((u8 *)pipe_frame + 0x4)) = 0xffff;
  iVar3 = x002_flag_test(0x8e9);
  if (iVar3 == 1) {
    iVar3 = 1;
  }
  else {
    x002_flag_set(0x8e9);
    x002_cutscene_begin();
    x022_load_char_sprites((int)&(*(undefined2 *)((u8 *)pipe_frame + 0x0)),0x270000);
    s1st_load_wait();
    x022_cutscene_start(0x6061e7c);
    x022_camera_move(0x3f00000,-1,0x3f00000,0);
    pwVar2 = (*(s16 *volatile *)0x0603CA80);
    pwVar5 = (*(s16 *volatile *)0x0603CA80) + 1;
    *pwVar5 = 0;
    pwVar1 = (*(u16 *volatile *)0x0603CA20);
    (*(u16 *volatile *)0x0603CA20)[1] = 0;
    *pwVar5 = 0x3777;
    *pwVar1 = *pwVar2;
    (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
    iVar3 = x022_camera_obj();
    *(undefined1 *)(iVar3 + 0x5d) = 0;
    iVar3 = x022_actor_get(0x15);
    *(undefined1 *)(iVar3 + 0x5c) = 0;
    iVar3 = x022_actor_get(0x3d);
    *(undefined1 *)(iVar3 + 0x5c) = 0;
    iVar3 = x022_actor_get(0x3e);
    *(undefined1 *)(iVar3 + 0x5c) = 0;
    iVar3 = x022_actor_get(0x3f);
    *(undefined1 *)(iVar3 + 0x5c) = 0;
    iVar3 = x022_actor_get(0x40);
    *(undefined1 *)(iVar3 + 0x5c) = 0;
    iVar3 = x022_actor_get(0x41);
    *(undefined1 *)(iVar3 + 0x5c) = 0;
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    x022_actor_set_anim(0x14,2);
    x022_actor_walk_to(0x14,0x3f00000,0x3e00000);
    x022_actor_wait_move(0x14);
    x022_actor_set_anim(0x14,1);
    s1st_sound_cmd(0x224);
    x022_actor_set_anim(0x14,2);
    x022_actor_walk_to(0x14,0x3b00000,0x4100000);
    x022_actor_wait_move(0x14);
    x022_actor_set_anim(0x14,1);
    x022_actor_turn_to(0x14,-0x2000);
    x022_wait(0x20);
    s1st_sound_cmd(0x224);
    x022_wait(0x30);
    iVar3 = x022_actor_get(0x15);
    *(undefined1 *)(iVar3 + 0x5c) = 1;
    x022_actor_set_anim(0x15,2);
    x022_actor_walk_to(0x15,0x3b00000,0x3f00000);
    x022_actor_wait_move(0x15);
    x022_actor_set_anim(0x15,1);
    x022_actor_turn_to(0x15,-0x2000);
    iVar3 = x022_actor_get(0x3d);
    *(undefined1 *)(iVar3 + 0x5c) = 1;
    x022_actor_set_anim(0x3d,2);
    x022_actor_walk_to(0x3d,0x3d00000,0x4100000);
    x022_actor_wait_move(0x3d);
    x022_actor_set_anim(0x3d,1);
    x022_actor_turn_to(0x3d,-0x2000);
    x022_camera_set_speed(0x40000,0x10000);
    x022_camera_move(0x2900000,0x200000,0x3900000,1);
    x022_camera_rotate(0x100000,0x140000,0x40,0);
    x022_wait(0x20);
    x022_fade_color(0x20,0x18,0xc);
    iVar3 = 0;
    s1st_sound_cmd(0xf2);
    x022_wait(0x18);
    do {
      iVar3 = iVar3 + 1;
      s1st_sound_cmd(0x232);
      x022_wait(0x18);
    } while (iVar3 < 8);
    s1st_sound_cmd(0xf3);
    x022_fade_color(0,0,0);
    x022_camera_move(0x3300000,0xffa00000,0x4f00000,1);
    x022_camera_rotate(0xfff80000,0x4a0000,0x60,0);
    x022_camera_wait();
    x022_camera_wait_rotate();
    f_0605E890();
    f_0605EBC8();
    f_0605E890();
    f_0605EBC8();
    iVar3 = x002_flag_test(0x489);
    if (iVar3 == 1) {
      pcVar4 = (code *)FN(0x0605E628);
    }
    else {
      pcVar4 = (code *)FN(0x0605E75C);
    }
    (*pcVar4)();
    x022_wait(0x18);
    iVar3 = x022_actor_get(0x3e);
    *(undefined1 *)(iVar3 + 0x5c) = 1;
    x022_say(0x3e,0x80);
    x006_invalidate_stream();
    x022_camera_move(0x3f00000,0xffa00000,0x3f00000,0);
    pwVar2 = (*(s16 *volatile *)0x0603CA80);
    pwVar5 = (*(s16 *volatile *)0x0603CA80) + 1;
    *pwVar5 = 0;
    pwVar1 = (*(u16 *volatile *)0x0603CA20);
    (*(u16 *volatile *)0x0603CA20)[1] = 0;
    *pwVar5 = 0x3777;
    *pwVar2 = 0xec00;
    *pwVar1 = 0xec00;
    (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
    x022_wait(0x18);
    x022_actor_set_anim(0x3e,2);
    x022_actor_walk_to(0x3e,0x3900000,0x3d00000);
    x022_actor_wait_move(0x3e);
    x022_actor_set_anim(0x3e,1);
    x022_actor_turn_to(0x3e,-0x2000);
    x022_actor_turn_toward(0x14,0x3e);
    x022_actor_turn_toward(0x15,0x3e);
    x022_actor_turn_toward(0x3d,0x3e);
    x022_wait(0x10);
    iVar3 = x022_actor_get(0x3f);
    *(undefined1 *)(iVar3 + 0x5c) = 1;
    x022_actor_set_anim(0x3f,2);
    x022_actor_walk_to(0x3f,0x3b00000,0x3d00000);
    x022_actor_wait_move(0x3f);
    x022_actor_set_anim(0x3f,1);
    x022_actor_turn_to(0x3f,-0x2000);
    x022_actor_set_anim(0x3f,3);
    x022_actor_wait_anim(0x3f);
    x022_say(0x3f,0x80);
    x022_actor_set_anim(0x3e,3);
    x022_actor_wait_anim(0x3e);
    x022_actor_turn_toward(0x3e,0x14);
    x022_say(0x3e,0x80);
    x022_actor_boing(0x3d,1);
    x022_actor_wait_script(0x3d);
    x022_actors_face_each_other(0x14,0x3d);
    x022_wait(0x18);
    x022_actor_turn_toward(0x3d,0x3e);
    x022_actor_turn_toward(0x14,0x3e);
    x022_say(0x3d,0x80);
    x022_actor_set_anim(0x3d,3);
    x022_actor_wait_anim(0x3d);
    x022_say(0x3d,0x80);
    x022_actors_face_each_other(0x3e,0x3f);
    x022_wait(0x10);
    x022_say(0x3e,0x80);
    x022_actor_set_anim(0x3f,3);
    x022_actor_wait_anim(0x3f);
    x022_actor_turn_toward(0x3e,0x14);
    x022_actor_turn_toward(0x3f,0x14);
    x022_actor_set_anim(0x3e,3);
    x022_actor_wait_anim(0x3e);
    x022_say(0x3e,0x80);
    x022_actor_set_anim(0x14,3);
    x022_actor_wait_anim(0x14);
    x022_actor_turn_to(0x14,-0x2000);
    x022_wait(0x18);
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 10;
    s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    iVar3 = x002_cutscene_end();
  }
  return iVar3;
}

ORIG(0x0605E628) void f_0605E628(void)
{
  int iVar1;
  
  (*(volatile u32 *)0x06023B04) = 0x9aa;
  iVar1 = x022_actor_get(0x41);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  iVar1 = x022_actor_get(0x40);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  x022_say(0x41,0x80);
  x022_say(0x15,0x80);
  x022_camera_set_speed(0x80000,0x40000);
  x022_camera_move(0x1d00000,0xffa00000,0x5700000,1);
  x022_camera_yaw_to(0xffee0000,0x30);
  x022_camera_wait();
  x022_camera_wait_rotate();
  x022_actor_set_anim(0x41,4);
  x022_actor_wait_anim(0x41);
  x022_say(0x41,0x80);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  x022_say(0x40,0x80);
  x022_actor_set_anim(0x41,4);
  x022_actor_wait_anim(0x41);
  x022_say(0x41,0x80);
  x022_actors_face_each_other(0x41,0x40);
  x022_wait(0x18);
  x022_actor_turn_to(0x41,0x6000);
  x022_actor_turn_to(0x40,0x6000);
  x022_say(0x40,0x80);
  x022_actor_set_anim(0x41,3);
  x022_actor_wait_anim(0x41);
  x022_say(0x41,0x80);
  return;
}

ORIG(0x0605E75C) void f_0605E75C(void)
{
  int iVar1;
  
  (*(volatile u32 *)0x06023B04) = 0x9b8;
  iVar1 = x022_actor_get(0x41);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  iVar1 = x022_actor_get(0x40);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  x022_say(0x41,0x80);
  x022_say(0x15,0x80);
  x022_camera_set_speed(0x80000,0x40000);
  x022_camera_move(0x1d00000,0xffa00000,0x5700000,1);
  x022_camera_yaw_to(0xffee0000,0x30);
  x022_camera_wait();
  x022_camera_wait_rotate();
  x022_actor_set_anim(0x41,4);
  x022_actor_wait_anim(0x41);
  x022_say(0x41,0x80);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  x022_say(0x40,0x80);
  x022_actor_set_anim(0x41,4);
  x022_actor_wait_anim(0x41);
  x022_say(0x41,0x80);
  x022_actors_face_each_other(0x41,0x40);
  x022_wait(0x18);
  x022_actor_turn_to(0x41,0x6000);
  x022_actor_turn_to(0x40,0x6000);
  x022_say(0x40,0x80);
  x022_actor_set_anim(0x41,3);
  x022_actor_wait_anim(0x41);
  x022_say(0x41,0x80);
  return;
}

ORIG(0x0605E890) void f_0605E890(void)
{
  short sVar1;
  int iVar2;
  int iVar3;
  short *psVar4;
  
  x022_fade_color(0x40,0x10,0);
  s1st_sound_cmd(0x21f);
  x005_camera_shake(0x20000,8);
  x022_wait(0x10);
  x005_camera_shake(0x30000,8);
  x022_wait(0x10);
  sVar1 = (*(volatile s16 *)0x06062396);
  psVar4 = (short *)0x6062278;
  iVar3 = 0;
  do {
    if (*psVar4 == -1) break;
    *psVar4 = sVar1;
    iVar3 = iVar3 + 1;
    psVar4 = psVar4 + 3;
  } while (iVar3 < 0xc);
  sVar1 = (*(volatile s16 *)0x06062398);
  psVar4 = (short *)0x60622ae;
  iVar3 = 0;
  do {
    if (*psVar4 == -1) break;
    *psVar4 = sVar1;
    iVar3 = iVar3 + 1;
    psVar4 = psVar4 + 3;
  } while (iVar3 < 0xc);
  sVar1 = (*(volatile s16 *)0x0606239A);
  psVar4 = (short *)0x60622cc;
  iVar3 = 0;
  do {
    if (*psVar4 == -1) break;
    *psVar4 = sVar1;
    iVar3 = iVar3 + 1;
    psVar4 = psVar4 + 3;
  } while (iVar3 < 0xc);
  sVar1 = (*(volatile s16 *)0x0606239C);
  psVar4 = (short *)0x606231a;
  iVar3 = 0;
  do {
    if (*psVar4 == -1) break;
    *psVar4 = sVar1;
    iVar3 = iVar3 + 1;
    psVar4 = psVar4 + 3;
  } while (iVar3 < 0xc);
  sVar1 = (*(volatile s16 *)0x0606239E);
  psVar4 = (short *)0x6062350;
  iVar3 = 0;
  do {
    if (*psVar4 == -1) break;
    *psVar4 = sVar1;
    iVar3 = iVar3 + 1;
    psVar4 = psVar4 + 3;
  } while (iVar3 < 0xc);
  f_0605F1A8();
  f_0605F87C(0x6062278);
  f_0605F87C(0x60622ae);
  f_0605F87C(0x60622cc);
  f_0605F87C(0x606231a);
  f_0605F87C(0x6062350);
  x006_request_refresh(4);
  iVar3 = 0;
  x006_invalidate_stream();
  x006_rebuild_blocks();
  f_0605F22C();
  do {
    iVar2 = f_060605E4((int)*(short *)(iVar3 * 2 + 0x606236e));
    *(undefined1 *)(iVar2 + 0x5c) = 0;
    iVar2 = f_060605E4((int)*(short *)(iVar3 * 2 + 0x6062378));
    *(undefined1 *)(iVar2 + 0x5c) = 3;
    iVar3 = iVar3 + 1;
  } while (iVar3 < 5);
  x022_wait(0x18);
  sVar1 = (*(volatile s16 *)0x060623A0);
  psVar4 = (short *)0x6062278;
  iVar3 = 0;
  do {
    if (*psVar4 == -1) break;
    *psVar4 = sVar1;
    iVar3 = iVar3 + 1;
    psVar4 = psVar4 + 3;
  } while (iVar3 < 0xc);
  sVar1 = (*(volatile s16 *)0x060623A2);
  psVar4 = (short *)0x60622ae;
  iVar3 = 0;
  do {
    if (*psVar4 == -1) break;
    *psVar4 = sVar1;
    iVar3 = iVar3 + 1;
    psVar4 = psVar4 + 3;
  } while (iVar3 < 0xc);
  sVar1 = (*(volatile s16 *)0x060623A4);
  psVar4 = (short *)0x60622cc;
  iVar3 = 0;
  do {
    if (*psVar4 == -1) break;
    *psVar4 = sVar1;
    iVar3 = iVar3 + 1;
    psVar4 = psVar4 + 3;
  } while (iVar3 < 0xc);
  sVar1 = (*(volatile s16 *)0x060623A6);
  psVar4 = (short *)0x606231a;
  iVar3 = 0;
  do {
    if (*psVar4 == -1) break;
    *psVar4 = sVar1;
    iVar3 = iVar3 + 1;
    psVar4 = psVar4 + 3;
  } while (iVar3 < 0xc);
  sVar1 = (*(volatile s16 *)0x060623A8);
  psVar4 = (short *)0x6062350;
  iVar3 = 0;
  do {
    if (*psVar4 == -1) break;
    *psVar4 = sVar1;
    iVar3 = iVar3 + 1;
    psVar4 = psVar4 + 3;
  } while (iVar3 < 0xc);
  f_0605F1A8();
  f_0605F87C(0x6062278);
  f_0605F87C(0x60622ae);
  f_0605F87C(0x60622cc);
  f_0605F87C(0x606231a);
  f_0605F87C(0x6062350);
  x006_request_refresh(4);
  x006_invalidate_stream();
  iVar3 = 0;
  x006_rebuild_blocks();
  f_0605F22C();
  do {
    iVar2 = f_060605E4((int)*(short *)(iVar3 * 2 + 0x6062378));
    *(undefined1 *)(iVar2 + 0x5c) = 0;
    iVar2 = f_060605E4((int)*(short *)(iVar3 * 2 + 0x6062382));
    *(undefined1 *)(iVar2 + 0x5c) = 3;
    iVar3 = iVar3 + 1;
  } while (4 >= iVar3);
  x022_wait(((s32)(4 < iVar3)));
  s1st_sound_cmd(0x233);
  x022_wait(0x17);
  x005_camera_shake(0x20000,8);
  s1st_sound_cmd(0x220);
  x022_wait(0x10);
  x022_fade_color(0,0,0);
  x005_camera_shake(0x10000,8);
  x022_wait(0x10);
  x005_camera_shake(0,8);
  x022_wait(0x10);
  return;
}

ORIG(0x0605EBC8) void f_0605EBC8(void)
{
  short sVar1;
  int iVar2;
  int iVar3;
  short *psVar4;
  
  x022_fade_color(0x40,0x10,0);
  s1st_sound_cmd(0x21f);
  x005_camera_shake(0x20000,8);
  x022_wait(0x10);
  x005_camera_shake(0x30000,8);
  x022_wait(0x10);
  sVar1 = (*(volatile s16 *)0x06062396);
  psVar4 = (short *)0x6062278;
  iVar3 = 0;
  do {
    if (*psVar4 == -1) break;
    *psVar4 = sVar1;
    iVar3 = iVar3 + 1;
    psVar4 = psVar4 + 3;
  } while (iVar3 < 0xc);
  sVar1 = (*(volatile s16 *)0x06062398);
  psVar4 = (short *)0x60622ae;
  iVar3 = 0;
  do {
    if (*psVar4 == -1) break;
    *psVar4 = sVar1;
    iVar3 = iVar3 + 1;
    psVar4 = psVar4 + 3;
  } while (iVar3 < 0xc);
  sVar1 = (*(volatile s16 *)0x0606239A);
  psVar4 = (short *)0x60622cc;
  iVar3 = 0;
  do {
    if (*psVar4 == -1) break;
    *psVar4 = sVar1;
    iVar3 = iVar3 + 1;
    psVar4 = psVar4 + 3;
  } while (iVar3 < 0xc);
  sVar1 = (*(volatile s16 *)0x0606239C);
  psVar4 = (short *)0x606231a;
  iVar3 = 0;
  do {
    if (*psVar4 == -1) break;
    *psVar4 = sVar1;
    iVar3 = iVar3 + 1;
    psVar4 = psVar4 + 3;
  } while (iVar3 < 0xc);
  sVar1 = (*(volatile s16 *)0x0606239E);
  psVar4 = (short *)0x6062350;
  iVar3 = 0;
  do {
    if (*psVar4 == -1) break;
    *psVar4 = sVar1;
    iVar3 = iVar3 + 1;
    psVar4 = psVar4 + 3;
  } while (iVar3 < 0xc);
  f_0605F1A8();
  f_0605F87C(0x6062278);
  f_0605F87C(0x60622ae);
  f_0605F87C(0x60622cc);
  f_0605F87C(0x606231a);
  f_0605F87C(0x6062350);
  x006_request_refresh(4);
  iVar3 = 0;
  x006_invalidate_stream();
  x006_rebuild_blocks();
  f_0605F22C();
  do {
    iVar2 = f_060605E4((int)*(short *)(iVar3 * 2 + 0x6062382));
    *(undefined1 *)(iVar2 + 0x5c) = 0;
    iVar2 = f_060605E4((int)*(short *)(iVar3 * 2 + 0x6062378));
    *(undefined1 *)(iVar2 + 0x5c) = 3;
    iVar3 = iVar3 + 1;
  } while (iVar3 < 5);
  x022_wait(0x18);
  sVar1 = (*(volatile s16 *)0x0606238C);
  psVar4 = (short *)0x6062278;
  iVar3 = 0;
  do {
    if (*psVar4 == -1) break;
    *psVar4 = sVar1;
    iVar3 = iVar3 + 1;
    psVar4 = psVar4 + 3;
  } while (iVar3 < 0xc);
  sVar1 = (*(volatile s16 *)0x0606238E);
  psVar4 = (short *)0x60622ae;
  iVar3 = 0;
  do {
    if (*psVar4 == -1) break;
    *psVar4 = sVar1;
    iVar3 = iVar3 + 1;
    psVar4 = psVar4 + 3;
  } while (iVar3 < 0xc);
  sVar1 = (*(volatile s16 *)0x06062390);
  psVar4 = (short *)0x60622cc;
  iVar3 = 0;
  do {
    if (*psVar4 == -1) break;
    *psVar4 = sVar1;
    iVar3 = iVar3 + 1;
    psVar4 = psVar4 + 3;
  } while (iVar3 < 0xc);
  sVar1 = (*(volatile s16 *)0x06062392);
  psVar4 = (short *)0x606231a;
  iVar3 = 0;
  do {
    if (*psVar4 == -1) break;
    *psVar4 = sVar1;
    iVar3 = iVar3 + 1;
    psVar4 = psVar4 + 3;
  } while (iVar3 < 0xc);
  sVar1 = (*(volatile s16 *)0x06062394);
  psVar4 = (short *)0x6062350;
  iVar3 = 0;
  do {
    if (*psVar4 == -1) break;
    *psVar4 = sVar1;
    iVar3 = iVar3 + 1;
    psVar4 = psVar4 + 3;
  } while (iVar3 < 0xc);
  f_0605F1A8();
  f_0605F87C(0x6062278);
  f_0605F87C(0x60622ae);
  f_0605F87C(0x60622cc);
  f_0605F87C(0x606231a);
  f_0605F87C(0x6062350);
  x006_request_refresh(4);
  x006_invalidate_stream();
  iVar3 = 0;
  x006_rebuild_blocks();
  f_0605F22C();
  do {
    iVar2 = f_060605E4((int)*(short *)(iVar3 * 2 + 0x6062378));
    *(undefined1 *)(iVar2 + 0x5c) = 0;
    iVar2 = f_060605E4((int)*(short *)(iVar3 * 2 + 0x606236e));
    *(undefined1 *)(iVar2 + 0x5c) = 3;
    iVar3 = iVar3 + 1;
  } while (4 >= iVar3);
  x022_wait(((s32)(4 < iVar3)));
  s1st_sound_cmd(0x233);
  x022_wait(0x17);
  x005_camera_shake(0x20000,8);
  s1st_sound_cmd(0x220);
  x022_wait(0x10);
  x022_fade_color(0,0,0);
  x005_camera_shake(0x10000,8);
  x022_wait(0x10);
  x005_camera_shake(0,8);
  x022_wait(0x10);
  return;
}

ORIG(0x0605F2BC) void f_0605F2BC(void)
{
  u32 pipe_frame[13];   /* the stack locals at Ghidra's offsets */
  undefined2 *puVar1;
  undefined2 *puVar2;
  int iVar3;
  code *pcVar4;
  word *pwVar5;
  
  (*(undefined2 *)((u8 *)pipe_frame + 0x0)) = 0x15;
  (*(undefined2 *)((u8 *)pipe_frame + 0x2)) = 1;
  (*(undefined2 *)((u8 *)pipe_frame + 0x4)) = 0xffff;
  x002_cutscene_begin();
  x022_load_char_sprites((int)&(*(undefined2 *)((u8 *)pipe_frame + 0x0)),0x270000);
  s1st_load_wait();
  x022_cutscene_start(0x6061f3c);
  x022_camera_move(0x1d00000,-1,0x5700000,0);
  puVar2 = (*(s16 *volatile *)0x0603CA80);
  pwVar5 = (*(s16 *volatile *)0x0603CA80) + 1;
  *pwVar5 = 0;
  puVar1 = (*(u16 *volatile *)0x0603CA20);
  (*(u16 *volatile *)0x0603CA20)[1] = 0;
  *pwVar5 = 0xaaab;
  *puVar1 = *puVar2;
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(undefined2 * *)((u8 *)pipe_frame + 0x8)) = (*(s16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  *(dword *)(puVar1 + 2) = 0xfe400000;
  *(*(u32 *volatile *)0x0603CA2C) = 0xfe400000;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  (*(volatile u32 *)0x06023B04) = 0x9c6;
  x022_actor_boing(0x15,1);
  x022_actor_wait_script(0x15);
  x022_actor_turn_toward(0x15,0x14);
  x022_actor_set_anim(0x15,4);
  x022_actor_wait_anim(0x15);
  x022_say(0x15,0x80);
  x022_actors_face_each_other(0x14,0x3d);
  x022_actor_set_anim(0x3d,3);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_say(0x3e,0x80);
  x022_actor_turn_toward(0x14,0x3e);
  x022_actor_turn_toward(0x15,0x3e);
  x022_actor_turn_toward(0x3d,0x3e);
  f_0605E890();
  x022_camera_yaw_to(0xffee0000,0x40);
  x022_actor_set_anim(0x3f,2);
  x022_actor_walk_to(0x3f,0x1b00000,0x5d00000);
  x022_actor_set_anim(0x3e,2);
  x022_actor_walk_to(0x3e,0x1d00000,0x5d00000);
  x022_actor_wait_move(0x3e);
  x022_actor_set_anim(0x3e,1);
  x022_wait(0x10);
  x022_actor_turn_to(0x3f,-0x8000);
  x022_actor_turn_to(0x3e,-0x8000);
  x022_actor_turn_toward(0x14,0x3e);
  x022_actor_turn_toward(0x15,0x3e);
  x022_actor_turn_toward(0x3d,0x3e);
  x022_camera_wait_rotate();
  x022_actor_set_anim(0x3f,4);
  x022_actor_wait_anim(0x3f);
  x022_say(0x3f,0x80);
  x022_actor_set_anim(0x3e,4);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_actors_face_each_other(0x14,0x15);
  x022_actor_set_anim(0x15,3);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_wait(0x10);
  x022_actor_turn_toward(0x14,0x3e);
  x022_actor_turn_toward(0x15,0x3e);
  x022_actor_set_anim(0x3e,4);
  x022_actor_wait_anim(0x3e);
  x022_say_keep(0x3e,0x80);
  iVar3 = x022_ask_yes_no(-1,0);
  if (iVar3 == 0) {
    x022_say(0x3e,0x80);
    pcVar4 = (code *)0x602a09c;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9cc;
    x022_say(0x3e,0x80);
    pcVar4 = (code *)0x602a0a8;
  }
  (*pcVar4)(0x8ea);
  (*(volatile u32 *)0x06023B04) = 0x9cd;
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_actors_face_each_other(0x14,0x3d);
  x022_wait(0x18);
  x022_actor_turn_toward(0x14,0x3e);
  x022_actor_turn_toward(0x3d,0x3e);
  x022_actor_set_anim(0x3d,3);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x1d00000,0x5700000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d,1);
  x022_actor_set_pos(0x3d,0x10000000,0x10000000);
  x022_actor_set_anim(0x15,2);
  x022_actor_walk_to(0x15,0x1d00000,0x5700000);
  x022_actor_wait_move(0x15);
  x022_actor_set_anim(0x15,1);
  x022_actor_set_pos(0x15,0x10000000,0x10000000);
  x022_wait(0x10);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x1900000,0x5900000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x1100000,0x5a00000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x022_actor_set_pos(0x14,0x10000000,0x10000000);
  x022_actor_set_anim(0x3f,2);
  x022_actor_walk_to(0x3f,0x1d00000,0x5d00000);
  x022_actor_wait_move(0x3f);
  x022_actor_set_anim(0x3f,1);
  x022_actor_set_pos(0x3f,0x10000000,0x10000000);
  x022_wait(0x10);
  x022_actor_set_anim(0x3e,2);
  x022_actor_walk_to(0x3e,0x1100000,0x5a00000);
  x022_actor_wait_move(0x3e);
  x022_actor_set_anim(0x3e,1);
  x022_actor_set_pos(0x3e,0x10000000,0x10000000);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xb;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  return;
}

