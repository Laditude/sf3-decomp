/* X1BORO.BIN: the scene's own code (draft from Ghidra by tools/decomp/ghidra2c.py; to be named and read) */
#include "scene.h"
#include "ghidra.h"

#define x006_invalidate_stream ((s32 (*)())0x06043DC0)
#define x006_rebuild_blocks ((s32 (*)())0x06043DB4)
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define x022_caminfo_track_off ((s32 (*)())0x0607030C)
#define FUN_06020df6 ((s32 (*)())0x06020DF6)
#define FUN_06020e00 ((s32 (*)())0x06020E00)
#define FUN_0605ffc4 ((s32 (*)())FN(0x0605FFC4))
#define FUN_060619e0 ((s32 (*)())FN(0x060619E0))
#define f_060616B4 ((s32 (*)())FN(0x060616B4))
#define f_0606185C ((s32 (*)())FN(0x0606185C))
#define f_06061D44 ((s32 (*)())FN(0x06061D44))
#define f_06062144 ((s32 (*)())FN(0x06062144))
undefined4 f_0605E06C(void);
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void f_0605E2D4(void);
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void f_0605EED4(void);
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void f_0605F29C(void);
void f_06060034(void);
void f_06060084(void);

ORIG(0x0605E06C) undefined4 f_0605E06C(void)

{
  int iVar1;
  
  iVar1 = x002_flag_test(0xc51);
  if (iVar1 == 0) {
    f_060616B4(0xf,0x28,0x2a,2,7,3);
    f_06061D44(0xf,0x28,0x2a,2,7,3);
    FUN_060619e0(0xf,0x28,0x2a,2,7,3);
    f_060616B4(0x2a,0x27,0xf,0x28,7,3);
    f_06061D44(0x2a,0x27,0xf,0x28,7,3);
    FUN_060619e0(0x2a,0x27,0xf,0x28,7,3);
    f_060616B4(0x20,8,0x2a,0x27,7,3);
    f_06061D44(0x20,8,0x2a,0x27,7,3);
    FUN_060619e0(0x20,8,0x2a,0x27,7,3);
  }
  iVar1 = x002_flag_test(0xc52);
  if (iVar1 == 0) {
    f_060616B4(0x18,0x26,0x2a,6,4,3);
    f_06061D44(0x18,0x26,0x2a,6,4,3);
    FUN_060619e0(0x18,0x26,0x2a,6,4,3);
    f_060616B4(0x2d,0x33,0x18,0x26,4,3);
    f_06061D44(0x2d,0x33,0x18,0x26,4,3);
    FUN_060619e0(0x2d,0x33,0x18,0x26,4,3);
    f_060616B4(0x20,8,0x2d,0x33,4,3);
    f_06061D44(0x20,8,0x2d,0x33,4,3);
    FUN_060619e0(0x20,8,0x2d,0x33,4,3);
  }
  iVar1 = x002_flag_test(0xc53);
  if (iVar1 == 0) {
    f_060616B4(0x11,0x30,0x2a,10,5,4);
    f_06061D44(0x11,0x30,0x2a,10,5,4);
    FUN_060619e0(0x11,0x30,0x2a,10,5,4);
    f_060616B4(0x38,0x32,0x11,0x30,5,4);
    f_06061D44(0x38,0x32,0x11,0x30,5,4);
    FUN_060619e0(0x38,0x32,0x11,0x30,5,4);
    f_060616B4(0x20,8,0x38,0x32,5,4);
    f_06061D44(0x20,8,0x38,0x32,5,4);
    FUN_060619e0(0x20,8,0x38,0x32,5,4);
  }
  f_0606185C(0x6063b84);
  x006_invalidate_stream();
  x006_rebuild_blocks();
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 0) {
    f_06062144();
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 4) {
    f_0605E2D4();
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 5) {
    f_0605F29C();
  }
  return 0;
}

ORIG(0x0605E2D4) /* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void f_0605E2D4(void)

{
  word *pwVar1;
  int iVar2;
  int iVar3;
  
  x002_cutscene_begin();
  s1st_wait_frames(10);
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  pwVar1 = (*(word *volatile *)0x0603CA80);
  (*(word *volatile *)0x0603CA80)[1] = 0xde96;
  *(*(word *volatile *)0x0603CA20) = *pwVar1;
  (*(word *volatile *)0x0603CA20)[1] = (*(word *volatile *)0x0603CA80)[1];
  x022_camera_move(0x2500000,0xffd00000,0xa90000,0);
  x022_actors_add(0x6063cd4);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_portrait_preload(0x40);
  x022_wait(0x1e);
  (*(volatile u32 *)0x06023B04) = 0x985;
  x022_actor_set_speed(7,0x30000,0x10000);
  x022_actor_set_pos(7,0x2500000,0x180000);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x2500000,0x900000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  x022_say(0x40,0x80);
  x022_actor_set_speed(0x1f,0x40000,0x20000);
  iVar2 = x022_actor_get(7);
  if (iVar2 != 0) {
    x022_actor_set_pos(0x1f,*(int *)(iVar2 + 0xc),*(int *)(iVar2 + 0x14));
  }
  x022_actor_walk_to(0x1f,0x2300000,0x900000);
  x022_actor_set_speed(0x3d,0x40000,0x20000);
  iVar2 = x022_actor_get(7);
  if (iVar2 != 0) {
    x022_actor_set_pos(0x3d,*(int *)(iVar2 + 0xc),*(int *)(iVar2 + 0x14));
  }
  x022_actor_walk_to(0x3d,0x2700000,0x900000);
  x022_actor_set_speed(0x20,0x40000,0x20000);
  iVar2 = x022_actor_get(7);
  if (iVar2 != 0) {
    x022_actor_set_pos(0x20,*(int *)(iVar2 + 0xc),*(int *)(iVar2 + 0x14));
  }
  x022_actor_walk_to(0x20,0x2300000,0x700000);
  x022_actor_set_speed(0x3e,0x40000,0x20000);
  iVar2 = x022_actor_get(7);
  if (iVar2 != 0) {
    x022_actor_set_pos(0x3e,*(int *)(iVar2 + 0xc),*(int *)(iVar2 + 0x14));
  }
  x022_actor_walk_to(0x3e,0x2500000,0x700000);
  x022_actor_set_speed(0x28,0x40000,0x20000);
  iVar2 = x022_actor_get(7);
  if (iVar2 != 0) {
    x022_actor_set_pos(0x28,*(int *)(iVar2 + 0xc),*(int *)(iVar2 + 0x14));
  }
  x022_actor_walk_to(0x28,0x2700000,0x700000);
  x022_actor_set_speed(0x33,0x40000,0x20000);
  iVar2 = x022_actor_get(7);
  if (iVar2 != 0) {
    x022_actor_set_pos(0x33,*(int *)(iVar2 + 0xc),*(int *)(iVar2 + 0x14));
  }
  x022_actor_walk_to(0x33,0x2900000,0x700000);
  x022_actor_wait_move(0x33);
  x022_actor_run_script_arg(0x1f,0,0x60641dc);
  x022_actor_run_script_arg(0x3d,0,0x60641dc);
  x022_actor_run_script_arg(0x20,0,0x60641dc);
  x022_actor_run_script_arg(0x3e,0,0x60641dc);
  x022_actor_run_script_arg(0x28,0,0x60641dc);
  x022_actor_run_script_arg(0x33,0,0x60641dc);
  x022_wait(0x1e);
  x022_actor_run_script(0x1f,0x6063ebc);
  x022_actor_run_script(0x3d,0x6063ebc);
  x022_actor_run_script(0x20,0x6063ebc);
  x022_actor_run_script(0x3e,0x6063ebc);
  x022_actor_run_script(0x28,0x6063ebc);
  x022_actor_run_script(0x33,0x6063ebc);
  x022_actors_face_each_other(7,0x1f);
  x022_actors_face_each_other(0x20,0x3d);
  x022_actors_face_each_other(0x3e,0x28);
  x022_wait(0x14);
  x022_actor_run_script_arg(7,0,0x60641dc);
  x022_actor_run_script_arg(0x1f,0,0x60641dc);
  x022_actor_run_script_arg(0x20,0,0x60641dc);
  x022_actor_run_script_arg(0x3d,0,0x60641dc);
  x022_actor_run_script_arg(0x3e,0,0x60641dc);
  x022_actor_run_script_arg(0x28,0,0x60641dc);
  x022_wait(10);
  (*(word *volatile *)0x0603CA80)[10] = 0x800;
  x022_camera_set_speed(0x100000,0x80000);
  (*(word *volatile *)0x0603CA80)[1] = 0xefb6;
  x022_camera_move(0x24c0000,0xff800000,0x3a40000,1);
  x022_camera_wait();
  x022_actor_run_script(7,0x6063ebc);
  x022_actor_run_script(0x1f,0x6063ebc);
  x022_actor_run_script(0x20,0x6063ebc);
  x022_actor_run_script(0x3d,0x6063ebc);
  x022_actor_run_script(0x3e,0x6063ebc);
  x022_actor_run_script(0x28,0x6063ebc);
  x022_wait(0x1e);
  x022_actor_set_anim(0x3f,4);
  x022_actor_wait_anim(0x3f);
  x022_say(0x3f,0x80);
  x022_wait(10);
  x022_actor_boing(0x40,2);
  x022_actor_wait_script(0x40);
  x022_actor_set_anim(0x40,4);
  x022_say(0x40,0x80);
  x022_actor_boing(0x3f,2);
  x022_actor_wait_script(0x3f);
  x022_actor_set_anim(0x3f,4);
  x022_say(0x3f,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  x022_wait(10);
  x022_actor_set_anim(0x3f,3);
  x022_say(0x3f,0x80);
  x022_wait(0x14);
  x022_actor_balloon(0x40,7);
  x022_wait(0x28);
  x022_actor_boing(0x40,1);
  x022_actor_wait_script(0x40);
  x022_say(0x40,0x80);
  x022_actor_boing(0x3f,3);
  x022_actor_wait_script(0x3f);
  x022_say(0x3f,0x80);
  s1st_sound_cmd(0);
  x022_say_face(-1,0x80,0xde);
  x022_actor_boing(0x3f,2);
  x022_actor_wait_script(0x3f);
  x022_actor_set_speed(0x3f,0x80000,0x40000);
  iVar2 = x022_actor_get(0x3f);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  s1st_sound_cmd(0x22e);
  x022_actor_hop(0x3f,1);
  x022_actor_walk_to(0x3f,0x2a00000,0x38c0000);
  x022_actor_wait_move(0x3f);
  x022_wait(5);
  s1st_sound_cmd(0x22e);
  x022_actor_hop(0x3f,1);
  x022_actor_walk_to(0x3f,0x2c00000,0x38c0000);
  x022_actor_wait_move(0x3f);
  iVar2 = x022_actor_get(0x3f);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  x022_wait(10);
  x022_actor_run_script(0x3f,0x60644d8);
  x022_actor_wait_script(0x3f);
  (*(word *volatile *)0x0603CA80)[1] = 0xcc00;
  x022_wait(0x1e);
  s1st_sound_cmd(0x22d);
  x022_actor_set_pos(0x41,0x2100000,0x3bc0000);
  iVar2 = x022_actor_get(0x41);
  iVar3 = x022_actor_get(0x40);
  *(undefined4 *)(iVar2 + 0x10) = *(undefined4 *)(iVar3 + 0x10);
  iVar2 = x022_actor_get(0x41);
  *(dword *)(iVar2 + 0x40) = 0x80000000;
  x022_actor_run_script(0x41,0x6063d4c);
  x022_actor_wait_script(0x41);
  iVar2 = x022_actor_get(0x41);
  *(word *)(iVar2 + 8) = 0x4000;
  s1st_sound_cmd(0x11);
  x022_wait(0x3c);
  x022_actor_boing(0x3f,2);
  x022_actor_wait_script(0x3f);
  x022_say(0x3f,0x80);
  x022_wait(0x28);
  x022_actor_turn_toward(0x41,0x40);
  x022_say(0x41,0x80);
  x022_wait(0x14);
  x022_actor_set_anim(0x40,3);
  x022_say(0x40,0x80);
  x022_wait(10);
  x022_actor_turn_to(0x41,0x4000);
  x022_actor_boing(0x3f,3);
  x022_actor_wait_script(0x3f);
  x022_say(0x3f,0x80);
  x022_wait(10);
  x022_actors_face_each_other(0x41,0x40);
  x022_wait(0x14);
  x022_actor_set_anim(0x41,3);
  x022_say(0x41,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x41,0x3f);
  x022_actor_turn_toward(0x40,0x3f);
  x022_actor_boing(0x40,3);
  x022_say(0x40,0x80);
  x022_wait(5);
  x022_actor_boing(0x3f,1);
  x022_actor_wait_script(0x3f);
  x022_say(0x3f,0x80);
  x022_actor_balloon(0x41,7);
  x022_wait(0x3c);
  x022_say(0x41,0x80);
  x022_say(0x3f,0x80);
  x022_actor_boing(0x40,2);
  x022_actor_wait_script(0x40);
  x022_say(0x40,0x80);
  x022_portrait_preload(0x3f);
  x022_wait(0xf);
  x022_say(0x3f,0x80);
  x022_actor_boing(0x41,2);
  x022_actor_boing(0x40,2);
  x022_actor_wait_script(0x40);
  x022_wait(10);
  x022_actors_face_each_other(0x40,0x41);
  x022_wait(0x14);
  x022_say(0x40,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x41,3);
  x022_actor_wait_anim(0x41);
  x022_say(0x41,0x80);
  x022_wait(10);
  x022_actor_boing(0x40,2);
  x022_actor_wait_script(0x40);
  x022_actor_boing(0x41,2);
  x022_actor_wait_script(0x41);
  x022_wait(0x28);
  x022_actor_boing(0x3f,2);
  x022_actor_wait_script(0x3f);
  x022_say(0x3f,0x80);
  x022_actor_turn_to(0x41,0x4000);
  x022_actor_turn_to(0x40,0x4000);
  x022_wait(0x28);
  x022_actor_set_anim(0x41,3);
  x022_actor_wait_anim(0x41);
  x022_say(0x41,0x80);
  x022_wait(10);
  x022_say(0x3f,0x80);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  s1st_sound_cmd(0xf0);
  x022_say(0x40,0x80);
  x022_actor_sprite_mode(0x42,1);
  x022_actor_sprite_mode(0x40,1);
  pwVar1 = (*(word *volatile *)0x0603CA80);
  (*(word *volatile *)0x0603CA80)[10] = 0x800;
  pwVar1[8] = 0;
  pwVar1[9] = 0x3c;
  x022_camera_set_speed(0x20000,0x10000);
  pwVar1 = (*(word *volatile *)0x0603CA80);
  (*(word *volatile *)0x0603CA80)[1] = 0xc0ba;
  *(dword *)(pwVar1 + 2) = 0xfe700000;
  x022_camera_move(0x2100000,0xff800000,0x38c0000,1);
  x022_wait(0x5a);
  s1st_sound_cmd(0xf1);
  s1st_wait_frames(2);
  s1st_sound_cmd(0x3f);
  s1st_wait_frames(2);
  s1st_sound_cmd(0x212);
  (*(volatile u32 *)0x06023AF4) = 0x3c;
  x022_fade_color(-0x30,-0x30,-0x30);
  s1st_fade_wait();
  f_0605EED4();
  x022_fade_color(0,0,0);
  s1st_fade_wait();
  x022_wait(0x3c);
  x022_actor_boing(0x42,3);
  x022_actor_wait_script(0x42);
  s1st_sound_cmd(0x253);
  x022_wait(0x3c);
  pwVar1 = (*(word *volatile *)0x0603CA80);
  (*(word *volatile *)0x0603CA80)[1] = 0xcc00;
  *(dword *)(pwVar1 + 2) = 0xfe000000;
  x022_camera_move(0x24c0000,0xff800000,0x3a40000,1);
  x022_camera_wait();
  x022_wait(0x1e);
  x022_actor_balloon(0x3f,0);
  x022_actor_boing(0x3f,2);
  x022_actor_wait_script(0x3f);
  x022_say(0x3f,0x80);
  x022_say(0x33,0x80);
  x022_actor_balloon(0x42,0);
  x022_actor_balloon(0x41,0);
  x022_actor_balloon(0x3f,0);
  x022_wait(0x14);
  x022_actor_run_script_tgt(0x42,0x10033,0x60641c8);
  x022_actor_run_script_tgt(0x41,0x10033,0x60641c8);
  x022_actor_run_script_tgt(0x3f,0x10033,0x60641c8);
  x022_wait(10);
  (*(word *volatile *)0x0603CA80)[10] = 0x2000;
  x022_camera_set_speed(0x200000,0x100000);
  pwVar1 = (*(word *volatile *)0x0603CA80);
  (*(word *volatile *)0x0603CA80)[1] = 0x9000;
  *pwVar1 = 0xe400;
  *(dword *)(pwVar1 + 2) = 0xfe000000;
  x022_camera_move(0x2700000,0xffd00000,0x880000,1);
  x022_camera_wait();
  x022_actor_run_script(0x42,0x6063ebc);
  x022_actor_run_script(0x41,0x6063ebc);
  x022_actor_run_script(0x3f,0x6063ebc);
  x022_wait(0x1e);
  x022_actor_boing(0x33,3);
  x022_actor_wait_script(0x33);
  x022_say(0x33,0x80);
  x022_wait(0x1e);
  x022_say(0x3f,0x80);
  x022_actor_turn_toward(0x41,0x3f);
  x022_say(0x41,0x80);
  x022_actor_boing(7,2);
  x022_actor_boing(0x1f,2);
  x022_actor_boing(0x20,2);
  x022_actor_boing(0x3d,2);
  x022_actor_boing(0x28,2);
  x022_actor_boing(0x33,2);
  x022_actor_boing(0x3e,2);
  x022_actor_wait_script(0x3e);
  x022_wait(10);
  pwVar1 = (*(word *volatile *)0x0603CA80);
  *(*(word *volatile *)0x0603CA80) = 0xec00;
  pwVar1[1] = 0xcc00;
  x022_camera_move(0x25c0000,0xff800000,0x3a40000,1);
  x022_camera_wait();
  x022_wait(0x1e);
  x022_say(0x41,0x80);
  x022_actor_turn_toward(0x41,0x42);
  x022_wait(10);
  x022_actor_turn_toward(0x42,0x41);
  x022_actor_set_anim(0x42,3);
  x022_actor_wait_anim(0x42);
  x022_say(0x42,0x80);
  x022_say(0x1f,0x80);
  x022_actor_boing(0x3f,2);
  x022_actor_wait_script(0x3f);
  x022_actor_turn_toward(0x3f,0x42);
  x022_say(0x3f,0x80);
  x022_actor_turn_toward(0x41,0x3f);
  x022_wait(10);
  x022_actor_turn_toward(0x41,0x42);
  x022_actor_set_anim(0x41,3);
  x022_say(0x41,0x80);
  x022_wait(10);
  pwVar1 = (*(word *volatile *)0x0603CA80);
  *(*(word *volatile *)0x0603CA80) = 0xe400;
  pwVar1[1] = 0x9000;
  *(dword *)(pwVar1 + 2) = 0xfe000000;
  x022_camera_move(0x2700000,0xffd00000,0x880000,1);
  x022_camera_wait();
  x022_wait(0x1e);
  x022_actor_balloon(0x3d,8);
  x022_actor_balloon(0x28,8);
  x022_actor_boing(0x3e,3);
  x022_actor_wait_script(0x3e);
  x022_actor_boing(0x20,2);
  x022_actor_wait_script(0x20);
  x022_actor_set_anim(0x20,4);
  x022_say(0x20,0x80);
  x022_wait(10);
  x022_actor_boing(0x1f,2);
  x022_actor_wait_script(0x1f);
  x022_actor_set_anim(0x1f,4);
  x022_say(0x1f,0x80);
  x022_wait(10);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_wait(10);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_actor_turn_toward(0x3d,7);
  x022_say(0x3d,0x80);
  x002_prefetch_exit(4);
  x022_actor_turn_toward(7,0x3d);
  x022_wait(10);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_wait(0x1e);
  (*(volatile u32 *)0x06023AF4) = 0x28;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0x28);
  s1st_fade_wait();
  x002_flag_set(0xc50);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 4;
  x002_cutscene_end();
  return;
}

/* the lightning storm: two actors' scales jitter for 120 frames with random coloured fade flashes, then a white
 * flash and the actors hidden */
ORIG(0x0605EED4) void f_0605EED4(void)
{
    s32 a, b, c, k;
    s32 step_a = -1, step_b = -1;
    s8 flash = -1;
    u8 *p, *q, *t;

    s1st_sound_cmd(0x248);
    (*(volatile u32 *)0x06023AF4) = 3;
    a = s1st_rand16();
    b = s1st_rand16();
    c = s1st_rand16();
    x022_fade_color((s16)(c % 64), (s16)(b % 24), (s16)(a % 24));
    s1st_fade_wait();
    s1st_wait_frames(3);
    x022_fade_color(-0x30, -0x30, -0x30);
    s1st_fade_wait();
    p = (u8 *)x022_actor_get(0x40);
    q = (u8 *)x022_actor_get(0x42);
    *(s32 *)(q + 0x1c) = 0xA000;
    *(s32 *)(q + 0x20) = 0xA000;
    *(s32 *)(q + 0x24) = 0xA000;
    t = (u8 *)x022_actor_get(0x40);
    if (t != 0)
        x022_actor_set_pos(0x42, *(s32 *)(t + 0xc), *(s32 *)(t + 0x14));
    for (k = 0; k < 0x78; k++) {
        if (step_a == -1)
            step_a = s1st_rand16() % 0x800 + 0x200;
        if (step_b == -1)
            step_b = s1st_rand16() % 0x800 + 0x200;
        if (*(s32 *)(p + 0x1c) < 0x18000) {
            *(s32 *)(p + 0x1c) += step_a;
            *(s32 *)(p + 0x20) += step_a;
            *(s32 *)(p + 0x24) += step_a;
        } else {
            *(s32 *)(p + 0x1c) = 0x10000;
            *(s32 *)(p + 0x20) = 0x10000;
            *(s32 *)(p + 0x24) = 0x10000;
            step_a = -1;
        }
        if (*(s32 *)(q + 0x1c) < 0x12000) {
            *(s32 *)(q + 0x1c) += step_b;
            *(s32 *)(q + 0x20) += step_b;
            *(s32 *)(q + 0x24) += step_b;
        } else {
            *(s32 *)(q + 0x1c) = 0xA000;
            *(s32 *)(q + 0x20) = 0xA000;
            *(s32 *)(q + 0x24) = 0xA000;
            step_b = -1;
        }
        *(s16 *)(q + 8) += 0x2000;
        *(s16 *)(p + 8) += 0x2000;
        if (flash == -1) {
            if (s1st_rand_n(100) < 4) {
                s1st_sound_cmd(0x248);
                a = s1st_rand16() % 24;
                b = s1st_rand16() % 24;
                c = s1st_rand16();
                x022_fade_color((s16)(c % 64), (s16)b, (s16)a);
                flash = 1;
            }
        } else {
            flash++;
            if (flash == 3)
                x022_fade_color(-0x30, -0x30, -0x30);
            if (flash > 10)
                flash = -1;
        }
        s1st_wait_frames(1);
    }
    *(u8 *)((u8 *)x022_actor_get(0x42) + 0x5c) = 0;
    *(s32 *)(p + 0x1c) = 0x10000;
    *(s32 *)(p + 0x20) = 0x10000;
    *(s32 *)(p + 0x24) = 0x10000;
    *(s16 *)(p + 8) = 0x4000;
    *(s32 *)(q + 0x1c) = 0x10000;
    *(s32 *)(q + 0x20) = 0x10000;
    *(s32 *)(q + 0x24) = 0x10000;
    *(s16 *)(q + 8) = 0x4000;
    s1st_sound_cmd(0x211);
    (*(volatile u32 *)0x06023AF4) = 0x1e;
    x022_fade_color(0xff, 0xff, 0xff);
    for (k = 0; k < 0x1e; k++) {
        *(s32 *)(p + 0x1c) += 0x2000;
        *(s32 *)(p + 0x20) += 0x3000;
        *(s32 *)(p + 0x24) += 0x2000;
        s1st_wait_frames(1);
    }
    x022_actor_sprite_mode(0x40, 0);
    x022_actor_set_pos(0x40, 0x10000000, 0x10000000);
    *(u8 *)((u8 *)x022_actor_get(0x40) + 0x5c) = 0;
    *(u8 *)((u8 *)x022_actor_get(0x42) + 0x5c) = 1;
    x022_actor_sprite_mode(0x42, 0);
    x022_wait(0x14);
    s1st_sound_cmd(0x253);
    x022_wait(0x1e);
    (*(volatile u32 *)0x06023AF4) = 0x3c;
    x022_fade_color(0, 0, 0);
    s1st_fade_wait();
}

ORIG(0x0605F29C) /* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void f_0605F29C(void)

{
  undefined2 *puVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined4 uVar7;
  int a3;
  
  x002_cutscene_begin();
  s1st_wait_frames(10);
  x022_actor_set_pos(0x40,0x10000000,0x10000000);
  x022_actor_set_pos(0x3f,0x10000000,0x10000000);
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  puVar1 = (*(undefined2 *volatile *)0x0603CA80);
  (*(undefined2 *volatile *)0x0603CA80)[1] = 0x8a4;
  *(*(word *volatile *)0x0603CA20) = *puVar1;
  (*(word *volatile *)0x0603CA20)[1] = (*(undefined2 *volatile *)0x0603CA80)[1];
  x022_camera_move(0x2570000,0xff800000,0x38b0000,0);
  x022_actors_add(0x6063d84);
  x022_actor_set_pos(7,0x2500000,0x36c0000);
  iVar2 = x022_actor_get(7);
  *(undefined2 *)(iVar2 + 8) = 0;
  x022_actor_set_pos(0x3e,0x2700000,0x36c0000);
  iVar2 = x022_actor_get(0x3e);
  *(undefined2 *)(iVar2 + 8) = 0;
  iVar2 = x022_actor_get(0x31);
  *(undefined1 *)(iVar2 + 0x5d) = 0xd;
  iVar2 = x022_actor_get(0x31);
  iVar3 = x022_actor_get(0x31);
  *(dword *)(iVar2 + 0x50) = 0x140000 - *(int *)(iVar3 + 0x10);
  iVar2 = x022_actor_get(0x31);
  *(undefined4 *)(iVar2 + 0x48) = 8;
  iVar2 = x022_actor_get(0x31);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 2;
  iVar2 = x022_actor_get(0x31);
  *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) | 0x40;
  x022_actor_set_pos(0x3d,0x2900000,0x38c0000);
  iVar2 = x022_actor_get(0x3d);
  *(word *)(iVar2 + 8) = 0xc000;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  iVar2 = x022_actor_get(0x44);
  iVar3 = x022_actor_get(0x45);
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  *(undefined1 *)(iVar3 + 0x5d) = 0;
  x022_camrig_start();
  x022_camrig_bind(iVar2,iVar3,0);
  x022_camrig_hold();
  x022_wait(0x1e);
  (*(volatile u32 *)0x06023B04) = 0x9ab;
  x022_actor_boing(0x33,3);
  x022_actor_wait_script(0x33);
  x022_say(0x33,0x80);
  x022_wait(0xf);
  x022_actor_set_anim(0x28,4);
  x022_actor_wait_anim(0x28);
  x022_say(0x28,0x80);
  x022_actor_set_anim(0x1f,3);
  x022_actor_wait_anim(0x1f);
  x022_actor_turn_toward(0x1f,0x28);
  x022_say(0x1f,0x80);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_actor_wait_script(0x3d);
  x022_actor_turn_to(0x3d,-0x6000);
  x022_say_keep(0x3d,0x80);
  iVar2 = x022_ask_yes_no(7,0);
  if (iVar2 != 0) {
    (*(volatile u32 *)0x06023B04) = 0x9b0;
  }
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_wait(0x14);
  (*(volatile u32 *)0x06023B04) = 0x9b1;
  iVar2 = x022_actor_get(0x31);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x022_actor_get(7);
  if (iVar2 != 0) {
    x022_actor_set_pos(0x31,*(int *)(iVar2 + 0xc),*(int *)(iVar2 + 0x14));
  }
  s1st_sound_cmd(0xf0);
  x022_say(0x31,0x80);
  s1st_task_add(FN(0x06060034),0x100);
  x022_actor_set_speed(0x31,0x30000,0x10000);
  iVar2 = x022_actor_get(0x31);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  x022_actor_set_anim(0x31,2);
  x022_actor_walk_to(0x31,0x2500000,0x3cc0000);
  x022_actor_wait_move(0x31);
  x022_actor_set_anim(0x31,1);
  s1st_sound_cmd(0x17);
  x022_actor_turn_to(0x31,-0x8000);
  x022_wait(0x14);
  x022_actor_boing(0x3d,2);
  x022_actor_wait_script(0x3d);
  x022_wait(10);
  x022_actor_turn_toward(0x3d,0x31);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actors_face_each_other(7,0x1f);
  x022_wait(0x14);
  x022_actor_turn_toward(7,0x31);
  x022_actor_turn_toward(0x1f,0x31);
  x022_wait(0x14);
  x022_actor_set_anim(0x31,3);
  x022_actor_wait_anim(0x31);
  x022_say(0x31,0x80);
  x022_wait(0xf);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_actor_set_anim(0x1f,3);
  x022_actor_wait_anim(0x1f);
  x022_wait(0xf);
  x022_actor_set_anim(0x31,3);
  x022_actor_wait_anim(0x31);
  x022_wait(10);
  x022_actor_turn_to(0x31,0x4000);
  x022_actor_run_script_tgt(7,0x10031,0x60641c8);
  x022_actor_run_script_tgt(0x1f,0x10031,0x60641c8);
  x022_actor_run_script_tgt(0x3d,0x10031,0x60641c8);
  x022_actor_run_script_tgt(0x20,0x10031,0x60641c8);
  x022_actor_run_script_tgt(0x3e,0x10031,0x60641c8);
  x022_actor_run_script_tgt(0x33,0x10031,0x60641c8);
  x022_actor_run_script_tgt(0x28,0x10031,0x60641c8);
  x022_wait(0x14);
  x022_caminfo_track_off();
  iVar2 = x022_actor_get(0x45);
  iVar2 = *(int *)(iVar2 + 0xc);
  iVar4 = x022_actor_get(0x45);
  iVar4 = *(int *)(iVar4 + 0x10);
  iVar5 = x022_actor_get(0x45);
  a3 = *(int *)(iVar5 + 0x14);
  iVar5 = x022_actor_get(0x31);
  if (iVar5 != 0) {
    x022_actor_walk_to(0x45,*(int *)(iVar5 + 0xc),*(int *)(iVar5 + 0x14));
  }
  iVar5 = x022_actor_get(0x31);
  *(undefined1 *)(iVar5 + 0x5d) = 0;
  iVar5 = 0;
  do {
    iVar6 = x022_actor_get(0x31);
    *(dword *)(iVar6 + 0x10) = *(int *)(iVar6 + 0x10) - 0x10000;
    iVar6 = x022_actor_get(0x31);
    *(dword *)(iVar6 + 0x40) = 0x80000000;
    s1st_wait_frames(1);
    iVar5 = iVar5 + 1;
  } while (iVar5 < 0x3c);
  iVar5 = x022_actor_get(0x31);
  uVar7 = *(undefined4 *)(iVar5 + 0x10);
  iVar5 = x022_actor_get(0x31);
  FUN_0605ffc4(iVar5,0x2c00000,uVar7,0x3ec0000);
  iVar5 = x022_actor_get(0x31);
  uVar7 = *(undefined4 *)(iVar5 + 0x10);
  iVar5 = x022_actor_get(0x31);
  FUN_0605ffc4(iVar5,0x3200000,uVar7,0x3dc0000);
  iVar5 = x022_actor_get(0x31);
  uVar7 = *(undefined4 *)(iVar5 + 0x10);
  iVar5 = x022_actor_get(0x31);
  FUN_0605ffc4(iVar5,0x3a00000,uVar7,0x3ac0000);
  iVar5 = x022_actor_get(0x31);
  uVar7 = *(undefined4 *)(iVar5 + 0x10);
  iVar5 = x022_actor_get(0x31);
  FUN_0605ffc4(iVar5,0x4000000,uVar7,0x3c40000);
  iVar5 = x022_actor_get(0x31);
  iVar6 = *(int *)(iVar5 + 0x10);
  iVar5 = x022_actor_get(0x31);
  x005_obj_move_to(iVar5,0x4600000,iVar6,0x4240000);
  x022_obj_move_frames(iVar3,iVar2,iVar4,a3,0x14);
  x022_wait(0x3c);
  x022_actor_run_script(7,0x6063ebc);
  x022_actor_run_script(0x1f,0x6063ebc);
  x022_actor_run_script(0x3d,0x6063ebc);
  x022_actor_run_script(0x20,0x6063ebc);
  x022_actor_run_script(0x3e,0x6063ebc);
  x022_actor_run_script(0x33,0x6063ebc);
  x022_actor_run_script(0x28,0x6063ebc);
  x022_actor_boing(0x20,2);
  x022_actor_wait_script(0x20);
  x022_wait(10);
  x022_actor_turn_toward(0x20,7);
  s1st_task_remove(FN(0x06060034));
  x022_say(0x20,0x80);
  x022_actor_run_script_tgt(7,0x10020,0x60641c8);
  x022_actor_run_script_tgt(0x1f,0x10020,0x60641c8);
  x022_actor_run_script_tgt(0x3d,0x10020,0x60641c8);
  x022_actor_run_script_tgt(0x3e,0x10020,0x60641c8);
  x022_actor_run_script_tgt(0x33,0x10020,0x60641c8);
  x022_actor_run_script_tgt(0x28,0x10020,0x60641c8);
  x022_wait(0x14);
  x022_actor_set_anim(0x20,4);
  x022_say(0x20,0x80);
  x022_wait(0xf);
  x022_actor_boing(7,1);
  x022_actor_boing(0x1f,1);
  x022_actor_boing(0x3d,1);
  x022_actor_boing(0x3e,1);
  x022_actor_boing(0x33,1);
  x022_actor_boing(0x28,1);
  x022_actor_wait_script(0x28);
  x022_actor_run_script(7,0x6063ebc);
  x022_actor_run_script(0x1f,0x6063ebc);
  x022_actor_run_script(0x3d,0x6063ebc);
  x022_actor_run_script(0x3e,0x6063ebc);
  x022_actor_run_script(0x33,0x6063ebc);
  x022_actor_run_script(0x28,0x6063ebc);
  x022_wait(0x14);
  x022_actor_set_anim(0x20,3);
  x022_actor_wait_anim(0x20);
  x022_say_keep(0x20,0x80);
  iVar2 = x022_ask_yes_no(7,0);
  if (iVar2 != 0) {
    (*(volatile u32 *)0x06023B04) = 0x9b8;
  }
  x022_actor_turn_to(0x3d,-0x6000);
  x022_wait(10);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_wait(0x14);
  (*(volatile u32 *)0x06023B04) = 0x9b9;
  x022_actor_boing(7,2);
  x022_actor_wait_script(7);
  x022_wait(10);
  x022_actors_face_each_other(7,0x1f);
  x022_wait(0xf);
  x022_actor_set_anim(7,3);
  x022_actor_set_anim(0x1f,3);
  x022_actor_wait_anim(0x1f);
  x022_wait(10);
  x022_actor_turn_toward(7,0x20);
  x022_actor_turn_toward(0x1f,0x20);
  x022_wait(0x14);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_actor_set_anim(0x1f,3);
  x022_actor_wait_anim(0x1f);
  iVar2 = x022_actor_get(0x2b);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x022_actor_get(7);
  if (iVar2 != 0) {
    x022_actor_set_pos(0x2b,*(int *)(iVar2 + 0xc),*(int *)(iVar2 + 0x14));
  }
  x022_wait(0x1e);
  x022_say(0x2b,0x80);
  iVar2 = x022_actor_get(0x2b);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  x022_actor_set_speed(0x2b,0x30000,0x10000);
  x022_actor_walk_to(0x2b,0x2700000,0x3cc0000);
  x022_actor_wait_move(0x2b);
  x022_actor_turn_toward(0x2b,0x20);
  x022_actor_run_script_tgt(7,0x1002b,0x60641c8);
  x022_actor_run_script_tgt(0x1f,0x1002b,0x60641c8);
  x022_actor_run_script_tgt(0x3d,0x1002b,0x60641c8);
  x022_actor_run_script_tgt(0x20,0x1002b,0x60641c8);
  x022_actor_run_script_tgt(0x3e,0x1002b,0x60641c8);
  x022_actor_run_script_tgt(0x33,0x1002b,0x60641c8);
  x022_actor_run_script_tgt(0x28,0x1002b,0x60641c8);
  x022_wait(0x14);
  x022_actor_turn_toward(0x2b,7);
  x022_wait(10);
  x022_say(0x2b,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x2b,4);
  x022_say(0x2b,0x80);
  x022_actor_run_script(7,0x6063ebc);
  x022_actor_run_script(0x1f,0x6063ebc);
  x022_actor_run_script(0x3d,0x6063ebc);
  x022_actor_run_script(0x20,0x6063ebc);
  x022_actor_run_script(0x3e,0x6063ebc);
  x022_actor_run_script(0x33,0x6063ebc);
  x022_actor_run_script(0x28,0x6063ebc);
  x022_wait(0x14);
  x022_actor_turn_toward(7,0x3d);
  x022_actor_turn_to(0x3d,-0x6000);
  x022_actor_turn_toward(0x1f,0x3d);
  x022_wait(0xf);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_actor_set_anim(0x1f,3);
  x022_actor_wait_anim(0x1f);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_set_speed(0x20,0x40000,0x20000);
  x022_actor_walk_to(0x20,0x2500000,0x3ac0000);
  x022_actor_wait_move(0x20);
  x022_actor_turn_toward(0x20,7);
  x022_actor_set_speed(0x2b,0x20000,0x10000);
  x022_actor_walk_to(0x2b,0x2700000,0x3ac0000);
  x022_actor_wait_move(0x2b);
  x022_actor_turn_toward(0x2b,7);
  x022_wait(0xf);
  x022_actor_set_anim(0x20,3);
  x022_actor_wait_anim(0x20);
  x022_actor_set_anim(0x2b,3);
  x022_actor_wait_anim(0x2b);
  x022_wait(0xf);
  x022_actor_turn_toward(0x2b,0x20);
  x022_wait(10);
  s1st_sound_cmd(0x22e);
  x022_actor_hop(0x2b,3);
  x022_actor_walk_to(0x2b,0x2500000,0x3ac0000);
  x022_actor_wait_move(0x2b);
  iVar2 = x022_actor_get(0x2b);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x022_actor_get(0x20);
  if (iVar2 != 0) {
    x022_actor_set_pos(0x43,*(int *)(iVar2 + 0xc),*(int *)(iVar2 + 0x14));
  }
  iVar2 = x022_actor_get(0x43);
  *(word *)(iVar2 + 8) = 0x8000;
  iVar2 = x022_actor_get(0x20);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  x022_actor_run_script_tgt(7,0x10043,0x60641c8);
  x022_actor_run_script_tgt(0x1f,0x10043,0x60641c8);
  x022_actor_run_script_tgt(0x3d,0x10043,0x60641c8);
  x022_actor_run_script_tgt(0x3e,0x10043,0x60641c8);
  x022_actor_run_script_tgt(0x33,0x10043,0x60641c8);
  x022_actor_run_script_tgt(0x28,0x10043,0x60641c8);
  x022_wait(0xf);
  x022_actor_set_anim(7,3);
  x022_actor_set_anim(0x1f,3);
  x022_actor_set_anim(0x3d,3);
  x022_actor_set_anim(0x3e,3);
  x022_actor_set_anim(0x33,3);
  x022_actor_set_anim(0x28,3);
  x022_actor_wait_anim(0x28);
  x022_wait(10);
  s1st_task_add(FN(0x06060084),0x100);
  x022_actor_turn_to(0x43,0);
  x022_actor_set_speed(0x43,0x40000,0x10000);
  x022_actor_set_anim(0x43,2);
  x022_actor_walk_to(0x43,0x2500000,0x46c0000);
  x022_actor_wait_move(0x43);
  x022_actor_set_anim(0x43,1);
  s1st_task_remove(FN(0x06060084));
  x022_wait(0x14);
  x022_actor_run_script(7,0x6063ebc);
  x022_actor_run_script(0x1f,0x6063ebc);
  x022_actor_run_script(0x3d,0x6063ebc);
  x022_actor_run_script(0x3e,0x6063ebc);
  x022_actor_run_script(0x33,0x6063ebc);
  x022_actor_run_script(0x28,0x6063ebc);
  x022_actor_turn_toward(0x3d,7);
  x022_say(0x3d,0x80);
  x022_actor_run_script_tgt(0x1f,0x10007,0x60641c8);
  x022_actor_run_script_tgt(0x3d,0x10007,0x60641c8);
  x022_actor_run_script_tgt(0x3e,0x10007,0x60641c8);
  x022_actor_run_script_tgt(0x33,0x10007,0x60641c8);
  x022_actor_run_script_tgt(0x28,0x10007,0x60641c8);
  x022_wait(0x14);
  x022_actor_set_anim(0x1f,3);
  x022_actor_set_anim(0x3d,3);
  x022_actor_set_anim(0x33,3);
  x022_actor_set_anim(0x28,3);
  x022_actor_wait_anim(0x28);
  x022_wait(10);
  x022_actor_turn_toward(7,0x3e);
  x002_prefetch_exit(5);
  x022_wait(0x14);
  x022_actor_run_script(0x1f,0x6063ebc);
  x022_actor_run_script(0x3d,0x6063ebc);
  x022_actor_run_script(0x3e,0x6063ebc);
  x022_actor_run_script(0x33,0x6063ebc);
  x022_actor_run_script(0x28,0x6063ebc);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_actor_set_speed(0x1f,0x30000,0x10000);
  x022_actor_set_speed(0x3d,0x30000,0x10000);
  x022_actor_set_speed(0x3e,0x30000,0x10000);
  x022_actor_set_speed(0x33,0x30000,0x10000);
  x022_actor_set_speed(0x28,0x30000,0x10000);
  x022_actor_set_speed(0x3e,0x20000,0x10000);
  x022_actor_set_speed(7,0x30000,0x10000);
  x022_actor_run_script(0x1f,0x6063e2c);
  x022_actor_run_script(0x3d,0x6063e2c);
  x022_actor_run_script(0x28,0x6063e2c);
  x022_actor_run_script(0x33,0x6063e2c);
  x022_actor_wait_script(0x33);
  x022_actor_run_script_tgt(0x3e,7,0x60641b4);
  x022_actor_turn_to(7,0);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x2500000,0x46c0000);
  x022_actor_set_speed(0x45,0x30000,0x10000);
  x022_obj_move_to(iVar3,0x2500000,0xff800000,0x46c0000);
  x022_wait(0x14);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_camrig_stop();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 5;
  x002_cutscene_end();
  return;
}

ORIG(0x06060034) void f_06060034(void)

{
  int iVar1;
  
  iVar1 = (*(volatile u32 *)0x06063E7C) + 1;
  if ((*(volatile u32 *)0x06063E7C) == 0) {
    s1st_sound_cmd(0x245);
    (*(volatile u32 *)0x06063E7C) = 1;
  }
  else {
    (*(volatile u32 *)0x06063E7C) = iVar1;
    if (0x28 < iVar1) {
      (*(volatile u32 *)0x06063E7C) = 0;
    }
  }
  iVar1 = s1st_rand_n(100);
  if (iVar1 < 5) {
    s1st_sound_cmd(0x245);
  }
  return;
}

ORIG(0x06060084) void f_06060084(void)

{
  int iVar1;
  
  iVar1 = (*(volatile u32 *)0x06063E80) + 1;
  if ((*(volatile u32 *)0x06063E80) == 0) {
    s1st_sound_cmd(0x206);
    (*(volatile u32 *)0x06063E80) = 1;
  }
  else {
    (*(volatile u32 *)0x06063E80) = iVar1;
    if (4 < iVar1) {
      (*(volatile u32 *)0x06063E80) = 0;
    }
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-06: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605FFC4(int param_1,int param_2,int param_3,int param_4);

ORIG(0x0605FFC4) void f_0605FFC4(int param_1,int param_2,int param_3,int param_4)
{
  int iVar1;
  dword dVar2;
  
  x005_obj_move_to(param_1,param_2,param_3,param_4);
  dVar2 = *(dword *)(param_1 + 0x3c);
  while (((dVar2 != 0x80000000 || (*(dword *)(param_1 + 0x40) != 0x80000000)) ||
         (*(dword *)(param_1 + 0x44) != 0x80000000))) {
    iVar1 = x022_actor_get(0x45);
    *(undefined4 *)(iVar1 + 0xc) = *(undefined4 *)(param_1 + 0xc);
    iVar1 = x022_actor_get(0x45);
    *(undefined4 *)(iVar1 + 0x14) = *(undefined4 *)(param_1 + 0x14);
    iVar1 = x022_actor_get(0x45);
    *(dword *)(iVar1 + 0x3c) = 0x80000000;
    iVar1 = x022_actor_get(0x45);
    *(dword *)(iVar1 + 0x44) = 0x80000000;
    s1st_wait_frames(1);
    dVar2 = *(dword *)(param_1 + 0x3c);
  }
  return;
}

