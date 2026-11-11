/* X1KANPO.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_cos ((s32 (*)())FN1ST(0x060057E0))
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define x022_caminfo_track_off ((s32 (*)())0x0607030C)
#define f_0606018C ((s32 (*)())FN(0x0606018C))
#define f_060608B4 ((s32 (*)())FN(0x060608B4))
#define f_060622F4 ((s32 (*)())FN(0x060622F4))
undefined4 f_0605E06C(void);
void f_0605E0B8(void);
void f_0605EB6C(void);
void f_0605EC20(void);
void f_0605ED64(void);
void f_0605EEC4(void);
void f_0605EF84(void);
void f_0605EFEC(void);

ORIG(0x0605E06C) undefined4 f_0605E06C(void)
{
  short sVar1;
  code *pcVar2;
  
  sVar1 = *(short *)((*(volatile u32 *)0x0602A054) + 0x12);
  if (sVar1 == 0) {
    pcVar2 = (code *)FN(0x060609EC);
  }
  else if (sVar1 == 1) {
    pcVar2 = (code *)FN(0x0605E0B8);
  }
  else if (sVar1 == 0xe) {
    pcVar2 = (code *)FN(0x0605EFEC);
  }
  else {
    if (sVar1 != 0xf) {
      return 0;
    }
    pcVar2 = (code *)FN(0x0605EEC4);
  }
  (*pcVar2)();
  return 0;
}

ORIG(0x0605E0B8) void f_0605E0B8(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  x002_cutscene_begin();
  x022_load_char_sprites(0x6062610,0x23f000);
  s1st_load_wait();
  x022_actors_add(0x6062580);
  x022_actor_set_speed(7,0x40000,0x20000);
  x022_actor_set_speed(0x3d,0x40000,0x20000);
  x022_actor_set_speed(0x28,0x40000,0x20000);
  x022_actor_set_speed(0x2b,0x40000,0x20000);
  x022_actor_set_speed(0x1f,0x30000,0x10000);
  x022_actor_set_speed(0x20,0x40000,0x20000);
  x022_actor_set_pos(0x3d,0x3f00000,0x1c00000);
  iVar2 = x022_actor_get(0x3d);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x022_actor_get(0x1f);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x022_actor_get(0x20);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x022_actor_get(0x28);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x022_actor_get(0x2b);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  f_0605EB6C();
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x73d2;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  x022_camera_move(0x3ec0000,0xfffa0000,0x19a0000,0);
  iVar2 = x022_actor_get(7);
  *(undefined1 *)(iVar2 + 0x5d) = 1;
  x022_actor_set_pos(7,0x3f00000,0x800000);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x3f00000,0x940000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  (*(volatile u32 *)0x06023B04) = 0x9ea;
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x3f00000,0x1c00000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  x022_wait(0xf);
  iVar2 = x022_actor_get(0x3d);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  iVar2 = x022_actor_get(0x1f);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  iVar2 = x022_actor_get(0x20);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  iVar2 = x022_actor_get(0x28);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  iVar2 = x022_actor_get(0x2b);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  x022_actor_set_anim(0x1f,2);
  x022_actor_walk_to(0x1f,0x3d00000,0x1b00000);
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x4100000,0x1b00000);
  x022_actor_set_anim(0x28,2);
  x022_actor_walk_to(0x28,0x3d00000,0x1900000);
  x022_actor_set_anim(0x20,2);
  x022_actor_walk_to(0x20,0x4100000,0x1900000);
  x022_actor_set_anim(0x2b,2);
  x022_actor_walk_to(0x2b,0x3f00000,0x1800000);
  x022_actor_wait_move(0x2b);
  x022_actor_set_anim(0x2b,1);
  x022_actor_set_anim(0x1f,1);
  x022_actor_set_anim(0x3d,1);
  x022_actor_set_anim(0x28,1);
  x022_actor_set_anim(0x20,1);
  x022_actor_set_anim(0x2b,1);
  x022_wait(10);
  x022_actor_run_script_arg(0x1f,0,0x6062d7c);
  x022_actor_run_script_arg(0x3d,0,0x6062d7c);
  x022_actor_run_script_arg(0x28,0,0x6062d7c);
  x022_actor_run_script_arg(0x20,0,0x6062d7c);
  x022_actor_run_script_arg(0x2b,0,0x6062d7c);
  x022_wait(0x28);
  x022_actor_run_script(0x1f,0x6062a5c);
  x022_actor_run_script(0x3d,0x6062a5c);
  x022_actor_run_script(0x28,0x6062a5c);
  x022_actor_run_script(0x20,0x6062a5c);
  x022_actor_run_script(0x2b,0x6062a5c);
  x022_actor_boing(0x20,2);
  x022_actor_wait_script(0x20);
  x022_say(0x20,0x80);
  x022_wait(10);
  x022_actor_boing(0x28,1);
  x022_actor_wait_script(0x28);
  x022_actor_turn_toward(0x28,0x2b);
  x022_say(0x28,0x80);
  x022_wait(0xf);
  x022_actor_boing(0x2b,1);
  x022_actor_wait_script(0x2b);
  x022_wait(0xf);
  x022_say(0x2b,0x80);
  x022_wait(10);
  x022_actors_face_each_other(7,0x1f);
  x022_actors_face_each_other(0x28,0x2b);
  (*(volatile u32 *)0x0606398C) = x022_actor_get(0x3e);
  (*(volatile u32 *)0x06063990) = x022_actor_get(0x3f);
  *(undefined1 *)((*(volatile u32 *)0x0606398C) + 0x5d) = 0;
  *(undefined1 *)((*(volatile u32 *)0x06063990) + 0x5d) = 0;
  x022_camrig_start();
  x022_camrig_bind((*(volatile u32 *)0x0606398C),(*(volatile u32 *)0x06063990),0);
  x022_camrig_hold();
  x022_wait(0x1e);
  s1st_sound_cmd(0x41);
  x022_wait(10);
  x022_say_face(-1,0x80,0xbe);
  x022_wait(10);
  x022_actor_balloon(0x3d,0);
  x022_actor_balloon(7,0);
  x022_actor_balloon(0x1f,0);
  x022_actor_balloon(0x28,0);
  x022_actor_balloon(0x2b,0);
  x022_actor_balloon(0x20,0);
  x022_actor_boing(0x3d,1);
  x022_actor_boing(7,1);
  x022_actor_boing(0x1f,1);
  x022_actor_boing(0x28,1);
  x022_actor_boing(0x2b,1);
  x022_actor_boing(0x20,1);
  x022_wait(0x14);
  x022_actor_run_script(0x3d,0x606242c);
  x022_actor_run_script(0x20,0x606242c);
  x022_actor_run_script(0x1f,0x606242c);
  x022_actor_run_script(0x2b,0x606242c);
  x022_actor_run_script(0x28,0x606242c);
  x022_actor_run_script(7,0x606242c);
  x022_wait(0x19);
  x022_say(0x3d,0x80);
  x022_wait(0xf);
  x022_caminfo_track_off();
  x022_obj_move_frames((*(volatile u32 *)0x0606398C),0x3f00000,0xff910000,0x2340000,0x28);
  x022_obj_move_frames((*(volatile u32 *)0x06063990),0x3f00000,0xffa20000,0x5120000,0x28);
  x022_obj_wait_move((*(volatile u32 *)0x06063990));
  x022_wait(0x1e);
  x022_actor_run_script(0x3d,0x6062a5c);
  x022_actor_run_script(0x20,0x6062a5c);
  x022_actor_run_script(0x1f,0x6062a5c);
  x022_actor_run_script(0x2b,0x6062a5c);
  x022_actor_run_script(0x28,0x6062a5c);
  x022_actor_run_script(7,0x6062a5c);
  x022_say_face(-1,0x80,0xbb);
  x022_wait(0x14);
  x022_actor_run_script_arg(0x3d,0,0x6062d7c);
  x022_actor_run_script_arg(0x20,0,0x6062d7c);
  x022_actor_run_script_arg(0x1f,0,0x6062d7c);
  x022_actor_run_script_arg(0x2b,0,0x6062d7c);
  x022_actor_run_script_arg(0x28,0,0x6062d7c);
  x022_actor_run_script_arg(7,0,0x6062d7c);
  x022_say(0x3d,0x80);
  s1st_sound_cmd(0x284);
  x022_wait(0x50);
  x022_actor_run_script(0x3d,0x6062a5c);
  x022_actor_run_script(0x20,0x6062a5c);
  x022_actor_run_script(0x1f,0x6062a5c);
  x022_actor_run_script(0x2b,0x6062a5c);
  x022_actor_run_script(0x28,0x6062a5c);
  x022_actor_run_script(7,0x6062a5c);
  x022_say(0x1f,0x80);
  s1st_task_add(FN(0x0605EC20),0x100);
  f_0605ED64();
  x022_wait(0x1e);
  s1st_sound_cmd(0x22d);
  x022_actor_run_script(0x40,0x6062628);
  x022_actor_wait_script(0x40);
  s1st_wait_frames(5);
  s1st_sound_cmd(0x22d);
  x022_actor_run_script(0x41,0x60626dc);
  x022_actor_wait_script(0x41);
  s1st_task_add(FN(0x0605EF84),0x100);
  x022_wait(0x1e);
  x022_actor_boing(0x40,2);
  x022_actor_wait_script(0x40);
  x022_say(0x40,0x80);
  x022_wait(10);
  x022_actor_boing(0x41,1);
  x022_actor_wait_script(0x41);
  x022_say(0x41,0x80);
  x022_wait(10);
  x022_actor_boing(0x40,1);
  x022_actor_wait_script(0x40);
  x022_say(0x40,0x80);
  s1st_task_remove(FN(0x0605EF84));
  s1st_sound_cmd(0x22f);
  x022_actor_set_speed(0x40,0x100000,0x100000);
  x022_actor_run_script(0x40,0x6062790);
  iVar2 = x022_actor_get(0x40);
  *(undefined1 *)(iVar2 + 0x5d) = 3;
  iVar2 = x022_actor_get(0x40);
  *(dword *)(iVar2 + 0x4c) = 0x40000;
  iVar2 = x022_actor_get(0x40);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_walk_to(0x40,0x3d00000,0x5300000);
  x022_wait(0x14);
  s1st_sound_cmd(0x22f);
  x022_actor_set_speed(0x41,0x100000,0x100000);
  x022_actor_run_script(0x41,0x6062790);
  iVar2 = x022_actor_get(0x41);
  *(undefined1 *)(iVar2 + 0x5d) = 3;
  iVar2 = x022_actor_get(0x41);
  *(dword *)(iVar2 + 0x4c) = 0x40000;
  iVar2 = x022_actor_get(0x41);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_walk_to(0x41,0x4100000,0x5300000);
  x022_actor_wait_move(0x41);
  x022_wait(0x5a);
  iVar2 = x022_actor_get(0x40);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  iVar2 = x022_actor_get(0x41);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  x022_obj_move_frames((*(volatile u32 *)0x0606398C),0x3670000,0xff090000,0x3490000,0x28);
  x022_obj_move_frames((*(volatile u32 *)0x06063990),0x3ec0000,0xfffa0000,0x19a0000,0x28);
  x022_obj_wait_move((*(volatile u32 *)0x06063990));
  x022_wait(0x1e);
  x022_actor_boing(0x3d,2);
  x022_actor_wait_script(0x3d);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actors_face_each_other(7,0x1f);
  x022_wait(0x14);
  x022_actor_boing(7,1);
  x022_actor_wait_script(7);
  x022_say(7,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x1f,3);
  x022_say(0x1f,0x80);
  x022_wait(0xf);
  x022_say(0x1f,0x80);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_actor_wait_script(0x3d);
  x022_wait(10);
  x022_actor_turn_toward(0x3d,0x1f);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_turn_to(0x3d,0);
  x022_wait(0xf);
  x022_actor_boing(0x3d,1);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_set_anim(7,3);
  x022_actor_set_anim(0x1f,3);
  x022_actor_wait_anim(0x1f);
  x022_wait(10);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_run_script_arg(0x3d,0,0x6062d7c);
  x022_actor_run_script_arg(7,0,0x6062d7c);
  x022_actor_run_script_arg(0x20,0,0x6062d7c);
  x022_actor_run_script_arg(0x28,0,0x6062d7c);
  x022_actor_run_script_arg(0x2b,0,0x6062d7c);
  x022_actor_run_script_arg(0x1f,0,0x6062d7c);
  x022_wait(10);
  x022_actor_set_anim(7,3);
  x022_actor_set_anim(0x20,3);
  x022_actor_set_anim(0x28,3);
  x022_actor_set_anim(0x2b,3);
  x022_actor_set_anim(0x1f,3);
  x022_actor_wait_anim(0x1f);
  x022_wait(0x1e);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_actor_run_script(0x3d,0x6062a5c);
  x022_actor_run_script(7,0x6062a5c);
  x022_actor_run_script(0x20,0x6062a5c);
  x022_actor_run_script(0x28,0x6062a5c);
  x022_actor_run_script(0x2b,0x6062a5c);
  x022_actor_run_script(0x1f,0x6062a5c);
  x002_flag_set(0xcb6);
  x022_camrig_stop();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 4;
  x002_cutscene_end();
  return;
}

ORIG(0x0605EB6C) void f_0605EB6C(void)
{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 *puVar4;
  
  puVar4 = (undefined4 *)0x6063a60;
  (*(volatile u32 *)0x06063A60) = 0;
  (*(volatile u32 *)0x06063A64) = 1;
  (*(volatile u32 *)0x06063A68) = 2;
  (*(volatile u32 *)0x06063A6C) = 3;
  (*(volatile u32 *)0x06063A70) = 4;
  (*(volatile u32 *)0x06063A74) = 5;
  (*(volatile u32 *)0x06063A78) = 6;
  (*(volatile u32 *)0x06063A7C) = 7;
  (*(volatile u32 *)0x06063A80) = 8;
  (*(volatile u32 *)0x06063A84) = 9;
  (*(volatile u32 *)0x06063A88) = 10;
  (*(volatile u32 *)0x06063A8C) = 0xb;
  (*(volatile u32 *)0x06063A90) = 0xc;
  (*(volatile u32 *)0x06063A94) = 0xd;
  (*(volatile u32 *)0x06063A98) = 0xe;
  (*(volatile u32 *)0x06063A9C) = 0xf;
  iVar1 = f_0606018C(0);
  (*(volatile u32 *)0x06063A50) = *(undefined4 *)(iVar1 + 0xc);
  iVar1 = f_0606018C((*(volatile u32 *)0x06063A60));
  (*(volatile u32 *)0x06063A54) = *(undefined4 *)(iVar1 + 0x10);
  iVar1 = f_0606018C((*(volatile u32 *)0x06063A60));
  (*(volatile u32 *)0x06063A58) = *(undefined4 *)(iVar1 + 0x14);
  iVar1 = 0;
  do {
    uVar3 = *puVar4;
    puVar4 = puVar4 + 1;
    iVar2 = f_0606018C(uVar3);
    *(undefined1 *)(iVar2 + 0x5c) = 0;
    iVar1 = iVar1 + 1;
  } while (iVar1 < 0x10);
  (*(volatile u32 *)0x06063AA0) = 0;
  (*(volatile u32 *)0x06063AA4) = 0;
  (*(volatile u32 *)0x06063A40) = 0;
  s1st_set_sys_byte(-5,0x1f);
  return;
}

ORIG(0x0605EC20) void f_0605EC20(void)
{
  int iVar1;
  
  if ((*(volatile u32 *)0x060627A8) == 0) {
    iVar1 = f_0606018C(*(undefined4 *)((*(volatile u32 *)0x060627A0) * 4 + 0x6063a60));
    *(int *)(iVar1 + 0xc) = (*(volatile u32 *)0x06063A50) + (*(volatile u32 *)0x06063AA0);
    iVar1 = f_0606018C(*(undefined4 *)((*(volatile u32 *)0x060627A0) * 4 + 0x6063a60));
    *(int *)(iVar1 + 0x10) = (*(volatile u32 *)0x06063A54) + (*(volatile u32 *)0x06063AA4);
    iVar1 = f_0606018C(*(undefined4 *)((*(volatile u32 *)0x060627A0) * 4 + 0x6063a60));
    *(undefined4 *)(iVar1 + 0x14) = (*(volatile u32 *)0x06063A58);
    iVar1 = f_0606018C(*(undefined4 *)((*(volatile u32 *)0x060627A0) * 4 + 0x6063a60));
    *(dword *)(iVar1 + 0x3c) = 0x80000000;
    iVar1 = f_0606018C(*(undefined4 *)((*(volatile u32 *)0x060627A0) * 4 + 0x6063a60));
    *(dword *)(iVar1 + 0x40) = 0x80000000;
    iVar1 = f_0606018C(*(undefined4 *)((*(volatile u32 *)0x060627A0) * 4 + 0x6063a60));
    *(dword *)(iVar1 + 0x44) = 0x80000000;
    iVar1 = f_0606018C(*(undefined4 *)((*(volatile u32 *)0x060627A0) * 4 + 0x6063a60));
    *(word *)(iVar1 + 10) = 0x2d8;
    iVar1 = f_0606018C(*(undefined4 *)((*(volatile u32 *)0x060627A0) * 4 + 0x6063a60));
    *(undefined4 *)(iVar1 + 0x1c) = (*(volatile u32 *)0x06063A40);
    iVar1 = f_0606018C(*(undefined4 *)((*(volatile u32 *)0x060627A0) * 4 + 0x6063a60));
    *(dword *)(iVar1 + 0x20) = 0x10000;
    iVar1 = f_0606018C(*(undefined4 *)((*(volatile u32 *)0x060627A0) * 4 + 0x6063a60));
    *(dword *)(iVar1 + 0x24) = 0x10000;
    iVar1 = f_0606018C(*(undefined4 *)((*(volatile u32 *)0x060627A4) * 4 + 0x6063a60));
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = f_0606018C(*(undefined4 *)((*(volatile u32 *)0x060627A0) * 4 + 0x6063a60));
    *(undefined1 *)(iVar1 + 0x5c) = 3;
    (*(volatile u32 *)0x060627A4) = (*(volatile u32 *)0x060627A0);
    (*(volatile u32 *)0x060627A0) = (*(volatile u32 *)0x060627A0) + 1;
    if (0xf < (*(volatile s32 *)0x060627A0)) {
      (*(volatile u32 *)0x060627A0) = 0;
    }
  }
  (*(volatile u32 *)0x060627A8) = (*(volatile u32 *)0x060627A8) + 1;
  if (2 < (*(volatile s32 *)0x060627A8)) {
    (*(volatile u32 *)0x060627A8) = 0;
  }
  return;
}

ORIG(0x0605ED64) void f_0605ED64(void)
{
  int iVar1;
  uint uVar2;
  
  iVar1 = 0;
  s1st_sound_cmd(0x22d);
  (*(volatile u32 *)0x06063AA0) = 0xc0000;
  (*(volatile u32 *)0x06063AA4) = 0xff240000;
  do {
    (*(volatile u32 *)0x06063A40) = (*(volatile u32 *)0x06063A40) + 0x800;
    s1st_set_sys_byte(-5,0x15);
    s1st_wait_frames(1);
    iVar1 = iVar1 + 1;
  } while (iVar1 < 0x20);
  s1st_set_sys_byte(-5,0x14);
  s1st_set_sys_byte(-5,0x13);
  s1st_set_sys_byte(-5,0x12);
  s1st_set_sys_byte(-5,0x11);
  s1st_set_sys_byte(-5,0x10);
  s1st_set_sys_byte(-5,0xf);
  s1st_set_sys_byte(-5,0xe);
  s1st_set_sys_byte(-5,0xd);
  s1st_set_sys_byte(-5,0xc);
  s1st_set_sys_byte(-5,0xb);
  s1st_set_sys_byte(-5,10);
  s1st_set_sys_byte(-5,9);
  s1st_set_sys_byte(-5,8);
  s1st_set_sys_byte(-5,7);
  s1st_set_sys_byte(-5,6);
  s1st_set_sys_byte(-5,5);
  s1st_set_sys_byte(-5,4);
  s1st_set_sys_byte(-5,3);
  s1st_set_sys_byte(-5,2);
  s1st_set_sys_byte(-5,1);
  s1st_set_sys_byte(-5,0);
  uVar2 = 0;
  s1st_sound_cmd(0x260);
  do {
    iVar1 = 0;
    if ((uVar2 & 1) == 0) {
      iVar1 = 0x1f;
    }
    s1st_set_sys_byte(-5,iVar1);
    s1st_wait_frames(1);
    uVar2 = uVar2 + 1;
  } while ((int)uVar2 < 0x14);
  s1st_sound_cmd(0xfb);
  s1st_set_sys_byte(-5,0);
  return;
}

ORIG(0x0605EEC4) void f_0605EEC4(void)
{
  word *pwVar1;
  int iVar2;
  
  x002_cutscene_begin();
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  pwVar1 = (*(u16 *volatile *)0x0603CA80);
  *(*(u16 *volatile *)0x0603CA80) = 0x4e2;
  pwVar1[1] = 0x3996;
  *(*(u16 *volatile *)0x0603CA20) = *pwVar1;
  pwVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  *(dword *)(pwVar1 + 2) = 0xfb500000;
  *(*(u32 *volatile *)0x0603CA2C) = 0xfb500000;
  x022_camera_move(0x4b80000,0xff1c0000,0x38d0000,0);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(0x1e);
  do {
    f_060608B4(0x4b8,0xffffff82,0x38d);
  } while( true );
}

ORIG(0x0605EF84) void f_0605EF84(void)
{
  int iVar1;
  
  (*(volatile u32 *)0x06063994) = x022_actor_get(0x40);
  iVar1 = s1st_cos((int)(*(volatile u16 *)0x060627AE));
  *(int *)((*(volatile u32 *)0x06063994) + 0x10) = *(int *)((*(volatile u32 *)0x06063994) + 0x10) + iVar1;
  (*(volatile u16 *)0x060627AE) = (*(volatile u16 *)0x060627AE) + 0x38e;
  (*(volatile u32 *)0x06063994) = x022_actor_get(0x41);
  iVar1 = s1st_cos((int)(*(volatile u16 *)0x060627AE));
  *(int *)((*(volatile u32 *)0x06063994) + 0x10) = *(int *)((*(volatile u32 *)0x06063994) + 0x10) + iVar1;
  (*(volatile u16 *)0x060627AE) = (*(volatile u16 *)0x060627AE) + 0x38e;
  return;
}

ORIG(0x0605EFEC) void f_0605EFEC(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  x002_cutscene_begin();
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x73d2;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  x022_camera_move(0x3ec0000,0xfffa0000,0x19a0000,0);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  (*(volatile u32 *)0x06063998) = x022_actor_get(0x3e);
  (*(volatile u32 *)0x0606399C) = x022_actor_get(0x3f);
  *(undefined1 *)((*(volatile u32 *)0x06063998) + 0x5d) = 0;
  *(undefined1 *)((*(volatile u32 *)0x0606399C) + 0x5d) = 0;
  x022_camrig_start();
  x022_camrig_bind((*(volatile u32 *)0x06063998),(*(volatile u32 *)0x0606399C),0);
  x022_camrig_hold();
  s1st_wait_frames(1);
  x022_caminfo_track_off();
  f_060622F4((*(volatile u32 *)0x06063998),(*(volatile u32 *)0x0606399C));
  x022_camrig_stop();
  x002_cutscene_end();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_09D0C ((s32 (*)())FN1ST(0x06009D0C))
#define s1st_CD5C ((s32 (*)())FN1ST(0x0600CD5C))
#define s1st_DEC0 ((s32 (*)())FN1ST(0x0600DEC0))
#define x006_light_get ((s32 (*)())0x06043E5C)
#define x006_set_hooks ((s32 (*)())0x06043D24)
#define f_0605F400 ((s32 (*)())FN(0x0605F400))
#define f_0605FDF8 ((s32 (*)())FN(0x0605FDF8))
#define f_0605FE78 ((s32 (*)())FN(0x0605FE78))
#define f_060604BC ((s32 (*)())FN(0x060604BC))
#define f_06060F2C ((s32 (*)())FN(0x06060F2C))
undefined4 f_0605F100(void);

ORIG(0x0605F100) undefined4 f_0605F100(void)
{
  dword *pdVar1;
  undefined4 uVar2;
  u8 *p;
  
  p = (u8 *)*(*(u32 *volatile *)0x00290000);
  (*(u32 *volatile *)0x06063AB8) = (u32)p;
  if ((((int)*p & 2U) == 0) || (((int)*p & 0x80U) != 0)) {
    (*(volatile u32 *)0x06063AB4) = 0x29210c;
    (*(volatile u16 *)0x06063AB0) = (*(volatile u16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)0x06063AB4) = 0x60a000c;
    (*(volatile u16 *)0x06063AB0) = (*(volatile u16 *)0x060A0008);
  }
  f_0605FDF8();
  f_0605FE78(0x60628b0);
  f_0605F400(0x937,0x80000);
  x006_set_hooks(0x6062a04);
  s1st_CD5C(0);
  s1st_09D0C(5,3);
  s1st_DEC0(0x10);
  pdVar1 = (dword *)x006_light_get();
  *(undefined2 *)(pdVar1 + 3) = 0xffd8;
  pdVar1[2] = 0x2000000;
  pdVar1[1] = 0xff900000;
  *pdVar1 = 0xff5c0000;
  f_060604BC((int)(char)*(undefined2 *)(*(int *)(*(u8 *volatile *)0x06063AB8 + 0xc) + 0xc));
  uVar2 = f_06060F2C();
  return uVar2;
}

