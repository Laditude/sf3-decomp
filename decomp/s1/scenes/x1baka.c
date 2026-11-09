/* X1BAKA.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_06060548 ((s32 (*)())FN(0x06060548))
#define f_060605C0 ((s32 (*)())FN(0x060605C0))
void f_0605E094(void);
void f_0605E10C(void);
void f_0605E14C(void);
int f_0605E2D0(void);
void f_0605E33C(void);
undefined4 f_0605E3F0(void);
void f_0605E474(void);
void f_0605E610(void);

ORIG(0x0605E094) void f_0605E094(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3f,0);
  (*(volatile u32 *)0x06023B04) = 0x96c;
  x022_say_keep(0x3f,0x80);
  iVar1 = x022_ask_yes_no(0,0);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x96d;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x96e;
  }
  x022_say(0x3f,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E10C) void f_0605E10C(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x460);
  if ((iVar1 == 0) && (iVar1 = x002_flag_test(0x42f), iVar1 != 0)) {
    f_0605E474();
    x002_flag_set(0x460);
  }
  return;
}

ORIG(0x0605E14C) void f_0605E14C(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x462);
  if ((iVar1 == 0) && (iVar1 = x002_flag_test(0x461), iVar1 != 0)) {
    f_0605E610();
    x002_flag_set(0x462);
  }
  else {
    x002_cutscene_begin();
    x022_wait(4);
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0xc00000,0x6000000);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    x022_actor_set_pos(0x4a,0xc00000,0x6000000);
    x022_actor_set_anim(0x4a,2);
    x022_actor_walk_to(0x4a,0x900000,0x6000000);
    x022_actor_wait_move(0x4a);
    x022_actor_set_anim(0x4a,1);
    x022_actors_face_each_other(0,0x4a);
    (*(volatile u32 *)0x06023B04) = 0x966;
    x022_say_keep(0x4a,0x80);
    iVar1 = x022_ask_yes_no(0,0);
    if (iVar1 == 0) {
      iVar1 = x002_flag_test(0x38e);
      if (iVar1 == 0) {
        (*(volatile u32 *)0x06023B04) = 0x967;
      }
      else {
        (*(volatile u32 *)0x06023B04) = 0x969;
      }
      x022_say(0x4a,0x80);
      *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
    }
    else {
      (*(volatile u32 *)0x06023B04) = 0x968;
      x022_say(0x4a,0x80);
      x022_actor_set_anim(0x4a,2);
      x022_actor_walk_to(0x4a,0xc00000,0x6000000);
      x022_actor_wait_move(0x4a);
      x022_actor_set_anim(0x4a,1);
      x022_actor_set_pos(0x4a,0x10000000,0x10000000);
    }
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E2D0) int f_0605E2D0(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x970;
  x022_actor_run_script(0x41,0x6061668);
  x022_actor_turn_toward(0x41,0);
  x022_say(0x41,0x80);
  x022_actor_run_script_tgt(0x41,0x10042,0x6061794);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E33C) void f_0605E33C(void)
{
  x002_cutscene_begin();
  x002_prefetch_exit(6);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xe000;
  s1st_sound_cmd(0x234);
  f_06060548(0x3b,0x6061e14);
  f_060605C0(0x3b);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x1000000,0x6a00000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 6;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E3F0) undefined4 f_0605E3F0(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x460);
  if ((iVar1 == 0) && (iVar1 = x002_flag_test(0x42f), iVar1 != 0)) {
    x022_actor_set_pos(0xf,0x2d00000,0x7700000);
  }
  x022_actor_run_script_tgt(0x41,0x10042,0x6061794);
  return 0;
}

ORIG(0x0605E474) void f_0605E474(void)
{
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x974;
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x1000;
  x022_wait(4);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x2d00000,0x7400000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x022_actor_turn_toward(0,0xf);
  x022_wait(0xf);
  x022_actor_turn_toward(0xf,0);
  x022_wait(0xf);
  x022_say(0xf,0x80);
  x022_wait(0x1e);
  x022_actor_run_script(0xf,0x6060d98);
  x022_actor_wait_script(0xf);
  x022_say(0xf,0x80);
  x022_wait(0x1e);
  x022_actor_run_script(0xf,0x6060d98);
  x022_actor_wait_script(0xf);
  x022_say(0xf,0x80);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x2f00000,0x7500000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x022_actor_turn_toward(0,0xf);
  x022_wait(0x1e);
  x022_actor_run_script(0xf,0x6060f10);
  x022_actor_wait_script(0xf);
  x022_wait(0xf);
  x022_actor_turn_toward(0xf,0);
  x022_say(0xf,0x80);
  x022_wait(0xf);
  x022_actor_turn_to(0xf,-0x8000);
  x022_wait(0x1e);
  x022_actor_run_script(0xf,0x6060f94);
  x022_actor_wait_script(0xf);
  x022_wait(0xf);
  x022_actor_turn_to(0xf,-0x4000);
  x022_wait(0xf);
  x022_actor_run_script(0xf,0x606104c);
  x022_actor_wait_script(0xf);
  x022_actor_set_pos(0xf,0x10000000,0x10000000);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E610) void f_0605E610(void)
{
  x002_cutscene_begin();
  x022_load_char_sprites(0x6061610,0x278000);
  (*(volatile u32 *)0x06023B04) = 0x97d;
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xd000;
  x022_say(0xc,0x80);
  x022_actor_set_pos(0xc,0x1f00000,0x6d00000);
  x022_camera_follow(0xc,1);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x1000;
  x022_camera_wait();
  x022_wait(0x5a);
  x022_actor_set_pos(0,0xb00000,0x5f00000);
  x022_actor_turn_to(0,-0x4000);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xd000;
  x022_actor_run_script(0xc,0x6061208);
  x022_actor_wait_script(0xc);
  x022_actor_set_anim(0xc,1);
  x022_actor_turn_toward(0,0xc);
  x022_actor_set_pos(0x4a,0xb00000,0x5f00000);
  x022_actor_set_anim(0x4a,2);
  x022_actor_walk_to(0x4a,0xb00000,0x5d00000);
  x022_actor_wait_move(0x4a);
  x022_actor_set_anim(0x4a,1);
  x022_actor_turn_toward(0x4a,0xc);
  s1st_load_wait();
  x022_actors_add(0x60614a8);
  x022_actor_set_pos(1,0xb00000,0x5f00000);
  x022_actor_set_anim(1,2);
  x022_actor_walk_to(1,0x900000,0x5f00000);
  x022_actor_wait_move(1);
  x022_actor_set_anim(1,1);
  x022_actor_turn_toward(1,0xc);
  x022_say(1,0x80);
  x022_actor_turn_toward(0,1);
  x022_say(0,0x80);
  x022_actor_turn_toward(1,0);
  x022_actor_set_anim(1,3);
  x022_actor_wait_anim(1);
  x022_wait(0xf);
  x022_actor_turn_toward(0,0xc);
  x022_actor_turn_toward(1,0xc);
  x022_wait(0xf);
  x022_actor_boing(0xc,2);
  x022_say(0xc,0x80);
  x022_actor_boing(0,1);
  x022_actor_boing(1,1);
  x022_wait(0x1e);
  x022_actors_face_each_other(0,1);
  x022_wait(0x1e);
  x022_actor_turn_toward(0,0xc);
  x022_actor_turn_toward(1,0xc);
  x022_say(1,0x80);
  x022_actor_boing(0xc,2);
  x022_actor_turn_toward(0x4a,1);
  x022_wait(0xf);
  x022_actor_turn_toward(1,0x4a);
  x022_actor_turn_toward(0,0x4a);
  x022_wait(0xf);
  x022_actor_set_anim(0x4a,4);
  x022_actor_wait_anim(0x4a);
  x022_wait(0xf);
  x022_actor_set_anim(1,3);
  x022_actor_set_anim(0,3);
  x022_actor_wait_anim(0);
  x022_wait(0xf);
  x022_actor_turn_toward(0x4a,0xc);
  x022_actor_set_anim(0x4a,3);
  x022_actor_wait_anim(0x4a);
  x022_say(0x4a,0x80);
  (*(code *)0x27180e0)(0xc,1);
  x022_actor_set_anim(0,3);
  x022_actor_wait_anim(0);
  x022_wait(0xf);
  x022_actor_boing(1,2);
  x022_actor_set_anim(1,3);
  x022_actor_wait_anim(1);
  x022_wait(0xf);
  x022_actor_set_anim(0x4a,3);
  x022_actor_wait_anim(0x4a);
  x022_wait(0xf);
  x022_actor_turn_toward(0x4a,0);
  x022_say(0x4a,0x80);
  x022_wait(0xf);
  x022_actor_set_anim(0,3);
  x022_actor_set_anim(1,3);
  x022_actor_set_anim(0x4a,3);
  x022_actor_wait_anim(0x4a);
  x022_wait(0xf);
  x022_actor_set_anim(0x4a,2);
  x022_actor_walk_to(0x4a,0xb00000,0x5f00000);
  x022_actor_wait_move(0x4a);
  x022_actor_set_anim(0x4a,1);
  x022_actor_set_pos(0x4a,0x10000000,0x10000000);
  x022_actor_set_anim(1,2);
  x022_actor_walk_to(1,0xb00000,0x5f00000);
  x022_actor_wait_move(1);
  x022_actor_set_anim(1,1);
  x022_actor_set_pos(1,0x10000000,0x10000000);
  x022_actor_set_anim(0xc,2);
  x022_actor_walk_to(0xc,0xb00000,0x5f00000);
  x022_actor_wait_move(0xc);
  x022_actor_set_anim(0xc,1);
  x022_actor_set_pos(0xc,0x10000000,0x10000000);
  x002_cutscene_end();
  return;
}

