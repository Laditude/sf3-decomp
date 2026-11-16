/* X1DLMA_J.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#include "hq_bestiary.h"     /* OPT_HQ_BESTIARY: the bookcase's back opens the Bestiary */
#if OPT_HQ_BESTIARY
/* the bookcase's talk entry (the first of each talk table) without its facing check: HQ_BOOK_SIDE() sorts it */
DATA_AT(0x06062742) const u8 hqb_who_06062740[2] = HQB_WHO_BYTES;
DATA_AT(0x060628DA) const u8 hqb_who_060628D8[2] = HQB_WHO_BYTES;
#endif

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"

/* the records question (the bookcase's front): lib_scnpipe.c's sc_dlma2j_0605E06C (X1DLMA2J and X1DLMA_J share it) as
 * this file's own function, so that the switch's check is in the file's C (a library may not test a switch) */
ORIG(0x0605E080) void dlmaj_records(void)
{
  int iVar1;
  
#if OPT_HQ_BESTIARY
  if (HQ_BOOK_SIDE()) return;    /* the back: the Bestiary; a side: the field menu */
#endif
  x002_cutscene_begin();
  s1st_file_load(0x300,0);
  s1st_file_load(0x1da,0);
  (*(volatile u32 *)0x06023B04) = 0x9d3;
  x022_say(-1,0x80);
  while ((*(volatile u16 *)0x060214AC) != 0) {
    s1st_wait_frames(1);
  }
  iVar1 = (*(gh_code *)0x606809c)(0);
  x003_windows_close_all();
  if (iVar1 == 0) {
    s1st_file_load(0x300,0x200000);
    s1st_file_load(0x1da,0x6078000);
    s1st_load_wait();
    x033_new_game();
    x002_scene_load_files(0x5d);
    s1st_load_wait();
  }
  else {
    ((s32 (*)())FN1ST(0x06011F7C))();
  }
  x002_cutscene_end();
  return;
}
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0605EC10 ((s32 (*)())FN(0x0605EC10))
#define f_0605EDB8 ((s32 (*)())FN(0x0605EDB8))
#define f_0605EED8 ((s32 (*)())FN(0x0605EED8))
#define f_0605EF1C ((s32 (*)())FN(0x0605EF1C))
void f_0605E15C(void);
void f_0605E220(void);
undefined4 f_0605E360(void);
void f_0605E484(void);
void f_0605E4FC(void);

ORIG(0x0605E15C) void f_0605E15C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x2d,7);
  (*(volatile u32 *)0x06023B04) = 0x9d5;
  iVar1 = f_0605EED8(3);
  x003_msg_arg_set(iVar1,5);
  x022_say_keep(0x2d,0x80);
  x022_say_keep(0x2d,0x80);
  iVar1 = x022_ask_yes_no(7,0);
  if (iVar1 == 0) {
    iVar1 = x002_flag_test(0xca1);
    (*(volatile u32 *)0x06023B04) = 0x9a8;
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x995;
    }
    x022_say_keep(0x2d,0x80);
  }
  else {
    x022_say_keep(0x2d,0x80);
    x022_say_keep(0x2d,0x80);
    x022_say_keep(0x2d,0x80);
    x022_say(0x2d,0x80);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605E220) void f_0605E220(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3d,7);
  iVar1 = x002_flag_test(0x82f);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9d4;
    x022_say(0x3d,0x80);
    x002_flag_set(0x82f);
  }
  iVar1 = f_0605EDB8(0x3d,0x9c0);
  if (iVar1 == 0) {
    iVar1 = x002_flag_test(0xca1);
    (*(volatile u32 *)0x06023B04) = 0x9a1;
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x98e;
    }
    (*(volatile u32 *)0x06062700) = (*(volatile u32 *)0x06023B04);
    x022_say(0x3d,0x80);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605E360) undefined4 f_0605E360(void)
{
  uint uVar1;
  int iVar2;
  dword a0;
  
  x002_flag_clear(0x12f);
  x002_cutscene_begin();
  x002_flag_set(0x201);
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 10) {
    f_0605EF1C(0x60625e0,*(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x102));
  }
  else {
    iVar2 = x002_flag_test(0xca0);
    if (iVar2 == 0) {
      x002_flag_clear(0x12f);
      f_0605E484();
      x002_flag_set(0xca0);
    }
    else {
      f_0605EC10(0x6062418,*(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x102));
      uVar1 = x002_force_nibble_get(0xe4);
      if ((uVar1 & 7) == 0) {
        x022_actor_set_pos(0x3f,0x10000000,0x10000000);
      }
    }
  }
  iVar2 = x002_flag_test(0xca1);
  if (iVar2 == 0) {
    a0 = 0x6062740;
  }
  else {
    a0 = 0x60628d8;
  }
  x022_set_talk(a0);
  (*(volatile u32 *)0x06062700) = 0x9c0;
  x022_actor_run_script(0x37,0x60622f4);
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E484) void f_0605E484(void)
{
  s1st_file_load_wait(0x464,0x210000);
  x005_sprite_register_sheet(0x210000);
  x022_load_char_sprites(0x6062b48,0x227000);
  s1st_load_wait();
  x022_actors_add(0x6062a70);
  x022_actor_set_pos(0x3f,0x10000000,0x10000000);
  f_0605E4FC();
  return;
}

ORIG(0x0605E4FC) void f_0605E4FC(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  x022_actor_set_pos(7,0x4b00000,0x2b00000);
  x022_actor_turn_to(7,0);
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_move(0x4d00000,0,0x2d00000,0);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0x5000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  iVar2 = x022_actor_get(0x37);
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  iVar2 = x022_actor_get(0x37);
  *(dword *)(iVar2 + 0x10) = *(int *)(iVar2 + 0x10) - 0x140000;
  iVar2 = x022_actor_get(0x37);
  *(dword *)(iVar2 + 0x40) = 0x80000000;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  iVar2 = x022_actor_get(0x37);
  *(undefined1 *)(iVar2 + 0x5d) = 6;
  (*(volatile u32 *)0x06023B04) = 0x966;
  x022_actor_boing(0x2d,2);
  x022_wait(10);
  x022_say(0x2d,0x80);
  x022_wait(10);
  x022_actor_boing(0x31,2);
  x022_wait(10);
  x022_say(0x31,0x80);
  x022_wait(10);
  x022_actor_boing(0x2c,2);
  x022_wait(10);
  x022_say(0x2c,0x80);
  x022_wait(10);
  x022_actor_boing(0x28,2);
  x022_wait(10);
  x022_say(0x28,0x80);
  x022_wait(10);
  x022_actor_boing(0x2b,2);
  x022_wait(10);
  x022_actor_set_anim(0x2b,4);
  x022_actor_wait_anim(0x2b);
  x022_wait(10);
  x022_say(0x2b,0x80);
  x022_wait(10);
  x022_actor_boing(0x37,2);
  x022_wait(10);
  x022_say(0x37,0x80);
  x022_wait(10);
  x022_actor_boing(0x1f,2);
  x022_wait(10);
  x022_actor_turn_toward(0x1f,0x37);
  x022_wait(10);
  x022_say(0x1f,0x80);
  x022_wait(10);
  x022_actor_boing(0x37,2);
  x022_wait(10);
  x022_say(0x37,0x80);
  x022_wait(10);
  x022_actor_boing(0x1f,2);
  x022_wait(10);
  x022_actor_turn_toward(0x1f,7);
  x022_wait(10);
  x022_say(0x1f,0x80);
  x022_wait(10);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_actor_turn_toward(0x3d,0x20);
  x022_wait(10);
  x022_actor_boing(0x2b,2);
  x022_wait(10);
  x022_actor_turn_toward(0x2b,0x3d);
  x022_wait(10);
  x022_say(0x2b,0x80);
  x022_wait(10);
  x022_actor_boing(0x3d,1);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[10] = 0x1555;
  puVar1[1] = 0;
  x022_wait(0x28);
  x022_actor_turn_toward(0x2b,0x20);
  x022_actor_turn_toward(0x28,0x20);
  x022_actor_turn_toward(0x1f,0x20);
  x022_actor_turn_toward(7,0x20);
  x022_actor_turn_toward(0x2d,0x20);
  x022_actor_turn_toward(0x2c,0x20);
  x022_actor_turn_toward(0x31,0x20);
  x022_actor_turn_toward(0x37,0x20);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_set_speed(0x20,0x60000,0x30000);
  x022_actor_set_anim(0x20,2);
  x022_actor_walk_to(0x20,0x4f00000,0x3300000);
  x022_actor_wait_move(0x20);
  x022_actor_set_anim(0x20,1);
  x022_wait(10);
  x022_actors_face_each_other(0x20,0x3d);
  x022_actor_turn_toward(0x2b,0x20);
  x022_actor_turn_toward(0x28,0x20);
  x022_actor_turn_toward(0x1f,0x20);
  x022_actor_turn_toward(7,0x20);
  x022_actor_turn_toward(0x2d,0x20);
  x022_actor_turn_toward(0x2c,0x20);
  x022_actor_turn_toward(0x31,0x20);
  x022_actor_turn_toward(0x37,0x20);
  x022_wait(10);
  x022_actor_boing(0x20,2);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x20,4);
  x022_actor_wait_anim(0x20);
  x022_wait(10);
  x022_actors_face_each_other(7,0x1f);
  x022_wait(10);
  x022_actor_turn_toward(0x1f,0x20);
  x022_actor_turn_toward(7,0x20);
  x022_wait(10);
  x022_say(0x1f,0x80);
  x022_wait(10);
  x022_actor_boing(0x20,3);
  x022_wait(10);
  x022_actor_turn_toward(0x20,0x1f);
  x022_wait(10);
  x022_actor_set_anim(0x20,4);
  x022_actor_wait_anim(0x20);
  x022_wait(10);
  x022_say(0x20,0x80);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_actor_boing(0x2b,2);
  x022_actor_boing(0x28,2);
  x022_actor_boing(0x1f,2);
  x022_actor_boing(7,2);
  x022_actor_boing(0x2d,2);
  x022_actor_boing(0x2c,2);
  x022_actor_boing(0x31,2);
  x022_actor_boing(0x37,2);
  x022_wait(10);
  x022_actors_face_each_other(0x2b,0x2c);
  x022_wait(10);
  x022_actor_turn_toward(0x2b,0x20);
  x022_actor_turn_toward(0x2c,0x20);
  x022_wait(10);
  x022_say(0x2c,0x80);
  x022_wait(10);
  x022_actor_balloon(0x20,8);
  x022_wait(10);
  x022_actor_set_anim(0x20,4);
  x022_actor_wait_anim(0x20);
  x022_wait(10);
  x022_say(0x20,0x80);
  x022_wait(10);
  x022_actor_boing(0x2b,2);
  x022_wait(10);
  x022_say(0x2b,0x80);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_camera_set_speed(0x20000,0x10000);
  iVar2 = x022_actor_get(7);
  x022_camera_move((int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,
                   (int)(short)((uint)*(undefined4 *)(iVar2 + 0x10) >> 0x10) << 0x10,
                   (int)(short)((uint)*(undefined4 *)(iVar2 + 0x14) >> 0x10) << 0x10,1);
  x022_wait(0x1e);
  x022_actor_turn_toward(0x1f,7);
  x022_wait(10);
  x022_say_keep(0x1f,0x80);
  iVar2 = x022_ask_yes_no(7,0);
  if (iVar2 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x97a;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x97b;
  }
  x022_actor_turn_toward(0x3d,7);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  (*(volatile u32 *)0x06023B04) = 0x97c;
  x022_actor_turn_toward(7,0x1f);
  x022_wait(10);
  x022_actor_set_anim(7,3);
  x022_actor_set_anim(0x1f,3);
  x022_actor_wait_anim(0x1f);
  x022_wait(10);
  x022_say(0x1f,0x80);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x002_prefetch_exit(1);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_actor_set_speed(7,0x30000,0x10000);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x4b00000,0x2900000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x4700000,0x2900000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x4700000,0x3100000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x4c00000,0x3900000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x4c00000,0x3f00000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  s1st_sound_cmd(0x20c);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
int f_0605E2E4(void);

ORIG(0x0605E2E4) int f_0605E2E4(void)
{
  uint uVar1;
  int iVar2;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actors_face_each_other(7,0x3f);
  x022_wait(5);
  uVar1 = x002_force_nibble_get(0xd0);
  if ((uVar1 & 7) == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9b6;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9b5;
  }
  x022_say(0x3f,0x80);
  iVar2 = x002_cutscene_end();
  return iVar2;
}

