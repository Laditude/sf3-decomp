/* X1OHCAVE.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_cos ((s32 (*)())FN1ST(0x060057E0))
#define s1st_tex_addr ((s32 (*)())FN1ST(0x06013BEC))
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define f_0605FBB0 ((s32 (*)())FN(0x0605FBB0))
#define f_0605FC48 ((s32 (*)())FN(0x0605FC48))
#define f_0605FCC0 ((s32 (*)())FN(0x0605FCC0))
#define f_060618D4 ((s32 (*)())FN(0x060618D4))
undefined4 f_0605E06C(void);
int f_0605E0C8(void);
void f_0605E114(void);
void f_0605EDF8(int param_1);
void f_06061EFC(int *param_1,uint param_2);
void f_06062034(undefined4 param_1,uint param_2);
void f_060624BC(char param_1);

ORIG(0x0605E06C) undefined4 f_0605E06C(void)
{
  int iVar1;
  
  x002_flag_clear(0x12f);
  iVar1 = f_0605FBB0(0x66);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x002_flag_test(0xc5c);
  if (iVar1 == 0) {
    f_0605E0C8();
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 0) {
    f_060618D4();
  }
  return 0;
}

ORIG(0x0605E0C8) int f_0605E0C8(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_load_char_sprites(0x60626fc,0x233000);
  s1st_load_wait();
  x022_actors_add(0x6062684);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E114) void f_0605E114(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = (*(volatile u32 *)0x0603CA80);
  (*(volatile u32 *)0x06023B04) = 0x96c;
  *(word *)((*(volatile u32 *)0x0603CA80) + 0x14) = 0x1000;
  *(word *)(iVar1 + 2) = 0x38e;
  x022_camera_move(0x3400000,-1,0x6970000,1);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x3400000,0x6880000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  x022_actor_turn_to(7,0);
  x022_wait(0xf);
  x022_say(0x3d,0x200);
  x022_actor_set_speed(0x1f,0x20000,0x10000);
  x022_actor_set_speed(0x3e,0x30000,0x10000);
  x022_actor_set_speed(0x20,0x30000,0x10000);
  x022_actor_set_speed(0x28,0x30000,0x10000);
  x022_actor_set_speed(0x2b,0x30000,0x10000);
  iVar1 = x022_actor_get(7);
  if (iVar1 != 0) {
    x022_actor_set_pos(0x1f,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
  }
  iVar1 = x022_actor_get(7);
  if (iVar1 != 0) {
    x022_actor_set_pos(0x3e,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
  }
  iVar1 = x022_actor_get(7);
  if (iVar1 != 0) {
    x022_actor_set_pos(0x20,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
  }
  iVar1 = x022_actor_get(7);
  if (iVar1 != 0) {
    x022_actor_set_pos(0x28,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
  }
  iVar1 = x022_actor_get(7);
  if (iVar1 != 0) {
    x022_actor_set_pos(0x2b,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
  }
  x022_actor_set_anim(0x1f,2);
  x022_actor_walk_to(0x1f,0x3200000,0x6820000);
  x022_actor_set_anim(0x3e,2);
  x022_actor_walk_to(0x3e,0x3600000,0x6820000);
  x022_actor_set_anim(0x20,2);
  x022_actor_walk_to(0x20,0x3400000,0x6620000);
  x022_actor_set_anim(0x28,2);
  x022_actor_walk_to(0x28,0x3100000,0x6620000);
  x022_actor_set_anim(0x2b,2);
  x022_actor_walk_to(0x2b,0x3700000,0x6620000);
  x022_actor_wait_move(0x2b);
  x022_actor_set_anim(0x2b,1);
  x022_actor_set_anim(0x1f,1);
  x022_actor_set_anim(0x3e,1);
  x022_actor_set_anim(0x20,1);
  x022_actor_set_anim(0x28,1);
  x022_actor_run_script_tgt(0x1f,0x1003d,0x6062d30);
  x022_actor_run_script_tgt(0x3e,0x1003d,0x6062d30);
  x022_actor_run_script_tgt(0x20,0x1003d,0x6062d30);
  x022_actor_run_script_tgt(0x28,0x1003d,0x6062d30);
  x022_actor_run_script_tgt(0x2b,0x1003d,0x6062d30);
  x022_wait(0x14);
  x022_actor_run_script(0x1f,0x6062a24);
  x022_actor_run_script(0x3e,0x6062a24);
  x022_actor_run_script(0x20,0x6062a24);
  x022_actor_run_script(0x28,0x6062a24);
  x022_actor_run_script(0x2b,0x6062a24);
  x022_actor_set_anim(0x3e,3);
  x022_say(0x3e,0x80);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_actor_wait_script(0x3d);
  x022_wait(0x14);
  x022_say(0x3d,0x200);
  x022_wait(10);
  x022_actor_set_anim(0x3e,3);
  x022_say(0x3e,0x80);
  x022_wait(10);
  x022_actor_turn_to(0x3d,-0x8000);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_actor_run_script_tgt(7,0x1003e,0x6062d30);
  x022_actor_run_script_tgt(0x1f,0x1003e,0x6062d30);
  x022_actor_run_script_tgt(0x20,0x1003e,0x6062d30);
  x022_actor_run_script_tgt(0x28,0x1003e,0x6062d30);
  x022_actor_run_script_tgt(0x2b,0x1003e,0x6062d30);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_actor_run_script(7,0x6062a24);
  x022_actor_run_script(0x1f,0x6062a24);
  x022_actor_run_script(0x20,0x6062a24);
  x022_actor_run_script(0x28,0x6062a24);
  x022_actor_run_script(0x2b,0x6062a24);
  x022_wait(0xf);
  x022_actor_set_anim(0x3d,3);
  x022_say(0x3d,0x80);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_actor_boing(0x20,2);
  x022_actor_wait_script(0x20);
  x022_wait(10);
  x022_actor_turn_toward(0x20,0x3d);
  x022_wait(0xf);
  x022_actor_turn_toward(0x20,0x3e);
  x022_wait(0xf);
  x022_actor_turn_toward(0x20,0x3d);
  x022_wait(0x14);
  x022_actor_turn_toward(0x20,0x3e);
  x022_say(0x20,0x80);
  x022_wait(10);
  x022_actor_run_script_tgt(7,0x1003d,0x6062d30);
  x022_actor_run_script_tgt(0x1f,0x1003d,0x6062d30);
  x022_actor_run_script_tgt(0x20,0x1003d,0x6062d30);
  x022_actor_run_script_tgt(0x28,0x1003d,0x6062d30);
  x022_actor_run_script_tgt(0x2b,0x1003d,0x6062d30);
  x022_wait(10);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_set_anim(0x3e,4);
  x022_actor_run_script(7,0x6062a24);
  x022_actor_run_script(0x1f,0x6062a24);
  x022_actor_run_script(0x20,0x6062a24);
  x022_actor_run_script(0x28,0x6062a24);
  x022_actor_run_script(0x2b,0x6062a24);
  x022_say(0x3e,0x80);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_actor_wait_script(0x3d);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x3e,3);
  x022_say(0x3e,0x80);
  x022_wait(10);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_wait(0x14);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_wait(5);
  x022_actors_face_each_other(7,0x1f);
  x022_wait(0x14);
  x022_actor_turn_toward(7,0x3d);
  x022_actor_turn_toward(0x1f,0x3d);
  x022_wait(10);
  x022_actor_boing(0x1f,1);
  x022_actor_wait_script(0x1f);
  x022_wait(0x14);
  x022_say(0x1f,0x80);
  x022_wait(0x1e);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_wait(0xf);
  iVar1 = x022_actor_get(0x3d);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x3600000,0x6d80000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d,1);
  x022_wait(1);
  iVar1 = x022_actor_get(0x3d);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
  x022_actor_turn_to(0x3d,-0x4000);
  x022_wait(0x14);
  s1st_sound_cmd(0x213);
  x022_actor_sprite_mode(0x3d,1);
  iVar1 = f_0605FBB0(0x66);
  *(undefined1 *)(iVar1 + 0x5c) = 3;
  f_0605FC48(0x66,0x6062774);
  x022_wait(0x3c);
  x022_actor_sprite_mode(0x3d,0);
  x022_actor_turn_toward(0x3d,0x1f);
  x022_wait(0x14);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_boing(0x1f,1);
  x022_actor_wait_script(0x1f);
  x022_wait(0xf);
  x022_actors_face_each_other(7,0x1f);
  x022_wait(0x14);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_wait(10);
  x022_actor_set_anim(0x1f,3);
  x022_actor_wait_anim(0x1f);
  x022_actor_turn_toward(0x1f,0x3d);
  x022_wait(10);
  x022_actor_set_anim(0x1f,2);
  x022_actor_walk_to(0x1f,0x3300000,0x6a20000);
  x022_actor_wait_move(0x1f);
  x022_actor_set_anim(0x1f,1);
  x022_actor_turn_to(7,0);
  x022_wait(0x14);
  x022_actor_boing(0x1f,1);
  x022_actor_wait_script(0x1f);
  x022_wait(10);
  x022_actor_set_anim(0x1f,3);
  x022_actor_wait_anim(0x1f);
  x022_wait(10);
  x022_actor_set_anim(0x1f,2);
  x022_actor_walk_to(0x1f,0x3400000,0x6a80000);
  x022_actor_wait_move(0x1f);
  x022_actor_set_anim(0x1f,1);
  x022_actor_turn_to(0x1f,0);
  x022_wait(0xf);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_turn_to(0x3d,-0x4000);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xb800;
  x022_camera_move(0x33e0000,-1,0x6cc0000,1);
  x022_wait(0x14);
  x022_actor_set_anim(0x1f,3);
  x022_actor_wait_anim(0x1f);
  x022_actor_set_anim(0x1f,2);
  x022_actor_walk_to(0x1f,0x3400000,0x6d80000);
  x022_actor_wait_move(0x1f);
  x022_actor_set_anim(0x1f,1);
  s1st_sound_cmd(0x24b);
  (*(volatile u32 *)0x06023AF4) = 3;
  x022_fade_color(0x3c,0xff,200);
  s1st_fade_wait();
  s1st_sound_cmd(0x265);
  f_060624BC(1);
  s1st_wait_frames(2);
  x022_fade_color(0,0,0);
  s1st_fade_wait();
  x022_wait(0x1e);
  x022_actor_balloon(7,0);
  x022_actor_balloon(0x20,0);
  x022_actor_balloon(0x1f,0);
  x022_actor_balloon(0x28,0);
  x022_actor_balloon(0x2b,0);
  x022_wait(0x78);
  x022_actor_set_anim(0x2b,3);
  x022_say(0x2b,0x80);
  x022_actor_boing(0x28,2);
  x022_actor_wait_script(0x28);
  x022_say(0x28,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x3d,0x3e);
  x022_wait(10);
  x022_actor_turn_toward(0x3e,0x3d);
  x022_wait(0x14);
  iVar1 = x022_actor_get(0x1f);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
  x022_actor_set_anim(0x1f,2);
  x022_actor_walk_to(0x1f,0x3400000,0x6b80000);
  x022_actor_wait_move(0x1f);
  x022_actor_set_anim(0x1f,1);
  x022_wait(1);
  iVar1 = x022_actor_get(0x1f);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
  s1st_sound_cmd(0xfb);
  s1st_wait_frames(2);
  s1st_sound_cmd(0x212);
  f_060624BC(0);
  f_0605FC48(0x66,0x6062804);
  f_0605FCC0(0x66);
  x022_wait(0x14);
  x022_actor_turn_toward(0x1f,0x3d);
  x022_wait(0xf);
  x022_actor_boing(0x1f,1);
  x022_actor_wait_script(0x1f);
  x022_wait(10);
  x022_actor_turn_toward(0x1f,0x3e);
  x022_say(0x1f,0x80);
  x022_wait(10);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xab66;
  x022_camera_move(0x3460000,-1,0x6950000,1);
  x022_camera_wait();
  x022_wait(0x1e);
  x022_actor_turn_toward(0x3e,0x1f);
  x022_wait(0x14);
  x022_actor_run_script_tgt(0x3e,0x1003d,0x6062d30);
  x022_actor_run_script_tgt(0x1f,0x1003d,0x6062d30);
  x022_wait(0xf);
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x3400000,0x6d80000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d,1);
  x022_actor_turn_to(0x3d,-0x8000);
  x022_wait(0x14);
  x022_actor_run_script(0x3e,0x6062a24);
  x022_actor_run_script(0x1f,0x6062a24);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_boing(0x1f,2);
  x022_actor_wait_script(0x1f);
  x022_wait(10);
  x022_actor_turn_to(0x1f,-0x8000);
  x022_wait(0x14);
  x022_actor_balloon(0x1f,8);
  x022_wait(0x28);
  x022_say(0x1f,0x80);
  x022_actor_boing(7,2);
  x022_actor_boing(0x20,2);
  x022_actor_boing(0x28,2);
  x022_actor_boing(0x2b,2);
  x022_actor_wait_script(0x2b);
  x022_wait(0x14);
  x022_actor_boing(0x3d,2);
  x022_actor_wait_script(0x3d);
  x022_wait(10);
  x022_actor_set_anim(0x3d,4);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_boing(0x1f,1);
  x022_actor_wait_script(0x1f);
  x022_wait(0x14);
  x022_actor_turn_toward(0x1f,0x3d);
  x022_actor_balloon(0x1f,7);
  x022_wait(0x28);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x1f,0x3e);
  x022_wait(0xf);
  x022_say(0x1f,0x80);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x1f,0x3d);
  x022_wait(0xf);
  x022_say(0x1f,0x80);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_turn_toward(0x1f,0x3e);
  x022_wait(10);
  x022_actor_boing(0x1f,1);
  x022_actor_wait_script(0x1f);
  x022_say(0x1f,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x3e,4);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_boing(7,2);
  x022_actor_wait_script(7);
  x022_wait(10);
  x022_actor_turn_toward(7,0x3e);
  x022_say(7,0x80);
  x022_actor_turn_toward(0x3e,7);
  x022_wait(10);
  x022_actor_set_anim(0x3e,4);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_boing(0x3e,1);
  x022_actor_wait_script(0x3e);
  x022_wait(10);
  x022_actor_turn_toward(0x3e,0x3d);
  x022_wait(0x14);
  x022_say(0x3e,0x80);
  x022_actor_turn_toward(7,0x3d);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_wait(0xf);
  x022_actor_set_anim(0x3d,3);
  x022_say(0x3d,0x80);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_wait(10);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_actor_turn_toward(0x1f,0x3d);
  x022_actor_set_anim(0x1f,3);
  x022_actor_wait_anim(0x1f);
  x022_wait(10);
  x022_actor_turn_toward(0x3d,0x1f);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_wait(0x14);
  x022_actor_turn_toward(0x1f,0x3e);
  x022_wait(0x14);
  x022_actor_set_anim(0x1f,2);
  x022_actor_walk_to(0x1f,0x3600000,0x6980000);
  x022_actor_wait_move(0x1f);
  x022_actor_set_anim(0x1f,1);
  x022_actor_turn_toward(0x1f,0x3e);
  x022_wait(10);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_wait(0xf);
  x022_say(0x3e,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x1f,3);
  x022_actor_wait_anim(0x1f);
  x022_say(0x1f,0x80);
  x022_actor_turn_toward(0x3d,0x1f);
  x022_actor_set_anim(0x3d,3);
  x022_say(0x3d,0x80);
  x022_actor_turn_toward(0x3e,7);
  x022_wait(0xf);
  x022_actor_turn_toward(7,0x3e);
  x022_wait(0x14);
  x022_say(0x3e,0x80);
  x022_wait(10);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_wait(10);
  x022_actor_set_anim(0x1f,3);
  x022_actor_set_anim(0x20,3);
  x022_actor_set_anim(0x28,3);
  x022_actor_set_anim(0x2b,3);
  x022_actor_wait_anim(0x2b);
  x022_wait(10);
  x022_actor_run_script(0x20,0x6062710);
  x022_actor_run_script(0x28,0x6062710);
  x022_actor_run_script(0x2b,0x6062710);
  x022_actor_wait_script(0x2b);
  x022_wait(0x14);
  x022_actor_run_script(0x1f,0x6062710);
  x022_actor_wait_script(0x1f);
  x022_wait(10);
  x022_actor_run_script(0x3e,0x6062710);
  x022_actor_wait_script(0x3e);
  x002_flag_set(0xc5c);
  x002_cutscene_end();
  return;
}

ORIG(0x0605EDF8) void f_0605EDF8(int param_1)
{
  int iVar1;
  short *psVar2;
  
  psVar2 = (short *)(param_1 + 0x68);
  iVar1 = s1st_cos((int)*psVar2);
  *(dword *)(param_1 + 0x10) = iVar1 * 8 - 0x480000;
  *psVar2 = *psVar2 + 0x16c;
  return;
}

ORIG(0x06061EFC) void f_06061EFC(int *param_1,uint param_2)
{
  int iVar1;
  int iVar2;
  word wVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int a1;
  
  iVar6 = param_1[8];
  iVar7 = param_1[9];
  if (param_2 == 0) {
    for (iVar5 = 0; iVar5 < iVar6 * iVar7; iVar5 = iVar5 + 1) {
      iVar4 = s1st_rand16();
      *(ushort *)(*param_1 + iVar5 * 4) = ((ushort)iVar4 & 0x3ff) - 2000;
      *(undefined2 *)(*param_1 + iVar5 * 4 + 2) = 0;
    }
    for (iVar5 = 0; iVar5 < iVar6 * iVar7; iVar5 = iVar5 + 1) {
      iVar4 = iVar5 * 4;
      *(word *)(iVar4 + param_1[5]) = 0xff;
      wVar3 = 200;
      if ((*(volatile u8 *)0x060638E4) == '\0') {
        wVar3 = 0x50;
      }
      *(word *)(param_1[5] + iVar4 + 2) = wVar3;
      if ((iVar5 < iVar6) || (iVar6 * (iVar7 + -1) <= iVar5)) {
        *(word *)(param_1[5] + iVar4 + 2) = 0xb4;
        *(word *)(iVar4 + param_1[5]) = 0xf0;
      }
    }
    *(undefined2 *)param_1[5] = 0;
    *(undefined2 *)(param_1[5] + 2) = 0x10;
    iVar6 = iVar6 * iVar7 * 4;
    *(undefined2 *)(param_1[5] + iVar6 + -4) = 0;
    *(undefined2 *)(iVar6 + param_1[5] + -2) = 0x10;
  }
  else {
    iVar5 = 0;
    if ((param_2 & 1) == 0) {
      do {
        iVar5 = iVar5 + 1;
        iVar4 = s1st_rand16();
        a1 = iVar6 * iVar7;
        iVar1 = s1st___sdivsi3(iVar4,a1);
        iVar2 = s1st_rand16();
        *(ushort *)((iVar4 - iVar1 * a1) * 4 + *param_1 + 2) = ((ushort)iVar2 & 0x1f) * 0x80 - 0x7c0
        ;
      } while (iVar5 < 2);
    }
  }
  return;
}

ORIG(0x06062034) void f_06062034(undefined4 param_1,uint param_2)
{
  (*(volatile u32 *)0x060660D8) =
       param_2 + ((int)param_2 / 0x18 + ((int)param_2 >> 0x1f) + (uint)((param_2 & 0x80000000) != 0)
                 ) * -0x18;
  (*(volatile u32 *)0x060660B4) = (*(volatile u32 *)0x0606397C);
  (*(volatile u32 *)0x060660B8) = (*(volatile u32 *)0x060660D8) * 0x30 + (*(volatile u32 *)0x06063E54);
  (*(volatile u32 *)0x060660C0) = (0x18 - (*(volatile u32 *)0x060660D8)) * 0x18;
  (*(volatile u32 *)0x060660C4) = 0;
  (*(volatile u32 *)0x060660D0) = (*(volatile u32 *)0x06063E54);
  (*(volatile u32 *)0x060660D4) = (*(volatile u32 *)0x06063E54);
  (*(volatile u32 *)0x060660CC) = (*(volatile u32 *)0x0606397C) + (0x17 - (*(volatile u32 *)0x060660D8)) * 0x30;
  (*(volatile u32 *)0x060660D8) = (*(volatile u32 *)0x060660D8) * 0x18;
  (*(volatile u32 *)0x060660DC) = 0;
  (*(volatile u32 *)0x060660E0) = 0;
  (*(volatile u32 *)0x060660E4) = (*(volatile u32 *)0x06063E54);
  (*(volatile u32 *)0x060660E8) = (*(volatile u32 *)0x06063E54);
  (*(volatile u32 *)0x060660BC) = (*(volatile u32 *)0x060660B8);
  (*(volatile u32 *)0x060660EC) = s1st_tex_addr(0x10);
  (*(volatile u32 *)0x060660F0) = 0x240;
  (*(volatile u32 *)0x060660F4) = 1;
  (*(volatile u32 *)0x060660F8) = 0;
  return;
}

ORIG(0x060624BC) void f_060624BC(char param_1)
{
  undefined4 uVar1;
  dword dVar2;
  int iVar3;
  
  iVar3 = 0;
  dVar2 = 0x606609c;
  (*(volatile u8 *)0x060638E4) = param_1;
  do {
    uVar1 = 2;
    if ((*(volatile u8 *)0x060638E4) == '\0') {
      uVar1 = 3;
    }
    *(undefined4 *)(dVar2 + 0x10) = uVar1;
    iVar3 = iVar3 + 1;
    dVar2 = dVar2 + 0x18;
  } while (iVar3 < 9);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_dsp_job_chain ((s32 (*)())FN1ST(0x060152A0))
#define s1st_dsp_job_new ((s32 (*)())FN1ST(0x06015174))
#define f_06061C6C ((s32 (*)())FN(0x06061C6C))
void f_06062104(void);

ORIG(0x06062104) void f_06062104(void)
{
  int iVar1;
  dword a2;
  dword a1;
  uint uVar2;
  
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x06063940) = s1st_vdp1_slot_alloc(iVar1,0x30,0x30,1,0,0x10);
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x0606397C) = s1st_vdp1_slot_alloc(iVar1,0x18,0x18,1,0,0x10);
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x06063E54) = s1st_vdp1_slot_alloc(iVar1,0x18,0x18,1,0,0x10);
  s1st_dsp_job_new(0x11,0x60638e8,FN(0x06061EFC),1);
  s1st_dsp_job_chain(0x22,0x6063910,0);
  s1st_dsp_job_chain(0x22,0x606394c,0);
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x060639E0) = s1st_vdp1_slot_alloc(iVar1,0x30,0x24,1,0,0x10);
  s1st_dsp_job_new(0x11,0x6063988,FN(0x06061EFC),1);
  s1st_dsp_job_chain(0x22,0x60639b0,0);
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x06063A44) = s1st_vdp1_slot_alloc(iVar1,0x30,0xc,1,0,0x10);
  s1st_dsp_job_new(0x11,0x60639ec,FN(0x06061D78),1);
  s1st_dsp_job_chain(0x22,0x6063a14,0);
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x06063AE4) = s1st_vdp1_slot_alloc(iVar1,0x20,0x20,1,0,0x10);
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x06063B20) = s1st_vdp1_slot_alloc(iVar1,0x10,0x10,1,0,0x10);
  s1st_dsp_job_new(0x11,0x6063a8c,FN(0x06061D78),1);
  s1st_dsp_job_chain(0x22,0x6063ab4,0);
  s1st_dsp_job_chain(0x22,0x6063af0,0);
  iVar1 = s1st_vdp1_slot_find_free();
  (*(volatile u32 *)0x06063B84) = s1st_vdp1_slot_alloc(iVar1,0x10,0x30,1,0,0x10);
  s1st_dsp_job_new(0x11,0x6063b2c,FN(0x06061EFC),1);
  s1st_dsp_job_chain(0x22,0x6063b54,0);
  f_06061C6C();
  a1 = 0x606609c;
  (*(volatile u32 *)0x060660A0) = (*(volatile u32 *)0x06063940);
  (*(volatile u32 *)0x0606609C) = s1st_tex_addr(0xe);
  (*(volatile u32 *)0x060660A4) = s1st_tex_addr(0xb);
  (*(volatile u32 *)0x060660A8) = 0x900;
  (*(volatile u32 *)0x060660AC) = 2;
  if ((*(volatile u8 *)0x060638E4) == '\0') {
    (*(volatile u32 *)0x060660AC) = 3;
  }
  (*(volatile u32 *)0x060660B0) = 1;
  (*(volatile u32 *)0x06066100) = (*(volatile u32 *)0x060639E0);
  (*(volatile u32 *)0x060660FC) = s1st_tex_addr(0xd);
  (*(volatile u32 *)0x06066104) = s1st_tex_addr(10);
  (*(volatile u32 *)0x06066104) = (*(volatile u32 *)0x06066104) + 0x480;
  (*(volatile u32 *)0x06066108) = 0x6c0;
  (*(volatile u32 *)0x0606610C) = 2;
  if ((*(volatile u8 *)0x060638E4) == '\0') {
    (*(volatile u32 *)0x0606610C) = 3;
  }
  (*(volatile u32 *)0x06066110) = 1;
  (*(volatile u32 *)0x06066118) = (*(volatile u32 *)0x06063A44);
  (*(volatile u32 *)0x06066114) = s1st_tex_addr(0xc);
  (*(volatile u32 *)0x0606611C) = s1st_tex_addr(10);
  (*(volatile u32 *)0x06066120) = 0x240;
  (*(volatile u32 *)0x06066124) = 2;
  if ((*(volatile u8 *)0x060638E4) == '\0') {
    (*(volatile u32 *)0x06066124) = 3;
  }
  (*(volatile u32 *)0x06066128) = 0;
  (*(volatile u32 *)0x06066130) = (*(volatile u32 *)0x06063AE4);
  (*(volatile u32 *)0x0606612C) = s1st_tex_addr(0x27);
  (*(volatile u32 *)0x06066134) = s1st_tex_addr(6);
  (*(volatile u32 *)0x06066138) = 0x400;
  (*(volatile u32 *)0x0606613C) = 2;
  if ((*(volatile u8 *)0x060638E4) == '\0') {
    (*(volatile u32 *)0x0606613C) = 3;
  }
  (*(volatile u32 *)0x06066140) = 0;
  (*(volatile u32 *)0x06066148) = (*(volatile u32 *)0x06063B20);
  (*(volatile u32 *)0x06066144) = s1st_tex_addr(0x24);
  (*(volatile u32 *)0x0606614C) = s1st_tex_addr(0x22);
  (*(volatile u32 *)0x0606614C) = (*(volatile u32 *)0x0606614C) + 0xa00;
  (*(volatile u32 *)0x06066150) = 0x100;
  (*(volatile u32 *)0x06066154) = 2;
  if ((*(volatile u8 *)0x060638E4) == '\0') {
    (*(volatile u32 *)0x06066154) = 3;
  }
  (*(volatile u32 *)0x06066158) = 1;
  (*(volatile u32 *)0x06066160) = (*(volatile u32 *)0x06063B84);
  (*(volatile u32 *)0x0606615C) = s1st_tex_addr(0x23);
  (*(volatile u32 *)0x06066164) = s1st_tex_addr(0x21);
  (*(volatile u32 *)0x06066168) = 0x300;
  (*(volatile u32 *)0x0606616C) = 2;
  if ((*(volatile u8 *)0x060638E4) == '\0') {
    (*(volatile u32 *)0x0606616C) = 3;
  }
  (*(volatile u32 *)0x06066170) = 0;
  uVar2 = 0;
  do {
    a2 = 0;
    if (uVar2 == 1) {
      a2 = FN(0x06062034);
    }
    s1st_dsp_job_chain(0x33,a1,a2);
    uVar2 = uVar2 + 1;
    a1 = a1 + 0x18;
  } while (uVar2 < 9);
  return;
}

