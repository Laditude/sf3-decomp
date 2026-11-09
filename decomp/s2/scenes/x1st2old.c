/* X1ST2OLD.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0605F900 ((s32 (*)())FN(0x0605F900))
#define f_0605F978 ((s32 (*)())FN(0x0605F978))
void f_0605E06C(void);
void f_0605E108(void);
void f_0605E28C(void);
void f_0605E340(void);
void f_0605E404(void);
void f_0605E4C8(void);
void f_0605E58C(void);
void f_0605E650(void);
void f_0605E714(void);
void f_0605E7D8(void);
void f_0605E89C(void);
void f_0605E8EC(void);
void f_0605E9C4(void);
undefined4 f_0605EA60(void);

ORIG(0x0605E06C) void f_0605E06C(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x45,0x14);
  iVar1 = x002_flag_test(0x489);
  if (iVar1 == 1) {
    (*(volatile u32 *)0x06023B04) = 0x96e;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x96f;
    x022_say(0x45,0x80);
    iVar1 = x022_ask_yes_no(0x14,0);
    if (iVar1 != 0) {
      (*(volatile u32 *)0x06023B04) = 0x971;
    }
  }
  x022_say(0x45,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E108) void f_0605E108(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x46,0x14);
  iVar1 = x002_flag_test(0x941);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x972;
    x022_camera_yaw_to(0xffa60000,0x3c);
    x022_wait(0x46);
    x022_actor_set_anim(0x14,2);
    x022_actor_walk_to(0x14,0x1f00000,0x5900000);
    x022_actor_wait_move(0x14);
    x022_actor_set_anim(0x14,1);
    x022_actor_turn_to(0x14,-0x4000);
    x022_wait(5);
    x022_say(0x46,0x80);
    iVar1 = x022_ask_yes_no(0x14,0);
    if (iVar1 != 1) {
      (*(volatile u32 *)0x06023B04) = 0x973;
    }
    x022_say(0x46,0x80);
    x002_flag_set(0x941);
    x002_flag_set(0x280);
    x022_actor_turn_to(0x46,0x4000);
    x022_wait(10);
    iVar1 = x022_actor_get(0x46);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
    x022_actor_set_anim(0x46,2);
    x022_actor_walk_to(0x46,0x1b00000,0x5b00000);
    x022_actor_wait_move(0x46);
    x022_actor_set_anim(0x46,1);
    x022_wait(1);
    iVar1 = x022_actor_get(0x46);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x973;
  }
  x022_say(0x46,0x80);
  x022_actor_turn_to(0x46,0x4000);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E28C) void f_0605E28C(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x3c3);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x975;
    x022_actor_boing(0xe,3);
    x022_wait(10);
    s1st_sound_cmd(0x24d);
    x022_say(0xe,0x80);
    x022_say(-1,0x80);
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x998;
    x022_actor_boing(0xe,3);
    x022_wait(10);
    s1st_sound_cmd(0x24d);
    x022_say(0xe,0x80);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605E340) void f_0605E340(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(3);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  f_0605F900(0xc2,0x6061e0c);
  f_0605F978(0xc2);
  x022_wait(10);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x2f00000,0x6700000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 3;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E404) void f_0605E404(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(4);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  f_0605F900(0xc5,0x6061e0c);
  f_0605F978(0xc5);
  x022_wait(10);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x3840000,0x5dc0000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 4;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E4C8) void f_0605E4C8(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(5);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  f_0605F900(0xc3,0x6061e0c);
  f_0605F978(0xc3);
  x022_wait(10);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x3700000,0x3b00000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 5;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E58C) void f_0605E58C(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(6);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  f_0605F900(0xbe,0x6061e0c);
  f_0605F978(0xbe);
  x022_wait(10);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x2260000,0x4310000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 6;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E650) void f_0605E650(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(7);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  f_0605F900(0xbd,0x6061e0c);
  f_0605F978(0xbd);
  x022_wait(10);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x1d00000,0x4f00000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 7;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E714) void f_0605E714(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(8);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  f_0605F900(0xc1,0x6061e0c);
  f_0605F978(0xc1);
  x022_wait(10);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x1f00000,0x6300000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 8;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E7D8) void f_0605E7D8(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(9);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  f_0605F900(0xc4,0x6061e0c);
  f_0605F978(0xc4);
  x022_wait(10);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x3300000,0x4e00000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 9;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E89C) void f_0605E89C(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x9ae;
  x022_say(-1,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E8EC) void f_0605E8EC(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x280);
  if (iVar1 != 0) {
    x002_flag_set(0x138);
    x002_cutscene_begin();
    x002_prefetch_exit(0xb);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
    f_0605F900(200,0x6061e0c);
    f_0605F978(200);
    x022_wait(10);
    x022_actor_set_speed(0x14,0x20000,0x10000);
    s1st_sound_cmd(0x20c);
    x022_actor_set_anim(0x14,2);
    x022_actor_walk_to(0x14,0x1900000,0x5900000);
    x022_wait(10);
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xb;
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E9C4) void f_0605E9C4(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x945);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9ac;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9ad;
  }
  x022_say(0x8b4,0x80);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x3200000,0x2f00000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x002_cutscene_end();
  return;
}

ORIG(0x0605EA60) undefined4 f_0605EA60(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x3c3);
  if (iVar1 == 1) {
    x022_cutscene_start(0x6060eb8);
  }
  iVar1 = x002_flag_test(0x46f);
  if ((iVar1 != 1) || (iVar1 = x002_flag_test(0x46d), iVar1 != 0)) {
    x022_actor_set_pos(0xe,0x10000000,0x10000000);
  }
  iVar1 = x002_flag_test(0x941);
  if (iVar1 == 1) {
    x002_flag_set(0x280);
    x022_actor_set_pos(0x46,0x1b00000,0x5b00000);
  }
  x002_cutscene_end();
  return 0;
}

