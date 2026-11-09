/* X1JASN01.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605F21C ((s32 (*)())FN(0x0605F21C))
#define f_0605F260 ((s32 (*)())FN(0x0605F260))
#define f_06063080 ((s32 (*)())FN(0x06063080))
void f_0605E06C(int param_1);
undefined4 f_0605E07C(void);
void f_0605E0F0(void);
undefined1 f_0605FA4C(int param_1);

ORIG(0x0605E06C) void f_0605E06C(int param_1)
{
  *(short *)(param_1 + 10) = *(short *)(param_1 + 10) + 0x1555;
  return;
}

ORIG(0x0605E07C) undefined4 f_0605E07C(void)
{
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 0xf) {
    x002_cutscene_begin();
    x022_load_char_sprites(0x60638e8,0x271000);
    s1st_load_wait();
    x022_actors_add(0x60638b8);
    f_0605E0F0();
    x002_flag_set(0xcf2);
    x002_cutscene_end();
  }
  return 0;
}

ORIG(0x0605E0F0) void f_0605E0F0(void)
{
  undefined2 *puVar1;
  int iVar2;
  int iVar3;
  
  s1st_sound_cmd(0x2a);
  s1st_wait_frames(2);
  s1st_sound_cmd(0x287);
  s1st_wait_frames(2);
  (*(volatile u32 *)0x06023B04) = 0x97b;
  iVar2 = x022_actor_get(0x3e);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 2;
  iVar2 = x022_actor_get(0x3e);
  *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) | 0x40;
  iVar2 = x022_actor_get(0x3e);
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  iVar2 = x022_actor_get(0x3e);
  *(dword *)(iVar2 + 0x10) = *(int *)(iVar2 + 0x10) - 0x640000;
  iVar2 = x022_actor_get(0x3e);
  *(dword *)(iVar2 + 0x40) = 0x80000000;
  iVar2 = x022_actor_get(0x43);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 2;
  iVar2 = x022_actor_get(0x43);
  *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) | 0x40;
  iVar2 = x022_actor_get(0x43);
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  iVar2 = x022_actor_get(0x43);
  *(dword *)(iVar2 + 0x10) = *(int *)(iVar2 + 0x10) - 0x780000;
  iVar2 = x022_actor_get(0x43);
  *(dword *)(iVar2 + 0x40) = 0x80000000;
  iVar2 = x022_actor_get(0x43);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  f_0605F21C(0x43,1);
  x022_actor_set_pos(7,0x1b00000,0x5000000);
  x022_actor_turn_to(7,-0x8000);
  iVar2 = x022_actor_get(0x45);
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  iVar2 = x022_actor_get(0x46);
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  iVar2 = x022_actor_get(0x47);
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  iVar2 = x022_actor_get(0x45);
  *(dword *)(iVar2 + 0x1c) = 0x9999;
  iVar2 = x022_actor_get(0x45);
  *(dword *)(iVar2 + 0x20) = 0x9999;
  iVar2 = x022_actor_get(0x45);
  *(dword *)(iVar2 + 0x24) = 0x9999;
  iVar2 = x022_actor_get(0x46);
  *(dword *)(iVar2 + 0x1c) = 0x9999;
  iVar2 = x022_actor_get(0x46);
  *(dword *)(iVar2 + 0x20) = 0x9999;
  iVar2 = x022_actor_get(0x46);
  *(dword *)(iVar2 + 0x24) = 0x9999;
  iVar2 = x022_actor_get(0x47);
  *(dword *)(iVar2 + 0x1c) = 0x9999;
  iVar2 = x022_actor_get(0x47);
  *(dword *)(iVar2 + 0x20) = 0x9999;
  iVar2 = x022_actor_get(0x47);
  *(dword *)(iVar2 + 0x24) = 0x9999;
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  iVar2 = x022_actor_get(0x3f);
  x022_camera_move((int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,
                   (int)(short)((uint)*(undefined4 *)(iVar2 + 0x10) >> 0x10) << 0x10,
                   (int)(short)((uint)*(undefined4 *)(iVar2 + 0x14) >> 0x10) << 0x10,0);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  x022_camera_rotate(0x20000,0,1,0);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(0x1e);
  x022_actor_run_script(0x43,0x6063650);
  iVar2 = x022_actor_get(0x3e);
  *(char *)(iVar2 + 0x5d) = *(char *)(iVar2 + 0x5d) + '\x04';
  iVar2 = x022_actor_get(0x43);
  *(char *)(iVar2 + 0x5d) = *(char *)(iVar2 + 0x5d) + '\x04';
  x022_wait(0x1e);
  x022_say(0x3f,0x80);
  x022_wait(0x14);
  x022_camera_set_speed(0xc0000,0x60000);
  iVar2 = x022_actor_get(0x3e);
  x022_camera_move((int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,
                   (int)(short)((uint)*(undefined4 *)(iVar2 + 0x10) >> 0x10) << 0x10,
                   (int)(short)((uint)*(undefined4 *)(iVar2 + 0x14) >> 0x10) << 0x10,1);
  (*(u16 *volatile *)0x0603CA80)[1] = 0xc000;
  x022_camera_wait();
  x022_wait(0x1e);
  x022_actor_boing(0x3e,2);
  x022_wait(10);
  x022_say(0x3e,0x200);
  x022_wait(0x14);
  iVar2 = x022_actor_get(0x3f);
  x022_camera_move((int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,
                   (int)(short)((uint)*(undefined4 *)(iVar2 + 0x10) >> 0x10) << 0x10,
                   (int)(short)((uint)*(undefined4 *)(iVar2 + 0x14) >> 0x10) << 0x10,0);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  x022_wait(0x14);
  x022_actor_set_anim(0x3f,3);
  x022_actor_wait_anim(0x3f);
  x022_wait(0x14);
  x022_say(0x3f,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x41,2);
  x022_wait(10);
  x022_say(0x41,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x3f,2);
  x022_wait(0x14);
  x022_say(0x3f,0x80);
  x022_wait(0x14);
  iVar2 = x022_actor_get(0x3e);
  x022_camera_move((int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,
                   (int)(short)((uint)*(undefined4 *)(iVar2 + 0x10) >> 0x10) << 0x10,
                   (int)(short)((uint)*(undefined4 *)(iVar2 + 0x14) >> 0x10) << 0x10,0);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0xc000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  x022_wait(0x14);
  x022_say(0x3e,0x200);
  x022_wait(0x14);
  iVar2 = x022_actor_get(0x3f);
  x022_camera_move((int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,
                   (int)(short)((uint)*(undefined4 *)(iVar2 + 0x10) >> 0x10) << 0x10,
                   (int)(short)((uint)*(undefined4 *)(iVar2 + 0x14) >> 0x10) << 0x10,0);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  x022_wait(0x14);
  x022_actor_set_anim(0x3f,4);
  x022_actor_wait_anim(0x3f);
  x022_wait(0x14);
  x022_say(0x3f,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x41,3);
  x022_wait(10);
  x022_actor_turn_toward(0x41,0x3e);
  x022_wait(10);
  x022_say(0x41,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x41,0x3f);
  x022_wait(10);
  x022_actor_set_anim(0x3f,4);
  x022_actor_wait_anim(0x3f);
  x022_wait(0x14);
  x022_say(0x3f,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x41,3);
  x022_actor_boing(0x40,3);
  x022_actor_boing(0x42,3);
  x022_wait(0x14);
  x022_actor_boing(0x3f,2);
  x022_wait(0x14);
  x022_say(0x3f,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x42,3);
  x022_wait(0x14);
  x022_say(0x42,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x41,2);
  x022_wait(0x14);
  x022_actor_set_anim(0x41,3);
  x022_actor_wait_anim(0x41);
  x022_wait(10);
  x022_actor_boing(0x41,2);
  x022_wait(0x14);
  x022_say(0x41,0x80);
  s1st_sound_cmd(0x25c);
  x022_wait(0x14);
  x022_actor_boing(0x41,2);
  x022_actor_boing(0x40,2);
  x022_actor_boing(0x42,2);
  x022_wait(10);
  x022_actor_turn_to(0x41,-0x8000);
  x022_actor_turn_to(0x40,-0x8000);
  x022_actor_turn_to(0x42,-0x8000);
  x022_wait(10);
  s1st_task_add(FN(0x0605F7A8),0x100);
  iVar2 = x022_actor_get(0x40);
  x022_camera_move(0x1b00000,(int)(short)((uint)*(undefined4 *)(iVar2 + 0x10) >> 0x10) << 0x10,
                   0x6200000,0);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x8000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  f_0605F260(0x44);
  x022_fade_color(-0x18,-0x18,0x18);
  s1st_fade_wait();
  x022_wait(0x96);
  x022_say(0x42,0x80);
  x022_wait(0x14);
  (*(volatile u16 *)0x0606374A) = 1;
  x022_actor_set_speed(0x41,0x20000,0x10000);
  x022_actor_set_speed(0x40,0x20000,0x10000);
  x022_actor_set_anim(0x41,2);
  x022_actor_walk_to(0x41,0x1700000,0x6400000);
  x022_actor_set_anim(0x40,2);
  x022_actor_walk_to(0x40,0x1b00000,0x6400000);
  x022_actor_wait_move(0x40);
  x022_actor_set_anim(0x40,1);
  x022_actor_set_anim(0x41,1);
  x022_wait(10);
  x022_actor_boing(0x41,2);
  x022_actor_boing(0x40,2);
  x022_wait(10);
  x022_actors_face_each_other(0x41,0x40);
  x022_wait(0x14);
  x022_actor_boing(0x40,3);
  x022_wait(0x14);
  x022_say(0x40,0x80);
  x022_wait(0x14);
  x022_wait(0x14);
  x022_actor_set_anim(0x40,4);
  x022_actor_wait_anim(0x40);
  x022_wait(10);
  x022_say(0x40,0x80);
  x022_wait(10);
  x022_actor_boing(0x41,2);
  x022_wait(10);
  x022_say(0x41,0x80);
  x022_wait(10);
  s1st_sound_cmd(0xfb);
  x022_actor_run_script(0x44,0x606356c);
  x022_actor_wait_script(0x44);
  s1st_task_remove(FN(0x0605F2D0));
  s1st_task_remove(FN(0x0605F7A8));
  x022_fade_color(0,0,0);
  s1st_fade_wait();
  s1st_sound_cmd(0x287);
  x022_actor_set_anim(0x41,4);
  x022_actor_wait_anim(0x41);
  x022_wait(10);
  x022_say(0x41,0x80);
  x022_wait(10);
  x022_actor_set_speed(0x41,0x40000,0x20000);
  x022_actor_set_anim(0x41,2);
  x022_actor_walk_to(0x41,0x1500000,0x6000000);
  x022_actor_set_anim(0x40,2);
  x022_actor_walk_to(0x40,0x1b00000,0x6600000);
  x022_actor_wait_move(0x40);
  x022_actor_set_anim(0x40,1);
  x022_actor_turn_to(0x40,-0x8000);
  x022_actor_set_anim(0x41,2);
  x022_actor_walk_to(0x41,0x1500000,0x6000000);
  x022_actor_wait_move(0x41);
  x022_actor_set_anim(0x41,1);
  x022_actor_turn_to(0x41,-0x8000);
  x022_wait(10);
  iVar2 = x022_actor_get(7);
  x022_camera_move((int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,
                   (int)(short)((uint)*(undefined4 *)(iVar2 + 0x10) >> 0x10) << 0x10,
                   ((short)((uint)*(undefined4 *)(iVar2 + 0x14) >> 0x10) + 0x36) * 0x10000,1);
  x022_camera_yaw_to(0,0x5a);
  x022_camera_wait();
  s1st_sound_cmd(0xf0);
  x022_wait(0x3c);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_turn_to(0x1f,0x4000);
  x022_wait(10);
  x022_actor_turn_to(0x1f,0);
  x022_wait(10);
  x022_actor_turn_to(0x1f,-0x8000);
  x022_wait(10);
  x022_actor_turn_toward(0x1f,7);
  x022_wait(0x14);
  x022_say(0x1f,0x80);
  x022_wait(0x14);
  x022_actor_turn_to(0x1f,0);
  x022_wait(10);
  x022_actor_boing(0x1f,3);
  x022_wait(10);
  x022_say(0x1f,0x80);
  x022_wait(0x14);
  x022_actors_face_each_other(7,0x3d);
  x022_wait(0x14);
  x022_actor_turn_to(7,0);
  x022_actor_turn_to(0x3d,0);
  x022_wait(10);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(0x14);
  x022_actor_turn_to(7,-0x8000);
  x022_wait(10);
  x022_actor_turn_to(7,0x4000);
  x022_wait(10);
  x022_actor_turn_toward(7,0x3e);
  x022_wait(10);
  x022_actor_boing(7,3);
  x022_wait(10);
  s1st_sound_cmd(0xfb);
  x022_say(7,0x80);
  x022_wait(0x14);
  x022_say(0x41,0x80);
  s1st_sound_cmd(0x41);
  x022_wait(10);
  x022_actor_boing(7,3);
  x022_wait(10);
  x022_actor_turn_toward(7,0x41);
  x022_wait(10);
  x022_actor_turn_toward(0x1f,0x41);
  x022_actor_turn_toward(0x3d,0x41);
  x022_wait(10);
  iVar2 = x022_actor_get(0x41);
  x022_camera_move((int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,
                   (int)(short)((uint)*(undefined4 *)(iVar2 + 0x10) >> 0x10) << 0x10,
                   (int)(short)((uint)*(undefined4 *)(iVar2 + 0x14) >> 0x10) << 0x10,0);
  x022_wait(0x14);
  x022_actor_boing(0x41,3);
  x022_wait(10);
  x022_say(0x41,0x80);
  x022_wait(0x14);
  iVar2 = x022_actor_get(0x3f);
  x022_camera_move((int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,
                   (int)(short)((uint)*(undefined4 *)(iVar2 + 0x10) >> 0x10) << 0x10,
                   (int)(short)((uint)*(undefined4 *)(iVar2 + 0x14) >> 0x10) << 0x10,1);
  x022_camera_wait();
  x022_wait(0x14);
  x022_actor_boing(0x3f,1);
  x022_actor_wait_script(0x3f);
  x022_wait(10);
  x022_actor_set_anim(0x3f,3);
  x022_say(0x3f,0x80);
  x022_wait(0x14);
  x022_actor_boing(7,2);
  x022_actor_boing(0x1f,2);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_actor_turn_to(7,0);
  x022_actor_turn_to(0x1f,0);
  x022_actor_turn_to(0x3d,0);
  x022_wait(10);
  x022_say(0x3f,0x80);
  x022_wait(0x14);
  iVar2 = x022_actor_get(7);
  x022_camera_move((int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,
                   (int)(short)((uint)*(undefined4 *)(iVar2 + 0x10) >> 0x10) << 0x10,
                   ((short)((uint)*(undefined4 *)(iVar2 + 0x14) >> 0x10) + 0x32) * 0x10000,0);
  x022_wait(0x14);
  x022_actor_boing(0x1f,2);
  x022_wait(10);
  x022_say(0x1f,0x80);
  x022_wait(0x14);
  iVar2 = x022_actor_get(0x3f);
  x022_camera_move((int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,
                   (int)(short)((uint)*(undefined4 *)(iVar2 + 0x10) >> 0x10) << 0x10,
                   (int)(short)((uint)*(undefined4 *)(iVar2 + 0x14) >> 0x10) << 0x10,0);
  x022_wait(0x14);
  x022_actor_boing(0x3f,2);
  x022_wait(10);
  x022_say(0x3f,0x80);
  x022_wait(0x14);
  iVar2 = x022_actor_get(7);
  x022_camera_move((int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,
                   (int)(short)((uint)*(undefined4 *)(iVar2 + 0x10) >> 0x10) << 0x10,
                   ((short)((uint)*(undefined4 *)(iVar2 + 0x14) >> 0x10) + 0x32) * 0x10000,0);
  x022_wait(0x14);
  x022_actor_set_anim(0x1f,3);
  x022_actor_wait_anim(0x1f);
  x022_wait(10);
  x022_say(0x1f,0x80);
  x022_wait(0x14);
  iVar2 = x022_actor_get(0x3f);
  x022_camera_move((int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,
                   (int)(short)((uint)*(undefined4 *)(iVar2 + 0x10) >> 0x10) << 0x10,
                   (int)(short)((uint)*(undefined4 *)(iVar2 + 0x14) >> 0x10) << 0x10,0);
  x022_wait(0x14);
  x022_actor_boing(0x3f,2);
  x022_wait(10);
  x022_say(0x3f,0x80);
  x022_wait(0x14);
  iVar2 = x022_actor_get(7);
  x022_camera_move((int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,
                   (int)(short)((uint)*(undefined4 *)(iVar2 + 0x10) >> 0x10) << 0x10,
                   ((short)((uint)*(undefined4 *)(iVar2 + 0x14) >> 0x10) + 0x32) * 0x10000,0);
  x022_wait(0x14);
  x022_actor_boing(0x1f,2);
  x022_wait(10);
  x022_say(0x1f,0x80);
  x022_wait(0x14);
  iVar2 = x022_actor_get(0x3f);
  x022_camera_move((int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,
                   (int)(short)((uint)*(undefined4 *)(iVar2 + 0x10) >> 0x10) << 0x10,
                   (int)(short)((uint)*(undefined4 *)(iVar2 + 0x14) >> 0x10) << 0x10,0);
  x022_wait(0x14);
  x022_actor_set_anim(0x3f,3);
  x022_actor_wait_anim(0x3f);
  x022_wait(10);
  x022_say(0x3f,0x80);
  x022_wait(0x14);
  iVar2 = x022_actor_get(7);
  x022_camera_move((int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,
                   (int)(short)((uint)*(undefined4 *)(iVar2 + 0x10) >> 0x10) << 0x10,
                   ((short)((uint)*(undefined4 *)(iVar2 + 0x14) >> 0x10) + 0x32) * 0x10000,0);
  x022_wait(0x14);
  x022_actor_set_anim(0x1f,4);
  x022_actor_wait_anim(0x1f);
  x022_wait(10);
  x022_say(0x1f,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x1f,2);
  x022_wait(10);
  x022_say(0x1f,0x80);
  x022_wait(0x14);
  iVar2 = x022_actor_get(0x42);
  x022_camera_move(0x1b00000,(int)(short)((uint)*(undefined4 *)(iVar2 + 0x10) >> 0x10) << 0x10,
                   0x6200000,1);
  x022_camera_wait();
  s1st_sound_cmd(0xf0);
  x022_wait(0x14);
  x022_actor_turn_to(0x42,-0x5000);
  x022_wait(10);
  x022_say(0x42,0x80);
  x022_wait(10);
  x022_actor_turn_to(0x40,0x5000);
  x022_actor_turn_to(0x41,0x3000);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[10] = 0x71c;
  puVar1[1] = 0xd000;
  x022_wait(0x28);
  x022_actor_sprite_mode(0x42,1);
  x022_wait(0x14);
  iVar2 = x022_actor_get(0x42);
  iVar3 = x022_actor_get(0x45);
  *(dword *)(iVar3 + 0x10) = 0xff1a0000;
  iVar3 = x022_actor_get(0x45);
  *(dword *)(iVar3 + 0x40) = 0x80000000;
  s1st_sound_cmd(0x25a);
  x022_actor_set_pos(0x45,(int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,
                     (int)(short)((uint)*(undefined4 *)(iVar2 + 0x14) >> 0x10) << 0x10);
  x022_actor_set_speed(0x45,0x20000,0x10000);
  x022_actor_run_script(0x45,0x60635ac);
  x022_actor_wait_script(0x45);
  x022_say(0x40,0x80);
  x022_actor_sprite_mode(0x40,1);
  x022_wait(0xb);
  iVar2 = x022_actor_get(0x40);
  iVar3 = x022_actor_get(0x46);
  *(dword *)(iVar3 + 0x10) = 0xff1a0000;
  iVar3 = x022_actor_get(0x46);
  *(dword *)(iVar3 + 0x40) = 0x80000000;
  s1st_sound_cmd(0x25a);
  x022_actor_set_pos(0x46,(int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,
                     (int)(short)((uint)*(undefined4 *)(iVar2 + 0x14) >> 0x10) << 0x10);
  x022_actor_set_speed(0x46,0x20000,0x10000);
  x022_actor_run_script(0x46,0x60635ac);
  x022_actor_wait_script(0x46);
  x022_actor_sprite_mode(0x41,1);
  x022_wait(0x14);
  iVar2 = x022_actor_get(0x41);
  iVar3 = x022_actor_get(0x47);
  *(dword *)(iVar3 + 0x10) = 0xff380000;
  iVar3 = x022_actor_get(0x47);
  *(dword *)(iVar3 + 0x40) = 0x80000000;
  s1st_sound_cmd(0x25a);
  x022_actor_set_pos(0x47,(int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,
                     (int)(short)((uint)*(undefined4 *)(iVar2 + 0x14) >> 0x10) << 0x10);
  x022_actor_set_speed(0x47,0x20000,0x10000);
  x022_actor_run_script(0x47,0x60635ac);
  x022_actor_wait_script(0x47);
  s1st_sound_cmd(0x214);
  iVar2 = x022_actor_get(0x45);
  *(undefined4 *)(iVar2 + 0x70) = 0;
  iVar2 = x022_actor_get(0x46);
  *(undefined4 *)(iVar2 + 0x70) = 0;
  iVar2 = x022_actor_get(0x47);
  *(undefined4 *)(iVar2 + 0x70) = 0;
  x022_actor_run_script(0x45,0x60635d0);
  x022_actor_run_script(0x46,0x60635d0);
  x022_actor_run_script(0x47,0x60635d0);
  x022_camera_set_speed(0x40000,0x20000);
  iVar2 = x022_actor_get(0x45);
  x022_camera_move((int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,
                   (int)(short)((uint)*(undefined4 *)(iVar2 + 0x10) >> 0x10) << 0x10,
                   (int)(short)((uint)*(undefined4 *)(iVar2 + 0x14) >> 0x10) << 0x10,1);
  (*(u16 *volatile *)0x0603CA80)[1] = 0xf000;
  x022_camera_wait();
  x022_actor_set_speed(0x45,0x40000,0x20000);
  x022_actor_set_speed(0x46,0x40000,0x20000);
  x022_actor_set_speed(0x47,0x40000,0x20000);
  iVar2 = x022_actor_get(0x3f);
  x022_actor_walk_to(0x45,(int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,
                     (int)(short)((uint)*(undefined4 *)(iVar2 + 0x14) >> 0x10) << 0x10);
  x022_actor_walk_to(0x46,(int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,
                     (int)(short)((uint)*(undefined4 *)(iVar2 + 0x14) >> 0x10) << 0x10);
  x022_actor_walk_to(0x47,(int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,
                     (int)(short)((uint)*(undefined4 *)(iVar2 + 0x14) >> 0x10) << 0x10);
  x022_camera_move((int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,
                   (int)(short)((uint)*(undefined4 *)(iVar2 + 0x10) >> 0x10) << 0x10,
                   (int)(short)((uint)*(undefined4 *)(iVar2 + 0x14) >> 0x10) << 0x10,1);
  x022_camera_wait();
  x022_actor_wait_move(0x47);
  s1st_sound_cmd(0x24b);
  s1st_wait_frames(2);
  s1st_sound_cmd(0);
  x022_actor_sprite_mode(0x3f,1);
  iVar2 = x022_actor_get(0x45);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x022_actor_get(0x46);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x022_actor_get(0x47);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x022_actor_get(0x3f);
  f_06063080(iVar2,0xffd80000);
  s1st_sound_cmd(0x45);
  x022_wait(0x78);
  x022_say(0x41,0x80);
  x022_wait(0x14);
  x022_say(0x3f,0x80);
  x022_wait(0x14);
  x022_say(0x3d,0x80);
  x022_wait(0x14);
  iVar2 = x022_actor_get(7);
  x022_camera_move((int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,
                   (int)(short)((uint)*(undefined4 *)(iVar2 + 0x10) >> 0x10) << 0x10,
                   (int)(short)((uint)*(undefined4 *)(iVar2 + 0x14) >> 0x10) << 0x10,0);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0xb000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  x022_wait(0x14);
  x022_actor_boing(0x3d,2);
  x022_wait(0x14);
  x022_actor_turn_to(0x3d,0x7000);
  x022_wait(0x14);
  x022_say(0x3d,0x80);
  x022_wait(0x14);
  x022_actors_face_each_other(7,0x1f);
  x022_wait(0x14);
  x022_actor_turn_toward(7,0x3d);
  x022_actor_turn_toward(0x1f,0x3d);
  x022_wait(0x14);
  x022_actor_set_anim(0x3d,3);
  x022_actor_set_anim(0x1f,3);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x002_prefetch_exit(1);
  x022_actor_set_anim(0x1f,3);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_wait(10);
  x022_actor_turn_to(0x1f,-0x8000);
  x022_actor_turn_to(7,-0x8000);
  x022_wait(10);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  return;
}

ORIG(0x0605FA4C) undefined1 f_0605FA4C(int param_1)
{
  *(dword *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) - 0x80000;
  *(dword *)(param_1 + 0x40) = 0x80000000;
  if (*(short *)(param_1 + 0x68) == -1) {
    *(dword *)(param_1 + 0x1c) = 0x8000;
  }
  else {
    *(dword *)(param_1 + 0x1c) = 0x10000;
    *(dword *)(param_1 + 0x20) = 0x10000;
    *(dword *)(param_1 + 0x24) = 0x10000;
  }
  *(short *)(param_1 + 0x68) = -*(short *)(param_1 + 0x68);
  if ((int)0xfed40000 < *(int *)(param_1 + 0x10)) {
    return 1;
  }
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_09A64 ((s32 (*)())0x06009A64)
#define s1st_09ADC ((s32 (*)())0x06009ADC)
#define s1st_09B54 ((s32 (*)())0x06009B54)
#define s1st_15620 ((s32 (*)())0x06015620)
#define s1st_15650 ((s32 (*)())0x06015650)
#define s1st_1568A ((s32 (*)())0x0601568A)
#define s1st_170DC ((s32 (*)())0x060170DC)
#define s1st_cos ((s32 (*)())0x060057E0)
#define s1st_sin ((s32 (*)())0x06005804)
#undef f_0605F260
int f_0605F260(int param_1);
void f_0605F2D0(void);
void f_0605F7A8(void);

ORIG(0x0605F260) int f_0605F260(int param_1)
{
  int iVar1;
  
  (*(volatile u32 *)0x06064960) = param_1;
  (*(volatile u8 *)0x06063734) = 0;
  (*(volatile u16 *)0x06063744) = 1;
  (*(volatile u16 *)0x06063746) = 0;
  (*(volatile u16 *)0x06063748) = 0;
  (*(volatile u16 *)0x0606374A) = 0;
  (*(volatile u32 *)0x06063738) = 0;
  (*(volatile u32 *)0x0606373C) = 0;
  (*(volatile u32 *)0x06063740) = 0;
  iVar1 = x022_actor_get(param_1);
  (*(volatile u32 *)0x060648C4) = *(undefined4 *)(iVar1 + 0x10);
  iVar1 = s1st_task_add(FN(0x0605F2D0),0x100);
  return iVar1;
}

ORIG(0x0605F2D0) void f_0605F2D0(void)
{
  word wVar1;
  short sVar2;
  int iVar3;
  short sVar4;
  
  iVar3 = x022_actor_get((*(volatile u32 *)0x06064960));
  (*(volatile u32 *)0x060648C0) = *(int *)(iVar3 + 0xc);
  iVar3 = x022_actor_get((*(volatile u32 *)0x06064960));
  (*(volatile u32 *)0x060648C4) = *(int *)(iVar3 + 0x10);
  iVar3 = x022_actor_get((*(volatile u32 *)0x06064960));
  (*(volatile u32 *)0x060648C8) = *(int *)(iVar3 + 0x14);
  (*(volatile u16 *)0x060648B8) = 0;
  (*(volatile u16 *)0x060648B4) = 0;
  if ((*(volatile s32 *)0x06063738) < (int)0x10000) {
    (*(volatile u32 *)0x06063738) = (*(volatile u32 *)0x06063738) + 0x51e;
    (*(volatile u32 *)0x0606373C) = (*(volatile u32 *)0x0606373C) + 0x51e;
    (*(volatile u32 *)0x06063740) = (*(volatile u32 *)0x06063740) + 0x51e;
  }
  if (((*(volatile u16 *)0x0606374A) == 1) && ((*(volatile s32 *)0x06063738) < (int)0x20000)) {
    (*(volatile u32 *)0x06063738) = (*(volatile u32 *)0x06063738) + 0x51e;
    (*(volatile u32 *)0x0606373C) = (*(volatile u32 *)0x0606373C) + 0x51e;
    (*(volatile u32 *)0x06063740) = (*(volatile u32 *)0x06063740) + 0x51e;
  }
  if ((*(volatile u16 *)0x0606374C) == 1) {
    if ((*(volatile s32 *)0x06063738) < (int)0x28000) {
      (*(volatile u32 *)0x06063738) = (*(volatile u32 *)0x06063738) + 0x51e;
      (*(volatile u32 *)0x0606373C) = (*(volatile u32 *)0x0606373C) + 0x51e;
      (*(volatile u32 *)0x06063740) = (*(volatile u32 *)0x06063740) + 0x51e;
    }
  }
  if ((*(volatile u8 *)0x06063734) == '\x01') {
    if (0 < (*(volatile s32 *)0x0606373C)) {
      (*(volatile u32 *)0x0606373C) = (*(volatile u32 *)0x0606373C) + -0x28f;
    }
  }
  if (((*(volatile u16 *)0x0606374A) == 1) && ((*(volatile u16 *)0x0606374C) == 0)) {
    sVar4 = 0x40;
  }
  else {
    sVar4 = 0x18;
    if ((*(volatile u16 *)0x0606374C) == 1) {
      sVar4 = 0x56;
    }
  }
  sVar2 = (*(volatile u16 *)0x06063748);
  if ((*(volatile s16 *)0x06063746) < sVar4) {
    sVar2 = (*(volatile u16 *)0x06063748) + 1;
    if ((short)((*(volatile u16 *)0x06063748) + 1) == 2) {
      (*(volatile u16 *)0x06063746) = (*(volatile u16 *)0x06063746) + 1;
      sVar2 = (*(volatile u16 *)0x06063748) + 2;
    }
  }
  (*(volatile u16 *)0x06063748) = sVar2;
  if ((*(volatile u16 *)0x0606374C) == 0) {
    wVar1 = 0x666;
  }
  else {
    wVar1 = 0x9f4;
  }
  (*(volatile u16 *)0x060648B6) = (*(volatile u16 *)0x060648B6) + wVar1;
  (*(volatile u16 *)0x06063746) = (*(volatile u16 *)0x06063746) + (*(volatile u16 *)0x06063744);
  if (0x18 < (*(volatile s16 *)0x06063746)) {
    (*(volatile u16 *)0x06063744) = -1;
  }
  if ((*(volatile s16 *)0x06063746) < 0x12) {
    (*(volatile u16 *)0x06063744) = 1;
  }
  s1st_15620();
  s1st_1568A(0);
  s1st_slLookAt(0x6023ae0,0x6023ad0,(int)(*(volatile u16 *)0x06023A1C));
  s1st_slTranslate((*(volatile u32 *)0x060648C0),(*(volatile u32 *)0x060648C4),(*(volatile u32 *)0x060648C8));
  s1st_09A64((int)(*(volatile u16 *)0x060648B4));
  s1st_09ADC((int)(*(volatile u16 *)0x060648B6));
  s1st_09B54((int)(*(volatile u16 *)0x060648B8));
  iVar3 = 0;
  do {
    s1st_15620();
    {
      register s32 r4 __asm__("r4");
      s32 n = iVar3 * 0x140000;
      r4 = (s32)(((longlong)n * (s32)0xB60B60B7) >> 32) + n;
      __asm__ volatile("jsr @%1\n\tnop" : "+r"(r4) : "r"(0x06020DFC) : "pr", "t");
      s1st_09ADC((int)(short)(r4 + (n < 0)));
    }
    s1st_slTranslate((int)(*(volatile u16 *)0x06063746) << 0x10,0,0);
    (void)(*(volatile u8 *)0x06063734);
    s1st_slScale((*(volatile u32 *)0x06063738),(*(volatile u32 *)0x0606373C),(*(volatile u32 *)0x06063740));
    s1st_170DC(0x6063720);
    s1st_15650();
    iVar3 = (int)(short)((short)iVar3 + 1);
  } while (iVar3 < 0x12);
  s1st_15650();
  return;
}

ORIG(0x0605F7A8) void f_0605F7A8(void)
{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar2 = (*(volatile u32 *)0x0606393C);
  if ((*(volatile u8 *)0x06063940) == '\0') {
    (*(volatile u8 *)0x06063940) = '\x01';
    iVar1 = s1st_sin((int)(*(volatile s16 *)0x060648B0));
    iVar1 = s1st_slMulFX(iVar1,iVar2);
    iVar2 = x022_actor_get(0x44);
    iVar4 = *(int *)(iVar2 + 0x14);
    iVar3 = x022_actor_get(0x44);
    iVar2 = (*(volatile u32 *)0x0606393C);
    iVar5 = *(int *)(iVar3 + 0x10);
    iVar3 = s1st_cos((int)(*(volatile s16 *)0x060648B0));
    iVar2 = s1st_slMulFX(iVar3,iVar2);
    iVar3 = x022_actor_get(0x44);
    iVar2 = x005_obj_create(0x1192,iVar2 + *(int *)(iVar3 + 0xc),iVar5,iVar1 + iVar4);
    if (iVar2 != 0) {
      *(undefined1 *)(iVar2 + 0x5d) = 0;
      *(undefined1 *)(iVar2 + 0x61) = 0;
      *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 2;
      *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) | 0x40;
      *(undefined2 *)(iVar2 + 0x68) = 0xffff;
      x005_obj_set_script(iVar2,0x6063944);
    }
    iVar2 = (*(volatile u32 *)0x0606393C);
    (*(volatile s16 *)0x060648B0) = (*(volatile s16 *)0x060648B0) + 0x4000;
    iVar1 = s1st_sin((int)(*(volatile s16 *)0x060648B0));
    iVar1 = s1st_slMulFX(iVar1,iVar2);
    iVar2 = x022_actor_get(0x44);
    iVar4 = *(int *)(iVar2 + 0x14);
    iVar3 = x022_actor_get(0x44);
    iVar2 = (*(volatile u32 *)0x0606393C);
    iVar5 = *(int *)(iVar3 + 0x10);
    iVar3 = s1st_cos((int)(*(volatile s16 *)0x060648B0));
    iVar2 = s1st_slMulFX(iVar3,iVar2);
    iVar3 = x022_actor_get(0x44);
    iVar2 = x005_obj_create(0x1192,iVar2 + *(int *)(iVar3 + 0xc),iVar5,iVar1 + iVar4);
    if (iVar2 != 0) {
      *(undefined1 *)(iVar2 + 0x5d) = 0;
      *(undefined1 *)(iVar2 + 0x61) = 0;
      *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 2;
      *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) | 0x40;
      *(undefined2 *)(iVar2 + 0x68) = 0xffff;
      x005_obj_set_script(iVar2,0x6063944);
    }
    iVar2 = (*(volatile u32 *)0x0606393C);
    (*(volatile s16 *)0x060648B0) = (*(volatile s16 *)0x060648B0) + 0x4000;
    iVar1 = s1st_sin((int)(*(volatile s16 *)0x060648B0));
    iVar1 = s1st_slMulFX(iVar1,iVar2);
    iVar2 = x022_actor_get(0x44);
    iVar4 = *(int *)(iVar2 + 0x14);
    iVar3 = x022_actor_get(0x44);
    iVar2 = (*(volatile u32 *)0x0606393C);
    iVar5 = *(int *)(iVar3 + 0x10);
    iVar3 = s1st_cos((int)(*(volatile s16 *)0x060648B0));
    iVar2 = s1st_slMulFX(iVar3,iVar2);
    iVar3 = x022_actor_get(0x44);
    iVar2 = x005_obj_create(0x1192,iVar2 + *(int *)(iVar3 + 0xc),iVar5,iVar1 + iVar4);
    if (iVar2 != 0) {
      *(undefined1 *)(iVar2 + 0x5d) = 0;
      *(undefined1 *)(iVar2 + 0x61) = 0;
      *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 2;
      *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) | 0x40;
      *(undefined2 *)(iVar2 + 0x68) = 0xffff;
      x005_obj_set_script(iVar2,0x6063944);
    }
    iVar2 = (*(volatile u32 *)0x0606393C);
    (*(volatile s16 *)0x060648B0) = (*(volatile s16 *)0x060648B0) + 0x4000;
    iVar1 = s1st_sin((int)(*(volatile s16 *)0x060648B0));
    iVar1 = s1st_slMulFX(iVar1,iVar2);
    iVar2 = x022_actor_get(0x44);
    iVar4 = *(int *)(iVar2 + 0x14);
    iVar3 = x022_actor_get(0x44);
    iVar2 = (*(volatile u32 *)0x0606393C);
    iVar5 = *(int *)(iVar3 + 0x10);
    iVar3 = s1st_cos((int)(*(volatile s16 *)0x060648B0));
    iVar2 = s1st_slMulFX(iVar3,iVar2);
    iVar3 = x022_actor_get(0x44);
    iVar2 = x005_obj_create(0x1192,iVar2 + *(int *)(iVar3 + 0xc),iVar5,iVar1 + iVar4);
    if (iVar2 != 0) {
      *(undefined1 *)(iVar2 + 0x5d) = 0;
      *(undefined1 *)(iVar2 + 0x61) = 0;
      *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 2;
      *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) | 0x40;
      *(undefined2 *)(iVar2 + 0x68) = 0xffff;
      x005_obj_set_script(iVar2,0x6063944);
    }
    (*(volatile s16 *)0x060648B0) = (*(volatile s16 *)0x060648B0) + 0x4600;
  }
  else {
    (*(volatile u8 *)0x06063940) = (*(volatile u8 *)0x06063940) + '\x01';
    if ('\x02' < (*(volatile s8 *)0x06063940)) {
      (*(volatile u8 *)0x06063940) = '\0';
    }
  }
  return;
}

