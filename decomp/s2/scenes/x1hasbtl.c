/* X1HASBTL.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_memcpy ((s32 (*)())0x06020F08)
#define s1st_memset ((s32 (*)())0x06020EB4)
#define s1st_sound_pump ((s32 (*)())0x0601293C)
#define f_060604E4 ((s32 (*)())0x060604E4)
undefined4 f_0605E150(void);
void f_0605E478(void);
void f_06061074(void);
void f_06061100(void);
void f_060616EC(void);
void f_06061750(void);

ORIG(0x0605E150) undefined4 f_0605E150(void)
{
  u32 pipe_frame[47];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  code *pcVar2;
  undefined1 *puVar3;
  word *pwVar4;
  
  pwVar4 = ((word *)((u8 *)pipe_frame + 0x0));
  x002_cutscene_begin();
  x022_load_char_sprites(0x606444c,0x251e44);
  s1st_load_wait();
  x022_actors_add(0x60643ec);
  x002_cutscene_end();
  (*(volatile u32 *)0x0606487C) = 0;
  (*(volatile u32 *)0x06064878) = 0;
  (*(volatile u16 *)0x06064900) = 0;
  (*(volatile u16 *)0x06064884) = 0;
  (*(volatile u16 *)0x06064874) = 0;
  (*(volatile u8 *)0x06064880) = 0;
  iVar1 = x002_flag_test(0x815);
  if (iVar1 == 0) {
    pwVar4 = (word *)0x203;
    pcVar2 = (code *)0x602a09c;
  }
  else {
    ((word *)((u8 *)pipe_frame + 0x0))[0] = 0xff;
    ((word *)((u8 *)pipe_frame + 0x0))[1] = 0x21;
    ((word *)((u8 *)pipe_frame + 0x0))[2] = 0x15;
    ((word *)((u8 *)pipe_frame + 0x0))[3] = 0xff;
    ((word *)((u8 *)pipe_frame + 0x0))[4] = 0x22;
    ((word *)((u8 *)pipe_frame + 0x0))[5] = 0x15;
    ((word *)((u8 *)pipe_frame + 0x0))[6] = 0xff;
    ((word *)((u8 *)pipe_frame + 0x0))[7] = 0x23;
    ((word *)((u8 *)pipe_frame + 0x0))[8] = 0x15;
    ((word *)((u8 *)pipe_frame + 0x0))[9] = 0xff;
    ((word *)((u8 *)pipe_frame + 0x0))[10] = 0x22;
    ((word *)((u8 *)pipe_frame + 0x0))[0xb] = 0x14;
    s1st_memset((int)(((word *)((u8 *)pipe_frame + 0x0)) + 0xc),0,6, 0xff);
    ((word *)((u8 *)pipe_frame + 0x0))[0xc] = 0xffff;
    pcVar2 = (code *)0x6062be8;
  }
  (*pcVar2)(pwVar4);
  iVar1 = x002_flag_test(0x816);
  if (iVar1 == 0) {
    pwVar4 = (word *)0x204;
    pcVar2 = (code *)0x602a09c;
  }
  else {
    pwVar4 = ((word *)((u8 *)pipe_frame + 0x20));
    ((word *)((u8 *)pipe_frame + 0x20))[0] = 0xff;
    ((word *)((u8 *)pipe_frame + 0x20))[1] = 0x22;
    ((word *)((u8 *)pipe_frame + 0x20))[2] = 0x12;
    ((word *)((u8 *)pipe_frame + 0x20))[3] = 0xff;
    ((word *)((u8 *)pipe_frame + 0x20))[4] = 0x23;
    ((word *)((u8 *)pipe_frame + 0x20))[5] = 0x12;
    ((word *)((u8 *)pipe_frame + 0x20))[6] = 0xff;
    ((word *)((u8 *)pipe_frame + 0x20))[7] = 0x24;
    ((word *)((u8 *)pipe_frame + 0x20))[8] = 0x12;
    ((word *)((u8 *)pipe_frame + 0x20))[9] = 0xff;
    ((word *)((u8 *)pipe_frame + 0x20))[10] = 0x23;
    ((word *)((u8 *)pipe_frame + 0x20))[0xb] = 0x11;
    s1st_memset((int)(((word *)((u8 *)pipe_frame + 0x20)) + 0xc),0,6, 0xff);
    ((word *)((u8 *)pipe_frame + 0x20))[0xc] = 0xffff;
    pcVar2 = (code *)0x6062be8;
  }
  (*pcVar2)(pwVar4);
  iVar1 = x002_flag_test(0x817);
  if (iVar1 == 0) {
    puVar3 = (undefined1 *)0x205;
    pcVar2 = (code *)0x602a09c;
  }
  else {
    puVar3 = ((undefined1 *)((u8 *)pipe_frame + 0x40));
    s1st_memcpy((int)puVar3,0x605e108,0x24);
    pcVar2 = (code *)0x6062be8;
  }
  (*pcVar2)(puVar3);
  iVar1 = x002_flag_test(0x818);
  if (iVar1 == 0) {
    puVar3 = (undefined1 *)0x202;
    pcVar2 = (code *)0x602a09c;
  }
  else {
    puVar3 = ((undefined1 *)((u8 *)pipe_frame + 0x64));
    s1st_memcpy((int)puVar3,0x605e12c,0x24);
    pcVar2 = (code *)0x6062be8;
  }
  (*pcVar2)(puVar3);
  iVar1 = x002_flag_test(0x819);
  if (iVar1 == 0) {
    pwVar4 = (word *)0x201;
    pcVar2 = (code *)0x602a09c;
  }
  else {
    pwVar4 = ((word *)((u8 *)pipe_frame + 0x88));
    ((word *)((u8 *)pipe_frame + 0x88))[0] = 0xff;
    ((word *)((u8 *)pipe_frame + 0x88))[1] = 0x20;
    ((word *)((u8 *)pipe_frame + 0x88))[2] = 0x1c;
    ((word *)((u8 *)pipe_frame + 0x88))[3] = 0xff;
    ((word *)((u8 *)pipe_frame + 0x88))[4] = 0x21;
    ((word *)((u8 *)pipe_frame + 0x88))[5] = 0x1c;
    ((word *)((u8 *)pipe_frame + 0x88))[6] = 0xff;
    ((word *)((u8 *)pipe_frame + 0x88))[7] = 0x22;
    ((word *)((u8 *)pipe_frame + 0x88))[8] = 0x1c;
    ((word *)((u8 *)pipe_frame + 0x88))[9] = 0xff;
    ((word *)((u8 *)pipe_frame + 0x88))[10] = 0x21;
    ((word *)((u8 *)pipe_frame + 0x88))[0xb] = 0x1b;
    s1st_memset((int)(((word *)((u8 *)pipe_frame + 0x88)) + 0xc),0,6, 0xff);
    ((word *)((u8 *)pipe_frame + 0x88))[0xc] = 0xffff;
    pcVar2 = (code *)0x6062be8;
  }
  (*pcVar2)(pwVar4);
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 5) {
    iVar1 = x002_flag_test(0x81b);
    if (iVar1 == 0) {
      s1st_sound_cmd(0xf);
      s1st_sound_pump();
      pcVar2 = (code *)0x605ff3c;
    }
    else {
      s1st_sound_cmd(0x31);
      s1st_sound_pump();
      pcVar2 = (code *)0x605ea9c;
    }
    (*pcVar2)();
    s1st_sound_cmd(0xf0);
    s1st_wait_frames(0x1e);
    x002_play_scene_music();
    f_060604E4();
  }
  return 0;
}

ORIG(0x0605E478) void f_0605E478(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  s1st_sound_cmd(0xf0);
  iVar1 = x022_camera_obj();
  *(undefined1 *)(iVar1 + 0x5d) = 0;
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x2000;
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x3700000,0x4d00000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x022_actor_turn_to(0x14,0x4000);
  x022_wait(0x28);
  s1st_sound_cmd(0x31);
  x022_actor_set_pos(0x3e,0x3110000,0x3cf0000);
  (*(volatile u32 *)0x06023B04) = 0x966;
  x022_say(0x3e,0x80);
  x022_actor_boing(0x14,1);
  x022_wait(10);
  x022_actor_turn_to(0x14,-0x6000);
  iVar1 = x022_actor_get(0x14);
  if (iVar1 != 0) {
    x022_actor_set_pos(0x17,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
  }
  iVar1 = x022_actor_get(0x14);
  if (iVar1 != 0) {
    x022_actor_set_pos(0x16,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
  }
  iVar1 = x022_actor_get(0x14);
  if (iVar1 != 0) {
    x022_actor_set_pos(0x15,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
  }
  iVar1 = x022_actor_get(0x14);
  if (iVar1 != 0) {
    x022_actor_set_pos(0x3d,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
  }
  x022_actor_set_anim(0x15,2);
  x022_actor_walk_to(0x15,0x3500000,0x4f00000);
  x022_actor_set_anim(0x16,2);
  x022_actor_walk_to(0x16,0x3300000,0x4d00000);
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x3500000,0x4d00000);
  x022_actor_set_anim(0x17,2);
  x022_actor_walk_to(0x17,0x3300000,0x4f00000);
  x022_actor_wait_move(0x17);
  x022_actor_set_anim(0x17,1);
  x022_actor_set_anim(0x15,1);
  x022_actor_set_anim(0x16,1);
  x022_actor_set_anim(0x3d,1);
  x022_actor_run_script_arg(0x15,-0x6000,0x60642e8);
  x022_actor_turn_to(0x16,-0x6000);
  x022_actor_run_script_arg(0x17,-0x6000,0x60642e8);
  x022_actor_turn_to(0x3d,-0x6000);
  x022_wait(0x1e);
  x022_actor_run_script(0x15,0x60642c0);
  x022_actor_run_script(0x17,0x60642c0);
  x022_actors_face_each_other(0x3d,0x15);
  x022_actors_face_each_other(0x16,0x17);
  x022_wait(0x14);
  x022_actor_run_script_arg(0x15,-0x6000,0x60642e8);
  x022_actor_turn_to(0x3d,-0x6000);
  x022_actor_run_script_arg(0x17,-0x6000,0x60642e8);
  x022_actor_turn_to(0x16,-0x6000);
  x022_wait(10);
  x022_actor_run_script(0x15,0x60642c0);
  x022_actor_run_script(0x17,0x60642c0);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x6000;
  x022_camera_move(0x2cd0000,-1,0x4130000,1);
  x022_camera_wait();
  x022_actor_set_pos(0x40,0x4d00000,0x5540000);
  x022_wait(0x1e);
  x022_actor_boing(0x3e,1);
  x022_wait(10);
  x022_say(0x3e,0x80);
  x022_wait(10);
  x022_say(0x40,0x80);
  *(word *)((*(volatile u32 *)0x0603CA80) + 0x14) = 0x3000;
  x022_camera_set_speed(0x100000,0x80000);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x3000;
  x022_camera_follow(0x40,1);
  x022_camera_wait();
  x022_wait(0x1e);
  x022_actor_set_pos(0x41,0x4d00000,0x6d20000);
  x022_wait(0x1e);
  x022_actor_set_anim(0x40,4);
  x022_actor_wait_anim(0x40);
  x022_wait(10);
  x022_say(0x40,0x80);
  x022_wait(0x1e);
  x022_say(0x41,0x80);
  x022_wait(10);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x1000;
  x022_camera_follow(0x41,1);
  x022_camera_wait();
  x022_wait(0x28);
  x022_say(0x41,0x80);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x6000;
  x022_camera_follow(0x40,1);
  x022_camera_wait();
  x022_wait(0x3c);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  x022_say(0x40,0x80);
  x022_actor_turn_toward(0x40,0x41);
  x022_wait(0x14);
  x022_actor_turn_to(0x40,-0x2000);
  x022_wait(10);
  x022_actor_set_anim(0x40,5);
  x022_actor_wait_anim(0x40);
  x022_say(0x40,0x80);
  x022_actor_set_anim(0x40,7);
  x022_actor_run_script_arg(0x14,0x2000,0x60642e8);
  x022_actor_run_script_arg(0x3d,0x2000,0x60642e8);
  x022_actor_run_script_arg(0x15,0x2000,0x60642e8);
  x022_actor_run_script_arg(0x16,0x2000,0x60642e8);
  x022_actor_turn_to(0x17,0x2000);
  x022_wait(0x1e);
  x022_actor_run_script(0x14,0x60642c0);
  x022_actor_run_script(0x3d,0x60642c0);
  x022_actor_run_script(0x15,0x60642c0);
  x022_actor_run_script(0x16,0x60642c0);
  x022_actor_set_anim(0x40,1);
  x022_actor_turn_to(0x40,-0x5000);
  x022_actor_boing(0x40,1);
  x022_wait(10);
  x022_say(0x40,0x80);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x1000;
  x022_camera_follow(0x41,1);
  x022_camera_wait();
  x022_wait(0x28);
  x022_actor_boing(0x41,1);
  x022_wait(10);
  x022_actor_turn_to(0x41,-0x6000);
  x022_wait(0x14);
  x022_actor_turn_to(0x41,-0x8000);
  x022_wait(10);
  x022_actor_turn_to(0x41,-0x6000);
  x022_wait(0x28);
  x022_say(0x41,0x80);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xa000;
  x022_camera_move(0x3820000,-1,0x5170000,1);
  x022_camera_wait();
  x022_wait(0x1e);
  x022_actors_face_each_other(0x16,0x17);
  x022_wait(0x14);
  x022_actor_run_script_tgt(0x16,0x10014,0x60642d4);
  x022_actor_turn_toward(0x17,0x14);
  x022_wait(10);
  x022_actor_run_script(0x16,0x60642c0);
  x022_say(0x17,0x80);
  x022_actor_turn_toward(0x16,0x17);
  x022_say(0x16,0x80);
  x022_actors_face_each_other(0x14,0x15);
  x022_wait(0x14);
  x022_actor_run_script_tgt(0x14,0x10040,0x60642d4);
  x022_actor_turn_toward(0x15,0x40);
  x022_wait(10);
  x022_actor_run_script(0x14,0x60642c0);
  x022_say(0x14,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x3d,0x14);
  x022_wait(10);
  x022_actor_boing(0x3d,1);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x002_prefetch_exit(3);
  x022_wait(10);
  x022_actors_face_each_other(0x14,0x15);
  x022_wait(0x14);
  x022_actor_set_anim(0x14,3);
  x022_actor_set_anim(0x15,3);
  x022_actor_wait_anim(0x15);
  x022_wait(10);
  x022_actor_run_script_tgt(0x14,0x10040,0x60642d4);
  x022_actor_turn_toward(0x15,0x40);
  x022_wait(0x1e);
  x022_actor_run_script(0x14,0x60642c0);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_flag_set(0x81a);
  x002_cutscene_end();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 3;
  return;
}

ORIG(0x06061074) void f_06061074(void)
{
  s32 extraout_r0;
  undefined2 *puVar1;
  int iVar2;
  undefined4 pipe_r0;
  undefined4 extraout_r0_00;
  
  iVar2 = x002_flag_test(0x81b);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  if (iVar2 == 0) {
    (*(s16 *volatile *)0x0603CA80)[1] = 0x2000;
    extraout_r0 = x022_camera_move(0x5b00000,-1,0x6000000,1);
    pipe_r0 = ((s32 (*)())x022_camera_wait)();
    return;
  }
  (*(s16 *volatile *)0x0603CA80)[1] = 0xf000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  x022_camera_move(0x4d00000,-1,0x6900000,0);
  return;
}

ORIG(0x06061100) void f_06061100(void)
{
  s32 extraout_r0;
  undefined2 *puVar1;
  int iVar2;
  undefined4 pipe_r0;
  undefined4 extraout_r0_00;
  
  iVar2 = x002_flag_test(0x81b);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  if (iVar2 == 0) {
    (*(s16 *volatile *)0x0603CA80)[1] = 0x5000;
    extraout_r0 = x022_camera_move(0x56d0000,-1,0x5880000,1);
    pipe_r0 = ((s32 (*)())x022_camera_wait)();
    return;
  }
  (*(s16 *volatile *)0x0603CA80)[1] = 0x5000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  x022_camera_move(0x56d0000,-1,0x5880000,0);
  return;
}

ORIG(0x060616EC) void f_060616EC(void)
{
  int iVar1;
  int iVar2;
  
  iVar1 = x022_actor_get(0x41);
  *(int *)(iVar1 + 0xc) = (*(volatile u32 *)0x060648C0) + (*(volatile u32 *)0x0606487C);
  iVar1 = x022_actor_get(0x41);
  iVar2 = x022_actor_get(0x41);
  *(undefined4 *)(iVar1 + 0x3c) = *(undefined4 *)(iVar2 + 0xc);
  iVar1 = x022_actor_get(0x41);
  *(int *)(iVar1 + 0x14) = (*(volatile u32 *)0x060648C4) + (*(volatile u32 *)0x06064878);
  iVar1 = x022_actor_get(0x41);
  iVar2 = x022_actor_get(0x41);
  *(undefined4 *)(iVar1 + 0x44) = *(undefined4 *)(iVar2 + 0x14);
  return;
}

ORIG(0x06061750) void f_06061750(void)
{
  int iVar1;
  int iVar2;
  
  iVar1 = x022_actor_get(0x40);
  *(int *)(iVar1 + 0xc) = (*(volatile u32 *)0x06064870) + (*(volatile u32 *)0x0606487C);
  iVar1 = x022_actor_get(0x40);
  iVar2 = x022_actor_get(0x40);
  *(undefined4 *)(iVar1 + 0x3c) = *(undefined4 *)(iVar2 + 0xc);
  iVar1 = x022_actor_get(0x40);
  *(int *)(iVar1 + 0x14) = (*(volatile u32 *)0x06064904) + (*(volatile u32 *)0x06064878);
  iVar1 = x022_actor_get(0x40);
  iVar2 = x022_actor_get(0x40);
  *(undefined4 *)(iVar1 + 0x44) = *(undefined4 *)(iVar2 + 0x14);
  return;
}

