/* X1ELINB.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_05544 ((s32 (*)())FN1ST(0x06005544))
#define s1st_15650 ((s32 (*)())0x06015650)
#define s1st_15676 ((s32 (*)())0x06015676)
#define s1st_C9F4 ((s32 (*)())FN1ST(0x0600C9F4))
#define s1st_cos ((s32 (*)())FN1ST(0x060057E0))
#define s1st_fade_white ((s32 (*)())FN1ST(0x06014284))
#define x005_camera_shake ((s32 (*)())0x0603CAB0)
#define x006_light_get ((s32 (*)())0x06043E5C)
#define x006_light_tint ((s32 (*)())0x06043E2C)
#define x008_unit_obj ((s32 (*)())0x0605450C)
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0605E710 ((s32 (*)())FN(0x0605E710))
#define f_06061108 ((s32 (*)())FN(0x06061108))
#define f_06061184 ((s32 (*)())FN(0x06061184))
#define f_06062218 ((s32 (*)())FN(0x06062218))
#define f_060623B4 ((s32 (*)())FN(0x060623B4))
#define f_0606244C ((s32 (*)())FN(0x0606244C))
#define f_06062B10 ((s32 (*)())FN(0x06062B10))
undefined4 f_0605E0CC(void);
void f_0605E170(void);
void f_0605E3C0(void);
void f_0605E584(void);
void f_0605F150(void);
void f_0605F574(void);
void f_0605FD54(void);
void f_060606C4(void);
void f_06060778(void);
void f_06060828(void);
void f_060608F0(void);
void f_06060FC4(void);
uint f_06061050(void);
int f_0606160C(void);
undefined4 f_0606163C(void);

ORIG(0x0605E0CC) undefined4 f_0605E0CC(void)
{
  int iVar1;
  
  iVar1 = f_060623B4(0xc2);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = f_060623B4(0x9a);
  *(undefined1 *)(iVar1 + 0x5c) = 3;
  iVar1 = f_060623B4(0x109);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = f_060623B4(0x10a);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = f_060623B4(0x10b);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = f_060623B4(0x101);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 4) {
    f_0605E170();
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 5) {
    f_0605E3C0();
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 6) {
    f_0605F150();
  }
  return 0;
}

ORIG(0x0605E170) void f_0605E170(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  x002_cutscene_begin();
  bank_s2_file_load_wait(0x4b9,0x210000);
  x005_sprite_register_sheet(0x210000);
  s1st_sound_cmd(0x33);
  x022_cutscene_start(0x6062d5c);
  iVar2 = x022_actor_get(0x14);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x7800;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  *(dword *)(puVar1 + 2) = 0xfe0c0000;
  *(*(u32 *volatile *)0x0603CA2C) = 0xfe0c0000;
  x022_camera_move(0x3700000,0xffe00000,0x2d00000,0);
  iVar2 = f_060623B4(0xc2);
  *(undefined1 *)(iVar2 + 0x5c) = 3;
  iVar2 = f_060623B4(0x9a);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = f_060623B4(0x109);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x022_actor_get(0x3f);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 2;
  iVar2 = x022_actor_get(0x3f);
  *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) | 0x40;
  iVar2 = x022_actor_get(0x40);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 2;
  iVar2 = x022_actor_get(0x40);
  *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) | 0x40;
  x022_actor_set_anim(0x40,0);
  iVar2 = x022_actor_get(0x40);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(0x1e);
  (*(volatile u32 *)0x06023B04) = 0x998;
  x022_say(0x3e,0x80);
  x022_wait(10);
  s1st_sound_cmd(0x213);
  s1st_sound_cmd(0x260);
  x022_flash(0x96);
  iVar2 = x022_actor_get(0x40);
  *(undefined1 *)(iVar2 + 0x5c) = 1;
  x022_actor_set_anim(0x40,1);
  iVar2 = x022_actor_get(0x40);
  *(dword *)(iVar2 + 0x20) = 0x1c000;
  x022_actor_sprite_mode(0x3d,1);
  x022_wait(0x14);
  s1st_sound_cmd(0x22e);
  x022_actor_hop(0x3d,3);
  x022_wait(0x1e);
  s1st_sound_cmd(0xfb);
  s1st_sound_cmd(0x212);
  (*(volatile u32 *)0x06023AF4) = 10;
  s1st_fade_white((*(volatile u32 *)0x06023AF0),10);
  s1st_fade_wait();
  x002_flag_set(0x100);
  x002_flag_set(0x11a);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 3;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E3C0) void f_0605E3C0(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  x002_cutscene_begin();
  s1st_sound_cmd(0xf0);
  bank_s2_file_load_wait(0x4b9,0x210000);
  x005_sprite_register_sheet(0x210000);
  x022_cutscene_start(0x6062dd4);
  x022_load_char_sprites(0x6062f54,0x260000);
  x022_actor_set_pos(0x14,0x3700000,0x3300000);
  x022_actor_turn_to(0x14,-0x8000);
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x7800;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  *(dword *)(puVar1 + 2) = 0xfe0c0000;
  *(*(u32 *volatile *)0x0603CA2C) = 0xfe0c0000;
  x022_camera_move(0x3700000,0xffe00000,0x2d00000,0);
  s1st_load_wait();
  x022_actors_add(0x6062ef4);
  iVar2 = f_060623B4(0xc2);
  *(undefined1 *)(iVar2 + 0x5c) = 3;
  iVar2 = f_060623B4(0x9a);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = f_060623B4(0x109);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x022_actor_get(0x46);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 2;
  iVar2 = x022_actor_get(0x46);
  *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) | 0x40;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(0x1e);
  f_0605E584();
  f_0605E710();
  x002_cutscene_end();
  x002_flag_set(0x100);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  return;
}

ORIG(0x0605E584) void f_0605E584(void)
{
  x022_actor_boing(0x3f,2);
  x022_actor_wait_script(0x3f);
  (*(volatile u32 *)0x06023B04) = 0x999;
  x022_say(0x3f,0x80);
  x022_wait(0x14);
  x022_actor_turn_to(0x3d,0x6000);
  x022_wait(10);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_boing(0x1d,1);
  x022_actor_wait_script(0x1d);
  x022_wait(10);
  x022_actor_turn_to(0x1d,-0x6000);
  x022_actor_set_anim(0x1d,3);
  x022_actor_wait_anim(0x1d);
  x022_say(0x1d,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x3f,4);
  x022_actor_wait_anim(0x3f);
  x022_say(0x3f,0x80);
  x022_wait(10);
  x022_actor_balloon(0x3e,0);
  x022_wait(10);
  x022_actor_boing(0x3e,2);
  x022_actor_wait_script(0x3e);
  x022_say_face(0x3e,0x80,0x1f);
  x022_actor_turn_toward(0x3f,0x3e);
  x022_wait(10);
  x022_actor_set_anim(0x3f,3);
  x022_actor_wait_anim(0x3f);
  x022_say(0x3f,0x80);
  x022_wait(0x1e);
  x022_actor_balloon(0x3e,5);
  x022_wait(0x3c);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_say_face(0x3e,0x80,0x1f);
  x022_actor_turn_toward(0x14,0x15);
  x022_actor_turn_toward(0x15,0x14);
  x022_wait(10);
  x022_actor_turn_toward(0x20,0x3d);
  x022_actor_turn_toward(0x3d,0x20);
  x022_wait(0x14);
  x022_actor_boing(0x20,2);
  x022_actor_wait_script(0x20);
  x022_wait(10);
  x022_actor_turn_toward(0x20,0x3e);
  x022_say(0x20,0x80);
  x022_wait(0x1e);
  return;
}

ORIG(0x0605F150) void f_0605F150(void)
{
  undefined2 *puVar1;
  int iVar2;
  int iVar3;
  
  x002_cutscene_begin();
  bank_s2_file_load_wait(0x4ba,0x210000);
  x022_load_char_sprites(0x60632f8,0x260000);
  s1st_load_wait();
  x005_sprite_register_sheet(0x210000);
  x002_play_scene_music();
  x022_cutscene_start(0x60630e8);
  x022_actors_add(0x6063298);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x7800;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  *(dword *)(puVar1 + 2) = 0xfe000000;
  *(*(u32 *volatile *)0x0603CA2C) = 0xfe000000;
  x022_camera_move(0x3770000,0xffe00000,0x25b0000,0);
  iVar2 = f_060623B4(0xc2);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = f_060623B4(0x9a);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = f_060623B4(0x109);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = f_060623B4(0xe2);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = f_060623B4(0xe3);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = f_060623B4(0x10a);
  *(undefined1 *)(iVar2 + 0x5c) = 3;
  iVar2 = f_060623B4(0x10b);
  *(undefined1 *)(iVar2 + 0x5c) = 3;
  iVar2 = x022_actor_get(0x46);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 2;
  iVar2 = x022_actor_get(0x46);
  *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) | 0x40;
  iVar2 = x022_actor_get(0x40);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 2;
  iVar2 = x022_actor_get(0x40);
  *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) | 0x40;
  iVar2 = x022_actor_get(0x41);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 2;
  iVar2 = x022_actor_get(0x41);
  *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) | 0x40;
  iVar2 = x022_actor_get(0x42);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 2;
  iVar2 = x022_actor_get(0x42);
  *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) | 0x40;
  iVar2 = x022_actor_get(0x43);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 2;
  iVar2 = x022_actor_get(0x43);
  *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) | 0x40;
  iVar2 = x022_actor_get(0x44);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 2;
  iVar2 = x022_actor_get(0x44);
  *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) | 0x40;
  iVar2 = x022_actor_get(0x45);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 2;
  iVar2 = x022_actor_get(0x45);
  *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) | 0x40;
  iVar2 = x022_actor_get(0x3f);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 2;
  iVar2 = x022_actor_get(0x3f);
  *(byte *)(iVar2 + 0x5c) = *(byte *)(iVar2 + 0x5c) | 0x40;
  x022_actor_set_pos(0x14,0x27100000,0x27100000);
  x022_actor_turn_to(0x14,-0x8000);
  iVar2 = x002_promotion_tier(0x14);
  iVar3 = 2;
  if (iVar2 == 0) {
    iVar3 = 0;
  }
  x022_actor_set_anim(0x4a,iVar3);
  iVar2 = x002_promotion_tier(0x15);
  iVar3 = 2;
  if (iVar2 == 0) {
    iVar3 = 0;
  }
  x022_actor_set_anim(0x4b,iVar3);
  iVar2 = x002_promotion_tier(0x1d);
  iVar3 = 2;
  if (iVar2 == 0) {
    iVar3 = 0;
  }
  x022_actor_set_anim(0x4c,iVar3);
  x022_actor_set_anim(0x3d,5);
  x022_actor_set_anim(0x20,0);
  x022_actor_set_anim(0x3e,5);
  iVar2 = x022_actor_get(0x46);
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  (*(volatile u16 *)0x06065928) = 0;
  (*(volatile u8 *)0x06065D7C) = 1;
  s1st_task_add(FN(0x06060778),0x100);
  x006_light_tint(9,9,7);
  iVar2 = x006_light_get();
  *(word *)(iVar2 + 0x20) = 0xddcc;
  *(word *)(iVar2 + 0x22) = 0x80af;
  x002_flag_set(0x111);
  s1st_wait_frames(1);
  x002_flag_clear(0x111);
  f_06062218(1,199,2,8);
  f_06062218(1,0xd0,2,8);
  f_06062218(1,0xcb,2,8);
  f_06062218(1,0xc6,2,8);
  f_06062218(1,0xd1,2,8);
  f_06062218(1,0xca,2,8);
  x022_wait(0x1e);
  x022_camera_move(0x3770000,0xffe00000,0x2790000,0);
  x022_wait(1);
  x022_camera_move(0x3770000,0xffe00000,0x25b0000,1);
  x022_camera_wait();
  x022_wait(1);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(0x1e);
  f_0605F574();
  f_0605FD54();
  x002_cutscene_end();
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
  return;
}

ORIG(0x0605F574) void f_0605F574(void)
{
  int iVar1;
  int iVar2;
  
  x022_wait(0x3c);
  x022_actor_set_anim(0x3e,6);
  x022_wait(0x1e);
  s1st_sound_cmd(0x214);
  x022_wait(0x28);
  s1st_task_remove(FN(0x06060778));
  x022_actor_set_speed(0x46,0x20000,0x10000);
  x022_actor_walk_to(0x46,0x3700000,0x2a00000);
  x022_actor_wait_move(0x46);
  while( true ) {
    iVar1 = x022_actor_get(0x46);
    *(dword *)(iVar1 + 0x10) = *(int *)(iVar1 + 0x10) + 0x10000;
    iVar1 = x022_actor_get(0x46);
    iVar2 = x022_actor_get(0x46);
    *(undefined4 *)(iVar1 + 0x40) = *(undefined4 *)(iVar2 + 0x10);
    iVar1 = x022_actor_get(0x46);
    if ((int)0xffee0000 < *(int *)(iVar1 + 0x10)) break;
    s1st_wait_frames(1);
  }
  x022_actor_set_pos(0x46,0x10000000,0x10000000);
  x022_actor_set_anim(0x3e,1);
  x022_wait(0x14);
  x022_actor_turn_to(0x3e,0);
  x022_wait(0x28);
  x022_actor_set_pos(0x40,0x3900000,0x5e00000);
  x022_actor_set_pos(0x41,0x3500000,0x6000000);
  x022_actor_set_pos(0x42,0x3a00000,0x6100000);
  x022_actor_set_pos(0x43,0x3a00000,0x6300000);
  x022_actor_set_pos(0x44,0x3300000,0x6200000);
  x022_actor_set_pos(0x45,0x3e00000,0x5e00000);
  x022_camera_set_speed(0xc0000,0x60000);
  iVar1 = (*(volatile u32 *)0x0603CA80);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x1000;
  *(dword *)(iVar1 + 4) = 0xfe0c0000;
  x022_camera_move(0x3530000,0xffa00000,0x5ee0000,1);
  x022_camera_wait();
  x022_wait(0x3c);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x7800;
  x022_camera_move(0x3700000,0xffe00000,0x2d00000,1);
  x022_camera_wait();
  x022_wait(0x1e);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_wait(0x14);
  x022_actor_set_speed(0x3e,0x30000,0x10000);
  x022_actor_set_anim(0x3e,2);
  x022_actor_walk_to(0x3e,0x3700000,0x2d00000);
  x022_actor_wait_move(0x3e);
  x022_actor_set_anim(0x3e,1);
  x022_wait(0x14);
  x022_actor_boing(0x3e,1);
  x022_actor_wait_script(0x3e);
  (*(volatile u32 *)0x06023B04) = 0x9ad;
  x022_say_face(0x3e,0x80,0x1f);
  x022_wait(0x14);
  x022_actor_boing(0x4a,1);
  x022_actor_wait_script(0x4a);
  x022_wait(0xf);
  x022_actor_boing(0x4a,3);
  x022_actor_wait_script(0x4a);
  x022_wait(0x1e);
  iVar2 = x002_promotion_tier(0x14);
  iVar1 = 3;
  if (iVar2 == 0) {
    iVar1 = 1;
  }
  x022_actor_set_anim(0x4a,iVar1);
  x022_wait(4);
  iVar1 = x022_actor_get(0x4a);
  if (iVar1 != 0) {
    x022_actor_set_pos(0x14,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
  }
  x022_actor_set_pos(0x4a,0x10000000,0x10000000);
  x022_actor_set_anim(0x14,0);
  x022_wait(6);
  x022_actor_set_anim(0x14,1);
  x022_wait(0x3c);
  x022_actor_turn_to(0x14,0);
  x022_wait(0x1e);
  x022_actor_boing(0x14,1);
  x022_actor_wait_script(0x14);
  x022_wait(0x28);
  x022_actor_set_anim(0x3d,6);
  x022_wait(4);
  x022_actor_set_anim(0x3d,0);
  x022_wait(6);
  x022_actor_set_anim(0x3d,1);
  iVar2 = x002_promotion_tier(0x15);
  iVar1 = 3;
  if (iVar2 == 0) {
    iVar1 = 1;
  }
  x022_actor_set_anim(0x4b,iVar1);
  x022_wait(4);
  iVar1 = x022_actor_get(0x4b);
  if (iVar1 != 0) {
    x022_actor_set_pos(0x15,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
  }
  x022_actor_set_pos(0x4b,0x10000000,0x10000000);
  x022_actor_set_anim(0x15,0);
  x022_wait(6);
  x022_actor_set_anim(0x15,1);
  x022_wait(0x14);
  x022_actor_turn_to(0x3d,0);
  x022_actor_turn_to(0x15,0);
  x022_wait(0x1e);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_actor_boing(0x15,1);
  x022_actor_wait_script(0x15);
  x022_wait(10);
  x022_actors_face_each_other(0x3d,0x15);
  x022_wait(0x14);
  x022_say(0x15,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_wait(10);
  x022_say_face(0x3e,0x80,0x1f);
  x022_wait(0x1e);
  x022_actor_set_anim(0x4d,1);
  x022_wait(4);
  iVar1 = x022_actor_get(0x4d);
  if (iVar1 != 0) {
    x022_actor_set_pos(0x20,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
  }
  x022_actor_set_pos(0x4d,0x10000000,0x10000000);
  x022_actor_set_anim(0x20,0);
  x022_wait(6);
  x022_actor_set_anim(0x20,1);
  iVar2 = x002_promotion_tier(0x1d);
  iVar1 = 3;
  if (iVar2 == 0) {
    iVar1 = 1;
  }
  x022_actor_set_anim(0x4c,iVar1);
  x022_wait(4);
  iVar1 = x022_actor_get(0x4c);
  if (iVar1 != 0) {
    x022_actor_set_pos(0x1d,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
  }
  x022_actor_set_pos(0x4c,0x10000000,0x10000000);
  x022_actor_set_anim(0x1d,0);
  x022_wait(6);
  x022_actor_set_anim(0x1d,1);
  x022_wait(0x1e);
  x022_actor_turn_to(0x20,0);
  x022_actor_turn_to(0x1d,0);
  x022_wait(0x14);
  x022_actor_boing(0x20,1);
  x022_actor_boing(0x1d,1);
  x022_actor_wait_script(0x1d);
  x022_wait(10);
  x022_actors_face_each_other(0x20,0x1d);
  x022_wait(0x28);
  x022_actor_set_pos(0x47,0x3700000,0x6300000);
  x022_actor_set_pos(0x48,0x3500000,0x6500000);
  x022_actor_set_pos(0x49,0x3900000,0x6500000);
  x022_say(0x47,0x80);
  x022_wait(10);
  x022_actor_turn_to(0x14,0);
  x022_actor_turn_to(0x3d,0);
  x022_actor_turn_to(0x15,0);
  x022_actor_turn_to(0x20,0);
  x022_actor_turn_to(0x1d,0);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x1000;
  x022_camera_move(0x3530000,0xffa00000,0x5ee0000,1);
  x022_camera_wait();
  x022_wait(0x1e);
  x022_say(0x15,0x80);
  x022_wait(10);
  x022_actor_set_speed(0x47,0x40000,0x20000);
  x022_actor_set_speed(0x48,0x40000,0x20000);
  x022_actor_set_speed(0x49,0x40000,0x20000);
  x022_actor_set_anim(0x47,2);
  x022_actor_walk_to(0x47,0x3700000,0x6100000);
  x022_actor_wait_move(0x47);
  x022_actor_set_anim(0x47,1);
  x022_actor_set_anim(0x48,2);
  x022_actor_walk_to(0x48,0x3700000,0x6300000);
  x022_actor_wait_move(0x48);
  x022_actor_set_anim(0x48,1);
  x022_actor_set_anim(0x49,2);
  x022_actor_walk_to(0x49,0x3900000,0x6300000);
  x022_actor_wait_move(0x49);
  x022_actor_set_anim(0x49,1);
  x022_actor_set_anim(0x47,2);
  x022_actor_walk_to(0x47,0x3700000,0x5f00000);
  x022_actor_wait_move(0x47);
  x022_actor_set_anim(0x47,1);
  x022_actor_set_anim(0x48,2);
  x022_actor_walk_to(0x48,0x3700000,0x6100000);
  x022_actor_wait_move(0x48);
  x022_actor_set_anim(0x48,1);
  x022_actor_set_anim(0x49,2);
  x022_actor_walk_to(0x49,0x3700000,0x6300000);
  x022_actor_wait_move(0x49);
  x022_actor_set_anim(0x49,1);
  x022_actor_turn_to(0x49,-0x8000);
  x022_actor_boing(0x47,1);
  x022_actor_wait_script(0x47);
  x022_actor_set_anim(0x47,4);
  x022_actor_wait_anim(0x47);
  x022_say(0x47,0x80);
  x022_actor_run_script(0x47,0x6063308);
  x022_wait(10);
  x022_actor_run_script(0x48,0x6063330);
  x022_wait(10);
  x022_actor_run_script(0x49,0x6063380);
  x022_camera_set_speed(0x40000,0x20000);
  iVar1 = (*(volatile u32 *)0x0603CA80);
  *(word *)((*(volatile u32 *)0x0603CA80) + 0x14) = 0x300;
  *(word *)(iVar1 + 2) = 0x800;
  x022_camera_move(0x3710000,0xffe00000,0x38b0000,1);
  x022_camera_wait();
  x022_wait(0x96);
  x022_actor_set_anim(0x47,3);
  x022_actor_wait_anim(0x47);
  x022_say_keep(0x47,0x80);
  iVar1 = x022_ask_yes_no(0x14,0);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9b4;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9b5;
  }
  x022_wait(0x14);
  x022_actor_set_anim(0x47,3);
  x022_actor_wait_anim(0x47);
  x022_say(0x47,0x80);
  x022_wait(0x1e);
  x022_actor_boing(0x20,2);
  x022_actor_wait_script(0x20);
  x022_wait(10);
  x022_actor_turn_to(0x20,0x1000);
  x022_actor_set_anim(0x20,4);
  x022_actor_wait_anim(0x20);
  (*(volatile u32 *)0x06023B04) = 0x9b6;
  x022_say(0x20,0x80);
  x022_wait(0x14);
  x022_actor_turn_to(0x47,-0x7000);
  x022_wait(0x14);
  x022_actor_set_anim(0x47,3);
  x022_actor_wait_anim(0x47);
  x022_say(0x47,0x80);
  x022_wait(0x1e);
  return;
}

ORIG(0x0605FD54) void f_0605FD54(void)
{
  word *pwVar1;
  int iVar2;
  
  x022_actor_run_script(0x47,0x60633d0);
  pwVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[10] = 0x2000;
  pwVar1[1] = 0x7800;
  *(dword *)(pwVar1 + 2) = 0xfe0c0000;
  x022_camera_move(0x3700000,0xffe00000,0x2d00000,1);
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x3100000,0x2d00000);
  x022_actor_set_anim(0x15,2);
  x022_actor_walk_to(0x15,0x3b00000,0x2f00000);
  x022_wait(10);
  x022_actor_set_anim(0x20,2);
  x022_actor_walk_to(0x20,0x3300000,0x2f00000);
  x022_actor_set_anim(0x1d,2);
  x022_actor_walk_to(0x1d,0x3900000,0x3100000);
  x022_wait(10);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x3500000,0x3100000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x022_actor_turn_toward(0x14,0x3e);
  x022_actor_turn_toward(0x3d,0x3e);
  x022_actor_set_anim(0x3d,1);
  x022_actor_turn_toward(0x15,0x3e);
  x022_actor_set_anim(0x15,1);
  x022_actor_turn_toward(0x20,0x3e);
  x022_actor_set_anim(0x20,1);
  x022_actor_turn_toward(0x1d,0x3e);
  x022_actor_set_anim(0x1d,1);
  x022_wait(0x28);
  x022_actor_boing(0x47,1);
  x022_actor_wait_script(0x47);
  x022_wait(10);
  x022_actor_set_anim(0x47,3);
  x022_actor_wait_anim(0x47);
  x022_wait(0x14);
  x022_say(0x47,0x80);
  x022_wait(0x14);
  x022_actor_set_anim(0x3e,4);
  x022_actor_wait_anim(0x3e);
  x022_say_face(0x3e,0x100,0x1f);
  x022_wait(0x14);
  x022_actor_boing(0x47,3);
  x022_actor_wait_script(0x47);
  x022_wait(10);
  x022_say(0x47,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x3e,1);
  x022_actor_wait_script(0x3e);
  x022_wait(10);
  x022_say_face(0x3e,0x200,0x1f);
  x022_wait(10);
  x022_actor_set_anim(0x47,4);
  x022_actor_wait_anim(0x47);
  x022_wait(10);
  x022_say(0x47,0x80);
  x022_wait(0x14);
  x022_actor_turn_to(0x3e,0x4000);
  x022_actor_run_script(0x3e,0x60633f8);
  x022_actor_wait_script(0x3e);
  x022_wait(10);
  x022_actor_turn_to(0x3e,0);
  x022_wait(0x14);
  x022_say_face(0x3e,0x100,0x1f);
  x022_wait(0x1e);
  x022_actor_turn_toward(0x3e,0x1d);
  x022_wait(10);
  x022_say_face(0x3e,0x200,0x1f);
  x022_wait(0x1e);
  x022_actor_boing(0x1d,2);
  x022_actor_wait_script(0x1d);
  x022_say(0x1d,0x80);
  x022_actors_face_each_other(0x47,0x1d);
  x022_wait(10);
  x022_actor_set_anim(0x1d,3);
  x022_actor_wait_anim(0x1d);
  x022_actor_set_anim(0x47,3);
  x022_actor_wait_anim(0x47);
  x022_actor_turn_toward(0x1d,0x3e);
  x022_actor_turn_toward(0x47,0x3e);
  x022_say(0x47,0x80);
  x022_wait(0x1e);
  x022_actor_boing(0x20,2);
  x022_actor_wait_script(0x20);
  x022_wait(10);
  x022_actor_turn_to(0x20,0);
  x022_wait(0x14);
  x022_actor_turn_toward(0x20,0x1d);
  x022_wait(10);
  x022_say(0x20,0x80);
  x022_actor_turn_toward(0x1d,0x20);
  x022_actor_balloon(0x1d,8);
  x022_wait(0x32);
  x022_actor_turn_toward(0x1d,0x3e);
  x022_wait(0x14);
  x022_actor_boing(0x1d,1);
  x022_actor_wait_script(0x1d);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3e,0x3f);
  x022_wait(0x28);
  x022_actor_turn_to(0x3e,0);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3e,0x1d);
  x022_wait(10);
  x022_actor_set_anim(0x3e,4);
  x022_actor_wait_anim(0x3e);
  x022_say_face(0x3e,0x80,0x1f);
  x022_wait(10);
  x022_actors_face_each_other(0x3d,0x15);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3d,0x14);
  x022_actor_turn_toward(0x15,0x14);
  x022_actor_boing(0x15,1);
  x022_actor_wait_script(0x15);
  x022_say(0x15,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_actor_turn_toward(0x14,0x47);
  x022_wait(10);
  x022_actor_turn_toward(0x47,0x14);
  x022_say(0x47,0x80);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_actor_turn_to(0x3e,-0x8000);
  x022_actor_set_anim(0x3e,2);
  x022_actor_walk_to(0x3e,0x3700000,0x2300000);
  x022_actors_face_each_other(0x47,0x14);
  x022_wait(10);
  x022_actor_turn_to(0x14,-0x8000);
  x022_actor_turn_to(0x47,-0x8000);
  x022_wait(10);
  pwVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[10] = 0x4000;
  *pwVar1 = 0xf556;
  pwVar1[1] = 0;
  x022_camera_move(0x3700000,0xffe00000,0x2580000,1);
  x022_camera_wait();
  x022_actor_set_anim(0x3e,1);
  x022_wait(0x3c);
  x022_actor_set_anim(0x3e,7);
  x022_wait(0x3c);
  s1st_sound_cmd(0x21d);
  (*(volatile u32 *)0x06023AF4) = 10;
  x022_fade_color(0xff,0xff,0xff);
  s1st_fade_wait();
  f_0606244C(0x102,0x606350c);
  x022_wait(10);
  s1st_sound_cmd(0x21f);
  x005_camera_shake(0x10000,1);
  (*(volatile u32 *)0x06023AF4) = 0x5a;
  x022_fade_color(0,0,0);
  x022_wait(0x1e);
  x022_camera_set_speed(0x200000,0x100000);
  pwVar1 = (*(u16 *volatile *)0x0603CA80);
  *(*(u16 *volatile *)0x0603CA80) = 0xf1c8;
  *(dword *)(pwVar1 + 2) = 0xfeaaaaab;
  x022_camera_move(0x3700000,0xffc00000,0x2580000,1);
  x022_camera_wait();
  iVar2 = f_060623B4(0x101);
  *(undefined1 *)(iVar2 + 0x5c) = 3;
  s1st_task_add(FN(0x06061050),0x100);
  pwVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[10] = 0x6000;
  pwVar1[1] = 0x8000;
  x022_camera_move(0x3700000,0xffc00000,0x2d00000,1);
  x022_camera_wait();
  x022_wait(0x5a);
  iVar2 = f_060623B4(0x102);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  s1st_task_remove(FN(0x06061050));
  s1st_sound_cmd(0x220);
  x005_camera_shake(0,0x5a);
  x022_wait(0x1e);
  x022_actor_set_anim(0x3e,1);
  x022_actor_turn_to(0x3e,0);
  x022_wait(10);
  x022_say_face(0x3e,0x80,0x1f);
  x022_camera_set_speed(0x30000,0x18000);
  pwVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[10] = 0x1000;
  *pwVar1 = 0xec00;
  pwVar1[1] = 0x7800;
  *(dword *)(pwVar1 + 2) = 0xfe000000;
  x022_camera_move(0x3700000,0xffe00000,0x2d00000,1);
  x022_wait(0x1e);
  x022_actors_face_each_other(0x14,0x15);
  x022_wait(10);
  x022_actor_set_anim(0x15,3);
  x022_actor_wait_anim(0x15);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_actor_turn_toward(0x3d,0x14);
  x022_actor_turn_toward(0x1d,0x14);
  x022_actor_turn_toward(0x20,0x14);
  x022_wait(0x14);
  x022_actor_set_anim(0x1d,2);
  iVar2 = x022_actor_get(0x14);
  if (iVar2 != 0) {
    x022_actor_walk_to(0x1d,*(int *)(iVar2 + 0xc),*(int *)(iVar2 + 0x14));
  }
  x022_actor_wait_move(0x1d);
  x022_actor_set_pos(0x1d,0x10000000,0x10000000);
  x022_actor_set_anim(0x20,2);
  iVar2 = x022_actor_get(0x14);
  if (iVar2 != 0) {
    x022_actor_walk_to(0x20,*(int *)(iVar2 + 0xc),*(int *)(iVar2 + 0x14));
  }
  x022_actor_wait_move(0x20);
  x022_actor_set_pos(0x20,0x10000000,0x10000000);
  x022_actor_set_anim(0x15,2);
  iVar2 = x022_actor_get(0x14);
  if (iVar2 != 0) {
    x022_actor_walk_to(0x15,*(int *)(iVar2 + 0xc),*(int *)(iVar2 + 0x14));
  }
  x022_actor_wait_move(0x15);
  x022_actor_set_pos(0x15,0x10000000,0x10000000);
  x022_actor_set_anim(0x3d,2);
  iVar2 = x022_actor_get(0x14);
  if (iVar2 != 0) {
    x022_actor_walk_to(0x3d,*(int *)(iVar2 + 0xc),*(int *)(iVar2 + 0x14));
  }
  x022_actor_wait_move(0x3d);
  x022_actor_set_pos(0x3d,0x10000000,0x10000000);
  x022_actor_turn_to(0x14,0x47);
  x022_wait(10);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_actor_set_anim(0x47,3);
  x022_actor_wait_anim(0x47);
  x022_wait(0x14);
  x022_actor_set_speed(0x14,0x40000,0x20000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x3500000,0x2b00000);
  x022_actor_set_anim(0x47,2);
  x022_actor_walk_to(0x47,0x3700000,0x2d00000);
  x022_actor_wait_move(0x47);
  x022_actor_set_anim(0x47,1);
  x022_actor_set_anim(0x14,1);
  x022_actor_turn_to(0x47,0);
  x022_say(0x47,0x80);
  (*(u16 *volatile *)0x0603CA80)[10] = 0x4000;
  x022_camera_set_speed(0x100000,0x80000);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x1000;
  x022_camera_move(0x3700000,0xffe00000,0x4100000,1);
  x022_camera_wait();
  x022_wait(0x1e);
  x022_actor_set_anim(0x48,3);
  x022_actor_wait_anim(0x48);
  x022_actor_run_script(0x48,0x606341c);
  x022_actor_set_anim(0x49,3);
  x022_actor_wait_anim(0x49);
  x022_actor_run_script(0x49,0x60634a8);
  (*(u16 *volatile *)0x0603CA80)[10] = 0x1000;
  x022_camera_set_speed(0x40000,0x20000);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x7800;
  x022_camera_follow(0x14,1);
  x022_wait(0x5a);
  x022_actor_turn_toward(0x47,0x14);
  x022_wait(10);
  x022_actor_set_anim(0x47,3);
  x022_actor_wait_anim(0x47);
  x022_say(0x47,0x80);
  x002_prefetch_exit(2);
  x022_wait(10);
  x022_actor_turn_toward(0x14,0x47);
  x022_wait(10);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_wait(10);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x8000;
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x3500000,0x2300000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x3700000,0x2100000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x022_actor_turn_to(0x14,0);
  x022_actor_set_anim(0x47,2);
  x022_actor_walk_to(0x47,0x3700000,0x2500000);
  x022_actor_wait_move(0x47);
  x022_actor_set_anim(0x47,1);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_actor_turn_to(0x14,-0x8000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x3700000,0xd30000);
  x022_actor_set_anim(0x3e,2);
  x022_actor_walk_to(0x3e,0x3700000,0xd30000);
  x022_wait(0x14);
  x022_actor_set_anim(0x47,2);
  x022_actor_walk_to(0x47,0x3700000,0xd30000);
  x022_wait(0x1e);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  return;
}

ORIG(0x060606C4) void f_060606C4(void)
{
  int iVar1;
  int iVar2;
  
  if ((*(volatile u8 *)0x06065D79) == '\0') {
    iVar1 = x022_actor_get(0x3e);
    *(int *)(iVar1 + 0x10) = *(int *)(iVar1 + 0x10) + -0x8000;
    iVar1 = x022_actor_get(0x3e);
    iVar2 = x022_actor_get(0x3e);
    *(undefined4 *)(iVar1 + 0x40) = *(undefined4 *)(iVar2 + 0x10);
    iVar1 = x022_actor_get(0x3e);
    if (*(int *)(iVar1 + 0x10) < (int)0xffb80000) {
      (*(volatile u8 *)0x06065D79) = '\x01';
    }
  }
  else if ((*(volatile u8 *)0x06065D79) == '\x01') {
    iVar1 = x022_actor_get(0x3e);
    iVar2 = s1st_cos((int)(*(volatile s16 *)0x06065D7A));
    iVar2 = s1st_slMulFX(iVar2,0xfff80000);
    *(dword *)(iVar1 + 0x10) = iVar2 - 0x480000;
    iVar1 = x022_actor_get(0x3e);
    iVar2 = x022_actor_get(0x3e);
    *(undefined4 *)(iVar1 + 0x40) = *(undefined4 *)(iVar2 + 0x10);
    (*(volatile s16 *)0x06065D7A) = (*(volatile s16 *)0x06065D7A) + 0x222;
  }
  return;
}

ORIG(0x06060778) void f_06060778(void)
{
  int iVar1;
  int iVar2;
  
  if ((*(volatile u8 *)0x06065D7C) == '\0') {
    iVar1 = x022_actor_get(0x46);
    *(int *)(iVar1 + 0x10) = *(int *)(iVar1 + 0x10) + -0x8000;
    iVar1 = x022_actor_get(0x46);
    iVar2 = x022_actor_get(0x46);
    *(undefined4 *)(iVar1 + 0x40) = *(undefined4 *)(iVar2 + 0x10);
    iVar1 = x022_actor_get(0x46);
    if (*(int *)(iVar1 + 0x10) < (int)0xffb80000) {
      (*(volatile u8 *)0x06065D7C) = '\x01';
    }
  }
  else {
    iVar1 = x022_actor_get(0x46);
    iVar2 = s1st_cos((int)(*(volatile s16 *)0x06065928));
    iVar2 = s1st_slMulFX(iVar2,0xfff80000);
    *(dword *)(iVar1 + 0x10) = iVar2 - 0x480000;
    iVar1 = x022_actor_get(0x46);
    iVar2 = x022_actor_get(0x46);
    *(undefined4 *)(iVar1 + 0x40) = *(undefined4 *)(iVar2 + 0x10);
    (*(volatile s16 *)0x06065928) = (*(volatile s16 *)0x06065928) + 0x222;
  }
  return;
}

ORIG(0x06060828) void f_06060828(void)
{
  bool bVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  dword *pdVar5;
  int iVar6;
  
  (*(volatile u8 *)0x06065D78) = 0;
  iVar4 = 0;
  iVar6 = 0;
  pdVar5 = (dword *)0x6065930;
  do {
    *pdVar5 = 0xffff;
    iVar3 = 0;
    iVar2 = 0;
    do {
      (&(*(volatile u8 *)0x06065960))[iVar2 + iVar6] = 0;
      iVar3 = iVar3 + 1;
      iVar2 = iVar2 + 0x24;
    } while (iVar3 < 10);
    iVar6 = iVar6 + 0x168;
    iVar4 = iVar4 + 1;
    bVar1 = 2 < iVar4;
    pdVar5 = pdVar5 + 1;
  } while (!bVar1);
  (*(volatile u32 *)0x06023AF4) = (uint)bVar1;
  x022_fade_color(200,0,200);
  s1st_fade_wait();
  s1st_sound_cmd(0x248);
  (*(volatile u32 *)0x06023AF4) = (uint)bVar1;
  x022_fade_color(-0x10,-0x40,-0x10);
  s1st_fade_wait();
  s1st_task_add(FN(0x060608F0),0x100);
  s1st_task_add(FN(0x06060FC4),0x100);
  return;
}

ORIG(0x060608F0) void f_060608F0(void)
{
  u32 pipe_frame[24];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  dword dVar7;
  int iVar8;
  int iVar9;
  undefined4 *puVar10;
  uint uVar11;
  
  (*(int *)((u8 *)pipe_frame + 0x18)) = x008_unit_obj(0x46);
  iVar4 = 0;
  (*(int *)((u8 *)pipe_frame + 0x2C)) = 0;
  (*(int *)((u8 *)pipe_frame + 0x34)) = 0;
  puVar10 = (undefined4 *)0x6065940;
  do {
    if (((*(char *)(puVar10 + 8) == '\0') && (-1 < (*(volatile s8 *)0x06065D78))) &&
       (iVar2 = s1st_rand_n(100), iVar2 < 10)) {
      iVar2 = 0;
      (*(int *)((u8 *)pipe_frame + 0x30)) = 0;
      do {
        if (iVar2 == 0) {
          iVar4 = 0;
          *(undefined1 *)(puVar10 + 8) = 1;
          *puVar10 = 0;
          puVar10[1] = 0;
          puVar10[2] = 0;
          (*(volatile s8 *)0x06065D78) = '\x01';
        }
        else {
          uVar11 = s1st_rand16();
          iVar4 = iVar4 + 6 +
                  uVar11 + ((int)uVar11 / 6 + ((int)uVar11 >> 0x1f) +
                           (uint)((uVar11 & 0x80000000) != 0)) * -6;
          iVar5 = s1st_rand16();
          iVar6 = s1st_rand16();
          iVar8 = (*(int *)((u8 *)pipe_frame + 0x30)) + (*(int *)((u8 *)pipe_frame + 0x34));
          iVar1 = iVar4;
          iVar9 = s1st___sdivsi3(iVar5,iVar4);
          iVar5 = iVar4 - (iVar5 - iVar9 * iVar4);
          iVar1 = s1st___sdivsi3(iVar6,iVar1);
          *(int *)(iVar8 + 0x6065940) = (iVar5 - (iVar6 - iVar1 * iVar4)) * 0x10000;
          iVar5 = s1st_rand16();
          iVar6 = s1st_rand16();
          iVar1 = iVar4;
          iVar9 = s1st___sdivsi3(iVar5,iVar4);
          iVar5 = iVar4 - (iVar5 - iVar9 * iVar4);
          iVar1 = s1st___sdivsi3(iVar6,iVar1);
          *(int *)(iVar8 + 0x6065944) = ((iVar5 - (iVar6 - iVar1 * iVar4)) + -8) * 0x10000;
          iVar5 = s1st_rand16();
          iVar6 = s1st_rand16();
          iVar1 = iVar4;
          iVar9 = s1st___sdivsi3(iVar5,iVar4);
          iVar5 = iVar4 - (iVar5 - iVar9 * iVar4);
          iVar1 = s1st___sdivsi3(iVar6,iVar1);
          *(int *)(iVar8 + 0x6065948) = (iVar5 - (iVar6 - iVar1 * iVar4)) * 0x10000;
        }
        iVar2 = iVar2 + 1;
        (*(int *)((u8 *)pipe_frame + 0x30)) = (*(int *)((u8 *)pipe_frame + 0x30)) + 0x24;
      } while (iVar2 < 10);
    }
    puVar10 = puVar10 + 0x5a;
    (*(int *)((u8 *)pipe_frame + 0x34)) = (*(int *)((u8 *)pipe_frame + 0x34)) + 0x168;
    (*(int *)((u8 *)pipe_frame + 0x2C)) = (*(int *)((u8 *)pipe_frame + 0x2C)) + 1;
  } while ((*(int *)((u8 *)pipe_frame + 0x2C)) < 3);
  (*(int *)((u8 *)pipe_frame + 0x2C)) = 0;
  iVar4 = 0;
  do {
    if (((&(*(volatile s8 *)0x06065960))[iVar4] != '\0') && ((*(int *)((u8 *)pipe_frame + 0x18)) != 0)) {
      iVar5 = 0;
      s1st_15676();
      iVar1 = 0;
      s1st_slLookAt(0x6023ae0,0x6023ad0,(int)(*(volatile s16 *)0x06023A1C));
      (*(int *)((u8 *)pipe_frame + 0x1C)) = 0;
      (*(int *)((u8 *)pipe_frame + 0x20)) = 0;
      dVar7 = 0x6065940;
      iVar2 = 0;
      do {
        iVar6 = iVar2 + iVar4;
        (*(int *)((u8 *)pipe_frame + 0x1C)) = (*(int *)((u8 *)pipe_frame + 0x1C)) + *(int *)(iVar6 + 0x6065940);
        (*(int *)((u8 *)pipe_frame + 0x20)) = (*(int *)((u8 *)pipe_frame + 0x20)) + *(int *)(iVar6 + 0x6065944);
        iVar5 = iVar5 + *(int *)(iVar6 + 0x6065948);
        (*(int *)((u8 *)pipe_frame + 0xC)) = *(int *)((*(int *)((u8 *)pipe_frame + 0x18)) + 0xc) + (*(int *)((u8 *)pipe_frame + 0x1C));
        (*(int *)((u8 *)pipe_frame + 0x10)) = (*(int *)((*(int *)((u8 *)pipe_frame + 0x18)) + 0x10) + (*(int *)((u8 *)pipe_frame + 0x20))) - 0x200000;
        (*(int *)((u8 *)pipe_frame + 0x14)) = *(int *)((*(int *)((u8 *)pipe_frame + 0x18)) + 0x14) + iVar5;
        s1st_15676();
        s1st_slTranslate((*(int *)((u8 *)pipe_frame + 0xC)),(*(int *)((u8 *)pipe_frame + 0x10)),(*(int *)((u8 *)pipe_frame + 0x14)));
        s1st_slCalcPoint(0,0,0,(int)&(*(int *)((u8 *)pipe_frame + 0x0)));
        s1st_15650();
        uVar11 = s1st_rand16();
        iVar6 = uVar11 + ((int)uVar11 / 3 + ((int)uVar11 >> 0x1f) +
                         (uint)((uVar11 & 0x80000000) != 0)) * -3;
        if (iVar6 == 1) {
          uVar11 = s1st_rand16();
          iVar6 = ((int)uVar11 >> 4) +
                  ((int)((uint)((uVar11 & 0x80000000) != 0) + ((int)uVar11 >> 4)) >> 1) * -2 + 1;
          if ((iVar1 != 0) && (iVar1 != 9)) {
            (*(int *)((u8 *)pipe_frame + 0x4)) = (*(int *)((u8 *)pipe_frame + 0x4)) + iVar6 * -0x10000;
          }
          iVar9 = s1st_C9F4((int)&(*(int *)((u8 *)pipe_frame + 0x0)),iVar4 + dVar7 + 0xc);
          *(int *)(iVar2 + iVar4 + 0x606595c) = iVar9;
          if ((iVar1 != 0) && (iVar1 != 9)) {
            (*(int *)((u8 *)pipe_frame + 0x4)) = (*(int *)((u8 *)pipe_frame + 0x4)) + iVar6 * 0x20000;
          }
LAB_06060cb6:
          s1st_C9F4((int)&(*(int *)((u8 *)pipe_frame + 0x0)),iVar4 + dVar7 + 0x14);
        }
        else if (iVar6 < 2) {
          if (iVar6 == 0) {
            uVar11 = s1st_rand16();
            iVar6 = ((int)uVar11 >> 4) +
                    ((int)((uint)((uVar11 & 0x80000000) != 0) + ((int)uVar11 >> 4)) >> 1) * -2 + 1;
            if ((iVar1 != 0) && (iVar1 != 9)) {
              (*(int *)((u8 *)pipe_frame + 0x0)) = (*(int *)((u8 *)pipe_frame + 0x0)) + iVar6 * -0x10000;
            }
            iVar9 = s1st_C9F4((int)&(*(int *)((u8 *)pipe_frame + 0x0)),iVar4 + dVar7 + 0xc);
            *(int *)(iVar2 + iVar4 + 0x606595c) = iVar9;
            if ((iVar1 != 0) && (iVar1 != 9)) {
              (*(int *)((u8 *)pipe_frame + 0x0)) = (*(int *)((u8 *)pipe_frame + 0x0)) + iVar6 * 0x20000;
            }
            goto LAB_06060cb6;
          }
        }
        else if (iVar6 == 2) {
          uVar11 = s1st_rand16();
          iVar6 = ((int)uVar11 >> 4) +
                  ((int)((uint)((uVar11 & 0x80000000) != 0) + ((int)uVar11 >> 4)) >> 1) * -2 + 1;
          if ((iVar1 != 0) && (iVar1 != 9)) {
            (*(int *)((u8 *)pipe_frame + 0x8)) = (*(int *)((u8 *)pipe_frame + 0x8)) + iVar6 * -0x10000;
          }
          iVar9 = s1st_C9F4((int)&(*(int *)((u8 *)pipe_frame + 0x0)),iVar4 + dVar7 + 0xc);
          *(int *)(iVar2 + iVar4 + 0x606595c) = iVar9;
          if ((iVar1 != 0) && (iVar1 != 9)) {
            (*(int *)((u8 *)pipe_frame + 0x8)) = (*(int *)((u8 *)pipe_frame + 0x8)) + iVar6 * 0x20000;
          }
          goto LAB_06060cb6;
        }
        dVar7 = dVar7 + 0x24;
        iVar1 = iVar1 + 1;
        iVar2 = iVar2 + 0x24;
      } while (iVar1 < 10);
      s1st_15650();
    }
    iVar4 = iVar4 + 0x168;
    (*(int *)((u8 *)pipe_frame + 0x2C)) = (*(int *)((u8 *)pipe_frame + 0x2C)) + 1;
  } while ((*(int *)((u8 *)pipe_frame + 0x2C)) < 3);
  (*(int *)((u8 *)pipe_frame + 0x2C)) = 0;
  iVar4 = 0;
  do {
    iVar1 = s1st_rand16();
    iVar2 = iVar1;
    if (iVar1 < 0) {
      iVar2 = iVar1 + 0x1f;
    }
    (*(uint *)((u8 *)pipe_frame + 0x24)) = iVar1 + (iVar2 >> 5) * -0x20 & 0xff;
    iVar1 = s1st_rand16();
    iVar2 = iVar1;
    if (iVar1 < 0) {
      iVar2 = iVar1 + 0x1f;
    }
    (*(uint *)((u8 *)pipe_frame + 0x28)) = iVar1 + (iVar2 >> 5) * -0x20 & 0xff;
    iVar1 = s1st_rand16();
    iVar2 = iVar1;
    if (iVar1 < 0) {
      iVar2 = iVar1 + 0x1f;
    }
    iVar9 = 0;
    iVar6 = 0x24;
    iVar5 = 0;
    uVar11 = iVar1 + (iVar2 >> 5) * -0x20 & 0xff;
    *(uint *)((*(int *)((u8 *)pipe_frame + 0x2C)) * 4 + 0x6065930) = uVar11 << 10 | (*(uint *)((u8 *)pipe_frame + 0x28)) << 5 | 0x8000 | (*(uint *)((u8 *)pipe_frame + 0x24));
    do {
      iVar2 = iVar5 + iVar4;
      if ((&(*(volatile s8 *)0x06065960))[iVar2] == '\x01') {
        (*(volatile u16 *)0x06063548) = (undefined2)*(undefined4 *)(iVar2 + 0x606594c);
        (*(volatile u16 *)0x0606354A) = (undefined2)*(undefined4 *)(iVar2 + 0x6065950);
        iVar1 = iVar6 + iVar4;
        (*(volatile u16 *)0x0606354C) = (undefined2)*(undefined4 *)(iVar1 + 0x606594c);
        (*(volatile u16 *)0x0606354E) = (undefined2)*(undefined4 *)(iVar1 + 0x6065950);
        (*(volatile u16 *)0x06063550) = (undefined2)*(undefined4 *)(iVar1 + 0x6065954);
        (*(volatile u16 *)0x06063552) = (undefined2)*(undefined4 *)(iVar1 + 0x6065958);
        (*(volatile u16 *)0x06063554) = (undefined2)*(undefined4 *)(iVar2 + 0x6065954);
        (*(volatile u16 *)0x06063556) = (undefined2)*(undefined4 *)(iVar2 + 0x6065958);
        (*(volatile u16 *)0x06063542) = (undefined2)*(undefined4 *)((*(int *)((u8 *)pipe_frame + 0x2C)) * 4 + 0x6065930);
        if (((*(volatile s8 *)0x06065D78) == '\x01') && (iVar2 = s1st_rand_n(100), iVar2 < 0x19)) {
          (*(volatile u8 *)0x06065920) = (undefined1)((*(uint *)((u8 *)pipe_frame + 0x24)) << 2);
          (*(volatile u8 *)0x06065921) = (undefined1)((*(uint *)((u8 *)pipe_frame + 0x28)) << 2);
          (*(volatile u8 *)0x06065922) = (undefined1)(uVar11 << 2);
        }
        uVar3 = *(int *)(iVar5 + iVar4 + 0x606595c) + *(int *)(iVar6 + iVar4 + 0x606595c);
        s1st_05544(0x606353c,((int)(uVar3 + ((uVar3 & 0x80000000) != 0)) >> 1) + 0x800000);
      }
      iVar6 = iVar6 + 0x24;
      iVar9 = iVar9 + 1;
      iVar5 = iVar5 + 0x24;
    } while (iVar9 < 9);
    iVar4 = iVar4 + 0x168;
    (*(int *)((u8 *)pipe_frame + 0x2C)) = (*(int *)((u8 *)pipe_frame + 0x2C)) + 1;
  } while ((*(int *)((u8 *)pipe_frame + 0x2C)) < 3);
  (*(int *)((u8 *)pipe_frame + 0x2C)) = 0;
  dVar7 = 0x6065940;
  iVar4 = 0;
  do {
    iVar6 = 0;
    iVar5 = 0x24;
    iVar1 = 1;
    iVar2 = 0;
    do {
      if (((&(*(volatile s8 *)0x06065960))[iVar2 + iVar4] == '\x02') && ((&(*(volatile s8 *)0x06065960))[iVar5 + iVar4] == '\x01'))
      {
        (&(*(volatile s8 *)0x06065960))[iVar5 + iVar4] = '\x02';
        if (iVar1 == 9) {
          iVar2 = 0;
          iVar1 = 0;
          do {
            (&(*(volatile s8 *)0x06065960))[iVar1 + iVar4] = 0;
            iVar2 = iVar2 + 1;
            iVar1 = iVar1 + 0x24;
          } while (iVar2 < 10);
          iVar2 = 0;
          if ((*(volatile s8 *)0x06065D78) == -1) {
            do {
              if (*(char *)(dVar7 + 0x20) != '\0') {
                (*(volatile s8 *)0x06065D78) = -2;
              }
              iVar2 = iVar2 + 1;
            } while (iVar2 < 3);
            if ((*(volatile s8 *)0x06065D78) == -1) {
              (*(volatile u32 *)0x06023AF4) = 1;
              x022_fade_color(-0x10,-0x40,-0x10);
              (*(volatile s8 *)0x06065D78) = -9;
              s1st_task_remove(FN(0x060608F0));
            }
            else {
              (*(volatile s8 *)0x06065D78) = -1;
            }
          }
        }
        break;
      }
      if (((&(*(volatile s8 *)0x06065960))[iVar2 + iVar4] == '\x01') && ((&(*(volatile s8 *)0x06065960))[iVar5 + iVar4] == '\0')) {
        (&(*(volatile s8 *)0x06065960))[iVar5 + iVar4] = '\x01';
        if (iVar1 == 9) {
          *(undefined1 *)(dVar7 + 0x20) = 2;
        }
        break;
      }
      iVar5 = iVar5 + 0x24;
      iVar1 = iVar1 + 1;
      iVar6 = iVar6 + 1;
      iVar2 = iVar2 + 0x24;
    } while (iVar6 < 9);
    dVar7 = dVar7 + 0x168;
    iVar4 = iVar4 + 0x168;
    (*(int *)((u8 *)pipe_frame + 0x2C)) = (*(int *)((u8 *)pipe_frame + 0x2C)) + 1;
    if (2 < (*(int *)((u8 *)pipe_frame + 0x2C))) {
      return;
    }
  } while( true );
}

ORIG(0x06060FC4) void f_06060FC4(void)
{
  int iVar1;
  
  if ((*(volatile s8 *)0x06065D78) == '\x01') {
    iVar1 = s1st_rand_n(100);
    if (iVar1 < 0x19) {
      s1st_sound_cmd(0x248);
    }
    (*(volatile u32 *)0x06023AF4) = 1;
    x022_fade_color((u8)((int)(*(volatile u8 *)0x06065920)),(u8)((int)(*(volatile u8 *)0x06065921)),(u8)((int)(*(volatile u8 *)0x06065922)));
  }
  if ('\0' < (*(volatile s8 *)0x06065D78)) {
    (*(volatile s8 *)0x06065D78) = (*(volatile s8 *)0x06065D78) + '\x01';
    if ('\x03' < (*(volatile s8 *)0x06065D78)) {
      (*(volatile u32 *)0x06023AF4) = (uint)('\x03' < (*(volatile s8 *)0x06065D78));
      x022_fade_color(-0x10,-0x40,-0x10);
      (*(volatile s8 *)0x06065D78) = '\0';
    }
  }
  return;
}

ORIG(0x06061050) uint f_06061050(void)
{
  uint uVar1;
  int iVar2;
  int iVar3;
  
  uVar1 = s1st_rand_n(100);
  if ((int)uVar1 < 0x32) {
    iVar2 = s1st_rand16();
    iVar3 = iVar2;
    if (iVar2 < 0) {
      iVar3 = iVar2 + 0x1f;
    }
    iVar3 = x005_obj_create(0x118c,(iVar2 + (iVar3 >> 5) * -0x20 + 0x360) * 0x10000,0xffd00000,
                            0x1880000);
    uVar1 = 0;
    if (iVar3 != 0) {
      x005_obj_set_anim(iVar3,1);
      x005_obj_set_script(iVar3,0x606355c);
      *(dword *)(iVar3 + 0x1c) = 0x8000;
      *(dword *)(iVar3 + 0x20) = 0x8000;
      *(dword *)(iVar3 + 0x24) = 0x8000;
      *(undefined1 *)(iVar3 + 0x5d) = 0;
      *(undefined1 *)(iVar3 + 0x61) = 0;
      *(byte *)(iVar3 + 0x62) = *(byte *)(iVar3 + 0x62) | 2;
      uVar1 = (int)*(char *)(iVar3 + 0x5c) | 0x40;
      *(char *)(iVar3 + 0x5c) = (char)uVar1;
    }
  }
  return uVar1;
}

ORIG(0x0606160C) int f_0606160C(void)
{
  int iVar1;
  int pipe_r0;
  
  iVar1 = (int)(*(volatile s8 *)0x060FFC13);
  if ((iVar1 != 1) && ((*(volatile u32 *)0x060636C4) != 0)) {
    pipe_r0 = ((s32 (*)())s1st_dma_copy)((*(volatile u32 *)0x060636C4),0x6065d90,0x40);
    iVar1 = pipe_r0;
  }
  return iVar1;
}

ORIG(0x0606163C) undefined4 f_0606163C(void)
{
  f_06061108();
  s1st_task_add(FN(0x0606212C),0x100);
  f_06062B10();
  f_06061184();
  s1st_task_add(FN(0x060612F0),0x100);
  s1st_task_add(FN(0x0606160C),10);
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#undef f_0605E710
void f_0605E710(void);

ORIG(0x0605E710) void f_0605E710(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_say_face(0x3e,0x80,0x1f);
  x022_actor_set_speed(0x3f,0x20000,0x10000);
  iVar2 = x022_actor_get(0x3f);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x3f,2);
  x022_actor_walk_to(0x3f,0x3700000,0x2e00000);
  x022_actor_wait_move(0x3f);
  x022_actor_set_anim(0x3f,1);
  x022_wait(1);
  iVar2 = x022_actor_get(0x3f);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  x022_wait(0x14);
  x022_actor_set_speed(0x3f,0x80000,0x40000);
  iVar2 = x022_actor_get(0x3f);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x3f,2);
  x022_actor_walk_to(0x3f,0x3700000,0x2c00000);
  x022_actor_wait_move(0x3f);
  x022_actor_set_anim(0x3f,1);
  x022_wait(1);
  iVar2 = x022_actor_get(0x3f);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  x022_actor_walk_to(0x3e,0x3700000,0x2a00000);
  x022_actor_wait_move(0x3e);
  s1st_sound_cmd(0x260);
  iVar2 = f_060623B4(0xc2);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = f_060623B4(0x109);
  *(undefined1 *)(iVar2 + 0x5c) = 3;
  f_0606244C(0x109,0x6062f64);
  x022_say_face(0x3e,0x200,0x1f);
  x022_wait(10);
  x022_actor_run_script_tgt(0x14,0x1003f,0x6062cd8);
  x022_actor_run_script_tgt(0x3d,0x1003f,0x6062cd8);
  x022_actor_run_script_tgt(0x15,0x1003f,0x6062cd8);
  x022_actor_run_script_tgt(0x20,0x1003f,0x6062cd8);
  x022_actor_run_script_tgt(0x1d,0x1003f,0x6062cd8);
  x022_actor_set_speed(0x3f,0x40000,0x20000);
  iVar2 = x022_actor_get(0x3f);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x3f,2);
  x022_actor_walk_to(0x3f,0x3700000,0x2d00000);
  x022_actor_wait_move(0x3f);
  x022_actor_set_anim(0x3f,1);
  x022_wait(1);
  iVar2 = x022_actor_get(0x3f);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  iVar2 = x022_actor_get(0x3e);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_hop(0x3e,3);
  x022_actor_walk_to(0x3e,0x3700000,0x2b00000);
  x022_actor_wait_move(0x3e);
  x022_wait(10);
  x022_actor_set_pos(0x3e,0x10000000,0x10000000);
  x022_actor_set_pos(0x47,0x3700000,0x2a80000);
  x022_actor_set_anim(0x47,0);
  f_0606244C(0x109,0x6062b8c);
  iVar2 = f_060623B4(0x109);
  *(undefined2 *)(iVar2 + 8) = 0;
  iVar2 = f_060623B4(0x109);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = f_060623B4(0xc2);
  *(undefined1 *)(iVar2 + 0x5c) = 3;
  s1st_sound_cmd(0xfb);
  x022_wait(0x28);
  x022_actor_run_script(0x14,0x6062b8c);
  x022_actor_run_script(0x3d,0x6062b8c);
  x022_actor_run_script(0x15,0x6062b8c);
  x022_actor_run_script(0x20,0x6062b8c);
  x022_actor_run_script(0x1d,0x6062b8c);
  x022_actor_set_anim(0x47,1);
  x022_wait(0x3c);
  s1st_sound_cmd(0x21b);
  x022_actor_boing(0x1d,3);
  x022_actor_wait_script(0x1d);
  iVar2 = x022_actor_get(0x1d);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x1d,2);
  x022_actor_walk_to(0x1d,0x3b00000,0x3200000);
  x022_actor_wait_move(0x1d);
  x022_actor_set_anim(0x1d,1);
  x022_wait(1);
  iVar2 = x022_actor_get(0x1d);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  iVar2 = x022_actor_get(0x20);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x20,2);
  x022_actor_walk_to(0x20,0x3300000,0x3200000);
  x022_actor_wait_move(0x20);
  x022_actor_set_anim(0x20,1);
  x022_wait(1);
  iVar2 = x022_actor_get(0x20);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  x022_actor_boing(0x20,3);
  x022_actor_wait_script(0x20);
  x022_actor_turn_to(0x3f,0);
  x022_wait(10);
  x022_actor_boing(0x1d,2);
  x022_actor_boing(0x20,2);
  x022_actor_wait_script(0x20);
  iVar2 = x022_actor_get(0x1d);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x1d,2);
  x022_actor_walk_to(0x1d,0x3b00000,0x3300000);
  x022_actor_wait_move(0x1d);
  x022_actor_set_anim(0x1d,1);
  x022_wait(1);
  iVar2 = x022_actor_get(0x1d);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  iVar2 = x022_actor_get(0x20);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x20,2);
  x022_actor_walk_to(0x20,0x3300000,0x3300000);
  x022_actor_wait_move(0x20);
  x022_actor_set_anim(0x20,1);
  x022_wait(1);
  iVar2 = x022_actor_get(0x20);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  x022_wait(0x1e);
  x022_actor_turn_to(0x3f,-0x8000);
  x022_wait(10);
  x022_actor_set_anim(0x3f,3);
  x022_actor_wait_anim(0x3f);
  x022_say(0x3f,0x100);
  x022_wait(0x14);
  x022_actor_set_anim(0x47,2);
  x022_wait(0x24);
  x022_actor_set_pos(0x47,0x10000000,0x10000000);
  x022_actor_set_pos(0x3e,0x3700000,0x2b00000);
  x022_actor_set_anim(0x3e,1);
  x022_wait(0x1e);
  iVar2 = x022_actor_get(0x3f);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x3f,2);
  x022_actor_walk_to(0x3f,0x3700000,0x2c00000);
  x022_actor_wait_move(0x3f);
  x022_actor_set_anim(0x3f,1);
  x022_wait(1);
  iVar2 = x022_actor_get(0x3f);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  iVar2 = x022_actor_get(0x3f);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x3f,2);
  x022_actor_walk_to(0x3f,0x3700000,0x2d00000);
  x022_actor_wait_move(0x3f);
  x022_actor_set_anim(0x3f,1);
  x022_wait(1);
  iVar2 = x022_actor_get(0x3f);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  x022_wait(0x14);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_wait(10);
  x022_actor_set_anim(0x3e,5);
  x022_wait(0x35);
  x022_actor_run_script(0x3e,0x6062b90);
  iVar2 = x022_actor_get(0x3e);
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  (*(volatile u16 *)0x06065D7A) = 0;
  (*(volatile u8 *)0x06065D79) = '\0';
  (*(volatile u32 *)0x06023AF4) = 0x96;
  x022_fade_color(-0x10,-0x40,-0x10);
  x022_say_face(0x3e,0x100,0x1f);
  x022_camera_set_speed(0x30000,0x18000);
  x022_camera_move(0x3770000,0xffe00000,0x25b0000,1);
  s1st_task_add(FN(0x060606C4),0x100);
  x022_actor_sprite_mode(0x3e,1);
  while ((*(volatile u8 *)0x06065D79) != '\x01') {
    s1st_wait_frames(1);
  }
  iVar2 = f_060623B4(0xc2);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = f_060623B4(0x109);
  *(undefined1 *)(iVar2 + 0x5c) = 3;
  f_0606244C(0x109,0x6062f84);
  iVar2 = x022_actor_get(0x46);
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  (*(volatile u16 *)0x06065928) = 0;
  (*(volatile u8 *)0x06065D7C) = '\0';
  x022_wait(0x14);
  s1st_task_add(FN(0x06060778),0x100);
  iVar2 = x022_actor_get(0x46);
  iVar2 = *(int *)(iVar2 + 0x58);
  *(word *)(iVar2 + 4) = 0x42c;
  *(word *)(iVar2 + 0x1c) = 0x1798;
  while ((*(volatile u8 *)0x06065D7C) != '\x01') {
    s1st_wait_frames(1);
  }
  f_06060828();
  x022_wait(300);
  x022_say(0x42,0x80);
  (*(s16 *volatile *)0x0603CA80)[10] = 0x4000;
  x022_camera_set_speed(0x200000,0x100000);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x1000;
  x022_camera_move(0x3530000,0xffa00000,0x5ee0000,1);
  x022_camera_wait();
  x022_wait(0x3c);
  x022_actor_set_anim(0x42,3);
  x022_actor_wait_anim(0x42);
  x022_say(0x42,0x80);
  x022_wait(0x14);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x7800;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  *(dword *)(puVar1 + 2) = 0xfe200000;
  *(*(u32 *volatile *)0x0603CA2C) = 0xfe200000;
  x022_camera_move(0x3700000,0xffe00000,0x3100000,0);
  x022_wait(0x1e);
  x022_actor_turn_toward(0x15,0x14);
  x022_say_keep(0x15,0x80);
  x022_actor_run_script_tgt(0x14,0x10015,0x6062cd8);
  iVar2 = x022_ask_yes_no(0x14,0);
  if (iVar2 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9a8;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9a9;
  }
  x022_wait(0x1e);
  x022_actor_run_script(0x14,0x6062b8c);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_wait(10);
  x022_actor_turn_toward(0x3d,0x14);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(0x14);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x1000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  *(dword *)(puVar1 + 2) = 0xfe000000;
  *(*(u32 *volatile *)0x0603CA2C) = 0xfe000000;
  x022_camera_move(0x3530000,0xffa00000,0x5ee0000,0);
  x022_wait(0x1e);
  x022_actor_set_anim(0x42,3);
  x022_actor_wait_anim(0x42);
  x022_actor_run_script(0x40,0x60630c0);
  x022_actor_run_script(0x41,0x60630c0);
  x022_actor_run_script(0x42,0x60630c0);
  x022_actor_run_script(0x43,0x60630c0);
  x022_actor_run_script(0x44,0x60630c0);
  x022_actor_run_script(0x45,0x60630c0);
  x022_actor_wait_script(0x45);
  (*(volatile u32 *)0x06023B04) = 0x9aa;
  x022_say(0x42,0x80);
  x022_wait(0x1e);
  x022_say(0x3d,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x42,1);
  x022_actor_wait_script(0x42);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x7800;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  x022_camera_move(0x3770000,0xffe00000,0x25b0000,0);
  x022_wait(0x3c);
  x022_actor_boing(0x3e,3);
  x022_actor_wait_script(0x3e);
  x022_wait(10);
  x022_actor_boing(0x3e,1);
  x022_actor_wait_script(0x3e);
  x022_wait(10);
  x022_actor_boing(0x3e,2);
  x022_actor_wait_script(0x3e);
  x022_wait(10);
  x022_say_face(0x3e,0x200,0x1f);
  s1st_task_remove(FN(0x060608F0));
  s1st_task_remove(FN(0x06060FC4));
  (*(volatile u32 *)0x06023AF4) = 1;
  x022_fade_color(-0x10,-0x40,-0x10);
  s1st_fade_wait();
  x002_prefetch_exit(1);
  x022_actor_set_anim(0x3e,6);
  x022_wait(0x1e);
  x022_actor_set_anim(0x46,5);
  x022_wait(0x1e);
  s1st_sound_cmd(0x24a);
  f_0606244C(0x109,0x6063064);
  (*(volatile u32 *)0x06023AF4) = 0x3c;
  x022_fade_color(0xff,0xff,0xff);
  s1st_fade_wait();
  return;
}

