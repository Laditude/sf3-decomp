/* X1HASBTL.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_memcpy ((s32 (*)())0x06020F08)
#define s1st_memset ((s32 (*)())0x06020EB4)
#define s1st_sound_pump ((s32 (*)())FN1ST(0x0601293C))
#define f_060604E4 ((s32 (*)())FN(0x060604E4))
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
    pcVar2 = (code *)FN(0x06062BE8);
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
    pcVar2 = (code *)FN(0x06062BE8);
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
    pcVar2 = (code *)FN(0x06062BE8);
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
    pcVar2 = (code *)FN(0x06062BE8);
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
    pcVar2 = (code *)FN(0x06062BE8);
  }
  (*pcVar2)(pwVar4);
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 5) {
    iVar1 = x002_flag_test(0x81b);
    if (iVar1 == 0) {
      s1st_sound_cmd(0xf);
      s1st_sound_pump();
      pcVar2 = (code *)FN(0x0605FF3C);
    }
    else {
      s1st_sound_cmd(0x31);
      s1st_sound_pump();
      pcVar2 = (code *)FN(0x0605EA9C);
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

/* ---- tools/decomp/scene_pipe.py, 2026-11-08: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_09ADC ((s32 (*)())0x06009ADC)
#define s1st_0A274 ((s32 (*)())FN1ST(0x0600A274))
#define s1st_15620 ((s32 (*)())0x06015620)
#define s1st_15650 ((s32 (*)())0x06015650)
#define s1st_1568A ((s32 (*)())0x0601568A)
#define s1st_C91C ((s32 (*)())FN1ST(0x0600C91C))
#define s1st_CC60 ((s32 (*)())FN1ST(0x0600CC60))
#define s1st_cos ((s32 (*)())FN1ST(0x060057E0))
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define f_0606121C ((s32 (*)())FN(0x0606121C))
#undef f_060604E4
void f_0605EA9C(void);
void f_0605FF3C(void);
void f_060604E4(void);
void f_06061284(void);
void f_060614C0(void);

ORIG(0x0605EA9C) void f_0605EA9C(void)
{
  /* funcdiff: --stub 06070474=0,060701E0=0,06070150=0x060E0000,06070168=0,060703F0=0,060703E4=0,060701B0=0,060701A4=0,06070210=0,060701F8=0,060701BC=0,06070198=0,0607018C=0,06070204=0,0607024C=0,0607027C=0,06070294=0x060E0000,06070264=0,06070288=0,060700C0=0,060700E4=0,06070000=0,06014090=0 --nargs 06070474=2,060701E0=2,06070150=1,06070168=2,060703F0=3,060703E4=3,060701B0=2,060701A4=3,06070210=2,060701F8=2,060701BC=1,06070198=1,0607018C=3,06070204=2,0607024C=2,0607027C=4,06070294=0,06070264=2,06070288=0,060700C0=1,060700E4=2,06070000=1 */
  /* battle cutscene: its X022 exports (the state has X012 at their slots) are stubbed, so the grid runs the whole sequence and compares each call's arguments */
  word *pwVar1;
  int iVar2;
  
  x002_cutscene_begin();
  x022_actor_set_pos(0x14,0x5b00000,0x6300000);
  x022_actor_set_pos(0x3d,0x5d00000,0x6100000);
  x022_actor_set_pos(0x15,0x5900000,0x6100000);
  x022_actor_set_pos(0x16,0x5900000,0x5f00000);
  x022_actor_set_pos(0x17,0x5d00000,0x5f00000);
  x022_actor_set_pos(0x41,0x5b00000,0x6700000);
  x022_actor_set_pos(0x40,0x4d00000,0x7900000);
  x022_actor_run_script_arg(0x14,0,0x60642e8);
  x022_actor_run_script_arg(0x3d,0,0x60642e8);
  x022_actor_run_script_arg(0x15,0,0x60642e8);
  x022_actor_run_script_arg(0x16,0,0x60642e8);
  x022_actor_run_script_arg(0x17,0,0x60642e8);
  x022_actor_run_script_arg(0x41,-0x8000,0x60642e8);
  x022_actor_turn_to(0x40,0x6000);
  (*(volatile u32 *)0x06064878) = 0xc00000;
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  pwVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x6000;
  *(*(u16 *volatile *)0x0603CA20) = *pwVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  x022_camera_follow(0x14,0);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_actor_run_script(0x14,0x60642c0);
  x022_actor_run_script(0x3d,0x60642c0);
  x022_actor_run_script(0x15,0x60642c0);
  x022_actor_run_script(0x16,0x60642c0);
  x022_actor_run_script(0x17,0x60642c0);
  x022_actor_run_script(0x41,0x60642c0);
  x022_wait(0x1e);
  x022_actor_set_anim(0x41,4);
  x022_actor_wait_anim(0x41);
  (*(volatile u32 *)0x06023B04) = 0x974;
  x022_portrait_preload(0x16);
  x022_say(0x41,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x16,3);
  x022_actor_wait_anim(0x16);
  x022_say(0x16,0x80);
  x022_wait(10);
  x022_actor_balloon(0x41,0);
  x022_wait(10);
  x022_actor_boing(0x41,1);
  x022_wait(10);
  x022_say(0x41,0x80);
  x022_wait(0x14);
  x022_actors_face_each_other(0x3d,0x15);
  x022_wait(0x14);
  x022_actor_turn_toward(0x15,0x41);
  x022_actor_turn_toward(0x3d,0x41);
  x022_wait(10);
  x022_actor_set_anim(0x15,4);
  x022_actor_wait_anim(0x15);
  x022_say(0x15,0x80);
  x022_wait(0x14);
  x022_actor_set_anim(0x41,4);
  x022_actor_wait_anim(0x41);
  x022_say(0x41,0x80);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_wait(0x1e);
  x022_actor_boing(0x41,1);
  x022_wait(10);
  x022_say(0x41,0x80);
  x022_actor_set_anim(0x16,3);
  x022_actor_wait_anim(0x16);
  x022_wait(10);
  x022_say(0x16,0x80);
  x022_wait(0x14);
  x022_actor_set_anim(0x41,3);
  x022_actor_wait_anim(0x41);
  x022_say(0x41,0x80);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_balloon(0x41,0);
  x022_wait(10);
  x022_actor_turn_toward(0x41,0x40);
  x022_wait(0x14);
  (*(u16 *volatile *)0x0603CA80)[10] = 0x4000;
  x022_camera_set_speed(0x100000,0x80000);
  (*(u16 *volatile *)0x0603CA80)[1] = 0xf000;
  x022_camera_follow(0x40,1);
  x022_camera_wait();
  x022_wait(0x1e);
  x022_actor_run_script_tgt(0x14,0x10040,0x60642d4);
  x022_actor_run_script_tgt(0x3d,0x10040,0x60642d4);
  x022_actor_run_script_tgt(0x15,0x10040,0x60642d4);
  x022_actor_run_script_tgt(0x16,0x10040,0x60642d4);
  x022_actor_run_script_tgt(0x17,0x10040,0x60642d4);
  x022_wait(0x1e);
  x022_actor_run_script(0x14,0x60642c0);
  x022_actor_run_script(0x3d,0x60642c0);
  x022_actor_run_script(0x15,0x60642c0);
  x022_actor_run_script(0x16,0x60642c0);
  x022_actor_run_script(0x17,0x60642c0);
  x022_actor_boing(0x40,1);
  x022_wait(10);
  x022_say(0x40,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x40,4);
  x022_actor_wait_anim(0x40);
  x022_say(0x40,0x80);
  x022_wait(0x14);
  x022_say(0x41,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x40,4);
  x022_actor_wait_anim(0x40);
  x022_say(0x40,0x80);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  x022_say(0x40,0x80);
  x022_wait(0x1e);
  x022_actor_turn_to(0x40,0x2000);
  x022_wait(3);
  x022_actor_boing(0x40,1);
  x022_wait(0x14);
  x022_say(0x40,0x80);
  x022_wait(10);
  x022_say(0x41,0x80);
  x022_actor_boing(0x40,1);
  x022_wait(10);
  x022_actor_turn_toward(0x40,0x41);
  x022_wait(10);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x6000;
  x022_camera_follow(0x14,1);
  x022_camera_wait();
  x022_wait(0x28);
  x022_actor_turn_to(0x41,-0x8000);
  x022_wait(0x14);
  x022_actor_set_anim(0x41,4);
  x022_actor_wait_anim(0x41);
  x022_say(0x41,0x80);
  x022_actor_boing(0x16,1);
  x022_wait(10);
  x022_actor_turn_to(0x16,0);
  x022_say(0x16,0x80);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_wait(10);
  x022_actor_turn_to(0x14,-0x8000);
  x022_wait(10);
  x022_say(0x14,0x80);
  x022_wait(10);
  x022_actor_balloon(0x15,0);
  x022_wait(10);
  x022_actor_turn_toward(0x15,0x14);
  x022_actor_turn_toward(0x14,0x15);
  x022_wait(0x14);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_wait(0x14);
  x022_actor_boing(0x17,1);
  x022_wait(10);
  x022_actor_turn_toward(0x17,0x14);
  x022_say(0x17,0x80);
  x022_wait(0x1e);
  x022_actor_run_script_tgt(0x15,0x10041,0x60642d4);
  iVar2 = x022_actor_get(0x15);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x15,2);
  x022_actor_walk_to(0x15,0x5700000,0x6100000);
  x022_actor_wait_move(0x15);
  x022_actor_set_anim(0x15,1);
  x022_wait(1);
  iVar2 = x022_actor_get(0x15);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  x022_actor_run_script_tgt(0x16,0x10041,0x60642d4);
  iVar2 = x022_actor_get(0x16);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x16,2);
  x022_actor_walk_to(0x16,0x5900000,0x6100000);
  x022_actor_wait_move(0x16);
  x022_actor_set_anim(0x16,1);
  x022_wait(1);
  iVar2 = x022_actor_get(0x16);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  x022_actor_run_script_tgt(0x3d,0x10041,0x60642d4);
  iVar2 = x022_actor_get(0x3d);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x5b00000,0x6100000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d,1);
  x022_wait(1);
  iVar2 = x022_actor_get(0x3d);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  x022_actor_run_script_tgt(0x17,0x10041,0x60642d4);
  iVar2 = x022_actor_get(0x17);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x17,2);
  x022_actor_walk_to(0x17,0x5d00000,0x6100000);
  x022_actor_wait_move(0x17);
  x022_actor_set_anim(0x17,1);
  x022_wait(1);
  iVar2 = x022_actor_get(0x17);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  x022_actor_balloon(0x41,0);
  x022_wait(10);
  x022_actor_boing(0x41,1);
  x022_wait(10);
  x022_camera_set_speed(0x20000,0x10000);
  x022_camera_move(0x5530000,-1,0x6240000,1);
  iVar2 = x022_actor_get(0x15);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x15,2);
  x022_actor_walk_to(0x15,0x5500000,0x6100000);
  x022_actor_wait_move(0x15);
  x022_actor_set_anim(0x15,1);
  x022_wait(1);
  iVar2 = x022_actor_get(0x15);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  iVar2 = x022_actor_get(0x16);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x16,2);
  x022_actor_walk_to(0x16,0x5700000,0x6100000);
  x022_actor_wait_move(0x16);
  x022_actor_set_anim(0x16,1);
  x022_wait(1);
  iVar2 = x022_actor_get(0x16);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  iVar2 = x022_actor_get(0x3d);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x5900000,0x6100000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d,1);
  x022_wait(1);
  iVar2 = x022_actor_get(0x3d);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  iVar2 = x022_actor_get(0x17);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x17,2);
  x022_actor_walk_to(0x17,0x5b00000,0x6100000);
  x022_actor_wait_move(0x17);
  x022_actor_set_anim(0x17,1);
  x022_wait(1);
  iVar2 = x022_actor_get(0x17);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  x022_wait(10);
  iVar2 = x022_actor_get(0x15);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x15,2);
  x022_actor_walk_to(0x15,0x5500000,0x5f00000);
  x022_actor_wait_move(0x15);
  x022_actor_set_anim(0x15,1);
  x022_wait(1);
  iVar2 = x022_actor_get(0x15);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  iVar2 = x022_actor_get(0x16);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x16,2);
  x022_actor_walk_to(0x16,0x5500000,0x6100000);
  x022_actor_wait_move(0x16);
  x022_actor_set_anim(0x16,1);
  x022_wait(1);
  iVar2 = x022_actor_get(0x16);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  iVar2 = x022_actor_get(0x3d);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x5700000,0x6100000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d,1);
  x022_wait(1);
  iVar2 = x022_actor_get(0x3d);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  iVar2 = x022_actor_get(0x17);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x17,2);
  x022_actor_walk_to(0x17,0x5900000,0x6100000);
  x022_actor_wait_move(0x17);
  x022_actor_set_anim(0x17,1);
  x022_wait(1);
  iVar2 = x022_actor_get(0x17);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  x022_wait(10);
  iVar2 = x022_actor_get(0x15);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x15,2);
  x022_actor_walk_to(0x15,0x5500000,0x5d00000);
  x022_actor_wait_move(0x15);
  x022_actor_set_anim(0x15,1);
  x022_wait(1);
  iVar2 = x022_actor_get(0x15);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  iVar2 = x022_actor_get(0x16);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x16,2);
  x022_actor_walk_to(0x16,0x5500000,0x5f00000);
  x022_actor_wait_move(0x16);
  x022_actor_set_anim(0x16,1);
  x022_wait(1);
  iVar2 = x022_actor_get(0x16);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  iVar2 = x022_actor_get(0x3d);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x5500000,0x6100000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d,1);
  x022_wait(1);
  iVar2 = x022_actor_get(0x3d);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  iVar2 = x022_actor_get(0x17);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x17,2);
  x022_actor_walk_to(0x17,0x5700000,0x6100000);
  x022_actor_wait_move(0x17);
  x022_actor_set_anim(0x17,1);
  x022_wait(1);
  iVar2 = x022_actor_get(0x17);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  x022_actor_run_script_tgt(0x14,0x10041,0x60642d4);
  iVar2 = x022_actor_get(0x14);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x5b00000,0x6100000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x022_wait(1);
  iVar2 = x022_actor_get(0x14);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  x022_wait(10);
  iVar2 = x022_actor_get(0x15);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x15,2);
  x022_actor_walk_to(0x15,0x5500000,0x5b00000);
  x022_actor_wait_move(0x15);
  x022_actor_set_anim(0x15,1);
  x022_wait(1);
  iVar2 = x022_actor_get(0x15);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  iVar2 = x022_actor_get(0x16);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x16,2);
  x022_actor_walk_to(0x16,0x5500000,0x5d00000);
  x022_actor_wait_move(0x16);
  x022_actor_set_anim(0x16,1);
  x022_wait(1);
  iVar2 = x022_actor_get(0x16);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  iVar2 = x022_actor_get(0x3d);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x5500000,0x5f00000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d,1);
  x022_wait(1);
  iVar2 = x022_actor_get(0x3d);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  iVar2 = x022_actor_get(0x17);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x17,2);
  x022_actor_walk_to(0x17,0x5500000,0x6100000);
  x022_actor_wait_move(0x17);
  x022_actor_set_anim(0x17,1);
  x022_wait(1);
  iVar2 = x022_actor_get(0x17);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  iVar2 = x022_actor_get(0x14);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x5900000,0x6100000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x022_wait(1);
  iVar2 = x022_actor_get(0x14);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  x022_wait(10);
  iVar2 = x022_actor_get(0x15);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x15,2);
  x022_actor_walk_to(0x15,0x5500000,0x5900000);
  x022_actor_wait_move(0x15);
  x022_actor_set_anim(0x15,1);
  x022_wait(1);
  iVar2 = x022_actor_get(0x15);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  iVar2 = x022_actor_get(0x16);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x16,2);
  x022_actor_walk_to(0x16,0x5500000,0x5b00000);
  x022_actor_wait_move(0x16);
  x022_actor_set_anim(0x16,1);
  x022_wait(1);
  iVar2 = x022_actor_get(0x16);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  iVar2 = x022_actor_get(0x3d);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x5500000,0x5d00000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d,1);
  x022_wait(1);
  iVar2 = x022_actor_get(0x3d);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  iVar2 = x022_actor_get(0x17);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x17,2);
  x022_actor_walk_to(0x17,0x5500000,0x5f00000);
  x022_actor_wait_move(0x17);
  x022_actor_set_anim(0x17,1);
  x022_wait(1);
  iVar2 = x022_actor_get(0x17);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  iVar2 = x022_actor_get(0x14);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x5700000,0x6100000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x022_wait(1);
  iVar2 = x022_actor_get(0x14);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  x022_wait(10);
  iVar2 = x022_actor_get(0x15);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x15,2);
  x022_actor_walk_to(0x15,0x5300000,0x5900000);
  x022_actor_wait_move(0x15);
  x022_actor_set_anim(0x15,1);
  x022_wait(1);
  iVar2 = x022_actor_get(0x15);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  iVar2 = x022_actor_get(0x16);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x16,2);
  x022_actor_walk_to(0x16,0x5500000,0x5900000);
  x022_actor_wait_move(0x16);
  x022_actor_set_anim(0x16,1);
  x022_wait(1);
  iVar2 = x022_actor_get(0x16);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  iVar2 = x022_actor_get(0x3d);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x5500000,0x5b00000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d,1);
  x022_wait(1);
  iVar2 = x022_actor_get(0x3d);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  iVar2 = x022_actor_get(0x17);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x17,2);
  x022_actor_walk_to(0x17,0x5500000,0x5d00000);
  x022_actor_wait_move(0x17);
  x022_actor_set_anim(0x17,1);
  x022_wait(1);
  iVar2 = x022_actor_get(0x17);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  iVar2 = x022_actor_get(0x14);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x5500000,0x6100000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x022_wait(1);
  iVar2 = x022_actor_get(0x14);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  x022_wait(10);
  iVar2 = x022_actor_get(0x3d);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x5300000,0x5b00000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d,1);
  x022_wait(1);
  iVar2 = x022_actor_get(0x3d);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  iVar2 = x022_actor_get(0x17);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x17,2);
  x022_actor_walk_to(0x17,0x5500000,0x5b00000);
  x022_actor_wait_move(0x17);
  x022_actor_set_anim(0x17,1);
  x022_wait(1);
  iVar2 = x022_actor_get(0x17);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  iVar2 = x022_actor_get(0x14);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x5500000,0x5f00000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x022_wait(1);
  iVar2 = x022_actor_get(0x14);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  x022_wait(0x14);
  iVar2 = x022_actor_get(0x14);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x5500000,0x5d00000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x022_wait(1);
  iVar2 = x022_actor_get(0x14);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  x022_actor_run_script(0x14,0x60642c0);
  x022_actor_run_script(0x3d,0x60642c0);
  x022_actor_run_script(0x15,0x60642c0);
  x022_actor_run_script(0x16,0x60642c0);
  x022_actor_run_script(0x17,0x60642c0);
  x022_wait(0x1e);
  x022_actor_boing(0x3d,1);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_boing(0x41,1);
  x022_wait(10);
  x022_actor_set_anim(0x41,4);
  x022_actor_wait_anim(0x41);
  x022_say(0x41,0x80);
  x022_wait(0x14);
  x022_actor_set_anim(0x15,3);
  x022_actor_wait_anim(0x15);
  x022_say(0x15,0x80);
  x022_wait(0x1e);
  x022_actor_set_anim(0x41,3);
  x022_actor_wait_anim(0x41);
  x022_wait(0x14);
  x022_actor_turn_toward(0x41,0x40);
  x022_wait(0x14);
  x022_say(0x41,0x80);
  x022_wait(0x14);
  x022_say(0x40,0x80);
  x022_wait(0x14);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  (*(volatile u32 *)0x06064878) = 0;
  x022_actor_set_pos(0x14,0x4d00000,0x6900000);
  x022_actor_set_pos(0x3d,0x4f00000,0x6700000);
  x022_actor_set_pos(0x15,0x4b00000,0x6700000);
  x022_actor_set_pos(0x16,0x4e00000,0x6500000);
  x022_actor_set_pos(0x17,0x4c00000,0x6500000);
  x022_actor_set_pos(0x41,0x4d00000,0x6d00000);
  (*(volatile u32 *)0x060648C0) = 0x4d00000;
  (*(volatile u32 *)0x060648C4) = 0x6d00000;
  x022_actor_set_pos(0x40,0x4f00000,0x6e00000);
  (*(volatile u32 *)0x06064870) = 0x4f00000;
  (*(volatile u32 *)0x06064904) = 0x6e00000;
  x022_actor_run_script_arg(0x14,0,0x60642e8);
  x022_actor_run_script_arg(0x3d,0,0x60642e8);
  x022_actor_run_script_arg(0x15,0,0x60642e8);
  x022_actor_run_script_arg(0x16,0,0x60642e8);
  x022_actor_run_script_arg(0x17,0,0x60642e8);
  x022_actor_run_script_arg(0x40,-0x8000,0x60642e8);
  x022_actor_turn_to(0x41,-0x8000);
  pwVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0xf000;
  *(*(u16 *volatile *)0x0603CA20) = *pwVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  x022_camera_move(0x4d00000,-1,0x6900000,0);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_actor_run_script(0x14,0x60642c0);
  x022_actor_run_script(0x3d,0x60642c0);
  x022_actor_run_script(0x15,0x60642c0);
  x022_actor_run_script(0x16,0x60642c0);
  x022_actor_run_script(0x17,0x60642c0);
  x022_actor_run_script(0x40,0x60642c0);
  x022_wait(0x1e);
  x022_actor_boing(0x16,1);
  x022_wait(10);
  x022_say(0x16,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x41,0x40);
  x022_wait(0x14);
  x022_actor_turn_to(0x41,-0x8000);
  x022_actor_set_anim(0x41,3);
  x022_actor_wait_anim(0x41);
  x022_say(0x41,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x40,4);
  x022_actor_wait_anim(0x40);
  x022_say(0x40,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x14,3);
  x022_actor_set_anim(0x3d,3);
  x022_actor_set_anim(0x15,3);
  x022_actor_set_anim(0x16,3);
  x022_actor_set_anim(0x17,3);
  x022_actor_wait_anim(0x17);
  x022_wait(0x14);
  x022_actors_face_each_other(0x40,0x41);
  x022_wait(0x14);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  x022_actor_set_anim(0x41,3);
  x022_actor_wait_anim(0x41);
  pwVar1 = (*(u16 *volatile *)0x0603CA80);
  *(*(u16 *volatile *)0x0603CA80) = 0xf402;
  pwVar1[1] = 0xccd0;
  *(dword *)(pwVar1 + 2) = 0xfcee0000;
  s1st_sound_cmd(0x271);
  x022_wait(0x5a);
  x022_actor_run_script_tgt(0x40,0x10014,0x60642d4);
  x022_actor_run_script_tgt(0x41,0x10014,0x60642d4);
  s1st_task_add(FN(0x060616EC),0x100);
  s1st_task_add(FN(0x06061750),0x100);
  (*(volatile u8 *)0x06064880) = 1;
  x022_actor_boing(0x14,1);
  x022_actor_boing(0x3d,1);
  x022_actor_boing(0x15,1);
  x022_actor_boing(0x16,1);
  x022_actor_boing(0x17,1);
  x022_wait(0x1e);
  x022_actor_run_script_arg(0x14,-0x1000,0x60642e8);
  x022_actor_run_script_arg(0x3d,-0x1000,0x60642e8);
  x022_actor_run_script_arg(0x15,-0x1000,0x60642e8);
  x022_actor_run_script_arg(0x16,-0x1000,0x60642e8);
  x022_actor_run_script_arg(0x17,-0x1000,0x60642e8);
  x022_wait(0x3c);
  x022_actor_run_script_arg(0x14,-0x2000,0x60642e8);
  x022_actor_run_script_arg(0x3d,-0x2000,0x60642e8);
  x022_actor_run_script_arg(0x15,-0x2000,0x60642e8);
  x022_actor_run_script_arg(0x16,-0x2000,0x60642e8);
  x022_actor_run_script_arg(0x17,-0x2000,0x60642e8);
  x022_wait(0x5a);
  x022_say(0x40,0x80);
  x022_actor_run_script_arg(0x14,-0x3000,0x60642e8);
  x022_actor_run_script_arg(0x3d,-0x3000,0x60642e8);
  x022_actor_run_script_arg(0x15,-0x3000,0x60642e8);
  x022_actor_run_script_arg(0x16,-0x3000,0x60642e8);
  x022_actor_run_script_arg(0x17,-0x3000,0x60642e8);
  x022_wait(0x3c);
  x022_say(0x41,0x80);
  x022_wait(0x96);
  pwVar1 = (*(u16 *volatile *)0x0603CA80);
  *(*(u16 *volatile *)0x0603CA80) = 0xec00;
  pwVar1[1] = 0x1000;
  *(dword *)(pwVar1 + 2) = 0xfe000000;
  x022_wait(0x1e);
  (*(volatile u8 *)0x06064880) = 0;
  s1st_task_remove(FN(0x06061750));
  s1st_task_remove(FN(0x060616EC));
  x022_actor_run_script(0x14,0x60642c0);
  x022_actor_run_script(0x15,0x60642c0);
  x022_actor_run_script(0x3d,0x60642c0);
  x022_actor_run_script(0x16,0x60642c0);
  x022_actor_run_script(0x17,0x60642c0);
  x022_actor_set_pos(0x40,0x10000000,0x10000000);
  x022_actor_set_pos(0x41,0x10000000,0x10000000);
  (*(volatile u32 *)0x06064878) = 0x270f0000;
  x022_wait(0x1e);
  x022_actor_set_anim(0x16,3);
  x022_actor_wait_anim(0x16);
  x022_say(0x16,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x17,1);
  x022_wait(10);
  x022_actor_turn_toward(0x17,0x14);
  x022_wait(10);
  x022_say(0x17,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x14,1);
  x022_wait(10);
  x022_say(0x14,0x80);
  x022_wait(10);
  x022_actors_face_each_other(0x3d,0x15);
  x022_wait(0x14);
  x022_actor_turn_to(0x15,0x14);
  x022_actor_turn_to(0x3d,0x14);
  x022_wait(10);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x15,4);
  x022_actor_wait_anim(0x15);
  x022_say(0x15,0x80);
  x022_actor_balloon(0x16,0);
  x022_wait(10);
  x022_actor_boing(0x16,1);
  x022_wait(10);
  x022_actor_set_anim(0x16,4);
  x022_actor_wait_anim(0x16);
  x022_actor_set_anim(0x16,4);
  x022_actor_wait_anim(0x16);
  x022_say(0x16,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x17,1);
  x022_wait(10);
  x022_say(0x17,0x80);
  x022_wait(0x3c);
  return;
}

ORIG(0x0605FF3C) void f_0605FF3C(void)
{
  /* funcdiff: --stub 06070000=0,060700E4=0,060701BC=0,06070288=0,06014090=0,060701E0=0,060701F8=0,060701B0=0,0607027C=0,0607024C=0,06070210=0,060701A4=0,06070120=0,060703F0=0,060703E4=0,06070294=0x060E0000,06070264=0,0607021C=0,06070168=0 --nargs 06070000=1,060700E4=2,060701BC=1,06070288=0,060701E0=2,060701F8=2,060701B0=2,0607027C=4,0607024C=2,06070210=2,060701A4=3,06070120=3,060703F0=3,060703E4=3,06070294=0,06070264=2,0607021C=1,06070168=2 */
  /* battle cutscene: its X022 exports (the state has X012 at their slots) are stubbed, so the grid runs the whole sequence and compares each call's arguments */
  word *pwVar1;
  int iVar2;

  x002_cutscene_begin();
  x022_actor_set_pos(0x14,0x5b00000,0x6300000);
  x022_actor_set_pos(0x3d,0x5d00000,0x6100000);
  x022_actor_set_pos(0x15,0x5900000,0x6100000);
  x022_actor_set_pos(0x16,0x5900000,0x5f00000);
  x022_actor_set_pos(0x17,0x5d00000,0x5f00000);
  x022_actor_set_pos(0x41,0x5b00000,0x6700000);
  x022_actor_set_pos(0x40,0x4d00000,0x7900000);
  (*(volatile u32 *)0x06064870) = 0x4d00000;
  (*(volatile u32 *)0x06064904) = 0x6d00000;
  x022_actor_run_script_arg(0x14,0,0x60642e8);
  x022_actor_run_script_arg(0x3d,0,0x60642e8);
  x022_actor_run_script_arg(0x15,0,0x60642e8);
  x022_actor_run_script_arg(0x16,0,0x60642e8);
  x022_actor_run_script_arg(0x17,0,0x60642e8);
  x022_actor_run_script_arg(0x41,-0x2000,0x60642e8);
  x022_actor_turn_to(0x40,0x6000);
  (*(volatile u32 *)0x06064878) = 0xc00000;
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  pwVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x6000;
  *(*(u16 *volatile *)0x0603CA20) = *pwVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  x022_camera_follow(0x14,0);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_actor_run_script(0x14,0x60642c0);
  x022_actor_run_script(0x3d,0x60642c0);
  x022_actor_run_script(0x15,0x60642c0);
  x022_actor_run_script(0x16,0x60642c0);
  x022_actor_run_script(0x17,0x60642c0);
  x022_actor_run_script(0x41,0x60642c0);
  x022_wait(0x1e);
  x022_actor_boing(0x41,2);
  x022_wait(0x14);
  (*(volatile u32 *)0x06023B04) = 0x99a;
  x022_say(0x41,0x80);
  x022_wait(10);
  x022_say(0x40,0x80);
  x022_actor_boing(0x41,3);
  x022_wait(0x14);
  x022_say(0x41,0x80);
  x022_wait(10);
  x022_say(0x40,0x80);
  x022_actor_boing(0x41,3);
  x022_wait(0x1e);
  x022_actor_boing(0x41,2);
  x022_wait(0x14);
  x022_say(0x41,0x80);
  x022_actor_run_script(0x41,0x6064498);
  x022_wait(0x1e);
  x022_actor_vanish_fx(0x41);
  x022_wait(0x1e);
  x022_say_face(-1,0x80,0x91);
  x022_wait(0x1e);
  x022_actor_boing(0x16,1);
  x022_wait(10);
  x022_actor_set_anim(0x16,4);
  x022_actor_wait_anim(0x16);
  x022_say(0x16,0x80);
  x022_wait(0x14);
  x022_actor_set_anim(0x17,4);
  x022_actor_wait_anim(0x17);
  x022_say(0x17,0x80);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3d,0x16);
  x022_wait(10);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_say_face(-1,0x80,0x91);
  x022_actor_turn_to(0x14,-0x8000);
  x022_actor_turn_toward(0x15,0x3d);
  x022_actor_turn_toward(0x16,0x17);
  x022_wait(0x14);
  x022_actor_turn_to(0x14,-0x2000);
  x022_actor_run_script_arg(0x3d,-0x2000,0x60642e8);
  x022_actor_turn_to(0x15,-0x2000);
  x022_actor_run_script_arg(0x16,-0x2000,0x60642e8);
  x022_actor_turn_to(0x17,-0x2000);
  pwVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[10] = 0x4000;
  *pwVar1 = 0xf4b8;
  pwVar1[1] = 0xf61c;
  *(dword *)(pwVar1 + 2) = 0xfcd00000;
  x022_camera_follow(0x40,1);
  x022_camera_wait();
  x022_wait(0x2d);
  *(dword *)((*(u16 *volatile *)0x0603CA80) + 2) = 0xfe0c0000;
  x022_wait(0x1e);
  x022_actor_boing(0x40,1);
  x022_wait(10);
  x022_actor_set_anim(0x40,8);
  x022_actor_wait_anim(0x40);
  x022_say(0x40,0x80);
  x022_wait(0x14);
  x022_actor_set_anim(0x40,10);
  x022_actor_wait_anim(0x40);
  x022_say(0x40,0x80);
  x022_actor_set_anim(0x40,4);
  x022_actor_wait_anim(0x40);
  x022_say(0x40,0x80);
  x022_say(0x16,0x80);
  x022_actor_boing(0x40,1);
  x022_wait(10);
  x022_say(0x40,0x80);
  x022_wait(0x14);
  x022_say(0x17,0x80);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  x022_say(0x40,0x80);
  x022_wait(0x1e);
  pwVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[10] = 0x2000;
  pwVar1[1] = 0xddf0;
  *(dword *)(pwVar1 + 2) = 0xfce00000;
  x022_camera_move(0x4cc0000,-1,0x72a0000,1);
  x022_actor_run_script_tgt(0x40,0x10014,0x60642d4);
  s1st_task_add(FN(0x06061750),0x100);
  (*(volatile u8 *)0x06064880) = 2;
  x022_wait(300);
  x022_camera_set_speed(0x60000,0x30000);
  pwVar1 = (*(u16 *volatile *)0x0603CA80);
  *(*(u16 *volatile *)0x0603CA80) = 0xec00;
  pwVar1[1] = 0x2000;
  *(dword *)(pwVar1 + 2) = 0xfe700000;
  x022_camera_move(0x5b00000,-1,0x6100000,1);
  x022_camera_wait();
  x022_wait(0x1e);
  (*(volatile u8 *)0x06064880) = 0;
  s1st_task_remove(FN(0x06061750));
  (*(volatile u32 *)0x06064878) = 0x270f0000;
  x022_actor_set_pos(0x40,0x10000000,0x10000000);
  x022_actor_boing(0x14,1);
  x022_wait(10);
  x022_actor_set_anim(0x14,4);
  x022_actor_wait_anim(0x14);
  x022_say(0x14,0x80);
  x022_actor_boing(0x15,1);
  x022_wait(10);
  x022_actor_turn_toward(0x15,0x14);
  x022_wait(0x14);
  x022_say(0x15,0x80);
  x022_wait(10);
  x022_actor_boing(0x3d,1);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_actor_boing(0x16,1);
  x022_wait(10);
  x022_actor_set_anim(0x16,4);
  x022_actor_wait_anim(0x16);
  x022_say(0x16,0x80);
  x022_actor_boing(0x17,1);
  x022_wait(10);
  x022_actor_turn_toward(0x17,0x16);
  x022_wait(10);
  x022_actor_set_anim(0x17,4);
  x022_actor_wait_anim(0x17);
  x022_say(0x17,0x80);
  x022_actor_boing(0x15,1);
  x022_wait(10);
  x022_actor_turn_toward(0x15,0x17);
  x022_wait(10);
  x022_actor_set_anim(0x15,4);
  x022_actor_wait_anim(0x15);
  x022_say(0x15,0x80);
  x022_wait(0x1e);
  x022_actor_turn_toward(0x14,0x15);
  x022_wait(10);
  x022_say(0x14,0x80);
  x022_actor_turn_toward(0x3d,0x14);
  x022_wait(10);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_wait(0x3c);
  return;
}

ORIG(0x060604E4) void f_060604E4(void)
{
  /* funcdiff: --stub 060701E0=0,06070168=0,060703F0=0,060703E4=0,060701B0=0,060701A4=0,0607015C=0,06070210=0,060701F8=0,060701BC=0,06070198=0,0607018C=0,06070204=0,0607027C=0,06070264=0,06070288=0,060700E4=0,06070000=0,06014090=0 --nargs 060701E0=2,06070168=2,060703F0=3,060703E4=3,060701B0=2,060701A4=3,0607015C=3,06070210=2,060701F8=2,060701BC=1,06070198=1,0607018C=3,06070204=2,0607027C=4,06070264=2,06070288=0,060700E4=2,06070000=1 */
  /* battle cutscene: its X022 exports (the state has X012 at their slots) are stubbed, so the grid runs the whole sequence and compares each call's arguments */
  int iVar1;
  word wVar2;
  dword dVar3;
  dword dVar4;
  
  x022_actor_set_pos(0x3e,0x5900000,0x56c0000);
  x022_actor_set_pos(0x3f,0x5700000,0x5540000);
  iVar1 = x002_flag_test(0x81b);
  if (iVar1 == 0) {
    x022_actor_turn_to(0x3e,0);
    x022_actor_turn_to(0x3f,0);
  }
  else {
    x022_actor_turn_to(0x3e,-0x2000);
    x022_actor_turn_to(0x3f,-0x2000);
  }
  (*(volatile u32 *)0x06023B04) = 0x9b3;
  x022_say(0x3e,0x80);
  x022_actor_boing(0x14,1);
  x022_actor_boing(0x3d,1);
  x022_actor_boing(0x15,1);
  x022_actor_boing(0x16,1);
  x022_actor_boing(0x17,1);
  x022_wait(10);
  iVar1 = x002_flag_test(0x81b);
  if (iVar1 == 0) {
    wVar2 = 0x9000;
  }
  else {
    wVar2 = 0x6000;
  }
  iVar1 = (int)(short)wVar2;
  x022_actor_run_script_arg(0x14,iVar1,0x60642e8);
  x022_actor_run_script_arg(0x15,iVar1,0x60642e8);
  x022_actor_turn_to(0x3d,iVar1);
  x022_actor_run_script_arg(0x16,iVar1,0x60642e8);
  x022_actor_turn_to(0x17,iVar1);
  iVar1 = x002_flag_test(0x81b);
  if (iVar1 == 0) {
    dVar4 = 0x20000;
    dVar3 = 0x80000;
  }
  else {
    dVar4 = 0x80000;
    dVar3 = 0x100000;
  }
  x022_camera_set_speed(dVar3,dVar4);
  iVar1 = (*(volatile u32 *)0x0603CA80);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x5000;
  *(dword *)(iVar1 + 4) = 0xfe000000;
  x022_camera_move(0x56d0000,-1,0x5880000,1);
  x022_camera_wait();
  x022_wait(0x1e);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  iVar1 = x002_flag_test(0x81b);
  if (iVar1 == 0) {
    wVar2 = 0x2000;
    dVar4 = 0x6000000;
    dVar3 = 0x5b00000;
  }
  else {
    wVar2 = 0xf000;
    dVar4 = 0x6900000;
    dVar3 = 0x4d00000;
  }
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = wVar2;
  x022_camera_move(dVar3,-1,dVar4,1);
  x022_camera_wait();
  x022_wait(0x1e);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_wait(10);
  x022_actor_boing(0x14,1);
  x022_wait(10);
  x022_say(0x14,0x80);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x5000;
  x022_camera_move(0x56d0000,-1,0x5880000,1);
  x022_camera_wait();
  x022_wait(0x1e);
  x022_actor_boing(0x3f,1);
  x022_wait(10);
  x022_actor_turn_toward(0x3f,0x3e);
  x022_actor_set_anim(0x3f,4);
  x022_actor_wait_anim(0x3f);
  x022_say(0x3f,0x80);
  x022_actor_turn_toward(0x3e,0x3f);
  x022_actor_set_anim(0x3e,4);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_wait(10);
  iVar1 = x002_flag_test(0x81b);
  if (iVar1 == 0) {
    x022_actor_turn_to(0x3e,0);
    x022_wait(10);
    x022_actor_boing(0x3e,1);
    x022_wait(10);
    x022_actor_turn_to(0x3e,-0x6000);
    x022_wait(10);
    x022_actor_turn_to(0x3e,-0x2000);
    x022_wait(0x14);
    x022_actor_turn_to(0x3e,-0x6000);
    x022_wait(0x14);
    x022_actor_turn_to(0x3e,0);
  }
  else {
    x022_actor_turn_to(0x3e,-0x2000);
    x022_wait(10);
    x022_actor_boing(0x3e,1);
    x022_wait(10);
    x022_actor_turn_to(0x3e,-0x4000);
    x022_wait(10);
    x022_actor_turn_to(0x3e,0);
    x022_wait(0x14);
    x022_actor_turn_to(0x3e,-0x4000);
    x022_wait(0x14);
    x022_actor_turn_to(0x3e,-0x2000);
  }
  x022_wait(10);
  x022_actor_set_anim(0x3e,4);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_wait(0x14);
  f_06061074();
  x022_wait(0x1e);
  x022_actor_set_anim(0x14,3);
  x022_actor_set_anim(0x3d,3);
  x022_actor_set_anim(0x15,3);
  x022_actor_set_anim(0x16,3);
  x022_actor_set_anim(0x17,3);
  x022_actor_wait_anim(0x17);
  x022_wait(0x14);
  f_06061100();
  x022_wait(0x1e);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_wait(0x14);
  f_06061074();
  x022_wait(0x1e);
  x022_actor_set_anim(0x14,3);
  x022_actor_set_anim(0x3d,3);
  x022_actor_set_anim(0x15,3);
  x022_actor_set_anim(0x16,3);
  x022_actor_set_anim(0x17,3);
  x022_actor_wait_anim(0x17);
  x022_wait(0x14);
  f_06061100();
  x022_wait(0x1e);
  x022_actors_face_each_other(0x3e,0x3f);
  x022_wait(10);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_actor_set_anim(0x3f,3);
  x022_actor_wait_anim(0x3f);
  x022_wait(10);
  iVar1 = x002_flag_test(0x81b);
  if (iVar1 == 0) {
    x022_actor_turn_to(0x3e,0);
    x022_actor_turn_to(0x3f,0);
  }
  else {
    x022_actor_turn_to(0x3e,-0x2000);
    x022_actor_turn_to(0x3f,-0x2000);
  }
  x022_say(0x3f,0x80);
  x022_wait(0x14);
  f_06061074();
  x022_wait(0x1e);
  x022_actor_boing(0x3d,1);
  x022_actor_run_script_tgt(0x14,0x10015,0x60642d4);
  x022_actor_run_script_tgt(0x15,0x10014,0x60642d4);
  x022_actor_run_script_tgt(0x16,0x10017,0x60642d4);
  x022_actor_turn_toward(0x17,0x16);
  x022_wait(10);
  iVar1 = x002_flag_test(0x81b);
  if (iVar1 == 0) {
    wVar2 = 0x9000;
  }
  else {
    wVar2 = 0x6000;
  }
  iVar1 = (int)(short)wVar2;
  x022_actor_run_script_arg(0x14,iVar1,0x60642e8);
  x022_actor_run_script_arg(0x15,iVar1,0x60642e8);
  x022_actor_run_script_arg(0x16,iVar1,0x60642e8);
  x022_actor_turn_to(0x17,iVar1);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_wait(0x14);
  x022_actor_run_script(0x14,0x60642c0);
  x022_actor_run_script(0x15,0x60642c0);
  x022_actor_run_script(0x16,0x60642c0);
  f_06061100();
  x022_wait(0x1e);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_wait(0x14);
  f_06061074();
  x022_wait(0x1e);
  x022_actors_face_each_other(0x14,0x15);
  x022_wait(10);
  iVar1 = x002_flag_test(0x81b);
  if (iVar1 == 0) {
    wVar2 = 0x9000;
  }
  else {
    wVar2 = 0x6000;
  }
  x022_actor_turn_to(0x14,(int)(short)wVar2);
  x022_actor_turn_to(0x15,(int)(short)wVar2);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_say(0x14,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x15,3);
  x022_actor_wait_anim(0x15);
  x022_say(0x15,0x80);
  x022_wait(0x14);
  f_06061100();
  x022_wait(0x1e);
  x022_actors_face_each_other(0x3e,0x3f);
  x022_wait(0x14);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_actor_set_anim(0x3f,3);
  x022_actor_wait_anim(0x3f);
  x022_wait(10);
  iVar1 = x002_flag_test(0x81b);
  if (iVar1 == 0) {
    x022_actor_turn_to(0x3e,0);
    x022_actor_turn_to(0x3f,0);
  }
  else {
    x022_actor_turn_to(0x3e,-0x2000);
    x022_actor_turn_to(0x3f,-0x2000);
  }
  x022_wait(10);
  x022_actor_set_anim(0x3f,3);
  x022_actor_wait_anim(0x3f);
  x022_say(0x3f,0x80);
  x022_wait(0x14);
  f_06061074();
  x022_wait(0x1e);
  x022_actor_set_anim(0x14,3);
  x022_actor_set_anim(0x15,3);
  x022_actor_set_anim(0x3d,3);
  x022_actor_set_anim(0x16,3);
  x022_actor_set_anim(0x17,3);
  x022_actor_wait_anim(0x17);
  x022_say(0x17,0x80);
  x022_wait(0x14);
  f_06061100();
  x022_wait(0x1e);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_wait(0x14);
  f_06061074();
  x022_wait(0x1e);
  x022_actors_face_each_other(0x14,0x3d);
  x022_actor_set_anim(0x14,3);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_say(0x14,0x80);
  x022_wait(0x14);
  f_06061100();
  x022_wait(0x1e);
  iVar1 = x002_flag_test(0x81b);
  if (iVar1 == 0) {
    wVar2 = 0x9000;
  }
  else {
    wVar2 = 0x6000;
  }
  x022_actor_turn_to(0x3d,(int)(short)wVar2);
  x022_actor_set_anim(0x3e,4);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_wait(0x14);
  x022_actors_face_each_other(0x3e,0x3f);
  x022_wait(0x14);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_actor_set_anim(0x3f,3);
  x022_actor_wait_anim(0x3f);
  x022_wait(10);
  iVar1 = x002_flag_test(0x81b);
  if (iVar1 == 0) {
    x022_actor_turn_to(0x3e,0);
    x022_actor_turn_to(0x3f,0);
  }
  else {
    x022_actor_turn_to(0x3e,-0x2000);
    x022_actor_turn_to(0x3f,-0x2000);
  }
  x022_wait(10);
  x022_say(0x3f,0x80);
  x022_wait(0x14);
  x022_actor_set_anim(0x3f,3);
  x022_actor_wait_anim(0x3f);
  x022_wait(10);
  x022_actor_set_speed(0x3f,0x40000,0x20000);
  x022_actor_run_script(0x3f,0x60644b8);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_wait(10);
  x022_actor_set_speed(0x3e,0x40000,0x20000);
  x022_actor_run_script(0x3e,0x60644b8);
  x022_wait(0x3c);
  iVar1 = x002_flag_test(0x81b);
  if (iVar1 == 0) {
    wVar2 = 0x2000;
    dVar4 = 0x6000000;
    dVar3 = 0x5b00000;
  }
  else {
    wVar2 = 0xf000;
    dVar4 = 0x6900000;
    dVar3 = 0x4d00000;
  }
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = wVar2;
  x022_camera_move(dVar3,-1,dVar4,1);
  x022_camera_wait();
  x022_wait(0x1e);
  x022_actor_set_pos(0x3e,0x10000000,0x10000000);
  x022_actor_set_pos(0x3f,0x10000000,0x10000000);
  x022_actor_boing(0x15,1);
  x022_wait(10);
  x022_actor_turn_toward(0x15,0x14);
  x022_wait(10);
  x022_say(0x15,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x14,0x15);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_wait(10);
  iVar1 = x002_flag_test(0x81b);
  if (iVar1 == 0) {
    wVar2 = 0x8000;
  }
  else {
    wVar2 = 0xa000;
  }
  x022_actor_turn_to(0x14,(int)(short)wVar2);
  x022_wait(0x14);
  x022_say(0x14,0x80);
  x022_actor_boing(0x16,1);
  x022_actor_boing(0x17,1);
  x022_wait(10);
  x022_actors_face_each_other(0x16,0x17);
  x022_wait(0x14);
  x022_actor_turn_toward(0x16,0x14);
  x022_actor_turn_toward(0x17,0x14);
  x022_say(0x17,0x80);
  x022_wait(10);
  x022_actor_boing(0x16,1);
  x022_wait(10);
  x022_say(0x16,0x80);
  x022_actors_face_each_other(0x16,0x17);
  x022_wait(10);
  x022_actor_set_anim(0x17,3);
  x022_actor_wait_anim(0x17);
  x022_actor_set_anim(0x16,3);
  x022_actor_wait_anim(0x16);
  x022_wait(10);
  x022_actor_turn_toward(0x17,0x14);
  x022_actor_turn_toward(0x16,0x14);
  x022_wait(0x14);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_wait(10);
  x022_actor_turn_toward(0x3d,0x14);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x14,0x3d);
  x022_wait(10);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  iVar1 = x002_flag_test(0x81b);
  if (iVar1 == 0) {
    x022_actor_set_anim(0x3d,2);
    dVar4 = 0x6300000;
    x022_actor_walk_to(0x3d,0x5b00000,0x6300000);
    x022_actor_wait_move(0x3d);
    x022_actor_set_anim(0x3d,1);
    x022_actor_set_pos(0x3d,0x10000000,0x10000000);
    x022_actor_set_anim(0x15,2);
    x022_actor_walk_to(0x15,0x5b00000,0x6300000);
    x022_actor_wait_move(0x15);
    x022_actor_set_anim(0x15,1);
    x022_actor_set_pos(0x15,0x10000000,0x10000000);
    x022_actor_set_anim(0x16,2);
    x022_actor_walk_to(0x16,0x5b00000,0x6300000);
    x022_actor_wait_move(0x16);
    x022_actor_set_anim(0x16,1);
    x022_actor_set_pos(0x16,0x10000000,0x10000000);
    x022_actor_set_anim(0x17,2);
    dVar3 = 0x5b00000;
  }
  else {
    x022_actor_set_anim(0x3d,2);
    dVar4 = 0x6900000;
    x022_actor_walk_to(0x3d,0x4d00000,0x6900000);
    x022_actor_wait_move(0x3d);
    x022_actor_set_anim(0x3d,1);
    x022_actor_set_pos(0x3d,0x10000000,0x10000000);
    x022_actor_set_anim(0x15,2);
    x022_actor_walk_to(0x15,0x4d00000,0x6900000);
    x022_actor_wait_move(0x15);
    x022_actor_set_anim(0x15,1);
    x022_actor_set_pos(0x15,0x10000000,0x10000000);
    x022_actor_set_anim(0x16,2);
    x022_actor_walk_to(0x16,0x4d00000,0x6900000);
    x022_actor_wait_move(0x16);
    x022_actor_set_anim(0x16,1);
    x022_actor_set_pos(0x16,0x10000000,0x10000000);
    x022_actor_set_anim(0x17,2);
    dVar3 = 0x4d00000;
  }
  x022_actor_walk_to(0x17,dVar3,dVar4);
  x022_actor_wait_move(0x17);
  x022_actor_set_anim(0x17,1);
  x022_actor_set_pos(0x17,0x10000000,0x10000000);
  x002_cutscene_end();
  return;
}

ORIG(0x06061284) void f_06061284(void)
{
  u32 pipe_frame[14];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  char *pcVar3;
  short sVar4;
  dword a0;
  int *piVar5;
  ushort *puVar6;
  int *piVar7;
  int *piVar8;
  short *psVar9;
  
  f_060614C0();
  (*(int *)((u8 *)pipe_frame + 0x20)) = *(short *)((*(volatile u32 *)0x06064948) + 0x10) * 0x20000;
  iVar1 = s1st_slAtan((*(volatile u32 *)0x06023AE8) - (*(volatile u32 *)0x06023AD8),(*(volatile u32 *)0x06023AE0) - (*(volatile u32 *)0x06023AD0));
  (*(int *)((u8 *)pipe_frame + 0x1C)) = (int)(short)iVar1;
  iVar1 = 0;
  pcVar3 = ((char *)((u8 *)pipe_frame + 0x14));
  sVar4 = 0;
  do {
    *pcVar3 = (ushort)((sVar4 - (short)(*(int *)((u8 *)pipe_frame + 0x1C))) + 0x4cccU) < 0x9999;
    sVar4 = sVar4 + 0x2000;
    iVar1 = iVar1 + 1;
    pcVar3 = pcVar3 + 1;
  } while (iVar1 < 8);
  s1st_15620();
  s1st_09ADC((int)*(short *)((*(volatile u32 *)0x06064948) + 0x30));
  piVar5 = (*(volatile u32 *)0x06064944);
  if ((*(volatile u32 *)0x06064944) < 0x6000000) {
    piVar5 = (int *)((uint)(*(volatile u32 *)0x06064944) | 0x20000000);
  }
  iVar1 = (int)(*(volatile s16 *)0x06064940);
  if (iVar1 != 0) {
    (*(short * *)((u8 *)pipe_frame + 0x24)) = &(*(short *)((u8 *)pipe_frame + 0xE));
    puVar6 = (ushort *)((int)piVar5 + 0x3a);
    (*(undefined2 * *)((u8 *)pipe_frame + 0x28)) = (undefined2 *)((int)piVar5 + 0x2a);
    (*(int * *)((u8 *)pipe_frame + 0x2C)) = piVar5 + 10;
    (*(undefined2 * *)((u8 *)pipe_frame + 0x30)) = (undefined2 *)((int)piVar5 + 0x26);
    psVar9 = (short *)((int)piVar5 + 0x22);
    piVar8 = piVar5 + 9;
    piVar7 = piVar5 + 8;
    do {
      (*(int *)((u8 *)pipe_frame + 0x0)) = (int)*(short *)piVar7 << 0x10;
      (*(int *)((u8 *)pipe_frame + 0x4)) = (int)*psVar9 << 0x10;
      (*(int *)((u8 *)pipe_frame + 0x8)) = (int)*(short *)piVar8 << 0x10;
      if (0 < *piVar5) {
        (*(undefined2 *)((u8 *)pipe_frame + 0xC)) = *(*(undefined2 * *)((u8 *)pipe_frame + 0x30));
        *(*(short * *)((u8 *)pipe_frame + 0x24)) = *(short *)(*(int * *)((u8 *)pipe_frame + 0x2C));
        (*(undefined2 *)((u8 *)pipe_frame + 0x10)) = *(*(undefined2 * *)((u8 *)pipe_frame + 0x28));
        if ((*(int *)((u8 *)pipe_frame + 0x8)) < (int)0xf9440000) {
          a0 = 0x60648d0;
        }
        else if (((*(int *)((u8 *)pipe_frame + 0x0)) < (int)0xfdb60000) && ((int)0xfc400000 < (*(int *)((u8 *)pipe_frame + 0x8)))) {
          a0 = 0x6064890;
        }
        else {
          a0 = 0x6064910;
        }
        s1st_CC60(a0);
        s1st_09ADC((int)*(short *)((*(volatile u32 *)0x06064948) + 0x30));
        iVar2 = s1st_C91C((int)&(*(int *)((u8 *)pipe_frame + 0x0)),(*(int *)((u8 *)pipe_frame + 0x20)));
        if (-1 < iVar2) {
          if ((*puVar6 & 8) != 0) {
            *(*(short * *)((u8 *)pipe_frame + 0x24)) = *(*(short * *)((u8 *)pipe_frame + 0x24)) + (short)(*(int *)((u8 *)pipe_frame + 0x1C));
          }
          (*(int *)((u8 *)pipe_frame + 0x34)) = iVar2;
          f_0606121C(&(*(int *)((u8 *)pipe_frame + 0x0)),piVar5 + 0xb,&(*(undefined2 *)((u8 *)pipe_frame + 0xC)));
          iVar2 = (*(int *)((u8 *)pipe_frame + 0x34));
          iVar2 = iVar2 / 0x800000;
          if (7 < iVar2) {
            iVar2 = 7;
          }
          if ((((int)(short)*puVar6 & 0x10U) == 0) || (((char *)((u8 *)pipe_frame + 0x14))[(int)(short)*puVar6 & 7] != '\0')) {
            s1st_slPutPolygon(piVar5[iVar2]);
          }
        }
      }
      iVar1 = iVar1 + -1;
      puVar6 = puVar6 + 0x1e;
      psVar9 = psVar9 + 0x1e;
      piVar8 = piVar8 + 0xf;
      piVar7 = piVar7 + 0xf;
      (*(undefined2 * *)((u8 *)pipe_frame + 0x28)) = (*(undefined2 * *)((u8 *)pipe_frame + 0x28)) + 0x1e;
      piVar5 = piVar5 + 0xf;
      (*(int * *)((u8 *)pipe_frame + 0x2C)) = (*(int * *)((u8 *)pipe_frame + 0x2C)) + 0xf;
      (*(undefined2 * *)((u8 *)pipe_frame + 0x30)) = (*(undefined2 * *)((u8 *)pipe_frame + 0x30)) + 0x1e;
    } while (iVar1 != 0);
  }
  s1st_15650();
  return;
}

ORIG(0x060614C0) void f_060614C0(void)
{
  int iVar1;
  int iVar2;
  int iVar3;
  
  s1st_15620();
  s1st_1568A(0);
  s1st_slLookAt(0x6023ae0,0x6023ad0,(int)(*(volatile s16 *)0x06023A1C));
  iVar1 = s1st_cos((int)(*(volatile s16 *)0x06064874));
  iVar1 = s1st_slMulFX(iVar1,0x19999);
  iVar1 = iVar1 + (*(volatile u32 *)0x06064878);
  iVar2 = s1st_cos((int)(*(volatile s16 *)0x06064884));
  iVar2 = s1st_slMulFX(iVar2,0x26666);
  iVar3 = s1st_cos((int)(*(volatile s16 *)0x06064900));
  iVar3 = s1st_slMulFX(iVar3,0x19999);
  s1st_slTranslate(iVar3 + (*(volatile u32 *)0x0606487C),iVar2,iVar1);
  s1st_0A274(0x60648d0);
  s1st_1568A(0);
  s1st_slLookAt(0x6023ae0,0x6023ad0,(int)(*(volatile s16 *)0x06023A1C));
  iVar1 = s1st_cos((int)(*(volatile s16 *)0x06064884));
  iVar1 = s1st_slMulFX(iVar1,0x26666);
  iVar2 = s1st_cos((int)(*(volatile s16 *)0x06064900));
  iVar2 = s1st_slMulFX(iVar2,0x19999);
  s1st_slTranslate(iVar2,iVar1,0);
  s1st_0A274(0x6064890);
  s1st_1568A(0);
  s1st_slLookAt(0x6023ae0,0x6023ad0,(int)(*(volatile s16 *)0x06023A1C));
  s1st_0A274(0x6064910);
  s1st_15650();
  (*(volatile s16 *)0x06064900) += ((s1st_rand16() % 6) << 16) / 360;
  (*(volatile s16 *)0x06064884) += ((s1st_rand16() % 6) << 16) / 360;
  (*(volatile s16 *)0x06064874) += ((s1st_rand16() % 6) << 16) / 360;
  if ((*(volatile s8 *)0x06064880) == '\x01') {
    (*(volatile u32 *)0x0606487C) = (*(volatile u32 *)0x0606487C) - 0x10000;
    (*(volatile u32 *)0x06064878) = (*(volatile u32 *)0x06064878) + 0x1999;
  }
  if ((*(volatile s8 *)0x06064880) == '\x02') {
    (*(volatile u32 *)0x0606487C) = (*(volatile u32 *)0x0606487C) - 0x20000;
    (*(volatile u32 *)0x06064878) = (*(volatile u32 *)0x06064878) + 0x1999;
  }
  return;
}

