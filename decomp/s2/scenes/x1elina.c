/* X1ELINA.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_DEC0 ((s32 (*)())FN1ST(0x0600DEC0))
#define f_0605E95C ((s32 (*)())FN(0x0605E95C))
#define f_0605E9EC ((s32 (*)())FN(0x0605E9EC))
#define f_0605FA44 ((s32 (*)())FN(0x0605FA44))
#define f_060601C0 ((s32 (*)())FN(0x060601C0))
undefined4 f_0605E06C(void);
void f_0605E0F0(void);
void f_0605E7B4(void);
undefined4 f_0605ED28(void);

ORIG(0x0605E06C) undefined4 f_0605E06C(void)
{
  int iVar1;
  
  x002_flag_set(0x13f);
  s1st_DEC0(0x100000);
  x002_flag_clear(0x13f);
  iVar1 = x022_actor_get(0x46);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
  iVar1 = x022_actor_get(0x46);
  *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 4) {
    f_0605E0F0();
  }
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 5) {
    f_0605E7B4();
  }
  return 0;
}

ORIG(0x0605E0F0) void f_0605E0F0(void)
{
  u32 pipe_frame[17];   /* the stack locals at Ghidra's offsets */
  undefined2 *puVar1;
  int iVar2;
  
  ((word *)((u8 *)pipe_frame + 0x0))[0] = 0xff;
  ((word *)((u8 *)pipe_frame + 0x0))[1] = 0x1e;
  ((word *)((u8 *)pipe_frame + 0x0))[2] = 0x24;
  ((word *)((u8 *)pipe_frame + 0x0))[3] = 0xff;
  ((word *)((u8 *)pipe_frame + 0x0))[4] = 0x1f;
  ((word *)((u8 *)pipe_frame + 0x0))[5] = 0x24;
  ((word *)((u8 *)pipe_frame + 0x0))[6] = 0xff;
  ((word *)((u8 *)pipe_frame + 0x0))[7] = 0x20;
  ((word *)((u8 *)pipe_frame + 0x0))[8] = 0x24;
  ((word *)((u8 *)pipe_frame + 0x0))[9] = 0xff;
  ((word *)((u8 *)pipe_frame + 0x0))[10] = 0x21;
  ((word *)((u8 *)pipe_frame + 0x0))[0xb] = 0x24;
  ((word *)((u8 *)pipe_frame + 0x0))[0xc] = 0xffff;
  x002_cutscene_begin();
  x022_load_char_sprites(0x6060d58,0x260000);
  x022_actor_set_pos(0x14,0x4000000,0x700000);
  x022_actor_turn_to(0x14,0);
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x7000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  x022_camera_move(0x3f40000,0xffc00000,0xfa0000,0);
  f_060601C0(((word *)((u8 *)pipe_frame + 0x0)));
  iVar2 = f_0605FA44(0x14d);
  *(dword *)(iVar2 + 0x10) = 0xffd00000;
  *(dword *)(iVar2 + 0x40) = 0x80000000;
  iVar2 = f_0605FA44(0x14e);
  *(dword *)(iVar2 + 0x10) = 0xffd00000;
  *(dword *)(iVar2 + 0x40) = 0x80000000;
  iVar2 = f_0605FA44(0x14c);
  *(dword *)(iVar2 + 0x10) = 0xffd00000;
  *(dword *)(iVar2 + 0x40) = 0x80000000;
  iVar2 = f_0605FA44(0x14b);
  *(dword *)(iVar2 + 0x10) = 0xffd00000;
  *(dword *)(iVar2 + 0x40) = 0x80000000;
  s1st_load_wait();
  x022_actors_add(0x6060d10);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(0x1e);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x3f00000,0xf00000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  s1st_sound_cmd(0xf0);
  (*(volatile u32 *)0x06023B04) = 0x984;
  x022_say(0x3e,0x80);
  iVar2 = x022_actor_get(0x14);
  if (iVar2 != 0) {
    x022_actor_set_pos(0x3d,*(int *)(iVar2 + 0xc),*(int *)(iVar2 + 0x14));
  }
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x4300000,0xf00000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d,1);
  x022_actor_turn_to(0x3d,0);
  iVar2 = x022_actor_get(0x14);
  if (iVar2 != 0) {
    x022_actor_set_pos(0x15,*(int *)(iVar2 + 0xc),*(int *)(iVar2 + 0x14));
  }
  x022_actor_set_anim(0x15,2);
  x022_actor_walk_to(0x15,0x3d00000,0xf00000);
  x022_actor_wait_move(0x15);
  x022_actor_set_anim(0x15,1);
  x022_actor_turn_to(0x15,0);
  iVar2 = x022_actor_get(0x14);
  if (iVar2 != 0) {
    x022_actor_set_pos(0x20,*(int *)(iVar2 + 0xc),*(int *)(iVar2 + 0x14));
  }
  x022_actor_set_anim(0x20,2);
  x022_actor_walk_to(0x20,0x4100000,0xf00000);
  x022_actor_wait_move(0x20);
  x022_actor_set_anim(0x20,1);
  x022_actor_turn_to(0x20,0);
  x022_wait(0x14);
  (*(s16 *volatile *)0x0603CA80)[10] = 0x6000;
  x022_camera_set_speed(0x200000,0x100000);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x1000;
  x022_camera_move(0x3e90000,0xff800000,0x44a0000,1);
  x022_camera_wait();
  x022_wait(0x1e);
  x022_actor_set_anim(0x3f,3);
  x022_actor_wait_anim(0x3f);
  x022_say(0x3f,0x80);
  x022_actor_boing(0x3f,1);
  x022_actor_wait_script(0x3f);
  x022_wait(10);
  x022_actor_set_anim(0x3f,2);
  x022_actor_walk_to(0x3f,0x4100000,0x4700000);
  x022_actor_wait_move(0x3f);
  x022_actor_set_anim(0x3f,1);
  x022_say(0x3f,0x80);
  x022_wait(0x14);
  x022_say(0x42,0x100);
  x022_actor_boing(0x3e,1);
  x022_actor_boing(0x3f,1);
  x022_actor_wait_script(0x3f);
  x022_actor_turn_to(0x3f,0);
  x022_actor_set_speed(0x3e,0xc0000,0x60000);
  x022_actor_set_anim(0x3e,2);
  x022_actor_walk_to(0x3e,0x3f00000,0x4700000);
  x022_actor_wait_move(0x3e);
  x022_actor_set_anim(0x3e,1);
  x022_actor_turn_to(0x3e,0);
  x022_wait(0x1e);
  x022_say(0x3e,0x80);
  s1st_sound_cmd(0x30);
  x022_camera_move(0x4000000,0xff400000,0x6dd0000,1);
  x022_camera_wait();
  x022_wait(0x1e);
  x022_say(0x3d,0x80);
  x022_actor_set_anim(0x42,4);
  x022_actor_wait_anim(0x42);
  x022_say(0x42,0x80);
  x022_say(0x3f,0x100);
  x022_actor_boing(0x42,1);
  x022_actor_wait_script(0x42);
  x022_say(0x42,0x100);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x6500;
  x022_camera_move(0x4000000,0xff800000,0x4710000,1);
  x022_camera_wait();
  x022_wait(0x1e);
  x022_actor_turn_toward(0x3e,0x3f);
  x022_wait(10);
  x022_actor_boing(0x3e,1);
  x022_actor_wait_script(0x3e);
  x022_actor_set_anim(0x3e,4);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_set_anim(0x3f,3);
  x022_actor_wait_anim(0x3f);
  x022_say(0x3f,0x80);
  x022_actor_set_anim(0x3e,4);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_turn_toward(0x3f,0x3e);
  x022_wait(10);
  x022_actor_set_anim(0x3e,3);
  x022_actor_set_anim(0x3f,3);
  x022_actor_wait_anim(0x3f);
  x022_actor_turn_to(0x3e,0);
  x022_actor_turn_to(0x3f,0);
  x022_wait(10);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x7000;
  x022_camera_move(0x3f40000,0xffc00000,0xfa0000,1);
  x022_camera_wait();
  x022_wait(0x1e);
  x022_actor_boing(0x20,1);
  x022_actor_wait_script(0x20);
  x022_actor_turn_toward(0x20,0x14);
  x022_say(0x20,0x80);
  x022_actor_set_anim(0x15,3);
  x022_actor_wait_anim(0x15);
  x022_actor_turn_toward(0x15,0x14);
  x022_say(0x15,0x80);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_wait(10);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_actor_turn_toward(0x3d,0x14);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_say(0x42,0x80);
  x022_actor_boing(0x14,1);
  x022_actor_boing(0x15,1);
  x022_actor_boing(0x3d,1);
  x022_actor_boing(0x20,1);
  x022_actor_wait_script(0x20);
  x022_actor_turn_to(0x15,0);
  x022_actor_turn_to(0x3d,0);
  x022_actor_turn_to(0x20,0);
  x022_say(0x42,0x80);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_wait(10);
  x022_actor_turn_toward(0x3d,0x14);
  x022_say(0x3d,0x80);
  x002_prefetch_exit(1);
  x022_wait(0x1e);
  s1st_sound_cmd(0xf0);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_flag_set(0x113);
  x002_flag_set(0x10f);
  x022_wait(0x1e);
  (*(volatile u32 *)0x06023AF4) = 1;
  x022_fade_color(0,0,0);
  s1st_fade_wait();
  x003_msg_window(0x996,0xa0,100,0x101);
  x022_wait(0x1e);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_flag_clear(0x113);
  x002_flag_clear(0x10f);
  x002_flag_set(0x11a);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E7B4) void f_0605E7B4(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  x002_cutscene_begin();
  x022_load_char_sprites(0x6060dac,0x260000);
  x022_actor_set_pos(0x14,0x3f00000,0xf00000);
  x022_actor_turn_to(0x14,0);
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x7000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  x022_camera_move(0x3f40000,0xffc00000,0xfa0000,0);
  s1st_load_wait();
  s1st_sound_cmd(0x30);
  x022_actors_add(0x6060d64);
  x022_actor_set_pos(0x3d,0x4300000,0xf00000);
  x022_actor_turn_to(0x3d,0);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(0x1e);
  x022_actor_boing(0x15,1);
  x022_actor_wait_script(0x15);
  x022_actor_turn_toward(0x15,0x14);
  x022_wait(10);
  x022_actor_set_anim(0x15,3);
  x022_actor_wait_anim(0x15);
  (*(volatile u32 *)0x06023B04) = 0x997;
  x022_say(0x15,0x80);
  x002_prefetch_exit(2);
  x022_wait(0x1e);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_flag_set(0x8c0);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
  x002_cutscene_end();
  return;
}

ORIG(0x0605ED28) undefined4 f_0605ED28(void)
{
  f_0605E95C();
  s1st_task_add(FN(0x0605F7BC),0x100);
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x101) != '\x04') {
    f_0605E9EC();
    s1st_task_add(FN(0x0605EB18),0x100);
    s1st_task_add(FN(0x0605ECEC),10);
    *(*(s8 *volatile *)0x06061B74) = *(*(s8 *volatile *)0x06061B74) & 0xfb;
  }
  return 0;
}

