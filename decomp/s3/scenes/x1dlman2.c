/* X1DLMAN2.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605EB44 ((s32 (*)())FN(0x0605EB44))
#define f_060603E8 ((s32 (*)())FN(0x060603E8))
#define f_06060460 ((s32 (*)())FN(0x06060460))
void f_0605E06C(void);
void f_0605E0CC(void);
void f_0605E190(void);
void f_0605E254(void);
void f_0605E318(void);
void f_0605E3DC(void);
void f_0605E4A0(void);
void f_0605E564(void);
void f_0605E628(void);
void f_0605E6EC(void);
void f_0605E7B0(void);
void f_0605E874(void);
undefined4 f_0605E938(void);

ORIG(0x0605E06C) void f_0605E06C(void)
{
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x5540000,0x3fe0000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E0CC) void f_0605E0CC(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(4);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  f_060603E8(0x212,0x60622e4);
  f_06060460(0x212);
  x022_wait(10);
  x022_actor_set_speed(7,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x3320000,0x4bb0000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 4;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E190) void f_0605E190(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(5);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xd000;
  f_060603E8(0xe5,0x6062284);
  f_06060460(0xe5);
  x022_wait(10);
  x022_actor_set_speed(7,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x3640000,0x53a0000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 5;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E254) void f_0605E254(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(6);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xb000;
  f_060603E8(0x121,0x6062284);
  f_06060460(0x121);
  x022_wait(10);
  x022_actor_set_speed(7,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x3850000,0x3070000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 6;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E318) void f_0605E318(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(7);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
  f_060603E8(0x185,0x6062284);
  f_06060460(0x185);
  x022_wait(10);
  x022_actor_set_speed(7,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x4300000,0x2900000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 7;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E3DC) void f_0605E3DC(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(8);
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  f_060603E8(0x188,0x6062284);
  f_06060460(0x188);
  x022_wait(10);
  x022_actor_set_speed(7,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x5300000,0x5f00000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 8;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E4A0) void f_0605E4A0(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(9);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xb000;
  f_060603E8(0x18b,0x6062284);
  f_06060460(0x18b);
  x022_wait(10);
  x022_actor_set_speed(7,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x5d00000,0x6500000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 9;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E564) void f_0605E564(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(10);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
  f_060603E8(0x184,0x60622e4);
  f_06060460(0x184);
  x022_wait(10);
  x022_actor_set_speed(7,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x3100000,0x3b00000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 10;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E628) void f_0605E628(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(0xb);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
  f_060603E8(0x186,0x6062284);
  f_06060460(0x186);
  x022_wait(10);
  x022_actor_set_speed(7,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x5300000,0x2900000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xb;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E6EC) void f_0605E6EC(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(0xc);
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = 0;
  f_060603E8(0x187,0x6062284);
  f_06060460(0x187);
  x022_wait(10);
  x022_actor_set_speed(7,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x4b00000,0x5f00000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xc;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E7B0) void f_0605E7B0(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(0xd);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xd000;
  f_060603E8(0x120,0x6062284);
  f_06060460(0x120);
  x022_wait(10);
  x022_actor_set_speed(7,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x3e90000,0x5b80000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xd;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E874) void f_0605E874(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(0xe);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x5000;
  f_060603E8(0x189,0x6062284);
  f_06060460(0x189);
  x022_wait(10);
  x022_actor_set_speed(7,0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x39c0000,0x606 << 16);  /* 16.16 position, written as a shift: as 0x6060000 the build tools took it for an address in this file */
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xe;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E938) undefined4 f_0605E938(void)
{
  int iVar1;
  uint uVar2;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(1000);
  if (iVar1 == 1) {
    iVar1 = x002_flag_test(0xca1);
    if (iVar1 == 0) {
      x022_load_char_sprites(0x6061312,0x230000);
      s1st_load_wait();
      x022_cutscene_start(0x6061200);
      iVar1 = x022_actor_get(0);
      *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
      iVar1 = x022_actor_get(0);
      *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
      f_0605EB44();
      x002_flag_set(0xca1);
    }
    else {
      x022_load_char_sprites(0x6061308,0x230000);
      s1st_load_wait();
      x022_cutscene_start(0x6061188);
      iVar1 = x022_actor_get(0);
      *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
      iVar1 = x022_actor_get(0);
      *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
      iVar1 = x022_actor_get(0x13);
      *(undefined1 *)(iVar1 + 0x5d) = 0;
      iVar1 = x022_actor_get(0x13);
      *(dword *)(iVar1 + 0x10) = *(int *)(iVar1 + 0x10) - 0x1e0000;
      iVar1 = x022_actor_get(0x13);
      *(dword *)(iVar1 + 0x40) = 0x80000000;
      iVar1 = x022_actor_get(0x13);
      *(undefined1 *)(iVar1 + 0x5d) = 6;
      iVar1 = x022_actor_get(0);
      *(undefined1 *)(iVar1 + 0x61) = 4;
    }
    x022_set_talk(0x6061438);
  }
  else {
    iVar1 = x022_actor_get(0x3d);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
    iVar1 = x022_actor_get(0x3d);
    *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
    iVar1 = x022_actor_get(0x3e);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
    iVar1 = x022_actor_get(0x3e);
    *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
    iVar1 = x022_actor_get(0x3f);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
    iVar1 = x022_actor_get(0x3f);
    *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
    iVar1 = x022_actor_get(0x40);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
    iVar1 = x022_actor_get(0x40);
    *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
    iVar1 = x022_actor_get(0x34);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
    iVar1 = x022_actor_get(0x34);
    *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
    iVar1 = x022_actor_get(0x34);
    *(char *)(iVar1 + 0x5d) = *(char *)(iVar1 + 0x5d) + '\x04';
    uVar2 = x002_force_nibble_get(0xd0);
    if ((uVar2 & 7) == 0) {
      x022_actor_set_pos(0x34,0x10000000,0x10000000);
    }
  }
  x002_cutscene_end();
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#undef f_0605EB44
void f_0605EB44(void);

ORIG(0x0605EB44) void f_0605EB44(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  iVar2 = x022_actor_get(0x2b);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x022_actor_get(0x28);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x022_actor_get(0x1f);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x022_actor_get(0x3e);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x022_actor_get(0x20);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x022_actor_get(0x3d);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x022_actor_get(10);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  x022_actor_set_pos(0x20,0x39c0000,0x606 << 16);
  x022_actor_turn_to(0x20,-0x1000);
  iVar2 = x022_actor_get(0x31);
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  iVar2 = x022_actor_get(0x31);
  *(dword *)(iVar2 + 0x10) = *(int *)(iVar2 + 0x10) - 0x1e0000;
  iVar2 = x022_actor_get(0x31);
  *(dword *)(iVar2 + 0x40) = 0x80000000;
  iVar2 = x022_actor_get(0x13);
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  iVar2 = x022_actor_get(0x13);
  *(dword *)(iVar2 + 0x10) = *(int *)(iVar2 + 0x10) - 0x1e0000;
  iVar2 = x022_actor_get(0x13);
  *(dword *)(iVar2 + 0x40) = 0x80000000;
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_move(0x3160000,0,0x6260000,0);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x5000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  iVar2 = x022_actor_get(0x31);
  *(undefined1 *)(iVar2 + 0x5d) = 6;
  iVar2 = x022_actor_get(0x13);
  *(undefined1 *)(iVar2 + 0x5d) = 6;
  x022_actor_set_speed(7,0x40000,0x20000);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x3100000,0x5f00000,0x60);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  iVar2 = x022_actor_get(7);
  x022_actor_set_pos(0x2b,(int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,
                     (int)(short)((uint)*(undefined4 *)(iVar2 + 0x14) >> 0x10) << 0x10);
  x022_actor_set_pos(0x28,(int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,
                     (int)(short)((uint)*(undefined4 *)(iVar2 + 0x14) >> 0x10) << 0x10);
  x022_actor_set_pos(0x3d,(int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,
                     (int)(short)((uint)*(undefined4 *)(iVar2 + 0x14) >> 0x10) << 0x10);
  x022_actor_set_pos(0x3e,(int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,
                     (int)(short)((uint)*(undefined4 *)(iVar2 + 0x14) >> 0x10) << 0x10);
  x022_actor_set_pos(10,(int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,
                     (int)(short)((uint)*(undefined4 *)(iVar2 + 0x14) >> 0x10) << 0x10);
  x022_actor_set_pos(0x1f,(int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,
                     (int)(short)((uint)*(undefined4 *)(iVar2 + 0x14) >> 0x10) << 0x10);
  iVar2 = x022_actor_get(0x2b);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  iVar2 = x022_actor_get(0x28);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  iVar2 = x022_actor_get(0x1f);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  iVar2 = x022_actor_get(0x3e);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  iVar2 = x022_actor_get(0x3d);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  iVar2 = x022_actor_get(10);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  x022_actor_walk_to(0x3d,0x2f00000,0x5f00000,0x60);
  x022_actor_walk_to(0x3e,0x3300000,0x6100000,0x60);
  x022_actor_walk_to(10,0x2d00000,0x5f00000,0x60);
  x022_actor_walk_to(0x2b,0x3500000,0x6100000,0x60);
  x022_actor_walk_to(0x28,0x3300000,0x5f00000,0x60);
  x022_actor_walk_to(0x1f,0x3100000,0x5d00000,0x60);
  x022_actor_wait_move(10);
  x022_actor_turn_toward(7,0);
  x022_actor_turn_toward(0x3d,0);
  x022_actor_turn_toward(0x3e,0);
  x022_actor_turn_toward(10,0);
  x022_actor_turn_toward(0x2b,0);
  x022_actor_turn_toward(0x28,0);
  x022_actor_turn_toward(0x1f,0);
  x022_wait(0x14);
  (*(volatile u32 *)0x06023B04) = 0x973;
  x022_actors_face_each_other(0x3e,0x3d);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3e,0);
  x022_actor_turn_toward(0x3d,0);
  x022_wait(10);
  x022_say(0x3e,0x80);
  x022_wait(10);
  x022_camera_set_speed(0x20000,0x10000);
  iVar2 = x022_actor_get(0);
  x022_camera_move((int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,
                   (int)(short)((uint)*(undefined4 *)(iVar2 + 0x10) >> 0x10) << 0x10,
                   (int)(short)((uint)*(undefined4 *)(iVar2 + 0x14) >> 0x10) << 0x10,1);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[10] = 0x2d8;
  puVar1[1] = 0x9000;
  x022_camera_wait();
  x022_wait(0x3c);
  x022_actors_face_each_other(0x13,0x31);
  x022_wait(10);
  x022_actor_turn_toward(0x13,0x3e);
  x022_actor_turn_toward(0x31,0x3e);
  x022_wait(10);
  x022_say(0x31,0x80);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x13,0x3d);
  x022_wait(10);
  x022_actor_boing(0x13,2);
  x022_wait(10);
  x022_say(0x13,0x80);
  x022_wait(10);
  x022_actor_boing(0,2);
  x022_wait(10);
  x022_say(0,0x80);
  x022_wait(10);
  x022_actor_boing(0x31,2);
  x022_wait(10);
  x022_actor_turn_toward(0x31,0);
  x022_wait(10);
  x022_say(0x31,0x80);
  x022_wait(10);
  x022_actor_boing(0,2);
  x022_wait(10);
  x022_say(0,0x80);
  x022_wait(10);
  x022_actors_face_each_other(0x31,0x13);
  x022_wait(10);
  x022_actor_turn_toward(0x31,0);
  x022_actor_turn_toward(0x13,0);
  x022_wait(10);
  x022_actor_boing(0,2);
  x022_wait(10);
  x022_actor_set_anim(0,3);
  x022_actor_wait_anim(0);
  x022_actor_boing(0,3);
  x022_wait(10);
  x022_actor_boing(0,2);
  x022_wait(10);
  x022_say(0,0x80);
  x022_wait(10);
  x022_actor_set_anim(0,4);
  x022_actor_wait_anim(0);
  x022_actor_boing(0,3);
  x022_wait(10);
  x022_actor_set_anim(0,1);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_boing(0x3e,2);
  x022_wait(10);
  x022_say(0x3e,0x80);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_actor_boing(0x1f,2);
  x022_wait(10);
  x022_say(0x1f,0x80);
  x022_wait(10);
  x022_say(0x20,0x80);
  x022_wait(10);
  x022_actor_boing(7,2);
  x022_actor_boing(0x1f,2);
  x022_actor_boing(0x3e,2);
  x022_actor_boing(0x2b,2);
  x022_actor_boing(0x28,2);
  x022_actor_boing(0x31,2);
  x022_actor_boing(0,2);
  x022_actor_boing(0x3d,2);
  x022_actor_boing(0x13,2);
  x022_actor_boing(10,2);
  x022_wait(10);
  x022_actor_turn_toward(7,0x20);
  x022_actor_turn_toward(0x1f,0x20);
  x022_actor_turn_toward(0x3e,0x20);
  x022_actor_turn_toward(0x2b,0x20);
  x022_actor_turn_toward(0x28,0x20);
  x022_actor_turn_toward(0x31,0x20);
  x022_actor_turn_toward(0,0x20);
  x022_actor_turn_toward(0x3d,0x20);
  x022_actor_turn_toward(0x13,0x20);
  x022_actor_turn_toward(10,0x20);
  x022_wait(10);
  x022_camera_move(0x3560000,0x180000,0x6270000,0);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x5000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  iVar2 = x022_actor_get(0x20);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  x022_actor_set_speed(0x20,0x80000,0x40000);
  f_060603E8(0x189,0x6062314);
  f_06060460(0x189);
  x022_actor_set_anim(0x20,2);
  x022_actor_walk_to(0x20,0x37a0000,0x6260000);
  x022_actor_wait_move(0x20);
  x022_actor_set_anim(0x20,1);
  x022_actor_turn_toward(0x20,0x3e);
  f_060603E8(0x189,0x60622b4);
  f_06060460(0x189);
  x022_actor_boing(0x28,2);
  x022_wait(10);
  x022_say(0x28,0x80);
  x022_wait(10);
  x022_actor_boing(0x20,2);
  x022_wait(10);
  x022_say(0x20,0x80);
  x022_wait(10);
  x022_actor_boing(0x2b,2);
  x022_wait(10);
  x022_say(0x2b,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x20,3);
  x022_actor_wait_anim(0x20);
  x022_wait(10);
  x022_actors_face_each_other(7,0x1f);
  x022_wait(10);
  x022_say(0x1f,0x80);
  x022_wait(10);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_wait(10);
  x022_actor_boing(0x20,2);
  x022_wait(10);
  x022_say(0x20,0x80);
  x022_wait(10);
  x022_actor_turn_toward(7,0x20);
  x022_actor_turn_toward(0x1f,0x20);
  x022_wait(10);
  x022_actor_boing(0x1f,2);
  x022_wait(10);
  x022_say(0x1f,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x20,3);
  x022_actor_wait_anim(0x20);
  x022_wait(10);
  x022_say(0x20,0x80);
  x022_wait(10);
  iVar2 = x022_actor_get(0x3d);
  x022_camera_set_speed(0x40000,0x20000);
  x022_camera_move((int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,0,
                   (int)(short)((uint)*(undefined4 *)(iVar2 + 0x14) >> 0x10) << 0x10,1);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[10] = 0x1111;
  puVar1[1] = 0x9000;
  x022_camera_wait();
  x022_wait(0x1e);
  x022_actor_boing(10,2);
  x022_wait(10);
  x022_say(10,0x80);
  x022_wait(10);
  x022_actor_turn_toward(7,10);
  x022_actor_turn_toward(0x1f,10);
  x022_actor_turn_toward(0x20,10);
  x022_actor_turn_toward(0x28,10);
  x022_actor_turn_toward(0x2b,10);
  x022_actor_turn_toward(0x3e,10);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_boing(0x3e,2);
  x022_wait(10);
  x022_say(0x3e,0x80);
  x022_wait(10);
  x022_actor_boing(0x1f,2);
  x022_wait(10);
  x022_say(0x1f,0x80);
  x022_wait(10);
  x022_actors_face_each_other(7,0x1f);
  x022_wait(0x14);
  x022_actor_turn_toward(7,0x3e);
  x022_wait(10);
  x022_actor_turn_toward(0x3e,7);
  x022_wait(0x14);
  x022_say(7,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x1f,0x3e);
  x022_wait(10);
  x022_actor_set_anim(0x1f,4);
  x022_actor_wait_anim(0x1f);
  x022_wait(10);
  x022_say(0x1f,0x80);
  x022_wait(10);
  x022_actor_boing(0x3e,2);
  x022_wait(10);
  x022_actor_turn_toward(0x3e,0x3d);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_actor_boing(0,2);
  x022_wait(10);
  x022_say(0,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x3e,0);
  x022_actor_turn_toward(0x3d,0);
  x022_wait(10);
  x022_actor_boing(0,2);
  x022_wait(10);
  x022_say(0,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x3d,0x3e);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_boing(0x3e,2);
  x022_wait(10);
  x022_say(0x3e,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x3e,7);
  x022_wait(10);
  x022_say(0x3e,0x80);
  x022_wait(10);
  x022_actors_face_each_other(7,0x1f);
  x022_wait(10);
  x022_actor_set_anim(7,3);
  x022_actor_set_anim(0x1f,3);
  x022_actor_wait_anim(0x1f);
  x022_wait(10);
  x022_actor_turn_toward(7,0x3e);
  x022_actor_turn_toward(0x1f,0x3e);
  x022_wait(10);
  x022_actor_set_anim(7,3);
  x022_actor_set_anim(0x1f,3);
  x022_actor_wait_anim(0x1f);
  x022_wait(10);
  x022_actor_boing(0x2b,2);
  x022_actor_boing(0x28,2);
  x022_actor_boing(0x20,2);
  x022_actor_boing(0x31,2);
  x022_wait(10);
  iVar2 = x022_actor_get(7);
  x022_camera_move((int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,
                   (int)(short)((uint)*(undefined4 *)(iVar2 + 0x10) >> 0x10) << 0x10,
                   (int)(short)((uint)*(undefined4 *)(iVar2 + 0x14) >> 0x10) << 0x10,1);
  x022_camera_wait();
  x022_wait(10);
  x022_actor_walk_to(0x3e,(int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,
                     (int)(short)((uint)*(undefined4 *)(iVar2 + 0x14) >> 0x10) << 0x10);
  x022_actor_walk_to(0x28,(int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,
                     (int)(short)((uint)*(undefined4 *)(iVar2 + 0x14) >> 0x10) << 0x10);
  x022_actor_walk_to(0x1f,(int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,
                     (int)(short)((uint)*(undefined4 *)(iVar2 + 0x14) >> 0x10) << 0x10);
  x022_actor_walk_to(0x2b,(int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,
                     (int)(short)((uint)*(undefined4 *)(iVar2 + 0x14) >> 0x10) << 0x10);
  x022_actor_walk_to(0x20,(int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,
                     (int)(short)((uint)*(undefined4 *)(iVar2 + 0x14) >> 0x10) << 0x10);
  x022_actor_walk_to(0x31,(int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,
                     (int)(short)((uint)*(undefined4 *)(iVar2 + 0x14) >> 0x10) << 0x10);
  x022_actor_wait_move(0x1f);
  x022_actor_set_pos(0x3e,0x10000000,0x10000000);
  x022_actor_set_pos(0x28,0x10000000,0x10000000);
  x022_actor_set_pos(0x1f,0x10000000,0x10000000);
  x022_actor_wait_move(0x2b);
  x022_actor_set_pos(0x2b,0x10000000,0x10000000);
  x022_actor_wait_move(0x31);
  x022_actor_set_pos(0x31,0x10000000,0x10000000);
  x022_actor_set_pos(0x20,0x10000000,0x10000000);
  x022_wait(10);
  return;
}

