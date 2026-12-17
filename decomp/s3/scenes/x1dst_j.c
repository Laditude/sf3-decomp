/* X1DST_J.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#include "hq_bestiary.h"     /* OPT_HQ_BESTIARY: the bookcase's back opens the Bestiary */
#if OPT_HQ_BESTIARY
/* the bookcase's talk entry (the first of each talk table) without its facing check: HQ_BOOK_SIDE() sorts it */
DATA_AT(0x06062A2E) const u8 hqb_who_06062A2C[2] = HQB_WHO_BYTES;
DATA_AT(0x06062B12) const u8 hqb_who_06062B10[2] = HQB_WHO_BYTES;
#endif

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_load_flush ((s32 (*)())FN1ST(0x06011F7C))
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0605EEF4 ((s32 (*)())FN(0x0605EEF4))
void f_0605E08C(void);
void f_0605E168(void);
void f_0605E214(void);
void f_0605E3B8(void);
int f_0605EDD4(int param_1,int param_2);
void f_0605F7A4(int param_1,int param_2);

ORIG(0x0605E08C) void f_0605E08C(void)
{
  int iVar1;
  
#if OPT_HQ_BESTIARY
  if (HQ_BOOK_SIDE()) return;    /* the back: the Bestiary; a side: the field menu */
#endif
  x002_cutscene_begin();
  s1st_file_load(0x300,0);
  s1st_file_load(0x1da,0);
  (*(volatile u32 *)0x06023B04) = 0x9c5;
  x022_say(-1,0x80);
  while ((*(volatile u16 *)0x060214AC) != 0) {
    s1st_wait_frames(1);
  }
  iVar1 = (*(code *)0x606809c)(0);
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
    s1st_load_flush();
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605E168) void f_0605E168(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x2d,7);
  (*(volatile u32 *)0x06023B04) = 0x9c7;
  iVar1 = f_0605EEF4(3);
  x003_msg_arg_set(iVar1,5);
  x022_say_keep(0x2d,0x80);
  x022_say_keep(0x2d,0x80);
  iVar1 = x022_ask_yes_no(7,0);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9a7;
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

ORIG(0x0605E214) void f_0605E214(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3d,7);
  iVar1 = x002_flag_test(0x82f);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9c6;
    x022_say(0x3d,0x80);
    x002_flag_set(0x82f);
  }
  iVar1 = f_0605EDD4(0x3d,0x9b2);
  if (iVar1 == 0) {
    iVar1 = x002_flag_test(0x3d4);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x999;
    }
    else {
      (*(volatile u32 *)0x06023B04) = 0x9a0;
    }
    x022_say(0x3d,0x80);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605E3B8) void f_0605E3B8(void)
{
  uint uVar1;
  
  x022_load_char_sprites(0x6062c00,0x25d000);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x6000;
  x022_actor_set_pos(7,0x4b00000,0x2b00000);
  x022_actor_turn_to(7,0);
  (*(volatile u32 *)0x06023B04) = 0x966;
  s1st_load_wait();
  x022_actors_add(0x6062c18);
  x022_camera_move(0x4b00000,-1,0x3100000,1);
  x022_camera_wait();
  uVar1 = x002_force_nibble_get(0xa8);
  if ((uVar1 & 7) == 0) {
    x022_actor_set_pos(0x2a,0x10000000,0x10000000);
  }
  uVar1 = x002_force_nibble_get(0xac);
  if ((uVar1 & 7) == 0) {
    x022_actor_set_pos(0x2b,0x10000000,0x10000000);
  }
  x022_portrait_preload(0x20);
  x022_portrait_preload(0x3d);
  x022_portrait_preload(0x28);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_say(0x28,0x80);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_set_anim(0x28,4);
  x022_say(0x28,0x80);
  x022_actor_wait_anim_id(0x28,4);
  x022_actor_set_anim(0x3d,3);
  x022_say(0x3d,0x80);
  x022_actor_wait_anim_id(0x3d,3);
  x022_actor_set_anim(0x1f,4);
  x022_say(0x1f,0x80);
  x022_actor_wait_anim_id(0x1f,4);
  x022_actor_set_anim(0x20,4);
  x022_say(0x20,0x80);
  x022_actor_wait_anim_id(0x20,4);
  x022_say(0x20,0x80);
  x022_actor_set_anim(0x3d,4);
  x022_say(0x3d,0x80);
  x022_actor_wait_anim_id(0x3d,4);
  x022_actor_set_anim(0x28,4);
  x022_say(0x28,0x80);
  x022_actor_wait_anim_id(0x28,4);
  x022_actor_balloon(0x3d,8);
  x022_wait(10);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_wait(0x14);
  x022_actor_balloon(0x20,0);
  x022_wait(10);
  x022_actor_turn_toward(0x20,0x3d);
  x022_actor_set_anim(0x20,3);
  x022_say(0x20,0x80);
  x022_actor_wait_anim_id(0x20,3);
  x022_actor_hop(0x3d,1);
  x022_actor_boing(0x3d,2);
  x022_say(0x3d,0x80);
  x022_actor_wait_script(0x3d);
  x022_actor_turn_toward(0x3d,0x20);
  x022_say(0x3d,0x80);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xe000;
  x022_wait(10);
  x022_wait(0x14);
  x022_actor_boing(0x20,1);
  x022_say(0x20,0x80);
  x022_actor_wait_script(0x20);
  x022_actors_face_each_other(7,0x1f);
  x022_wait(0x14);
  x022_actor_turn_toward(7,0x20);
  x022_actor_turn_toward(0x1f,0x20);
  x022_actor_balloon(0x3d,7);
  x022_actor_set_anim(0x20,4);
  x022_actor_wait_anim(0x20);
  x022_say(0x20,0x80);
  x022_actor_set_anim(0x20,3);
  x022_actor_wait_anim(0x20);
  x022_say(0x20,0x80);
  x022_actor_turn_toward(0x20,0x1f);
  x022_wait(0x14);
  x022_actor_turn_toward(0x20,0x3d);
  x022_say(0x20,0x80);
  x022_actor_boing(0x20,2);
  x022_say(0x20,0x80);
  x022_actor_wait_script(0x20);
  x022_actor_boing(0x3d,1);
  x022_say(0x3d,0x80);
  x022_actor_wait_script(0x3d);
  x022_actor_set_anim(0x20,3);
  x022_say(0x20,0x80);
  x022_actor_wait_anim_id(0x20,3);
  x022_actor_turn_toward(0x28,0x20);
  x022_actor_boing(0x28,1);
  x022_say(0x28,0x80);
  x022_actor_wait_script(0x28);
  x022_actor_turn_toward(0x20,0x28);
  x022_actor_set_anim(0x20,4);
  x022_actor_wait_anim(0x20);
  x022_say(0x20,0x80);
  x022_wait(10);
  x022_actors_face_each_other(0x3d,0x28);
  x022_wait(0x18);
  x022_actor_turn_toward(0x3d,0x20);
  x022_actor_set_anim(0x3d,3);
  x022_say(0x3d,0x80);
  x022_actor_wait_anim_id(0x3d,3);
  x022_actor_turn_toward(0x20,0x1f);
  x022_actor_turn_toward(0x3d,0x1f);
  x022_say(0x3d,0x80);
  x022_actor_turn_toward(0x1f,0x3d);
  x022_actor_set_anim(0x3d,4);
  x022_say(0x3d,0x80);
  x022_actor_wait_anim_id(0x3d,4);
  x022_actor_boing(0x3d,1);
  x022_say(0x3d,0x80);
  x022_actor_wait_script(0x3d);
  x022_actor_set_anim(0x3d,3);
  x022_say(0x3d,0x80);
  x022_actor_wait_anim_id(0x3d,3);
  x022_say(-1,0x80);
  s1st_sound_cmd(0x107);
  s1st_jingle_wait();
  s1st_wait_frames(2);
  x003_windows_close_all();
  x022_actor_boing(0x28,1);
  x022_actor_wait_script(0x28);
  x022_actor_turn_toward(0x28,0x3d);
  x022_say(0x28,0x80);
  x022_actor_turn_toward(0x28,0x1f);
  x022_actor_set_anim(0x28,3);
  x022_say(0x28,0x80);
  x022_actor_wait_anim_id(0x28,3);
  x022_join_force(0x28,1);
  x022_wait(0x14);
  x022_actor_set_pos(0x3e,0x4d00000,0x3f00000);
  x022_say(0x3e,0x80);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x3000;
  x022_camera_wait();
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_actor_turn_toward(0x3d,0x3e);
  x022_say(0x3d,0x80);
  x022_actor_set_anim(0x3e,2);
  x022_actor_walk_to(0x3e,0x4d00000,0x3500000);
  x022_actor_wait_move(0x3e);
  x022_actor_set_anim(0x3e,1);
  x022_actor_turn_toward(0x3d,0x3e);
  x022_actor_turn_toward(0x20,0x3e);
  x022_actor_turn_toward(0x1f,0x3e);
  x022_actor_turn_toward(0x28,0x3e);
  x022_actor_turn_toward(0x2c,0x3e);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_actor_set_anim(0x3d,4);
  x022_say(0x3d,0x80);
  x022_actor_wait_anim_id(0x3d,4);
  x022_actor_set_anim(0x3e,3);
  x022_say(0x3e,0x80);
  x022_actor_wait_anim_id(0x3e,3);
  x022_actor_set_anim(0x3e,4);
  x022_say(0x3e,0x80);
  x022_actor_wait_anim_id(0x3e,4);
  x022_actor_set_anim(0x3d,4);
  x022_say(0x3d,0x80);
  x022_actor_wait_anim_id(0x3d,4);
  x022_actor_boing(0x3e,1);
  x022_actor_wait_script(0x3e);
  x022_actor_set_anim(0x3e,3);
  x022_say(0x3e,0x80);
  x022_actor_wait_anim_id(0x3e,3);
  x022_actors_face_each_other(7,0x1f);
  x022_wait(0x14);
  x022_actor_turn_toward(7,0x3e);
  x022_actor_turn_toward(0x1f,0x3e);
  x022_actor_boing(0x20,1);
  x022_say(0x20,0x80);
  x022_actor_wait_script(0x20);
  x022_actor_set_anim(0x3e,3);
  x022_say(0x3e,0x80);
  x022_actor_wait_anim_id(0x3e,3);
  x022_actor_boing(0x28,2);
  x022_say(0x28,0x80);
  x022_actor_wait_script(0x28);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_actor_turn_toward(0x3d,0x3e);
  x022_say(0x3d,0x80);
  x022_wait(0x14);
  x022_actor_set_anim(0x3e,4);
  x022_say(0x3e,0x80);
  x022_actor_wait_anim_id(0x3e,4);
  x022_actors_face_each_other(0x3d,0x20);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3d,0x3e);
  x022_actor_turn_toward(0x20,0x3e);
  x022_actor_set_anim(0x1f,4);
  x022_say(0x1f,0x80);
  x022_actor_wait_anim_id(0x1f,4);
  x022_actor_boing(0x3e,1);
  x022_say(0x3e,0x80);
  x022_actor_wait_script(0x3e);
  x022_actors_face_each_other(0x1f,7);
  x022_actors_face_each_other(0x2c,0x28);
  x022_actors_face_each_other(0x3d,0x20);
  x022_wait(0x10);
  x022_actor_set_anim(0x3e,3);
  x022_say(0x3e,0x80);
  x022_actor_wait_anim_id(0x3e,3);
  x022_actor_balloon(7,7);
  x022_actor_boing(7,1);
  x022_actor_wait_script(7);
  x022_actor_turn_toward(0x1f,0x3e);
  x022_actor_turn_toward(7,0x3e);
  x022_actor_set_anim(0x3e,3);
  x022_say(0x3e,0x80);
  x022_actor_wait_anim_id(0x3e,3);
  x022_actor_turn_toward(0x20,0x3e);
  x022_actor_turn_toward(0x3d,0x3e);
  x022_actor_turn_toward(0x28,0x3e);
  x022_actor_turn_toward(0x2a,0x3e);
  x022_wait(0x10);
  x022_actor_boing(0x20,1);
  x022_say(0x20,0x80);
  x022_actor_wait_script(0x20);
  x022_actor_boing(0x3e,1);
  x022_actor_wait_script(0x3e);
  x022_actor_turn_toward(0x3e,0x20);
  x022_actor_set_anim(0x3e,3);
  x022_say(0x3e,0x80);
  x022_actor_wait_anim_id(0x3e,3);
  x022_wait(10);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_actor_set_anim(0x3e,2);
  x022_actor_walk_to(0x3e,0x4d00000,0x3900000);
  x022_actor_balloon(0x3d,0);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_actor_wait_move(0x3e);
  x022_actor_set_anim(0x3e,1);
  x022_say(0x3d,0x80);
  x022_actor_turn_toward(0x3e,0x3d);
  x022_say(0x3e,0x80);
  x022_actor_set_anim(7,3);
  x022_actor_set_anim(0x1f,3);
  x022_actor_set_anim(0x20,3);
  x022_actor_set_anim(0x28,3);
  x022_actor_boing(0x2c,1);
  x022_actor_boing(0x2a,1);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_wait(10);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_actor_set_anim(0x3e,2);
  x022_actor_walk_to(0x3e,0x4d00000,0x4100000);
  x022_actor_wait_move(0x3e);
  x022_actor_set_anim(0x3e,1);
  x022_actor_set_pos(0x3e,0x10000000,0x10000000);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_actor_turn_toward(0x3d,7);
  x022_say(0x3d,0x80);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_actor_turn_to(0x3d,-0x4000);
  x022_actor_turn_to(0x28,0x4000);
  x022_actor_turn_to(0x2a,0x2000);
  x022_actor_turn_to(0x20,-0x8000);
  x022_actor_turn_to(0x2c,-0x6000);
  return;
}

ORIG(0x0605EDD4) int f_0605EDD4(int param_1,int param_2)
{
  int iVar1;
  
  x022_portrait_open(param_1,0x2c,0x34,0x80);
  s1st_file_load_wait(0x1db,0x6078000);
  iVar1 = 0x5a;
  x003_msg_window(param_2,0x5a,0x14,0x81);
  s1st_load_wait();
  do {
    iVar1 = x033_set_class(0,iVar1);
    x003_windows_close_all();
    switch(iVar1) {
    case 1:
      x033_apply_pending_exp(param_2 + 1,0x9a9);
      break;
    case 2:
      x033_level_to(param_2 + 7,0x9a9);
      break;
    case 3:
      x002_force_party_resize(0xc);
      iVar1 = x002_force_list(2,0);
      if (iVar1 == 0) {
        x003_msg_window(param_2 + 0x12,0x5a,0x14,0x81);
      }
      else {
        x022_portrait_close(param_1);
        x033_new_game();
        x022_portrait_open(param_1,0x2c,0x34,0x80);
      }
      break;
    case -1:
    case 0:
      x022_portrait_close(param_1);
      return iVar1;
    }
    iVar1 = 0x5a;
    x003_msg_window(param_2,0x5a,0x14,0x81);
  } while( true );
}

ORIG(0x0605F7A4) void f_0605F7A4(int param_1,int param_2)
{
  bool bVar1;
  int iVar2;
  
  iVar2 = x002_flag_test(0x103);
  if ((iVar2 != 0) && (bVar1 = param_2 < 5, param_2 = 1, bVar1)) {
    param_2 = 0;
  }
  (*(volatile u32 *)0x06023B04) = param_2 + 0x9ce;
  x022_say(param_1,0x80);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x008_item_count ((s32 (*)())0x060545D8)
#define f_0605F4FC ((s32 (*)())FN(0x0605F4FC))
#define f_0605F528 ((s32 (*)())FN(0x0605F528))
#define f_0605F564 ((s32 (*)())FN(0x0605F564))
#define f_0605F5E4 ((s32 (*)())FN(0x0605F5E4))
#define f_0605F6FC ((s32 (*)())FN(0x0605F6FC))
#define f_0605F72C ((s32 (*)())FN(0x0605F72C))
#define f_0605F75C ((s32 (*)())FN(0x0605F75C))
int f_0605F7F0(int param_1);

ORIG(0x0605F7F0) int f_0605F7F0(int param_1)
{
  word wVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  s16 *lv;
  
  iVar6 = 0x80;
  do {
    iVar2 = x002_get_unit_record(iVar6);
    if (((*(short *)(iVar2 + 0x82) == 0) && (*(char *)(iVar2 + 0x99) != '\0')) &&
       (((int)*(char *)(iVar2 + 0xf) & 0x80U) != 0)) {
      f_0605F72C(iVar6);
    }
    iVar6 = iVar6 + 1;
  } while (iVar6 < 0xbc);
  iVar6 = f_0605F4FC();
  lv = (s16 *)MEM32(0x060545E4);
  if (((param_1 == iVar6) && (lv[0] == 0)) && (0 < lv[3])) {
    iVar6 = (int)lv[4];
    if (iVar6 < 0x80) {
      return 0;
    }
    iVar2 = x002_get_unit_record(iVar6);
    if (*(short *)(iVar2 + 0x82) < 1) {
      iVar2 = f_0605F528(*(undefined1 *)(iVar2 + 0x78));
      if (iVar2 == 0) {
        return 0;
      }
      iVar3 = f_0605F5E4();
      iVar4 = f_0605F75C(0);
      if (iVar3 <= iVar4) {
        return 0;
      }
      iVar3 = f_0605F6FC(iVar6);
      if (iVar3 != -1) {
        x002_cutscene_begin();
        x022_actor_balloon(iVar6,0);
        x022_wait(0xf);
        x022_camera_follow(iVar6,1);
        x022_actor_turn_toward(iVar6,param_1);
        x022_wait(0xf);
        uVar5 = f_0605F564(iVar2);
        f_0605F7A4(iVar6,uVar5);
        x003_msg_arg_set(iVar6,1);
        (*(volatile u32 *)0x06023B04) = 0x9cd;
        x022_say(-1,0x80);
        while ((*(volatile u16 *)0x060214AC) != 0) {
          s1st_wait_frames(1);
        }
        iVar2 = (*(code *)0x606809c)(0);
        x003_windows_close_all();
        if (iVar2 == 0) {
          iVar2 = x022_actor_get(param_1, 0x1);
          x022_actor_walk_to(iVar6,*(int *)(iVar2 + 0xc),*(int *)(iVar2 + 0x14));
          x022_actor_wait_move(iVar6);
          x022_camera_follow(param_1,1);
          x022_actor_set_pos(iVar6,0x10000000,0x10000000);
          x003_msg_arg_set(param_1,1);
          x003_msg_arg_set(iVar6,1);
          (*(volatile u32 *)0x06023B04) = 0x9cd;
          iVar2 = 0x80;
          x022_say(-1,0x80);
          wVar1 = 0x107;
        }
        else {
          x022_camera_follow(param_1,1);
          x022_actor_set_pos(iVar6,0x10000000,0x10000000);
          x003_msg_arg_set(iVar6,1);
          (*(volatile u32 *)0x06023B04) = 0x9ce;
          iVar2 = 0x80;
          x022_say(-1,0x80);
          f_0605F72C(iVar6);
          wVar1 = 0x103;
        }
        s1st_sound_cmd((int)(short)wVar1);
        s1st_jingle_wait();
        s1st_wait_frames(2);
        x003_windows_close_all();
        x008_item_count(iVar6,iVar2);
        iVar2 = x002_get_unit_record(iVar6);
        *(undefined1 *)(iVar2 + 0x99) = 0;
        iVar2 = x002_get_unit_record(iVar6);
        *(undefined1 *)(iVar2 + 0x98) = 0;
        x002_cutscene_end();
        return iVar6;
      }
    }
  }
  return 0;
}


/* tasks drawing one of the file's VDP1 command lists, each with its own list (the title card's stile and "End"
 * mark: lib_town3.c's sc_card_task adds them), so the scene's own code rather than a library block */

ORIG(0x06060CC8) void sc_card_stile_draw(void)
{
    s1st_05544(0x06064824, MEM32(0x06023A18) + 0xA0000);
}

ORIG(0x06060CF0) void sc_card_end_draw(void)
{
    s1st_05544(0x06064844, MEM32(0x06023A18) + 0xA0000);
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_06060D4C ((s32 (*)())FN(0x06060D4C))
s32 f_0605E2B8(void);

ORIG(0x0605E2B8) s32 f_0605E2B8(void)
{
  /* funcdiff: --stub 0602A330=0,0602A33C=0,06070078=0,0603D258=0 --nargs 0602A330=0,0602A33C=0,06070078=1,0603D258=1 --stub-captured */
  /* the sprite load wait (1ST, in the HQ member loader) never completes in the test: stubbed, so both versions run on past it instead of stopping at the step limit in different phases of its loop */
  s32 (*fset)() = x002_flag_set;
  s32 (*ftest)() = (void *)0x0602A3C0;
  s32 k = 0x87;
  u8 *gs;

  fset(0x201);
  if (MEMS16(MEM32(0x0602A054) + 0x12) == 0) {
    ftest(0, k);
    ftest(1, 0x8A);
    ftest(2, k);
    ftest(3, 0x8B);
    ftest(4, 0x89);
  }
  x002_cutscene_begin();
  ftest = x002_flag_test;
  k = 0x3D4;
  if (ftest(k) != 0)
    x022_set_talk(0x06062B10);
  if (ftest(k) != 0) {
    k = 0xC16;
    if (ftest(k) == 0) {
      /* (17 Dec 2026, sycl2) the Synchronology (the owner's SYC8 "A)": the games' own start cards after its chapter 4 are left
       * out too, until its order has chapters after 4): no S3 "Chapter 2" card here (S3 plays in the Synchronology after
       * switch 37) */
      if (!bank_sync_on()) f_06060D4C(2, 0);
      f_0605E3B8();
      fset(k);
      x002_cutscene_end();
      return 0;
    }
  }
  gs = (u8 *)MEM32(0x0602A054);
  if (MEMS16(gs + 0x12) == 10)
    ((s32 (*)())FN(0x0605EF38))(0x06062908, MEM8(gs + 0x102));
  else
    ((s32 (*)())FN(0x0605EC2C))(0x06062740, MEM8(gs + 0x102));
  x002_cutscene_end();
  return 0;
}

