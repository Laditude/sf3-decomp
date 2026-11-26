/* X1FUTT_J.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#include "hq_bestiary.h"     /* OPT_HQ_BESTIARY: the bookcase's back opens the Bestiary */
#if OPT_HQ_BESTIARY
/* the bookcase's talk entry (the first of each talk table) without its facing check: HQ_BOOK_SIDE() sorts it */
DATA_AT(0x06061DF6) const u8 hqb_who_06061DF4[2] = HQB_WHO_BYTES;
#endif

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_load_flush ((s32 (*)())FN1ST(0x06011F7C))
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0605E64C ((s32 (*)())FN(0x0605E64C))
void f_0605E080(void);
void f_0605E15C(void);
void f_0605E248(void);
int f_0605E52C(int param_1,int param_2);
void f_0605EEFC(int param_1,int param_2);

ORIG(0x0605E080) void f_0605E080(void)
{
  int iVar1;
  
#if OPT_HQ_BESTIARY
  if (HQ_BOOK_SIDE()) return;    /* the back: the Bestiary; a side: the field menu */
#endif
  x002_cutscene_begin();
  s1st_file_load(0x300,0);
  s1st_file_load(0x1da,0);
  (*(volatile u32 *)0x06023B04) = 0x9c3;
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
  x022_actor_turn_toward(0x3d,7);
  iVar1 = x002_flag_test(0x82f);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9c4;
    x022_say(0x3d,0x80);
    x002_flag_set(0x82f);
  }
  iVar1 = f_0605E52C(0x3d,0x9b0);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x96c;
    x022_say(0x3d,0x80);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605E248) void f_0605E248(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x2d,7);
  (*(volatile u32 *)0x06023B04) = 0x9c5;
  iVar1 = f_0605E64C(3);
  x003_msg_arg_set(iVar1,5);
  x022_say_keep(0x2d,0x80);
  x022_say_keep(0x2d,0x80);
  iVar1 = x022_ask_yes_no(7,0);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x973;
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

ORIG(0x0605E52C) int f_0605E52C(int param_1,int param_2)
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
      x033_apply_pending_exp(param_2 + 1,0x9a7);
      break;
    case 2:
      x033_level_to(param_2 + 7,0x9a7);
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

ORIG(0x0605EEFC) void f_0605EEFC(int param_1,int param_2)
{
  bool bVar1;
  int iVar2;
  
  iVar2 = x002_flag_test(0x103);
  if ((iVar2 != 0) && (bVar1 = param_2 < 5, param_2 = 1, bVar1)) {
    param_2 = 0;
  }
  (*(volatile u32 *)0x06023B04) = param_2 + 0x9cc;
  x022_say(param_1,0x80);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x008_item_count ((s32 (*)())0x060545D8)
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define f_0605EC54 ((s32 (*)())FN(0x0605EC54))
#define f_0605EC80 ((s32 (*)())FN(0x0605EC80))
#define f_0605ECBC ((s32 (*)())FN(0x0605ECBC))
#define f_0605ED3C ((s32 (*)())FN(0x0605ED3C))
#define f_0605EE54 ((s32 (*)())FN(0x0605EE54))
#define f_0605EE84 ((s32 (*)())FN(0x0605EE84))
#define f_0605EEB4 ((s32 (*)())FN(0x0605EEB4))
int f_0605EF48(int param_1);

ORIG(0x0605EF48) int f_0605EF48(int param_1)
{
  word wVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  short *lv;
  
  iVar6 = 0x80;
  do {
    iVar2 = x002_get_unit_record(iVar6);
    if (((*(short *)(iVar2 + 0x82) == 0) && (*(char *)(iVar2 + 0x99) != '\0')) &&
       (((int)*(char *)(iVar2 + 0xf) & 0x80U) != 0)) {
      f_0605EE84(iVar6);
    }
    iVar6 = iVar6 + 1;
  } while (iVar6 < 0xbc);
  iVar6 = f_0605EC54();
  lv = *(short **)0x060545E4;
  if (((param_1 == iVar6) && (*lv == 0)) && (0 < lv[3])) {
    iVar6 = (int)lv[4];
    if (iVar6 < 0x80) {
      return 0;
    }
    iVar2 = x002_get_unit_record(iVar6);
    if (*(short *)(iVar2 + 0x82) < 1) {
      iVar2 = f_0605EC80(*(undefined1 *)(iVar2 + 0x78));
      if (iVar2 == 0) {
        return 0;
      }
      iVar3 = f_0605ED3C();
      iVar4 = f_0605EEB4(0);
      if (iVar3 <= iVar4) {
        return 0;
      }
      iVar3 = f_0605EE54(iVar6);
      if (iVar3 != -1) {
        x002_cutscene_begin();
        x022_actor_balloon(iVar6,0);
        x022_wait(0xf);
        x022_camera_follow(iVar6,1);
        x022_actor_turn_toward(iVar6,param_1);
        x022_wait(0xf);
        uVar5 = f_0605ECBC(iVar2);
        f_0605EEFC(iVar6,uVar5);
        x003_msg_arg_set(iVar6,1);
        (*(volatile u32 *)0x06023B04) = 0x9cb;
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
          (*(volatile u32 *)0x06023B04) = 0x9cb;
          iVar2 = 0x80;
          x022_say(-1,0x80);
          wVar1 = 0x107;
        }
        else {
          x022_camera_follow(param_1,1);
          x022_actor_set_pos(iVar6,0x10000000,0x10000000);
          x003_msg_arg_set(iVar6,1);
          (*(volatile u32 *)0x06023B04) = 0x9cc;
          iVar2 = 0x80;
          x022_say(-1,0x80);
          f_0605EE84(iVar6);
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
undefined4 f_0605E1E4(void);

ORIG(0x0605E1E4) undefined4 f_0605E1E4(void)
{
  /* funcdiff: --stub 0602A330=0,0602A33C=0,0603D258=0 --nargs 0602A330=0,0602A33C=0,0603D258=1 --stub-captured */
  /* the sprite load wait (1ST, in the HQ member loader) never completes in the test: stubbed, so both versions run on past it instead of stopping at the step limit in different phases of its loop */
  int base;
  void (*pcVar1)(int, u32);
  int dVar2;
  
  x002_cutscene_begin();
  base = *(volatile int *)0x0602A054;
  if (*(short *)(base + 0x12) == 10) {
    dVar2 = 0x6061cd0;
    pcVar1 = (void (*)(int, u32))FN(0x0605E690);
  }
  else {
    dVar2 = 0x6061b08;
    pcVar1 = (void (*)(int, u32))FN(0x0605E384);
  }
  pcVar1(dVar2, *(u8 *)(base + 0x102));
  x002_flag_set(0x201);
  x002_cutscene_end();
  return 0;
}

