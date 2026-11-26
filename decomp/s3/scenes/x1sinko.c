/* X1SINKO.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_cos ((s32 (*)())FN1ST(0x060057E0))
#define s1st_sin ((s32 (*)())FN1ST(0x06005804))
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0606241C ((s32 (*)())FN(0x0606241C))
undefined4 f_0605E0CC(void);
void f_0605E9B0(void);
void f_060606F0(int *param_1,int param_2);
uint f_06060774(void);
void f_06060850(void);
void f_06060958(int param_1);
void f_060609F4(void);
undefined4 f_06060B14(int param_1);
void f_06060B98(void);
int f_06060D08(void);
undefined4 f_06060DAC(int param_1);
void f_06060ED4(int param_1);
void f_06060EEC(int param_1);

ORIG(0x0605E0CC) undefined4 f_0605E0CC(void)
{
  int iVar1;
  code *pcVar2;
  
  x002_cutscene_begin();
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 4) {
    iVar1 = x002_flag_test(0xc9a);
    if (iVar1 != 0) goto LAB_0605e104;
    x002_flag_set(0xc9a);
    pcVar2 = (code *)FN(0x0605E130);
  }
  else {
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) != 5) goto LAB_0605e104;
    pcVar2 = (code *)FN(0x0605E9B0);
  }
  (*pcVar2)();
LAB_0605e104:
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E9B0) void f_0605E9B0(void)
{
  u32 pipe_frame[30];   /* the stack locals at Ghidra's offsets */
  undefined2 *puVar1;
  int iVar2;
  int iVar3;
  ushort *puVar4;
  undefined4 *puVar5;
  undefined4 uVar6;
  
  (*(undefined2 *)((u8 *)pipe_frame + 0x0)) = 0x6c;
  (*(undefined2 *)((u8 *)pipe_frame + 0x2)) = 0x27;
  (*(undefined2 *)((u8 *)pipe_frame + 0x4)) = 0x23;
  (*(undefined2 *)((u8 *)pipe_frame + 0x6)) = 0xffff;
  (*(undefined4 *)((u8 *)pipe_frame + 0x8)) = 0x1f;
  (*(undefined4 *)((u8 *)pipe_frame + 0xC)) = 0x3d;
  (*(undefined4 *)((u8 *)pipe_frame + 0x10)) = 0x20;
  (*(undefined4 *)((u8 *)pipe_frame + 0x14)) = 0x28;
  (*(undefined4 *)((u8 *)pipe_frame + 0x18)) = 0x2b;
  (*(undefined4 *)((u8 *)pipe_frame + 0x1C)) = 10;
  (*(undefined4 *)((u8 *)pipe_frame + 0x20)) = 0x3f;
  (*(undefined4 *)((u8 *)pipe_frame + 0x24)) = 0x430;
  (*(undefined4 *)((u8 *)pipe_frame + 0x28)) = 0x5d0;
  (*(undefined4 *)((u8 *)pipe_frame + 0x2C)) = 0x3f0;
  (*(undefined4 *)((u8 *)pipe_frame + 0x38)) = 0x5f0;
  (*(undefined4 *)((u8 *)pipe_frame + 0x44)) = 0x410;
  (*(undefined4 *)((u8 *)pipe_frame + 0x48)) = 0x5e0;
  (*(undefined4 *)((u8 *)pipe_frame + 0x4C)) = 0;
  (*(undefined4 *)((u8 *)pipe_frame + 0x30)) = (*(undefined4 *)((u8 *)pipe_frame + 0x28));
  (*(undefined4 *)((u8 *)pipe_frame + 0x34)) = (*(undefined4 *)((u8 *)pipe_frame + 0x24));
  (*(undefined4 *)((u8 *)pipe_frame + 0x3C)) = (*(undefined4 *)((u8 *)pipe_frame + 0x2C));
  (*(undefined4 *)((u8 *)pipe_frame + 0x40)) = (*(undefined4 *)((u8 *)pipe_frame + 0x38));
  s1st_file_load_wait(0x496,0x210000);
  x005_sprite_register_sheet(0x210000);
  x022_load_char_sprites(0x6063e9c,0x270000);
  (*(volatile u32 *)0x06023AF4) = 0x3c;
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0xf000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  s1st_load_wait();
  x002_flag_set(0x281);
  x002_flag_set(0x282);
  x002_flag_set(0x283);
  x002_flag_set(0x284);
  x022_actors_add(0x6063eb0);
  x022_camera_follow(0x2b,0);
  x022_actor_run_script(0x13,0x6063ac8);
  x022_actor_run_script(10,0x6063ac8);
  x022_actor_run_script(0x3f,0x6063ac8);
  iVar2 = x022_actor_get(0);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 2;
  iVar2 = x022_actor_get(0);
  *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) | 0x40;
  iVar2 = x022_actor_get(0x43);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x022_actor_get(0x44);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  x022_actor_set_anim(0x3e,3);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  (*(volatile u32 *)0x06023B04) = 0x9eb;
  x022_portrait_preload(0x28);
  x022_portrait_preload(0x2b);
  x022_portrait_preload(0x3e);
  x022_actors_face_each_other(0x28,0x2b);
  x022_wait(0x14);
  x022_say(0x28,0x80);
  x022_say(0x2b,0x80);
  x022_actor_set_anim(7,3);
  x022_actor_set_anim(0x1f,3);
  x022_actor_turn_to(0x2b,-0x8000);
  x022_actor_turn_to(0x28,-0x8000);
  x022_actor_boing(0x3e,2);
  x022_actor_wait_script(0x3e);
  x022_say_face(0x3e,0x80,0xd0);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x1000;
  iVar2 = x022_actor_get(0x3e);
  uVar6 = *(undefined4 *)(iVar2 + 0x14);
  iVar2 = x022_actor_get(0x3e);
  x022_camera_move((int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,-1,
                   ((short)((uint)uVar6 >> 0x10) + 0x40) * 0x10000,1);
  x022_camera_wait();
  x022_wait(0x1e);
  x022_actor_set_anim(0x3e,4);
  x022_actor_wait_anim(0x3e);
  x022_portrait_preload(0x20);
  x022_actor_boing(0x20,2);
  x022_actor_wait_script(0x20);
  x022_say(0x20,0x80);
  x022_actor_boing(0x3e,2);
  x022_actor_wait_script(0x3e);
  x022_say_face(0x3e,0x80,0xd0);
  x022_actors_face_each_other(0x1f,7);
  x022_wait(0x14);
  x022_actor_turn_toward(0x1f,0x3e);
  x022_actor_turn_toward(7,0x3e);
  x022_actor_boing(0x3e,2);
  x022_actor_wait_script(0x3e);
  x022_say_face(0x3e,0x80,0xd0);
  x022_portrait_preload(7);
  x022_actor_balloon(7,0);
  x022_wait(0x10);
  x022_actor_boing(7,1);
  x022_say(7,0x80);
  x022_actor_wait_script(7);
  x022_portrait_preload(0x1f);
  x022_actor_boing(0x1f,2);
  x022_actor_wait_script(0x1f);
  x022_actor_turn_toward(0x1f,7);
  x022_say_keep(0x1f,0x80);
  x022_actor_turn_toward(7,0x1f);
  iVar2 = x022_ask_yes_no(7,0);
  if (iVar2 == 0) {
    x022_actor_boing(0x3e,2);
    x022_actor_wait_script(0x3e);
    x022_say_face(0x3e,0x80,0xd0);
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9f4;
    x022_actor_boing(0x3e,2);
    x022_actor_wait_script(0x3e);
    x022_say_face(0x3e,0x80,0xd0);
  }
  (*(volatile u32 *)0x06023B04) = 0x9f5;
  x022_actor_turn_toward(0x1f,0x3e);
  x022_actor_turn_toward(7,0x3e);
  x022_actor_boing(0x3e,2);
  x022_actor_wait_script(0x3e);
  x022_say_face(0x3e,0x80,0xd0);
  x022_actor_boing(0x3e,2);
  x022_actor_wait_script(0x3e);
  x022_say_face(0x3e,0x80,0xd0);
  x022_actor_boing(0x3e,2);
  x022_actor_wait_script(0x3e);
  x022_say_face(0x3e,0x80,0xd0);
  x022_actor_boing(0x3e,3);
  x022_actor_wait_script(0x3e);
  x022_say_face(0x3e,0x80,0xd0);
  x022_actor_boing(0x3e,3);
  x022_actor_wait_script(0x3e);
  x022_say_face(0x3e,0x80,0xd0);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_boing(0x3e,2);
  x022_actor_wait_script(0x3e);
  x022_say_face(0x3e,0x80,0xd0);
  x022_actor_balloon(0x1f,8);
  x022_wait(10);
  x022_actor_turn_toward(0x1f,7);
  x022_wait(0x10);
  x022_actor_turn_toward(0x1f,0x3e);
  x022_say(0x1f,0x80);
  x022_actor_boing(0x3e,2);
  x022_actor_wait_script(0x3e);
  x022_say_face(0x3e,0x80,0xd0);
  x022_actor_turn_toward(0x3e,0x40);
  x022_actor_boing(0x3e,3);
  s1st_sound_cmd(0x24f);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x4000;
  iVar2 = x022_actor_get(0x3e);
  uVar6 = *(undefined4 *)(iVar2 + 0x14);
  iVar2 = x022_actor_get(0x3e);
  x022_camera_move(((short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) + 0x60) * 0x10000,-1,
                   ((short)((uint)uVar6 >> 0x10) + 0x40) * 0x10000,1);
  x022_camera_wait();
  x022_wait(0x14);
  x022_actor_vanish_fx(0x40);
  f_0606241C(&(*(undefined2 *)((u8 *)pipe_frame + 0x0)));
  x022_wait(0x28);
  iVar2 = x022_actor_get(0x3e);
  uVar6 = *(undefined4 *)(iVar2 + 0x14);
  iVar2 = x022_actor_get(0x3e);
  x022_camera_move((int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,-1,
                   ((short)((uint)uVar6 >> 0x10) + 0x40) * 0x10000,1);
  x022_actor_boing(0x3e,3);
  x022_actor_wait_script(0x3e);
  x022_camera_wait();
  x022_actor_turn_toward(0x3e,7);
  x022_actor_boing(0x3e,2);
  x022_actor_wait_script(0x3e);
  x022_say_face(0x3e,0x80,0xd0);
  x022_actor_boing(0x3e,3);
  x022_actor_wait_script(0x3e);
  x022_actor_vanish_fx(0x3e);
  x022_wait(0x50);
  x022_say(0x1013,0x80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x6000;
  x022_actor_turn_to(7,0x5000);
  x022_actor_turn_to(0x1f,0x5000);
  x022_actor_turn_to(0x20,0x5000);
  x022_actor_turn_to(0x2b,0x5000);
  x022_actor_turn_to(0x3d,0x5000);
  x022_actor_turn_to(0x28,0x5000);
  x022_actor_turn_to(0x31,0x5000);
  x022_wait(10);
  x022_camera_move(0x4700000,-1,0x3b00000,1);
  x022_actor_run_script(0x13,0x60638b8);
  x022_actor_walk_to(0x13,0x4b00000,0x3700000);
  x022_actor_wait_move(0x13);
  x022_actor_run_script(10,0x60638b8);
  x022_actor_run_script(0x3f,0x60638b8);
  x022_actor_walk_to(10,0x4b00000,0x3b00000);
  x022_actor_walk_to(0x3f,0x4b00000,0x3900000);
  x022_actor_wait_move(0x3f);
  x022_actor_wait_move(10);
  x022_actor_run_script(10,0x6063bf0);
  x022_wait(8);
  x022_actor_run_script(0x13,0x6063bf0);
  x022_wait(5);
  x022_actor_run_script(0x3f,0x6063bf0);
  x022_wait(0x1e);
  x022_actor_stop(10);
  x022_actor_stop(0x3f);
  x022_actor_stop(0x13);
  x022_actor_turn_toward(10,7);
  x022_actor_turn_toward(0x3f,7);
  x022_actor_balloon(0x3f,0);
  x022_actor_balloon(0x13,0);
  x022_actor_balloon(10,0);
  x022_wait(0xf);
  x022_actor_boing(0x3f,2);
  x022_actor_boing(10,1);
  x022_actor_wait_script(10);
  x022_actors_face_each_other(10,0x3f);
  x022_wait(10);
  x022_actor_boing(0x3f,2);
  x022_actor_boing(10,1);
  x022_actor_wait_script(10);
  x022_wait(0x14);
  x022_actor_turn_toward(10,7);
  x022_actor_turn_toward(0x3f,7);
  x022_say_face(0x3f,0x80,0xf6);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_actor_boing(10,2);
  x022_actor_wait_script(10);
  x022_say(10,0x80);
  x022_actor_set_anim(0x1f,3);
  x022_actor_wait_anim(0x1f);
  x022_say(0x1f,0x80);
  x022_actor_boing(10,2);
  x022_actor_wait_script(10);
  x022_actor_run_script(0x13,0x6063bf0);
  x022_wait(0x1e);
  x022_actor_boing(0x13,1);
  x022_actor_wait_script(0x13);
  x022_say(0x1013,0x80);
  x022_actor_balloon(0x28,7);
  x022_wait(10);
  x022_actor_boing(0x28,2);
  x022_actor_wait_script(0x28);
  x022_say(0x2028,0x80);
  x022_actor_boing(0x3f,1);
  x022_actor_wait_script(0x3f);
  x022_actors_face_each_other(0x3f,10);
  x022_wait(0x14);
  x022_actor_turn_toward(10,7);
  x022_actor_turn_toward(0x3f,7);
  x022_say_face(0x3f,0x80,0xf6);
  x022_actor_balloon(0x3d,0);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_actor_wait_script(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_balloon(0x3f,5);
  x022_wait(10);
  x022_actor_boing(10,2);
  x022_actor_wait_script(10);
  x022_say(10,0x80);
  x022_actors_face_each_other(7,0x1f);
  x022_actors_face_each_other(0x3d,0x20);
  x022_actors_face_each_other(0x28,0x2b);
  x022_wait(0x14);
  x022_actors_face_each_other(10,0x3f);
  x022_wait(0x14);
  x022_actor_turn_toward(0x13,0);
  x022_wait(0xf);
  x022_actor_boing(0x13,2);
  x022_actor_wait_script(0x13);
  x022_actor_turn_toward(0x13,7);
  x022_say(0x1013,0x80);
  x022_actor_turn_toward(0x1f,0x13);
  x022_actor_turn_toward(0x3d,0x13);
  x022_actor_turn_toward(0x2b,0x13);
  x022_actor_turn_toward(7,0x13);
  x022_actor_turn_toward(0x28,0x13);
  x022_wait(10);
  x022_actor_set_anim(0x3d,3);
  x022_actor_set_anim(0x1f,3);
  x022_actor_set_anim(7,3);
  x022_actor_set_anim(0x3f,3);
  x022_actor_wait_anim(0x3f);
  x022_camera_move(0x4100000,-1,0x2d00000,1);
  x022_camera_yaw_to(0xb40000,0x78);
  x022_camera_wait();
  x022_actor_walk_to(0x3d,0x3e00000,0x3300000);
  x022_actor_walk_to(7,0x4000000,0x3500000);
  x022_actor_walk_to(0x1f,0x4200000,0x3500000);
  x022_actor_walk_to(0x28,0x4100000,0x3700000);
  x022_actor_walk_to(0x2b,0x3f00000,0x3700000);
  x022_actor_walk_to(0x20,0x3e00000,0x3500000);
  x022_actor_walk_to(0x31,0x3c00000,0x3500000);
  x022_actor_walk_to(0x3f,0x4500000,0x3300000);
  x022_actor_walk_to(0x13,0x4600000,0x3500000);
  x022_actor_walk_to(10,0x4400000,0x3500000);
  x022_wait(0x8c);
  x022_actor_wait_move(0x3d);
  x022_actors_face_each_other(0x3d,0x3f);
  x022_wait(0x14);
  x022_actor_set_anim(0x3f,4);
  x022_actor_wait_anim(0x3f);
  x022_say_face(0x3f,0x80,0xf6);
  x022_wait(10);
  s1st_sound_cmd(0xf0);
  x022_say_face(-1,0x80,0xda);
  x022_actor_balloon(7,0);
  x022_wait(5);
  x022_actor_boing(7,2);
  x022_actor_wait_script(7);
  x022_say(7,0x80);
  x022_actor_turn_to(7,-0x6000);
  x022_wait(0xc);
  x022_actor_turn_to(7,0x7000);
  x022_wait(0xf);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x5000;
  x022_camera_move(0x4700000,-1,0x3100000,1);
  s1st_sound_cmd(0x221);
  x022_fade_color(-0x20,-0x40,0);
  s1st_fade_wait();
  x022_wait(0x14);
  iVar2 = x022_actor_get(0x42);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 2;
  iVar2 = x022_actor_get(0x42);
  *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) | 0x40;
  (*(volatile u32 *)0x06065B20) = x022_actor_get(0x42);
  (*(volatile u32 *)0x06065B28) = x022_actor_get(0x43);
  iVar2 = (*(volatile u32 *)0x06065B20);
  *(undefined4 *)((*(volatile u32 *)0x06065B20) + 0x1c) = 0;
  *(undefined4 *)(iVar2 + 0x20) = 0;
  *(undefined4 *)(iVar2 + 0x24) = 0;
  x022_actor_set_pos(0x42,0x4700000,0x2d00000);
  *(undefined1 *)((*(volatile u32 *)0x06065B20) + 0x5d) = 5;
  iVar3 = x022_actor_get(0x42);
  iVar2 = (*(volatile u32 *)0x06065B20);
  *(dword *)((*(volatile u32 *)0x06065B20) + 0x50) = *(int *)(iVar3 + 0x10) + 0xc0000;
  (*(undefined4 * *)((u8 *)pipe_frame + 0x50)) = (undefined4 *)(iVar2 + 0x48);
  *(*(undefined4 * *)((u8 *)pipe_frame + 0x50)) = 8;
  (*(volatile u32 *)0x06065B0C) = x022_actor_get(0x41);
  (*(volatile u32 *)0x06065B18) = x022_actor_get(0);
  *(undefined1 *)((*(volatile u32 *)0x06065B0C) + 0x5d) = *(undefined1 *)((*(volatile u32 *)0x06065B20) + 0x5d);
  iVar2 = (*(volatile u32 *)0x06065B0C);
  (*(undefined4 * *)((u8 *)pipe_frame + 0x50)) = (undefined4 *)(*(volatile u32 *)0x06065B0C);
  puVar5 = (undefined4 *)((*(volatile u32 *)0x06065B20) + 0x48);
  *(dword *)((*(volatile u32 *)0x06065B0C) + 0x50) = *(int *)((*(volatile u32 *)0x06065B20) + 0x50) + 0x50000;
  *(undefined4 *)(iVar2 + 0x48) = *puVar5;
  *(undefined4 *)(iVar2 + 0x1c) = 0;
  *(undefined4 *)(iVar2 + 0x20) = 0;
  *(undefined4 *)(iVar2 + 0x24) = 0;
  s1st_sound_cmd(0);
  s1st_wait_frames(3);
  s1st_sound_cmd(0x25c);
  s1st_wait_frames(3);
  s1st_task_add(FN(0x060609F4),0x100);
  x022_wait(0x1e);
  x022_actor_run_script(0x42,0x6063974);
  x022_actor_wait_script(0x42);
  x022_actor_run_script(0x42,0x60639e4);
  x022_wait(0x3c);
  x022_actor_sprite_mode(0x41,1);
  iVar3 = (*(volatile u32 *)0x06065B20);
  iVar2 = (*(volatile u32 *)0x06065B0C);
  (*(undefined4 * *)((u8 *)pipe_frame + 0x50)) = (undefined4 *)(*(volatile u32 *)0x06065B20);
  *(undefined4 *)((*(volatile u32 *)0x06065B0C) + 0xc) = *(undefined4 *)((*(volatile u32 *)0x06065B20) + 0xc);
  *(dword *)(iVar2 + 0x14) = *(int *)(iVar3 + 0x14) + 0x20000;
  *(dword *)(iVar2 + 0x3c) = 0x80000000;
  *(dword *)(iVar2 + 0x44) = 0x80000000;
  x022_actor_run_script(0x41,0x6063974);
  x022_actor_wait_script(0x41);
  x022_wait(0x1e);
  x022_actor_turn_toward(7,0x42);
  x022_actor_turn_toward(0x1f,0x42);
  x022_actor_turn_toward(0x3d,0x42);
  x022_actor_turn_toward(0x28,0x42);
  x022_actor_turn_toward(0x2b,0x42);
  x022_actor_turn_toward(0x20,0x42);
  s1st_task_remove(FN(0x060609F4));
  x022_wait(0x1e);
  s1st_sound_cmd(0x25d);
  s1st_wait_frames(3);
  x022_fade_color(0,0,0);
  x022_actor_run_script(0x42,0x6063a68);
  x022_actor_wait_script(0x42);
  s1st_sound_cmd(0x35);
  x022_wait(0x1e);
  x022_actor_sprite_mode(0x41,0);
  iVar2 = x022_actor_get(0x41);
  *(undefined1 *)(iVar2 + 0x5d) = 3;
  x022_actor_boing(0x20,2);
  x022_say(0x20,0x80);
  x022_actor_wait_script(0x20);
  x022_actor_boing(0x2b,2);
  x022_actor_wait_script(0x2b);
  x022_say(0x2b,0x80);
  x022_actor_turn_toward(0x41,7);
  x022_actor_set_anim(0x41,3);
  x022_actor_wait_anim(0x41);
  x022_actors_face_each_other(0x28,0x2b);
  x022_actors_face_each_other(10,0x3f);
  x022_wait(0xf);
  x022_actor_turn_toward(0x2b,0x41);
  x022_actor_turn_toward(0x28,0x41);
  x022_actor_turn_toward(0x3f,0x41);
  x022_actor_turn_toward(10,0x41);
  x022_actor_balloon(10,7);
  x022_actor_balloon(0x3f,7);
  x022_wait(0xf);
  x022_actor_boing(0x3d,2);
  x022_actor_wait_script(0x3d);
  x022_actor_turn_toward(0x3d,7);
  x022_say(0x3d,0x80);
  x022_actor_turn_toward(7,0x3d);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_actor_turn_toward(0x41,0);
  x022_actor_balloon(0x41,5);
  x022_wait(6);
  x022_actor_set_anim(0x41,4);
  x022_actor_wait_anim(0x41);
  x022_say(0x41,0x80);
  x022_actor_turn_toward(7,0x41);
  x022_actor_boing(7,2);
  x022_actor_wait_script(7);
  x022_say(7,0x80);
  x022_actor_turn_toward(0x41,7);
  x022_actor_set_anim(0x41,3);
  x022_actor_wait_anim(0x41);
  x022_say(0x41,0x80);
  x022_actor_set_anim(0x41,3);
  x022_say(0x41,0x80);
  x022_actor_wait_anim_id(0x41,3);
  x022_actors_face_each_other(0x1f,7);
  x022_wait(5);
  x022_actor_balloon(7,7);
  x022_actor_balloon(0x1f,7);
  x022_wait(10);
  x022_actor_turn_toward(7,0x41);
  x022_actor_turn_toward(0x1f,0x41);
  x022_actor_boing(0x1f,2);
  x022_actor_wait_script(0x1f);
  x022_say(0x1f,0x80);
  x022_actor_boing(0x41,2);
  x022_say(0x41,0x80);
  x022_actor_boing(0x1f,2);
  x022_actor_wait_script(0x1f);
  x022_say(0x1f,0x80);
  x022_actor_set_anim(0x1f,3);
  x022_actor_wait_anim(0x1f);
  x022_actor_turn_toward(0x1f,0);
  x022_actor_turn_toward(7,0);
  x022_actor_turn_toward(0x28,0);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x2000;
  x022_camera_move(0x4100000,-1,0x2d00000,1);
  x022_actor_turn_toward(0x20,0);
  x022_actor_turn_toward(0x2b,0);
  x022_actor_turn_toward(0x13,0);
  x022_actor_turn_toward(10,0);
  x022_actor_turn_toward(0x3f,0);
  x022_actor_turn_toward(0x3d,0);
  x022_actor_set_anim(0x41,3);
  x022_actor_wait_anim(0x41);
  x022_actor_turn_toward(0x41,0);
  iVar2 = (*(volatile u32 *)0x06065B20);
  *(undefined4 *)((*(volatile u32 *)0x06065B20) + 0x1c) = 0;
  *(undefined4 *)(iVar2 + 0x20) = 0;
  *(undefined4 *)(iVar2 + 0x24) = 0;
  iVar3 = (*(volatile u32 *)0x06065B28);
  *(undefined4 *)((*(volatile u32 *)0x06065B28) + 0x1c) = 0;
  *(undefined4 *)(iVar3 + 0x20) = 0;
  *(undefined4 *)(iVar3 + 0x24) = 0;
  puVar4 = (ushort *)(*(int *)(iVar2 + 0x58) + 4);
  *puVar4 = *puVar4 | 3;
  puVar4 = (ushort *)(*(int *)(iVar3 + 0x58) + 4);
  *puVar4 = *puVar4 | 3;
  x022_actor_set_speed(0x41,0x20000,0x10000);
  x022_actor_set_speed(0x42,0x20000,0x10000);
  x022_actor_sprite_mode(0x41,1);
  iVar2 = x022_actor_get(0x41);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 2;
  iVar2 = x022_actor_get(0x41);
  *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) | 0x40;
  *(undefined1 *)((*(volatile u32 *)0x06065B20) + 0x5c) = 1;
  iVar2 = x022_actor_get(0x42);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 2;
  iVar2 = x022_actor_get(0x42);
  *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) | 0x40;
  iVar3 = (*(volatile u32 *)0x06065B20);
  iVar2 = (*(volatile u32 *)0x06065B0C);
  puVar5 = (undefined4 *)((*(volatile u32 *)0x06065B20) + 0x48);
  *(undefined4 *)((*(volatile u32 *)0x06065B0C) + 0x48) = 8;
  *puVar5 = 8;
  *(dword *)(iVar3 + 0xc) = *(int *)(iVar2 + 0xc) + 0x20000;
  *(dword *)(iVar3 + 0x10) = *(int *)(iVar2 + 0x10) + 0x50000;
  *(int *)(iVar3 + 0x14) = *(int *)(iVar2 + 0x14) + -0x20000;
  (*(undefined4 * *)((u8 *)pipe_frame + 0x50)) = (undefined4 *)(iVar3 + 0x5d);
  *(undefined1 *)(iVar2 + 0x5d) = 5;
  *(undefined1 *)(*(undefined4 * *)((u8 *)pipe_frame + 0x50)) = 5;
  x022_actor_run_script(0x42,0x6063974);
  x022_actor_wait_script(0x42);
  x002_flag_set(0x201);
  x022_actor_run_script(0x42,0x60639e4);
  x022_actor_walk_to(0x41,0x4500000,0x2e00000);
  x022_actor_wait_move(0x41);
  x022_actor_turn_toward(0x41,0);
  x022_fade_color(-0x14,-0x14,-0x14);
  s1st_fade_wait();
  x022_actor_set_anim(0x41,2);
  s1st_sound_cmd(0x25d);
  s1st_task_add(FN(0x06060D08),0x100);
  x022_actor_sprite_mode(0,1);
  x022_wait(0x1e);
  x022_flash(2);
  x022_flash_wait();
  x022_fade_color(0x1e,0,0);
  s1st_fade_wait();
  x022_flash(2);
  x022_flash_wait();
  x022_fade_color(0x1e,0,0x1f);
  s1st_fade_wait();
  iVar2 = x022_actor_get(0x43);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  x022_actor_run_script(0x43,0x60638f8);
  iVar2 = x022_actor_get(0x43);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 2;
  iVar2 = x022_actor_get(0x43);
  *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) | 0x40;
  x022_flash(2);
  x022_flash_wait();
  x022_fade_color(0,0x1e,0x1f);
  s1st_fade_wait();
  x002_flag_set(0x280);
  x022_flash(2);
  x022_flash_wait();
  x022_fade_color(0,0,0x1f);
  s1st_fade_wait();
  *(undefined1 *)((*(volatile u32 *)0x06065B18) + 0x5d) = 5;
  x022_actor_set_anim(0,2);
  x022_flash(2);
  x022_flash_wait();
  x022_fade_color(0,0,0);
  s1st_fade_wait();
  s1st_task_remove(FN(0x06060D08));
  x022_wait(0x1e);
  x022_actor_boing(0x41,2);
  x022_say(0x41,0x80);
  x022_actor_wait_script(0x41);
  iVar2 = x005_obj_create(0x1196,0x100000,0,0x10000);
  (*(volatile u32 *)0x06065B1C) = iVar2;
  if (iVar2 != 0) {
    *(undefined4 *)(iVar2 + 0x1c) = 0;
    *(undefined4 *)(iVar2 + 0x20) = 0;
    *(undefined4 *)(iVar2 + 0x24) = 0;
    *(undefined1 *)(iVar2 + 0x5d) = 0;
    *(undefined1 *)((*(volatile u32 *)0x06065B1C) + 0x61) = 0;
    *(byte *)((*(volatile u32 *)0x06065B1C) + 0x62) = *(byte *)((*(volatile u32 *)0x06065B1C) + 0x62) | 2;
    *(byte *)((*(volatile u32 *)0x06065B1C) + 0x5c) = *(byte *)((*(volatile u32 *)0x06065B1C) + 0x5c) | 0x40;
    x005_obj_set_script((*(volatile u32 *)0x06065B1C),0x6063838);
  }
  (*(volatile u16 *)0x06065B08) = 0;
  x022_actor_set_anim(0x1f,3);
  x022_actor_wait_anim(0x1f);
  x022_actor_set_anim(0x44,1);
  iVar2 = x022_actor_get(0x44);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  iVar2 = x022_actor_get(0x1f);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  (*(volatile u16 *)0x06065B08) = 1;
  s1st_task_add(FN(0x06060774),0x100);
  s1st_task_add(FN(0x06060850),0x100);
  s1st_sound_cmd(0x21d);
  x022_fade_color(0,0,0x1f);
  s1st_fade_wait();
  x022_wait(10);
  x022_actor_set_anim(0x41,5);
  x022_actor_boing(0x41,2);
  iVar2 = x022_actor_get(0x44);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x022_actor_get(0x1f);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  x022_actor_boing(0x1f,2);
  x022_actor_wait_script(0x1f);
  s1st_task_remove(FN(0x06060850));
  s1st_task_remove(FN(0x06060774));
  iVar2 = (*(volatile u32 *)0x06065B1C);
  *(dword *)((*(volatile u32 *)0x06065B1C) + 0xc) = 0x10000000;
  *(dword *)(iVar2 + 0x14) = 0x10000000;
  *(dword *)(iVar2 + 0x3c) = 0x80000000;
  *(dword *)(iVar2 + 0x44) = 0x80000000;
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  (*(volatile u32 *)0x06023AF4) = 100;
  x022_fade_color(0,0,0);
  s1st_fade_wait();
  x022_actor_boing(0x41,2);
  x022_say(0x41,0x80);
  x022_actor_boing(0x41,2);
  x022_actor_set_anim(0x44,1);
  x022_actor_boing(0x1f,2);
  x022_actor_wait_script(0x1f);
  iVar2 = x022_actor_get(0x44);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  iVar2 = x022_actor_get(0x1f);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  *(undefined1 *)((*(volatile u32 *)0x06065B1C) + 0x5c) = 1;
  (*(volatile u16 *)0x06065B08) = 1;
  s1st_task_add(FN(0x06060774),0x100);
  s1st_task_add(FN(0x06060850),0x100);
  s1st_sound_cmd(0x21d);
  x022_actor_boing(0x41,2);
  x022_actor_set_anim(0x41,5);
  x022_fade_color(0,0,0x1f);
  s1st_fade_wait();
  x022_actor_set_anim(0x41,2);
  x022_wait(0x14);
  s1st_sound_cmd(0x21d);
  x022_actor_boing(0x41,2);
  x022_actor_set_anim(0x41,5);
  x022_fade_color(0x1f,0x1f,0);
  s1st_fade_wait();
  x022_actor_set_anim(0x41,2);
  x022_wait(0x14);
  s1st_sound_cmd(0x21d);
  x022_actor_boing(0x41,3);
  x022_actor_set_anim(0x41,5);
  x022_fade_color(0,0x1f,0);
  s1st_fade_wait();
  x022_actor_set_anim(0x41,2);
  x022_wait(0x14);
  s1st_sound_cmd(0x21d);
  x022_actor_boing(0x41,2);
  x022_fade_color(0x1f,0,0);
  s1st_fade_wait();
  x022_actors_face_each_other(0x3f,0x13);
  x022_actor_boing(0x3f,1);
  x022_actor_wait_script(0x3f);
  x022_actors_face_each_other(0x3d,0x31);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_actor_boing(0x13,1);
  x022_actor_wait_script(0x13);
  x022_actor_boing(0x31,1);
  x022_actor_wait_script(0x31);
  iVar2 = x022_actor_get(0x13);
  *(undefined1 *)(iVar2 + 0x5d) = 5;
  iVar2 = x022_actor_get(0x31);
  *(undefined1 *)(iVar2 + 0x5d) = 5;
  iVar2 = x022_actor_get(0x13);
  *(dword *)(iVar2 + 0x10) = *(int *)(iVar2 + 0x10) - 0x1e0000;
  iVar2 = x022_actor_get(0x31);
  *(dword *)(iVar2 + 0x10) = *(int *)(iVar2 + 0x10) - 0x280000;
  x022_wait(0x14);
  x022_actors_face_each_other(0x13,0x31);
  x022_actor_boing(0x13,1);
  x022_actor_wait_script(0x13);
  x022_actor_boing(0x31,1);
  x022_actor_wait_script(0x31);
  x022_actor_turn_toward(0x3d,0);
  x022_actor_turn_toward(0x3f,0);
  x022_actor_walk_to(0x31,0x3b00000,0x2700000);
  x022_actor_walk_to(0x13,0x4300000,0x2700000);
  iVar2 = x022_actor_get(0x44);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x022_actor_get(0x1f);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  x022_actor_set_anim(0x41,1);
  iVar2 = x022_actor_get(0x41);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x41,2);
  x022_actor_walk_to(0x41,0x4700000,0x2d00000);
  s1st_task_remove(FN(0x06060850));
  s1st_task_remove(FN(0x06060774));
  iVar2 = (*(volatile u32 *)0x06065B1C);
  *(dword *)((*(volatile u32 *)0x06065B1C) + 0xc) = 0x10000000;
  *(dword *)(iVar2 + 0x14) = 0x10000000;
  *(dword *)(iVar2 + 0x3c) = 0x80000000;
  *(dword *)(iVar2 + 0x44) = 0x80000000;
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  (*(volatile u32 *)0x06023AF4) = 0x78;
  x022_fade_color(0,0,0);
  iVar3 = 0;
  s1st_fade_wait();
  x022_actor_walk_to(0x31,0x3f00000,0x2e00000);
  x022_actor_walk_to(0x13,0x4100000,0x2d00000);
  x022_actor_wait_move(0x13);
  x022_actor_wait_move(0x41);
  x022_actor_turn_to(0x41,0);
  iVar2 = x022_actor_get(0x41);
  *(undefined1 *)(iVar2 + 0x5d) = 3;
  x022_actor_run_script(0x42,0x6063a68);
  iVar2 = x022_actor_get(0x41);
  *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) & 0xbf;
  x022_actor_sprite_mode(0x41,0);
  x022_actor_set_anim(0x41,1);
  x022_actor_turn_to(0x31,0);
  x022_actor_turn_to(0x13,0);
  x022_actor_run_script(0x43,0x6063a68);
  do {
    iVar2 = x022_actor_get(0x13);
    *(dword *)(iVar2 + 0x10) = *(int *)(iVar2 + 0x10) + 0x20000;
    iVar2 = x022_actor_get(0x31);
    *(dword *)(iVar2 + 0x10) = *(int *)(iVar2 + 0x10) + 0x20000;
    x022_wait(3);
    iVar3 = iVar3 + 1;
  } while (iVar3 < 0x10);
  x022_wait(0x28);
  x022_actor_boing(0x13,2);
  x022_actor_wait_script(0x13);
  x022_actor_boing(0x13,2);
  iVar2 = x022_actor_get(0x13);
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  iVar2 = x022_actor_get(0x13);
  *(dword *)(iVar2 + 0x10) = *(int *)(iVar2 + 0x10) - 0x20000;
  x022_wait(3);
  iVar2 = x022_actor_get(0x13);
  *(dword *)(iVar2 + 0x10) = *(int *)(iVar2 + 0x10) - 0x20000;
  iVar2 = x022_actor_get(0x13);
  *(dword *)(iVar2 + 0x14) = *(int *)(iVar2 + 0x14) - 0x20000;
  x022_wait(3);
  x022_actor_set_anim(0x31,5);
  iVar2 = x022_actor_get(0);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x022_actor_get(0x31);
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  iVar2 = 0;
  do {
    iVar3 = x022_actor_get(0x13);
    *(dword *)(iVar3 + 0x10) = *(int *)(iVar3 + 0x10) - 0x20000;
    iVar3 = x022_actor_get(0x13);
    *(dword *)(iVar3 + 0x14) = *(int *)(iVar3 + 0x14) - 0x10000;
    iVar3 = x022_actor_get(0x31);
    *(dword *)(iVar3 + 0x10) = *(int *)(iVar3 + 0x10) - 0x20000;
    x022_wait(3);
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0x10);
  x022_say(0x41,0x80);
  x022_actor_run_script_tgt(7,0x10031,0x6063824);
  x022_actor_run_script_tgt(0x1f,0x10031,0x6063824);
  x022_actor_run_script_tgt(0x3d,0x10031,0x6063824);
  x022_actor_run_script_tgt(10,0x10031,0x6063824);
  x022_actor_run_script_tgt(0x3f,0x10031,0x6063824);
  x022_actor_run_script_tgt(0x28,0x10031,0x6063824);
  x022_actor_run_script_tgt(0x2b,0x10031,0x6063824);
  x022_actor_run_script_tgt(0x20,0x10031,0x6063824);
  x022_actor_walk_to(0x31,0x4100000,0x4900000);
  x022_camera_move(0x4100000,-1,0x3300000,1);
  x022_actor_walk_to(0x13,0x4100000,0x4700000);
  x022_actor_wait_move(0x13);
  x022_actor_stop(7);
  x022_actor_stop(0x1f);
  x022_actor_stop(0x3d);
  x022_actor_stop(0x3f);
  x022_actor_stop(10);
  x022_actor_stop(0x28);
  x022_actor_stop(0x2b);
  x022_actor_stop(0x20);
  x022_actor_turn_to(7,0);
  x022_actor_turn_to(0x1f,0);
  x022_actor_turn_to(0x3d,0);
  x022_actor_turn_to(0x3f,0);
  x022_actor_turn_to(10,0);
  x022_actor_turn_to(0x28,0);
  x022_actor_turn_to(0x2b,0);
  x022_actor_turn_to(0x20,0);
  x022_actor_set_pos(0x13,0x10000000,0x10000000);
  x022_actor_set_pos(0x31,0x10000000,0x10000000);
  x022_actor_turn_toward(7,0x41);
  x022_actor_boing(7,2);
  x022_say(7,0x80);
  x022_actor_wait_script(7);
  x022_camera_move(0x4300000,-1,0x2f00000,1);
  x022_actor_turn_toward(0x41,7);
  x022_camera_wait();
  x022_actor_boing(0x41,2);
  x022_actor_wait_script(0x41);
  x022_say(0x41,0x80);
  x022_actor_turn_toward(0x1f,0x41);
  x022_actor_set_anim(0x1f,4);
  x022_actor_wait_anim(0x1f);
  x022_say(0x1f,0x80);
  x022_actor_turn_to(0x3d,0x6000);
  x022_actor_turn_to(0x3f,-0x8000);
  x022_actor_turn_to(10,-0x8000);
  x022_actor_turn_to(0x28,-0x8000);
  x022_actor_turn_to(0x2b,-0x8000);
  x022_actor_turn_to(0x20,-0x8000);
  x022_actor_boing(0x41,1);
  x022_actor_wait_script(0x41);
  x022_say(0x41,0x80);
  x022_actor_set_anim(0x41,3);
  x022_actor_wait_anim(0x41);
  iVar2 = x022_actor_get(0x41);
  *(undefined1 *)(iVar2 + 0x5d) = 5;
  iVar2 = x022_actor_get(0x41);
  *(dword *)(iVar2 + 0x10) = *(int *)(iVar2 + 0x10) - 0x80000;
  x022_say(0x41,0x80);
  x022_actor_boing(7,2);
  x022_actor_wait_script(7);
  x022_say(7,0x80);
  x022_say(0x41,0x80);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_actor_sprite_mode(0x41,1);
  s1st_sound_cmd(0x221);
  x022_actor_run_script(0x41,0x6063e3c);
  x022_actor_wait_script(0x41);
  f_06060B98();
  s1st_sound_cmd(599);
  x022_wait(0x28);
  iVar2 = x022_actor_get(7);
  uVar6 = *(undefined4 *)(iVar2 + 0x14);
  iVar2 = x022_actor_get(7);
  x022_camera_move((int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,-1,
                   (int)(short)((uint)uVar6 >> 0x10) << 0x10,1);
  (*(u16 *volatile *)0x0603CA80)[1] = 0;
  x022_camera_wait();
  x022_wait(0x1e);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_turn_toward(0x3f,0x1f);
  x022_say_face(0x3f,0x80,0xf6);
  x022_actor_turn_toward(0x1f,0x3f);
  x022_actor_set_anim(0x1f,4);
  x022_actor_wait_anim(0x1f);
  x022_say(0x201f,0x80);
  x022_actor_boing(10,2);
  x022_actor_wait_script(10);
  x022_actor_turn_toward(10,0x1f);
  x022_say(10,0x80);
  x022_actor_turn_toward(0x1f,10);
  x022_actor_set_anim(0x1f,3);
  x022_actor_wait_anim(0x1f);
  x022_say(0x201f,0x80);
  x022_actors_face_each_other(10,0x3f);
  x022_wait(0x14);
  x022_actor_turn_toward(10,0x1f);
  x022_actor_turn_toward(0x3f,0x1f);
  x022_say_face(0x3f,0x80,0xf6);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_actor_turn_toward(0x3d,0x3f);
  x022_say(0x3d,0x80);
  x022_actor_boing(0x3f,1);
  x022_actor_wait_script(0x3f);
  x022_actor_turn_toward(0x3f,0x3d);
  x022_actor_set_anim(0x3f,3);
  x022_actor_wait_anim(0x3f);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_boing(0x3f,2);
  x022_actor_wait_script(0x3f);
  x022_actor_set_anim(0x3f,3);
  x022_actor_wait_anim(0x3f);
  x022_actors_face_each_other(7,0x1f);
  x022_wait(10);
  x022_actor_set_anim(7,3);
  x022_actor_set_anim(0x1f,3);
  x022_actor_wait_anim(0x1f);
  x022_actor_turn_to(7,0);
  f_060606F0(&(*(undefined4 *)((u8 *)pipe_frame + 0x8)),7);
  x022_actor_wait_move(0x3f);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x4100000,0x4900000);
  x022_wait(10);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
  return;
}

ORIG(0x060606F0) void f_060606F0(int *param_1,int param_2)
{
  int iVar1;
  int *piVar2;
  int iVar3;
  
  iVar1 = x022_actor_get(7);
  (*(volatile u32 *)0x0606404C) = *(undefined4 *)(iVar1 + 0xc);
  (*(volatile u32 *)0x06064050) = *(undefined4 *)(iVar1 + 0x10);
  iVar3 = 0;
  (*(volatile u32 *)0x06064054) = *(undefined4 *)(iVar1 + 0x14);
  piVar2 = param_1;
  if (0 < param_2) {
    do {
      x022_actor_set_speed(*piVar2,0x80000,0x40000);
      x022_actor_run_script(*piVar2,0x6064048);
      iVar3 = iVar3 + 1;
      piVar2 = piVar2 + 1;
    } while (iVar3 < param_2);
  }
  x022_actor_wait_move(param_1[iVar3 + -1]);
  return;
}

ORIG(0x06060774) uint f_06060774(void)
{
  uint uVar1;
  int iVar2;
  
  iVar2 = (*(volatile u32 *)0x06065B1C);
  uVar1 = (uint)(*(volatile u16 *)0x06065B08);
  if (uVar1 == 2) {
    *(int *)((*(volatile u32 *)0x06065B1C) + 0x1c) = *(int *)((*(volatile u32 *)0x06065B1C) + 0x1c) + 0x400;
    *(int *)(iVar2 + 0x20) = *(int *)(iVar2 + 0x20) + 0x400;
    *(int *)(iVar2 + 0x24) = *(int *)(iVar2 + 0x24) + 0x400;
    if (*(int *)(iVar2 + 0x1c) < (int)0xa000) {
      return 2;
    }
    (*(volatile u16 *)0x06065B08) = 3;
    return 2;
  }
  if (uVar1 < 3) {
    if (uVar1 != 1) {
      return uVar1;
    }
    iVar2 = x022_actor_get(0x1f);
    *(dword *)((*(volatile u32 *)0x06065B1C) + 0xc) = *(int *)(iVar2 + 0xc) + 0x100000;
    iVar2 = x022_actor_get(0x1f);
    *(dword *)((*(volatile u32 *)0x06065B1C) + 0x10) = *(int *)(iVar2 + 0x10) - 0x280000;
    uVar1 = x022_actor_get(0x1f);
    iVar2 = (*(volatile u32 *)0x06065B1C);
    *(undefined4 *)((*(volatile u32 *)0x06065B1C) + 0x14) = *(undefined4 *)(uVar1 + 0x14);
    *(dword *)(iVar2 + 0x3c) = 0x80000000;
    *(dword *)(iVar2 + 0x40) = 0x80000000;
    *(dword *)(iVar2 + 0x44) = 0x80000000;
  }
  else {
    if (uVar1 != 3) {
      return uVar1;
    }
    *(int *)((*(volatile u32 *)0x06065B1C) + 0x1c) = *(int *)((*(volatile u32 *)0x06065B1C) + 0x1c) + -0x400;
    *(int *)(iVar2 + 0x20) = *(int *)(iVar2 + 0x20) + -0x400;
    *(int *)(iVar2 + 0x24) = *(int *)(iVar2 + 0x24) + -0x400;
    uVar1 = 3;
    if (0x6000 < *(int *)(iVar2 + 0x1c)) {
      return 3;
    }
  }
  (*(volatile u16 *)0x06065B08) = 2;
  return uVar1;
}

ORIG(0x06060850) void f_06060850(void)
{
  int a0;
  int iVar1;
  int iVar2;
  short *psVar3;
  
  if ((*(volatile u8 *)0x06064098) == '\0') {
    a0 = x005_obj_create(0x1196,*(int *)((*(volatile u32 *)0x06065B1C) + 0xc),*(int *)((*(volatile u32 *)0x06065B1C) + 0x10),
                         *(int *)((*(volatile u32 *)0x06065B1C) + 0x14));
    if (a0 != 0) {
      *(undefined1 *)(a0 + 0x5d) = 0;
      psVar3 = (short *)(a0 + 0x6a);
      *(byte *)(a0 + 0x62) = *(byte *)(a0 + 0x62) | 2;
      *(byte *)(a0 + 0x5c) = *(byte *)(a0 + 0x5c) | 0x40;
      *(dword *)(a0 + 0x34) = 0x40000;
      *(dword *)(a0 + 0x38) = 0x20000;
      *(undefined4 *)(a0 + 0x1c) = 0x4000;
      *(undefined4 *)(a0 + 0x20) = 0x4000;
      *(undefined4 *)(a0 + 0x24) = 0x4000;
      *(undefined2 *)(a0 + 0x68) = 0;
      *psVar3 = 0;
      iVar1 = x022_actor_get(0);
      iVar2 = s1st_cos((int)*psVar3);
      *(int *)(a0 + 0x3c) = *(int *)(iVar1 + 0xc) + iVar2 * 0x18;
      *(dword *)(a0 + 0x40) = 0xff740000;
      iVar1 = x022_actor_get(0);
      iVar2 = s1st_sin((int)*psVar3);
      *(int *)(a0 + 0x44) = *(int *)(iVar1 + 0x14) + iVar2 * 0x18;
      *(dword *)(a0 + 0x70) = FN(0x06060958);
      x005_obj_set_script(a0,0x6064074);
    }
  }
  (*(volatile u8 *)0x06064098) = (*(volatile u8 *)0x06064098) + '\x01';
  if ('\x03' < (*(volatile s8 *)0x06064098)) {
    (*(volatile u8 *)0x06064098) = '\0';
  }
  return;
}

ORIG(0x06060958) void f_06060958(int param_1)
{
  short sVar1;
  int iVar2;
  int iVar3;
  short *psVar4;
  
  sVar1 = *(short *)(param_1 + 0x68);
  if (sVar1 < 0xb) {
    *(short *)(param_1 + 0x68) = sVar1 + 1;
  }
  else {
    psVar4 = (short *)(param_1 + 0x6a);
    *psVar4 = *psVar4 + 0x1999;
    iVar2 = x022_actor_get(0);
    iVar3 = s1st_cos((int)*psVar4);
    *(int *)(param_1 + 0xc) = *(int *)(iVar2 + 0xc) + iVar3 * 0x18;
    *(dword *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + 0x28000;
    iVar2 = x022_actor_get(0);
    iVar3 = s1st_sin((int)*psVar4);
    *(int *)(param_1 + 0x14) = *(int *)(iVar2 + 0x14) + iVar3 * 0x18;
    *(dword *)(param_1 + 0x3c) = 0x80000000;
    *(dword *)(param_1 + 0x40) = 0x80000000;
    *(dword *)(param_1 + 0x44) = 0x80000000;
  }
  return;
}

/* the ice particles' task (added by f_0605E9B0 with Yasha, removed when the cutscene moves on): 80 frames in 100 an
 * ice particle at x = r3 % 128 + 0x43C, y = -(r2 % 70), z = r1 % 128 + 0x27C (r1, r2, r3 the three s1st_rand16()
 * results in that order; C's truncating %). The original divides through SHC's shift helpers 0x06020DFE (7 shar's)
 * and 0x06020E00 (6), which shift r4 in place and leave r0 holding the random number; Ghidra's draft took the
 * helper's r4 for the remainder and computed (q + r * -0x80) etc.: particles 30,000 units off that never despawned,
 * X005's 80 objects filled and f_06060B98's loop (until it has made 31) never ended (26 Nov 2026, SF3PC's P5 story
 * run, the hang in scene 147.5) */
ORIG(0x060609F4) void f_060609F4(void)
{
  int iVar1;
  int iVar2;
  int iVar3;

  iVar1 = s1st_rand_n(100);
  if (iVar1 < 0x50) {
    iVar1 = s1st_rand16();
    iVar2 = s1st_rand16();
    iVar3 = s1st_rand16();
    iVar1 = x005_obj_create(0x1191,(iVar3 % 0x80 + 0x43c) * 0x10000,
                            -(iVar2 % 0x46) * 0x10000,
                            (iVar1 % 0x80 + 0x27c) * 0x10000);
    if (iVar1 != 0) {
      *(undefined4 *)(iVar1 + 0x1c) = 0x1000;
      *(undefined4 *)(iVar1 + 0x20) = 0x1000;
      *(undefined4 *)(iVar1 + 0x24) = 0x1000;
      *(undefined1 *)(iVar1 + 0x5d) = 0;
      *(undefined1 *)(iVar1 + 0x61) = 0;
      *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
      *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
      *(dword *)(iVar1 + 0x34) = 0x80000;
      *(dword *)(iVar1 + 0x38) = 0x10000;
      *(undefined2 *)(iVar1 + 0x68) = 0;
      *(dword *)(iVar1 + 0x70) = FN(0x06060B64);
      x005_obj_set_script(iVar1,0x606409c);
    }
  }
  return;
}

ORIG(0x06060B14) undefined4 f_06060B14(int param_1)
{
  x005_obj_move_to(param_1,*(int *)((*(volatile u32 *)0x06065B20) + 0xc),0xffba0000,*(int *)((*(volatile u32 *)0x06065B20) + 0x14));
  return 0;
}

ORIG(0x06060B98) void f_06060B98(void)
{
  int a0;
  int iVar1;
  
  iVar1 = 0;
  do {
    a0 = x005_obj_create(0x1191,*(int *)((*(volatile u32 *)0x06065B0C) + 0xc),*(int *)((*(volatile u32 *)0x06065B0C) + 0x10),
                         *(int *)((*(volatile u32 *)0x06065B0C) + 0x14));
    if (a0 != 0) {
      *(undefined1 *)(a0 + 0x5d) = 0;
      *(undefined1 *)(a0 + 0x61) = 0;
      *(byte *)(a0 + 0x62) = *(byte *)(a0 + 0x62) | 2;
      *(byte *)(a0 + 0x5c) = *(byte *)(a0 + 0x5c) | 0x40;
      *(dword *)(a0 + 0x34) = 0xa0000;
      *(dword *)(a0 + 0x38) = 0x20000;
      *(undefined2 *)(a0 + 0x68) = 0;
      *(dword *)(a0 + 0x70) = FN(0x06060B64);
      x005_obj_set_script(a0,0x60640b4);
      iVar1 = iVar1 + 1;
    }
  } while (iVar1 < 0x1f);
  return;
}

ORIG(0x06060D08) int f_06060D08(void)
{
  int iVar1;
  int a0;
  int pipe_r0;
  
  iVar1 = s1st_rand_n(100);
  if (iVar1 < 0x28) {
    a0 = x005_obj_create(0x1191,*(int *)((*(volatile u32 *)0x06065B0C) + 0xc),
                         *(int *)((*(volatile u32 *)0x06065B0C) + 0x10) - 0x140000,*(int *)((*(volatile u32 *)0x06065B0C) + 0x14));
    iVar1 = 0;
    if (a0 != 0) {
      *(undefined4 *)(a0 + 0x1c) = 0x1000;
      *(undefined4 *)(a0 + 0x20) = 0x1000;
      *(undefined4 *)(a0 + 0x24) = 0x1000;
      *(undefined1 *)(a0 + 0x5d) = 0;
      *(undefined1 *)(a0 + 0x61) = 0;
      *(byte *)(a0 + 0x62) = *(byte *)(a0 + 0x62) | 2;
      *(byte *)(a0 + 0x5c) = *(byte *)(a0 + 0x5c) | 0x40;
      *(dword *)(a0 + 0x34) = 0x80000;
      *(dword *)(a0 + 0x38) = 0x10000;
      *(undefined2 *)(a0 + 0x68) = 0;
      *(dword *)(a0 + 0x70) = FN(0x06060ED4);
      pipe_r0 = ((s32 (*)())x005_obj_set_script)(a0,0x606412c);
      iVar1 = pipe_r0;
    }
  }
  return iVar1;
}

ORIG(0x06060DAC) undefined4 f_06060DAC(int param_1)
{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  
  uVar1 = s1st_rand16();
  uVar2 = s1st_rand16();
  iVar7 = *(int *)((*(volatile u32 *)0x06065B18) + 0x14);
  uVar3 = s1st_rand16();
  iVar6 = *(int *)((*(volatile u32 *)0x06065B18) + 0x10);
  uVar4 = s1st_rand16();
  uVar5 = s1st_rand16();
  x005_obj_move_to(param_1,*(int *)((*(volatile u32 *)0x06065B18) + 0xc) +
                           (uVar4 + ((int)uVar4 / 0x30 + ((int)uVar4 >> 0x1f) +
                                    (uint)((uVar4 & 0x80000000) != 0)) * -0x30) * -0x10000 +
                           (uVar5 + ((int)uVar5 / 0x30 + ((int)uVar5 >> 0x1f) +
                                    (uint)((uVar5 & 0x80000000) != 0)) * -0x30) * 0x10000,
                   iVar6 + (uVar3 + ((int)uVar3 / 0x30 + ((int)uVar3 >> 0x1f) +
                                    (uint)((uVar3 & 0x80000000) != 0)) * -0x30) * -0x10000,
                   iVar7 + (uVar1 + ((int)uVar1 / 0x30 + ((int)uVar1 >> 0x1f) +
                                    (uint)((uVar1 & 0x80000000) != 0)) * -0x30) * -0x10000 +
                   (uVar2 + ((int)uVar2 / 0x30 + ((int)uVar2 >> 0x1f) +
                            (uint)((uVar2 & 0x80000000) != 0)) * -0x30) * 0x10000);
  return 0;
}

ORIG(0x06060ED4) void f_06060ED4(int param_1)
{
  *(int *)(param_1 + 0x1c) = *(int *)(param_1 + 0x1c) + 0x100;
  *(int *)(param_1 + 0x20) = *(int *)(param_1 + 0x20) + 0x100;
  *(int *)(param_1 + 0x24) = *(int *)(param_1 + 0x24) + 0x100;
  return;
}

ORIG(0x06060EEC) void f_06060EEC(int param_1)
{
  int iVar1;
  int iVar2;
  
  iVar2 = x002_flag_test(0x201);
  iVar1 = (*(volatile u32 *)0x06065B0C);
  if (iVar2 != 0) {
    *(dword *)(param_1 + 0xc) = *(int *)((*(volatile u32 *)0x06065B0C) + 0xc) + 0x20000;
    *(dword *)(param_1 + 0x10) = *(int *)(iVar1 + 0x10) + 0x20000;
    *(dword *)(param_1 + 0x14) = *(int *)(iVar1 + 0x14) + 0x20000;
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
undefined4 f_06060C28(int param_1);

ORIG(0x06060C28) undefined4 f_06060C28(int param_1)
{
  int iVar1;
  int iVar2;
  int iVar3;

  iVar1 = (s1st_rand16() % 0x80 + -0x60) << 16;
  iVar1 = *(int *)((*(volatile u32 *)0x06065B0C) + 0x14) + iVar1;
  iVar2 = (s1st_rand16() % 0x80 + -0x60) << 16;
  iVar2 = *(int *)((*(volatile u32 *)0x06065B0C) + 0x10) + iVar2;
  iVar3 = (s1st_rand16() % 0x80 + -0x40) << 16;
  x005_obj_move_to(param_1,*(int *)((*(volatile u32 *)0x06065B0C) + 0xc) + iVar3,iVar2,iVar1);
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_load_flush ((s32 (*)())FN1ST(0x06011F7C))
#define f_0606061C ((s32 (*)())FN(0x0606061C))
void f_0605E130(void);

ORIG(0x0605E130) void f_0605E130(void)
{
  u32 pipe_frame[26];   /* the stack locals at Ghidra's offsets */
  undefined2 *puVar1;
  int iVar2;
  undefined4 uVar3;
  
  (*(undefined4 *)((u8 *)pipe_frame + 0x0)) = 0x1f;
  (*(undefined4 *)((u8 *)pipe_frame + 0x4)) = 0x3d;
  (*(undefined4 *)((u8 *)pipe_frame + 0x8)) = 0x20;
  (*(undefined4 *)((u8 *)pipe_frame + 0xC)) = 0x28;
  (*(undefined4 *)((u8 *)pipe_frame + 0x10)) = 0x2b;
  (*(undefined4 *)((u8 *)pipe_frame + 0x14)) = 0x430;
  (*(undefined4 *)((u8 *)pipe_frame + 0x18)) = 0x5d0;
  (*(undefined4 *)((u8 *)pipe_frame + 0x1C)) = 0x3f0;
  (*(undefined4 *)((u8 *)pipe_frame + 0x28)) = 0x5f0;
  (*(undefined4 *)((u8 *)pipe_frame + 0x34)) = 0x410;
  (*(undefined4 *)((u8 *)pipe_frame + 0x38)) = 0x600;
  (*(undefined4 *)((u8 *)pipe_frame + 0x3C)) = 0;
  (*(undefined4 *)((u8 *)pipe_frame + 0x20)) = (*(undefined4 *)((u8 *)pipe_frame + 0x18));
  (*(undefined4 *)((u8 *)pipe_frame + 0x24)) = (*(undefined4 *)((u8 *)pipe_frame + 0x14));
  (*(undefined4 *)((u8 *)pipe_frame + 0x2C)) = (*(undefined4 *)((u8 *)pipe_frame + 0x1C));
  (*(undefined4 *)((u8 *)pipe_frame + 0x30)) = (*(undefined4 *)((u8 *)pipe_frame + 0x28));
  x022_load_char_sprites(0x6063d18,0x240000);
  (*(volatile u32 *)0x06023AF4) = 0x3c;
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x2000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  s1st_load_wait();
  x022_actors_add(0x6063d34);
  iVar2 = x022_actor_get(1);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x022_actor_get(2);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x022_actor_get(3);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x022_actor_get(0);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 2;
  iVar2 = x022_actor_get(0);
  *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) | 0x40;
  (*(volatile u32 *)0x06023AF4) = 0x5a;
  x022_fade_color(-0x40,-0x40,-0x40);
  s1st_fade_wait();
  x022_portrait_preload(0x28);
  x022_wait(0x1e);
  (*(volatile u32 *)0x06023B04) = 0x9d3;
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x4100000,0x5b00000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  f_0606061C(&(*(undefined4 *)((u8 *)pipe_frame + 0x14)),&(*(undefined4 *)((u8 *)pipe_frame + 0x0)),0xffff8000,5);
  x022_actor_run_script(0x28,0x6063bf0);
  x022_wait(7);
  x022_actor_run_script(0x2b,0x6063bf0);
  x022_wait(7);
  x022_actor_run_script(0x28,0x6063bf0);
  x022_wait(7);
  x022_actor_run_script(0x2b,0x6063bf0);
  x022_portrait_preload(0x28);
  x022_wait(7);
  x022_actor_stop(0x28);
  x022_actor_stop(0x2b);
  x022_actors_face_each_other(0x2b,0x28);
  x022_say(0x28,0x80);
  x022_portrait_preload(0x2b);
  x022_wait(10);
  x022_actor_boing(0x2b,1);
  x022_actor_wait_script(0x2b);
  x022_say(0x2b,0x80);
  x022_portrait_preload(0x3e);
  x022_wait(0x14);
  x022_say(0x3e,0x80);
  x022_actor_balloon(7,0);
  x022_actor_balloon(0x1f,0);
  x022_actor_balloon(0x3d,0);
  x022_actor_balloon(0x28,0);
  x022_actor_balloon(0x2b,0);
  x022_actor_balloon(0x20,0);
  x022_actor_boing(7,1);
  x022_actor_boing(0x1f,1);
  x022_actor_boing(0x28,1);
  x022_actor_boing(0x2b,1);
  x022_actor_boing(0x20,1);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_actor_turn_toward(0x1f,7);
  x022_wait(0x14);
  x022_actor_turn_to(7,-0x8000);
  x022_actor_turn_to(0x1f,-0x8000);
  x022_actor_turn_to(0x28,-0x8000);
  x022_actor_turn_to(0x2b,-0x8000);
  x022_camera_move(0x4100000,-1,0x3f00000,1);
  x022_wait(0x14);
  (*(u16 *volatile *)0x0603CA80)[1] = 0xb800;
  x022_camera_wait();
  x002_flag_set(0x281);
  s1st_sound_cmd(0x21a);
  x022_wait(4);
  s1st_sound_cmd(0xfb);
  (*(volatile u32 *)0x06023AF4) = 0x1e;
  x022_portrait_preload(0x20);
  x022_fade_color(0,-0x22,-0x22);
  s1st_fade_wait();
  x022_say(0x20,0x80);
  x022_portrait_preload(0x3e);
  x022_wait(10);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_portrait_preload(0x3d);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_actor_run_script(0x3e,0x6063858);
  x022_actor_wait_script(0x3e);
  x022_actor_set_pos(0x3e,0x4300000,0x3100000);
  x022_wait(0x3c);
  iVar2 = x022_actor_get(0x3e);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  x022_camera_move(0x4100000,-1,0x2f00000,1);
  x022_wait(10);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x6000;
  x022_camera_wait();
  x002_flag_set(0x282);
  s1st_sound_cmd(0x21a);
  x022_wait(2);
  s1st_sound_cmd(0xfb);
  x022_fade_color(0,-0x1c,-0x1c);
  s1st_fade_wait();
  x022_wait(0x14);
  x022_camera_move(0x4100000,-1,0x2f00000,1);
  x022_camera_wait();
  x022_wait(0x1e);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_portrait_preload(0x3e);
  x022_wait(10);
  x022_actor_set_anim(0x3e,4);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_portrait_preload(0x1f);
  x022_wait(10);
  x022_say(0x1f,0x80);
  x022_actor_boing(0x3e,2);
  x022_actor_wait_script(0x3e);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_actor_turn_to(0x3e,0x2000);
  x022_wait(0x14);
  x022_actor_turn_to(0x3e,-0x2000);
  x022_wait(0x14);
  x022_actor_turn_to(0x3e,0);
  x002_flag_set(0x283);
  s1st_sound_cmd(0x21a);
  x022_wait(4);
  s1st_sound_cmd(0xfb);
  x022_wait(0x14);
  x002_flag_set(0x284);
  s1st_sound_cmd(0x21a);
  x022_wait(4);
  s1st_sound_cmd(0xfb);
  x022_portrait_preload(0x20);
  x022_fade_color(0,0,0);
  s1st_fade_wait();
  iVar2 = x022_actor_get(1);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  iVar2 = x022_actor_get(2);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  iVar2 = x022_actor_get(3);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  x022_say(0x20,0x80);
  x022_camera_move(0x4100000,-1,0x4500000,1);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x8000;
  x022_camera_wait();
  x022_wait(0x1e);
  x022_portrait_preload(3);
  iVar2 = x022_actor_get(3);
  uVar3 = *(undefined4 *)(iVar2 + 0x14);
  iVar2 = x022_actor_get(3);
  x022_camera_move((int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,-1,
                   (int)(short)((uint)uVar3 >> 0x10) << 0x10,1);
  x022_camera_wait();
  x022_actor_boing(3,1);
  x022_say(3,0x80);
  x022_actor_wait_script(3);
  x022_portrait_preload(2);
  iVar2 = x022_actor_get(2);
  uVar3 = *(undefined4 *)(iVar2 + 0x14);
  iVar2 = x022_actor_get(2);
  x022_camera_move((int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,-1,
                   (int)(short)((uint)uVar3 >> 0x10) << 0x10,1);
  x022_camera_wait();
  x022_actor_set_anim(2,4);
  x022_say(2,0x80);
  x022_actor_wait_anim_id(2,4);
  x022_portrait_preload(1);
  iVar2 = x022_actor_get(1);
  uVar3 = *(undefined4 *)(iVar2 + 0x14);
  iVar2 = x022_actor_get(1);
  x022_camera_move((int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,-1,
                   (int)(short)((uint)uVar3 >> 0x10) << 0x10,1);
  x022_camera_wait();
  x022_actor_boing(1,1);
  x022_say(1,0x80);
  x022_actor_wait_script(1);
  x022_camera_move(0x4100000,-1,0x4500000,1);
  x022_portrait_preload(0x3d);
  x022_wait(10);
  x022_actor_boing(1,2);
  x022_actor_wait_script(1);
  x022_say(0x3d,0x80);
  x022_camera_wait();
  x022_actor_set_anim(1,3);
  x022_actor_wait_anim(1);
  x022_portrait_preload(3);
  x022_wait(10);
  x022_actor_set_anim(3,4);
  x022_say(3,0x80);
  x022_actor_wait_anim_id(3,4);
  x022_portrait_preload(2);
  x022_wait(10);
  x022_actor_boing(2,1);
  x022_actor_wait_script(2);
  x022_say(2,0x80);
  x022_portrait_preload(0x1f);
  x022_wait(10);
  x022_actor_boing(0x1f,1);
  x022_say(0x1f,0x80);
  x022_actor_wait_script(0x1f);
  x022_portrait_preload(1);
  x022_wait(10);
  x022_actor_boing(1,1);
  x022_actor_wait_script(1);
  x022_actor_set_anim(1,4);
  x022_say(1,0x80);
  x022_actor_wait_anim_id(1,4);
  x022_wait(10);
  x022_actors_face_each_other(3,2);
  x022_wait(0x14);
  x022_actor_turn_to(2,0);
  x022_actor_turn_to(3,0);
  x022_wait(10);
  x022_camera_move(0x3f00000,-1,0x5b00000,1);
  x022_wait(10);
  (*(u16 *volatile *)0x0603CA80)[1] = 0xf000;
  x022_portrait_preload(0x28);
  x022_camera_wait();
  x022_actor_boing(0x28,1);
  x022_actor_wait_script(0x28);
  x022_say(0x2028,0x80);
  x022_portrait_preload(0x2b);
  x022_wait(10);
  x022_actor_boing(0x2b,1);
  x022_say(0x2b,0x80);
  x022_actor_wait_script(0x2b);
  x022_portrait_preload(0x3d);
  x022_wait(10);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_say(0x203d,0x80);
  x022_actors_face_each_other(7,0x1f);
  x022_wait(0x14);
  x022_actor_boing(7,2);
  x022_actor_boing(0x1f,2);
  x022_actor_wait_script(0x1f);
  x022_actor_turn_toward(0x1f,0x3d);
  x022_actor_turn_toward(7,0x3d);
  x022_portrait_preload(0x3d);
  x022_wait(10);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_say(0x203d,0x80);
  x022_portrait_preload(0x1f);
  x022_wait(10);
  x022_actor_set_anim(0x1f,3);
  x022_say(0x1f,0x80);
  x022_actor_wait_anim_id(0x1f,3);
  x022_actor_turn_to(7,-0x8000);
  x022_portrait_preload(0x3d);
  x022_wait(10);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_actor_turn_to(0x1f,-0x8000);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_say(0x203d,0x80);
  x022_actor_set_anim(7,3);
  x022_actor_set_anim(0x1f,3);
  x022_actor_wait_anim(0x1f);
  s1st_load_flush();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  return;
}

