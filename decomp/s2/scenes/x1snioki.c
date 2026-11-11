/* X1SNIOKI.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define x022_obj_place_xz ((s32 (*)())0x06070450)
#define x022_obj_set_script ((s32 (*)())0x06070414)
#define x022_spotlight ((s32 (*)())0x06070408)
void f_0605E204(int param_1,int param_2);
undefined4 f_0605F29C(void);
void f_0605F340(void);
void f_06060008(void);

ORIG(0x0605E204) void f_0605E204(int param_1,int param_2)
{
  if ((*(volatile u32 *)0x06063304) != 0) {
    x003_window_close_se((*(volatile u32 *)0x06063304));
    (*(volatile u32 *)0x06063304) = 0;
  }
  (*(volatile u32 *)0x06063304) = x003_window_open_se(param_1,param_2,0x54,0x1c,0);
  x003_print_msg(0x99b,(*(volatile u32 *)0x06063304),0,-1);
  x003_print_msg(0x99c,(*(volatile u32 *)0x06063304),0x48,0xf);
  x003_print_number(*(int *)((*(volatile u32 *)0x0602A054) + 0xc),6,(*(volatile u32 *)0x06063304),8,0xf);
  return;
}

ORIG(0x0605F29C) undefined4 f_0605F29C(void)
{
  int iVar1;
  code *pcVar2;
  
  iVar1 = x002_flag_test(0x828);
  if (iVar1 == 0) {
    f_0605F340();
    x002_flag_set(0x828);
  }
  else {
    if ((*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 9) && (iVar1 = x002_flag_test(0x3a9), iVar1 != 0)) {
      pcVar2 = (code *)FN(0x06060008);
    }
    else {
      x002_cutscene_begin();
      x022_actors_add(0x60635e8);
      iVar1 = x002_flag_test(0x8d0);
      if (iVar1 == 1) {
        x022_actor_set_pos(0x3d,0x10000000,0x10000000);
      }
      pcVar2 = (code *)0x602a33c;
    }
    (*pcVar2)();
  }
  return 0;
}

ORIG(0x0605F340) void f_0605F340(void)
{
  word *pwVar1;
  int iVar2;
  
  x002_cutscene_begin();
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_move(0x7e0000,0xff800000,0x650000,0);
  pwVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x400;
  *pwVar1 = 0xe800;
  *(dword *)(pwVar1 + 2) = 0xfce00000;
  *(*(u16 *volatile *)0x0603CA20) = *pwVar1;
  pwVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  *(*(u32 *volatile *)0x0603CA2C) = *(dword *)(pwVar1 + 2);
  pwVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[10] = 0x100;
  pwVar1[4] = 0;
  pwVar1[5] = 0x40;
  pwVar1[8] = 0;
  pwVar1[9] = 0x80;
  x022_camera_set_speed(0x50000,0x28000);
  (*(volatile u32 *)0x06023AF4) = 0x5a;
  *(dword *)((*(s16 *volatile *)0x0603CA80) + 0xc) = 0xfe000000;
  x022_actors_add(0x60635e8);
  x022_actor_set_pos(0x14,0x10000000,0x10000000);
  x022_actor_set_pos(0x3d,0x10000000,0x10000000);
  x022_actor_set_pos(0,0xd00000,0x2700000);
  x022_actor_set_anim(0,1);
  x022_actor_set_anim(0x17,5);
  iVar2 = x022_actor_get(0x17);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 2;
  iVar2 = x022_actor_get(0x17);
  *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) | 0x40;
  s1st_sound_cmd(0x26);
  x022_actor_set_pos(0x44,0x13a0000,0xff9e0000);
  x022_actor_set_pos(0x45,0x2c00000,0x5940000);
  iVar2 = x022_actor_get(0x44);
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  iVar2 = x022_actor_get(0x45);
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  iVar2 = x022_actor_get(0x44);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 2;
  iVar2 = x022_actor_get(0x44);
  *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) | 0x40;
  iVar2 = x022_actor_get(0x45);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 2;
  iVar2 = x022_actor_get(0x45);
  *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) | 0x40;
  x022_actor_run_script(0x44,0x6063308);
  x022_actor_run_script(0x45,0x6063394);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  (*(volatile u32 *)0x06023B04) = 0x966;
  *(dword *)((*(s16 *volatile *)0x0603CA80) + 2) = 0xfed40000;
  x022_camera_move(0xf00000,0xfff00000,0x2700000,1);
  pwVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x2000;
  *pwVar1 = 0x800;
  x022_wait(0x5a);
  pwVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[10] = 0x200;
  pwVar1[1] = 0x6000;
  x022_wait(0x5a);
  pwVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x9000;
  *pwVar1 = 0xec00;
  *(dword *)(pwVar1 + 2) = 0xfe0c0000;
  x022_camera_move(0x2f00000,0xffc00000,0x3100000,1);
  x022_wait(0x3c);
  iVar2 = x022_actor_get(0x3f);
  *(dword *)(iVar2 + 0x4c) = 0x50000;
  iVar2 = x022_actor_get(0x3f);
  *(byte *)(iVar2 + 0x5d) = *(byte *)(iVar2 + 0x5d) | 2;
  x022_actor_set_speed(0x3f,0x20000,0x10000);
  x022_actor_run_script(0x3f,0x60637ec);
  x022_camera_move(0x2d00000,0xffe00000,0x1d00000,1);
  *(*(s16 *volatile *)0x0603CA80) = 0xf400;
  x022_wait(0x14);
  pwVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0xd000;
  *pwVar1 = 0x400;
  x022_camera_move(0x2900000,0xffc00000,0x1d00000,1);
  x022_wait(0x1e);
  iVar2 = x022_actor_get(0x17);
  *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) & 0xbf;
  (*(s16 *volatile *)0x0603CA80)[10] = 0x180;
  x022_camera_set_speed(0x18000,0xc000);
  pwVar1 = (*(s16 *volatile *)0x0603CA80);
  *(*(s16 *volatile *)0x0603CA80) = 0xec00;
  pwVar1[1] = 0xd000;
  x022_camera_move(0x2900000,0xffc00000,0x1300000,1);
  x022_wait(0x1e);
  (*(s16 *volatile *)0x0603CA80)[1] = 0xe000;
  x022_camera_move(0x2100000,0xffc00000,0x1700000,1);
  x022_wait(0x1e);
  x022_actor_turn_toward(0x17,0x16);
  x022_actor_set_anim(0x17,3);
  x022_wait(0x1e);
  x022_camera_move(0x1700000,0xffe00000,0x1300000,1);
  x022_wait(0x1e);
  x022_actor_set_anim(0x16,3);
  x022_wait(0x3c);
  x022_actor_turn_toward(0x16,0x3e);
  x022_actor_set_anim(0x16,5);
  x022_actor_wait_anim(0x16);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x1000;
  x022_camera_move(0x2d00000,0,0x1100000,1);
  x022_wait(0x1e);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_actor_turn_toward(0x3e,0x15);
  x022_wait(10);
  x022_actor_set_anim(0x3e,5);
  x022_actor_turn_toward(0x3e,0x14);
  x022_wait(0x1e);
  x022_actor_set_pos(0,0x10000000,0x10000000);
  x022_actor_set_pos(0x14,0xd00000,0x2700000);
  (*(s16 *volatile *)0x0603CA80)[10] = 0x800;
  x022_camera_set_speed(0x40000,0x20000);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x2000;
  x022_camera_follow(0x15,1);
  x022_wait(0x1e);
  x022_actor_boing(0x15,1);
  x022_wait(10);
  x022_actor_set_anim(0x15,3);
  x022_actor_wait_anim(0x15);
  x022_wait(0x14);
  pwVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[10] = 0x1000;
  pwVar1[1] = 0xd64d;
  x022_actor_run_script(0x15,0x60638e0);
  x022_actor_turn_toward(0x17,0x14);
  x022_actor_wait_script(0x15);
  x022_actor_set_anim(0x3e,1);
  s1st_sound_cmd(0xf0);
  x022_wait(0x14);
  x022_actor_turn_toward(0x15,0x17);
  x022_wait(5);
  x022_actor_set_anim(0x17,3);
  x022_actor_wait_anim(0x17);
  x022_actor_turn_toward(0x15,0x14);
  x022_camera_follow(0x14,1);
  x022_actor_set_anim(0x15,4);
  x022_actor_wait_anim(0x15);
  x022_say(0x15,0x80);
  x022_actor_boing(0x14,1);
  x022_actor_wait_script(0x14);
  x022_wait(10);
  x022_actor_turn_toward(0x14,0x15);
  x022_wait(10);
  x022_actor_set_anim(0x14,4);
  x022_actor_wait_anim(0x14);
  x022_wait(10);
  x022_actor_run_script_tgt(0x14,0x10015,0x6062a2c);
  x022_actor_set_anim(0x15,2);
  x022_actor_walk_to(0x15,0xd00000,0x2500000);
  x022_actor_wait_move(0x15);
  x022_actor_set_anim(0x15,1);
  x022_actor_stop(0x14);
  s1st_sound_cmd(0xf);
  x022_say(0x15,0x80);
  x022_actor_turn_to(0x14,-0x4000);
  x022_say(0x1014,0x80);
  x022_actor_set_anim(0x15,4);
  x022_actor_wait_anim(0x15);
  x022_say(0x15,0x80);
  x022_say(0x1014,0x80);
  x022_actor_boing(0x15,1);
  x022_actor_wait_script(0x15);
  x022_say(0x15,0x80);
  x022_actor_boing(0x14,1);
  x022_actor_wait_script(0x14);
  x022_actor_set_anim(0x15,4);
  x022_actor_wait_anim(0x15);
  x022_say(0x15,0x80);
  x022_actor_turn_toward(0x14,0x15);
  x022_actor_set_anim(0x15,3);
  x022_actor_wait_anim(0x15);
  x022_say(0x15,0x80);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_actor_turn_toward(0x15,0x14);
  x022_say(0x15,0x80);
  x022_actor_turn_to(0x14,-0x4000);
  x022_say(0x1014,0x80);
  x022_actor_turn_to(0x15,-0x4000);
  x022_say(0x15,0x80);
  x022_actor_turn_toward(0x17,0x14);
  x022_actor_turn_toward(0x16,0x17);
  x022_actor_turn_toward(0x3e,0x17);
  x022_actor_turn_toward(0x3e,0x17);
  x022_camera_follow(0x16,1);
  x022_wait(0x5a);
  x022_actor_boing(0x16,1);
  x022_actor_wait_script(0x16);
  x022_say(0x16,0x80);
  x022_actor_turn_toward(0x17,0x16);
  x022_actor_boing(0x17,1);
  x022_actor_wait_script(0x17);
  x022_wait(0x1e);
  x022_actor_set_anim(0x16,3);
  x022_actor_wait_anim(0x16);
  x022_say(0x16,0x80);
  x022_actor_set_anim(0x17,4);
  x022_actor_wait_anim(0x17);
  x022_say(0x17,0x80);
  x022_wait(0x1e);
  x022_actor_turn_toward(0x3e,0x16);
  x022_actor_set_anim(0x3e,4);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_turn_toward(0x17,0x14);
  x022_actor_set_anim(0x17,4);
  x022_actor_wait_anim(0x17);
  x022_say(0x17,0x80);
  x022_actor_set_anim(0x16,4);
  x022_actor_wait_anim(0x16);
  x022_say(0x16,0x80);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_set_anim(0x3e,4);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_boing(0x16,1);
  x022_actor_wait_script(0x16);
  x022_say(0x16,0x80);
  x022_actor_boing(0x17,1);
  x022_actor_wait_script(0x17);
  x022_actor_turn_toward(0x17,0x16);
  x022_say(0x17,0x80);
  x022_actor_turn_toward(0x16,0x17);
  x022_actor_set_anim(0x17,4);
  x022_actor_wait_anim(0x17);
  x022_say(0x17,0x80);
  x022_say(0x16,0x80);
  x022_actor_set_anim(0x17,3);
  x022_actor_wait_anim(0x17);
  x022_say(0x17,0x80);
  x022_actor_set_anim(0x3e,4);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_turn_toward(0x16,0x3e);
  x022_actor_boing(0x3e,1);
  x022_actor_wait_script(0x3e);
  x022_say(0x3e,0x80);
  s1st_sound_cmd(0x11);
  x022_actor_turn_to(0x3e,0x2000);
  x022_actor_boing(0x3e,1);
  x022_actor_wait_script(0x3e);
  x022_actor_turn_to(0x3e,-0x6000);
  x022_actor_boing(0x3e,1);
  x022_actor_wait_script(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_turn_to(0x16,0x2000);
  x022_actor_turn_to(0x16,-0x6000);
  x022_actor_turn_toward(0x16,0x3e);
  x022_say(0x16,0x80);
  iVar2 = x022_actor_get(0x3f);
  *(undefined1 *)(iVar2 + 0x5d) = 3;
  x022_actor_set_anim(0x3f,2);
  x022_actor_walk_to(0x3f,0x2700000,0x1d00000);
  x022_say(0x3f,0x80);
  x022_actor_turn_toward(0x16,0x3f);
  x022_actor_turn_toward(0x3e,0x3f);
  x022_actor_boing(0x16,1);
  x022_actor_boing(0x3e,1);
  x022_actor_wait_script(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_turn_toward(0x17,0x3f);
  iVar2 = x022_actor_get(0x3f);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 2;
  iVar2 = x022_actor_get(0x3f);
  *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) | 0x40;
  x022_camera_follow(0x3f,1);
  x022_actor_set_anim(0x3f,1);
  pwVar1 = (*(s16 *volatile *)0x0603CA80);
  pwVar1[4] = 0;
  pwVar1[5] = 8;
  pwVar1[10] = 0x2000;
  pwVar1[1] = 0x2800;
  *pwVar1 = 0x400;
  x022_camera_set_speed(0x80000,0x40000);
  x022_actor_turn_toward(0x14,0x3f);
  x022_actor_turn_toward(0x15,0x3f);
  x022_wait(0x14);
  pwVar1 = (*(s16 *volatile *)0x0603CA80);
  pwVar1[8] = 0;
  pwVar1[9] = 0xc;
  *(dword *)(pwVar1 + 2) = 0xfe800000;
  x022_wait(10);
  x022_say(0x17,0x80);
  x022_say(0x16,0x80);
  x022_actor_set_anim(0x3f,4);
  x022_actor_wait_anim(0x3f);
  x022_say(0x3f,0x80);
  x022_say(0x3e,0x80);
  x022_say(0x3e,0x80);
  x022_say(0x14,0x80);
  x022_actor_set_anim(0x3f,3);
  x022_actor_wait_anim(0x3f);
  x022_say(0x3f,0x80);
  s1st_sound_cmd(0x16);
  x022_wait(0x14);
  pwVar1 = (*(s16 *volatile *)0x0603CA80);
  pwVar1[8] = 0;
  pwVar1[9] = 8;
  *(dword *)(pwVar1 + 2) = 0xfe000000;
  x022_flash(3);
  iVar2 = x022_actor_get(0x40);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 2;
  iVar2 = x022_actor_get(0x40);
  *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) | 0x40;
  iVar2 = x022_actor_get(0x40);
  *(uint *)(iVar2 + 0x10) = (uint)(*(volatile u8 *)0x060B66AA) * -0x20000;
  x022_actor_set_pos(0x40,0x2b00000,0x1b00000);
  x022_actor_run_script(0x40,0x6062e80);
  s1st_sound_cmd(0x22d);
  x022_wait(0xf);
  x022_flash(3);
  iVar2 = x022_actor_get(0x41);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 2;
  iVar2 = x022_actor_get(0x41);
  *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) | 0x40;
  iVar2 = x022_actor_get(0x41);
  *(uint *)(iVar2 + 0x10) = (uint)(*(volatile u8 *)0x060B6824) * -0x20000;
  x022_actor_set_pos(0x41,0x2500000,0x2100000);
  x022_actor_run_script(0x41,0x6062e80);
  s1st_sound_cmd(0x22d);
  x022_wait(10);
  x022_flash(3);
  iVar2 = x022_actor_get(0x42);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 2;
  iVar2 = x022_actor_get(0x42);
  *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) | 0x40;
  iVar2 = x022_actor_get(0x42);
  *(uint *)(iVar2 + 0x10) = (uint)(*(volatile u8 *)0x060B6526) * -0x20000;
  x022_actor_set_pos(0x42,0x2700000,0x1500000);
  x022_actor_run_script(0x42,0x6062e80);
  s1st_sound_cmd(0x22d);
  x022_wait(5);
  x022_flash(3);
  iVar2 = x022_actor_get(0x43);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 2;
  iVar2 = x022_actor_get(0x43);
  *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) | 0x40;
  iVar2 = x022_actor_get(0x43);
  *(uint *)(iVar2 + 0x10) = (uint)(*(volatile u8 *)0x060B66A4) * -0x20000;
  x022_actor_set_pos(0x43,0x2500000,0x1b00000);
  x022_actor_run_script(0x43,0x6062e80);
  s1st_sound_cmd(0x22d);
  x022_wait(0x1e);
  x022_say(0x3f,0x80);
  x022_say(0x14,0x80);
  x022_camera_follow(0x14,0);
  pwVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0xd000;
  *pwVar1 = 0xec00;
  *(*(u16 *volatile *)0x0603CA20) = 0xec00;
  pwVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  *(dword *)(pwVar1 + 2) = 0xfe800000;
  *(*(u32 *volatile *)0x0603CA2C) = 0xfe800000;
  x022_camera_move(-1,-1,-1,0);
  x022_actor_set_pos(0x14,0x10000000,0x10000000);
  x022_actor_set_pos(1,0xd00000,0x2700000);
  x022_actor_boing(0x15,1);
  x022_actor_wait_script(0x15);
  x022_say(0x15,0x80);
  x022_actor_turn_toward(0x15,1);
  x022_actor_set_anim(0x15,3);
  x022_actor_wait_anim(0x15);
  x022_actor_turn_toward(0x15,0x3f);
  x022_actor_set_anim(0x15,5);
  x022_actor_wait_anim(0x15);
  x022_say(0x15,0x80);
  x022_say(0x3e,0x80);
  x002_force_join(0x15);
  x002_force_join(0x16);
  x002_force_join(0x17);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  (*(volatile u32 *)0x06023AF4) = 0x1e;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0x1e);
  s1st_fade_wait();
  s1st_sound_cmd(0xf0);
  x002_cutscene_end();
  return;
}

ORIG(0x06060008) void f_06060008(void)
{
  int iVar1;
  int iVar2;
  
  x002_cutscene_begin();
  iVar1 = x022_camera_obj();
  *(undefined1 *)(iVar1 + 0x5d) = 0;
  x022_camera_move(0x2700000,0xff800000,0x1f00000,0);
  x022_actors_add(0x6063690);
  x022_actors_add(0x60635e8);
  iVar1 = x022_spotlight(0x4298);
  x022_actor_set_anim(0x3f,6);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  (*(volatile u32 *)0x06023B04) = 0x991;
  x022_wait(0x14);
  x022_actor_boing(0x3f,1);
  x022_actor_wait_script(0x3f);
  x022_wait(0xe);
  x022_actor_set_anim(0x3f,10);
  x022_actor_wait_anim(0x3f);
  x022_say(0x3f,0x80);
  x022_actor_set_anim(0x3f,7);
  x022_actor_wait_anim(0x3f);
  iVar2 = x022_actor_get(0x3f);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 2;
  iVar2 = x022_actor_get(0x3f);
  *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) | 0x40;
  x022_actor_run_script(0x3f,0x606396c);
  x022_obj_place_xz(iVar1,0x2700000,0x1e00000);
  x022_obj_set_script(iVar1,0x6063720);
  s1st_sound_cmd(0x22d);
  x022_actor_wait_script(0x3f);
  x022_actor_set_pos(0x3f,0x8100000,0xfbf00000);
  x022_wait(0x1e);
  x022_camera_follow(0x14,1);
  x022_actor_boing(0x14,1);
  x022_actor_boing(0x15,1);
  x022_actor_boing(0x17,1);
  x022_actor_boing(0x16,1);
  x022_actor_boing(0x3e,1);
  x022_actor_wait_script(0x3e);
  x022_wait(10);
  x022_actor_run_script(0x14,0x6063798);
  x022_actor_run_script(0x15,0x6063798);
  x022_actor_run_script(0x17,0x6063798);
  x022_actor_run_script(0x16,0x6063798);
  x022_actor_run_script(0x3e,0x6063798);
  x022_wait(0x3c);
  x022_actor_stop(0x16);
  x022_actor_turn_to(0x16,0x7000);
  x022_actor_balloon(0x16,0);
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_move(0x2f00000,0,0x1700000,1);
  x022_wait(0x1e);
  iVar2 = x022_actor_get(0x3f);
  *(undefined4 *)(iVar2 + 0x10) = 0;
  x022_actor_set_pos(0x3f,0x2f00000,0x1600000);
  x022_actor_run_script(0x3f,0x6062e80);
  x022_obj_place_xz(iVar1,0x2f00000,0x1600000);
  x022_obj_set_script(iVar1,0x6063720);
  s1st_sound_cmd(0x22d);
  x022_actor_wait_script(0x3f);
  iVar1 = x022_actor_get(0x3f);
  *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) & 0xbf;
  x022_actor_set_anim(0x3f,9);
  x022_actor_wait_anim(0x3f);
  x022_wait(0x14);
  x022_actor_set_anim(0x3f,0xc);
  x022_actor_wait_anim(0x3f);
  x022_actor_turn_toward(0x3f,0x14);
  x022_wait(8);
  x022_say(0x16,0x80);
  x022_actor_run_script_tgt(0x14,0x1003f,0x6062a2c);
  x022_actor_run_script_tgt(0x15,0x1003f,0x6062a2c);
  x022_actor_run_script_tgt(0x17,0x1003f,0x6062a2c);
  x022_actor_run_script_tgt(0x3e,0x1003f,0x6062a2c);
  x022_actor_boing(0x3f,1);
  x022_actor_wait_script(0x3f);
  x022_wait(10);
  x022_actor_set_anim(0x3f,4);
  x022_actor_wait_anim(0x3f);
  x022_wait(0x14);
  x022_actor_set_speed(0x3f,0x60000,0x30000);
  x022_actor_run_script(0x3f,0x60639c0);
  x022_wait(10);
  x022_actor_stop(0x14);
  x022_actor_stop(0x15);
  x022_actor_stop(0x17);
  x022_actor_stop(0x3e);
  x022_camera_follow(0x14,1);
  x022_wait(0x1e);
  x022_actor_turn_toward(0x17,0x16);
  x022_say(0x17,0x80);
  x022_actor_turn_toward(0x16,0x17);
  x022_actor_set_anim(0x16,3);
  x022_actor_wait_anim(0x16);
  x022_actor_boing(0x3e,1);
  x022_actor_wait_script(0x3e);
  x022_actor_turn_toward(0x3e,0x14);
  x022_say(0x3e,0x80);
  x022_actor_boing(0x16,1);
  x022_actor_wait_script(0x16);
  x022_actor_turn_toward(0x16,0x3e);
  x022_say(0x16,0x80);
  x022_actor_boing(0x3e,1);
  x022_actor_wait_script(0x3e);
  x022_actor_turn_toward(0x3e,0x15);
  x022_actor_set_anim(0x15,3);
  x022_actor_wait_anim(0x15);
  x022_actor_turn_toward(0x15,0x16);
  x022_actor_turn_toward(0x3e,0x17);
  x022_actor_turn_toward(0x14,0x17);
  x022_say(0x15,0x80);
  x022_actors_face_each_other(0x17,0x16);
  x022_wait(10);
  x022_actor_set_anim(0x17,3);
  x022_actor_set_anim(0x16,3);
  x022_actor_wait_anim(0x16);
  x022_wait(0xf);
  x022_actor_run_script(0x17,0x60639e8);
  x022_actor_run_script(0x16,0x60639e8);
  x022_actor_run_script_tgt(0x14,0x10016,0x6062a2c);
  x022_wait(0x5a);
  x022_actor_stop(0x14);
  x022_actors_face_each_other(0x14,0x3e);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_wait(10);
  x022_actors_face_each_other(0x14,0x15);
  x022_actor_set_anim(0x15,3);
  x022_wait(5);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_wait(0xf);
  x022_actor_set_anim(0x15,2);
  x022_actor_set_anim(0x3e,2);
  iVar1 = x022_actor_get(0x14);
  if (iVar1 != 0) {
    x022_actor_walk_to(0x15,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
  }
  iVar1 = x022_actor_get(0x14);
  if (iVar1 != 0) {
    x022_actor_walk_to(0x3e,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
  }
  x022_actor_wait_move(0x15);
  x022_actor_set_pos(0x15,0x10000000,0x10000000);
  x022_actor_set_pos(0x3e,0x10000000,0x10000000);
  x002_flag_clear(0x12f);
  x002_force_nibble_set(0x58,0);
  x002_force_party_resize(0xc);
  x002_force_nibble_set(0x5c,0);
  x002_force_party_resize(0xc);
  x002_cutscene_end();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605EF8C ((s32 (*)())FN(0x0605EF8C))
void f_0605F208(void);

ORIG(0x0605F208) void f_0605F208(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3d,0x14);
  iVar1 = x002_flag_test(0x3a9);
  if (iVar1 == 0) {
    iVar1 = x002_flag_test(0x280);
    if (iVar1 == 0) {
      x002_flag_set(0x280);
      (*(volatile u32 *)0x06023B04) = 0x997;
      x022_say(0x3d,0x80);
    }
    f_0605EF8C(0x3d,0xa29);
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x997;
    x022_say(0x3d,0x80);
  }
  x002_cutscene_end();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-10: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x008_texts_free ((s32 (*)())0x06054590)
#define f_0605E1D8 ((s32 (*)())FN(0x0605E1D8))
#define f_0605E2B0 ((s32 (*)())FN(0x0605E2B0))
void f_0605E6D8(int param_1);

ORIG(0x0605E6D8) void f_0605E6D8(int param_1)
{
  /* funcdiff: --stub 0028C00C=0,0028C048=0,0028C018=-1,0028C024=0,060368A8=0,060369D4=0,06036914=0 --nargs 0028C00C=1,0028C048=2,0028C018=3,0028C024=1,060368A8=4,060369D4=0,06036914=2 */  /* X024 church menu is not loaded in the test state; answers -1 (cancel); the message windows stubbed as in S2 x1blanch */
  u32 pipe_frame[31];   /* the stack locals at Ghidra's offsets */
  ushort uVar1;
  ushort uVar2;
  int bVar4;
  short sVar3;
  int iVar5;
  int iVar6;
  ushort *puVar7;
  short *psVar8;
  int iVar9;
  int a1;
  
  psVar8 = ((short *)((u8 *)pipe_frame + 0x0));
  bVar4 = 0;
  (*(code *)0x28c00c)(1);
  (*(code *)0x28c048)(0x998,0x998);
  iVar5 = (*(code *)0x2431230)(0,((short *)((u8 *)pipe_frame + 0x0)));
  iVar9 = 0;
  if (0 < iVar5) {
    do {
      iVar6 = x002_get_unit_record((int)*psVar8);
      iVar9 = iVar9 + 1;
      if (*(short *)(iVar6 + 0x36) == 0) {
        bVar4 = 1;
        break;
      }
      psVar8 = psVar8 + 1;
    } while (iVar9 < iVar5);
  }
  f_0605E2B0(1);
  iVar5 = 0;
  do {
    iVar9 = x002_get_unit_record(param_1);
    uVar1 = *(ushort *)(iVar9 + iVar5 * 2 + 0x2c);
    a1 = (int)(short)uVar1;
    iVar6 = (int)(short)(uVar1 & 0x1ff);
    puVar7 = (ushort *)x002_item_data(iVar6);
    uVar2 = *puVar7;
    iVar9 = x002_item_data(iVar6);
    if ((*(byte *)(iVar9 + 3) & 1) != 0) {
      iVar9 = x002_give_item(param_1,a1);
      if (iVar9 == -1) {
        if (!bVar4) {
          x003_msg_window((*(volatile u32 *)0x06063DEC) + 4,0x57,0x14,0x81);
          x003_msg_arg_set(iVar6,2);
          x003_msg_window((*(volatile u32 *)0x06063DEC) + 7,0x57,0x14,0x81);
          iVar9 = x002_get_unit_record(param_1);
          *(undefined2 *)(iVar9 + iVar5 * 2 + 0x2c) = 0;
          x002_depot_add(a1);
          f_0605E1D8(-(uint)(uVar2 >> 2));
          break;
        }
        x003_msg_window((*(volatile u32 *)0x06063DEC) + 4,0x57,0x14,0x81);
        x003_msg_arg_set(iVar6,2);
        x003_msg_window((*(volatile u32 *)0x06063DEC) + 5,0x57,0x14,0x81);
        while( true ) {
          iVar9 = (*(code *)0x28c018)(1,0,uVar1 & 0x1ff);
          x003_windows_close_all();
          if (iVar9 == -1) {
            (*(code *)0x28c024)(1);
            x003_msg_window((*(volatile u32 *)0x06063DEC) + 6,0x57,0x14,0x81);
            x003_windows_close_all();
            return;
          }
          sVar3 = ((short *)((u8 *)pipe_frame + 0x0))[iVar9];
          iVar9 = x002_get_unit_record((int)sVar3);
          if (*(short *)(iVar9 + 0x36) == 0) break;
          x008_texts_free();
          s1st_sound_cmd(0x202);
        }
        (*(code *)0x28c024)(1);
        x002_give_item((int)sVar3,a1);
      }
      iVar9 = x002_get_unit_record(param_1);
      *(undefined2 *)(iVar5 * 2 + iVar9 + 0x2c) = 0;
      f_0605E1D8(-(uint)(uVar2 >> 2));
    }
    iVar5 = iVar5 + 1;
  } while (iVar5 < 2);
  iVar5 = x002_get_unit_record(param_1);
  *(undefined1 *)(iVar5 + 0xa6) = 0;
  x002_unit_recalc(param_1);
  s1st_sound_cmd(0x101);
  f_0605E204(0xf0,0x98);
  x003_msg_arg_set(param_1,1);
  s1st_jingle_wait();
  x003_msg_window((*(volatile u32 *)0x06063DEC) + 3,0x57,0x14,0x81);
  return;
}

