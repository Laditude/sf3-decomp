/* X1OHRA_J.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#include "hq_bestiary.h"     /* OPT_HQ_BESTIARY: the bookcase's back opens the Bestiary */
#if OPT_HQ_BESTIARY
/* the bookcase's talk entry (the first of each talk table) without its facing check: HQ_BOOK_SIDE() sorts it */
DATA_AT(0x06061F4A) const u8 hqb_who_06061F48[2] = HQB_WHO_BYTES;
#endif

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_load_flush ((s32 (*)())FN1ST(0x06011F7C))
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0605E74C ((s32 (*)())FN(0x0605E74C))
void f_0605E080(void);
void f_0605E15C(void);
void f_0605E208(void);
void f_0605E2CC(void);
int f_0605E62C(int param_1,int param_2);
void f_06060108(int param_1,int param_2);

ORIG(0x0605E080) void f_0605E080(void)
{
  int iVar1;
  
#if OPT_HQ_BESTIARY
  if (HQ_BOOK_SIDE()) return;    /* the back: the Bestiary; a side: the field menu */
#endif
  x002_cutscene_begin();
  s1st_file_load(0x300,0);
  s1st_file_load(0x1da,0);
  (*(volatile u32 *)0x06023B04) = 0x995;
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
  (*(volatile u32 *)0x06023B04) = 0x997;
  iVar1 = f_0605E74C(3);
  x003_msg_arg_set(iVar1,5);
  x022_say_keep(0x2d,0x80);
  x022_say_keep(0x2d,0x80);
  iVar1 = x022_ask_yes_no(7,0);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x96f;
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
    (*(volatile u32 *)0x06023B04) = 0x996;
    x022_say(0x3d,0x80);
    x002_flag_set(0x82f);
  }
  iVar1 = f_0605E62C(0x3d,0x982);
  if (iVar1 == 0) {
    iVar1 = x002_flag_test(0xc5c);
    (*(volatile u32 *)0x06023B04) = 0x968;
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x966;
    }
    (*(volatile u32 *)0x06061F08) = (*(volatile u32 *)0x06023B04);
    x022_say(0x3d,0x80);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605E2CC) void f_0605E2CC(void)
{
  uint uVar1;
  char cVar2;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  uVar1 = x002_force_nibble_get(0xbc);
  cVar2 = (uVar1 & 7) != 0;
  uVar1 = x002_force_nibble_get(0xb8);
  if ((uVar1 & 7) != 0) {
    cVar2 = cVar2 + '\x01';
  }
  uVar1 = x002_force_nibble_get(0xc0);
  if ((uVar1 & 7) != 0) {
    cVar2 = cVar2 + '\x01';
  }
  x022_actors_face_each_other(0x35,7);
  x022_wait(5);
  (*(volatile u32 *)0x06023B04) = 0x978;
  if (cVar2 == '\x03') {
    (*(volatile u32 *)0x06023B04) = 0x977;
  }
  x022_say(0x35,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E62C) int f_0605E62C(int param_1,int param_2)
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
      x033_apply_pending_exp(param_2 + 1,0x979);
      break;
    case 2:
      x033_level_to(param_2 + 7,0x979);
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

ORIG(0x06060108) void f_06060108(int param_1,int param_2)
{
  bool bVar1;
  int iVar2;
  
  iVar2 = x002_flag_test(0x103);
  if ((iVar2 != 0) && (bVar1 = param_2 < 5, param_2 = 1, bVar1)) {
    param_2 = 0;
  }
  (*(volatile u32 *)0x06023B04) = param_2 + 0x99e;
  x022_say(param_1,0x80);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x008_item_count ((s32 (*)())0x060545D8)
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define f_0605FE60 ((s32 (*)())FN(0x0605FE60))
#define f_0605FE8C ((s32 (*)())FN(0x0605FE8C))
#define f_0605FEC8 ((s32 (*)())FN(0x0605FEC8))
#define f_0605FF48 ((s32 (*)())FN(0x0605FF48))
#define f_06060060 ((s32 (*)())FN(0x06060060))
#define f_06060090 ((s32 (*)())FN(0x06060090))
#define f_060600C0 ((s32 (*)())FN(0x060600C0))
int f_06060154(int param_1);

ORIG(0x06060154) int f_06060154(int param_1)
{
  word wVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  
  iVar6 = 0x80;
  do {
    iVar2 = x002_get_unit_record(iVar6);
    if (((*(short *)(iVar2 + 0x82) == 0) && (*(char *)(iVar2 + 0x99) != '\0')) &&
       (((int)*(char *)(iVar2 + 0xf) & 0x80U) != 0)) {
      f_06060090(iVar6);
    }
    iVar6 = iVar6 + 1;
  } while (iVar6 < 0xbc);
  iVar6 = f_0605FE60();
  if (((param_1 == iVar6) && ((*(s16 *volatile *)0x060545E4)[0] == 0)) && (0 < (*(s16 *volatile *)0x060545E4)[3])) {
    iVar6 = (int)(*(s16 *volatile *)0x060545E4)[4];
    if (iVar6 < 0x80) {
      return 0;
    }
    iVar2 = x002_get_unit_record(iVar6);
    if (*(short *)(iVar2 + 0x82) < 1) {
      iVar2 = f_0605FE8C(*(undefined1 *)(iVar2 + 0x78));
      if (iVar2 == 0) {
        return 0;
      }
      iVar3 = f_0605FF48();
      iVar4 = f_060600C0(0);
      if (iVar3 <= iVar4) {
        return 0;
      }
      iVar3 = f_06060060(iVar6);
      if (iVar3 != -1) {
        x002_cutscene_begin();
        x022_actor_balloon(iVar6,0);
        x022_wait(0xf);
        x022_camera_follow(iVar6,1);
        x022_actor_turn_toward(iVar6,param_1);
        x022_wait(0xf);
        uVar5 = f_0605FEC8(iVar2);
        f_06060108(iVar6,uVar5);
        x003_msg_arg_set(iVar6,1);
        (*(volatile u32 *)0x06023B04) = 0x99d;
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
          (*(volatile u32 *)0x06023B04) = 0x99d;
          iVar2 = 0x80;
          x022_say(-1,0x80);
          wVar1 = 0x107;
        }
        else {
          x022_camera_follow(param_1,1);
          x022_actor_set_pos(iVar6,0x10000000,0x10000000);
          x003_msg_arg_set(iVar6,1);
          (*(volatile u32 *)0x06023B04) = 0x99e;
          iVar2 = 0x80;
          x022_say(-1,0x80);
          f_06060090(iVar6);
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

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
undefined4 f_0605E370(void);

ORIG(0x0605E370) undefined4 f_0605E370(void)
{
  /* funcdiff: --stub 0602A330=0,0602A33C=0,06070078=0,0603D258=0 --nargs 0602A330=0,0602A33C=0,06070078=1,0603D258=1 --stub-captured */
  /* the sprite load wait (1ST, in the HQ member loader) never completes in the test: stubbed, so both versions run on past it instead of stopping at the step limit in different phases of its loop */
  u8 *gs;

  x002_cutscene_begin();
  x002_flag_set(0x201);
  gs = *(u8 **)0x0602A054;
  if (*(s16 *)(gs + 18) == 10) {
    sc_hq_members_heads((u8 *)0x6061de8, gs[0x102]);
  }
  else {
    sc_hq_members((u8 *)0x6061c20, gs[0x102]);
  }
  x022_set_talk(0x6061f48);
  (*(volatile u32 *)0x06061F08) = 0x982;
  x002_cutscene_end();
  return 0;
}

