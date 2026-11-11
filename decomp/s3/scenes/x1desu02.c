/* X1DESU02.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x022_caminfo_track_off ((s32 (*)())0x0607030C)
#define f_0605F75C ((s32 (*)())FN(0x0605F75C))
#define f_0605F7F4 ((s32 (*)())FN(0x0605F7F4))
#define f_0605FE84 ((s32 (*)())FN(0x0605FE84))
#define f_06060FC0 ((s32 (*)())FN(0x06060FC0))
undefined4 f_0605E06C(void);
void f_0605E150(void);
void f_0605E5DC(void);

ORIG(0x0605E06C) undefined4 f_0605E06C(void)
{
  x002_cutscene_begin();
  s1st_sound_cmd(0x284);
  (*(volatile u32 *)0x06062B9C) = x022_actor_get(0x3f);
  (*(volatile u32 *)0x06062BA4) = *(undefined4 *)((*(volatile u32 *)0x06062B9C) + 0x14);
  (*(volatile u8 *)0x06062BA0) = 1;
  (*(volatile u32 *)0x06062BA8) = f_0605F75C(0x4000);
  s1st_task_add(FN(0x0605E8D4),0x100);
  x002_cutscene_end();
  switch(*(undefined2 *)((*(volatile u32 *)0x0602A054) + 0x12)) {
  case 0:
    f_0605FE84();
    break;
  case 1:
    f_0605E5DC();
    break;
  case 4:
    f_0605E150();
    break;
  case 10:
    f_06060FC0();
  default:
  }
  return 0;
}

ORIG(0x0605E150) void f_0605E150(void)
{
  int a1;
  int iVar1;
  
  x002_cutscene_begin();
  f_0605F7F4(0x4000,0x6061c40);
  iVar1 = x022_actor_get(7);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  (*(volatile u32 *)0x06062B00) = x022_actor_get(0x3d);
  (*(volatile u32 *)0x06062B04) = x022_actor_get(0x3e);
  iVar1 = x022_actor_get(0x3d);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
  iVar1 = x022_actor_get(0x3d);
  *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
  iVar1 = x022_actor_get(0x3e);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
  iVar1 = x022_actor_get(0x3e);
  *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
  iVar1 = x022_camera_obj();
  *(undefined1 *)(iVar1 + 0x5d) = 0;
  x022_camrig_start();
  iVar1 = (*(volatile u32 *)0x06062B00);
  *(dword *)((*(volatile u32 *)0x06062B00) + 0x10) = 0xff3f0000;
  *(dword *)(iVar1 + 0x40) = 0x80000000;
  a1 = (*(volatile u32 *)0x06062B04);
  *(dword *)((*(volatile u32 *)0x06062B04) + 0x10) = 0xff900000;
  *(dword *)(a1 + 0x40) = 0x80000000;
  x022_camrig_bind(iVar1,a1,0);
  *(undefined1 *)((*(volatile u32 *)0x06062B00) + 0x5d) = 0;
  *(undefined1 *)((*(volatile u32 *)0x06062B04) + 0x5d) = 0;
  x022_portrait_preload(0x40);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(0x3c);
  x022_obj_move_frames((*(volatile u32 *)0x06062B00),0x18a0000,0xff5f0000,0xaf0000,0x5a);
  x022_obj_move_frames((*(volatile u32 *)0x06062B04),0x1920000,0xfefc0000,0x34b0000,0x5a);
  x022_obj_wait_move((*(volatile u32 *)0x06062B04));
  x022_wait(0x1e);
  x022_obj_move_frames((*(volatile u32 *)0x06062B00),0x1800000,0xfe5f0000,0xaf0000,0x3c);
  x022_obj_wait_move((*(volatile u32 *)0x06062B00));
  x022_camrig_hold();
  x022_camera_yaw_to(0xa40000,0x32);
  x022_wait(0x32);
  x022_caminfo_track_off();
  x022_obj_move_frames((*(volatile u32 *)0x06062B00),0x14e0000,0xfe2f0000,0x4720000,0x28);
  x022_obj_move_frames((*(volatile u32 *)0x06062B04),0x1980000,0xffa00000,0x13e0000,0x28);
  x022_obj_wait_move((*(volatile u32 *)0x06062B04));
  x022_wait(0x1e);
  x022_actor_boing(0x40,2);
  x022_actor_wait_script(0x40);
  x022_wait(10);
  x022_actor_turn_toward(0x40,0x41);
  x022_wait(5);
  (*(volatile u32 *)0x06023B04) = 0x986;
  x022_say(0x40,0x80);
  x022_wait(10);
  x022_actor_boing(0x41,3);
  x022_actor_wait_script(0x41);
  x022_actor_turn_toward(0x41,0x40);
  x022_wait(0x14);
  x022_say(0x41,0x80);
  x022_wait(0x14);
  x022_actor_set_anim(0x3f,4);
  x022_say(0x3f,0x80);
  x022_wait(10);
  x022_actor_boing(0x40,2);
  x022_actor_wait_script(0x40);
  x022_actor_set_speed(0x40,0x20000,0x10000);
  x022_actor_turn_toward(0x40,0x3f);
  x022_wait(0x1e);
  iVar1 = x022_actor_get(0x40);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
  x022_actor_set_anim(0x40,2);
  x022_actor_walk_to(0x40,0x1800000,0x1600000);
  x022_actor_wait_move(0x40);
  x022_actor_set_anim(0x40,1);
  x022_wait(1);
  iVar1 = x022_actor_get(0x40);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
  x022_wait(0x28);
  iVar1 = x022_actor_get(0x40);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
  x022_actor_set_anim(0x40,2);
  x022_actor_walk_to(0x40,0x1800000,0x1500000);
  x022_actor_wait_move(0x40);
  x022_actor_set_anim(0x40,1);
  x022_wait(1);
  iVar1 = x022_actor_get(0x40);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
  x022_wait(0x14);
  iVar1 = x022_actor_get(0x40);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
  x022_actor_set_anim(0x40,2);
  x022_actor_walk_to(0x40,0x1800000,0x1300000);
  x022_actor_wait_move(0x40);
  x022_actor_set_anim(0x40,1);
  x022_wait(1);
  iVar1 = x022_actor_get(0x40);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
  x022_wait(10);
  x022_say(0x40,0x80);
  x022_wait(5);
  x022_actor_boing(0x41,2);
  x022_actor_wait_script(0x41);
  x022_wait(10);
  x022_actor_turn_toward(0x41,0x40);
  x022_wait(10);
  x022_actor_set_anim(0x41,4);
  x022_say(0x41,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x3f,4);
  x022_say(0x3f,0x80);
  x022_wait(0x14);
  x022_actor_set_speed(0x40,0x40000,0x20000);
  x022_actor_set_anim(0x40,2);
  x022_actor_walk_to(0x40,0x1900000,0x1500000);
  x022_actor_wait_move(0x40);
  x022_actor_set_anim(0x40,1);
  x022_actor_turn_toward(0x40,0x41);
  x022_wait(0xf);
  x022_say(0x40,0x80);
  x022_wait(5);
  x022_actor_boing(0x41,2);
  x022_actor_wait_script(0x41);
  x022_wait(10);
  x022_actor_set_anim(0x41,4);
  x022_say(0x41,0x80);
  x002_prefetch_exit(4);
  x022_wait(0x14);
  (*(volatile u32 *)0x06023AF4) = 0x3c;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0x3c);
  s1st_fade_wait();
  x022_camrig_stop();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 4;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E5DC) void f_0605E5DC(void)
{
  int iVar1;
  undefined2 *puVar2;
  
  x002_cutscene_begin();
  iVar1 = x022_actor_get(7);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  f_0605F7F4(0x4000,0x6061c40);
  iVar1 = x022_actor_get(0x3f);
  *(undefined2 *)(iVar1 + 8) = 0;
  x022_portrait_preload(0x3f);
  (*(volatile u32 *)0x06062B08) = x022_actor_get(0x3d);
  (*(volatile u32 *)0x06062B0C) = x022_actor_get(0x3e);
  *(undefined1 *)((*(volatile u32 *)0x06062B08) + 0x5d) = 0;
  *(undefined1 *)((*(volatile u32 *)0x06062B0C) + 0x5d) = 0;
  x022_camrig_bind((*(volatile u32 *)0x06062B08),(*(volatile u32 *)0x06062B0C),0);
  iVar1 = x022_camera_obj();
  *(undefined1 *)(iVar1 + 0x5d) = 0;
  x022_camrig_start();
  x022_camrig_bind((*(volatile u32 *)0x06062B08),(*(volatile u32 *)0x06062B0C),0);
  x022_obj_move_frames((*(volatile u32 *)0x06062B08),0x14d0000,0xfe300000,0x4730000,1);
  x022_obj_move_frames((*(volatile u32 *)0x06062B0C),0x1970000,0xffa00000,0x13e0000,1);
  x022_obj_wait_move((*(volatile u32 *)0x06062B0C));
  x022_camrig_hold();
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(0x3c);
  x022_actor_set_anim(0x3f,3);
  (*(volatile u32 *)0x06023B04) = 0x9a2;
  x022_say(0x3f,0x80);
  x022_actors_face_each_other(0x40,0x41);
  x022_wait(0x14);
  x022_actor_turn_to(0x40,0);
  x022_actor_turn_to(0x41,0);
  x022_wait(0xf);
  x022_say(0x41,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x40,3);
  x022_say(0x40,0x80);
  x022_wait(0x14);
  x022_actor_turn_to(0x3f,-0x8000);
  x022_say(0x3f,0x80);
  x022_wait(10);
  x022_actor_boing(0x40,1);
  x022_actor_boing(0x41,1);
  x022_actor_wait_script(0x41);
  x022_wait(5);
  x022_actors_face_each_other(0x40,0x41);
  x022_wait(0x14);
  x022_actor_turn_to(0x40,0);
  x022_actor_turn_to(0x41,0);
  x022_say(0x41,0x80);
  x022_wait(10);
  x022_actor_turn_to(0x3f,0);
  x022_wait(0x14);
  x022_actor_set_anim(0x3f,4);
  x022_actor_wait_anim(0x3f);
  x022_say(0x3f,0x80);
  s1st_sound_cmd(0x22f);
  x022_actor_set_speed(0x3f,0x100000,0x100000);
  (*(volatile u8 *)0x06062BA0) = 0;
  iVar1 = x022_actor_get(0x3f);
  *(byte *)(iVar1 + 0x5d) = *(byte *)(iVar1 + 0x5d) | 2;
  x022_actor_hop(0x3f,3);
  x022_actor_walk_to(0x3f,0x1900000,0x2240000);
  x022_actor_wait_move(0x3f);
  x002_flag_set(0x147);
  x002_flag_set(0x109);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 999;
  puVar2 = (undefined2 *)((*(volatile u32 *)0x0602A054) + 0x12);
  *(undefined2 *)((*(volatile u32 *)0x0602A054) + 0x10) = 7;
  *puVar2 = 0;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_cutscene_end();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_cos ((s32 (*)())FN1ST(0x060057E0))
void f_0605E8D4(void);

ORIG(0x0605E8D4) void f_0605E8D4(void)
{
  s32 c;
  u8 *p;

  c = s1st_cos(MEMS16(0x06062B10));
  p = (u8 *)MEM32(0x06062BA8);
  MEM32(p + 0x10) = MEM32(p + 0x10) + c / 4;
  MEM32(p + 0x40) = 0x80000000;
  if (MEM8(0x06062BA0) == 1) {
    c = s1st_cos((s16)(MEM16(0x06062B10) + 0xc000));
    p = (u8 *)MEM32(0x06062B9C);
    MEM32(p + 0x14) = MEM32(0x06062BA4) + c * 8;
    MEM32(p + 0x44) = 0x80000000;
    c = s1st_cos((s16)(MEM16(0x06062B10) + 0x4000));
    MEM32(MEM32(0x06062B9C) + 0x1c) = c / 26 + 0x10000;
    c = s1st_cos((s16)(MEM16(0x06062B10) + 0x4000));
    MEM32(MEM32(0x06062B9C) + 0x20) = c / 26 + 0x10000;
    c = s1st_cos((s16)(MEM16(0x06062B10) + 0x4000));
    MEM32(MEM32(0x06062B9C) + 0x24) = c / 26 + 0x10000;
  }
  MEM16(0x06062B10) = MEM16(0x06062B10) + 0x200;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605F3C8 ((s32 (*)())FN(0x0605F3C8))
#define f_0605F448 ((s32 (*)())FN(0x0605F448))
#define f_0605FA8C ((s32 (*)())FN(0x0605FA8C))
#define f_060603C4 ((s32 (*)())FN(0x060603C4))
s32 f_0605E9DC(void);

ORIG(0x0605E9DC) s32 f_0605E9DC(void)
{
  u8 *p;

  p = (u8 *)MEM32(MEM32(0x00290000));
  MEM32(0x06062BB8) = (u32)p;
  if ((MEM8(p) & 2) && !(MEM8(p) & 0x80)) {
    MEM32(0x06062BB4) = 0x060A000C;
    MEM16(0x06062BB0) = MEM16(0x060A0008);
  } else {
    MEM32(0x06062BB4) = 0x0029210C;
    MEM16(0x06062BB0) = MEM16(0x00292108);
  }
  f_0605F3C8();
  f_0605F448(0x06061C10);
  f_0605FA8C((s8)MEMS16(MEM32(MEM32(0x06062BB8) + 12) + 12));
  f_060603C4();
  return ((s32 (*)())FN1ST(0x0600DEC0))(1);
}

