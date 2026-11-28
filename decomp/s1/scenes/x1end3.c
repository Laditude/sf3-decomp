/* X1END3.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605E5B8 ((s32 (*)())FN(0x0605E5B8))
undefined4 f_0605E088(void);
void f_0605E0B0(void);

/* (BANK_SYNC, 27 Nov 2026: the waterfall, transitions_flow_2026-11-22 14-17) S1 back here after S2's part D (switch
 * SYNC_CUT_S2_PARTD done, the next not): the chapter end alone (f_0605E5B8) */
#define SYNC_S1_TAIL    bank_cut_next(SYNC_CUT_S2_PARTD + 1)
/* (BANK_SYNC) the cut before the chapter end armed: switch SYNC_CUT_S1_CHAPTER not done, armed from the waterfall's first
 * switch on (28 Nov 2026; the user, round 48 WF2 "B) for now": a battle B15 won before its ambush, the fallback, also
 * plays S1's chapter end after Medion's scene, one save, as Medion) */
#define SYNC_S1_CUT     bank_cut_armed(SYNC_CUT_S1_CHAPTER, SYNC_ARM_S1_CHAPTER)

ORIG(0x0605E088) undefined4 f_0605E088(void)
{
  if (!SYNC_S1_TAIL) f_0605E0B0();
  f_0605E5B8();
  /* (BANK_SYNC) the cut before the chapter end made its own move (to 255, held at 97.1) */
  if (SYNC_S1_CUT) return 0;
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  return 0;
}

ORIG(0x0605E0B0) void f_0605E0B0(void)
{
  undefined2 *puVar1;
  
  x002_cutscene_begin();
  x022_load_char_sprites(0x6060a2c,0x2d0000);
  x022_load_char_sprites(0x6060a3a,0x278000);
  s1st_load_wait();
  x022_cutscene_start(0x6060a40);
  (*(volatile u32 *)0x06023B04) = 0x9c0;
  x022_actor_set_pos(0,0x3c00000,0x2a00000);
  x022_actor_turn_to(0,-0x4000);
  x022_camera_follow(0x3f,0);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x2000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  x022_camera_yaw_to(0xffd30000,0x5a);
  x022_wait(0x5a);
  x022_actor_set_anim(1,3);
  x022_actor_wait_anim(1);
  x022_say(1,0x80);
  x022_say(0x15,0x80);
  x022_actor_turn_toward(0x15,0x14);
  x022_wait(0x1e);
  x022_actor_boing(0x14,2);
  x022_say(0x14,0x80);
  x022_actor_turn_toward(0x14,0x18);
  x022_wait(0x1e);
  x022_actor_boing(0x18,2);
  x022_actor_set_anim(0x18,2);
  x022_actor_walk_to(0x18,0x3300000,0x2700000);
  x022_actor_wait_move(0x18);
  x022_actor_set_anim(0x18,1);
  x022_actor_boing(0x16,2);
  x022_say(0x16,0x80);
  x022_actor_turn_toward(0x18,0x16);
  x022_camera_follow(0x16,1);
  x022_wait(0x1e);
  x022_actor_turn_toward(0x16,0x17);
  x022_actor_boing(0x17,2);
  x022_say(0x17,0x80);
  x022_say(9,0x80);
  x022_actor_boing(0x18,2);
  x022_actor_turn_toward(0x18,9);
  x022_say(0x18,0x80);
  x022_camera_follow(0x3f,1);
  x022_camera_yaw_to(0x2d0000,0x3c);
  x022_wait(0x3c);
  x022_actor_set_speed(9,0x80000,0x10000);
  x022_actor_set_anim(9,2);
  x022_actor_walk_to(9,0x3c00000,0x2700000);
  x022_actor_wait_move(9);
  x022_actor_set_anim(9,1);
  x022_wait(0x1e);
  x022_say(9,0x80);
  x022_actor_turn_toward(0,9);
  x022_actor_set_anim(0,3);
  x022_actor_wait_anim(0);
  x022_say(0,0x80);
  x022_camera_yaw_to(0xffd30000,0x1e);
  x022_wait(0x1e);
  x022_actor_boing(0x14,2);
  x022_say(0x14,0x80);
  x022_actor_set_anim(0x14,3);
  x022_actor_set_anim(0x15,3);
  x022_actor_wait_anim(0x15);
  x022_wait(0x1e);
  x022_actor_set_anim(0,3);
  x022_actor_set_anim(1,3);
  x022_actor_wait_anim(1);
  x022_wait(0x1e);
  x022_actor_boing(0x3d,2);
  x022_say(0x3d,0x80);
  x022_actor_set_anim(0x14,3);
  x022_actor_set_anim(0x15,3);
  x022_actor_wait_anim(0x15);
  x022_wait(0x1e);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actors_face_each_other(0x14,0x15);
  x022_wait(0x1e);
  x022_actor_boing(0x3e,2);
  x022_say(0x3e,0x80);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actors_face_each_other(0x14,0x3e);
  x022_wait(0x1e);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_boing(0x3e,2);
  x022_actors_face_each_other(0x14,0x3e);
  x022_wait(0xf);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_wait(0xf);
  x022_actor_turn_toward(0x3e,0x3d);
  x022_say(0x3e,0x80);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_wait(0xf);
  x022_actors_face_each_other(0x14,0x3e);
  x022_actor_set_anim(0,3);
  x022_actor_set_anim(1,3);
  x022_actor_wait_anim(1);
  x022_wait(0xf);
  x022_actors_face_each_other(0x14,0x15);
  x022_actor_set_anim(0x14,3);
  x022_actor_set_anim(0x15,3);
  x022_actor_wait_anim(0x15);
  x022_wait(0xf);
  x022_actor_boing(0x3d,2);
  x022_wait(0xf);
  x022_actor_turn_toward(0x3d,10);
  x022_camera_yaw_to(0x2d0000,0x1e);
  x022_wait(0x1e);
  x022_say(0x3d,0x80);
  x022_actor_turn_toward(10,0x3d);
  x022_actor_boing(10,2);
  x022_wait(0xf);
  x022_actor_turn_toward(10,0x14);
  x022_actor_boing(10,2);
  x022_say(10,0x80);
  x022_camera_yaw_to(0xffd30000,0x1e);
  x022_wait(0x1e);
  x022_actor_boing(0x14,2);
  x022_say(0x14,0x80);
  x022_actor_boing(0,2);
  x022_actor_turn_toward(0,0x14);
  x022_say(0,0x80);
  x022_actor_turn_toward(0x15,0x14);
  x022_actor_boing(0x15,2);
  x022_wait(0xf);
  x022_actor_turn_to(0x15,-0x8000);
  x022_say(0x15,0x80);
  x022_actor_turn_toward(0,0x14);
  x022_actor_turn_toward(1,0x14);
  x022_actor_turn_toward(0x3d,0x14);
  x022_actor_turn_toward(0x14,0);
  x022_actor_turn_toward(0x15,0);
  x022_actor_set_anim(0,3);
  x022_actor_set_anim(1,3);
  x022_actor_set_anim(0x3d,3);
  x022_actor_set_anim(0x14,3);
  x022_actor_set_anim(0x15,3);
  x022_actor_wait_anim(0x15);
  x022_wait(0x1e);
  x022_actor_run_script_tgt(0x18,0x10014,0x6060d24);
  x022_actor_set_anim(0x15,2);
  x022_actor_walk_to(0x15,0x900000,0x2b00000);
  x022_wait(0xf);
  x022_actor_set_anim(0x3e,2);
  x022_actor_walk_to(0x3e,0x900000,0x2b00000);
  x022_wait(0xf);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x900000,0x2b00000);
  x022_wait(0x3c);
  s1st_sound_cmd(0xf0);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_flag_clear(0x10d);
  x002_cutscene_end();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605FA08 ((s32 (*)())FN(0x0605FA08))
#undef f_0605E5B8
void f_0605E5B8(void);

ORIG(0x0605E5B8) void f_0605E5B8(void)
{
  int tail;
  x002_cutscene_begin();
  /* (BANK_SYNC, 27 Nov 2026) S1 back after S2's part D: the chapter end alone, from the music's fade (the screen black from
   * X002's scene load), no actors (f_0605E0B0, passed over, loads their sprites) */
  tail = SYNC_S1_TAIL;
  if (tail) goto chapter_end;
  x022_cutscene_start(0x6060b60);
  x022_actor_set_pos(0,0x4700000,0x2300000);
  x022_actor_turn_to(0,0x4000);
  x022_camera_move(0x4900000,-1,0x2300000,0);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xf000;
  s1st_sound_cmd(0xf);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  (*(volatile u32 *)0x06023B04) = 0x9d5;
  x022_actor_boing(0,2);
  x022_actor_turn_to(0,-0x8000);
  x022_say(0,0x80);
  x022_actor_turn_toward(1,0);
  x022_wait(0xf);
  x022_actor_turn_toward(1,0x3d);
  x022_wait(0xf);
  x022_actor_turn_toward(0x3d,1);
  x022_wait(0xf);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_wait(0xf);
  x022_actor_turn_toward(1,0);
  x022_actor_turn_toward(0x3d,0);
  x022_say(0x3d,0x80);
  x022_actor_turn_toward(9,0);
  x022_actor_turn_toward(10,0);
  x022_actor_boing(0,2);
  x022_wait(0xf);
  x022_actor_boing(0x3d,2);
  x022_say(0x3d,0x80);
  x022_actor_turn_toward(0,0x3d);
  x022_say(0,0x80);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_wait(0xf);
  x022_actor_turn_toward(0,1);
  x022_wait(0xf);
  x022_actor_set_anim(1,4);
  x022_actor_wait_anim(1);
  x022_say(1,0x80);
  x022_actor_turn_toward(0,0x3d);
  x022_wait(0xf);
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x4d00000,0x2100000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d,1);
  x022_say(0x3d,0x80);
  x022_actor_turn_toward(0x3d,0);
  x022_wait(0xf);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_set_anim(0,3);
  x022_actor_wait_anim(0);
  x022_wait(0xf);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_set_anim(1,3);
  x022_actor_wait_anim(1);
  x022_say(1,0x80);
  x022_actor_boing(9,2);
  x022_say(9,0x80);
  x022_actor_turn_toward(0,9);
  x022_actor_turn_toward(1,9);
  x022_actor_turn_toward(0x3d,9);
  x022_wait(0xf);
  x022_actor_set_anim(0,3);
  x022_actor_set_anim(1,3);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_actor_run_script(9,0x6060950);
  x022_wait(0xf);
  x022_actor_run_script(0,0x606096c);
  x022_wait(0xf);
  x022_actor_run_script(1,0x6060988);
  x022_wait(0xf);
  x022_actor_run_script(0x3d,0x60609a4);
  x022_wait(0xf);
  x022_camera_move(0x4900000,-1,0x2900000,1);
  x022_wait(0xf);
  x022_actor_run_script(10,0x60609c0);
  x022_actor_wait_script(10);
  x022_wait(0xf);
  x022_actor_turn_to(10,-0x4000);
  x022_wait(0x1e);
  x022_actor_run_script(10,0x60609c0);
  x022_actor_wait_script(10);
  x022_wait(0xf);
  x022_actor_turn_to(10,-0x4000);
  x022_wait(0x1e);
  x022_say(10,0x80);
  x022_actor_boing(10,2);
  x022_actor_set_anim(10,2);
  x022_actor_walk_to(10,0x5500000,0x2b00000);
  x022_wait(0x2d);
chapter_end:
  s1st_sound_cmd(0xf0);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  /* (BANK_SYNC, 27 Nov 2026: the waterfall, transitions_flow_2026-11-22 14-17; the user 20 Nov: "Once Synbios' scene blacks
   * out, then Medion's post-battle scene plays, then Synbios chapter end plays, then Medion's") Synbios's side stops at this
   * blackout after Kahn's 0x8AB (C 0x9E0), before S1's chapter end: the switch's move (S1 comes back to this scene,
   * BANK_TR_HOLD, for the chapter end after S2's part D); the scene's saved writes are all before it. (28 Nov 2026) In the
   * fallback too (SYNC_S1_CUT): S2 then plays scene 102 and battle B10 whole from its resume point, part D to its cut */
  if (SYNC_S1_CUT) {
    bank_cut_move(255, 1);
    x002_cutscene_end();
    return;
  }
  x002_flag_set(0x113);
  x002_flag_set(0x10f);
  s1st_sound_cmd(0xfb);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  (*(volatile u32 *)0x06023B04) = 0x9e1;
  x003_msg_window(0x9e1,0xa0,100,0x101);
  x003_msg_window(0x9e2,0xa0,100,0x101);
  x003_msg_window(0x9e3,0xa0,100,0x101);
  f_0605FA08(3,1);
  /* (BANK_SYNC) S1's chapter end in the waterfall: the heal its flag 0x119 asks of X002's next scene load (every member at
   * 1 HP and without poison, then X002 export 65: all restored, the fallen too) made here, and no save offer (the user 20
   * Nov: "the heal affects both, the save appears from Medion's perspective only": S2's chapter end offers it) */
  if (tail) {
    s16 ids[64];
    s32 n, i;
    u8 *r;
    x002_flag_clear(0x119);
    n = x002_force_list(0, ids);
    for (i = 0; i < n; i++) {
      r = (u8 *)x002_get_unit_record(ids[i]);
      *(s16 *)(r + 0x82) = 1;
      r[0xa3] = 0;
    }
    x002_force_heal(-1);
  }
  x002_flag_clear(0x113);
  x002_flag_clear(0x10f);
  x002_cutscene_end();
  return;
}


/* tasks drawing one of the file's VDP1 command lists, each with its own list (the title card's stile and "End"
 * mark: lib_town3.c's sc_card_task adds them), so the scene's own code rather than a library block */

ORIG(0x0605F984) void sc_card_stile_draw(void)
{
    s1st_05544(0x060616CC, MEM32(0x06023A18) + 0xA0000);
}

ORIG(0x0605F9AC) void sc_card_end_draw(void)
{
    s1st_05544(0x060616EC, MEM32(0x06023A18) + 0xA0000);
}
