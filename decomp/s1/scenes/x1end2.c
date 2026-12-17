/* X1END2.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605F940 ((s32 (*)())FN(0x0605F940))
undefined4 f_0605E07C(int param_1);
undefined4 f_0605E09C(int param_1);
undefined4 f_0605E0D4(void);

ORIG(0x0605E07C) undefined4 f_0605E07C(int param_1)
{
  if ((int)0xff9fffff < *(int *)(param_1 + 0x10)) {
    *(dword *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) - 0x10000;
    return 0;
  }
  return 1;
}

ORIG(0x0605E09C) undefined4 f_0605E09C(int param_1)
{
  int iVar1;
  
  iVar1 = *(int *)(param_1 + 0x10) + 0xa000;
  *(int *)(param_1 + 0x10) = iVar1;
  if (iVar1 < (int)0xff7f0001) {
    return 1;
  }
  *(dword *)(param_1 + 0x10) = 0xff800000;
  return 0;
}

ORIG(0x0605E0D4) undefined4 f_0605E0D4(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_load_char_sprites(0x605fcd8,0x22d000);
  x022_cutscene_start(0x605fcf0);
  iVar1 = x022_camera_obj();
  *(undefined1 *)(iVar1 + 0x5d) = 0;
  x022_camera_set_speed(0x60000,0x30000);
  x022_camera_move(0x6a00000,0,0x4000000,0);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xd000;
  x022_camera_wait();
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(0x30);
  (*(volatile u32 *)0x06023B04) = 0x966;
  x022_camera_move(0x2500000,0xff800000,0x4500000,1);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x5000;
  x022_camera_wait();
  x022_wait(0x14);
  x022_camera_set_speed(0xb0000,0x58000);
  x022_actor_run_script(0x3e,0x605fba0);
  x022_say(9,0x80);
  x022_wait(0x14);
  x022_say(0x3e,0x80);
  x022_wait(10);
  s1st_sound_cmd(0x1f);
  x022_actor_set_anim(0x3e,2);
  x022_actor_walk_to(0x3e,0x1900000,0x4900000);
  x022_camera_move(0x1d00000,0xff800000,0x4700000,1);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xb000;
  x022_camera_wait();
  x022_actor_turn_to(9,-0x4000);
  x022_actor_turn_to(3,-0x4000);
  x022_actor_turn_to(7,-0x4000);
  x022_actor_turn_to(2,-0x4000);
  x022_actor_turn_to(1,-0x4000);
  x022_actor_turn_to(0x3d,-0x4000);
  x022_actor_turn_to(0,-0x4000);
  x022_wait(10);
  x022_actor_run_script(0x3e,0x605fbc4);
  x022_actor_set_anim(0x3e,2);
  x022_actor_walk_to(0x3e,0x1900000,0x4900000);
  x022_actor_wait_move(0x3e);
  x022_actor_set_anim(0x3e,1);
  x022_actor_run_script(0x3e,0x605fc78);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x5000;
  x022_actor_wait_script(0x3e);
  x022_actor_turn_toward(0,0x3e);
  x022_actor_turn_toward(1,0x3e);
  x022_actor_turn_toward(0x3d,0x3e);
  x022_actor_turn_toward(2,0x3e);
  x022_actor_turn_toward(7,0x3e);
  x022_actor_turn_toward(3,0x3e);
  x022_actor_turn_toward(9,0x3e);
  x022_wait(10);
  x022_say(9,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x3e,9);
  x022_wait(10);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_actor_set_anim(0x3e,1);
  x022_say(0x3e,0x80);
  x022_wait(10);
  x022_actor_set_anim(1,3);
  x022_actor_wait_anim(1);
  x022_say(1,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x3e,1);
  x022_wait(10);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_actor_set_anim(0x3e,1);
  x022_actor_turn_toward(0,0x3d);
  x022_wait(10);
  x022_say(0,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_turn_toward(1,0x3d);
  x022_wait(10);
  x022_say(1,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_boing(7,1);
  x022_wait(10);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_actor_turn_to(7,0);
  x022_wait(10);
  x022_say(7,0x80);
  x022_wait(10);
  x022_actor_boing(2,2);
  x022_wait(10);
  x022_actor_turn_toward(2,7);
  x022_wait(10);
  x022_say(2,0x80);
  x022_wait(10);
  x022_actor_turn_toward(3,7);
  x022_actor_turn_toward(1,7);
  x022_actor_turn_toward(0x3e,7);
  x022_actor_turn_toward(0,7);
  x022_actor_turn_toward(0x3d,7);
  x022_actor_turn_toward(9,7);
  x022_wait(10);
  x022_actor_boing(3,1);
  x022_wait(10);
  x022_say(3,0x80);
  x022_wait(10);
  x022_actor_turn_toward(7,3);
  x022_wait(10);
  x022_say(7,0x80);
  x022_wait(10);
  x022_actor_turn_toward(1,0x3d);
  x022_wait(10);
  x022_say(1,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0,0x3d);
  x022_actor_turn_toward(1,0x3d);
  x022_actor_turn_toward(2,0x3d);
  x022_actor_turn_toward(7,0x3d);
  x022_actor_turn_toward(3,0x3d);
  x022_actor_turn_toward(0x3e,0x3d);
  x022_actor_turn_toward(9,0x3d);
  x022_wait(10);
  x022_actor_turn_toward(0x3d,0);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0,1);
  x022_actor_turn_toward(1,0);
  x022_wait(10);
  x022_actor_turn_toward(0x3d,0x3e);
  x022_wait(10);
  x022_actor_turn_toward(0,0x3e);
  x022_actor_turn_toward(1,0x3e);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_boing(0x3e,2);
  x022_wait(0xf);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_actor_set_anim(0x3e,1);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_boing(0,1);
  x022_wait(10);
  x022_say(0,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x3d,0);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_set_anim(1,3);
  x022_actor_wait_anim(1);
  x022_say(1,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_actor_turn_toward(0x3d,0x3e);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_turn_toward(2,0x3e);
  x022_actor_turn_toward(7,0x3e);
  x022_actor_turn_toward(3,0x3e);
  x022_actor_turn_toward(9,0x3e);
  x022_wait(10);
  x022_actor_boing(0x3e,1);
  x022_wait(10);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_actor_set_anim(0x3e,1);
  x022_actor_set_anim(0x3d,3);
  x022_actor_set_anim(0,3);
  x022_actor_set_anim(1,3);
  x022_actor_set_anim(2,3);
  x022_actor_set_anim(3,3);
  x022_actor_set_anim(7,3);
  x022_actor_set_anim(9,3);
  x022_actor_wait_anim(9);
  x022_actor_boing(9,1);
  x022_wait(10);
  x022_say(9,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x3e,9);
  x022_wait(10);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_actor_set_anim(0x3e,1);
  x022_say(0x3e,0x80);
  x022_wait(10);
  x022_camera_follow(0x3e,1);
  x022_actor_run_script(0x3e,0x605fba0);
  x022_actor_wait_script(0x3e);
  x022_actor_run_script(0x3e,0x605fbc4);
  x022_actor_set_anim(0x3e,2);
  x022_actor_walk_to(0x3e,0x1300000,0x4100000);
  x022_actor_turn_to(0,-0x7000);
  x022_actor_turn_to(1,-0x7000);
  x022_actor_turn_to(0x3d,-0x7000);
  x022_actor_turn_to(7,-0x7000);
  x022_actor_turn_to(2,-0x7000);
  x022_actor_turn_to(3,-0x7000);
  x022_actor_turn_to(9,-0x7000);
  x022_wait(0x14);
  x022_actor_turn_to(0x3e,0x1000);
  x022_wait(10);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x1000;
  x022_camera_wait();
  x022_say(0x3e,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_actor_set_anim(0x3e,1);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x9000;
  x022_wait(0x20);
  x022_actor_set_anim(0x3e,2);
  x022_actor_walk_to(0x3e,0xd00000,0x2900000);
  x022_wait(0x30);
  x022_camera_follow(0,1);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
  x022_camera_wait();
  x022_wait(0x14);
  x022_actor_turn_toward(1,0);
  x022_wait(10);
  x022_say(1,0x80);
  x022_wait(10);
  x022_actor_turn_toward(2,0);
  x022_actor_turn_toward(7,0);
  x022_actor_turn_toward(3,0);
  x022_actor_turn_toward(9,0);
  x022_actor_turn_toward(0,0x3d);
  x022_actor_turn_toward(0x3d,0);
  x022_wait(10);
  x022_actor_set_anim(0,3);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_actor_turn_to(0,0);
  x022_actor_turn_to(0x3d,0);
  x022_actor_turn_to(1,0);
  x022_actor_turn_to(2,0);
  x022_actor_turn_to(3,0);
  x022_actor_turn_to(7,0);
  x022_actor_turn_to(9,0);
  x022_wait(0x14);
  x022_camera_set_speed(0x80000,0x40000);
  x022_camera_move(0x1100000,0xff800000,0x5100000,1);
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  x022_wait(10);
  s1st_sound_cmd(0xf0);
  x002_flag_set(0x11a);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_flag_set(0x113);
  x002_flag_set(0x10f);
  /* (16 Dec 2026, sycl) the Synchronology's chapters (the owner's 15 Dec order; SYC2 "B)": "Left out entirely: heal and save
   * only at the new chapter ends (their flags still set)"): S1's chapter 2 end, inside the Synchronology's chapter 3, shows
   * nothing (no summary, card or jingle, so no flag 0x119: no heal, no save offer); its flags are set as before. Its summary
   * shows at chapter 3's end (sync_chapters.h) */
  if (!bank_sync_on()) {
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x003_msg_window(0x97f,0xa0,100,0x101);
  x003_msg_window(0x980,0xa0,100,0x101);
  x003_msg_window(0x981,0xa0,100,0x101);
  x022_wait(10);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  }
  x002_flag_clear(0x113);
  x002_flag_clear(0x10f);
  if (!bank_sync_on()) f_0605F940(2,1);
  x002_cutscene_end();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  return 0;
}


/* tasks drawing one of the file's VDP1 command lists, each with its own list (the title card's stile and "End"
 * mark: lib_town3.c's sc_card_task adds them), so the scene's own code rather than a library block */

ORIG(0x0605F8BC) void sc_card_stile_draw(void)
{
    s1st_05544(0x06060710, MEM32(0x06023A18) + 0xA0000);
}

ORIG(0x0605F8E4) void sc_card_end_draw(void)
{
    s1st_05544(0x06060730, MEM32(0x06023A18) + 0xA0000);
}
