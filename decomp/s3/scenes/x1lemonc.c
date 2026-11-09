/* X1LEMONC.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0605E06C ((s32 (*)())FN(0x0605E06C))
#define f_0605FBF8 ((s32 (*)())FN(0x0605FBF8))
#define f_0605FC70 ((s32 (*)())FN(0x0605FC70))
void f_0605E0AC(void);
void f_0605E18C(void);
void f_0605E25C(void);
void f_0605E32C(void);
void f_0605E3FC(void);
void f_0605E4CC(void);
void f_0605E59C(void);
void f_0605E66C(void);
void f_0605E738(void);
void f_0605E808(void);
void f_0605E8D8(void);
void f_0605E9A8(void);
int f_0605EA7C(void);
void f_0605EB28(void);
void f_0605EBB4(void);
void f_0605EC28(void);
undefined4 f_0605ECC4(void);

ORIG(0x0605E0AC) void f_0605E0AC(void)
{
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x969;
  x022_camera_yaw_to(0xffa60000,0x28);
  x022_wait(0x28);
  s1st_sound_cmd(0x22e);
  x022_actor_balloon(0x40,0);
  x022_wait(0x14);
  x022_actor_set_anim(0x40,2);
  x022_actor_walk_to(0x40,0x5900000,0x3f00000);
  x022_actor_wait_move(0x40);
  x022_actor_set_anim(0x40,1);
  x022_actor_set_anim(0x40,2);
  x022_actor_walk_to(0x40,0x5500000,0x3f00000);
  x022_actor_wait_move(0x40);
  x022_actor_set_anim(0x40,1);
  x022_actor_run_script(0x40,0x606195c);
  x002_cutscene_end();
  x002_flag_set(0xca5);
  return;
}

ORIG(0x0605E18C) void f_0605E18C(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(1);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
  f_0605FBF8(0x3cf,0x6062de8);
  f_0605FC70(0x3cf);
  x022_wait(10);
  x022_actor_set_speed((*(volatile u32 *)0x0606310C),0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim((*(volatile u32 *)0x0606310C),2);
  x022_actor_walk_to((*(volatile u32 *)0x0606310C),0x1500000,0x2100000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E25C) void f_0605E25C(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(2);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
  f_0605FBF8(0x27a,0x6062de8);
  f_0605FC70(0x27a);
  x022_wait(10);
  x022_actor_set_speed((*(volatile u32 *)0x0606310C),0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim((*(volatile u32 *)0x0606310C),2);
  x022_actor_walk_to((*(volatile u32 *)0x0606310C),0x1100000,0x3100000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E32C) void f_0605E32C(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(3);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  f_0605FBF8(0x27b,0x6062de8);
  f_0605FC70(0x27b);
  x022_wait(10);
  x022_actor_set_speed((*(volatile u32 *)0x0606310C),0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim((*(volatile u32 *)0x0606310C),2);
  x022_actor_walk_to((*(volatile u32 *)0x0606310C),0x2b00000,0x3700000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 3;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E3FC) void f_0605E3FC(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(4);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  f_0605FBF8(0x27c,0x6062de8);
  f_0605FC70(0x27c);
  x022_wait(10);
  x022_actor_set_speed((*(volatile u32 *)0x0606310C),0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim((*(volatile u32 *)0x0606310C),2);
  x022_actor_walk_to((*(volatile u32 *)0x0606310C),0x2b00000,0x4100000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 4;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E4CC) void f_0605E4CC(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(5);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  f_0605FBF8(0x27d,0x6062de8);
  f_0605FC70(0x27d);
  x022_wait(10);
  x022_actor_set_speed((*(volatile u32 *)0x0606310C),0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim((*(volatile u32 *)0x0606310C),2);
  x022_actor_walk_to((*(volatile u32 *)0x0606310C),0x1300000,0x3f00000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 5;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E59C) void f_0605E59C(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(6);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  f_0605FBF8(0x27e,0x6062de8);
  f_0605FC70(0x27e);
  x022_wait(10);
  x022_actor_set_speed((*(volatile u32 *)0x0606310C),0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim((*(volatile u32 *)0x0606310C),2);
  x022_actor_walk_to((*(volatile u32 *)0x0606310C),0x1300000,0x4900000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 6;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E66C) void f_0605E66C(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(7);
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  f_0605FBF8(0x286,0x6062de8);
  f_0605FC70(0x286);
  x022_wait(10);
  x022_actor_set_speed((*(volatile u32 *)0x0606310C),0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim((*(volatile u32 *)0x0606310C),2);
  x022_actor_walk_to((*(volatile u32 *)0x0606310C),0x6b00000,0x4900000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 7;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E738) void f_0605E738(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(8);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  f_0605FBF8(0x293,0x6062de8);
  f_0605FC70(0x293);
  x022_wait(10);
  x022_actor_set_speed((*(volatile u32 *)0x0606310C),0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim((*(volatile u32 *)0x0606310C),2);
  x022_actor_walk_to((*(volatile u32 *)0x0606310C),0x5700000,0x4500000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 8;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E808) void f_0605E808(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(9);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  f_0605FBF8(0x287,0x6062de8);
  f_0605FC70(0x287);
  x022_wait(10);
  x022_actor_set_speed((*(volatile u32 *)0x0606310C),0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim((*(volatile u32 *)0x0606310C),2);
  x022_actor_walk_to((*(volatile u32 *)0x0606310C),0x6d00000,0x3300000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 9;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E8D8) void f_0605E8D8(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(10);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
  f_0605FBF8(0x3d0,0x6062de8);
  f_0605FC70(0x3d0);
  x022_wait(10);
  x022_actor_set_speed((*(volatile u32 *)0x0606310C),0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim((*(volatile u32 *)0x0606310C),2);
  x022_actor_walk_to((*(volatile u32 *)0x0606310C),0x6900000,0x2100000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 10;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E9A8) void f_0605E9A8(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(0xb);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  f_0605FBF8(3,0x6062de8);
  f_0605FBF8(2,0x6062d88);
  f_0605FC70(2);
  x022_wait(10);
  x022_actor_set_speed((*(volatile u32 *)0x0606310C),0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_run_script((*(volatile u32 *)0x0606310C),0x6061930);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xb;
  x002_cutscene_end();
  return;
}

ORIG(0x0605EA7C) int f_0605EA7C(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  s1st_debug_print(0x605ea6c,10,0xc);
  x002_flagbyte_set(0xce0,1);
  s1st_sound_cmd(0x20c);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xc;
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605EB28) void f_0605EB28(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actors_face_each_other((*(volatile u32 *)0x0606310C),0x43);
  x022_wait(5);
  iVar1 = x002_flag_test(0xcac);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x97c;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x97d;
  }
  x022_say(0x43,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605EBB4) void f_0605EBB4(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actors_face_each_other((*(volatile u32 *)0x0606310C),0x43);
  x022_wait(5);
  (*(volatile u32 *)0x06023B04) = 0x96c;
  x022_say(0x43,0x80);
  x002_flag_set(0xcee);
  x002_cutscene_end();
  return;
}

ORIG(0x0605EC28) void f_0605EC28(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x97f;
  x022_actors_face_each_other(0x45,(*(volatile u32 *)0x0606310C));
  x022_wait(5);
  x022_say(0x45,0x80);
  iVar1 = x022_ask_yes_no((*(volatile u32 *)0x0606310C),0);
  if (iVar1 != 0) {
    (*(volatile u32 *)0x06023B04) = 0x981;
  }
  x022_say(0x45,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605ECC4) undefined4 f_0605ECC4(void)
{
  bool bVar1;
  int iVar2;
  
  iVar2 = (int)*(short *)((*(volatile u32 *)0x0602A054) + 0x12);
  bVar1 = 1 < iVar2 - 1U;
  if (((!bVar1) || (bVar1 = (uint)bVar1 < iVar2 - 3U, !bVar1)) || (iVar2 - 5U <= (uint)bVar1)) {
    f_0605E06C();
  }
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x102) == '\x01') {
    (*(volatile u32 *)0x0606310C) = 0;
  }
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x102) == '\x02') {
    (*(volatile u32 *)0x0606310C) = 0x14;
  }
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x102) == '\x03') {
    (*(volatile u32 *)0x0606310C) = 7;
  }
  x002_cutscene_begin();
  iVar2 = x002_flag_test(0x3ed);
  if (iVar2 == 1) {
    (*(volatile u32 *)0x0606310C) = 7;
    x022_cutscene_start(0x6061cd8);
    iVar2 = x002_flag_test(0xca5);
    if (iVar2 == 0) {
      x002_flag_set(0xca5);
    }
  }
  iVar2 = x002_flag_test(0xca5);
  if ((iVar2 == 1) && (iVar2 = x002_flag_test(0x3ed), iVar2 == 0)) {
    x022_actor_set_pos(0x40,0x5500000,0x3f00000);
    x022_actor_turn_to(0x40,-0x4000);
    x022_actor_run_script(0x40,0x606195c);
  }
  x002_cutscene_end();
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
int f_0605EAE0(void);

ORIG(0x0605EAE0) int f_0605EAE0(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x985;
  x022_say(-1,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

