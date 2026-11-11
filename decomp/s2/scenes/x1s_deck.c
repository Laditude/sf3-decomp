/* X1S_DECK.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_060609F8 ((s32 (*)())FN(0x060609F8))
#define f_06060A90 ((s32 (*)())FN(0x06060A90))
#define f_06060B08 ((s32 (*)())FN(0x06060B08))
#define f_06060BC0 ((s32 (*)())FN(0x06060BC0))
#define f_06062064 ((s32 (*)())FN(0x06062064))
int f_0605E06C(void);
undefined4 f_0605E0C4(void);
void f_0605E1A4(void);
void f_0605E2D0(void);
void f_0605EB28(void);

ORIG(0x0605E06C) int f_0605E06C(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  f_06060A90(0x52,0x60636d0);
  f_06060B08(0x52);
  iVar1 = f_060609F8(0x52);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  return iVar1;
}

ORIG(0x0605E0C4) undefined4 f_0605E0C4(void)
{
  int iVar1;
  dword a0;
  
  (*(volatile u32 *)0x06063B68) = 0;
  f_06060A90(0x4000,0x60620b0);
  f_06060A90(0x4001,0x60620b0);
  f_06060A90(0x4002,0x60620b0);
  f_06060A90(0x4003,0x60620b0);
  x002_flag_set(0x234);
  f_06060BC0(0x4004,0x10000000,0x10000000);
  f_06060BC0(0x4005,0x10000000,0x10000000);
  f_06060BC0(0x1a,0x10000000,0x10000000);
  f_06060BC0(0x1b,0x10000000,0x10000000);
  f_06060BC0(0x1c,0x10000000,0x10000000);
  f_06060BC0(0x1d,0x10000000,0x10000000);
  iVar1 = x002_flag_test(0x8e0);
  if (iVar1 == 0) {
    f_0605E2D0();
    x002_flag_set(0x8e0);
  }
  iVar1 = x002_flag_test(0x81b);
  if (iVar1 == 0) {
    a0 = 0x606223c;
  }
  else {
    a0 = 0x60621e8;
  }
  x022_set_talk(a0);
  return 0;
}

ORIG(0x0605E1A4) void f_0605E1A4(void)
{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  x002_flag_set(0x13c);
  iVar1 = x022_actor_get(0x14);
  *(dword *)(iVar1 + 0x54) = 0x60641a0;
  iVar1 = x022_actor_get(0x15);
  *(dword *)(iVar1 + 0x54) = 0x60641a0;
  iVar1 = x022_actor_get(0x1d);
  *(dword *)(iVar1 + 0x54) = 0x60641a0;
  iVar1 = x022_actor_get(0x20);
  *(dword *)(iVar1 + 0x54) = 0x60641a0;
  do {
    iVar1 = x022_actor_get(iVar2 + 0x3d);
    *(dword *)(iVar1 + 0x54) = 0x60641a0;
    iVar2 = iVar2 + 1;
  } while (iVar2 < 8);
  return;
}

ORIG(0x0605E2D0) void f_0605E2D0(void)
{
  u32 pipe_frame[62];   /* the stack locals at Ghidra's offsets */
  undefined2 *puVar1;
  int iVar2;
  
  f_06062064(((undefined1 *)((u8 *)pipe_frame + 0x0)),0x605e210,0x30);
  (*(undefined2 *)((u8 *)pipe_frame + 0xC0)) = 0x15;
  (*(undefined2 *)((u8 *)pipe_frame + 0xC2)) = 1;
  (*(undefined2 *)((u8 *)pipe_frame + 0xC4)) = 0x1d;
  (*(undefined2 *)((u8 *)pipe_frame + 0xC6)) = 1;
  (*(undefined2 *)((u8 *)pipe_frame + 0xC8)) = 0xffff;
  x002_cutscene_begin();
  x022_load_char_sprites((int)&(*(undefined2 *)((u8 *)pipe_frame + 0xC0)),0x26bf28);
  s1st_load_wait();
  x022_actors_add((int)((undefined1 *)((u8 *)pipe_frame + 0x0)));
  x022_portrait_preload(0x15);
  f_0605E1A4();
  iVar2 = x002_flag_test(0x81b);
  if (iVar2 != 0) {
    x022_actor_set_pos(0x44,0x10000000,0x10000000);
  }
  x022_wait(10);
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(undefined2 * *)((u8 *)pipe_frame + 0xCC)) = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x2000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  x022_camera_set_speed(0x80000,0x40000);
  *(dword *)((*(s16 *volatile *)0x0603CA80) + 2) = 0xfc180000;
  *(*(u32 *volatile *)0x0603CA2C) = 0xfc180000;
  x022_camera_follow(0x42,0);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(10);
  (*(s16 *volatile *)0x0603CA80)[1] = 0xc000;
  x022_wait(0x3c);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  *(dword *)((*(s16 *volatile *)0x0603CA80) + 2) = 0xfe000000;
  puVar1[1] = 0x9000;
  x022_wait(0x3c);
  (*(volatile u32 *)0x06023B04) = 0x966;
  x022_actor_boing(0x15,1);
  x022_actor_wait_script(0x15);
  x022_say(0x15,0x80);
  x022_actor_turn_toward(0x14,0x15);
  x022_actor_set_anim(0x15,4);
  x022_actor_wait_anim(0x15);
  x022_say(0x15,0x80);
  x022_actor_turn_toward(0x42,0x15);
  x022_say(0x42,0x80);
  x022_actor_set_anim(0x15,3);
  x022_actor_wait_anim(0x15);
  x022_actor_turn_toward(0x15,0x42);
  x022_say(0x15,0x80);
  x022_actor_boing(0x1d,1);
  x022_actor_wait_script(0x1d);
  x022_actor_turn_toward(0x1d,0x14);
  x022_say(0x1d,0x80);
  x022_actor_boing(0x20,1);
  x022_actor_wait_script(0x20);
  x022_actor_turn_toward(0x20,0x1d);
  x022_actor_set_anim(0x20,3);
  x022_actor_wait_anim(0x20);
  x022_say(0x20,0x80);
  x022_actor_boing(0x42,1);
  x022_actor_wait_script(0x42);
  x022_actor_turn_toward(0x42,0x14);
  x022_say(0x42,0x80);
  iVar2 = x022_ask_yes_no(0x14,1);
  if (iVar2 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x96d;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x96e;
  }
  x022_say(0x3e,0x80);
  (*(volatile u32 *)0x06023B04) = 0x96f;
  x022_actor_turn_toward(0x3e,0x14);
  x022_camera_follow(0x3e,1);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x7000;
  x022_actor_turn_toward(0x14,0x3e);
  x022_actor_turn_toward(0x42,0x3e);
  x022_actor_turn_toward(0x20,0x3e);
  x022_actor_turn_toward(0x1d,0x3e);
  x022_actor_turn_toward(0x43,0x3e);
  x022_actor_set_anim(0x3e,4);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_turn_toward(0x3e,0x43);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_actor_set_anim(0x43,3);
  x022_actor_wait_anim(0x43);
  x022_actor_turn_toward(0x43,0x14);
  x022_say_face(0x43,0x80,0x1f);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_actor_turn_toward(0x3e,0x14);
  x022_say(0x3e,0x80);
  x022_actor_set_anim(0x42,3);
  x022_actor_wait_anim(0x42);
  x022_say(0x42,0x80);
  x022_actor_boing(0x1d,1);
  x022_actor_wait_script(0x1d);
  x022_actor_turn_toward(0x1d,0x20);
  x022_say(0x1d,0x80);
  x022_actor_boing(0x3e,1);
  x022_actor_wait_script(0x3e);
  x022_say(0x3e,0x80);
  x022_actors_face_each_other(0x14,0x15);
  x022_wait(0x1e);
  x022_actor_turn_toward(0x14,0x3e);
  x022_actor_turn_toward(0x15,0x3e);
  x022_actor_set_anim(0x3e,4);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_boing(0x42,1);
  x022_actor_wait_script(0x42);
  x022_say(0x42,0x80);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_boing(0x43,1);
  x022_actor_wait_script(0x43);
  x022_actor_turn_toward(0x43,0x3e);
  x022_say_face(0x43,0x80,0x1f);
  x022_actor_turn_toward(0x3e,0x43);
  x022_actor_set_anim(0x3e,4);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_turn_toward(0x20,0x1d);
  x022_wait(0x14);
  x022_actor_turn_toward(0x20,0x3e);
  x022_say(0x20,0x80);
  x022_actor_set_anim(0x3e,4);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_actors_face_each_other(0x14,0x43);
  x022_wait(10);
  x022_actors_face_each_other(0x15,0x42);
  x022_wait(10);
  x022_actors_face_each_other(0x20,0x1d);
  x022_wait(10);
  x022_actor_set_anim(0x3e,4);
  x022_actor_wait_anim(0x3e);
  x022_actor_turn_toward(0x3e,0x3d);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_wait(0x14);
  x022_actor_turn_toward(0x15,0x3e);
  x022_actor_boing(0x15,1);
  x022_actor_wait_script(0x15);
  x022_wait(5);
  x022_actor_turn_toward(0x15,0x42);
  x022_say(0x15,0x80);
  x022_actor_boing(0x42,1);
  x022_actor_wait_script(0x42);
  x022_actor_turn_toward(0x42,0x3e);
  x022_wait(10);
  x022_actor_turn_toward(0x42,0x15);
  x022_actor_set_anim(0x42,4);
  x022_actor_wait_anim(0x42);
  x022_actor_balloon(0x42,8);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3e,0x14);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_turn_toward(0x14,0x3e);
  x022_actor_turn_toward(0x20,0x3e);
  x022_actor_turn_toward(0x1d,0x3e);
  x022_actor_turn_toward(0x42,0x3e);
  x022_actor_turn_toward(0x15,0x3e);
  x022_actor_turn_toward(0x43,0x3e);
  x022_actor_set_anim(0x42,3);
  x022_actor_wait_anim(0x42);
  x022_say(0x42,0x80);
  x022_actor_turn_toward(0x3e,0x3f);
  x022_say(0x3e,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x3f,3);
  x022_actor_wait_anim(0x3f);
  x022_actor_turn_toward(0x3e,0x14);
  x022_actor_turn_toward(0x3f,0x20);
  x022_say(0x3f,0x80);
  x022_actor_boing(0x15,1);
  x022_actor_wait_script(0x15);
  x022_say(0x15,0x80);
  x022_actor_set_anim(0x1d,4);
  x022_actor_wait_anim(0x1d);
  x022_say(0x1d,0x80);
  x022_actor_set_anim(0x3f,3);
  x022_actor_wait_anim(0x3f);
  x022_say(0x3f,0x80);
  x022_wait(10);
  x022_actor_boing(0x43,1);
  x022_actor_wait_script(0x43);
  x022_say_face(0x43,0x80,0x1f);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_boing(0x1d,1);
  x022_actor_wait_script(0x1d);
  x022_actor_set_anim(0x1d,4);
  x022_actor_wait_anim(0x1d);
  x022_say(0x1d,0x80);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_boing(0x15,2);
  x022_actor_boing(0x42,2);
  x022_actor_wait_script(0x42);
  x022_actor_set_anim(0x15,3);
  x022_actor_set_anim(0x42,3);
  x022_actor_wait_anim(0x42);
  x022_actor_turn_toward(0x42,0x3e);
  x022_say(0x42,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x43,1);
  x022_actor_wait_script(0x43);
  x022_say_face(0x43,0x80,0x1f);
  x022_actor_turn_toward(0x3e,0x43);
  x022_wait(10);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x43,3);
  x022_actor_wait_anim(0x43);
  x022_actor_turn_toward(0x43,0x14);
  x022_wait(10);
  x022_actor_set_anim(0x43,3);
  x022_actor_wait_anim(0x43);
  x022_actor_set_anim(0x43,2);
  x022_actor_walk_to(0x43,0x3c00000,0x3700000);
  x022_actor_wait_move(0x43);
  x022_actor_set_anim(0x43,1);
  x022_actor_set_anim(0x43,2);
  x022_actor_walk_to(0x43,0x3d00000,0x3100000);
  x022_actor_wait_move(0x43);
  x022_actor_set_anim(0x43,1);
  x022_actor_set_anim(0x43,2);
  x022_actor_walk_to(0x43,0x3d00000,0x2700000);
  x022_actor_wait_move(0x43);
  x022_actor_set_anim(0x43,1);
  x022_actor_set_anim(0x43,2);
  x022_actor_walk_to(0x43,0x3900000,0x2700000);
  x022_actor_wait_move(0x43);
  x022_actor_set_anim(0x43,1);
  x022_actor_set_pos(0x43,0x10000000,0x10000000);
  iVar2 = x002_flag_test(0x81b);
  if (iVar2 == 0) {
    f_0605EB28();
  }
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  (*(volatile u32 *)0x06023B04) = 0x99a;
  x022_say(0x3e,0x80);
  x022_camera_follow(0x14,1);
  x022_actor_set_anim(0x15,2);
  iVar2 = x022_actor_get(0x14);
  if (iVar2 != 0) {
    x022_actor_walk_to(0x15,*(int *)(iVar2 + 0xc),*(int *)(iVar2 + 0x14));
  }
  iVar2 = x022_actor_get(0x42);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_walk_to(0x42,0x3900000,0x3c00000);
  x022_actor_set_anim(0x20,2);
  iVar2 = x022_actor_get(0x14);
  if (iVar2 != 0) {
    x022_actor_walk_to(0x20,*(int *)(iVar2 + 0xc),*(int *)(iVar2 + 0x14));
  }
  x022_actor_set_anim(0x1d,2);
  iVar2 = x022_actor_get(0x14);
  if (iVar2 != 0) {
    x022_actor_walk_to(0x1d,*(int *)(iVar2 + 0xc),*(int *)(iVar2 + 0x14));
  }
  x022_actor_wait_move(0x15);
  x022_actor_set_pos(0x15,0x10000000,0x10000000);
  x022_actor_set_pos(0x42,0x10000000,0x10000000);
  x022_actor_set_pos(0x20,0x10000000,0x10000000);
  x022_actor_set_pos(0x1d,0x10000000,0x10000000);
  x002_cutscene_end();
  return;
}

ORIG(0x0605EB28) void f_0605EB28(void)
{
  x022_actor_boing(0x3e,1);
  x022_actor_wait_script(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_turn_toward(0x3e,0x44);
  x022_wait(0x14);
  x022_actor_boing(0x44,1);
  x022_say(0x3e,0x80);
  x022_actor_turn_toward(0x44,0x3e);
  x022_actor_boing(0x14,1);
  x022_actor_boing(0x15,1);
  x022_actor_boing(0x20,1);
  x022_actor_wait_script(0x20);
  x022_actor_boing(0x1d,1);
  x022_actor_boing(0x42,1);
  x022_actor_wait_script(0x42);
  x022_actor_set_anim(0x20,3);
  x022_actor_wait_anim(0x20);
  x022_say(0x20,0x80);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_actors_face_each_other(0x14,0x15);
  x022_actor_set_anim(0x14,3);
  x022_actor_set_anim(0x15,3);
  x022_actor_wait_anim(0x15);
  x022_actors_face_each_other(0x20,0x1d);
  x022_actor_set_anim(0x20,3);
  x022_actor_set_anim(0x1d,3);
  x022_actor_wait_anim(0x1d);
  x022_actor_boing(0x44,1);
  x022_actor_wait_script(0x44);
  x022_actor_set_anim(0x44,2);
  x022_actor_walk_to(0x44,0x3c40000,0x3600000);
  x022_actor_wait_move(0x44);
  x022_actor_set_anim(0x44,1);
  x022_actor_turn_toward(0x44,0x14);
  x022_say(0x44,0x80);
  x022_actor_boing(0x15,1);
  x022_actor_wait_script(0x15);
  x022_actor_set_anim(0x15,4);
  x022_actor_wait_anim(0x15);
  x022_say(0x15,0x80);
  x022_actor_boing(0x20,1);
  x022_actor_wait_script(0x20);
  x022_actor_turn_toward(0x20,0x15);
  x022_say(0x20,0x80);
  x022_actor_boing(0x42,1);
  x022_actor_wait_script(0x42);
  x022_actor_turn_toward(0x42,0x20);
  x022_actor_set_anim(0x42,4);
  x022_actor_wait_anim(0x42);
  x022_say(0x42,0x80);
  x022_actor_turn_toward(0x20,0x44);
  x022_wait(0x18);
  x022_actor_turn_toward(0x20,0x42);
  x022_actor_set_anim(0x20,4);
  x022_actor_wait_anim(0x20);
  x022_say(0x20,0x80);
  x022_actor_boing(0x3e,1);
  x022_actor_wait_script(0x3e);
  x022_actor_turn_toward(0x3e,0x20);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_boing(0x44,1);
  x022_actor_wait_script(0x44);
  x022_actor_set_anim(0x44,3);
  x022_actor_wait_anim(0x44);
  x022_say(0x44,0x80);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
  x022_wait(0x14);
  x022_actor_set_anim(0x44,2);
  x022_actor_walk_to(0x44,0x3d00000,0x3300000);
  x022_actor_wait_move(0x44);
  x022_actor_set_anim(0x44,1);
  x022_actor_boing(0x3e,1);
  x022_actor_wait_script(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_turn_toward(0x44,0x3e);
  x022_actor_set_anim(0x44,4);
  x022_actor_wait_anim(0x44);
  x022_say(0x44,0x80);
  x022_actor_boing(0x44,1);
  x022_actor_wait_script(0x44);
  x022_actor_set_anim(0x44,3);
  x022_actor_wait_anim(0x44);
  x022_say(0x44,0x80);
  x022_actor_set_anim(0x44,3);
  x022_actor_wait_anim(0x44);
  x022_actor_set_anim(0x44,2);
  x022_actor_walk_to(0x44,0x3d00000,0x2700000);
  x022_actor_wait_move(0x44);
  x022_actor_set_anim(0x44,1);
  x022_actor_set_anim(0x44,2);
  x022_actor_walk_to(0x44,0x3900000,0x2700000);
  x022_actor_wait_move(0x44);
  x022_actor_set_anim(0x44,1);
  x022_actor_set_pos(0x44,0x10000000,0x10000000);
  return;
}

