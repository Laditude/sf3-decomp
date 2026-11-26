/* X1HOW_J.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#include "hq_bestiary.h"     /* OPT_HQ_BESTIARY: the bookcase's back opens the Bestiary */
#if OPT_HQ_BESTIARY
/* the bookcase's talk entry (the first of each talk table) without its facing check: HQ_BOOK_SIDE() sorts it */
DATA_AT(0x0606248E) const u8 hqb_who_0606248C[2] = HQB_WHO_BYTES;
#endif

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_load_flush ((s32 (*)())FN1ST(0x06011F7C))
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0605EC18 ((s32 (*)())FN(0x0605EC18))
void f_0605E080(void);
void f_0605E15C(void);
void f_0605E208(void);
undefined4 f_0605E2AC(void);
void f_0605E378(void);
void f_0605E3EC(void);
int f_0605EAF8(int param_1,int param_2);
void f_060605D4(int param_1,int param_2);

ORIG(0x0605E080) void f_0605E080(void)
{
  int iVar1;
  
#if OPT_HQ_BESTIARY
  if (HQ_BOOK_SIDE()) return;    /* the back: the Bestiary; a side: the field menu */
#endif
  x002_cutscene_begin();
  s1st_file_load(0x300,0);
  s1st_file_load(0x1da,0);
  (*(volatile u32 *)0x06023B04) = 0x9a0;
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

ORIG(0x0605E15C) void f_0605E15C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x2d,7);
  (*(volatile u32 *)0x06023B04) = 0x9a2;
  iVar1 = f_0605EC18(3);
  x003_msg_arg_set(iVar1,5);
  x022_say_keep(0x2d,0x80);
  x022_say_keep(0x2d,0x80);
  iVar1 = x022_ask_yes_no(7,0);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x978;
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

ORIG(0x0605E208) void f_0605E208(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3d,7);
  iVar1 = x002_flag_test(0x82f);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9a1;
    x022_say(0x3d,0x80);
    x002_flag_set(0x82f);
  }
  iVar1 = f_0605EAF8(0x3d,0x98d);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x971;
    x022_say(0x3d,0x80);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605E2AC) undefined4 f_0605E2AC(void)
{
  int iVar1;
  code *pcVar2;
  dword dVar3;
  undefined1 uVar4;
  
  x002_flag_clear(0x12f);
  x002_cutscene_begin();
  x002_flag_set(0x201);
  iVar1 = x002_flag_test(0xc67);
  if (iVar1 == 0) {
    f_0605E378();
    x002_flag_set(0xc67);
  }
  else {
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 10) {
      dVar3 = 0x606232c;
      pcVar2 = (code *)FN(0x0605EC5C);
      uVar4 = *(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x102);
    }
    else {
      uVar4 = *(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x102);
      dVar3 = 0x6062164;
      pcVar2 = (code *)FN(0x0605E950);
    }
    (*pcVar2)(dVar3,uVar4);
  }
  x022_set_talk(0x606248c);
  (*(volatile u32 *)0x0606244C) = 0x98d;
  x022_actor_run_script(0x37,0x6062058);
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E378) void f_0605E378(void)
{
  s1st_sound_cmd(0x28f);
  s1st_file_load_wait(0x478,0x210000);
  x005_sprite_register_sheet(0x210000);
  x022_load_char_sprites(0x6062858,0x219000);
  s1st_load_wait();
  x022_actors_add(0x6062780);
  f_0605E3EC();
  return;
}

ORIG(0x0605E3EC) void f_0605E3EC(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  (*(volatile u32 *)0x06023B04) = 0x966;
  x022_actor_set_pos(7,0x4b00000,0x2b00000);
  x022_actor_turn_to(7,0);
  x022_camera_follow(0x37,0);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0xf000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_actor_boing(0x37,2);
  x022_wait(10);
  x022_actor_turn_to(0x37,-0x8000);
  x022_wait(10);
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_set_speed(0x20000,0x10000);
  x022_camera_move(0x4c00000,0,0x2e00000,1);
  x022_camera_rotate(0x60000,0xff9c0000,100,0);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  *(dword *)((*(u16 *volatile *)0x0603CA80) + 2) = 0xfe980000;
  *(undefined4 *)(puVar1 + 8) = 100;
  x022_actor_set_speed(0x37,0x20000,0x10000);
  x022_actor_run_script(0x37,0x6062034);
  x022_actor_wait_script(0x37);
  x022_wait(10);
  x022_actor_boing(0x37,2);
  x022_wait(10);
  x022_actor_turn_toward(0x37,0x3d);
  x022_wait(10);
  x022_say(0x37,0x80);
  x022_wait(0x14);
  x022_wait(0x50);
  x022_actor_turn_toward(0x3d,0x37);
  x022_wait(10);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_boing(0x2d,2);
  x022_wait(10);
  x022_say(0x2d,0x80);
  x022_wait(10);
  x022_actor_turn_to(0x3d,-0x4000);
  x022_actor_boing(0x20,3);
  x022_wait(10);
  x022_actor_turn_toward(0x20,0x2d);
  x022_wait(10);
  x022_say(0x20,0x80);
  x022_wait(10);
  x022_actor_boing(0x28,2);
  x022_wait(10);
  x022_say(0x28,0x80);
  x022_wait(10);
  x022_actors_face_each_other(0x28,0x20);
  x022_wait(10);
  x022_actor_boing(0x28,2);
  x022_actor_boing(0x20,2);
  x022_wait(10);
  x022_actor_turn_to(0x28,0x1000);
  x022_actor_turn_to(0x20,-0x1000);
  x022_actor_set_anim(0x2b,4);
  x022_actor_wait_anim(0x2b);
  x022_wait(10);
  x022_say(0x2b,0x80);
  x022_wait(10);
  x022_actor_boing(0x2c,2);
  x022_wait(10);
  x022_actor_turn_toward(0x2c,0x2b);
  x022_wait(10);
  x022_say(0x2c,0x80);
  x022_wait(10);
  x022_actors_face_each_other(0x2b,0x2c);
  x022_wait(10);
  x022_actor_boing(0x2c,2);
  x022_actor_set_anim(0x2b,4);
  x022_actor_wait_anim(0x2b);
  x022_wait(0x14);
  x022_actor_boing(0x31,2);
  x022_wait(10);
  x022_say(0x31,0x80);
  x022_wait(10);
  x022_actor_turn_to(0x2b,0x4000);
  x022_actor_turn_to(0x2c,0x5000);
  x022_actor_turn_toward(0x1f,0x31);
  x022_wait(10);
  x022_actor_set_anim(0x1f,3);
  x022_actor_wait_anim(0x1f);
  x022_wait(10);
  x022_say(0x1f,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x1f,7);
  x022_wait(10);
  x022_say(0x1f,0x80);
  x022_wait(10);
  x022_actor_boing(7,2);
  x022_wait(10);
  x022_actor_turn_toward(7,0x3d);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actors_face_each_other(7,0x1f);
  x022_wait(10);
  x022_actor_set_anim(7,3);
  x022_actor_set_anim(0x1f,3);
  x022_actor_wait_anim(0x1f);
  x022_wait(10);
  x002_prefetch_exit(1);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  *(dword *)((*(u16 *volatile *)0x0603CA80) + 2) = 0xfe000000;
  *(undefined4 *)(puVar1 + 8) = 0x3c;
  x022_camera_rotate(0xfffa0000,0,0x3c,0);
  x022_camera_move(0x4b00000,0,0x3500000,1);
  x022_actor_set_speed(7,0x20000,0x10000);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x4900000,0x2900000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x4700000,0x2b00000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x4700000,0x3100000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x4b00000,0x3500000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  x022_actor_turn_toward(7,0x1f);
  x022_wait(10);
  x022_actor_set_speed(0x1f,0x20000,0x10000);
  x022_actor_set_anim(0x1f,2);
  x022_actor_walk_to(0x1f,0x4b00000,0x3500000);
  x022_actor_wait_move(0x1f);
  x022_actor_set_anim(0x1f,1);
  x022_actor_set_pos(0x1f,0x10000000,0x10000000);
  x022_actor_set_speed(7,0x40000,0x20000);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x4c00000,0x4100000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  s1st_sound_cmd(0x20c);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  return;
}

ORIG(0x0605EAF8) int f_0605EAF8(int param_1,int param_2)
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
      x033_apply_pending_exp(param_2 + 1,0x984);
      break;
    case 2:
      x033_level_to(param_2 + 7,0x984);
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

ORIG(0x060605D4) void f_060605D4(int param_1,int param_2)
{
  bool bVar1;
  int iVar2;
  
  iVar2 = x002_flag_test(0x103);
  if ((iVar2 != 0) && (bVar1 = param_2 < 5, param_2 = 1, bVar1)) {
    param_2 = 0;
  }
  (*(volatile u32 *)0x06023B04) = param_2 + 0x9a9;
  x022_say(param_1,0x80);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x008_item_count ((s32 (*)())0x060545D8)
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define f_0606032C ((s32 (*)())FN(0x0606032C))
#define f_06060358 ((s32 (*)())FN(0x06060358))
#define f_06060394 ((s32 (*)())FN(0x06060394))
#define f_06060414 ((s32 (*)())FN(0x06060414))
#define f_0606052C ((s32 (*)())FN(0x0606052C))
#define f_0606055C ((s32 (*)())FN(0x0606055C))
#define f_0606058C ((s32 (*)())FN(0x0606058C))
int f_06060620(int param_1);

ORIG(0x06060620) int f_06060620(int param_1)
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
      f_0606055C(iVar6);
    }
    iVar6 = iVar6 + 1;
  } while (iVar6 < 0xbc);
  iVar6 = f_0606032C();
  lv = (s16 *)MEM32(0x060545E4);
  if (((param_1 == iVar6) && (lv[0] == 0)) && (0 < lv[3])) {
    iVar6 = (int)lv[4];
    if (iVar6 < 0x80) {
      return 0;
    }
    iVar2 = x002_get_unit_record(iVar6);
    if (*(short *)(iVar2 + 0x82) < 1) {
      iVar2 = f_06060358(*(undefined1 *)(iVar2 + 0x78));
      if (iVar2 == 0) {
        return 0;
      }
      iVar3 = f_06060414();
      iVar4 = f_0606058C(0);
      if (iVar3 <= iVar4) {
        return 0;
      }
      iVar3 = f_0606052C(iVar6);
      if (iVar3 != -1) {
        x002_cutscene_begin();
        x022_actor_balloon(iVar6,0);
        x022_wait(0xf);
        x022_camera_follow(iVar6,1);
        x022_actor_turn_toward(iVar6,param_1);
        x022_wait(0xf);
        uVar5 = f_06060394(iVar2);
        f_060605D4(iVar6,uVar5);
        x003_msg_arg_set(iVar6,1);
        (*(volatile u32 *)0x06023B04) = 0x9a8;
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
          (*(volatile u32 *)0x06023B04) = 0x9a8;
          iVar2 = 0x80;
          x022_say(-1,0x80);
          wVar1 = 0x107;
        }
        else {
          x022_camera_follow(param_1,1);
          x022_actor_set_pos(iVar6,0x10000000,0x10000000);
          x003_msg_arg_set(iVar6,1);
          (*(volatile u32 *)0x06023B04) = 0x9a9;
          iVar2 = 0x80;
          x022_say(-1,0x80);
          f_0606055C(iVar6);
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

