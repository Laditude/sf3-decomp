/* X1FED45.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define f_0605E318 ((s32 (*)())FN(0x0605E318))
#define f_06061FD4 ((s32 (*)())FN(0x06061FD4))
#define f_0606206C ((s32 (*)())FN(0x0606206C))
#define f_0606219C ((s32 (*)())FN(0x0606219C))
undefined4 f_0605E5C4(void);
void f_0605E610(void);
void f_0605FDE8(void);

ORIG(0x0605E5C4) undefined4 f_0605E5C4(void)
{
  int iVar1;
  
  if ((*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 1) && (iVar1 = x002_flag_test(0x809), iVar1 == 0)) {
    f_0605E610();
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 2) {
    f_0605FDE8();
  }
  return 0;
}

ORIG(0x0605E610) void f_0605E610(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  x002_prefetch_exit(1);
  x002_cutscene_begin();
  bank_s2_file_load_wait(0x480,0x210000);
  x005_sprite_register_sheet(0x210000);
  x022_cutscene_start(0x6063eb0);
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x4400;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  x022_camera_move(0x9e10000,-1,0x32f0000,0);
  *(dword *)((*(s16 *volatile *)0x0603CA80) + 2) = 0xfdee0000;
  *(*(u32 *volatile *)0x0603CA2C) = 0xfdee0000;
  f_0606219C(0xa9,0x10000000,0x10000000);
  f_0606219C(0xb5,0x10000000,0x10000000);
  f_0606219C(0xb4,0x10000000,0x10000000);
  f_0606219C(0xb3,0x10000000,0x10000000);
  f_0606219C(0xb2,0x10000000,0x10000000);
  f_0606219C(0xaa,0x10000000,0x10000000);
  f_0606219C(0xab,0x10000000,0x10000000);
  f_0606219C(0xac,0x10000000,0x10000000);
  f_0606219C(0xad,0x10000000,0x10000000);
  f_0606219C(0xb0,0x10000000,0x10000000);
  f_0606219C(0xb1,0x10000000,0x10000000);
  f_0606219C(0xaf,0x10000000,0x10000000);
  f_0606219C(0xae,0x10000000,0x10000000);
  x022_wait(10);
  x022_camera_move(0x5f90000,-1,0x32f0000,0);
  (*(volatile u32 *)0x06023AF4) = 0xa0;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),0xa0);
  x022_actor_set_speed(0x14,0x30000,0x10000);
  x022_actor_run_script(0x14,0x60640f0);
  x022_actor_wait_script(0x14);
  x022_actor_turn_to(0x14,-0x2000);
  x022_wait(0x14);
  iVar2 = x022_actor_get(0x14);
  if (iVar2 != 0) {
    x022_actor_set_pos(0x3d,*(int *)(iVar2 + 0xc),*(int *)(iVar2 + 0x14));
  }
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x5910000,0x37d0000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d,1);
  x022_actor_run_script_arg(0x3d,-0x2000,0x606357c);
  iVar2 = x022_actor_get(0x14);
  if (iVar2 != 0) {
    x022_actor_set_pos(0x15,*(int *)(iVar2 + 0xc),*(int *)(iVar2 + 0x14));
  }
  x022_actor_set_anim(0x15,2);
  x022_actor_walk_to(0x15,0x5510000,0x33d0000);
  x022_actor_wait_move(0x15);
  x022_actor_set_anim(0x15,1);
  x022_actor_run_script_arg(0x15,-0x2000,0x606357c);
  iVar2 = x022_actor_get(0x14);
  if (iVar2 != 0) {
    x022_actor_set_pos(0x16,*(int *)(iVar2 + 0xc),*(int *)(iVar2 + 0x14));
  }
  x022_actor_set_anim(0x16,2);
  x022_actor_walk_to(0x16,0x5710000,0x33d0000);
  x022_actor_wait_move(0x16);
  x022_actor_set_anim(0x16,1);
  x022_actor_run_script_arg(0x16,-0x2000,0x606357c);
  iVar2 = x022_actor_get(0x14);
  if (iVar2 != 0) {
    x022_actor_set_pos(0x17,*(int *)(iVar2 + 0xc),*(int *)(iVar2 + 0x14));
  }
  x022_actor_set_anim(0x17,2);
  x022_actor_walk_to(0x17,0x5910000,0x35d0000);
  x022_actor_wait_move(0x17);
  x022_actor_set_anim(0x17,1);
  x022_actor_turn_to(0x17,-0x2000);
  x022_wait(0x1e);
  x022_actor_run_script(0x3d,0x606325c);
  x022_actor_run_script(0x15,0x606325c);
  x022_actor_run_script(0x16,0x606325c);
  x022_actor_turn_to(0x14,0x1000);
  x022_actor_run_script_arg(0x3d,0x1000,0x606357c);
  x022_actor_turn_to(0x15,0x1000);
  x022_actor_turn_to(0x16,0x1000);
  x022_actor_turn_to(0x17,0);
  x022_actor_run_script(0x3d,0x606325c);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  *(dword *)((*(s16 *volatile *)0x0603CA80) + 2) = 0xfe000000;
  puVar1[10] = 0x1000;
  puVar1[1] = 0x2000;
  x022_camera_move(0x5cb0000,-1,0x4490000,1);
  x022_camera_wait();
  x022_wait(0x1e);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[10] = 0x2000;
  puVar1[1] = 0x6000;
  x022_camera_follow(0x14,1);
  x022_camera_wait();
  x022_wait(0x3c);
  x022_actor_set_anim(0x14,3);
  x022_actor_set_anim(0x3d,3);
  x022_wait(3);
  x022_actor_set_anim(0x15,3);
  x022_wait(5);
  x022_actor_set_anim(0x16,3);
  x022_wait(10);
  x022_actor_set_anim(0x17,3);
  x022_actor_wait_anim(0x17);
  x022_wait(0x1e);
  x022_actor_turn_to(0x14,-0x3000);
  x022_actor_run_script_arg(0x3d,-0x3000,0x606357c);
  x022_actor_run_script_arg(0x15,-0x3000,0x606357c);
  x022_actor_turn_to(0x16,-0x3000);
  x022_actor_turn_to(0x17,-0x3000);
  x022_actor_run_script(0x3d,0x606325c);
  x022_actor_run_script(0x15,0x606325c);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[10] = 0x5555;
  puVar1[1] = 0xe000;
  x022_camera_move(0x4ab0000,-1,0x3840000,1);
  x022_camera_wait();
  (*(volatile u32 *)0x06023B04) = 0x990;
  x022_say(0x16,0x80);
  x022_say(0x3d,0x80);
  x022_wait(0x14);
  x022_camera_set_speed(0x80000,0x40000);
  x022_camera_move(0x4fb0000,-1,0x36b0000,1);
  x022_say(0x14,0x80);
  x022_actor_set_pos(0x3f,0x30d0000,0x3910000);
  x022_actor_set_pos(0x40,0x2ed0000,0x3b10000);
  x022_actor_set_pos(0x41,0x2ed0000,0x3910000);
  x022_actor_set_pos(0x42,0x2cd0000,0x3b10000);
  x022_actor_set_pos(0x43,0x2cd0000,0x3910000);
  x022_actor_set_speed(0x3f,0x40000,0x20000);
  x022_actor_set_speed(0x40,0x30000,0x10000);
  x022_actor_set_speed(0x41,0x30000,0x10000);
  x022_actor_set_speed(0x42,0x20000,0x10000);
  x022_actor_set_speed(0x43,0x20000,0x10000);
  x022_camera_set_speed(0x400000,0x200000);
  (*(s16 *volatile *)0x0603CA80)[1] = 0xf000;
  x022_camera_move(0x36d0000,-1,0x3910000,1);
  x022_actor_set_anim(0x3f,2);
  x022_actor_walk_to(0x3f,0x38d0000,0x3910000);
  x022_wait(5);
  x022_actor_set_anim(0x40,2);
  x022_actor_walk_to(0x40,0x36d0000,0x3b10000);
  x022_actor_set_anim(0x41,2);
  x022_actor_walk_to(0x41,0x36d0000,0x3910000);
  x022_wait(5);
  x022_actor_set_anim(0x42,2);
  x022_actor_walk_to(0x42,0x34d0000,0x3b10000);
  x022_actor_set_anim(0x43,2);
  x022_actor_walk_to(0x43,0x34d0000,0x3910000);
  x022_actor_wait_move(0x43);
  x022_actor_set_anim(0x43,1);
  x022_actor_set_anim(0x3f,1);
  x022_actor_set_anim(0x40,1);
  x022_actor_set_anim(0x41,1);
  x022_actor_set_anim(0x42,1);
  x022_say(0x17,0x80);
  x022_wait(0x1e);
  x022_actor_balloon(0x3f,0);
  x022_actor_balloon(0x43,0);
  x022_actor_balloon(0x42,0);
  x022_actor_balloon(0x40,0);
  x022_actor_balloon(0x41,0);
  x022_wait(10);
  x022_actor_hop(0x3f,1);
  x022_actor_turn_to(0x3f,-0x8000);
  x022_actor_hop(0x43,1);
  x022_actor_run_script_arg(0x43,-0x8000,0x606357c);
  x022_actor_hop(0x42,1);
  x022_actor_turn_to(0x42,-0x8000);
  x022_actor_hop(0x40,1);
  x022_actor_turn_to(0x40,-0x8000);
  x022_actor_hop(0x41,1);
  x022_actor_turn_to(0x41,-0x8000);
  x022_actor_run_script(0x43,0x606325c);
  x022_actor_set_pos(0x44,0x36e0000,0x20e0000);
  x022_actor_set_pos(0x45,0x34e0000,0x1ee0000);
  x022_actor_set_pos(0x46,0x38e0000,0x1ee0000);
  x022_actor_set_speed(0x44,0x20000,0x10000);
  x022_actor_set_speed(0x45,0x20000,0x10000);
  x022_actor_set_speed(0x46,0x20000,0x10000);
  x022_camera_set_speed(0x80000,0x40000);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x9000;
  x022_camera_move(0x3700000,-1,0x34d0000,1);
  x022_actor_set_anim(0x44,2);
  x022_actor_walk_to(0x44,0x36e0000,0x2cb0000);
  x022_actor_set_anim(0x45,2);
  x022_actor_walk_to(0x45,0x34e0000,0x2ab0000);
  x022_actor_set_anim(0x46,2);
  x022_actor_walk_to(0x46,0x38e0000,0x2ab0000);
  x022_actor_wait_move(0x46);
  x022_wait(0x1e);
  x022_actor_set_anim(0x44,1);
  x022_actor_set_anim(0x45,1);
  x022_actor_set_anim(0x46,1);
  x022_wait(0x14);
  x022_say(0x3d,0x80);
  x022_wait(0x14);
  x022_actor_set_anim(0x3f,4);
  x022_actor_wait_anim(0x3f);
  x022_wait(0x28);
  x022_actor_hop(0x44,1);
  x022_wait(0x14);
  x022_actor_balloon(0x41,0);
  x022_actor_balloon(0x42,0);
  x022_actor_balloon(0x43,0);
  x022_actor_balloon(0x40,0);
  x022_actor_balloon(0x3f,0);
  x022_actor_set_pos(0x47,0x3ae0000,0x4300000);
  x022_actor_set_pos(0x48,0x38e0000,0x4500000);
  x022_actor_set_pos(0x49,0x3ae0000,0x4500000);
  x022_actor_set_pos(0x4a,0x3ce0000,0x4500000);
  x022_wait(10);
  x022_actor_turn_to(0x47,-0x8000);
  x022_actor_run_script_arg(0x48,-0x8000,0x606357c);
  x022_actor_run_script_arg(0x49,-0x8000,0x606357c);
  x022_actor_turn_to(0x4a,-0x8000);
  x022_actor_run_script(0x48,0x606325c);
  x022_actor_run_script(0x49,0x606325c);
  x022_actor_hop(0x41,1);
  x022_actor_turn_to(0x41,0);
  x022_actor_hop(0x42,1);
  x022_actor_turn_to(0x42,0);
  x022_actor_hop(0x43,1);
  x022_actor_run_script_arg(0x43,0,0x606357c);
  x022_actor_hop(0x40,1);
  x022_actor_run_script_arg(0x40,0,0x606357c);
  x022_actor_hop(0x3f,1);
  x022_actor_turn_to(0x3f,0);
  x022_actor_run_script(0x43,0x606325c);
  x022_actor_run_script(0x40,0x606325c);
  (*(s16 *volatile *)0x0603CA80)[1] = 0xf000;
  x022_camera_move(0x3c60000,-1,0x39c0000,1);
  x022_camera_wait();
  x022_wait(0x1e);
  x022_say(0x15,0x80);
  x022_wait(0x14);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x9000;
  x022_camera_move(0x3700000,-1,0x34d0000,1);
  x022_camera_wait();
  x022_wait(0x1e);
  x022_actor_set_speed(0x44,0x40000,0x20000);
  iVar2 = x022_actor_get(0x44);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x44,2);
  x022_actor_walk_to(0x44,0x36e0000,0x2db0000);
  x022_actor_wait_move(0x44);
  x022_actor_set_anim(0x44,1);
  x022_wait(1);
  iVar2 = x022_actor_get(0x44);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  x022_actor_boing(0x44,2);
  x022_wait(10);
  x022_actor_run_script_arg(0x3f,-0x8000,0x606357c);
  x022_actor_run_script_arg(0x40,-0x8000,0x606357c);
  x022_actor_run_script_arg(0x43,-0x8000,0x606357c);
  x022_actor_run_script_arg(0x42,-0x8000,0x606357c);
  x022_actor_turn_to(0x41,-0x8000);
  x022_wait(0x14);
  x022_actor_run_script(0x3f,0x606325c);
  x022_actor_run_script(0x40,0x606325c);
  x022_actor_run_script(0x43,0x606325c);
  x022_actor_run_script(0x42,0x606325c);
  x022_actor_balloon(0x3f,8);
  x022_actor_balloon(0x40,8);
  x022_actor_balloon(0x41,8);
  x022_actor_balloon(0x42,8);
  x022_actor_balloon(0x43,8);
  x022_wait(0x32);
  iVar2 = x022_actor_get(0x44);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x44,2);
  x022_actor_walk_to(0x44,0x36e0000,0x2cb0000);
  x022_actor_wait_move(0x44);
  x022_actor_set_anim(0x44,1);
  x022_wait(1);
  iVar2 = x022_actor_get(0x44);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  x022_wait(10);
  (*(s16 *volatile *)0x0603CA80)[1] = 0xf000;
  x022_camera_move(0x3c60000,-1,0x39c0000,1);
  x022_camera_wait();
  x022_wait(0x1e);
  x022_actor_set_speed(0x47,0x40000,0x20000);
  iVar2 = x022_actor_get(0x47);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x47,2);
  x022_actor_walk_to(0x47,0x3ae0000,0x4200000);
  x022_actor_wait_move(0x47);
  x022_actor_set_anim(0x47,1);
  x022_wait(1);
  iVar2 = x022_actor_get(0x47);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  x022_actor_boing(0x47,2);
  x022_wait(10);
  x022_actor_run_script_arg(0x3f,0,0x606357c);
  x022_actor_run_script_arg(0x40,0,0x606357c);
  x022_actor_run_script_arg(0x43,0,0x606357c);
  x022_actor_run_script_arg(0x42,0,0x606357c);
  x022_actor_turn_to(0x41,0);
  x022_wait(0x14);
  x022_actor_run_script(0x3f,0x606325c);
  x022_actor_run_script(0x40,0x606325c);
  x022_actor_run_script(0x43,0x606325c);
  x022_actor_run_script(0x42,0x606325c);
  x022_actor_balloon(0x3f,8);
  x022_actor_balloon(0x40,8);
  x022_actor_balloon(0x41,8);
  x022_actor_balloon(0x42,8);
  x022_actor_balloon(0x43,8);
  x022_wait(0x32);
  iVar2 = x022_actor_get(0x47);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x47,2);
  x022_actor_walk_to(0x47,0x3ae0000,0x4300000);
  x022_actor_wait_move(0x47);
  x022_actor_set_anim(0x47,1);
  x022_wait(1);
  iVar2 = x022_actor_get(0x47);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  x022_say(0x3d,0x80);
  x022_wait(0x14);
  x022_camera_set_speed(0x180000,0xc0000);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x6000;
  x022_camera_follow(0x14,1);
  x022_camera_wait();
  x022_wait(0x3c);
  x022_actor_turn_toward(0x16,0x14);
  x022_wait(5);
  x022_actor_set_anim(0x16,3);
  x022_actor_wait_anim(0x16);
  x022_say(0x16,0x80);
  /* (BANK_SYNC, the Synchronology's switching point: transitions_flow_2026-11-22 1, docs/SYNC_BATTLES.md "Phase 2")
   * Medion's side ends after Syntesis's 0x8F8 "We can barely hear them from here. Let's get a little closer." (C
   * 0x997): the confrontation S1 shows and 0x911-0x913 (an actual cut, the user 18 Nov) dropped; the scene's own end
   * (the music and a 90-frame fade out, flag 0x809, exit 1: the move 83 -> 11 of the switch to S1's scene 70) */
  if (bank_cut_next(SYNC_CUT_S2_SWITCHPOINT)) goto cut;
  x022_wait(10);
  x022_actor_turn_toward(0x3d,0x14);
  x022_actor_turn_toward(0x15,0x14);
  x022_actor_turn_toward(0x17,0x14);
  x022_wait(10);
  x022_actor_set_anim(0x14,3);
  x022_wait(5);
  x022_actor_set_anim(0x3d,3);
  x022_actor_set_anim(0x15,3);
  x022_actor_set_anim(0x17,3);
  x022_actor_set_anim(0x16,3);
  x022_actor_wait_anim(0x16);
  x022_actor_set_speed(0x14,0x50000,0x20000);
  x022_actor_set_speed(0x3d,0x40000,0x20000);
  x022_actor_set_speed(0x15,0x40000,0x20000);
  x022_actor_set_speed(0x16,0x40000,0x20000);
  x022_actor_set_speed(0x17,0x40000,0x20000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x4d40000,0x3700000);
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x4f40000,0x3700000);
  x022_actor_set_anim(0x15,2);
  x022_actor_walk_to(0x15,0x4d40000,0x3500000);
  x022_actor_set_anim(0x16,2);
  x022_actor_walk_to(0x16,0x4f40000,0x3300000);
  x022_actor_set_anim(0x17,2);
  x022_actor_walk_to(0x17,0x5140000,0x3500000);
  x022_actor_wait_move(0x17);
  x022_actor_set_anim(0x17,1);
  s1st_sound_cmd(0x1f);
  x022_say_face(0,0x80,0);
  x022_actor_balloon(0x14,0);
  x022_actor_balloon(0x3d,0);
  x022_actor_balloon(0x15,0);
  x022_actor_balloon(0x16,0);
  x022_actor_balloon(0x17,0);
  x022_wait(10);
  x022_actor_set_anim(0x14,1);
  x022_actor_set_anim(0x3d,1);
  x022_actor_set_anim(0x15,1);
  x022_actor_set_anim(0x16,1);
  x022_actor_run_script_arg(0x14,-0x1000,0x606357c);
  x022_actor_run_script_arg(0x3d,-0x1000,0x606357c);
  x022_actor_run_script_arg(0x15,-0x1000,0x606357c);
  x022_actor_run_script_arg(0x16,-0x1000,0x606357c);
  x022_actor_turn_to(0x17,-0x1000);
  x022_actor_run_script(0x14,0x606325c);
  x022_actor_run_script(0x3d,0x606325c);
  x022_actor_run_script(0x15,0x606325c);
  x022_actor_run_script(0x16,0x606325c);
  x022_actor_set_pos(0,0x3b30000,0x5150000);
  x022_actor_set_pos(0x3e,0x3930000,0x5150000);
  x022_actor_set_pos(1,0x3d30000,0x5150000);
  x022_actor_set_pos(2,0x3c30000,0x5350000);
  x022_actor_set_pos(3,0x3a30000,0x5350000);
  x022_wait(0x14);
  (*(s16 *volatile *)0x0603CA80)[1] = 0xf000;
  x022_camera_move(0x3c60000,-1,0x39c0000,1);
  x022_camera_wait();
  x022_wait(0x1e);
  x022_actor_turn_to(0x47,0);
  x022_actor_run_script_arg(0x48,0,0x606357c);
  x022_actor_run_script_arg(0x49,0,0x606357c);
  x022_actor_turn_to(0x4a,0);
  x022_wait(10);
  x022_actor_run_script(0x48,0x606325c);
  x022_actor_run_script(0x49,0x606325c);
  x022_actor_boing(0x47,1);
  x022_wait(10);
  x022_say(0x47,0x80);
  x022_actor_boing(0x3f,1);
  x022_actor_boing(0x40,1);
  x022_actor_boing(0x41,1);
  x022_actor_boing(0x42,1);
  x022_actor_boing(0x43,1);
  x022_wait(10);
  x022_camera_set_speed(0xc0000,0x60000);
  x022_camera_follow(0,1);
  x022_camera_wait();
  x022_wait(0x1e);
  x022_actors_face_each_other(0,1);
  x022_wait(0x14);
  x022_actor_run_script_arg(0,-0x8000,0x606357c);
  x022_actor_turn_to(1,-0x8000);
  x022_actor_run_script(0,0x606325c);
  x022_say_face(1,0x80,1);
  x022_wait(5);
  x022_actor_set_anim(0x3e,4);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_wait(0x1e);
  x022_say(0x44,0x80);
  x022_actor_boing(0,1);
  x022_wait(10);
  iVar2 = x002_flag_test(0x420);
  if (iVar2 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x99d;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x99e;
  }
  x022_say_face(0,0x80,0);
  (*(volatile u32 *)0x06023B04) = 0x99f;
  x022_say(0x44,0x80);
  x022_actor_boing(0,1);
  x022_actor_boing(1,1);
  x022_actor_boing(2,1);
  x022_actor_boing(3,1);
  x022_wait(0x1e);
  x022_actor_set_anim(3,4);
  x022_actor_wait_anim(3);
  x022_say_face(3,0x80,3);
  x022_wait(0x14);
  x022_say(0x44,0x80);
  x022_actor_set_anim(0x3e,4);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  s1st_sound_cmd(0x17);
  x022_say(0x14,0x80);
  x022_actor_boing(0x3e,1);
  x022_actor_boing(0,1);
  x022_actor_boing(1,1);
  x022_actor_boing(2,1);
  x022_actor_boing(3,1);
  x022_wait(10);
  x022_actor_run_script_arg(0,0x6000,0x606357c);
  x022_actor_run_script_arg(0x3e,0x6000,0x606357c);
  x022_actor_run_script_arg(1,0x6000,0x606357c);
  x022_actor_run_script_arg(2,0x6000,0x606357c);
  x022_actor_turn_to(3,0x6000);
  x022_wait(0x1e);
  x022_actor_run_script(0,0x606325c);
  x022_actor_run_script(0x3e,0x606325c);
  x022_actor_run_script(1,0x606325c);
  x022_actor_run_script(2,0x606325c);
  x022_actors_face_each_other(0,1);
  x022_actors_face_each_other(3,2);
  x022_wait(0x14);
  x022_actor_run_script_arg(0,0x6000,0x606357c);
  x022_actor_turn_to(1,0x6000);
  x022_actor_run_script_arg(2,0x6000,0x606357c);
  x022_actor_turn_to(3,0x6000);
  x022_actor_run_script(0,0x606325c);
  x022_actor_run_script(2,0x606325c);
  (*(s16 *volatile *)0x0603CA80)[1] = 0xf000;
  x022_camera_move(0x3c60000,-1,0x39c0000,1);
  x022_camera_wait();
  x022_actor_boing(0x47,1);
  x022_actor_boing(0x48,1);
  x022_actor_boing(0x49,1);
  x022_actor_boing(0x4a,1);
  x022_actor_boing(0x4b,1);
  x022_actor_boing(0x4c,1);
  x022_wait(10);
  x022_actor_run_script_arg(0x47,0x7000,0x606357c);
  x022_actor_run_script_arg(0x48,0x7000,0x606357c);
  x022_actor_run_script_arg(0x49,0x7000,0x606357c);
  x022_actor_run_script_arg(0x4a,0x7000,0x606357c);
  x022_actor_turn_to(0x4b,0x7000);
  x022_actor_turn_to(0x4c,0x7000);
  x022_actor_run_script(0x47,0x606325c);
  x022_actor_run_script(0x48,0x606325c);
  x022_actor_run_script(0x49,0x606325c);
  x022_actor_run_script(0x4a,0x606325c);
  x022_actor_boing(0x3f,1);
  x022_actor_boing(0x40,1);
  x022_actor_boing(0x41,1);
  x022_actor_boing(0x42,1);
  x022_actor_boing(0x43,1);
  x022_wait(10);
  x022_actor_run_script_arg(0x3f,0x4000,0x606357c);
  x022_actor_run_script_arg(0x40,0x4000,0x606357c);
  x022_actor_run_script_arg(0x41,0x4000,0x606357c);
  x022_actor_run_script_arg(0x42,0x4000,0x606357c);
  x022_actor_turn_to(0x43,0x4000);
  x022_actor_run_script(0x3f,0x606325c);
  x022_actor_run_script(0x40,0x606325c);
  x022_actor_run_script(0x41,0x606325c);
  x022_actor_run_script(0x42,0x606325c);
  x022_say(0x44,0x80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x6000;
  x022_camera_follow(0x14,1);
  x022_camera_wait();
  x022_wait(0x1e);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_say(0x14,0x80);
  x022_wait(10);
  x022_say_face(0,0x80,0);
  x022_wait(5);
  x022_say(0x14,0x80);
  x022_wait(5);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_run_script(0x14,0x60641a0);
  x022_actor_wait_script(0x14);
  x022_wait(10);
  x022_actor_boing(0x14,1);
  x022_wait(10);
  x022_say(0x14,0x80);
  x022_wait(10);
  x022_actors_face_each_other(0x14,0x15);
  x022_wait(0x14);
  x022_actor_run_script_arg(0x14,-0x7000,0x606357c);
  x022_actor_turn_to(0x15,-0x5000);
  x022_wait(10);
  x022_actor_run_script(0x14,0x606325c);
  x022_say(0x15,0x80);
  x022_wait(0x1e);
  x022_actor_run_script_arg(0x14,0x6000,0x606357c);
  x022_actor_turn_to(0x3d,-0x4000);
  x022_wait(0x14);
  x022_actor_run_script(0x14,0x606325c);
  x022_actor_run_script_arg(0x14,-0x2000,0x606357c);
  x022_actor_run_script_arg(0x15,-0x2000,0x606357c);
  x022_actor_turn_to(0x3d,-0x2000);
  x022_wait(10);
  x022_actor_run_script(0x14,0x606325c);
  x022_actor_run_script(0x15,0x606325c);
  x022_actor_set_anim(0x14,3);
  x022_actor_set_anim(0x15,3);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x14,0x80);
  x022_wait(0x14);
  iVar2 = x002_flag_test(0x421);
  if (iVar2 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9ac;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9ad;
  }
  x022_say_face(0,0x80,0);
  x022_wait(10);
  x022_actor_run_script_arg(0x14,0x6000,0x606357c);
  x022_actor_run_script_arg(0x3d,-0x6000,0x606357c);
  x022_actor_turn_to(0x15,0x2000);
  x022_wait(0x14);
  x022_actor_run_script(0x14,0x606325c);
  x022_actor_run_script(0x3d,0x606325c);
  x022_actor_set_anim(0x14,3);
  x022_actor_set_anim(0x3d,3);
  x022_actor_set_anim(0x15,3);
  x022_actor_wait_anim(0x15);
  x022_wait(10);
  x022_actor_run_script_arg(0x14,-0x6000,0x606357c);
  x022_actor_run_script_arg(0x3d,-0x6000,0x606357c);
  x022_actor_turn_to(0x15,-0x6000);
  x022_actor_run_script(0x14,0x606325c);
  x022_actor_run_script(0x3d,0x606325c);
  (*(volatile u32 *)0x06023B04) = 0x9ae;
  x022_say(0x15,0x80);
  x022_wait(0x14);
  x022_actor_run_script_arg(0x14,0x6000,0x606357c);
  x022_actor_run_script_arg(0x3d,-0x6000,0x606357c);
  x022_actor_turn_to(0x15,0x2000);
  x022_wait(10);
  x022_actor_run_script(0x14,0x606325c);
  x022_actor_run_script(0x3d,0x606325c);
  x022_actor_set_anim(0x14,3);
  x022_actor_set_anim(0x3d,3);
  x022_actor_set_anim(0x15,3);
  x022_actor_wait_anim(0x15);
  x022_wait(10);
  x022_actor_run_script_arg(0x14,-0x6000,0x606357c);
  x022_actor_run_script_arg(0x3d,-0x6000,0x606357c);
  x022_actor_turn_to(0x15,-0x6000);
  x022_actor_run_script(0x14,0x606325c);
  x022_actor_run_script(0x3d,0x606325c);
  x022_say(0x44,0x80);
  x022_wait(10);
  x022_actor_balloon(0x17,8);
  x022_wait(0x1e);
  x022_actor_boing(0x17,1);
  x022_wait(10);
  x022_actor_turn_toward(0x17,0x16);
  x022_wait(10);
  x022_say(0x17,0x80);
  x022_actor_balloon(0x16,9);
  x022_wait(10);
  x022_actor_boing(0x16,1);
  x022_wait(10);
  x022_actor_turn_toward(0x16,0x17);
  x022_say(0x16,0x100);
  x022_actor_balloon(0x17,8);
  x022_wait(0x1e);
  x022_actor_turn_toward(0x3d,0x14);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_run_script_arg(0x14,0x7000,0x606357c);
  x022_actor_turn_to(0x15,0);
  x022_wait(10);
  x022_actor_run_script(0x14,0x606325c);
  x022_actor_run_script_tgt(0x3d,0x10014,0x6063568);
  x022_actor_run_script_tgt(0x16,0x10014,0x6063568);
  x022_actor_turn_toward(0x17,0x14);
  x022_wait(0x14);
  x022_actor_run_script(0x3d,0x606325c);
  x022_actor_run_script(0x16,0x606325c);
  x022_actor_set_anim(0x14,3);
  x022_actor_set_anim(0x15,3);
  x022_actor_wait_anim(0x15);
  x022_actor_run_script_arg(0x14,-0x4000,0x606357c);
  x022_actor_turn_to(0x15,-0x4000);
  x022_wait(10);
  x022_actor_run_script(0x14,0x606325c);
  x022_actor_set_speed(0x14,0x60000,0x30000);
  x022_actor_set_speed(0x15,0x60000,0x30000);
  x022_actor_set_speed(0x3d,0x30000,0x10000);
  x022_actor_set_speed(0x16,0x50000,0x20000);
  x022_actor_set_speed(0x17,0x30000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0,0x3700000);
  x022_actor_set_anim(0x15,2);
  x022_actor_walk_to(0x15,0,0x3500000);
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0,0x3700000);
  x022_actor_set_anim(0x16,2);
  x022_actor_walk_to(0x16,0,0x3300000);
  x022_actor_set_anim(0x17,2);
  x022_actor_walk_to(0x17,0,0x3500000);
cut:
  (*(volatile u32 *)0x06023AF4) = 0x5a;
  s1st_sound_cmd(0xf0);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_flag_set(0x809);
  x002_cutscene_end();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  return;
}

ORIG(0x0605FDE8) void f_0605FDE8(void)
{
  bool bVar1;
  undefined2 *puVar2;
  int iVar3;
  uint a0;

  x002_cutscene_begin();
  bank_s2_file_load_wait(0x47f,0x210000);
  x005_sprite_register_sheet(0x210000);
  x022_load_char_sprites(0x6064320,0x2585ec);
  s1st_load_wait();
  x022_cutscene_start(0x60641e8);
  /* (BANK_SYNC, the Synchronology's switching point: transitions_flow_2026-11-22 10, docs/SYNC_BATTLES.md "Phase 2")
   * Medion's post-battle scene after S1's (switch SYNC_CUT_S2_POSTBATTLE, S1 71 -> 110, brought S2 here, the next not
   * yet): the joint conversation S1's scene 71 showed, Medion's "..." beats, the lines worded differently, the nods and
   * Medion's force leaving run unseen (X022's skip, the display off); shown from the shot after the blackout (the
   * user, round 44: "The cut should come in after that blackout where the scene holding Campbell's line starts"):
   * its fade-in, Campbell's 0x93B "Come to think of it..." (C 0x9DA) on.
   * After x022_cutscene_start: its X002 export 68 (x022_begin) clears the skip flag */
  if (bank_cut_next(SYNC_CUT_S2_POSTBATTLE + 1)) bank_ff_start(0x9da);
  iVar3 = x022_camera_obj();
  *(undefined1 *)(iVar3 + 0x5d) = 0;
  puVar2 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0xf000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar2;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  x022_camera_move(0x4310000,-1,0x79c0000,0);
  x022_actor_set_pos(0x14,0x4100000,0x3900000);
  x022_actor_turn_to(0x14,0);
  iVar3 = x002_flag_test(0x423);
  bVar1 = iVar3 != 0;
  if (bVar1) {
    x022_actor_set_pos(0x3f,0x10000000,0x10000000);
  }
  a0 = (uint)bVar1;
  iVar3 = x002_flag_test(0x424);
  if (iVar3 != 0) {
    x022_actor_set_pos(0x40,0x10000000,0x10000000);
    a0 = (uint)(char)(bVar1 + '\x01');
  }
  iVar3 = x002_flag_test(0x425);
  if (iVar3 != 0) {
    x022_actor_set_pos(0x41,0x10000000,0x10000000);
    a0 = (uint)(char)((char)a0 + '\x01');
  }
  iVar3 = x002_flag_test(0x426);
  if (iVar3 != 0) {
    x022_actor_set_pos(0x42,0x10000000,0x10000000);
    a0 = (uint)(char)((char)a0 + '\x01');
  }
  iVar3 = x002_flag_test(0x427);
  if (iVar3 != 0) {
    x022_actor_set_pos(0x43,0x10000000,0x10000000);
    a0 = (uint)(char)((char)a0 + '\x01');
  }
  iVar3 = f_06061FD4(0xaa);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  iVar3 = f_06061FD4(0xab);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  iVar3 = f_06061FD4(0xac);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  iVar3 = f_06061FD4(0xad);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  iVar3 = f_06061FD4(0xb0);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  iVar3 = f_06061FD4(0xb1);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  iVar3 = f_06061FD4(0xaf);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  iVar3 = f_06061FD4(0xae);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  s1st_debug_print(0x605fdd4,4,0x13);
  s1st_debug_print_dec((s8)(a0),4,0x14);
  s1st_sound_cmd(0xf0);
  x022_wait(0x1e);
  x022_camera_move(0x4310000,-1,0x3b40000,0);
  s1st_sound_cmd(0x1f);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(0x3c);
  x022_actors_face_each_other(0,1);
  x022_wait(0x14);
  x022_actor_run_script_arg(0,-0x8000,0x606357c);
  x022_actor_turn_to(1,-0x8000);
  x022_wait(10);
  x022_actor_run_script(0,0x606325c);
  if (a0 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9bd;
  }
  else if (a0 == 5) {
    (*(volatile u32 *)0x06023B04) = 0x9c1;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9bf;
  }
  x022_say_face(1,0x80,1);
  x022_wait(0x1e);
  x022_actors_face_each_other(0x14,0x15);
  x022_wait(0x14);
  x022_actor_run_script_arg(0x14,0,0x606357c);
  x022_actor_turn_to(0x15,0);
  x022_wait(10);
  x022_actor_run_script(0x14,0x606325c);
  if (a0 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9be;
  }
  else if (a0 == 5) {
    (*(volatile u32 *)0x06023B04) = 0x9c2;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9c0;
  }
  x022_say(0x15,0x80);
  x022_wait(0x1e);
  x022_actors_face_each_other(0,0x3e);
  x022_wait(0x14);
  x022_actor_run_script_arg(0,-0x8000,0x606357c);
  x022_actor_turn_to(0x3e,-0x8000);
  x022_wait(10);
  x022_actor_run_script(0,0x606325c);
  (*(volatile u32 *)0x06023B04) = 0x9c3;
  x022_say(0x3e,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x3d,1);
  x022_wait(10);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_wait(0x14);
  x022_actor_boing(1,1);
  x022_actor_set_anim(1,4);
  x022_actor_wait_anim(1);
  x022_say_face(1,0x80,1);
  x022_wait(0x14);
  x022_actors_face_each_other(0x14,0x15);
  x022_wait(0x14);
  x022_actor_set_anim(0x14,3);
  x022_actor_set_anim(0x15,3);
  x022_actor_wait_anim(0x15);
  x022_wait(0x14);
  x022_actor_boing(0x3e,1);
  x022_wait(10);
  x022_actor_set_anim(0x3e,4);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_balloon(0x15,0);
  x022_actor_balloon(0x14,0);
  x022_wait(10);
  x022_actor_boing(0x15,1);
  x022_actor_boing(0x14,1);
  x022_wait(10);
  x022_actor_run_script_arg(0x14,0,0x606357c);
  x022_actor_turn_to(0x15,0);
  x022_wait(0x14);
  x022_actor_run_script(0x14,0x606325c);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_balloon(0x14,0);
  x022_actor_balloon(0x15,0);
  x022_actor_balloon(0x3d,0);
  x022_wait(10);
  x022_actor_boing(0x14,1);
  x022_actor_boing(0x15,1);
  x022_actor_boing(0x3d,1);
  x022_wait(0xf);
  x022_say(0x14,0x80);
  x022_wait(10);
  x022_actor_boing(0,1);
  x022_wait(10);
  iVar3 = x002_flag_test(0x422);
  if (iVar3 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9c9;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9ca;
  }
  x022_say_face(0,0x80,0);
  x022_wait(0x14);
  x022_actor_boing(0x15,1);
  x022_wait(10);
  iVar3 = x002_flag_test(0x422);
  if (iVar3 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9cb;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9cc;
  }
  x022_say(0x15,0x80);
  x022_wait(5);
  x022_actor_boing(1,1);
  x022_wait(10);
  (*(volatile u32 *)0x06023B04) = 0x9cd;
  x022_say_face(1,0x80,1);
  x022_actor_boing(0x15,1);
  x022_actor_boing(0x14,1);
  x022_wait(10);
  x022_actors_face_each_other(0x15,0x14);
  x022_wait(0xf);
  x022_actor_set_anim(0x15,3);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_wait(5);
  x022_actors_face_each_other(0,0x3e);
  x022_wait(0x14);
  x022_actor_run_script_arg(0,-0x8000,0x606357c);
  x022_actor_turn_to(0x3e,-0x8000);
  x022_actor_run_script(0,0x606325c);
  x022_say_face(0,0x80,0);
  x022_actor_run_script_arg(0x14,0,0x606357c);
  x022_actor_turn_to(0x15,0);
  x022_actor_run_script(0x14,0x606325c);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_say(0x14,0x80);
  x022_wait(0x14);
  x022_actors_face_each_other(1,0x3e);
  x022_wait(0x14);
  x022_actor_run_script_arg(1,-0x8000,0x606357c);
  x022_actor_turn_to(0x3e,-0x8000);
  x022_actor_run_script(1,0x606325c);
  x022_say_face(1,0x80,1);
  x022_actor_boing(0x15,1);
  x022_wait(10);
  x022_say(0x15,0x80);
  x022_actors_face_each_other(1,0);
  x022_wait(0xf);
  x022_actor_set_anim(1,3);
  x022_actor_wait_anim(1);
  x022_actor_set_anim(0,3);
  x022_actor_wait_anim(0);
  x022_wait(0x1e);
  x022_actor_set_anim(0x3e,4);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_run_script_arg(0,-0x4000,0x606357c);
  x022_actor_boing(0x14,1);
  x022_actor_boing(0x15,1);
  x022_actor_boing(0x3d,1);
  x022_wait(10);
  x022_actor_run_script_tgt(0x14,0x1003e,0x6063568);
  x022_actor_turn_toward(0x15,0x3e);
  x022_wait(10);
  x022_actor_set_anim(0x14,3);
  x022_actor_set_anim(0x15,3);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_actor_run_script(0,0x606325c);
  x022_actor_run_script(0x14,0x606325c);
  x022_wait(0x14);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_boing(0x14,1);
  x022_actor_boing(0x15,1);
  x022_actor_boing(0x3d,1);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_actor_run_script_arg(0,-0x8000,0x606357c);
  x022_actor_turn_to(1,-0x8000);
  x022_wait(10);
  x022_actor_run_script(0,0x606325c);
  x022_actor_boing(0x15,2);
  x022_wait(10);
  x022_say(0x14,0x80);
  x022_actor_boing(0x14,1);
  x022_wait(10);
  x022_actor_turn_to(0x14,0x6000);
  x022_say(0x14,0x80);
  x022_actor_boing(0x3d,1);
  x022_wait(10);
  x022_actor_turn_to(0x3d,0x4000);
  x022_say(0x3d,0x80);
  x022_actor_turn_toward(0x14,0x3d);
  x022_wait(0x14);
  x022_actor_turn_to(0x14,0);
  x022_wait(10);
  x022_actor_run_script_arg(0x3d,0,0x606357c);
  x022_actor_turn_to(0x15,0);
  x022_wait(10);
  x022_actor_run_script(0x3d,0x606325c);
  x022_say(0x14,0x80);
  x022_wait(0x14);
  x022_actor_set_anim(0x3d,3);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_wait(0x14);
  x022_actor_set_anim(0,3);
  x022_actor_set_anim(0x3e,3);
  x022_actor_set_anim(1,3);
  x022_actor_wait_anim(1);
  x022_wait(0x14);
  iVar3 = x022_actor_get(0x15);
  *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) & 0xfe;
  x022_actor_set_anim(0x15,2);
  x022_actor_walk_to(0x15,0x4300000,0x3a00000);
  x022_actor_wait_move(0x15);
  x022_actor_set_anim(0x15,1);
  x022_wait(1);
  iVar3 = x022_actor_get(0x15);
  *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) | 1;
  x022_say(0x15,0x80);
  x022_actor_set_anim(1,3);
  x022_actor_wait_anim(1);
  x022_actor_set_anim(0x15,3);
  x022_actor_wait_anim(0x15);
  x022_actor_turn_to(0x15,-0x6000);
  x022_wait(0x14);
  x022_actor_set_anim(0x15,3);
  x022_actor_wait_anim(0x15);
  x022_wait(10);
  x022_actor_run_script_arg(0x14,-0x8000,0x606357c);
  x022_actor_run_script_arg(0x15,-0x8000,0x606357c);
  x022_actor_turn_to(0x3d,-0x8000);
  x022_wait(10);
  x022_actor_run_script(0x14,0x606325c);
  x022_actor_run_script(0x15,0x606325c);
  x022_actor_set_speed(0x14,0x40000,0x20000);
  x022_actor_set_speed(0x15,0x40000,0x20000);
  x022_actor_set_speed(0x3d,0x40000,0x20000);
  x022_actor_run_script(0x14,0x6064330);
  x022_wait(10);
  x022_actor_run_script(0x3d,0x60643bc);
  x022_wait(10);
  x022_actor_run_script(0x15,0x606436c);
  x022_wait(0x3c);
  s1st_sound_cmd(0xf0);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  puVar2 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0xe000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar2;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  x022_camera_move(0x5460000,-1,0x3770000,0);
  x022_actor_set_pos(0x3f,0x10000000,0x10000000);
  x022_actor_set_pos(0x40,0x10000000,0x10000000);
  x022_actor_set_pos(0x41,0x10000000,0x10000000);
  x022_actor_set_pos(0x42,0x10000000,0x10000000);
  x022_actor_set_pos(0x43,0x10000000,0x10000000);
  x022_actor_set_pos(0,0x10000000,0x10000000);
  x022_actor_set_pos(1,0x10000000,0x10000000);
  x022_actor_set_pos(0x3e,0x10000000,0x10000000);
  x022_actor_set_pos(0x14,0x5910000,0x34d0000);
  x022_actor_set_pos(0x15,0x5710000,0x36d0000);
  x022_actor_set_pos(0x3d,0x5710000,0x32d0000);
  x022_actor_set_pos(0x17,0x5510000,0x36d0000);
  x022_actor_set_pos(0x16,0x5510000,0x32d0000);
  x022_actor_run_script_arg(0x14,0x4000,0x606357c);
  x022_actor_run_script_arg(0x15,0x4000,0x606357c);
  x022_actor_run_script_arg(0x3d,0x4000,0x606357c);
  x022_actor_run_script_arg(0x17,0x4000,0x606357c);
  x022_actor_turn_to(0x16,0x4000);
  x022_wait(0x14);
  x022_actor_run_script(0x14,0x606325c);
  x022_actor_run_script(0x15,0x606325c);
  x022_actor_run_script(0x3d,0x606325c);
  x022_actor_run_script(0x17,0x606325c);
  x022_actor_set_anim(0x14,1);
  x022_actor_set_anim(0x15,1);
  x022_actor_set_anim(0x3d,1);
  (*(volatile u32 *)0x06064B60) = f_06061FD4(0xa9);
  (*(volatile u32 *)0x06064B64) = f_06061FD4(0xb5);
  (*(volatile u32 *)0x06064B68) = f_06061FD4(0xb4);
  (*(volatile u32 *)0x06064B6C) = f_06061FD4(0xb3);
  (*(volatile u32 *)0x06064B70) = f_06061FD4(0xb2);
  (*(volatile u32 *)0x06064B80) = f_06061FD4(0xaa);
  (*(volatile u32 *)0x06064B84) = f_06061FD4(0xb0);
  (*(volatile u32 *)0x06064B88) = f_06061FD4(0xab);
  (*(volatile u32 *)0x06064B8C) = f_06061FD4(0xb1);
  (*(volatile u32 *)0x06064B90) = f_06061FD4(0xac);
  (*(volatile u32 *)0x06064B94) = f_06061FD4(0xaf);
  (*(volatile u32 *)0x06064B98) = f_06061FD4(0xad);
  (*(volatile u32 *)0x06064B9C) = f_06061FD4(0xae);
  iVar3 = f_06061FD4(0xaa);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  iVar3 = f_06061FD4(0xb0);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  iVar3 = f_06061FD4(0xab);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  iVar3 = f_06061FD4(0xb1);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  iVar3 = f_06061FD4(0xac);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  iVar3 = f_06061FD4(0xaf);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  iVar3 = f_06061FD4(0xad);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  iVar3 = f_06061FD4(0xae);
  *(undefined1 *)(iVar3 + 0x5c) = 0;
  f_0606219C(0xa9,0x3f30000,0x3d00000);
  f_0606219C(0xb5,0x3d60000,0x3d00000);
  f_0606219C(0xb4,0x3bf0000,0x3d00000);
  f_0606219C(0xb3,0x3a80000,0x3d00000);
  f_0606219C(0xb2,0x3910000,0x3d00000);
  (*(volatile u32 *)0x06064B50) = 0;
  (*(volatile u8 *)0x06064BA0) = 0;
  s1st_task_add(FN(0x06060E6C),0x100);
  s1st_sound_cmd(0x17);
  /* (BANK_SYNC) the skip above ends here, after the blackout (still black: the display back on, then the shot's own
   * fade-in) */
  if (BANK_SYNC && BANK_SKIP_MSG > 0) bank_ff_end();
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(0x1e);
  x022_actor_boing(0x15,1);
  x022_wait(10);
  x022_actor_turn_toward(0x15,0x14);
  x022_wait(10);
  (*(volatile u32 *)0x06023B04) = 0x9da;
  x022_say(0x15,0x80);
  x022_wait(0x14);
  x022_actor_turn_toward(0x14,0x15);
  x022_wait(10);
  x022_say(0x14,0x80);
  x022_actor_boing(0x3d,1);
  x022_wait(10);
  x022_actor_turn_toward(0x3d,0x14);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(0x1e);
  x022_actor_boing(0x16,1);
  x022_wait(10);
  x022_actor_turn_to(0x16,0x2000);
  x022_say(0x16,0x80);
  x022_actor_boing(0x14,1);
  x022_actor_boing(0x15,1);
  x022_actor_boing(0x3d,1);
  x022_wait(10);
  x022_actor_turn_toward(0x17,0x16);
  x022_wait(10);
  x022_actor_set_anim(0x17,3);
  x022_actor_wait_anim(0x17);
  x022_wait(10);
  x022_say(0x17,0x80);
  x022_actor_turn_toward(0x16,0x17);
  x022_actor_set_anim(0x16,3);
  x022_actor_wait_anim(0x16);
  x022_wait(0x14);
  x022_actors_face_each_other(0x3d,0x15);
  x022_wait(0x14);
  x022_actor_run_script_tgt(0x3d,0x10014,0x6063568);
  x022_actor_turn_toward(0x15,0x14);
  x022_wait(10);
  x022_actor_run_script(0x3d,0x606325c);
  x022_actor_set_anim(0x15,3);
  x022_actor_wait_anim(0x15);
  x022_say(0x15,0x80);
  x022_actor_run_script_tgt(0x17,0x10014,0x6063568);
  x022_actor_turn_toward(0x16,0x14);
  x022_wait(0x14);
  x022_actor_run_script(0x17,0x606325c);
  x022_actor_set_anim(0x14,3);
  x022_actor_set_anim(0x3d,3);
  x022_actor_set_anim(0x15,3);
  x022_actor_set_anim(0x17,3);
  x022_actor_set_anim(0x16,3);
  x022_actor_wait_anim(0x16);
  x022_wait(10);
  puVar2 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[10] = 0x3000;
  puVar2[1] = 0x3000;
  x022_actor_run_script(0x14,0x606440c);
  x022_wait(3);
  x022_actor_run_script(0x15,0x6064454);
  x022_actor_run_script(0x3d,0x606449c);
  x022_wait(3);
  x022_actor_run_script(0x17,0x60644e4);
  x022_actor_run_script(0x16,0x606452c);
  x022_wait(0x1e);
  s1st_sound_cmd(0x238);
  x022_wait(0x3c);
  s1st_sound_cmd(0x23b);
  x022_wait(0x5a);
  puVar2 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[10] = 0x2000;
  puVar2[1] = 0xe000;
  x022_camera_move(0x4e20000,-1,0x3740000,1);
  x022_camera_wait();
  x022_wait(0x5a);
  (*(volatile u8 *)0x06064BA0) = 2;
  s1st_sound_cmd(0x239);
  x022_wait(0x3c);
  (*(volatile u8 *)0x06064BA0) = 0;
  x022_wait(0x28);
  s1st_sound_cmd(0x23b);
  x022_wait(0x5a);
  (*(volatile u8 *)0x06064BA0) = 1;
  s1st_sound_cmd(0x22b);
  f_0606206C(0xa9,0x6064574);
  f_0606206C(0xb5,0x60645a4);
  f_0606206C(0xb4,0x60645d4);
  f_0606206C(0xb3,0x6064604);
  f_0606206C(0xb2,0x6064634);
  x022_wait(0xa0);
  s1st_sound_cmd(0xf0);
  (*(volatile u32 *)0x06023AF4) = 0x3c;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0x3c);
  s1st_fade_wait();
  x022_wait(0x1e);
  s1st_sound_cmd(0xfb);
  s1st_task_remove(FN(0x06060E6C));
  x002_flag_set(0x113);
  x002_flag_set(0x10f);
  (*(volatile u32 *)0x06023AF4) = 0x1e;
  /* (16 Dec 2026, sycl) the Synchronology's chapters (the owner's 15 Dec order; SYC2 "B)": "Left out entirely: heal and save
   * only at the new chapter ends (their flags still set)"): S2's chapter 1 end, inside the Synchronology's chapter 3, shows
   * nothing (no summary, card or jingle, so no flag 0x119: no heal, no save offer); its flags and its exit are as before. Its
   * summary shows at chapter 3's end (sync_chapters.h) */
  if (!bank_sync_on()) {
  x022_fade_color(0,0,0);
  s1st_fade_wait();
  x003_msg_window(0x9e0,0xa0,100,0x101);
  x022_wait(0x1e);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  f_0605E318(1,1);
  } else {
    /* the card's end clears flags 0x113 (X006: the map not drawn) and 0x10F (X005: no objects drawn) (lib_town3.c
     * sc_title_card), and X002's flag-0x119 path again: neither runs here, so they are cleared as the card would (the
     * next scene drawn from its start; the Beetle run of 16 Dec saw them set into scene 96 for 391 frames) */
    x002_flag_clear(0x113);
    x002_flag_clear(0x10f);
  }
  (*(volatile u16 *)0x060FFDA0) = 0x2024;
  x002_prefetch_exit(2);
  x002_cutscene_end();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
  return;
}


/* tasks drawing one of the file's VDP1 command lists, each with its own list (the title card's stile and "End"
 * mark: lib_town3.c's sc_card_task adds them), so the scene's own code rather than a library block */

ORIG(0x0605E294) void sc_card_stile_draw(void)
{
    s1st_05544(0x06064A88, MEM32(0x06023A18) + 0xA0000);
}

ORIG(0x0605E2BC) void sc_card_end_draw(void)
{
    s1st_05544(0x06064AA8, MEM32(0x06023A18) + 0xA0000);
}

/* per frame (the count at 0x06064B50): the objects at 0x06064B60 bob on a four-frame beat, and the eight at
 * 0x06064B80 rise from beside the first and grow, one more started every 10 or 4 frames by the mode at 0x06064BA0.
 * It starts at 0x06060E6C: the word before it, 0x06060E68, is the constant 0xCCCCCCCD this code reads for its
 * division by 10 (data; the function finder took it for the start until 10 Nov 2026). Ghidra's draft, from the
 * packet X1FED45_06060E68 (an earlier fixer's) */
ORIG(0x06060E6C) void f_06060E6C(void)
{
  int iVar2;
  int *piVar3;
  uint uVar4;
  
  if (((*(volatile u32 *)0x06064B50) & 3) == 0) {
    *(dword *)((*(volatile u32 *)0x06064B60) + 0x10) = 0xff340000;
    *(dword *)((*(volatile u32 *)0x06064B60) + 0x40) = 0xff340000;
    if ((*(volatile u8 *)0x06064BA0) == '\x01') {
      *(dword *)((*(volatile u32 *)0x06064B64) + 0x10) = 0xff350000;
      *(dword *)((*(volatile u32 *)0x06064B64) + 0x40) = 0xff350000;
      *(dword *)((*(volatile u32 *)0x06064B68) + 0x10) = 0xff340000;
      *(dword *)((*(volatile u32 *)0x06064B68) + 0x40) = 0xff340000;
      *(dword *)((*(volatile u32 *)0x06064B6C) + 0x10) = 0xff350000;
      *(dword *)((*(volatile u32 *)0x06064B6C) + 0x40) = 0xff350000;
      *(dword *)((*(volatile u32 *)0x06064B70) + 0x10) = 0xff340000;
      *(dword *)((*(volatile u32 *)0x06064B70) + 0x40) = 0xff340000;
    }
  }
  else if (((*(volatile u32 *)0x06064B50) & 1) == 0) {
    *(dword *)((*(volatile u32 *)0x06064B60) + 0x10) = 0xff350000;
    *(dword *)((*(volatile u32 *)0x06064B60) + 0x40) = 0xff350000;
    if ((*(volatile u8 *)0x06064BA0) == '\x01') {
      *(dword *)((*(volatile u32 *)0x06064B64) + 0x10) = 0xff340000;
      *(dword *)((*(volatile u32 *)0x06064B64) + 0x40) = 0xff350000;
      *(dword *)((*(volatile u32 *)0x06064B68) + 0x10) = 0xff350000;
      *(dword *)((*(volatile u32 *)0x06064B68) + 0x40) = 0xff350000;
      *(dword *)((*(volatile u32 *)0x06064B6C) + 0x10) = 0xff340000;
      *(dword *)((*(volatile u32 *)0x06064B6C) + 0x40) = 0xff340000;
      *(dword *)((*(volatile u32 *)0x06064B70) + 0x10) = 0xff350000;
      *(dword *)((*(volatile u32 *)0x06064B70) + 0x40) = 0xff350000;
    }
  }
  if ((*(volatile u8 *)0x06064BA0) == '\0') {
    uVar4 = 0;
    if ((*(volatile u32 *)0x06064B50) % 10 == 0) {
      do {
        piVar3 = (int *)(uVar4 * 4 + 0x6064b80);
        if (*(char *)(*piVar3 + 0x5c) == '\0') {
          *(dword *)(*piVar3 + 0xc) = *(int *)((*(volatile u32 *)0x06064B60) + 0xc) - 0x80000;
          *(dword *)(*piVar3 + 0x3c) = 0x80000000;
          *(dword *)(*piVar3 + 0x10) = 0xff1a0000;
          *(dword *)(*piVar3 + 0x40) = 0x80000000;
          *(dword *)(*piVar3 + 0x14) = *(int *)((*(volatile u32 *)0x06064B60) + 0x14) - 0x60000;
          *(dword *)(*piVar3 + 0x44) = 0x80000000;
          *(undefined1 *)(*piVar3 + 0x5c) = 3;
          break;
        }
        uVar4 = uVar4 + 1 & 0xff;
      } while (uVar4 < 8);
    }
    uVar4 = 0;
    do {
      piVar3 = (int *)(uVar4 * 4 + 0x6064b80);
      iVar2 = *piVar3;
      if (*(char *)(iVar2 + 0x5c) == '\x03') {
        *(dword *)(iVar2 + 0x10) = *(int *)(iVar2 + 0x10) - 0x20000;
        *(dword *)(*piVar3 + 0x40) = 0x80000000;
        iVar2 = *piVar3;
        if (*(int *)(iVar2 + 0x10) < (int)0xfef20000) {
          *(undefined1 *)(iVar2 + 0x5c) = 0;
          *(dword *)(*piVar3 + 0x1c) = 0x8000;
          *(dword *)(*piVar3 + 0x20) = 0x8000;
          *(dword *)(*piVar3 + 0x24) = 0x8000;
          break;
        }
        *(int *)(iVar2 + 0x1c) = *(int *)(iVar2 + 0x1c) + 0xc00;
        *(int *)(*piVar3 + 0x20) = *(int *)(*piVar3 + 0x20) + 0xc00;
        *(int *)(*piVar3 + 0x24) = *(int *)(*piVar3 + 0x24) + 0xc00;
      }
      uVar4 = uVar4 + 1 & 0xff;
    } while (uVar4 < 8);
  }
  if ((*(volatile u8 *)0x06064BA0) == '\x01') {
    uVar4 = 0;
    if (((*(volatile u32 *)0x06064B50) & 3) == 0) {
      do {
        piVar3 = (int *)(uVar4 * 4 + 0x6064b80);
        if (*(char *)(*piVar3 + 0x5c) == '\0') {
          *(dword *)(*piVar3 + 0xc) = *(int *)((*(volatile u32 *)0x06064B60) + 0xc) - 0x80000;
          *(dword *)(*piVar3 + 0x3c) = 0x80000000;
          *(dword *)(*piVar3 + 0x10) = 0xff1a0000;
          *(dword *)(*piVar3 + 0x40) = 0x80000000;
          *(dword *)(*piVar3 + 0x14) = *(int *)((*(volatile u32 *)0x06064B60) + 0x14) - 0x60000;
          *(dword *)(*piVar3 + 0x44) = 0x80000000;
          *(undefined1 *)(*piVar3 + 0x5c) = 3;
          break;
        }
        uVar4 = uVar4 + 1 & 0xff;
      } while (uVar4 < 8);
    }
    uVar4 = 0;
    do {
      piVar3 = (int *)(uVar4 * 4 + 0x6064b80);
      iVar2 = *piVar3;
      if (*(char *)(iVar2 + 0x5c) == '\x03') {
        *(dword *)(iVar2 + 0x10) = *(int *)(iVar2 + 0x10) - 0x22000;
        *(dword *)(*piVar3 + 0x40) = 0x80000000;
        iVar2 = *piVar3;
        if (*(int *)(iVar2 + 0x10) < (int)0xfef20000) {
          *(undefined1 *)(iVar2 + 0x5c) = 0;
          *(dword *)(*piVar3 + 0x1c) = 0x8000;
          *(dword *)(*piVar3 + 0x20) = 0x8000;
          *(dword *)(*piVar3 + 0x24) = 0x8000;
          break;
        }
        *(int *)(iVar2 + 0x1c) = *(int *)(iVar2 + 0x1c) + 0xc00;
        *(int *)(*piVar3 + 0x20) = *(int *)(*piVar3 + 0x20) + 0xc00;
        *(int *)(*piVar3 + 0x24) = *(int *)(*piVar3 + 0x24) + 0xc00;
      }
      uVar4 = uVar4 + 1 & 0xff;
    } while (uVar4 < 8);
  }
  uVar4 = 0;
  if ((*(volatile u8 *)0x06064BA0) == '\x02') {
    do {
      piVar3 = (int *)(uVar4 * 4 + 0x6064b80);
      if (*(char *)(*piVar3 + 0x5c) == '\0') {
        *(dword *)(*piVar3 + 0xc) = *(int *)((*(volatile u32 *)0x06064B60) + 0xc) - 0x80000;
        *(dword *)(*piVar3 + 0x3c) = 0x80000000;
        *(dword *)(*piVar3 + 0x10) = 0xff1a0000;
        *(dword *)(*piVar3 + 0x40) = 0x80000000;
        *(dword *)(*piVar3 + 0x14) = *(int *)((*(volatile u32 *)0x06064B60) + 0x14) - 0x60000;
        *(dword *)(*piVar3 + 0x44) = 0x80000000;
        *(undefined1 *)(*piVar3 + 0x5c) = 3;
        break;
      }
      uVar4 = uVar4 + 1 & 0xff;
    } while (uVar4 < 8);
    uVar4 = 0;
    do {
      piVar3 = (int *)(uVar4 * 4 + 0x6064b80);
      iVar2 = *piVar3;
      if (*(char *)(iVar2 + 0x5c) == '\x03') {
        *(dword *)(iVar2 + 0x10) = *(int *)(iVar2 + 0x10) - 0x32000;
        *(dword *)(*piVar3 + 0x40) = 0x80000000;
        if (*(int *)(*piVar3 + 0x10) < (int)0xff060000) {
          *(undefined1 *)(*piVar3 + 0x5c) = 0;
          *(dword *)(*piVar3 + 0x1c) = 0x8000;
          *(dword *)(*piVar3 + 0x20) = 0x8000;
          *(dword *)(*piVar3 + 0x24) = 0x8000;
          break;
        }
      }
      uVar4 = uVar4 + 1 & 0xff;
    } while (uVar4 < 8);
  }
  (*(volatile u32 *)0x06064B50) = (*(volatile u32 *)0x06064B50) + 1;
  return;
}
