/* X1AT_BTL.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_DEC0 ((s32 (*)())FN1ST(0x0600DEC0))
#define x005_camera_shake ((s32 (*)())0x0603CAB0)
#define x006_texanim_pause ((s32 (*)())0x06043DE4)
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define x022_obj_set_script ((s32 (*)())0x06070414)
#define x022_obj_wait_script ((s32 (*)())0x0607042C)
#define f_0605EB04 ((s32 (*)())FN(0x0605EB04))
#define f_0605EFB4 ((s32 (*)())FN(0x0605EFB4))
#define f_0605F478 ((s32 (*)())FN(0x0605F478))
#define f_06060690 ((s32 (*)())FN(0x06060690))
#define f_060612C4 ((s32 (*)())FN(0x060612C4))
#define f_06061960 ((s32 (*)())FN(0x06061960))
undefined4 f_0605E0E4(void);
void f_0605E148(void);
void f_0605F4E8(short param_1);
void f_0605F64C(short param_1);

ORIG(0x0605E0E4) undefined4 f_0605E0E4(void)
{
  short sVar1;
  undefined4 uVar2;
  
  s1st_DEC0(1);
  sVar1 = *(short *)((*(volatile u32 *)0x0602A054) + 0x12);
  if (sVar1 == 9) {
    f_0605E148();
    uVar2 = 9;
  }
  else if (sVar1 == 2) {
    f_0605EB04();
    uVar2 = 2;
  }
  else {
    if (sVar1 != 4) {
      return 0;
    }
    f_0605EFB4();
    uVar2 = 4;
  }
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = uVar2;
  return 0;
}

ORIG(0x0605E148) void f_0605E148(void)
{
  u32 pipe_frame[12];   /* the stack locals at Ghidra's offsets */
  word *pwVar1;
  word *pwVar2;
  int iVar3;
  word *pwVar4;
  
  (*(undefined2 *)((u8 *)pipe_frame + 0x0)) = 0x1d;
  (*(undefined2 *)((u8 *)pipe_frame + 0x2)) = 1;
  (*(undefined2 *)((u8 *)pipe_frame + 0x4)) = 0xffff;
  iVar3 = x002_flag_test(0x960);
  if (iVar3 == 1) {
    iVar3 = 1;
  }
  else {
    x002_flag_set(0x960);
    x002_cutscene_begin();
    x022_load_char_sprites((int)&(*(undefined2 *)((u8 *)pipe_frame + 0x0)),0x278000);
    s1st_load_wait();
    x022_cutscene_start(0x6061cd8);
    x022_camera_move(0x1d00000,-1,0x5900000,0);
    pwVar2 = (*(s16 *volatile *)0x0603CA80);
    pwVar4 = (*(s16 *volatile *)0x0603CA80) + 1;
    *pwVar4 = 0;
    pwVar1 = (*(u16 *volatile *)0x0603CA20);
    (*(u16 *volatile *)0x0603CA20)[1] = 0;
    *pwVar4 = 0x8889;
    *pwVar1 = *pwVar2;
    (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
    iVar3 = x022_camera_obj();
    *(undefined1 *)(iVar3 + 0x5d) = 0;
    iVar3 = x022_actor_get(0x3d);
    *(undefined1 *)(iVar3 + 0x5c) = 0;
    x022_actor_set_anim(0x40,2);
    x022_actor_set_anim(0x41,2);
    x022_actor_set_anim(0x42,2);
    x022_actor_set_anim(0x43,2);
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    x022_wait(0x38);
    (*(volatile u32 *)0x06023B04) = 0x9b8;
    x022_camera_set_speed(0x20000,0x10000);
    x022_camera_move(0x1900000,0xff200000,0x3d00000,1);
    x022_camera_rotate(0,0x13e0000,0x104,0);
    x022_camera_wait();
    x022_camera_wait_rotate();
    x022_actor_set_anim(0x3f,2);
    x022_actor_walk_to(0x3f,0x1d00000,0x3d00000);
    x022_actor_wait_move(0x3f);
    x022_actor_set_anim(0x3f,1);
    x022_actor_turn_toward(0x3f,0x3e);
    x022_say(0x3f,0x80);
    x022_actor_set_anim(0x3e,3);
    x022_actor_wait_anim(0x3e);
    x022_say(0x3e,0x80);
    x022_camera_rotate(0x180000,0xff760000,0x5a,0);
    x022_wait(0x18);
    x022_actor_turn_to(0x3f,0);
    x022_camera_wait_rotate();
    x022_actor_set_anim(0x3e,4);
    x022_actor_wait_anim(0x3e);
    x022_say(0x3e,0x80);
    x022_actor_boing(0x3f,1);
    x022_actor_wait_script(0x3f);
    x022_actor_set_anim(0x3f,3);
    x022_actor_wait_anim(0x3f);
    x022_actor_turn_toward(0x3e,0x3f);
    x022_actor_set_anim(0x3e,3);
    x022_actor_wait_anim(0x3e);
    x022_actor_turn_to(0x3e,0);
    x022_say(0x3e,0x80);
    x022_wait(0x20);
    x022_actor_boing(0x3f,1);
    x022_actor_wait_script(0x3f);
    x022_actor_set_anim(0x3f,4);
    x022_actor_wait_anim(0x3f);
    x022_actor_turn_toward(0x3f,0x3e);
    x022_say(0x3f,0x80);
    x022_wait(0x18);
    x022_actor_boing(0x3e,1);
    x022_actor_wait_script(0x3e);
    x022_actor_set_anim(0x3e,4);
    x022_actor_wait_anim(0x3e);
    x022_say(0x3e,0x80);
    x022_actor_set_anim(0x3f,3);
    x022_actor_wait_anim(0x3f);
    x022_wait(0x18);
    x022_actor_set_anim(0x3e,3);
    x022_actor_wait_anim(0x3e);
    x022_say(0x3e,0x80);
    x022_actor_boing(0x3e,1);
    x022_actor_wait_script(0x3e);
    x022_say(0x3e,0x80);
    x022_wait(0x10);
    x022_say(0x814,0x80);
    x022_actor_run_script(0x3e,0x6061b88);
    x022_actor_run_script(0x3f,0x6061b88);
    x022_wait(0x40);
    x022_actor_run_script(0x3e,0x6062b64);
    x022_actor_run_script(0x3f,0x6062b64);
    x022_actor_turn_to(0x3e,-0x2000);
    x022_actor_turn_to(0x3f,-0x2000);
    x022_actor_balloon(0x3e,0);
    x022_actor_balloon(0x3f,0);
    x022_wait(0x30);
    x022_camera_move(0x4900000,0,0x5b00000,0);
    pwVar2 = (*(s16 *volatile *)0x0603CA80);
    pwVar4 = (*(s16 *volatile *)0x0603CA80) + 1;
    *pwVar4 = 0;
    pwVar1 = (*(u16 *volatile *)0x0603CA20);
    (*(u16 *volatile *)0x0603CA20)[1] = 0;
    *pwVar2 = 0xec00;
    *pwVar4 = 0xf778;
    *pwVar1 = *pwVar2;
    (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
    x022_actor_set_anim(0x14,2);
    x022_actor_walk_to(0x14,0x4900000,0x5b00000);
    x022_actor_wait_move(0x14);
    x022_actor_set_anim(0x14,1);
    x022_actor_turn_to(0x14,-0x8000);
    iVar3 = x022_actor_get(0x3d);
    *(undefined1 *)(iVar3 + 0x5c) = 1;
    x022_actor_set_anim(0x3d,2);
    x022_actor_walk_to(0x3d,0x4700000,0x5b00000);
    x022_actor_wait_move(0x3d);
    x022_actor_set_anim(0x3d,1);
    x022_actor_turn_to(0x3d,-0x8000);
    x022_wait(0x20);
    x022_say(0x3e,0x80);
    x022_actor_set_anim(0x3d,3);
    x022_actor_wait_anim(0x3d);
    x022_say(0x3d,0x80);
    x022_actor_set_anim(0x3d,4);
    x022_actor_wait_anim(0x3d);
    x022_say(0x3d,0x80);
    x022_wait(0x10);
    x022_camera_move(0x1900000,0xff200000,0x3d00000,0);
    pwVar2 = (*(s16 *volatile *)0x0603CA80);
    pwVar4 = (*(s16 *volatile *)0x0603CA80) + 1;
    *pwVar4 = 0;
    pwVar1 = (*(u16 *volatile *)0x0603CA20);
    (*(u16 *volatile *)0x0603CA20)[1] = 0;
    *pwVar2 = 0xec00;
    *pwVar4 = 0x6aaa;
    *pwVar1 = *pwVar2;
    (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
    x022_actor_boing(0x3e,1);
    x022_actor_wait_script(0x3e);
    x022_say(0x3e,0x80);
    x022_camera_set_speed(0x40000,0x20000);
    x022_camera_move(0x1100000,0,0x2300000,1);
    x022_camera_yaw_to(0xc0000,100);
    x022_wait(0x50);
    x022_actor_set_speed(0x1d,0x80000,0x40000);
    x022_actor_set_anim(0x1d,2);
    x022_actor_walk_to(0x1d,0xf00000,0x2100000);
    x022_actor_wait_move(0x1d);
    x022_actor_turn_to(0x1d,0);
    x022_camera_wait();
    x022_camera_wait_rotate();
    x022_say(0x14,0x80);
    x022_actor_turn_to(0x1d,0);
    x022_wait(0x10);
    x022_actor_walk_to(0x1d,0x1100000,0x2300000);
    x022_actor_wait_move(0x1d);
    x022_actor_turn_to(0x1d,0);
    x022_say(0x3e,0x80);
    x022_say(0x3d,0x80);
    x022_actor_set_anim(0x1d,3);
    x022_actor_wait_anim(0x1d);
    x022_actor_set_speed(0x1d,0x40000,0x20000);
    x022_actor_set_anim(0x1d,2);
    x022_actor_walk_to(0x1d,0x1100000,0x2700000);
    x022_actor_wait_move(0x1d);
    x022_actor_set_anim(0x1d,1);
    x022_actor_turn_to(0x1d,0x4000);
    x022_actor_set_speed(0x1d,0x20000,0x10000);
    s1st_sound_cmd(0x22e);
    x022_actor_hop(0x1d,2);
    x022_camera_follow(0x1d,1);
    x022_actor_walk_to(0x1d,0x1300000,0x2700000);
    x022_actor_wait_move(0x1d);
    x022_wait(0x10);
    s1st_sound_cmd(0x22e);
    x022_actor_hop(0x1d,2);
    x022_actor_walk_to(0x1d,0x1500000,0x2700000);
    x022_actor_wait_move(0x1d);
    x022_wait(0x10);
    x022_actor_turn_to(0x1d,0);
    x022_actor_balloon(0x1d,5);
    x022_actor_boing(0x1d,1);
    x022_actor_wait_script(0x1d);
    x022_wait(0x1e);
    x022_actor_set_speed(0x1d,0x80000,0x40000);
    x022_actor_set_anim(0x1d,2);
    x022_actor_walk_to(0x1d,0x1d00000,0x2700000);
    x022_actor_wait_move(0x1d);
    x022_actor_set_anim(0x1d,1);
    x022_actor_turn_to(0x1d,0);
    x022_wait(0x30);
    x022_camera_move(0x4900000,0,0x5b00000,0);
    pwVar2 = (*(s16 *volatile *)0x0603CA80);
    pwVar4 = (*(s16 *volatile *)0x0603CA80) + 1;
    *pwVar4 = 0;
    pwVar1 = (*(u16 *volatile *)0x0603CA20);
    (*(u16 *volatile *)0x0603CA20)[1] = 0;
    *pwVar2 = 0xec00;
    *pwVar4 = 0xf778;
    *pwVar1 = *pwVar2;
    (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
    x022_actor_boing(0x14,1);
    x022_actor_boing(0x3d,1);
    x022_actor_wait_script(0x3d);
    x022_actors_face_each_other(0x14,0x3d);
    x022_wait(0x10);
    x022_actor_set_anim(0x3d,3);
    x022_actor_set_anim(0x14,3);
    x022_actor_wait_anim(0x14);
    x022_actor_set_anim(0x3d,1);
    x022_actor_turn_to(0x14,-0x8000);
    x022_actor_turn_to(0x3d,-0x8000);
    x022_say(0x3d,0x80);
    x022_say(0x3e,0x80);
    x022_actors_face_each_other(0x14,0x3d);
    x022_wait(0x10);
    x022_actor_set_anim(0x3d,3);
    x022_actor_set_anim(0x14,3);
    x022_actor_wait_anim(0x14);
    x022_actor_set_anim(0x3d,1);
    x022_actor_turn_to(0x14,-0x8000);
    x022_actor_turn_to(0x3d,-0x8000);
    x022_say(0x3d,0x80);
    x022_actor_set_anim(0x14,3);
    x022_actor_wait_anim(0x14);
    x022_wait(0x18);
    x022_camera_move(0x1900000,0xff200000,0x3d00000,0);
    pwVar2 = (*(s16 *volatile *)0x0603CA80);
    pwVar4 = (*(s16 *volatile *)0x0603CA80) + 1;
    *pwVar4 = 0;
    pwVar1 = (*(u16 *volatile *)0x0603CA20);
    (*(u16 *volatile *)0x0603CA20)[1] = 0;
    *pwVar2 = 0xec00;
    *pwVar4 = 0x6aaa;
    *pwVar1 = *pwVar2;
    (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
    x022_actor_boing(0x3e,1);
    x022_actor_wait_script(0x3e);
    x022_actor_set_anim(0x3e,4);
    x022_actor_wait_anim(0x3e);
    x022_say(0x3e,0x80);
    x022_actor_set_anim(0x3f,3);
    x022_actor_set_anim(0x3e,3);
    x022_actor_wait_anim(0x3e);
    x022_actor_set_anim(0x3f,1);
    x022_actor_run_script(0x3e,0x6061ba0);
    x022_wait(0x1e);
    x022_actor_run_script(0x3f,0x6061ba0);
    x022_actor_wait_script(0x3f);
    x022_camera_set_speed(0x40000,0x20000);
    x022_camera_move(0x1d00000,0xff800000,0x2700000,1);
    x022_camera_yaw_to(0x120000,0x48);
    x022_camera_wait();
    x022_camera_wait_rotate();
    x022_actor_set_anim(0x1d,3);
    x022_actor_wait_anim(0x1d);
    x022_say(0x1d,0x80);
    x022_actor_boing(0x1d,1);
    x022_actor_wait_script(0x1d);
    iVar3 = x022_actor_get(0x1d);
    *(undefined1 *)(iVar3 + 0x5d) = 0;
    x022_actor_set_anim(0x1d,2);
    x022_actor_walk_to(0x1d,0x1d00000,0x2900000);
    x022_actor_wait_move(0x1d);
    x022_actor_set_anim(0x1d,1);
    x022_actor_set_pos(0x1d,0x10000000,0x10000000);
    x022_wait(0x18);
    x022_camera_move(0x4900000,0,0x5b00000,0);
    pwVar2 = (*(s16 *volatile *)0x0603CA80);
    pwVar4 = (*(s16 *volatile *)0x0603CA80) + 1;
    *pwVar4 = 0;
    pwVar1 = (*(u16 *volatile *)0x0603CA20);
    (*(u16 *volatile *)0x0603CA20)[1] = 0;
    *pwVar2 = 0xec00;
    *pwVar4 = 0xf778;
    *pwVar1 = *pwVar2;
    (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
    x022_actor_set_anim(0x14,3);
    x022_actor_wait_anim(0x14);
    x022_actor_turn_toward(0x3d,0x14);
    x022_say(0x3d,0x80);
    x022_actor_set_anim(0x14,3);
    x022_actor_wait_anim(0x14);
    iVar3 = x002_cutscene_end();
  }
  return;
}

ORIG(0x0605F4E8) void f_0605F4E8(short param_1)
{
  undefined1 *puVar1;
  int iVar2;
  undefined1 *puVar3;
  int iVar4;
  
  iVar4 = (int)param_1;
  if (0 < iVar4) {
    f_06061960(2,2,0x21,0x2f,10,4);
    f_060612C4(2,2,0x21,0x32,10,4);
    if (iVar4 < 6) {
      f_06061960(2,2,0x21,(int)(short)(param_1 * -4 + 0x2f),10,(int)(short)(param_1 * 4));
      f_060612C4(2,2,0x21,(int)(short)(param_1 * -4 + 0x32),10,(int)(short)(param_1 * 4));
      iVar2 = 0;
      if (0 < iVar4) {
        puVar1 = (undefined1 *)0x60b6ac7;
        puVar3 = &(*(volatile u8 *)0x060B6AD1);
        do {
          *puVar1 = 2;
          *puVar3 = 2;
          puVar3 = puVar3 + 0x200;
          iVar2 = iVar2 + 1;
          puVar1 = puVar1 + 0x200;
        } while (iVar2 < iVar4);
      }
    }
  }
  return;
}

ORIG(0x0605F64C) void f_0605F64C(short param_1)
{
  short sVar1;
  word *pwVar2;
  dword dVar3;
  short *psVar4;
  int iVar5;
  int iVar6;
  
  iVar6 = (int)param_1;
  if ((iVar6 - 1U & 0xffff) < 5) {
    x005_camera_shake(0x10000,8);
    (*(volatile u32 *)0x060641E4) = 0x9999;
    iVar5 = 0;
    psVar4 = (short *)0x6061c3c;
    do {
      if ((iVar5 == 0) || (iVar5 == 5)) {
        sVar1 = *psVar4;
        dVar3 = 0x6062420;
      }
      else {
        sVar1 = *psVar4;
        dVar3 = 0x6062460;
      }
      psVar4 = psVar4 + 1;
      f_06060690((int)sVar1,dVar3);
      iVar5 = iVar5 + 1;
    } while (9 >= iVar5);
    x006_texanim_pause(((s32)(9 < iVar5)),0);
    s1st_sound_cmd(0x27e);
    x022_obj_set_script((*(volatile u32 *)0x060641E0),0x6062198);
    x022_wait(0x20);
    x022_wait(0x20);
    f_06060690((int)*(short *)(iVar6 * 4 + 0x6061c4c),0x60621d8);
    f_06060690((int)*(short *)(iVar6 * 4 + 0x6061c4e),0x6062324);
    x022_wait(0x20);
    x022_wait(0x20);
    x022_obj_wait_script((*(volatile u32 *)0x060641E0));
    iVar5 = 0;
    psVar4 = (short *)0x6061c3c;
    do {
      sVar1 = *psVar4;
      psVar4 = psVar4 + 1;
      f_06060690((int)sVar1,0x6062b64);
      iVar5 = iVar5 + 1;
    } while (9 >= iVar5);
    iVar5 = ((s32)(9 < iVar5));
    x006_texanim_pause(iVar5,iVar5);
    s1st_sound_cmd(0xfb);
    s1st_sound_cmd(0x282);
    x005_camera_shake(0x30000,8);
    x022_wait(0x10);
    x005_camera_shake(0,8);
    x022_wait(0x10);
    pwVar2 = (*(u16 *volatile *)0x0603CA80);
    (*(volatile u32 *)0x060641E4) = 0;
    *(*(u16 *volatile *)0x0603CA80) = 0xec00;
    *(dword *)(pwVar2 + 2) = 0xfe000000;
    x022_wait(0x10);
    x022_wait(0x10);
    f_0605F478(iVar6);
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-08: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_fade_white ((s32 (*)())FN1ST(0x06014284))
#define f_0605F594 ((s32 (*)())FN(0x0605F594))
#undef f_0605EB04
#undef f_0605EFB4
void f_0605EB04(void);
void f_0605EFB4(void);

ORIG(0x0605EB04) void f_0605EB04(void)
{
  /* funcdiff: --stub 06070474=0,060701E0=0,06070150=0x060E0000,060701D4=0,06070168=0,060701B0=0,06070210=0,060701F8=0,060701BC=0,06070198=0,06070180=0,0607018C=0,06070204=0,0607027C=0,06070294=0x060E0000,06070264=0,06070288=0,060702B8=0,06070060=0,060700E4=0,06070000=0,06014090=0 --nargs 06070474=2,060701E0=2,06070150=1,060701D4=2,06070168=2,060701B0=2,06070210=2,060701F8=2,060701BC=1,06070198=1,06070180=1,0607018C=3,06070204=2,0607027C=4,06070294=0,06070264=2,06070288=0,060702B8=2,06070060=1,060700E4=2,06070000=1 */
  /* battle cutscene: its X022 exports (the state has X012 at their slots) are stubbed, so the grid runs the whole sequence and compares each call's arguments */
  undefined2 *puVar1;
  undefined2 *puVar2;
  int iVar3;
  word *pwVar4;
  
  x002_cutscene_begin();
  x022_cutscene_start(0x6061e70);
  x022_camera_move(0x4900000,-1,0x5100000,0);
  puVar2 = (*(s16 *volatile *)0x0603CA80);
  pwVar4 = (*(s16 *volatile *)0x0603CA80) + 1;
  *pwVar4 = 0;
  puVar1 = (*(u16 *volatile *)0x0603CA20);
  (*(u16 *volatile *)0x0603CA20)[1] = 0;
  *pwVar4 = 0x4e38;
  *puVar1 = *puVar2;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  iVar3 = x022_camera_obj();
  *(undefined1 *)(iVar3 + 0x5d) = 0;
  x022_camera_set_speed(0x80000,0x40000);
  iVar3 = x022_actor_get(0x40);
  *(undefined1 *)(iVar3 + 0x5d) = 0;
  iVar3 = x022_actor_get(0x40);
  *(dword *)(iVar3 + 0x10) = 0xff580000;
  iVar3 = x022_actor_get(0x40);
  *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) | 2;
  iVar3 = x022_actor_get(0x40);
  *(byte *)(iVar3 + 0x5c) = *(byte *)(iVar3 + 0x5c) | 0x40;
  iVar3 = x022_actor_get(0x3d);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  f_0605F594(4);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  f_0605F64C(5);
  (*(volatile u32 *)0x06023B04) = 0x9f1;
  s1st_sound_cmd(0xf0);
  x022_wait(0x20);
  x022_actor_boing(0x14,1);
  x022_actor_wait_script(0x14);
  x022_wait(0x10);
  x022_actor_boing(0x3e,1);
  x022_actor_boing(0x3f,1);
  x022_actor_boing(0x40,1);
  x022_actor_boing(0x41,1);
  x022_actor_boing(0x42,1);
  x022_actor_boing(0x43,1);
  x022_actor_boing(0x44,1);
  x022_actor_wait_script(0x44);
  x022_actor_turn_to(0x3e,-0x8000);
  x022_actor_turn_to(0x3f,-0x8000);
  x022_wait(0x10);
  x022_say(0x3e,0x80);
  x022_actors_face_each_other(0x3e,0x3f);
  x022_wait(0x18);
  x022_actor_turn_to(0x3e,-0x8000);
  x022_actor_turn_to(0x3f,-0x8000);
  x022_wait(0x10);
  x022_actor_boing(0x41,1);
  x022_actor_boing(0x42,1);
  x022_actor_boing(0x43,1);
  x022_actor_boing(0x44,1);
  x022_actor_wait_script(0x44);
  x022_wait(0x10);
  x022_actor_turn_to(0x3e,0);
  x022_actor_turn_to(0x3f,0);
  x022_wait(0x18);
  iVar3 = x022_actor_get(0x3d);
  *(undefined1 *)(iVar3 + 0x5c) = 1;
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x4b00000,0x5800000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d,1);
  x022_actor_turn_to(0x3d,-0x8000);
  x022_say(0x3d,0x80);
  x022_actor_boing(0x14,1);
  x022_actor_wait_script(0x14);
  x022_actor_turn_toward(0x3d,0x14);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_actor_boing(0x3e,1);
  x022_actor_boing(0x3f,1);
  x022_actor_boing(0x40,1);
  x022_actor_boing(0x41,1);
  x022_actor_boing(0x42,1);
  x022_actor_boing(0x43,1);
  x022_actor_boing(0x44,1);
  x022_actor_wait_script(0x44);
  x022_wait(0x10);
  x022_actors_face_each_other(0x3e,0x3f);
  x022_say(0x3f,0x80);
  x022_actor_turn_toward(0x3e,0x14);
  x022_actor_boing(0x3e,2);
  x022_actor_wait_script(0x3e);
  x022_say(0x3e,0x80);
  x022_say(0x41,0x80);
  x022_actor_turn_to(0x3e,-0x8000);
  x022_actor_turn_to(0x3f,-0x8000);
  x022_actor_turn_to(0x41,-0x8000);
  x022_actor_turn_to(0x42,-0x8000);
  x022_actor_turn_to(0x43,-0x8000);
  x022_actor_turn_to(0x44,-0x8000);
  x022_camera_yaw_to(0x960000,0x1c);
  x022_camera_move(0x4d00000,0xff880000,0x4700000,1);
  x022_camera_wait();
  x022_say(0x41,0x80);
  x022_camera_yaw_to(0x700000,0x1c);
  x022_camera_move(0x4900000,0,0x5100000,1);
  x022_camera_wait();
  x022_actors_face_each_other(0x3e,0x3f);
  x022_actors_face_each_other(0x41,0x42);
  x022_actors_face_each_other(0x43,0x44);
  x022_wait(0x10);
  x022_actor_balloon(0x3e,8);
  x022_actor_balloon(0x3f,8);
  x022_actor_balloon(0x41,8);
  x022_actor_balloon(0x43,8);
  x022_actor_balloon(0x42,8);
  x022_actor_balloon(0x44,8);
  x022_wait(0x20);
  x022_actor_hop(0x43,1);
  x022_actor_hop(0x44,1);
  x022_actor_run_script(0x43,0x6061dc8);
  x022_actor_run_script(0x44,0x6061e1c);
  x022_wait(0x20);
  x022_actor_hop(0x41,1);
  x022_actor_hop(0x42,1);
  x022_actor_run_script(0x41,0x6061dc8);
  x022_actor_run_script(0x42,0x6061e1c);
  x022_wait(0x20);
  x022_actor_hop(0x3e,1);
  x022_actor_hop(0x3f,1);
  x022_actor_run_script(0x3e,0x6061dc8);
  x022_actor_run_script(0x3f,0x6061e1c);
  x022_wait(0x20);
  x022_actors_face_each_other(0x14,0x3d);
  x022_wait(0x20);
  x022_actor_turn_to(0x14,-0x8000);
  x022_actor_turn_to(0x3d,-0x8000);
  x022_say(0x3d,0x80);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_wait(0x20);
  x002_flag_set(0x11a);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  return;
}

ORIG(0x0605EFB4) void f_0605EFB4(void)
{
  /* funcdiff: --stub 06070474=0,060701E0=0,06070150=0x060E0000,060701D4=0,060701B0=0,0607015C=0,06070210=0,060701F8=0,060701BC=0,06070180=0,0607018C=0,06070204=0,0607027C=0,060702A0=0,06070264=0,060702B8=0,06070060=0,060700E4=0,06070000=0,06014090=0 --nargs 06070474=2,060701E0=2,06070150=1,060701D4=2,060701B0=2,0607015C=3,06070210=2,060701F8=2,060701BC=1,06070180=1,0607018C=3,06070204=2,0607027C=4,060702A0=4,06070264=2,060702B8=2,06070060=1,060700E4=2,06070000=1 --steps 3000000 */
  /* battle cutscene: its X022 exports (the state has X012 at their slots) are stubbed, so the grid runs the whole sequence and compares each call's arguments */
  short sVar1;
  bool bVar2;
  undefined2 *puVar3;
  undefined2 *puVar4;
  word *pwVar5;
  short *psVar6;
  int iVar7;
  
  iVar7 = 0;
  x002_cutscene_begin();
  x022_cutscene_start(0x6062138);
  x022_camera_move(0x4900000,-1,0x4f00000,0);
  puVar4 = (*(u16 *volatile *)0x0603CA80);
  pwVar5 = (*(u16 *volatile *)0x0603CA80) + 1;
  *pwVar5 = 0;
  puVar3 = (*(u16 *volatile *)0x0603CA20);
  (*(u16 *volatile *)0x0603CA20)[1] = 0;
  *pwVar5 = 0x4ccc;
  *puVar3 = *puVar4;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  x022_camera_set_speed(0x80000,0x40000);
  f_0605F594(5);
  f_0605F4E8(5);
  psVar6 = (short *)0x6061c3c;
  do {
    sVar1 = *psVar6;
    psVar6 = psVar6 + 1;
    f_06060690((int)sVar1,0x6062b64);
    iVar7 = iVar7 + 1;
    bVar2 = 9 < iVar7;
  } while (!bVar2);
  x006_texanim_pause((uint)bVar2,(uint)bVar2);
  s1st_DEC0(0x10000);
  iVar7 = x022_actor_get(0x3e);
  *(undefined1 *)(iVar7 + 0x5c) = 0;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(0x30);
  (*(volatile u32 *)0x06023B04) = 0xa05;
  x022_actor_boing(0x14,1);
  x022_actor_wait_script(0x14);
  x022_actor_turn_toward(0x14,0x3d);
  x022_say(0x14,0x80);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_set_anim(0x14,4);
  x022_actor_wait_anim(0x14);
  x022_actor_turn_to(0x14,0);
  x022_wait(0x20);
  x022_camera_yaw_to(0x3c0000,0x30);
  x022_say(0x14,0x80);
  x022_actor_turn_to(0x3d,0);
  x022_wait(0x10);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_set_anim(0x3d,3);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_actor_set_anim(0x3d,1);
  x022_wait(0x40);
  s1st_sound_cmd(0x282);
  x022_wait(0x30);
  x022_camera_yaw_to(0x740000,0x40);
  x022_wait(0x1e);
  s1st_sound_cmd(0x31);
  s1st_sound_cmd(0x27e);
  (*(volatile u32 *)0x060641E4) = 0x9999;
  x022_wait(0x18);
  x022_actor_boing(0x3d,1);
  x022_actor_boing(0x14,1);
  x022_wait(0x1e);
  x022_actor_turn_to(0x14,-0x8000);
  x022_actor_turn_to(0x3d,-0x8000);
  x022_wait(0x1e);
  x022_actors_face_each_other(0x14,0x3d);
  x022_wait(0x20);
  x022_actor_turn_to(0x14,-0x8000);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  f_06060690(0x131,0x6061f60);
  x022_wait(0x70);
  x022_say(0x3d,0x80);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_wait(0x18);
  *(dword *)((*(u16 *volatile *)0x0603CA80) + 2) = 0xfeaaaaab;
  x022_wait(0x20);
  x022_camera_rotate(0xe0000,0x1e0000,0x20,0);
  x022_wait(0x20);
  f_06060690(0x133,0x6062014);
  x022_wait(0xa0);
  x022_actor_boing(0x14,1);
  x022_actor_wait_script(0x14);
  x022_say(0x14,0x80);
  x022_camera_rotate(0xfff20000,0xffe20000,0x20,0);
  x022_wait(0x20);
  *(dword *)((*(u16 *volatile *)0x0603CA80) + 2) = 0xfe000000;
  x022_wait(0x20);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_balloon(0x14,0);
  x022_actor_balloon(0x3d,0);
  x022_wait(0x1e);
  x022_actor_set_speed(0x14,0x80000,0x40000);
  x022_actor_hop(0x14,2);
  x022_actor_walk_to(0x14,0x5500000,0x5500000);
  x022_actor_set_speed(0x3d,0x80000,0x40000);
  x022_actor_hop(0x3d,2);
  x022_actor_walk_to(0x3d,0x4300000,0x5600000);
  x022_wait(0xc);
  iVar7 = x022_actor_get(0x3e);
  *(undefined1 *)(iVar7 + 0x5c) = 1;
  iVar7 = x022_actor_get(0x3e);
  *(byte *)(iVar7 + 0x62) = *(byte *)(iVar7 + 0x62) | 2;
  iVar7 = x022_actor_get(0x3e);
  *(byte *)(iVar7 + 0x5c) = *(byte *)(iVar7 + 0x5c) | 0x40;
  iVar7 = x022_actor_get(0x3e);
  *(dword *)(iVar7 + 0x1c) = 0x20000;
  iVar7 = x022_actor_get(0x3e);
  *(dword *)(iVar7 + 0x20) = 0x20000;
  iVar7 = x022_actor_get(0x3e);
  *(undefined1 *)(iVar7 + 0x5d) = 0;
  iVar7 = x022_actor_get(0x3e);
  *(dword *)(iVar7 + 0x10) = *(int *)(iVar7 + 0x10) + 0x100000;
  x022_actor_set_anim(0x3e,1);
  s1st_sound_cmd(0);
  s1st_sound_cmd(0xfb);
  s1st_sound_cmd(0x280);
  (*(volatile u32 *)0x06023AF4) = 0x18;
  s1st_fade_white((*(volatile u32 *)0x06023AF0),0x18);
  s1st_fade_wait();
  x002_flag_set(0x113);
  x002_flag_set(0x10f);
  x022_wait(0x28);
  s1st_sound_cmd(0x281);
  x022_wait(0xa0);
  x002_flag_set(0x11a);
  (*(volatile u32 *)0x06023AF4) = 0x1e;
  x002_cutscene_end();
  return;
}

