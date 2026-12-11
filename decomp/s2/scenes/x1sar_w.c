/* X1SAR_W.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_E580 ((s32 (*)())FN1ST(0x0600E580))
#define s1st_E590 ((s32 (*)())FN1ST(0x0600E590))
#define x003_undim ((s32 (*)())0x060369C8)
#define x005_camera_shake ((s32 (*)())0x0603CAB0)
#define x006_backdrop_gradient ((s32 (*)())0x06043E68)
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0605E06C ((s32 (*)())FN(0x0605E06C))
#define f_06061AF4 ((s32 (*)())FN(0x06061AF4))
#define f_06061B6C ((s32 (*)())FN(0x06061B6C))
/* (BANK_SYNC, the Synchronology: round 55) the first of the seven lines appended to this scene's text bank (the port's
 * _2T02F9.BIN, X5SAR_W) from S1's version of the meeting (X5SARA3 0x837-0x83C, 0x83F): the bank's next id; tools/text/
 * sync_lines.py (data/text/sync_lines.csv) stops the build when the bank's next id is another */
#define SYNC_MEETING_MSG 0x9e7
/* the party leader's five lines (S2's silent 0x92C, 0x935, 0x93C, 0x941, 0x944: S1's 0x843, 0x84C, 0x853, 0x858, 0x85B) and
 * Dantares's closing line (S1's 0x85D, round 57 SY1) follow at 0x9ee-0x9f2 and 0x9f3 (data/text/sync_lines.csv) */
#define SYNC_FILL_MSG 0x9ee
#define SYNC_TAIL_MSG 0x9f3
void f_0605E078(void);
void f_0605E118(void);
void f_0605E180(void);
void f_0605F6F8(void);
int f_0605F78C(void);
void f_0605F7FC(void);
int f_0605F8A8(void);
int f_0605F928(void);
int f_0605F998(void);
int f_0605FA08(void);
void f_0605FA78(void);
void f_0605FB24(void);
void f_0605FC28(void);
void f_0605FD1C(void);
void f_0605FE10(void);
void f_0605FF14(void);
void f_06060008(void);
void f_060600FC(void);
void f_060601F0(void);
void f_060602F0(void);
int f_060603E4(void);
void f_0606041C(void);
void f_06060510(void);
void f_06060614(void);
int f_06060708(void);
int f_06060B24(void);
undefined4 f_06060B48(void);

ORIG(0x0605E078) void f_0605E078(void)
{
  int iVar1;
  uint uVar2;
  
  iVar1 = s1st_rand_n(0x100);
  if ((iVar1 < 4) && ((*(volatile u16 *)0x06064298) == 0)) {
    (*(volatile u16 *)0x06064298) = 0x3f;
    s1st_sound_cmd(0x223);
    x005_camera_shake(0x30000,3);
  }
  else {
    uVar2 = (uint)(char)((char)(*(volatile u16 *)0x06064298) + -0x2c);
    if (-1 < (int)uVar2) {
      if (0xf < (int)uVar2) {
        uVar2 = (0x13 - uVar2) * 4;
      }
      s1st_set_sys_byte(-7,(u16)(uVar2 & 0xffff));
      s1st_set_sys_byte(5,(u16)(uVar2 & 0xffff));
    }
    if ((*(volatile u16 *)0x06064298) == 0x31) {
      x005_camera_shake(0,0);
    }
    if (0 < (*(volatile u16 *)0x06064298)) {
      (*(volatile u16 *)0x06064298) = (*(volatile u16 *)0x06064298) + -1;
    }
  }
  return;
}

ORIG(0x0605E118) void f_0605E118(void)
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

ORIG(0x0605E180) void f_0605E180(void)
{
  undefined *puVar1;
  int iVar2;
  int iVar3;
  int sync_m;
  u32 sync_c;
  
  iVar2 = x002_flag_test(0x800);
  if (iVar2 == 0) {
    x002_cutscene_begin();
    /* (BANK_SYNC, the Synchronology: the user's round 55) S1's side left before the meeting (X1SARA3, at its start): the
     * mark its cut set is cleared here and the whole meeting plays, as in Scenario 2 */
    sync_m = bank_cut_in(SYNC_CUT_S1_MEETING);
    if (sync_m) {
      /* Synbios's party in the scene before the guards stop it: S1's own beats (X1SARA3 f_0605E17C before 0x836: the
       * soldiers turn, Synbios walks up), the party shown (the +0x5c byte S2 sets at 0x923) */
      iVar2 = x022_actor_get(0);
      *(undefined1 *)(iVar2 + 0x5c) = 1;
      iVar2 = x022_actor_get(1);
      *(undefined1 *)(iVar2 + 0x5c) = 1;
      iVar2 = x022_actor_get(2);
      *(undefined1 *)(iVar2 + 0x5c) = 1;
      iVar2 = x022_actor_get(3);
      *(undefined1 *)(iVar2 + 0x5c) = 1;
      iVar2 = x022_camera_obj();                     /* the camera on the party (S1's follows Synbios), at once */
      *(undefined1 *)(iVar2 + 0x5d) = 0;
      x022_camera_move(0x5100000,-1,0x1b00000,0);
      /* (11 Dec 2026) the picture up: the entry's region word made x008_field skip its arrival fade (115, 30), and S1's side
       * left on a fade to black; with the meeting played whole (round 55) no skip's end turns it back on (PC and Saturn:
       * black from 0x9B9 to the scene's end) */
      s1st_fade_in(115,30);
      x022_actor_boing(0x4c,1);
      x022_actor_boing(0x4d,1);
      x022_actor_boing(0x4e,1);
      x022_actor_boing(0x4f,1);
      x022_actor_boing(0x50,1);
      x022_actor_turn_toward(0x4c,0);
      x022_wait(0x10);
      x022_actor_set_anim(0,2);
      x022_actor_walk_to(0,0x5100000,0x1b00000);
      s1st_sound_cmd(0);
    }
    (*(volatile u32 *)0x06023B04) = 0x9b9;
    x022_say(0x4c,0x80);
    if (sync_m) {
      /* S1's 0x837-0x83C (Masqurin, Grace and the soldiers; the lines appended to the bank, data/text/sync_lines.csv,
       * SYNC_MEETING_MSG) and the party's moves, as S1 plays them after the first line (the party stands in the scene
       * already, near S1's places: no jump to the arrival's place, no arrival sound); S2's own 0x920 follows */
      (*(volatile u32 *)0x06023B04) = SYNC_MEETING_MSG;
      x022_camera_set_speed(0x20000,0x10000);
      iVar2 = x022_camera_obj();
      *(undefined1 *)(iVar2 + 0x5d) = 0;
      x022_camera_yaw_to(0x760000,0x30);
      x022_actor_wait_move(0);
      x022_actor_set_anim(0,1);
      x022_actor_turn_to(0,-0x8000);
      x022_wait(0x10);
      x022_actor_turn_toward(0x4c,0);
      x022_actor_turn_toward(0x4d,0);
      x022_actor_turn_toward(0x4e,0);
      x022_actor_turn_toward(0x4f,0);
      x022_actor_turn_toward(0x50,0);
      x022_wait(0x18);
      x022_wait(0x18);
      x022_actor_set_anim(1,2);
      x022_actor_walk_to(1,0x5300000,0x1d00000);
      x022_actor_set_anim(3,2);
      x022_actor_walk_to(3,0x5100000,0x1f00000);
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
      x022_actor_set_anim(0x4c,2);
      x022_actor_walk_to(0x4c,0x5100000,0x1700000);
      x022_actor_wait_move(0x4c);
      x022_actor_set_anim(0x4c,1);
      x022_actor_turn_toward(0x4c,2);
      x022_wait(0x18);
      x022_say(0x4c,0x80);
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
      x022_actor_boing(0x4d,1);
      x022_wait(8);
      x022_say(0x4d,0x80);
      x022_actor_boing(3,1);
      x022_actor_boing(2,1);
      x022_wait(0x10);
      x022_actor_turn_to(3,-0x8000);
      x022_actor_turn_to(2,-0x8000);
      x022_say(0x4d,0x80);
      x022_actors_face_each_other(2,3);
      x022_wait(8);
      x022_actors_face_each_other(0,1);
      x022_wait(0x10);
      x022_actor_turn_to(0,-0x8000);
      x022_actor_turn_to(1,-0x8000);
      x022_actor_turn_to(3,-0x8000);
      x022_actor_turn_to(2,-0x8000);
      x022_wait(0x10);
      x022_actor_boing(0x4e,1);
      x022_wait(0x18);
      x022_actor_set_anim(0x4e,2);
      x022_actor_walk_to(0x4e,0x5500000,0x1900000);
      x022_actor_wait_move(0x4e);
      x022_actor_set_anim(0x4e,1);
      x022_say(0x4e,0x80);
      (*(volatile u32 *)0x06023B04) = 0x9ba;
    }
    iVar2 = x022_camera_obj();
    *(undefined1 *)(iVar2 + 0x5d) = 0;
    x022_camera_move(0x6100000,-1,0x1f00000,1);
    x022_camera_yaw_to(0xcc0000,0x1e);
    x022_actor_set_anim(0x14,2);
    x022_actor_walk_to(0x14,0x6100000,0x1f00000);
    s1st_sound_cmd(0);
    x022_actor_wait_move(0x14);
    x022_actor_set_anim(0x14,1);
    x022_actor_set_pos(0x15,0x6100000,0x1f00000);
    x022_actor_set_anim(0x15,2);
    x022_actor_walk_to(0x15,0x6300000,0x2100000);
    x022_actor_set_pos(0x4a,0x6100000,0x1f00000);
    x022_actor_set_anim(0x4a,2);
    x022_actor_walk_to(0x4a,0x5f00000,0x2100000);
    x022_actor_wait_move(0x15);
    x022_actor_run_script(0x15,0x6064bb4);
    x022_actor_run_script(0x4a,0x6064bb4);
    x022_actor_wait_script(0x15);
    x022_wait(0xc);
    x022_actors_face_each_other(0x15,0x4a);
    x022_wait(0x10);
    x022_actor_set_anim(0x4a,4);
    x022_actor_wait_anim(0x4a);
    x022_say(0x4a,0x80);
    x022_say(0x15,0x80);
    x022_actor_turn_to(0x14,0);
    x022_actor_turn_to(0x15,-0x8000);
    x022_actor_turn_to(0x4a,-0x8000);
    x022_actor_set_anim(0x14,4);
    x022_actor_wait_anim(0x14);
    s1st_sound_cmd(0xf1);
    s1st_sound_cmd(0x18);
    x022_say_face(1,0x80,1);
    iVar2 = x022_actor_get(0);
    *(undefined1 *)(iVar2 + 0x5c) = 1;
    iVar2 = x022_actor_get(1);
    *(undefined1 *)(iVar2 + 0x5c) = 1;
    iVar2 = x022_actor_get(2);
    *(undefined1 *)(iVar2 + 0x5c) = 1;
    iVar2 = x022_actor_get(3);
    *(undefined1 *)(iVar2 + 0x5c) = 1;
    x022_actors_face_each_other(0x15,0x4a);
    x022_wait(8);
    x022_say(0x4a,0x80);
    if (sync_m) {                                    /* S1's soldiers and Synbios's party react to Dantares (before 0x83E) */
      x022_actor_boing(0x4c,1);
      x022_actor_boing(0x4d,1);
      x022_actor_boing(0x4e,1);
      x022_actor_boing(0x4f,1);
      x022_actor_boing(0x50,1);
      x022_wait(0xc);
      x022_actor_turn_toward(3,1);
      x022_actor_turn_toward(2,1);
      x022_wait(0xc);
      x022_actors_face_each_other(0x4c,0x4e);
      x022_actors_face_each_other(0x4d,0x50);
      x022_wait(0x18);
      x022_actor_turn_toward(0x4c,1);
      x022_actor_turn_toward(0x4d,1);
      x022_actor_turn_toward(0x4e,1);
      x022_actor_turn_toward(0x4f,1);
      x022_actor_turn_toward(0x50,1);
      x022_wait(0x18);
      x022_actor_set_anim(1,3);
      x022_actor_wait_anim(1);
      x022_actor_set_anim(1,1);
      x022_wait(8);
    }
    x022_say_face(1,0x80,1);
    if (sync_m) {                                    /* S1's 0x83F: the soldier's "HA!" (the bank's SYNC_MEETING_MSG + 6) */
      x022_actor_boing(0x4c,1);
      x022_wait(0x1c);
      x022_wait(0x18);
      (*(volatile u32 *)0x06023B04) = SYNC_MEETING_MSG + 6;
      x022_say(0x4c,0x80);
      (*(volatile u32 *)0x06023B04) = 0x9bf;
    }
    x022_actor_boing(0x15,1);
    x022_wait(0xc);
    x022_actor_turn_to(0x15,-0x6000);
    x022_say(0x15,0x80);
    x022_actor_boing(0x14,1);
    x022_wait(0xc);
    x022_actor_turn_toward(0x14,0x15);
    x022_say(0x14,0x80);
    x022_actor_turn_toward(0x15,0x14);
    x022_wait(0xc);
    x022_actor_set_anim(0x15,3);
    x022_actor_wait_anim(0x15);
    x022_say(0x15,0x80);
    x022_actor_boing(0x14,1);
    x022_actor_boing(0x4a,1);
    x022_wait(0xc);
    x022_actors_face_each_other(0x14,0x4a);
    x022_wait(0x18);
    x022_actor_turn_toward(0x14,0x15);
    x022_actor_turn_toward(0x4a,0x15);
    x022_say(0x4a,0x80);
    if (sync_m) {                                    /* S1's Dantares and Synbios before Dantares's 0x840 */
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
    }
    x022_say_face(1,0x80,1);
    x022_actor_turn_to(0x14,0);
    x022_actor_turn_to(0x15,-0x8000);
    x022_actor_turn_to(0x4a,-0x8000);
    x022_wait(8);
    x022_actor_set_anim(0x14,3);
    x022_actor_set_anim(0x15,3);
    x022_actor_set_anim(0x4a,3);
    x022_actor_wait_anim(0x4a);
    x022_actor_set_anim(0x15,2);
    x022_actor_walk_to(0x15,0x5f00000,0x1700000);
    x022_wait(0x10);
    x022_actor_set_speed(0x14,0x40000,0x20000);
    x022_actor_set_anim(0x14,2);
    x022_actor_walk_to(0x14,0x5f00000,0x1900000);
    x022_wait(0x10);
    x022_actor_set_anim(0x4a,2);
    x022_actor_walk_to(0x4a,0x5f00000,0x1b00000);
    x022_wait(0x10);
    x022_camera_move(0x5b00000,-1,0x1b00000,1);
    x022_camera_yaw_to(0x1000000,0x40);
    x022_actor_wait_move(0x15);
    x022_actor_turn_to(0x15,-0x4000);
    x022_actor_wait_move(0x14);
    x022_actor_turn_to(0x14,-0x4000);
    x022_actor_wait_move(0x4a);
    x022_actor_turn_to(0x4a,-0x4000);
    x022_actor_set_anim(0x14,1);
    x022_actor_set_anim(0x15,1);
    x022_actor_set_anim(0x4a,1);
    x022_wait(0x20);
    x022_camera_wait();
    x022_actor_boing(0x4c,1);
    x022_actor_boing(0x4d,1);
    x022_actor_boing(0x4e,1);
    x022_actor_boing(0x4f,1);
    x022_actor_boing(0x50,1);
    x022_wait(0x18);
    x022_actor_boing(0x4c,1);
    x022_actors_face_each_other(0x4c,0x4e);
    x022_wait(8);
    x022_actor_boing(0x4d,1);
    x022_actors_face_each_other(0x4d,0x50);
    x022_wait(8);
    x022_actor_boing(0x4f,2);
    x022_actors_face_each_other(0x4c,0x4f);
    x022_wait(8);
    x022_actor_boing(0x50,1);
    x022_actors_face_each_other(0x4e,0x50);
    x022_wait(8);
    x022_actor_boing(0x4e,2);
    x022_actors_face_each_other(0x4d,0x4e);
    x022_wait(8);
    x022_actor_boing(0x4c,1);
    x022_actors_face_each_other(0x4c,0x4f);
    x022_wait(8);
    x022_actor_boing(0x4f,1);
    x022_actors_face_each_other(0x4f,0x50);
    x022_wait(8);
    s1st_sound_cmd(0xf0);
    x022_say(0x4a,0x80);
    s1st_sound_cmd(0x17);
    x022_camera_move(0x5900000,0,0x1900000,1);
    x022_camera_rotate(0xfff80000,0x1e0000,0x20,0);
    x022_wait(0x10);
    x022_actor_turn_toward(0,0x14);
    x022_actor_turn_toward(1,0x14);
    x022_actor_turn_toward(3,0x14);
    x022_actor_turn_toward(2,0x14);
    x022_actor_turn_toward(0x4c,0x14);
    x022_actor_turn_toward(0x4d,0x14);
    x022_actor_turn_toward(0x4e,0x14);
    x022_actor_turn_toward(0x4f,0x14);
    x022_actor_turn_toward(0x50,0x14);
    x022_wait(0x10);
    x022_say_face(1,0x80,1);
    x022_wait(0x10);
    x022_actor_set_anim(0x14,3);
    x022_actor_wait_anim(0x14);
    x022_wait(0x10);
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
    x022_actor_boing(0x4c,1);
    x022_actor_boing(0x4d,1);
    x022_actor_boing(0x4e,1);
    x022_actor_boing(0x4f,1);
    x022_actor_boing(0x50,1);
    x022_wait(0x18);
    x022_actor_turn_toward(0x4f,0x4c);
    x022_wait(8);
    x022_say(0x4f,0x80);
    x022_wait(8);
    x022_actor_turn_to(0x50,-0x8000);
    x022_wait(8);
    x022_say(0x50,0x80);
    x022_actor_boing(0x15,1);
    x022_wait(0x18);
    x022_actor_turn_toward(0x15,1);
    x022_wait(0x10);
    x022_actor_turn_to(0x15,-0x4000);
    x022_say(0x15,0x80);
    x022_actor_turn_toward(0x4c,0x15);
    x022_actor_turn_toward(0x4d,0x15);
    x022_actor_turn_toward(0x4e,0x15);
    x022_actor_turn_toward(0x4f,0x15);
    x022_actor_turn_toward(0x50,0x15);
    iVar2 = 0;
    do {
      x022_actor_set_anim(0x4c,4);
      x022_actor_set_anim(0x4d,4);
      x022_actor_set_anim(0x4e,4);
      x022_actor_set_anim(0x4f,4);
      x022_actor_set_anim(0x50,4);
      x022_actor_wait_anim(0x50);
      iVar2 = iVar2 + 1;
    } while (1 >= iVar2);
    x022_actor_set_anim(0x4c,((s32)(1 < iVar2)));
    x022_actor_set_anim(0x4d,1);
    x022_actor_set_anim(0x4e,1);
    x022_actor_set_anim(0x4f,1);
    x022_actor_set_anim(0x50,1);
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
    x022_actor_balloon(0x4c,0);
    x022_actor_balloon(0x4d,0);
    x022_actor_balloon(0x4e,0);
    x022_actor_balloon(0x4f,0);
    x022_actor_balloon(0x50,0);
    x022_wait(0x1a);
    x022_actor_turn_toward(0x4c,1);
    x022_actor_turn_toward(0x4d,1);
    x022_actor_turn_toward(0x4e,1);
    x022_actor_turn_toward(0x4f,1);
    x022_actor_turn_toward(0x50,1);
    x022_wait(8);
    x022_actor_boing(1,1);
    x022_wait(0x18);
    x022_actor_turn_toward(1,0);
    x022_wait(8);
    x022_actor_set_anim(1,4);
    x022_actor_wait_anim(1);
    x022_actor_set_anim(1,1);
    x022_actor_boing(0x4c,1);
    x022_actor_boing(0x4d,1);
    x022_actor_boing(0x4e,1);
    x022_actor_boing(0x4f,1);
    x022_actor_boing(0x50,1);
    x022_wait(0x18);
    x022_actor_turn_toward(0,1);
    x022_wait(0x10);
    x022_actor_set_anim(0,3);
    x022_actor_wait_anim(0);
    x022_actor_set_anim(0,1);
    x022_actor_turn_to(1,0x7000);
    x022_wait(8);
    x022_actor_boing(0x4c,1);
    x022_actor_boing(0x4d,1);
    x022_actor_boing(0x4e,1);
    x022_actor_boing(0x4f,1);
    x022_actor_boing(0x50,1);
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
    x022_actor_set_anim(0x4c,3);
    x022_actor_set_anim(0x4d,3);
    x022_actor_set_anim(0x4e,3);
    x022_actor_set_anim(0x4f,3);
    x022_actor_set_anim(0x50,3);
    x022_actor_wait_anim(0x50);
    x022_actor_set_anim(0x4c,1);
    x022_actor_set_anim(0x4d,1);
    x022_actor_set_anim(0x4e,1);
    x022_actor_set_anim(0x4f,1);
    x022_actor_set_anim(0x50,1);
    x022_actors_face_each_other(0x4d,0x4e);
    x022_actor_set_anim(0x4d,3);
    x022_actor_set_anim(0x4e,3);
    x022_actor_wait_anim(0x4e);
    x022_actor_set_anim(0x4d,1);
    x022_actor_set_anim(0x4e,1);
    x022_actor_set_anim(0x4c,1);
    x022_actor_set_anim(0x4f,1);
    x022_actor_set_anim(0x50,1);
    x022_actor_turn_to(0x4d,0x4000);
    x022_actor_set_anim(0x50,2);
    x022_actor_walk_to(0x50,0x5b00000,0x1b00000);
    x022_actor_set_anim(0x4e,2);
    x022_actor_walk_to(0x4e,0x5b00000,0x1700000);
    x022_actor_set_anim(0x4c,2);
    x022_actor_walk_to(0x4c,0x5b00000,0x1500000);
    x022_actor_set_anim(0x4f,2);
    x022_actor_walk_to(0x4f,0x5b00000,0x1300000);
    x022_actor_wait_move(0x4c);
    x022_wait(0x10);
    x022_actor_set_anim(0x15,2);
    x022_actor_walk_to(0x15,0x5d00000,0x1500000);
    x022_actor_wait_move(0x15);
    x022_actor_set_anim(0x15,1);
    x022_actor_turn_to(0x15,-0x2000);
    x022_wait(0x10);
    x022_actor_set_speed(0x4e,0x80000,0x40000);
    x022_actor_set_anim(0x4e,2);
    x022_actor_walk_to(0x4e,0x5d00000,0x1700000);
    x022_actor_wait_move(0x4e);
    x022_actor_turn_toward(0x4e,0x15);
    x022_actor_set_anim(0x4e,5);
    x022_actor_wait_anim(0x4e);
    x022_actor_run_script(0x4e,0x606429c);
    x022_actor_set_anim(0x4e,2);
    x022_actor_set_speed(0x4d,0x80000,0x40000);
    x022_actor_set_anim(0x4d,2);
    x022_actor_walk_to(0x4d,0x5d00000,0x1700000);
    x022_actor_wait_move(0x4d);
    x022_actor_turn_toward(0x4d,0x15);
    x022_actor_set_anim(0x4d,5);
    x022_actor_wait_anim(0x4d);
    x022_actor_run_script(0x4d,0x606429c);
    x022_actor_set_anim(0x4d,2);
    x022_actor_turn_toward(0x50,0x4c);
    x022_actor_turn_toward(0x4f,0x4c);
    x022_actor_set_anim(0x4c,3);
    x022_actor_set_anim(0x4f,3);
    x022_actor_set_anim(0x50,3);
    x022_actor_wait_anim(0x50);
    x022_actor_set_speed(0x50,0x80000,0x40000);
    x022_actor_set_anim(0x50,2);
    x022_actor_walk_to(0x50,0x5d00000,0x1700000);
    x022_actor_wait_move(0x50);
    x022_actor_turn_toward(0x50,0x15);
    x022_actor_set_anim(0x50,5);
    x022_actor_wait_anim(0x50);
    x022_actor_run_script(0x50,0x606429c);
    x022_actor_set_anim(0x50,2);
    x022_actor_set_speed(0x4c,0x80000,0x40000);
    x022_actor_set_anim(0x4c,2);
    x022_actor_walk_to(0x4c,0x5d00000,0x1700000);
    x022_actor_wait_move(0x4c);
    x022_actor_turn_toward(0x4c,0x15);
    x022_actor_set_anim(0x4c,5);
    x022_actor_wait_anim(0x4c);
    x022_actor_run_script(0x4c,0x606429c);
    x022_actor_set_anim(0x4c,2);
    x022_actor_set_speed(0x4f,0x80000,0x40000);
    x022_actor_set_anim(0x4f,2);
    x022_actor_walk_to(0x4f,0x5d00000,0x1700000);
    x022_actor_wait_move(0x4f);
    x022_actor_turn_toward(0x4f,0x15);
    x022_actor_set_anim(0x4f,5);
    x022_actor_wait_anim(0x4f);
    x022_actor_run_script(0x4f,0x606429c);
    x022_actor_set_anim(0x4f,2);
    x022_wait(0x10);
    x022_actor_turn_to(0x14,0);
    x022_actor_turn_to(0x4a,0);
    x022_actor_set_anim(0x15,2);
    x022_actor_walk_to(0x15,0x5f00000,0x1700000);
    x022_wait(0x20);
    x022_actor_set_anim(0x15,1);
    x022_actor_turn_to(0x15,0);
    x022_wait(0x18);
    x022_actor_turn_toward(1,0x15);
    x022_actor_set_anim(1,3);
    x022_actor_wait_anim(1);
    x022_actor_set_anim(1,1);
    x022_say_face(1,0x80,1);
    x022_actor_set_anim(0x15,4);
    x022_actor_wait_anim(0x15);
    x022_actor_set_anim(0x15,1);
    x022_say(0x15,0x80);
    x022_wait(0x10);
    x022_actor_turn_toward(0x15,0);
    x022_actor_turn_toward(0x14,0);
    x022_actor_turn_toward(0x4a,0);
    x022_wait(0x18);
    x022_actor_set_speed(0x14,0x20000,0x10000);
    x022_actor_set_speed(0x15,0x20000,0x10000);
    x022_actor_set_speed(0x4a,0x20000,0x10000);
    x022_actor_set_anim(0x14,2);
    x022_actor_walk_to(0x14,0x5d00000,0x1900000);
    x022_wait(8);
    x022_actor_set_anim(0x15,2);
    x022_actor_walk_to(0x15,0x5d00000,0x1700000);
    x022_wait(8);
    x022_actor_set_anim(0x4a,2);
    x022_actor_walk_to(0x4a,0x5d00000,0x1b00000);
    x022_actor_wait_move(0x4a);
    x022_actor_set_anim(0x14,1);
    x022_actor_set_anim(0x15,1);
    x022_actor_set_anim(0x4a,1);
    x022_wait(0x10);
    x022_actor_turn_toward(0,1);
    x022_wait(0x18);
    x022_actor_turn_toward(0,0x14);
    x022_wait(0x10);
    x022_camera_rotate(0,0xfff80000,0x20,0);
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
    if (sync_m) {                                    /* (round 57 SY4) the line the party leader shows (S2's silent one, Leaders Speak's fill row) always from S1's version: the bank's appended copy */
      sync_c = (*(volatile u32 *)0x06023B04);
      (*(volatile u32 *)0x06023B04) = SYNC_FILL_MSG + 0;
    }
    x022_say_face(0,0x80,0);
    if (sync_m) (*(volatile u32 *)0x06023B04) = sync_c + 1;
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
    if (sync_m) {                                    /* (round 57 SY4) the line the party leader shows (S2's silent one, Leaders Speak's fill row) always from S1's version: the bank's appended copy */
      sync_c = (*(volatile u32 *)0x06023B04);
      (*(volatile u32 *)0x06023B04) = SYNC_FILL_MSG + 1;
    }
    x022_say_face(0,0x80,0);
    if (sync_m) (*(volatile u32 *)0x06023B04) = sync_c + 1;
    x022_actors_face_each_other(0x15,0x14);
    x022_wait(0x18);
    x022_actor_turn_toward(0x4a,0x14);
    x022_actor_set_anim(0x4a,3);
    x022_actor_wait_anim(0x4a);
    x022_actor_set_anim(0x4a,1);
    x022_say(0x4a,0x80);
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
    x022_say_face(1,0x80,1);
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
    if (sync_m) {                                    /* (round 57 SY4) the line the party leader shows (S2's silent one, Leaders Speak's fill row) always from S1's version: the bank's appended copy */
      sync_c = (*(volatile u32 *)0x06023B04);
      (*(volatile u32 *)0x06023B04) = SYNC_FILL_MSG + 2;
    }
    x022_say_face(0,0x80,0);
    if (sync_m) (*(volatile u32 *)0x06023B04) = sync_c + 1;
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
    x022_say_face(1,0x80,1);
    x022_actor_boing(0x14,1);
    x022_actor_boing(0x15,1);
    x022_actor_boing(0x4a,1);
    x022_wait(0x10);
    x022_actor_turn_toward(0x15,0x14);
    x022_actor_turn_toward(0x4a,0x14);
    x022_wait(0x20);
    x022_actor_turn_toward(0x15,0);
    x022_actor_turn_toward(0x4a,0);
    x022_actor_set_anim(0x4a,4);
    x022_actor_wait_anim(0x4a);
    x022_actor_set_anim(0x4a,1);
    x022_say(0x4a,0x80);
    x022_actor_boing(3,1);
    x022_actor_boing(2,1);
    x022_actor_boing(0,1);
    x022_actor_boing(1,1);
    x022_wait(0x10);
    x022_actors_face_each_other(3,2);
    x022_actors_face_each_other(0,1);
    x022_say_face(3,0x80,3);
    s1st_sound_cmd(0x223);
    x005_camera_shake(0x30000,3);
    f_0605E118();
    s1st_sound_cmd(0);
    x022_wait(0xc);
    x005_camera_shake(0,0);
    x022_actor_boing(3,1);
    x022_actor_boing(2,1);
    x022_actor_boing(0,1);
    x022_actor_boing(1,1);
    x022_actor_boing(0x14,1);
    x022_actor_boing(0x15,1);
    x022_actor_boing(0x4a,1);
    x022_actor_hop(0x49,1);
    x005_camera_shake(0x30000,3);
    x022_wait(4);
    x022_wait(0x14);
    x005_camera_shake(0,0);
    x022_actors_face_each_other(0,2);
    x022_actors_face_each_other(1,3);
    x022_actors_face_each_other(0x14,0x15);
    x022_actor_turn_toward(0x4a,0x14);
    x022_wait(0x18);
    x022_actor_turn_toward(0,0x14);
    x022_actor_turn_toward(1,0x14);
    x022_actor_turn_toward(3,0x14);
    x022_actor_turn_toward(2,0x14);
    x022_actor_turn_toward(0x14,0);
    x022_actor_turn_toward(0x15,0);
    x022_actor_turn_toward(0x4a,0);
    s1st_sound_cmd(0x223);
    x005_camera_shake(0x30000,3);
    f_0605E118();
    x006_backdrop_gradient();
    x022_wait(4);
    s1st_sound_cmd(0x223);
    f_0605E118();
    x022_wait(4);
    s1st_sound_cmd(0x223);
    f_0605E118();
    x022_wait(0xc);
    x005_camera_shake(0,0);
    s1st_sound_cmd(0x16);
    s1st_task_add(FN(0x0605E078),0x100);
    x022_wait(0x20);
    x022_wait(0x20);
    x022_actor_turn_toward(0,1);
    if (sync_m) {                                    /* (round 57 SY4) the line the party leader shows (S2's silent one, Leaders Speak's fill row) always from S1's version: the bank's appended copy */
      sync_c = (*(volatile u32 *)0x06023B04);
      (*(volatile u32 *)0x06023B04) = SYNC_FILL_MSG + 3;
    }
    x022_say_face(0,0x80,0);
    if (sync_m) (*(volatile u32 *)0x06023B04) = sync_c + 1;
    x022_actor_set_anim(1,4);
    x022_actor_wait_anim(1);
    x022_actor_set_anim(1,1);
    x022_actor_turn_toward(2,3);
    x022_wait(0x10);
    x022_actor_set_anim(2,4);
    x022_actor_wait_anim(2);
    x022_actor_set_anim(2,1);
    x022_actor_turn_toward(0x14,0x4a);
    x022_say(0x14,0x80);
    x022_actor_boing(0x4a,1);
    x022_wait(0x10);
    x022_actor_set_anim(0x4a,4);
    x022_actor_wait_anim(0x4a);
    x022_actor_set_anim(0x4a,1);
    x022_say(0x4a,0x80);
    x022_actor_boing(0x15,1);
    x022_wait(0x10);
    x022_actor_turn_toward(0x14,0x15);
    x022_actor_turn_toward(0x4a,0x15);
    x022_say(0x15,0x80);
    x022_actor_set_anim(0x14,3);
    x022_actor_set_anim(0x4a,3);
    x022_actor_wait_anim(0x14);
    x022_actor_set_anim(0x14,1);
    x022_actor_set_anim(0x4a,1);
    x022_actor_turn_toward(0x14,0);
    x022_actor_turn_toward(0x4a,0);
    x022_say(0x14,0x80);
    x022_actor_turn_toward(0,0x14);
    x022_wait(0x10);
    x022_actor_set_anim(0,3);
    x022_actor_wait_anim(0);
    x022_actor_set_anim(0,1);
    if (sync_m) {                                    /* (round 57 SY4) the line the party leader shows (S2's silent one, Leaders Speak's fill row) always from S1's version: the bank's appended copy */
      sync_c = (*(volatile u32 *)0x06023B04);
      (*(volatile u32 *)0x06023B04) = SYNC_FILL_MSG + 4;
    }
    x022_say_face(0,0x80,0);
    if (sync_m) (*(volatile u32 *)0x06023B04) = sync_c + 1;
    x022_wait(0x10);
    x022_actor_set_anim(0x14,3);
    x022_actor_set_anim(0,3);
    x022_actor_wait_anim(0x14);
    x022_actor_set_anim(0x14,1);
    x022_actor_set_anim(0,1);
    x022_wait(0x10);
    x022_actor_set_anim(0,3);
    x022_actor_wait_anim(0);
    x022_actor_set_anim(0,1);
    iVar2 = x022_actor_get(0);
    iVar3 = *(int *)(iVar2 + 0xc);
    if (iVar3 < 0) {
      iVar3 = iVar3 + 0xffff;
    }
    iVar2 = *(int *)(iVar2 + 0x14);
    if (iVar2 < 0) {
      iVar2 = iVar2 + 0xffff;
    }
    x022_actor_set_anim(1,2);
    iVar2 = (int)(short)((uint)iVar2 >> 0x10) << 0x10;
    iVar3 = (int)(short)((uint)iVar3 >> 0x10) << 0x10;
    x022_actor_walk_to(1,iVar3,iVar2);
    x022_actor_set_anim(3,2);
    x022_actor_walk_to(3,iVar3,iVar2);
    x022_actor_set_anim(2,2);
    x022_actor_walk_to(2,iVar3,iVar2);
    x022_actor_wait_move(3);
    x022_actor_set_pos(1,0x10000000,0x10000000);
    x022_actor_set_pos(3,0x10000000,0x10000000);
    x022_actor_set_pos(2,0x10000000,0x10000000);
    x022_wait(0x10);
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x5300000,0x1b00000);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x3d00000,0x3100000);
    x022_wait(0x30);
    x022_actor_set_anim(0x15,4);
    x022_actor_wait_anim(0x15);
    x022_say(0x15,0x80);
    x022_actor_turn_toward(0x4a,0x14);
    x022_say(0x4a,0x80);
    x022_actor_turn_toward(0x15,0x14);
    x022_wait(4);
    x022_actor_set_anim(0x14,3);
    x022_actor_set_anim(0x15,3);
    x022_actor_wait_anim(0x15);
    x022_actor_set_anim(0x4a,3);
    x022_actor_wait_anim(0x4a);
    iVar2 = x022_actor_get(0x14);
    iVar3 = *(int *)(iVar2 + 0xc);
    if (iVar3 < 0) {
      iVar3 = iVar3 + 0xffff;
    }
    iVar2 = *(int *)(iVar2 + 0x14);
    if (iVar2 < 0) {
      iVar2 = iVar2 + 0xffff;
    }
    x022_actor_set_speed(0x15,0x40000,0x20000);
    x022_actor_set_speed(0x4a,0x40000,0x20000);
    x022_actor_set_anim(0x15,2);
    iVar2 = (int)(short)((uint)iVar2 >> 0x10) << 0x10;
    iVar3 = (int)(short)((uint)iVar3 >> 0x10) << 0x10;
    x022_actor_walk_to(0x15,iVar3,iVar2);
    x022_actor_set_anim(0x4a,2);
    x022_actor_walk_to(0x4a,iVar3,iVar2);
    x022_actor_wait_move(0x15);
    x022_actor_set_pos(0x15,0x10000000,0x10000000);
    x022_actor_set_pos(0x4a,0x10000000,0x10000000);
    x022_actor_set_speed(0x14,0x40000,0x20000);
    x022_actor_set_anim(0x14,2);
    x022_actor_walk_to(0x14,0x6100000,0x1f00000);
    x022_actor_wait_move(0x14);
    x022_actor_set_anim(0x14,1);
    if (sync_m) {
      /* (BANK_SYNC, round 57 SY1 "A)") S1's tail of the meeting, after Synbios's reply (S2's own, above): the party stands
       * again where S1 has it (X1SARA3 f_0605E17C before Dantares's line), Dantares: "Let's hurry back to the command center"
       * (the bank's SYNC_TAIL_MSG), then the party leaves toward the battle (S1's own walk: 1, 3 and 2 into 0, 0 away to
       * the place S1's exit 1 is) */
      x022_actor_set_pos(0,0x5900000,0x1800000);
      x022_actor_set_pos(1,0x5900000,0x1a00000);
      x022_actor_set_pos(3,0x5700000,0x1a00000);
      x022_actor_set_pos(2,0x5700000,0x1800000);
      x022_actor_set_anim(0,1);
      x022_actor_set_anim(1,1);
      x022_actor_set_anim(3,1);
      x022_actor_set_anim(2,1);
      x022_actor_turn_toward(0,0x14);
      x022_actor_turn_toward(1,0x14);
      x022_actor_turn_toward(3,0x14);
      x022_actor_turn_toward(2,0x14);
      x022_wait(0x10);
      (*(volatile u32 *)0x06023B04) = SYNC_TAIL_MSG;
      x022_actors_face_each_other(1,0);
      x022_say(1,0x80);
      x022_actor_set_anim(0,3);
      x022_actor_wait_anim(0);
      x022_actor_set_anim(0,1);
      x022_actors_face_each_other(2,3);
      x022_actor_set_anim(2,3);
      x022_actor_set_anim(3,3);
      x022_actor_wait_anim(2);
      x022_wait(0x18);
      iVar2 = x022_actor_get(0);
      iVar3 = *(int *)(iVar2 + 0xc);
      if (iVar3 < 0) {
        iVar3 = iVar3 + 0xffff;
      }
      iVar2 = *(int *)(iVar2 + 0x14);
      if (iVar2 < 0) {
        iVar2 = iVar2 + 0xffff;
      }
      x022_actor_set_anim(1,2);
      iVar2 = (int)(short)((uint)iVar2 >> 0x10) << 0x10;
      iVar3 = (int)(short)((uint)iVar3 >> 0x10) << 0x10;
      x022_actor_walk_to(1,iVar3,iVar2);
      x022_actor_set_anim(3,2);
      x022_actor_walk_to(3,iVar3,iVar2);
      x022_actor_set_anim(2,2);
      x022_actor_walk_to(2,iVar3,iVar2);
      x022_actor_wait_move(3);
      x022_actor_set_pos(1,0x10000000,0x10000000);
      x022_actor_set_pos(3,0x10000000,0x10000000);
      x022_actor_set_pos(2,0x10000000,0x10000000);
      x022_wait(0x10);
      x022_actor_set_anim(0,2);
      x022_actor_walk_to(0,0x4f00000,0x1f00000);
      x022_actor_wait_move(0);
      x022_actor_set_anim(0,1);
    }
    x002_flag_set(0x800);
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 999;
    iVar2 = (*(volatile u32 *)0x0602A054);
    *(undefined2 *)((*(volatile u32 *)0x0602A054) + 0x10) = 0x31;
    *(undefined2 *)(iVar2 + 0x12) = 0x10;
  }
  else {
    (*(code *)((u32)0x0602A330))();
    puVar1 = ((u32)0x060701B0);
    (*(code *)((u32)0x060701B0))(0x14,1);
    /* the original's literal-pool words 0x06023AF0 and 0x9E2, read through memory as bytes until 9 Nov 2026 */
    (*(volatile u32 *)0x06023B04) = 0x9e2;
    x022_say(0x15,0x80);
    (*(code *)puVar1)(0x14,2);
    x022_actor_walk_to(0x14,0x6100000,0x1f00000);
    x022_actor_wait_move(0x14);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605F6F8) void f_0605F6F8(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3d,0x14);
  iVar1 = x002_flag_test(0x800);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x966;
    x022_say(0x3d,0x80);
    iVar1 = x022_ask_yes_no(0x14,0);
    if (iVar1 != 0) {
      (*(volatile u32 *)0x06023B04) = 0x968;
    }
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x973;
  }
  x022_say(0x3d,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605F78C) int f_0605F78C(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3e,0x14);
  iVar1 = x002_flag_test(0x800);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x969;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x974;
  }
  x022_say(0x3e,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605F7FC) void f_0605F7FC(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3f,0x14);
  iVar1 = x002_flag_test(0x801);
  if (iVar1 == 1) {
    (*(volatile u32 *)0x06023B04) = 0x981;
    x022_say(-1,0x80);
    iVar1 = x022_ask_yes_no(0x14,-1);
    if (iVar1 != 0) {
      (*(volatile u32 *)0x06023B04) = 0x983;
    }
  }
  else {
    iVar1 = x002_flag_test(0x800);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x96a;
    }
    else {
      (*(volatile u32 *)0x06023B04) = 0x975;
    }
  }
  x022_say(0x3f,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605F8A8) int f_0605F8A8(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x40,0x14);
  iVar1 = x002_flag_test(0x800);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x96b;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x976;
  }
  x022_say(0x40,0x80);
  x022_actor_turn_to(0x40,0x4000);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605F928) int f_0605F928(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x41,0x14);
  iVar1 = x002_flag_test(0x800);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x96c;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x979;
  }
  x022_say(0x41,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605F998) int f_0605F998(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x42,0x14);
  iVar1 = x002_flag_test(0x800);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x96d;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x97a;
  }
  x022_say(0x42,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605FA08) int f_0605FA08(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x43,0x14);
  iVar1 = x002_flag_test(0x800);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x96e;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x97b;
  }
  x022_say(0x43,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605FA78) void f_0605FA78(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x44,0x14);
  iVar1 = x002_flag_test(0x801);
  if (iVar1 == 1) {
    (*(volatile u32 *)0x06023B04) = 0x98a;
    x022_say(0x44,0x80);
    iVar1 = x022_ask_yes_no(0x14,0);
    if (iVar1 != 0) {
      (*(volatile u32 *)0x06023B04) = 0x98c;
    }
  }
  else {
    iVar1 = x002_flag_test(0x800);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x96f;
    }
    else {
      (*(volatile u32 *)0x06023B04) = 0x97c;
    }
  }
  x022_say(0x44,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605FB24) void f_0605FB24(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x800);
  if ((iVar1 == 1) && (iVar1 = x002_flag_test(0x801), iVar1 == 0)) {
    (*(volatile u32 *)0x06023B04) = 0x97d;
    x022_say(-1,0x80);
  }
  else {
    x002_prefetch_exit(1);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x9000;
    f_06061AF4(0x135,0x6065108);
    f_06061AF4(0x134,0x6065168);
    f_06061B6C(0x134);
    x022_actor_set_speed(0x14,0x20000,0x10000);
    s1st_sound_cmd(0x20c);
    x022_actor_set_anim(0x14,2);
    x022_actor_walk_to(0x14,0x3690000,0x1d60000);
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605FC28) void f_0605FC28(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x800);
  if ((iVar1 == 1) && (iVar1 = x002_flag_test(0x801), iVar1 == 0)) {
    (*(volatile u32 *)0x06023B04) = 0x97d;
    x022_say(-1,0x80);
  }
  else {
    x002_prefetch_exit(2);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
    f_06061AF4(0x196,0x6065108);
    f_06061B6C(0x196);
    x022_actor_set_speed(0x14,0x20000,0x10000);
    s1st_sound_cmd(0x20c);
    x022_actor_set_anim(0x14,2);
    x022_actor_walk_to(0x14,0x4ab0000,0x1200000);
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605FD1C) void f_0605FD1C(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x800);
  if ((iVar1 == 1) && (iVar1 = x002_flag_test(0x801), iVar1 == 0)) {
    (*(volatile u32 *)0x06023B04) = 0x97d;
    x022_say(-1,0x80);
  }
  else {
    x002_prefetch_exit(3);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x9000;
    f_06061AF4(0x194,0x6065168);
    f_06061B6C(0x194);
    x022_actor_set_speed(0x14,0x20000,0x10000);
    s1st_sound_cmd(0x20c);
    x022_actor_set_anim(0x14,2);
    x022_actor_walk_to(0x14,0x45d0000,0x1e00000);
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 3;
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605FE10) void f_0605FE10(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x800);
  if ((iVar1 == 1) && (iVar1 = x002_flag_test(0x801), iVar1 == 0)) {
    (*(volatile u32 *)0x06023B04) = 0x97d;
    x022_say(-1,0x80);
  }
  else {
    x002_prefetch_exit(4);
    *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
    f_06061AF4(0x14c,0x6065108);
    f_06061AF4(0x14d,0x6065168);
    f_06061B6C(0x14d);
    x022_actor_set_speed(0x14,0x20000,0x10000);
    s1st_sound_cmd(0x20c);
    x022_actor_set_anim(0x14,2);
    x022_actor_walk_to(0x14,0x3700000,0x2de0000);
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 4;
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605FF14) void f_0605FF14(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x800);
  if ((iVar1 == 1) && (iVar1 = x002_flag_test(0x801), iVar1 == 0)) {
    (*(volatile u32 *)0x06023B04) = 0x97d;
    x022_say(-1,0x80);
  }
  else {
    x002_prefetch_exit(5);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
    f_06061AF4(0x392,0x6065168);
    f_06061B6C(0x392);
    x022_actor_set_speed(0x14,0x20000,0x10000);
    s1st_sound_cmd(0x20c);
    x022_actor_set_anim(0x14,2);
    x022_actor_walk_to(0x14,0x59f0000,0x2280000);
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 5;
  }
  x002_cutscene_end();
  return;
}

ORIG(0x06060008) void f_06060008(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x800);
  if ((iVar1 == 1) && (iVar1 = x002_flag_test(0x801), iVar1 == 0)) {
    (*(volatile u32 *)0x06023B04) = 0x97d;
    x022_say(-1,0x80);
  }
  else {
    x002_prefetch_exit(6);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x9000;
    f_06061AF4(0x38c,0x6065168);
    f_06061B6C(0x38c);
    x022_actor_set_speed(0x14,0x20000,0x10000);
    s1st_sound_cmd(0x20c);
    x022_actor_set_anim(0x14,2);
    x022_actor_walk_to(0x14,0x51e0000,0x29f0000);
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 6;
  }
  x002_cutscene_end();
  return;
}

ORIG(0x060600FC) void f_060600FC(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x800);
  if ((iVar1 == 1) && (iVar1 = x002_flag_test(0x801), iVar1 == 0)) {
    (*(volatile u32 *)0x06023B04) = 0x97d;
    x022_say(-1,0x80);
  }
  else {
    x002_prefetch_exit(7);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x9000;
    f_06061AF4(0x38e,0x6065168);
    f_06061B6C(0x38e);
    x022_actor_set_speed(0x14,0x20000,0x10000);
    s1st_sound_cmd(0x20c);
    x022_actor_set_anim(0x14,2);
    x022_actor_walk_to(0x14,0x4bc0000,0x3000000);
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 7;
  }
  x002_cutscene_end();
  return;
}

ORIG(0x060601F0) void f_060601F0(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x800);
  if ((iVar1 == 1) && (iVar1 = x002_flag_test(0x801), iVar1 == 0)) {
    (*(volatile u32 *)0x06023B04) = 0x97d;
    x022_say(-1,0x80);
  }
  else {
    iVar1 = x002_flag_test(0x801);
    if (iVar1 == 1) {
      x002_prefetch_exit(8);
      *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x7000;
      f_06061AF4(0x1c5,0x6065168);
      f_06061B6C(0x1c5);
      x022_actor_set_speed(0x14,0x20000,0x10000);
      s1st_sound_cmd(0x20c);
      x022_actor_set_anim(0x14,2);
      x022_actor_walk_to(0x14,0x37c0000,0x3fe0000);
      *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 8;
    }
  }
  x002_cutscene_end();
  return;
}

ORIG(0x060602F0) void f_060602F0(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x800);
  if ((iVar1 == 1) && (iVar1 = x002_flag_test(0x801), iVar1 == 0)) {
    (*(volatile u32 *)0x06023B04) = 0x97d;
    x022_say(-1,0x80);
  }
  else {
    x002_prefetch_exit(9);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
    f_06061AF4(0x1c7,0x6065108);
    f_06061B6C(0x1c7);
    x022_actor_set_speed(0x14,0x20000,0x10000);
    s1st_sound_cmd(0x20c);
    x022_actor_set_anim(0x14,2);
    x022_actor_walk_to(0x14,0x29e0000,0x3110000);
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 9;
  }
  x002_cutscene_end();
  return;
}

ORIG(0x060603E4) int f_060603E4(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x97e;
  x022_say(-1,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0606041C) void f_0606041C(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x800);
  if ((iVar1 == 1) && (iVar1 = x002_flag_test(0x801), iVar1 == 0)) {
    (*(volatile u32 *)0x06023B04) = 0x97d;
    x022_say(-1,0x80);
  }
  else {
    x002_prefetch_exit(0xb);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
    f_06061AF4(0x315,0x6065108);
    f_06061B6C(0x315);
    x022_actor_set_speed(0x14,0x20000,0x10000);
    s1st_sound_cmd(0x20c);
    x022_actor_set_anim(0x14,2);
    x022_actor_walk_to(0x14,0x5520000,0x44e0000);
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xb;
  }
  x002_cutscene_end();
  return;
}

ORIG(0x06060510) void f_06060510(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x800);
  if ((iVar1 == 1) && (iVar1 = x002_flag_test(0x801), iVar1 == 0)) {
    (*(volatile u32 *)0x06023B04) = 0x97d;
    x022_say(-1,0x80);
  }
  else {
    x002_prefetch_exit(0xc);
    *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
    f_06061AF4(0x3c3,0x6065108);
    f_06061AF4(0x3c4,0x6065168);
    f_06061B6C(0x3c4);
    x022_actor_set_speed(0x14,0x20000,0x10000);
    s1st_sound_cmd(0x20c);
    x022_actor_set_anim(0x14,2);
    x022_actor_walk_to(0x14,0x53d0000,0x6010000);
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xc;
  }
  x002_cutscene_end();
  return;
}

ORIG(0x06060614) void f_06060614(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x800);
  if ((iVar1 == 1) && (iVar1 = x002_flag_test(0x801), iVar1 == 0)) {
    (*(volatile u32 *)0x06023B04) = 0x97d;
    x022_say(-1,0x80);
  }
  else {
    x002_prefetch_exit(0xf);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x9000;
    f_06061AF4(0x192,0x6065168);
    f_06061B6C(0x192);
    x022_actor_set_speed(0x14,0x20000,0x10000);
    s1st_sound_cmd(0x20c);
    x022_actor_set_anim(0x14,2);
    x022_actor_walk_to(0x14,0x4e50000,0xa90000);
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xf;
  }
  x002_cutscene_end();
  return;
}

ORIG(0x06060708) int f_06060708(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x802);
  if (iVar1 == 0) {
    x002_prefetch_exit(0x10);
    s1st_task_remove(FN(0x0605E078));
    x002_cutscene_begin();
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x1000;
    iVar1 = x022_actor_get(0x14);
    if (iVar1 != 0) {
      x022_actor_set_pos(0x15,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
    }
    iVar1 = x022_actor_get(0x14);
    if (iVar1 != 0) {
      x022_actor_set_pos(0x4a,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
    }
    x022_actor_set_speed(0x4a,0x40000,0x20000);
    x022_actor_set_speed(0x15,0x40000,0x20000);
    x022_actor_set_anim(0x14,2);
    x022_actor_walk_to(0x14,0x5500000,0x5f00000);
    x022_actor_set_anim(0x4a,2);
    x022_actor_walk_to(0x4a,0x5300000,0x5f00000);
    x022_actor_set_anim(0x15,2);
    x022_actor_walk_to(0x15,0x5500000,0x5b00000);
    x022_actor_wait_move(0x15);
    x022_actor_set_anim(0x15,1);
    x022_actor_set_anim(0x14,1);
    x022_actor_set_anim(0x4a,1);
    x022_camera_move(0x5500000,-1,0x5f00000,1);
    x022_actor_turn_to(0x14,-0x8000);
    x022_actor_turn_to(0x4a,-0x8000);
    x022_actor_turn_to(0x15,-0x8000);
    x022_wait(0xf);
    x022_actor_boing(0x15,1);
    x022_wait(0x14);
    x022_actor_turn_to(0x15,0);
    x022_wait(0x14);
    (*(volatile u32 *)0x06023B04) = 0x992;
    x022_say(0x15,0x80);
    x022_wait(10);
    x022_actor_turn_to(0x15,-0x8000);
    x022_actors_face_each_other(0x14,0x4a);
    x022_wait(0x14);
    x022_actor_turn_to(0x14,0x5000);
    x022_actor_turn_to(0x4a,-0x5000);
    x022_wait(0x1e);
    x022_actor_turn_to(0x14,-0x6000);
    x022_actor_turn_to(0x4a,0x6000);
    x022_wait(0x14);
    x022_actor_turn_to(0x14,-0x8000);
    x022_actor_turn_to(0x4a,-0x8000);
    x022_wait(0x1e);
    x022_actor_boing(0x4a,1);
    x022_wait(10);
    x022_say(0x4a,0x80);
    x022_wait(10);
    x022_actor_boing(0x14,1);
    x022_wait(10);
    x022_say(0x14,0x80);
    x022_wait(0x14);
    x022_actors_face_each_other(0x4a,0x15);
    x022_wait(0x1e);
    x022_actor_turn_to(0x4a,-0x8000);
    x022_actor_turn_to(0x15,-0x8000);
    x022_wait(0x2d);
    x022_actor_set_anim(0x15,4);
    x022_actor_wait_anim(0x15);
    x022_say(0x15,0x80);
    x022_wait(0xf);
    x022_actor_set_anim(0x4a,3);
    x022_actor_wait_anim(0x4a);
    x022_say(0x4a,0x80);
    x022_wait(10);
    x022_actors_face_each_other(0x14,0x4a);
    x022_wait(0x14);
    x022_actor_set_anim(0x14,3);
    x022_actor_set_anim(0x4a,3);
    x022_actor_wait_anim(0x4a);
    x022_wait(10);
    x022_actor_turn_to(0x15,0);
    x022_wait(0xf);
    x022_actor_set_anim(0x15,3);
    x022_actor_wait_anim(0x15);
    x022_wait(10);
    x022_say(0x15,0x80);
    x022_actor_turn_toward(0x14,0x15);
    x022_actor_turn_toward(0x4a,0x15);
    x022_wait(10);
    x022_actor_set_anim(0x14,3);
    x022_actor_set_anim(0x4a,3);
    x022_actor_set_anim(0x15,3);
    x022_actor_wait_anim(0x15);
    x022_actor_turn_to(0x14,0);
    x022_actor_turn_to(0x4a,0);
    x022_actor_turn_to(0x15,0);
    x022_wait(10);
    f_06061AF4(0x3c3,0x6065108);
    f_06061AF4(0x3c4,0x6065168);
    f_06061B6C(0x3c4);
    x022_actor_set_speed(0x14,0x40000,0x20000);
    x022_actor_set_anim(0x14,2);
    x022_actor_walk_to(0x14,0x5500000,0x6100000);
    x022_actor_wait_move(0x14);
    x022_actor_set_anim(0x14,1);
    x022_actor_set_pos(0x14,0x10000000,0x10000000);
    s1st_sound_cmd(0x20c);
    x022_actor_set_speed(0x4a,0x40000,0x20000);
    x022_actor_set_anim(0x4a,2);
    x022_actor_walk_to(0x4a,0x5300000,0x6100000);
    x022_actor_wait_move(0x4a);
    x022_actor_set_anim(0x4a,1);
    x022_actor_set_pos(0x4a,0x10000000,0x10000000);
    s1st_sound_cmd(0x20c);
    (*(volatile u32 *)0x06023AF4) = 0x3c;
    s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0x3c);
    x022_actor_set_speed(0x15,0x40000,0x20000);
    x022_actor_set_anim(0x15,2);
    x022_actor_walk_to(0x15,0x5500000,0x6100000);
    x022_actor_wait_move(0x15);
    x022_actor_set_anim(0x15,1);
    x022_actor_set_pos(0x15,0x10000000,0x10000000);
    s1st_sound_cmd(0x20c);
    s1st_fade_wait();
    x002_cutscene_end();
    iVar1 = x002_flag_set(0x802);
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0x10;
  }
  return iVar1;
}

ORIG(0x06060B24) int f_06060B24(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x801);
  if (iVar1 == 0) {
    iVar1 = ((s32 (*)())f_0605E180)();
  }
  return iVar1;
}

ORIG(0x06060B48) undefined4 f_06060B48(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x801);
  if (iVar1 == 0) {
    iVar1 = x002_flag_test(0x800);
    if (iVar1 != 0) {
      x022_cutscene_start(0x6063b3c);
      iVar1 = x022_actor_get(0x4b);
      *(undefined1 *)(iVar1 + 0x5c) = 0;
      x022_actor_set_pos(0x43,0x5700000,0x5b00000);
      x022_actor_set_pos(0x44,0x5100000,0x5b00000);
      x022_actor_run_script(0x3d,0x606369c);
      x022_actor_run_script(0x3e,0x606369c);
      x022_actor_run_script(0x3f,0x606369c);
      x022_actor_run_script(0x41,0x606369c);
      x022_actor_run_script(0x42,0x606369c);
      x022_actor_run_script(0x43,0x606369c);
      x022_actor_run_script(0x44,0x606369c);
      x022_actor_run_script(0x45,0x606369c);
      x022_actor_run_script(0x46,0x606369c);
      x022_actor_run_script(0x47,0x6063530);
      x022_actor_run_script(0x48,0x6063530);
      x022_actor_run_script(0x49,0x6063530);
      s1st_task_add(FN(0x0605E078),0x100);
      goto LAB_06060c74;
    }
    iVar1 = x022_actor_get(0x4b);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = x022_actor_get(0);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = x022_actor_get(1);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = x022_actor_get(2);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = x022_actor_get(3);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    /* (BANK_SYNC) entered by S1's cut: the meeting (cell 10's event, f_06060B24) at once; with a region word
     * set x008_field skips the arrival's fade-in, so the screen stays black into it */
    if (bank_cut_due(SYNC_CUT_S1_MEETING)) ((volatile u32 *)(*(volatile u32 *)0x0602A06C))[0] = 10;
  }
  else {
    x022_cutscene_start(0x6063cd4);
    x022_set_talk(0x606407c);
    iVar1 = x022_actor_get(0x4c);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
  }
  (*(volatile u16 *)0x060FFDA0) = 0x2024;
  s1st_E580(0x400);
  s1st_E590(0x42);
  f_0605E06C(0);
  s1st_set_sys_byte(-7,0);
  s1st_set_sys_byte(5,0);
  x003_undim();
LAB_06060c74:
  x002_cutscene_end();
  return 0;
}

