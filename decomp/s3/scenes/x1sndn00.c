/* X1SNDN00.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_DEC0 ((s32 (*)())0x0600DEC0)
#define s1st_fade_white ((s32 (*)())0x06014284)
#define x005_camera_shake ((s32 (*)())0x0603CAB0)
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define f_060608B8 ((s32 (*)())FN(0x060608B8))
#define f_06060FE0 ((s32 (*)())FN(0x06060FE0))
#define f_06061310 ((s32 (*)())FN(0x06061310))
undefined4 f_0605E06C(void);
void f_0605E0E0(void);
void f_0605EDE4(int param_1,int param_2,int param_3,undefined2 param_4);
void f_0605EF14(void);
undefined4 f_0605F6EC(int param_1);
int f_0605F73C(int param_1);
void f_0605F770(void);

ORIG(0x0605E06C) undefined4 f_0605E06C(void)
{
  s1st_task_remove(FN(0x0605F9A0));
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 0) {
    f_06061310();
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 4) {
    f_0605E0E0();
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 5) {
    f_0605EF14();
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 10) {
    f_0605F770();
  }
  return 0;
}

ORIG(0x0605E0E0) void f_0605E0E0(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  x002_cutscene_begin();
  *(*(u8 *volatile *)0x060628EC) = *(*(u8 *volatile *)0x060628EC) & 0xfb;
  s1st_DEC0(0x100000);
  x002_flag_set(0x200);
  x022_load_char_sprites(0x60618ac,0x239000);
  s1st_load_wait();
  x022_actors_add(0x606181c);
  iVar2 = f_060608B8(0x4e);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = f_060608B8(0x1b);
  *(undefined1 *)(iVar2 + 0x5c) = 3;
  x022_actor_set_pos(7,0x1900000,0x5500000);
  iVar2 = x022_actor_get(7);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  x022_actor_set_pos(0x3e,0x1900000,0x7500000);
  iVar2 = x022_actor_get(0x3e);
  *(word *)(iVar2 + 8) = 0x8000;
  iVar2 = x022_actor_get(0x37);
  *(undefined1 *)(iVar2 + 0x5d) = 0x15;
  iVar2 = x022_actor_get(0x37);
  *(dword *)(iVar2 + 0x50) = 0x80000;
  iVar2 = x022_actor_get(0x37);
  *(dword *)(iVar2 + 0x48) = 0x100000;
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x6fae;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  x022_camera_move(0x1990000,-1,0x5dd0000,0);
  (*(volatile u32 *)0x06023AF4) = 0x5a;
  x022_fade_color(-0x40,-0x40,-0x40);
  s1st_fade_wait();
  x022_portrait_preload(0x20);
  x022_wait(0x1e);
  iVar2 = x022_actor_get(7);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  x022_actor_set_speed(7,0x30000,0x10000);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x1900000,0x5b00000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  x022_wait(0xf);
  x022_actor_set_speed(0x3d,0x30000,0x10000);
  x022_actor_set_speed(0x1f,0x20000,0x10000);
  x022_actor_set_speed(0x28,0x30000,0x10000);
  x022_actor_set_speed(0x2b,0x30000,0x10000);
  x022_actor_set_speed(0x37,0x30000,0x10000);
  x022_actor_set_speed(0x20,0x30000,0x10000);
  iVar2 = x022_actor_get(7);
  if (iVar2 != 0) {
    x022_actor_set_pos(0x3d,*(int *)(iVar2 + 0xc),*(int *)(iVar2 + 0x14));
  }
  iVar2 = x022_actor_get(7);
  if (iVar2 != 0) {
    x022_actor_set_pos(0x1f,*(int *)(iVar2 + 0xc),*(int *)(iVar2 + 0x14));
  }
  iVar2 = x022_actor_get(7);
  if (iVar2 != 0) {
    x022_actor_set_pos(0x28,*(int *)(iVar2 + 0xc),*(int *)(iVar2 + 0x14));
  }
  iVar2 = x022_actor_get(7);
  if (iVar2 != 0) {
    x022_actor_set_pos(0x2b,*(int *)(iVar2 + 0xc),*(int *)(iVar2 + 0x14));
  }
  iVar2 = x022_actor_get(7);
  if (iVar2 != 0) {
    x022_actor_set_pos(0x37,*(int *)(iVar2 + 0xc),*(int *)(iVar2 + 0x14));
  }
  iVar2 = x022_actor_get(7);
  if (iVar2 != 0) {
    x022_actor_set_pos(0x20,*(int *)(iVar2 + 0xc),*(int *)(iVar2 + 0x14));
  }
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x1b00000,0x5b00000);
  x022_actor_set_anim(0x1f,2);
  x022_actor_walk_to(0x1f,0x1700000,0x5b00000);
  x022_actor_set_anim(0x28,2);
  x022_actor_walk_to(0x28,0x1600000,0x5900000);
  x022_actor_set_anim(0x2b,2);
  x022_actor_walk_to(0x2b,0x1a00000,0x5900000);
  x022_actor_set_anim(0x37,2);
  x022_actor_walk_to(0x37,0x1800000,0x5900000);
  x022_actor_set_anim(0x20,2);
  x022_actor_walk_to(0x20,0x1c00000,0x5900000);
  x022_actor_wait_move(0x20);
  x022_actor_set_anim(0x20,1);
  x022_actor_set_anim(0x3d,1);
  x022_actor_set_anim(0x1f,1);
  x022_actor_set_anim(0x37,1);
  x022_actor_set_anim(0x28,1);
  x022_actor_set_anim(0x2b,1);
  x022_actor_run_script_arg(0x3d,0,0x6061f00);
  x022_actor_run_script_arg(0x1f,0,0x6061f00);
  x022_actor_run_script_arg(0x28,0,0x6061f00);
  x022_actor_run_script_arg(0x2b,0,0x6061f00);
  x022_actor_run_script_arg(0x37,0,0x6061f00);
  x022_actor_run_script_arg(0x20,0,0x6061f00);
  x022_wait(0x28);
  x022_actor_boing(0x20,2);
  x022_actor_wait_script(0x20);
  (*(volatile u32 *)0x06023B04) = 0x985;
  x022_say(0x20,0x80);
  x022_portrait_preload(0x2b);
  x022_wait(0x14);
  x022_actor_boing(0x2b,2);
  x022_actor_wait_script(0x2b);
  x022_say(0x2b,0x80);
  x022_portrait_preload(0x28);
  x022_wait(10);
  x022_actor_boing(0x28,1);
  x022_actor_wait_script(0x28);
  x022_actor_turn_toward(0x28,7);
  x022_actor_set_anim(0x28,4);
  x022_say(0x28,0x80);
  x022_portrait_preload(0x37);
  x022_wait(0xf);
  x022_actor_boing(0x37,2);
  x022_actor_wait_script(0x37);
  x022_actor_turn_toward(0x37,7);
  x022_actor_set_anim(0x37,4);
  x022_say(0x37,0x80);
  x022_actor_set_anim(0x37,2);
  x022_actor_walk_to(0x37,0x1800000,0x5f00000);
  x022_actor_wait_move(0x37);
  x022_actor_set_anim(0x37,1);
  x022_say_face(0x3e,0x80,-1);
  x022_portrait_preload(0x20);
  x022_wait(10);
  x022_actor_boing(0x37,2);
  x022_actor_wait_script(0x37);
  x022_wait(0x14);
  s1st_sound_cmd(0x222);
  iVar2 = f_060608B8(0x1b);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = f_060608B8(0x4e);
  *(undefined1 *)(iVar2 + 0x5c) = 3;
  x022_wait(10);
  x022_actor_balloon(0x3d,0);
  x022_actor_balloon(0x1f,0);
  x022_actor_balloon(0x28,0);
  x022_actor_balloon(0x2b,0);
  x022_actor_balloon(0x37,0);
  x022_actor_balloon(0x20,0);
  x022_wait(0xf);
  x022_actor_run_script_arg(0x3d,-0x8000,0x6061f00);
  x022_actor_run_script_arg(0x1f,-0x8000,0x6061f00);
  x022_actor_run_script_arg(0x28,-0x8000,0x6061f00);
  x022_actor_run_script_arg(0x2b,-0x8000,0x6061f00);
  x022_actor_run_script_arg(0x37,-0x8000,0x6061f00);
  x022_actor_run_script_arg(0x20,-0x8000,0x6061f00);
  x022_wait(0x1e);
  x022_say(0x20,0x80);
  x022_wait(0x1e);
  x022_say_face(0x3e,0x80,-1);
  (*(volatile u32 *)0x06023AF4) = 0x1e;
  x022_fade_color(0,-0x30,-0x30);
  s1st_fade_wait();
  x022_fade_color(0,0,0);
  s1st_fade_wait();
  x022_actor_run_script(0x3d,0x6061be0);
  x022_actor_run_script(0x1f,0x6061be0);
  x022_actor_run_script(0x28,0x6061be0);
  x022_actor_run_script(0x2b,0x6061be0);
  x022_actor_run_script(0x37,0x6061be0);
  x022_actor_run_script(0x20,0x6061be0);
  x022_wait(0x14);
  x022_actor_run_script_arg(0x3d,0,0x6061f00);
  x022_actor_run_script_arg(0x1f,0,0x6061f00);
  x022_actor_run_script_arg(0x28,0,0x6061f00);
  x022_actor_run_script_arg(0x2b,0,0x6061f00);
  x022_actor_run_script_arg(0x37,0,0x6061f00);
  x022_actor_run_script_arg(0x20,0,0x6061f00);
  x022_wait(0x14);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x71c;
  x022_camera_move(0x1900000,-1,0x7500000,1);
  x022_camera_wait();
  x022_actor_run_script(0x3d,0x6061be0);
  x022_actor_run_script(0x1f,0x6061be0);
  x022_actor_run_script(0x28,0x6061be0);
  x022_actor_run_script(0x2b,0x6061be0);
  x022_actor_run_script(0x37,0x6061be0);
  x022_actor_run_script(0x20,0x6061be0);
  x022_wait(0x1e);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_wait(10);
  x022_say(0x3e,0x80);
  x022_wait(10);
  x022_say(0x1f,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x3e,4);
  x022_say(0x3e,0x80);
  x022_wait(0xf);
  x022_say(0x3d,0x80);
  x022_wait(0x1e);
  x022_actor_set_anim(0x3e,3);
  x022_say(0x3e,0x80);
  x022_wait(0xf);
  x022_actor_boing(0x3e,2);
  x022_actor_wait_script(0x3e);
  x022_wait(0x14);
  x022_say(0x3e,0x80);
  x022_wait(10);
  x022_actor_set_pos(0x37,0x1800000,0x5900000);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x6fae;
  x022_camera_move(0x1990000,-1,0x5dd0000,1);
  x022_camera_wait();
  x022_wait(0x1e);
  x022_actor_set_anim(0x1f,3);
  x022_actor_wait_anim(0x1f);
  x022_wait(0x14);
  x022_actor_set_anim(0x1f,2);
  x022_actor_walk_to(0x1f,0x1700000,0x5d00000);
  x022_actor_wait_move(0x1f);
  x022_actor_set_anim(0x1f,1);
  x022_actor_set_speed(7,0x60000,0x30000);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x1900000,0x5d00000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  x022_actor_turn_toward(7,0x1f);
  x022_actor_set_anim(7,4);
  x022_actor_wait_anim(7);
  x022_say_face(0x3e,0x80,-1);
  x022_actor_boing(7,2);
  x022_actor_wait_script(7);
  x022_wait(0xf);
  x022_actor_turn_toward(7,0x3e);
  x022_wait(0x14);
  x022_actor_turn_toward(7,0x1f);
  x022_wait(0x14);
  x022_actor_turn_toward(0x1f,7);
  x022_wait(10);
  x022_actor_set_anim(0x1f,3);
  x022_actor_wait_anim(0x1f);
  x022_wait(0x14);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_wait(0x14);
  x022_actor_set_speed(7,0x30000,0x10000);
  x022_actor_turn_to(7,0);
  iVar2 = x022_actor_get(7);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x1900000,0x5b00000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  x022_wait(1);
  iVar2 = x022_actor_get(7);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  x022_wait(0xf);
  x022_actor_set_speed(0x1f,0x20000,0x10000);
  x022_actor_turn_to(0x1f,0);
  x022_wait(0x14);
  x022_actor_set_anim(0x1f,2);
  x022_actor_walk_to(0x1f,0x1700000,0x6100000);
  x022_actor_wait_move(0x1f);
  x022_actor_set_anim(0x1f,1);
  x022_wait(0x1e);
  x022_say_face(0x3e,0x80,-1);
  x022_wait(10);
  x022_actor_set_anim(0x1f,3);
  x022_actor_wait_anim(0x1f);
  x022_wait(0xf);
  x022_actor_set_anim(0x1f,2);
  x022_actor_walk_to(0x1f,0x1900000,0x6300000);
  x022_actor_wait_move(0x1f);
  x022_actor_set_anim(0x1f,1);
  x022_actor_boing(0x1f,2);
  x022_actor_wait_script(0x1f);
  x022_wait(10);
  x022_actor_turn_to(0x1f,-0x8000);
  x022_wait(0x14);
  x022_say_face(0x3e,0x80,-1);
  x022_actor_boing(0x1f,2);
  x022_actor_wait_script(0x1f);
  x022_wait(0x14);
  x022_actor_turn_to(0x1f,0);
  x022_wait(0x28);
  x022_actor_set_anim(0x1f,2);
  x022_actor_walk_to(0x1f,0x1900000,0x6700000);
  x022_actor_wait_move(0x1f);
  x022_actor_set_anim(0x1f,1);
  x022_wait(0x14);
  x022_actor_set_anim(0x1f,3);
  x022_actor_wait_anim(0x1f);
  x022_wait(0x28);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x71c;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  x022_camera_move(0x1900000,-1,0x7500000,0);
  x022_wait(0x1e);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_wait(0xf);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_wait(0x14);
  s1st_sound_cmd(0x21f);
  x005_camera_shake(0x10000,1);
  x022_wait(0x14);
  x022_tint_begin();
  (*(u16 *volatile *)0x0603CA80)[1] = 0xfb06;
  x022_camera_move(0x1500000,-1,0x7500000,1);
  x022_camera_wait();
  x022_wait(0x1e);
  f_0605EDE4(0x3f,0x150,0x750,0xffff8000);
  x022_wait(0x28);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x1332;
  x022_camera_move(0x1d00000,-1,0x7500000,1);
  x022_camera_wait();
  x022_wait(0x1e);
  f_0605EDE4(0x40,0x1d0,0x750,0xffff8000);
  x022_wait(0x28);
  (*(u16 *volatile *)0x0603CA80)[1] = 0xa5b6;
  x022_camera_move(0xb00000,-1,0x6300000,1);
  x022_camera_wait();
  x022_wait(0x1e);
  f_0605EDE4(0x41,0xb0,0x630,0x4000);
  x022_wait(0x28);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x493a;
  x022_camera_move(0x2700000,-1,0x6300000,1);
  x022_camera_wait();
  x022_wait(0x1e);
  f_0605EDE4(0x42,0x270,0x630,0xffffc000);
  x022_wait(0x14);
  s1st_sound_cmd(0x220);
  x005_camera_shake(0,1);
  x022_wait(0x28);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x71c;
  x022_camera_move(0x1900000,-1,0x7500000,1);
  x022_camera_wait();
  x022_wait(0x1e);
  x022_say(0x3e,0x80);
  x022_wait(0x14);
  x022_actor_set_anim(0x3e,3);
  x022_say(0x3e,0x80);
  x022_wait(0x14);
  x022_actor_set_anim(0x3e,4);
  x022_say(0x3e,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x3e,1);
  x022_actor_wait_script(0x3e);
  x022_wait(10);
  x022_say(0x3e,0x80);
  x022_wait(0x14);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x3b65;
  x022_camera_move(0x1900000,-1,0x6700000,1);
  x022_camera_wait();
  x022_wait(0x1e);
  x022_actor_boing(0x1f,2);
  x022_actor_wait_script(0x1f);
  x022_wait(0x14);
  x022_actor_set_anim(0x1f,3);
  x022_actor_wait_anim(0x1f);
  x022_wait(0x14);
  x022_actor_turn_to(0x1f,-0x8000);
  x022_say(0x1f,0x80);
  x022_portrait_preload(0x3d);
  x022_wait(10);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x6fae;
  x022_camera_move(0x1990000,-1,0x5dd0000,1);
  x022_camera_wait();
  x022_wait(0x1e);
  x022_actor_boing(0x3d,2);
  x022_actor_wait_script(0x3d);
  x022_wait(0xf);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x3d,4);
  x022_say(0x3d,0x80);
  x022_portrait_preload(7);
  x022_wait(10);
  x022_actor_boing(7,2);
  x022_actor_wait_script(7);
  x022_wait(10);
  x022_actor_turn_toward(7,0x3d);
  x022_say(7,0x80);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_actor_wait_script(0x3d);
  x022_wait(10);
  x022_actor_turn_toward(0x3d,7);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(0xf);
  x022_actor_set_anim(0x3d,3);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_wait(0x14);
  x022_actor_turn_to(7,0);
  x022_actor_turn_to(0x3d,0);
  x022_wait(0x14);
  x022_say(0x3d,0x80);
  x022_wait(0x1e);
  (*(volatile u32 *)0x06023AF4) = 0x3c;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0x3c);
  s1st_fade_wait();
  x002_flag_set(0xc1c);
  x022_tint_end();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 4;
  x002_cutscene_end();
  return;
}

ORIG(0x0605EDE4) void f_0605EDE4(int param_1,int param_2,int param_3,undefined2 param_4)
{
  int iVar1;
  uint uVar2;
  uint uVar3;
  
  x022_actor_tint(param_1,0,0,0,0,0);
  x022_actor_tint(param_1,1,0x6bff,0x6bff,0x6bff,0x6bff);
  iVar1 = x022_actor_get(param_1);
  *(undefined2 *)(iVar1 + 8) = param_4;
  iVar1 = x022_actor_get(param_1);
  *(undefined4 *)(iVar1 + 0x1c) = 0;
  iVar1 = x022_actor_get(param_1);
  *(undefined4 *)(iVar1 + 0x20) = 0;
  iVar1 = x022_actor_get(param_1);
  *(undefined4 *)(iVar1 + 0x24) = 0;
  iVar1 = x022_actor_get(param_1);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  x022_actor_set_pos(param_1,param_2 << 0x10,param_3 << 0x10);
  iVar1 = x022_actor_get(param_1);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  uVar3 = 0x1f;
  s1st_sound_cmd(0x21d);
  x022_actor_run_script(param_1,0x60618c4);
  x022_actor_wait_script(param_1);
  do {
    uVar2 = (uVar3 & 0x1f) << 5 | 0x6800 | uVar3 & 0x1f;
    x022_actor_tint(param_1,1,uVar2,uVar2,uVar2,uVar2);
    s1st_wait_frames(1);
    uVar3 = uVar3 - 1;
  } while (0x19 < (int)uVar3);
  uVar3 = 0x19;
  do {
    uVar2 = uVar3 & 0x1f;
    uVar2 = uVar2 << 10 | uVar2 << 5 | uVar2;
    x022_actor_tint(param_1,1,uVar2,uVar2,uVar2,uVar2);
    s1st_wait_frames(1);
    uVar3 = uVar3 - 1;
  } while (0xf < (int)uVar3);
  return;
}

ORIG(0x0605EF14) void f_0605EF14(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  x002_cutscene_begin();
  x002_flag_clear(0x200);
  x022_load_char_sprites(0x60619e8,0x239000);
  s1st_load_wait();
  x022_actors_add(0x6061958);
  x022_actor_set_pos(7,0x1b00000,0x1700000);
  iVar2 = x022_actor_get(7);
  *(undefined2 *)(iVar2 + 8) = 0;
  x022_actor_set_pos(0x3d,0x1d00000,0x1700000);
  iVar2 = x022_actor_get(0x3d);
  *(word *)(iVar2 + 8) = 0xf000;
  x022_actor_set_pos(0x3e,0x1b00000,0x2300000);
  iVar2 = x022_actor_get(0x3e);
  *(word *)(iVar2 + 8) = 0x8000;
  iVar2 = x022_actor_get(0x37);
  *(undefined1 *)(iVar2 + 0x5d) = 0x15;
  iVar2 = x022_actor_get(0x37);
  *(dword *)(iVar2 + 0x50) = 0x80000;
  iVar2 = x022_actor_get(0x37);
  *(dword *)(iVar2 + 0x48) = 0x100000;
  x022_actor_run_script(0x20,0x60616a8);
  x022_wait(7);
  x022_actor_run_script(0x28,0x60616a8);
  x022_wait(5);
  x022_actor_run_script(0x2b,0x60616a8);
  x022_wait(3);
  x022_actor_run_script(0x37,0x60616a8);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0xf8e4;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  x022_camera_move(0x1b00000,-1,0x1d00000,0);
  iVar2 = 0;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  do {
    (*(u16 *volatile *)0x0603CA80)[1] = (*(u16 *volatile *)0x0603CA80)[1] + -0x40;
    s1st_wait_frames(1);
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0x400);
  (*(volatile u32 *)0x06023B04) = 0x9a4;
  (*(u16 *volatile *)0x0603CA80)[10] = 0x800;
  x022_camera_set_speed(0x40000,0x20000);
  (*(u16 *volatile *)0x0603CA80)[1] = 0xdc74;
  x022_camera_move(0x1b00000,-1,0x15a0000,1);
  x022_camera_wait();
  x022_wait(0x1e);
  x022_actor_boing(0x28,3);
  x022_actor_wait_script(0x28);
  x022_say(0x28,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x2b,4);
  x022_actor_wait_anim(0x2b);
  x022_say(0x2b,0x80);
  x022_wait(0x28);
  x022_say(0x3e,0x80);
  x022_actor_run_script(0x20,0x6061be0);
  x022_actor_run_script(0x2b,0x6061be0);
  x022_actor_run_script(0x28,0x6061be0);
  x022_actor_run_script(0x37,0x6061be0);
  x022_wait(10);
  x022_actor_run_script_tgt(0x20,0x1003e,0x6061eec);
  x022_actor_run_script_tgt(0x2b,0x1003e,0x6061eec);
  x022_actor_run_script_tgt(0x28,0x1003e,0x6061eec);
  x022_actor_run_script_tgt(0x37,0x1003e,0x6061eec);
  x022_wait(0x14);
  (*(u16 *volatile *)0x0603CA80)[1] = 0xefa6;
  x022_camera_move(0x1b00000,-1,0x1d00000,1);
  x022_camera_wait();
  x022_actor_run_script(0x20,0x6061be0);
  x022_actor_run_script(0x2b,0x6061be0);
  x022_actor_run_script(0x28,0x6061be0);
  x022_actor_run_script(0x37,0x6061be0);
  x022_wait(0x1e);
  x022_actor_boing(0x1f,2);
  x022_actor_wait_script(0x1f);
  x022_wait(0xf);
  x022_say(0x1f,0x80);
  x022_wait(0xf);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_wait(0xf);
  x022_say(0x3e,0x80);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_actor_wait_script(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_set_anim(0x3e,4);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_wait(10);
  x022_actor_boing(0x1f,2);
  x022_actor_wait_script(0x1f);
  x022_wait(10);
  x022_say(0x1f,0x80);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_wait(0x14);
  x022_actor_boing(7,2);
  x022_actor_wait_script(7);
  x022_wait(0xf);
  x022_say(7,0x80);
  x022_wait(0xf);
  x022_actor_boing(0x3e,1);
  x022_actor_wait_script(0x3e);
  x022_wait(0x14);
  x022_say(0x3e,0x80);
  x022_wait(0xf);
  x022_actor_set_anim(0x3e,3);
  x022_say(0x3e,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x3d,4);
  x022_say(0x3d,0x80);
  x022_wait(0x14);
  x022_actor_set_anim(0x3e,4);
  x022_actor_wait_anim(0x3e);
  x022_wait(0xf);
  x022_say(0x3e,0x80);
  x022_wait(10);
  x022_actor_boing(0x1f,3);
  x022_actor_wait_script(0x1f);
  x022_wait(10);
  x022_say(0x1f,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x3e,4);
  x022_actor_wait_anim(0x3e);
  x022_wait(0x14);
  x022_say(0x3e,0x80);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_actor_wait_script(0x3d);
  x022_wait(10);
  x022_actor_set_anim(0x3d,4);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_boing(0x3e,1);
  x022_actor_wait_script(0x3e);
  x022_wait(10);
  x022_actor_set_anim(0x3e,4);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_wait(10);
  x022_actors_face_each_other(7,0x1f);
  x022_wait(0x14);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_wait(10);
  x022_say(0x3e,0x80);
  x022_actor_turn_to(0x1f,0);
  (*(u16 *volatile *)0x0603CA80)[1] = 0xf778;
  x022_camera_move(0x1b00000,-1,0x2b00000,1);
  x022_actor_set_speed(0x3e,0x40000,0x20000);
  x022_actor_set_anim(0x3e,2);
  x022_actor_walk_to(0x3e,0x1b00000,0x2b00000);
  x022_actor_wait_move(0x3e);
  x022_actor_set_anim(0x3e,1);
  x022_wait(10);
  x022_actor_turn_to(0x3e,-0x8000);
  x022_wait(0x14);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_wait(10);
  x022_say(0x3e,0x80);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_boing(0x3e,1);
  x022_actor_wait_script(0x3e);
  x022_wait(10);
  x022_say(0x3e,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x3e,4);
  x022_actor_wait_anim(0x3e);
  x022_wait(10);
  x022_say(0x3e,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x3e,3);
  x022_say(0x3e,0x80);
  x022_say(0x3d,0x80);
  x022_say(0x1f,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x3e,5);
  x022_wait(0x14);
  (*(u16 *volatile *)0x0603CA80)[1] = 0xefa6;
  x022_camera_move(0x1b00000,-1,0x1d00000,1);
  x022_camera_wait();
  x022_wait(0x1e);
  s1st_sound_cmd(0x25c);
  s1st_task_add(FN(0x0605F5D8),0x100);
  s1st_wait_frames(0x14);
  x022_actor_sprite_mode(0x1f,1);
  x022_wait(0xa0);
  x022_say(0x3e,0x80);
  x022_wait(0x1e);
  x022_say(0x1f,0x80);
  x022_wait(10);
  x022_say(0x3e,0x80);
  x002_prefetch_exit(5);
  x022_wait(0x14);
  s1st_fade_white((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  s1st_task_remove(FN(0x0605F5D8));
  x002_flag_set(0x100);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 5;
  x002_cutscene_end();
  return;
}

ORIG(0x0605F6EC) undefined4 f_0605F6EC(int param_1)
{
  x005_obj_move_to(param_1,0x1b00000,0xffec0000,0x1d00000);
  return 0;
}

ORIG(0x0605F73C) int f_0605F73C(int param_1)
{
  short sVar1;
  short *psVar2;
  
  psVar2 = (short *)(param_1 + 0x68);
  sVar1 = *psVar2;
  *psVar2 = sVar1 + 1;
  if ((short)(sVar1 + 1) == 1) {
    *(undefined4 *)(param_1 + 0x1c) = 0x6000;
    *(undefined4 *)(param_1 + 0x20) = 0x6000;
    *(undefined4 *)(param_1 + 0x24) = 0x6000;
  }
  if (*psVar2 == 3) {
    *(undefined4 *)(param_1 + 0x1c) = 0x4000;
    *(undefined4 *)(param_1 + 0x20) = 0x4000;
    *(undefined4 *)(param_1 + 0x24) = 0x4000;
    *psVar2 = 0;
    return 3;
  }
  return (int)*psVar2;
}

ORIG(0x0605F770) void f_0605F770(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  *(*(u8 *volatile *)0x060628EC) = *(*(u8 *volatile *)0x060628EC) & 0xfb;
  s1st_DEC0(0x100000);
  x002_flag_set(0x200);
  x022_load_char_sprites(0x6061a74,0x239000);
  s1st_load_wait();
  x022_actors_add(0x6061a44);
  iVar1 = f_060608B8(0x1b);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = f_060608B8(0x4e);
  *(undefined1 *)(iVar1 + 0x5c) = 3;
  x022_actor_set_pos(0x3f,0x1900000,0x6900000);
  iVar1 = x022_actor_get(0x3f);
  *(word *)(iVar1 + 8) = 0x8000;
  x022_actor_set_pos(0x40,0x1b00000,0x6700000);
  iVar1 = x022_actor_get(0x40);
  *(word *)(iVar1 + 8) = 0xc000;
  x022_actor_set_pos(0x41,0x1900000,0x6500000);
  iVar1 = x022_actor_get(0x41);
  *(undefined2 *)(iVar1 + 8) = 0;
  x022_actor_set_pos(0x42,0x1700000,0x6700000);
  iVar1 = x022_actor_get(0x42);
  *(word *)(iVar1 + 8) = 0x4000;
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x71c;
  x022_camera_move(0x1900000,-1,0x6700000,0);
  s1st_wait_frames(1);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(0x1e);
  s1st_sound_cmd(0x21d);
  x022_actor_set_anim(0x3f,3);
  x022_actor_set_anim(0x40,3);
  x022_actor_set_anim(0x41,3);
  x022_actor_set_anim(0x42,3);
  x022_actor_run_script(0x3f,0x6061a7c);
  x022_actor_run_script(0x40,0x6061a7c);
  x022_actor_run_script(0x41,0x6061a7c);
  x022_actor_run_script(0x42,0x6061a7c);
  x022_actor_wait_script(0x42);
  x002_prefetch_exit(10);
  x022_wait(0x28);
  s1st_sound_cmd(0x215);
  f_06060FE0(0x1900000,0,0x6700000,0x300000,0x140000,0x5b);
  s1st_wait_frames(10);
  x002_flag_set(0x100);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 10;
  x002_cutscene_end();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605F5D8(void);

ORIG(0x0605F5D8) void f_0605F5D8(void)
{
  int iVar1;
  int iVar2;
  uint uVar3;
  int iVar5;
  char cVar6;
  
  cVar6 = '\0';
  do {
    iVar1 = s1st_rand16();
    {
      register s32 r4 __asm__("r4");
      r4 = (iVar1 < 0) ? iVar1 + 0xff : iVar1;
      __asm__ volatile("jsr @%1\n\tnop" : "+r"(r4) : "r"(0x06020DFC) : "pr", "t");
      iVar2 = iVar1 + r4 * -0x100;
    }
    uVar3 = s1st_rand16();
    iVar1 = s1st_rand16();
    {
      register s32 r4 __asm__("r4");
      r4 = (iVar1 < 0) ? iVar1 + 0xff : iVar1;
      __asm__ volatile("jsr @%1\n\tnop" : "+r"(r4) : "r"(0x06020DFC) : "pr", "t");
      iVar5 = iVar1 + r4 * -0x100;
    }
    iVar1 = x005_obj_create(0x1192,(iVar5 + 0x130) * 0x10000,
                            (uVar3 + ((int)uVar3 / 0xc0 + ((int)uVar3 >> 0x1f) +
                                     (uint)((uVar3 & 0x80000000) != 0)) * -0xc0 + -0x60) * 0x10000,
                            (iVar2 + 0x150) * 0x10000);
    if (iVar1 != 0) {
      *(undefined1 *)(iVar1 + 0x5d) = 0;
      *(undefined1 *)(iVar1 + 0x61) = 0;
      *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
      *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
      *(dword *)(iVar1 + 0x34) = 0x80000;
      *(dword *)(iVar1 + 0x38) = 0x10000;
      *(undefined2 *)(iVar1 + 0x68) = 0;
      *(dword *)(iVar1 + 0x70) = FN(0x0605F73C);
      x005_obj_set_script(iVar1,0x6061a00);
    }
    cVar6 = cVar6 + '\x01';
  } while (cVar6 < '\x02');
  return;
}

