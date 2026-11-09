/* X1BOCHI.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x006_map_model_new ((s32 (*)())0x06043D3C)
#define x006_set_hooks ((s32 (*)())0x06043D24)
#define f_0605F754 ((s32 (*)())FN(0x0605F754))
#define f_0605F7D4 ((s32 (*)())FN(0x0605F7D4))
#define f_0605F9E4 ((s32 (*)())FN(0x0605F9E4))
#define f_0605FA5C ((s32 (*)())FN(0x0605FA5C))
#define f_0605FB7C ((s32 (*)())FN(0x0605FB7C))
#define f_0605FE64 ((s32 (*)())FN(0x0605FE64))
#define f_06060284 ((s32 (*)())FN(0x06060284))
void f_0605E960(void);
void f_0605EA58(void);
undefined4 f_0605EBDC(void);
void f_0605EC00(void);
void f_0605ECA4(void);

ORIG(0x0605E960) void f_0605E960(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x38c);
  if (iVar1 == 0) {
    x002_cutscene_begin();
    (*(volatile u32 *)0x06023B04) = 0x983;
    x022_say(-1,0x80);
    x002_cutscene_end();
  }
  else {
    x002_prefetch_exit(2);
    x002_cutscene_begin();
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
    f_0605F9E4(0x8c,0x60611d0);
    f_0605F9E4(0x8b,0x60611a0);
    f_0605FA5C(0x8b);
    x022_actor_set_speed(0,0x20000,0x10000);
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x2c80000,0x3400000);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    x002_cutscene_end();
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
  }
  return;
}

ORIG(0x0605EA58) void f_0605EA58(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x38b);
  if (iVar1 == 0) {
    x002_cutscene_begin();
    iVar1 = x022_actor_get(0);
    if (iVar1 != 0) {
      x022_actor_set_pos(3,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
    }
    x022_actor_set_anim(3,2);
    x022_actor_walk_to(3,0x46a0000,0x4eb0000);
    x022_actor_wait_move(3);
    x022_actor_set_anim(3,1);
    x022_actors_face_each_other(3,0);
    (*(volatile u32 *)0x06023B04) = 0x986;
    x022_say(3,0x80);
    x022_wait(10);
    x022_actor_set_anim(3,2);
    iVar1 = x022_actor_get(0);
    if (iVar1 != 0) {
      x022_actor_walk_to(3,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
    }
    x022_actor_wait_move(3);
    x022_actor_set_pos(3,0x10000000,0x10000000);
    x002_cutscene_end();
    x002_flag_set(0x437);
  }
  else {
    x002_prefetch_exit(3);
    x002_cutscene_begin();
    *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
    f_0605F9E4(0x6d,0x60611d0);
    f_0605F9E4(0x6e,0x60611a0);
    f_0605FA5C(0x6e);
    x022_actor_set_speed(0,0x20000,0x10000);
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x4400000,0x5380000);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    x002_cutscene_end();
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 3;
  }
  return;
}

ORIG(0x0605EBDC) undefined4 f_0605EBDC(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x49b);
  if (iVar1 != 0) {
    f_0605EC00();
  }
  return 0;
}

ORIG(0x0605EC00) void f_0605EC00(void)
{
  int iVar1;
  
  iVar1 = 0;
  do {
    x002_flag_set(iVar1 + 0x2a1);
    x002_flag_set(iVar1 + 0x201);
    iVar1 = iVar1 + 1;
  } while (iVar1 < 5);
  return;
}

ORIG(0x0605ECA4) void f_0605ECA4(void)
{
  word *pwVar1;
  int iVar2;
  
  (*(byte *volatile *)0x06061290) = (byte *)*(*(u32 *volatile *)0x00290000);
  if ((*(*(byte *volatile *)0x06061290) & 2) == 0) {
    (*(volatile u32 *)0x06061284) = 0x29210c;
    (*(volatile u16 *)0x06061278) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)0x06061284) = 0x60a000c;
    (*(volatile u16 *)0x06061278) = (*(volatile s16 *)0x060A0008);
  }
  f_0605F754();
  f_0605F7D4(0x6060920);
  x006_set_hooks(0x60609c4);
  f_0605FB7C(0x83,0x100000);
  (*(volatile u32 *)0x0606127C) = x006_map_model_new(0);
  if ((*(volatile u32 *)0x0606127C) == 0) {
    s1st_debug_print(0x605ec8c,10,10);
  }
  else {
    *(undefined1 *)((*(volatile u32 *)0x0606127C) + 0x5c) = 0;
  }
  iVar2 = 0;
  pwVar1 = (word *)0x6061288;
  do {
    *pwVar1 = 0x4210;
    iVar2 = iVar2 + 1;
    pwVar1 = pwVar1 + 1;
  } while (iVar2 < 4);
  iVar2 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x06061280) = s1st_vdp1_slot_alloc(iVar2,8,8,2,0x6061288,0);
  f_0605FE64(0x94,(*(volatile u32 *)0x06061280));
  f_0605FE64(0x95,(*(volatile u32 *)0x06061280));
  f_0605FE64(0xa3,(*(volatile u32 *)0x06061280));
  f_0605FE64(0x96,(*(volatile u32 *)0x06061280));
  f_0605FE64(0x97,(*(volatile u32 *)0x06061280));
  f_0605FE64(0x98,(*(volatile u32 *)0x06061280));
  f_0605FE64(0x99,(*(volatile u32 *)0x06061280));
  f_06060284(0x60609d4);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x022_actor_balloon ((s32 (*)())0x06070474)
void f_0605E08C(void);

ORIG(0x0605E08C) void f_0605E08C(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x437);
  if ((iVar1 == 0) || (iVar1 = x002_flag_test(0x38b), iVar1 != 0)) {
    x002_prefetch_exit(1);
    x002_cutscene_begin();
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
    f_0605F9E4(0x89,0x60611a0);
    f_0605F9E4(0x8a,0x60611d0);
    f_0605FA5C(0x8a);
    x022_actor_set_speed(0,0x20000,0x10000);
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x3c00000,0x2880000);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  }
  else {
    x002_prefetch_exit(5);
    x002_cutscene_begin();
    iVar1 = (*(volatile u32 *)0x0603CA80);
    *(word *)((*(volatile u32 *)0x0603CA80) + 0x14) = 0x5555;
    *(word *)(iVar1 + 2) = 0x8000;
    x022_wait(0x1e);
    x022_actor_set_pos(10,0x30b0000,0x3390000);
    x022_actor_run_script(10,0x6060f74);
    x022_actor_wait_script(10);
    (*(volatile u32 *)0x06023B04) = 0x96a;
    x022_say(10,0x80);
    x022_wait(0x1e);
    x022_actor_balloon(0,0);
    x022_wait(10);
    x022_actor_turn_toward(0,10);
    x022_wait(10);
    iVar1 = x022_actor_get(0);
    if (iVar1 != 0) {
      x022_actor_set_pos(3,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
    }
    x022_actor_set_anim(3,2);
    x022_actor_walk_to(3,0x3e10000,0x2d80000);
    x022_actor_wait_move(3);
    x022_actor_set_anim(3,1);
    x022_actor_turn_toward(3,10);
    x022_wait(10);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
    x022_wait(0x1e);
    x022_actor_set_pos(7,0x3f90000,0x3760000);
    x022_actor_turn_toward(7,10);
    x022_actors_face_each_other(0,3);
    x022_wait(0x14);
    x022_actor_turn_toward(0,10);
    x022_actor_turn_toward(3,10);
    x022_wait(0x14);
    x022_say(3,0x80);
    x022_wait(10);
    x022_actor_set_anim(10,4);
    x022_actor_wait_anim(10);
    x022_wait(10);
    x022_say(10,0x80);
    x022_wait(10);
    x022_actor_boing(0,1);
    x022_actor_boing(3,1);
    x022_wait(0x14);
    x022_say(3,0x80);
    x022_wait(10);
    x022_actor_set_anim(10,3);
    x022_actor_wait_anim(10);
    x022_wait(10);
    x022_say(10,0x80);
    x022_wait(10);
    x022_say(7,0x80);
    x022_wait(10);
    x022_actor_balloon(0,0);
    x022_actor_balloon(3,0);
    x022_actor_balloon(10,0);
    x022_wait(10);
    x022_actor_turn_toward(0,7);
    x022_actor_turn_toward(3,7);
    x022_actor_turn_toward(10,7);
    x022_wait(10);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x5000;
    x022_camera_move(0x37c0000,-1,0x3430000,1);
    x022_wait(0x1e);
    x022_actor_set_anim(10,4);
    x022_actor_wait_anim(10);
    x022_wait(10);
    x022_say(10,0x80);
    x022_wait(0x14);
    x022_actor_boing(0,1);
    x022_wait(0xf);
    x022_say(0,0x80);
    x022_wait(10);
    x022_actor_turn_toward(7,0);
    x022_wait(10);
    x022_actor_set_anim(7,4);
    x022_actor_wait_anim(7);
    x022_wait(10);
    x022_say(7,0x80);
    x022_wait(10);
    x022_actor_turn_toward(7,10);
    x022_wait(10);
    x022_actor_set_anim(7,4);
    x022_actor_wait_anim(7);
    x022_wait(10);
    x022_say(7,0x80);
    x022_wait(10);
    x022_actor_boing(0,1);
    x022_actor_boing(3,1);
    x022_wait(0xf);
    x022_actor_turn_toward(7,0);
    x022_actors_face_each_other(0,3);
    x022_wait(0x14);
    x022_actor_turn_toward(0,7);
    x022_actor_turn_toward(3,7);
    x022_wait(10);
    x022_say(3,0x80);
    x022_wait(10);
    x022_actor_set_anim(7,4);
    x022_actor_wait_anim(7);
    x022_wait(0xf);
    x022_actor_turn_toward(7,10);
    x022_actor_turn_toward(0,10);
    x022_actor_turn_toward(3,10);
    x022_wait(10);
    x022_actor_set_anim(10,4);
    x022_actor_wait_anim(10);
    x022_say(10,0x80);
    x022_wait(10);
    x022_actor_set_anim(7,3);
    x022_actor_wait_anim(7);
    x022_wait(10);
    x022_actor_set_anim(10,3);
    x022_actor_wait_anim(10);
    x022_wait(10);
    x022_say(10,0x80);
    x022_wait(10);
    x022_actor_boing(7,1);
    x022_wait(10);
    x022_actor_set_anim(7,3);
    x022_actor_wait_anim(7);
    x022_wait(0x14);
    x022_actor_boing(3,1);
    x022_wait(10);
    x022_actor_set_anim(3,4);
    x022_actor_wait_anim(3);
    x022_actor_set_anim(3,4);
    x022_actor_wait_anim(3);
    x022_wait(10);
    x022_actor_turn_toward(3,7);
    x022_wait(10);
    x022_say(3,0x80);
    x022_wait(10);
    x022_actor_turn_toward(7,3);
    x022_wait(10);
    x022_actor_set_anim(7,4);
    x022_actor_wait_anim(7);
    x022_wait(10);
    x022_say(7,0x80);
    x022_wait(10);
    x022_actor_turn_toward(10,7);
    x022_wait(10);
    x022_actor_set_anim(10,4);
    x022_actor_wait_anim(10);
    x022_wait(10);
    x022_say(10,0x80);
    s1st_sound_cmd(0x23);
    s1st_load_wait();
    x022_actor_balloon(7,0);
    x022_actor_balloon(10,0);
    x022_actor_balloon(3,0);
    x022_actor_boing(7,1);
    x022_actor_boing(10,1);
    x022_actor_boing(3,1);
    x022_wait(0x14);
    x022_actor_run_script(7,0x6060de0);
    x022_wait(0xf);
    x022_actor_run_script(10,0x6060de0);
    x022_wait(0xf);
    x022_actor_run_script(3,0x6060de0);
    x022_actor_wait_script(3);
    x022_wait(0x1e);
    x022_actor_turn_toward(0,3);
    x022_wait(0xf);
    x022_say(0,0x80);
    x022_wait(10);
    x022_actor_turn_toward(3,0);
    x022_wait(10);
    x022_actor_set_anim(3,3);
    x022_actor_wait_anim(3);
    x022_wait(0x14);
    x022_say(3,0x80);
    x022_wait(0x28);
    x022_actor_set_pos(0x3d,0x3b30000,0x2080000);
    x022_actor_set_pos(1,0x3d30000,0x1e80000);
    x022_say(1,0x80);
    x022_wait(0x14);
    x022_actor_set_anim(0x3d,2);
    x022_actor_walk_to(0x3d,0x3b30000,0x2760000);
    x022_actor_set_anim(1,2);
    x022_actor_walk_to(1,0x3d30000,0x2760000);
    x022_actor_wait_move(1);
    x022_actor_set_anim(1,1);
    f_0605F9E4(0x89,0x60611d0);
    f_0605F9E4(0x8a,0x60611a0);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x9000;
    x022_camera_move(0x38a0000,-1,0x3650000,1);
    x022_camera_wait();
    x022_actor_balloon(0,0);
    x022_actor_balloon(3,0);
    x022_actor_boing(0,1);
    x022_actor_boing(3,1);
    x022_wait(10);
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x38d0000,0x2e80000);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    x022_actor_turn_toward(0,0x3d);
    x022_actor_turn_toward(3,0x3d);
    x022_wait(0x1e);
    x022_actor_set_anim(0x3d,3);
    x022_actor_set_anim(1,3);
    x022_actor_wait_anim(1);
    x022_wait(0xf);
    x022_say(1,0x80);
    x022_wait(10);
    x022_actor_set_anim(0x3d,4);
    x022_actor_wait_anim(0x3d);
    x022_wait(10);
    x022_say(0x3d,0x80);
    x022_wait(10);
    x022_actor_set_anim(0x3d,2);
    x022_actor_walk_to(0x3d,0x3b30000,0x2aa0000);
    x022_actor_set_anim(1,2);
    x022_actor_walk_to(1,0x3d30000,0x2aa0000);
    x022_actor_wait_move(1);
    x022_actor_set_anim(1,1);
    x022_wait(10);
    x022_actor_turn_toward(0,7);
    x022_actor_turn_toward(3,7);
    x022_actor_turn_toward(0x3d,7);
    x022_actor_turn_toward(1,7);
    x022_wait(0x14);
    x022_actor_set_anim(7,3);
    x022_actor_wait_anim(7);
    x022_wait(10);
    x022_actor_turn_to(7,0);
    x022_wait(0x14);
    x022_say(7,0x80);
    x022_wait(10);
    x022_actor_set_anim(10,4);
    x022_actor_wait_anim(10);
    x022_actor_turn_to(10,0);
    x022_wait(0x14);
    x022_actor_balloon(10,0);
    x022_actor_boing(10,1);
    x022_wait(10);
    x022_say(10,0x80);
    x022_wait(5);
    x022_actor_set_pos(0x3e,0x4070000,0x51e0000);
    x022_actor_set_pos(0x3f,0x4600000,0x4fd0000);
    x022_actor_set_pos(0x40,0x48e0000,0x4bb0000);
    x022_actor_set_pos(0x41,0x4780000,0x5190000);
    x022_actor_run_script(0x3e,0x6060544);
    x022_wait(0xf);
    x022_actor_run_script(0x3f,0x6060544);
    x022_wait(0xf);
    x022_actor_run_script(0x40,0x6060544);
    x022_wait(10);
    x022_actor_run_script(0x41,0x6060544);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x2000;
    x022_camera_move(0x41b0000,-1,0x4bd0000,1);
    x022_camera_wait();
    x022_wait(0x5a);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xa000;
    x022_camera_move(0x3e50000,-1,0x3590000,1);
    x022_camera_wait();
    x022_wait(0x14);
    x022_actor_boing(7,1);
    x022_wait(10);
    x022_say(7,0x80);
    x022_wait(10);
    x022_actor_set_anim(10,4);
    x022_actor_wait_anim(10);
    x022_wait(10);
    x022_say(10,0x80);
    x022_wait(10);
    x002_flag_set(0x429);
    x002_force_join(7);
    x002_force_unbench(7);
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 5;
  }
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  return;
}

