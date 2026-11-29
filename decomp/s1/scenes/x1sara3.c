/* X1SARA3.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x005_camera_shake ((s32 (*)())0x0603CAB0)
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_06060664 ((s32 (*)())FN(0x06060664))
#define f_060606DC ((s32 (*)())FN(0x060606DC))
void f_0605E084(void);
void f_0605E0EC(void);
void f_0605E17C(void);
void f_0605F6AC(void);
void f_0605F744(void);
int f_0605F7E0(void);
int f_0605F844(void);
void f_0605F8A8(void);
int f_0605F990(void);
undefined4 f_0605F9E0(void);

ORIG(0x0605E084) void f_0605E084(void)
{
  (*(volatile u32 *)0x06023AF4) = 1;
  x022_fade_color(0xff,0,0);
  x022_wait(1);
  x022_fade_color(0,0,0);
  x022_wait(1);
  x022_fade_color(0xff,0,0);
  x022_wait(1);
  (*(volatile u32 *)0x06023AF4) = 0x1e;
  x022_fade_color(0,0,0);
  x022_wait(1);
  return;
}

ORIG(0x0605E0EC) void f_0605E0EC(void)
{
  int iVar1;
  
  iVar1 = s1st_rand_n(0x100);
  if ((iVar1 < 4) && ((*(volatile s16 *)0x06060B64) == 0)) {
    (*(volatile s16 *)0x06060B64) = 0x24;
    s1st_sound_cmd(0x223);
    x022_fade_color(0xff,0,0);
    x005_camera_shake(0x30000,3);
  }
  else {
    if ((*(volatile s16 *)0x06060B64) == 0x24) {
      x022_fade_color(0,0,0);
    }
    if ((*(volatile s16 *)0x06060B64) == 0x15) {
      x005_camera_shake(0,0);
    }
    if (0 < (*(volatile s16 *)0x06060B64)) {
      (*(volatile s16 *)0x06060B64) = (*(volatile s16 *)0x06060B64) + -1;
    }
  }
  return;
}

ORIG(0x0605E17C) void f_0605E17C(void)
{
  int iVar1;
  int iVar2;
  
  iVar1 = x002_flag_test(0x432);
  if (iVar1 == 0) {
    x002_cutscene_begin();
    /* (BANK_SYNC, the Synchronology: the user's round 55, docs/SYNC_BATTLES.md "The opening replan") Synbios's side leaves
     * here, before the meeting's first line (his walk into West Saraband is the last of it shown); Medion's side (S2's
     * X1SAR_W, scene 48's first visit) plays the whole meeting, the guards stopping Synbios's party included. What the
     * skipped meeting saves, flag 0x432 (the cutscene's only saved write), then the switch's move 43 -> 6.1 (exit 1's
     * battle B1); C message 0x96B is the line the scene would show next */
    if (bank_cut_out(SYNC_CUT_S1_MEETING)) {
      (*(volatile u32 *)0x06023B04) = 0x96b;
      x002_cutscene_end();
      x002_flag_set(0x432);
      bank_cut_move(6,1);
      return;
    }
    x022_portrait_preload(2);
    x022_portrait_preload(3);
    x022_portrait_preload(1);
    x022_actor_boing(0x40,1);
    x022_actor_boing(0x41,1);
    x022_actor_boing(0x42,1);
    x022_actor_boing(0x43,1);
    x022_actor_boing(0x44,1);
    x022_actor_turn_toward(0x40,0);
    x022_wait(0x10);
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x5100000,0x1b00000);
    s1st_sound_cmd(0);
    (*(volatile u32 *)0x06023B04) = 0x96b;
    x022_say(0x40,0x80);
    x022_camera_set_speed(0x20000,0x10000);
    iVar1 = x022_camera_obj();
    *(undefined1 *)(iVar1 + 0x5d) = 0;
    x022_camera_yaw_to(0x760000,0x30);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    x022_actor_turn_to(0,-0x8000);
    x022_wait(0x10);
    x022_actor_turn_toward(0x40,0);
    x022_actor_turn_toward(0x41,0);
    x022_actor_turn_toward(0x42,0);
    x022_actor_turn_toward(0x43,0);
    x022_actor_turn_toward(0x44,0);
    x022_wait(0x18);
    x022_actor_turn_toward(0x3d,0);
    x022_actor_turn_toward(0x3e,0);
    x022_actor_turn_toward(0x3f,0);
    x022_wait(0x18);
    s1st_sound_cmd(0x18);
    x022_actor_set_pos(1,0x5100000,0x1b00000);
    x022_actor_set_anim(1,2);
    x022_actor_walk_to(1,0x5300000,0x1d00000);
    x022_actor_set_pos(3,0x5100000,0x1b00000);
    x022_actor_set_anim(3,2);
    x022_actor_walk_to(3,0x5100000,0x1f00000);
    x022_actor_set_pos(2,0x5100000,0x1b00000);
    x022_actor_set_anim(2,2);
    x022_actor_walk_to(2,0x4f00000,0x1d00000);
    x022_actor_wait_move(2);
    x022_actor_set_anim(1,1);
    x022_actor_turn_to(1,-0x8000);
    x022_actor_set_anim(3,1);
    x022_actor_turn_to(3,-0x8000);
    x022_actor_set_anim(2,1);
    x022_actor_turn_to(2,-0x8000);
    x022_wait(0x18);
    x022_actor_turn_toward(2,3);
    x022_say(2,0x80);
    x022_wait(0x10);
    x022_actor_set_anim(3,3);
    x022_actor_wait_anim(3);
    x022_actor_set_anim(3,1);
    x022_actor_set_anim(0x40,2);
    x022_actor_walk_to(0x40,0x5100000,0x1700000);
    x022_actor_wait_move(0x40);
    x022_actor_set_anim(0x40,1);
    x022_actor_turn_toward(0x40,2);
    x022_wait(0x18);
    x022_say(0x40,0x80);
    x022_actor_boing(3,1);
    x022_wait(0x18);
    x022_actor_turn_toward(3,0);
    x022_wait(0x10);
    x022_say(3,0x80);
    x022_wait(0x10);
    x022_actor_set_anim(0,3);
    x022_actor_wait_anim(0);
    x022_actor_set_anim(0,1);
    x022_wait(4);
    x022_actor_set_anim(1,3);
    x022_actor_set_anim(3,3);
    x022_actor_set_anim(2,3);
    x022_actor_wait_anim(1);
    x022_actor_set_anim(1,1);
    x022_actor_set_anim(3,1);
    x022_actor_set_anim(2,1);
    x022_wait(0x10);
    x022_actor_turn_to(3,-0x2000);
    x022_actor_turn_to(2,-0x2000);
    x022_wait(8);
    x022_actor_boing(0x41,1);
    x022_wait(8);
    x022_say(0x41,0x80);
    x022_actor_boing(3,1);
    x022_actor_boing(2,1);
    x022_wait(0x10);
    x022_actor_turn_to(3,-0x8000);
    x022_actor_turn_to(2,-0x8000);
    x022_say(0x41,0x80);
    x022_actors_face_each_other(2,3);
    x022_wait(8);
    x022_actors_face_each_other(0,1);
    x022_wait(0x10);
    x022_actor_turn_to(0,-0x8000);
    x022_actor_turn_to(1,-0x8000);
    x022_actor_turn_to(3,-0x8000);
    x022_actor_turn_to(2,-0x8000);
    x022_wait(0x10);
    x022_actor_boing(0x42,1);
    x022_wait(0x18);
    x022_actor_set_anim(0x42,2);
    x022_actor_walk_to(0x42,0x5500000,0x1900000);
    x022_actor_wait_move(0x42);
    x022_actor_set_anim(0x42,1);
    x022_say(0x42,0x80);
    x022_actor_boing(1,1);
    x022_wait(0x18);
    x022_actor_turn_toward(1,0);
    x022_wait(0x10);
    x022_actor_turn_to(1,-0x8000);
    x022_wait(8);
    x022_say(1,0x80);
    x022_actor_boing(0x40,1);
    x022_actor_boing(0x41,1);
    x022_actor_boing(0x42,1);
    x022_actor_boing(0x43,1);
    x022_actor_boing(0x44,1);
    x022_wait(0xc);
    x022_actor_turn_toward(3,1);
    x022_actor_turn_toward(2,1);
    x022_wait(0xc);
    x022_actors_face_each_other(0x40,0x42);
    x022_actors_face_each_other(0x41,0x44);
    x022_wait(0x18);
    x022_actor_turn_toward(0x40,1);
    x022_actor_turn_toward(0x41,1);
    x022_actor_turn_toward(0x42,1);
    x022_actor_turn_toward(0x43,1);
    x022_actor_turn_toward(0x44,1);
    x022_wait(0x18);
    x022_actor_set_anim(1,3);
    x022_actor_wait_anim(1);
    x022_actor_set_anim(1,1);
    x022_wait(8);
    x022_say(1,0x80);
    x022_actor_boing(0x40,1);
    x022_wait(0x1c);
    x022_wait(0x18);
    x022_say(0x40,0x80);
    x022_actor_set_anim(1,4);
    x022_actor_wait_anim(1);
    x022_actor_set_anim(1,1);
    x022_actor_turn_toward(1,0);
    x022_wait(0x10);
    x022_actor_turn_toward(0,1);
    x022_actor_set_anim(1,3);
    x022_actor_wait_anim(1);
    x022_actor_set_anim(1,1);
    x022_wait(8);
    x022_actor_set_anim(0,4);
    x022_actor_wait_anim(0);
    x022_actor_set_anim(0,1);
    x022_actor_boing(1,1);
    x022_wait(0x18);
    x022_actor_set_anim(1,3);
    x022_actor_wait_anim(1);
    x022_actor_set_anim(1,1);
    x022_actor_boing(0,1);
    x022_wait(0x18);
    x022_actor_set_anim(0,3);
    x022_actor_wait_anim(0);
    x022_actor_set_anim(0,1);
    x022_actor_turn_to(1,-0x8000);
    x022_wait(0x20);
    x022_actor_set_anim(1,4);
    x022_actor_wait_anim(1);
    x022_actor_set_anim(1,1);
    x022_say(1,0x80);
    x022_actor_boing(0x40,1);
    x022_actor_boing(0x41,1);
    x022_actor_boing(0x42,1);
    x022_actor_boing(0x43,1);
    x022_actor_boing(0x44,1);
    x022_wait(0x18);
    x022_actor_boing(0x40,1);
    x022_actors_face_each_other(0x40,0x42);
    x022_wait(8);
    x022_actor_boing(0x41,1);
    x022_actors_face_each_other(0x41,0x44);
    x022_wait(8);
    x022_actor_boing(0x43,2);
    x022_actors_face_each_other(0x40,0x43);
    x022_wait(8);
    x022_actor_boing(0x44,1);
    x022_actors_face_each_other(0x42,0x44);
    x022_wait(8);
    x022_actor_boing(0x42,2);
    x022_actors_face_each_other(0x41,0x42);
    x022_wait(8);
    x022_actor_boing(0x40,1);
    x022_actors_face_each_other(0x40,0x43);
    x022_wait(8);
    x022_actor_boing(0x43,1);
    x022_actors_face_each_other(0x43,0x44);
    x022_wait(8);
    s1st_sound_cmd(0xf0);
    x022_say(0x45,0x80);
    x022_actor_set_pos(0x15,0x5f00000,0x1b00000);
    x022_actor_set_anim(0x15,2);
    x022_actor_walk_to(0x15,0x5f00000,0x1700000);
    x022_actor_set_pos(0x14,0x5f00000,0x1b00000);
    x022_actor_set_anim(0x14,2);
    x022_actor_walk_to(0x14,0x5f00000,0x1900000);
    x022_actor_set_pos(0x45,0x5f00000,0x1b00000);
    x022_actor_wait_move(0x14);
    x022_actor_set_anim(0x15,1);
    x022_actor_set_anim(0x14,1);
    x022_actor_set_anim(0x45,1);
    x022_actor_turn_to(0x15,-0x4000);
    x022_actor_turn_to(0x14,-0x4000);
    x022_actor_turn_to(0x45,-0x4000);
    x022_wait(0x10);
    x022_actor_turn_toward(0,0x14);
    x022_actor_turn_toward(1,0x14);
    x022_actor_turn_toward(3,0x14);
    x022_actor_turn_toward(2,0x14);
    x022_actor_turn_toward(0x40,0x14);
    x022_actor_turn_toward(0x41,0x14);
    x022_actor_turn_toward(0x42,0x14);
    x022_actor_turn_toward(0x43,0x14);
    x022_actor_turn_toward(0x44,0x14);
    s1st_sound_cmd(0x17);
    x022_wait(0x10);
    x022_camera_move(0x5900000,0,0x1900000,1);
    x022_camera_yaw_to(0x540000,0x40);
    x022_wait(0x30);
    x022_say(1,0x80);
    x022_wait(0x10);
    x022_actor_set_anim(0x14,5);
    x022_actor_wait_anim(0x14);
    x022_say(0x14,0x80);
    x022_actor_boing(3,1);
    x022_actor_boing(2,1);
    x022_wait(0x18);
    x022_actors_face_each_other(3,2);
    x022_wait(0x18);
    x022_actor_turn_toward(3,0x14);
    x022_actor_turn_toward(2,0x14);
    x022_actor_turn_to(0x15,-0x6000);
    x022_wait(0x10);
    x022_actor_turn_to(0x15,-0x4000);
    x022_wait(0x10);
    x022_actor_set_anim(0x15,4);
    x022_actor_wait_anim(0x15);
    x022_actor_set_anim(0x15,1);
    x022_say(0x15,0x80);
    x022_actor_boing(0x40,1);
    x022_actor_boing(0x41,1);
    x022_actor_boing(0x42,1);
    x022_actor_boing(0x43,1);
    x022_actor_boing(0x44,1);
    x022_wait(0x18);
    x022_actor_turn_toward(0x43,0x40);
    x022_wait(8);
    x022_say(0x43,0x80);
    x022_wait(8);
    x022_actor_turn_to(0x44,-0x8000);
    x022_wait(8);
    x022_say(0x44,0x80);
    x022_actor_boing(0x15,1);
    x022_wait(0x18);
    x022_actor_turn_toward(0x15,1);
    x022_wait(0x10);
    x022_actor_turn_to(0x15,-0x4000);
    x022_say(0x15,0x80);
    x022_actor_turn_toward(0x40,0x15);
    x022_actor_turn_toward(0x41,0x15);
    x022_actor_turn_toward(0x42,0x15);
    x022_actor_turn_toward(0x43,0x15);
    x022_actor_turn_toward(0x44,0x15);
    x022_actor_turn_toward(0x15,0x14);
    x022_wait(0x18);
    x022_actor_set_anim(0x14,3);
    x022_actor_wait_anim(0x14);
    x022_wait(0x10);
    x022_actor_turn_to(0x15,-0x4000);
    x022_actor_set_anim(0x15,4);
    x022_actor_wait_anim(0x15);
    x022_actor_set_anim(0x15,1);
    x022_say(0x15,0x80);
    x022_actor_turn_toward(0x15,1);
    x022_wait(8);
    x022_actor_balloon(0x40,0);
    x022_actor_balloon(0x41,0);
    x022_actor_balloon(0x42,0);
    x022_actor_balloon(0x43,0);
    x022_actor_balloon(0x44,0);
    x022_wait(0x1a);
    x022_actor_turn_toward(0x40,1);
    x022_actor_turn_toward(0x41,1);
    x022_actor_turn_toward(0x42,1);
    x022_actor_turn_toward(0x43,1);
    x022_actor_turn_toward(0x44,1);
    x022_wait(8);
    x022_actor_boing(1,1);
    x022_wait(0x18);
    x022_actor_turn_toward(1,0);
    x022_wait(8);
    x022_actor_set_anim(1,4);
    x022_actor_wait_anim(1);
    x022_actor_set_anim(1,1);
    x022_actor_boing(0x40,1);
    x022_actor_boing(0x41,1);
    x022_actor_boing(0x42,1);
    x022_actor_boing(0x43,1);
    x022_actor_boing(0x44,1);
    x022_wait(0x18);
    x022_actor_turn_toward(0,1);
    x022_wait(0x10);
    x022_actor_set_anim(0,3);
    x022_actor_wait_anim(0);
    x022_actor_set_anim(0,1);
    x022_actor_turn_to(1,0x7000);
    x022_wait(8);
    x022_actor_boing(0x40,1);
    x022_actor_boing(0x41,1);
    x022_actor_boing(0x42,1);
    x022_actor_boing(0x43,1);
    x022_actor_boing(0x44,1);
    x022_wait(0x18);
    x022_actor_turn_toward(1,0);
    x022_wait(0x10);
    x022_actor_set_anim(1,3);
    x022_actor_wait_anim(1);
    x022_actor_set_anim(1,1);
    x022_actor_turn_to(0,0x6000);
    x022_actor_turn_to(1,0x7000);
    x022_wait(0x10);
    x022_actor_set_anim(0,3);
    x022_actor_set_anim(1,3);
    x022_actor_wait_anim(1);
    x022_actor_set_anim(0,1);
    x022_actor_set_anim(1,1);
    x022_actors_face_each_other(0x41,0x42);
    x022_actor_turn_to(0x41,0x4000);
    x022_actor_set_anim(0x44,2);
    x022_actor_walk_to(0x44,0x5b00000,0x1b00000);
    x022_actor_set_anim(0x42,2);
    x022_actor_walk_to(0x42,0x5b00000,0x1700000);
    x022_actor_set_anim(0x40,2);
    x022_actor_walk_to(0x40,0x5b00000,0x1500000);
    x022_actor_set_anim(0x43,2);
    x022_actor_walk_to(0x43,0x5b00000,0x1300000);
    x022_actor_wait_move(0x40);
    x022_wait(0x10);
    x022_actor_set_anim(0x15,2);
    x022_actor_walk_to(0x15,0x5d00000,0x1500000);
    x022_actor_wait_move(0x15);
    x022_actor_set_anim(0x15,1);
    x022_actor_turn_to(0x15,-0x2000);
    x022_wait(0x10);
    x022_actor_set_speed(0x42,0x80000,0x40000);
    x022_actor_set_anim(0x42,2);
    x022_actor_walk_to(0x42,0x5d00000,0x1700000);
    x022_actor_wait_move(0x42);
    x022_actor_turn_toward(0x42,0x15);
    x022_actor_set_anim(0x42,5);
    x022_actor_wait_anim(0x42);
    x022_actor_run_script(0x42,0x6060944);
    x022_actor_set_speed(0x41,0x80000,0x40000);
    x022_actor_set_anim(0x41,2);
    x022_actor_walk_to(0x41,0x5d00000,0x1700000);
    x022_actor_wait_move(0x41);
    x022_actor_turn_toward(0x41,0x15);
    x022_actor_set_anim(0x41,5);
    x022_actor_wait_anim(0x41);
    x022_actor_run_script(0x41,0x6060944);
    x022_actor_turn_toward(0x44,0x40);
    x022_actor_turn_toward(0x43,0x40);
    x022_actor_set_speed(0x44,0x80000,0x40000);
    x022_actor_set_anim(0x44,2);
    x022_actor_walk_to(0x44,0x5d00000,0x1700000);
    x022_actor_wait_move(0x44);
    x022_actor_turn_toward(0x44,0x15);
    x022_actor_set_anim(0x44,5);
    x022_actor_wait_anim(0x44);
    x022_actor_run_script(0x44,0x6060944);
    x022_actor_set_speed(0x40,0x80000,0x40000);
    x022_actor_set_anim(0x40,2);
    x022_actor_walk_to(0x40,0x5d00000,0x1700000);
    x022_actor_wait_move(0x40);
    x022_actor_turn_toward(0x40,0x15);
    x022_actor_set_anim(0x40,5);
    x022_actor_wait_anim(0x40);
    x022_actor_run_script(0x40,0x6060944);
    x022_actor_set_speed(0x43,0x80000,0x40000);
    x022_actor_set_anim(0x43,2);
    x022_actor_walk_to(0x43,0x5d00000,0x1700000);
    x022_actor_wait_move(0x43);
    x022_actor_turn_toward(0x43,0x15);
    x022_actor_set_anim(0x43,5);
    x022_actor_wait_anim(0x43);
    x022_actor_run_script(0x43,0x6060944);
    x022_wait(0x10);
    x022_actor_turn_to(0x14,0);
    x022_actor_turn_to(0x45,0);
    x022_actor_set_anim(0x15,2);
    x022_actor_walk_to(0x15,0x5f00000,0x1700000);
    x022_wait(0x20);
    x022_actor_set_anim(0x15,1);
    x022_actor_turn_to(0x15,0);
    x022_wait(0x18);
    x022_actor_set_anim(1,3);
    x022_actor_wait_anim(1);
    x022_actor_set_anim(1,1);
    x022_say(1,0x80);
    x022_actor_set_anim(0x15,4);
    x022_actor_wait_anim(0x15);
    x022_actor_set_anim(0x15,1);
    x022_say(0x15,0x80);
    x022_wait(0x10);
    x022_actor_turn_toward(0x15,0);
    x022_actor_turn_toward(0x14,0);
    x022_actor_turn_toward(0x45,0);
    x022_wait(0x18);
    x022_actor_set_speed(0x14,0x20000,0x10000);
    x022_actor_set_speed(0x15,0x20000,0x10000);
    x022_actor_set_speed(0x45,0x20000,0x10000);
    x022_actor_set_anim(0x14,2);
    x022_actor_walk_to(0x14,0x5d00000,0x1900000);
    x022_wait(8);
    x022_actor_set_anim(0x15,2);
    x022_actor_walk_to(0x15,0x5d00000,0x1700000);
    x022_wait(8);
    x022_actor_set_anim(0x45,2);
    x022_actor_walk_to(0x45,0x5d00000,0x1b00000);
    x022_camera_yaw_to(0xffc00000,0xa0);
    x022_actor_wait_move(0x45);
    x022_actor_set_anim(0x14,1);
    x022_actor_set_anim(0x15,1);
    x022_actor_set_anim(0x45,1);
    x022_wait(0x10);
    x022_actor_turn_toward(0,1);
    x022_wait(0x18);
    x022_actor_turn_toward(0,0x14);
    x022_wait(0x10);
    x022_actor_set_speed(0,0x20000,0x10000);
    x022_actor_set_speed(1,0x20000,0x10000);
    x022_actor_set_speed(3,0x20000,0x10000);
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x5900000,0x1800000);
    x022_wait(8);
    x022_actor_set_anim(1,2);
    x022_actor_walk_to(1,0x5900000,0x1a00000);
    x022_wait(0x10);
    x022_actor_set_anim(3,2);
    x022_actor_walk_to(3,0x5700000,0x1a00000);
    x022_wait(0x18);
    x022_actor_balloon(2,0);
    x022_actor_hop(2,1);
    x022_wait(0x18);
    x022_actor_set_speed(2,0xc0000,0x60000);
    x022_actor_set_anim(2,2);
    x022_actor_walk_to(2,0x5700000,0x1800000);
    x022_actor_wait_move(2);
    x022_actor_set_anim(0,1);
    x022_actor_set_anim(1,1);
    x022_actor_set_anim(3,1);
    x022_actor_set_anim(2,1);
    x022_actor_turn_toward(0,0x14);
    x022_actor_turn_toward(1,0x14);
    x022_actor_turn_toward(3,0x14);
    x022_actor_turn_toward(2,0x14);
    x022_wait(0x10);
    x022_say(0,0x80);
    x022_actor_set_speed(0,0x60000,0x30000);
    x022_actor_set_speed(3,0x40000,0x20000);
    x022_actor_set_speed(1,0x40000,0x20000);
    x022_actor_set_speed(2,0x40000,0x20000);
    x022_actors_face_each_other(0x15,0x14);
    x022_wait(0x18);
    x022_actor_turn_toward(0x15,0);
    x022_actor_turn_toward(0x14,0);
    x022_wait(8);
    x022_actor_set_anim(0x14,4);
    x022_actor_wait_anim(0x14);
    x022_actor_set_anim(0x14,1);
    x022_say(0x14,0x80);
    x022_actors_face_each_other(1,0);
    x022_wait(0x18);
    x022_actor_turn_toward(1,0x14);
    x022_actor_turn_toward(0,0x14);
    x022_wait(8);
    x022_actor_set_anim(0,4);
    x022_actor_wait_anim(0);
    x022_actor_set_anim(0,1);
    x022_say(0,0x80);
    x022_actors_face_each_other(0x15,0x14);
    x022_wait(0x18);
    x022_actor_turn_toward(0x45,0x14);
    x022_actor_set_anim(0x45,3);
    x022_actor_wait_anim(0x45);
    x022_actor_set_anim(0x45,1);
    x022_say(0x45,0x80);
    x022_actor_set_anim(0x14,3);
    x022_actor_set_anim(0x15,3);
    x022_actor_wait_anim(0x14);
    x022_actor_set_anim(0x14,1);
    x022_actor_set_anim(0x15,1);
    x022_actors_face_each_other(0,1);
    x022_actor_set_anim(0,3);
    x022_actor_set_anim(1,3);
    x022_actor_wait_anim(0);
    x022_actor_set_anim(0,1);
    x022_actor_set_anim(1,1);
    x022_wait(0x10);
    x022_actors_face_each_other(0,0x15);
    x022_actors_face_each_other(1,0x15);
    x022_actor_set_anim(1,3);
    x022_actor_set_anim(0x15,3);
    x022_actor_wait_anim(1);
    x022_actor_set_anim(1,1);
    x022_actor_set_anim(0x15,1);
    x022_say(0x15,0x80);
    x022_actor_set_anim(1,4);
    x022_actor_wait_anim(1);
    x022_actor_set_anim(1,1);
    x022_say(1,0x80);
    x022_actor_boing(0x15,1);
    x022_wait(0x10);
    x022_actor_set_anim(0x15,4);
    x022_actor_wait_anim(0x15);
    x022_actor_set_anim(0x15,1);
    x022_actor_turn_toward(0x15,0);
    x022_say(0x15,0x80);
    x022_actor_set_anim(0,3);
    x022_actor_wait_anim(0);
    x022_actor_set_anim(0,1);
    x022_say(0,0x80);
    x022_actor_turn_toward(0x14,0);
    x022_wait(0x10);
    x022_actor_set_anim(0x14,3);
    x022_actor_wait_anim(0x14);
    x022_actor_set_anim(0x14,1);
    x022_say(0x14,0x80);
    x022_wait(0x10);
    x022_actor_boing(1,1);
    x022_wait(0x10);
    x022_actor_turn_toward(1,0x14);
    x022_say(1,0x80);
    x022_actor_boing(0x14,1);
    x022_actor_boing(0x15,1);
    x022_actor_boing(0x45,1);
    x022_wait(0x10);
    x022_actor_turn_toward(0x15,0x14);
    x022_actor_turn_toward(0x45,0x14);
    x022_wait(0x20);
    x022_actor_turn_toward(0x15,0);
    x022_actor_turn_toward(0x45,0);
    x022_actor_set_anim(0x45,4);
    x022_actor_wait_anim(0x45);
    x022_actor_set_anim(0x45,1);
    x022_say(0x45,0x80);
    x022_actor_boing(3,1);
    x022_actor_boing(2,1);
    x022_actor_boing(0,1);
    x022_actor_boing(1,1);
    x022_wait(0x10);
    x022_actors_face_each_other(3,2);
    x022_actors_face_each_other(0,1);
    x022_say(3,0x80);
    s1st_sound_cmd(0x223);
    x005_camera_shake(0x30000,3);
    f_0605E084();
    s1st_sound_cmd(0);
    x022_wait(0xc);
    x005_camera_shake(0,0);
    x022_actor_boing(3,1);
    x022_actor_boing(2,1);
    x022_actor_boing(0,1);
    x022_actor_boing(1,1);
    x022_actor_boing(0x14,1);
    x022_actor_boing(0x15,1);
    x022_actor_boing(0x45,1);
    x022_actor_hop(0x3f,1);
    x005_camera_shake(0x30000,3);
    x022_wait(4);
    x022_wait(0x14);
    x005_camera_shake(0,0);
    x022_actors_face_each_other(0,2);
    x022_actors_face_each_other(1,3);
    x022_actors_face_each_other(0x14,0x15);
    x022_actor_turn_toward(0x45,0x14);
    x022_wait(0x18);
    x022_actor_turn_toward(0,0x14);
    x022_actor_turn_toward(1,0x14);
    x022_actor_turn_toward(3,0x14);
    x022_actor_turn_toward(2,0x14);
    x022_actor_turn_toward(0x14,0);
    x022_actor_turn_toward(0x15,0);
    x022_actor_turn_toward(0x45,0);
    s1st_sound_cmd(0x223);
    x005_camera_shake(0x30000,3);
    f_0605E084();
    x022_wait(4);
    s1st_sound_cmd(0x223);
    f_0605E084();
    x022_wait(4);
    s1st_sound_cmd(0x223);
    f_0605E084();
    x022_wait(0xc);
    x005_camera_shake(0,0);
    s1st_sound_cmd(0x16);
    s1st_task_add(FN(0x0605E0EC),0x100);
    x022_wait(0x20);
    x022_wait(0x20);
    x022_actor_turn_toward(0,1);
    x022_say(0,0x80);
    x022_actor_set_anim(1,4);
    x022_actor_wait_anim(1);
    x022_actor_set_anim(1,1);
    x022_actor_turn_toward(2,3);
    x022_wait(0x10);
    x022_actor_set_anim(2,4);
    x022_actor_wait_anim(2);
    x022_actor_set_anim(2,1);
    x022_actor_turn_toward(0x14,0x45);
    x022_say(0x14,0x80);
    x022_actor_boing(0x45,1);
    x022_wait(0x10);
    x022_actor_set_anim(0x45,4);
    x022_actor_wait_anim(0x45);
    x022_actor_set_anim(0x45,1);
    x022_say(0x45,0x80);
    x022_actor_boing(0x15,1);
    x022_wait(0x10);
    x022_actor_turn_toward(0x14,0x15);
    x022_actor_turn_toward(0x45,0x15);
    x022_say(0x15,0x80);
    x022_actor_set_anim(0x14,3);
    x022_actor_set_anim(0x45,3);
    x022_actor_wait_anim(0x14);
    x022_actor_set_anim(0x14,1);
    x022_actor_set_anim(0x45,1);
    x022_actor_turn_toward(0x14,0);
    x022_actor_turn_toward(0x45,0);
    x022_say(0x14,0x80);
    x022_actor_turn_toward(0,0x14);
    x022_wait(0x10);
    x022_actor_set_anim(0,3);
    x022_actor_wait_anim(0);
    x022_actor_set_anim(0,1);
    x022_say(0,0x80);
    x022_wait(0x10);
    x022_actor_set_anim(0x14,3);
    x022_actor_set_anim(0,3);
    x022_actor_wait_anim(0x14);
    x022_actor_set_anim(0x14,1);
    x022_actor_set_anim(0,1);
    x022_wait(0x10);
    iVar1 = x022_actor_get(0x14);
    iVar2 = *(int *)(iVar1 + 0xc);
    if (iVar2 < 0) {
      iVar2 = iVar2 + 0xffff;
    }
    iVar1 = *(int *)(iVar1 + 0x14);
    if (iVar1 < 0) {
      iVar1 = iVar1 + 0xffff;
    }
    x022_actor_set_speed(0x15,0x40000,0x20000);
    x022_actor_set_speed(0x45,0x40000,0x20000);
    x022_actor_set_anim(0x15,2);
    iVar1 = (int)(short)((uint)iVar1 >> 0x10) << 0x10;
    iVar2 = (int)(short)((uint)iVar2 >> 0x10) << 0x10;
    x022_actor_walk_to(0x15,iVar2,iVar1);
    x022_actor_set_anim(0x45,2);
    x022_actor_walk_to(0x45,iVar2,iVar1);
    x022_actor_wait_move(0x15);
    x022_actor_set_pos(0x15,0x10000000,0x10000000);
    x022_actor_set_pos(0x45,0x10000000,0x10000000);
    x022_wait(0x10);
    x022_actor_set_speed(0x14,0x60000,0x30000);
    x022_actor_set_anim(0x14,2);
    x022_actor_walk_to(0x14,0x5f00000,0x1900000);
    x022_actor_wait_move(0x14);
    x022_actor_run_script(0x14,0x606099c);
    x022_wait(0x40);
    x022_actors_face_each_other(0,1);
    x022_say(1,0x80);
    x022_actor_set_anim(0,3);
    x022_actor_wait_anim(0);
    x022_actor_set_anim(0,1);
    x022_actors_face_each_other(2,3);
    x022_actor_set_anim(2,3);
    x022_actor_set_anim(3,3);
    x022_actor_wait_anim(2);
    x022_wait(0x18);
    iVar1 = x022_actor_get(0);
    iVar2 = *(int *)(iVar1 + 0xc);
    if (iVar2 < 0) {
      iVar2 = iVar2 + 0xffff;
    }
    iVar1 = *(int *)(iVar1 + 0x14);
    if (iVar1 < 0) {
      iVar1 = iVar1 + 0xffff;
    }
    x022_actor_set_anim(1,2);
    iVar1 = (int)(short)((uint)iVar1 >> 0x10) << 0x10;
    iVar2 = (int)(short)((uint)iVar2 >> 0x10) << 0x10;
    x022_actor_walk_to(1,iVar2,iVar1);
    x022_actor_set_anim(3,2);
    x022_actor_walk_to(3,iVar2,iVar1);
    x022_actor_set_anim(2,2);
    x022_actor_walk_to(2,iVar2,iVar1);
    x022_actor_wait_move(3);
    x022_actor_set_pos(1,0x10000000,0x10000000);
    x022_actor_set_pos(3,0x10000000,0x10000000);
    x022_actor_set_pos(2,0x10000000,0x10000000);
    x022_wait(0x10);
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x4f00000,0x1f00000);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    x002_cutscene_end();
    x002_flag_set(0x432);
  }
  else {
    /* the constants below were the original's literal-pool words read through memory, the 16-bit ones as single
     * bytes (9 Nov 2026: flag 0x433 was tested as 4, and the store to 0x06023B04 went to a byte-sized address) */
    (*(code *)((u32)0x0602A330))();
    (*(code *)((u32)0x060701B0))(0,1);
    iVar1 = x002_flag_test(0x433);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x993;
    }
    else {
      (*(volatile u32 *)0x06023B04) = 0x994;
    }
    (*(code *)((u32)0x060700E4))(1,0x80);
    (*(code *)((u32)0x060701B0))(0,2);
    x022_actor_walk_to(0,0x4f00000,0x1f00000);
    x022_actor_wait_move(0);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605F6AC) void f_0605F6AC(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x433);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x993;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x994;
  }
  x022_say(1,0x80);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x4bc0000,0x1bd0000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x002_cutscene_end();
  return;
}

ORIG(0x0605F744) void f_0605F744(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3d,0);
  iVar1 = x002_flag_test(0x432);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x966;
    x022_say(0x3d,0x80);
    iVar1 = x022_ask_yes_no(0,0);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x967;
    }
    else {
      (*(volatile u32 *)0x06023B04) = 0x968;
    }
    x022_say(0x3d,0x80);
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x995;
    x022_say(0x3d,0x80);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605F7E0) int f_0605F7E0(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3e,0);
  iVar1 = x002_flag_test(0x432);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x969;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x996;
  }
  x022_say(0x3e,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605F844) int f_0605F844(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3f,0);
  iVar1 = x002_flag_test(0x432);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x96a;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x997;
  }
  x022_say(0x3f,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605F8A8) void f_0605F8A8(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x432);
  if ((iVar1 == 1) && (iVar1 = x002_flag_test(0x434), iVar1 == 0)) {
    s1st_task_remove(FN(0x0605E0EC));
  }
  x002_prefetch_exit(1);
  x002_cutscene_begin();
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xa000;
  f_06060664(0x135,0x60613ec);
  f_06060664(0x134,0x606141c);
  f_060606DC(0x134);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x3a80000,0x2000000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x002_cutscene_end();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  return;
}

ORIG(0x0605F990) int f_0605F990(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  s1st_sound_cmd(0x236);
  x022_wait(10);
  (*(volatile u32 *)0x06023B04) = 0x9d6;
  x022_say(-1,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605F9E0) undefined4 f_0605F9E0(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x381);
  if (iVar1 != 0) {
    x022_actor_set_pos(0x3d,0x10000000,0x10000000);
    x022_actor_set_pos(0x3e,0x10000000,0x10000000);
    x022_actor_set_pos(0x3f,0x10000000,0x10000000);
  }
  return 0;
}

