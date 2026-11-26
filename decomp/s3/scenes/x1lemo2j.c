/* X1LEMO2J.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#include "hq_bestiary.h"     /* OPT_HQ_BESTIARY: the bookcase's back opens the Bestiary */
#if OPT_HQ_BESTIARY
/* the bookcase's talk entry (the first of each talk table) without its facing check: HQ_BOOK_SIDE() sorts it */
DATA_AT(0x0606207E) const u8 hqb_who_0606207C[2] = HQB_WHO_BYTES;
DATA_AT(0x060620BA) const u8 hqb_who_060620B8[2] = HQB_WHO_BYTES;
DATA_AT(0x06062222) const u8 hqb_who_06062220[2] = HQB_WHO_BYTES;
DATA_AT(0x06062396) const u8 hqb_who_06062394[2] = HQB_WHO_BYTES;
#endif

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_load_flush ((s32 (*)())FN1ST(0x06011F7C))
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0605E5EC ((s32 (*)())FN(0x0605E5EC))
#define f_0605E8B4 ((s32 (*)())FN(0x0605E8B4))
#define f_0605E8F8 ((s32 (*)())FN(0x0605E8F8))
#define f_0605ECD0 ((s32 (*)())FN(0x0605ECD0))
void f_0605E06C(void);
void f_0605E148(void);
void f_0605E28C(void);
void f_0605E314(void);
void f_0605E39C(int param_1);
undefined4 f_0605E418(void);
int f_0605E794(int param_1,int param_2);
void f_06060270(int param_1,int param_2);

ORIG(0x0605E06C) void f_0605E06C(void)
{
  int iVar1;
  
#if OPT_HQ_BESTIARY
  if (HQ_BOOK_SIDE()) return;    /* the back: the Bestiary; a side: the field menu */
#endif
  x002_cutscene_begin();
  s1st_file_load(0x300,0);
  s1st_file_load(0x1da,0);
  (*(volatile u32 *)0x06023B04) = 0x9ba;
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

ORIG(0x0605E148) void f_0605E148(void)
{
  char cVar1;
  int a0;
  code *pcVar2;
  char *pcVar3;
  int iVar4;
  
  iVar4 = 7;
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x102) == '\x01') {
    iVar4 = 0;
  }
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x102) == '\x02') {
    iVar4 = 0x14;
  }
  x002_cutscene_begin();
  x022_actor_turn_toward(0x27,iVar4);
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x102) == '\x02') {
    (*(volatile u32 *)0x06023B04) = 0x9d6;
    a0 = f_0605E8B4(2);
    x003_msg_arg_set(a0,5);
    x022_say_keep(0x27,0x80);
    x022_say_keep(0x27,0x80);
    iVar4 = x022_ask_yes_no(iVar4,0);
    if (iVar4 == 0) {
      pcVar3 = (char *)((*(volatile u32 *)0x0602A054) + 0x102);
      cVar1 = *pcVar3;
      if (cVar1 == '\x01') {
        (*(volatile u32 *)0x06023B04) = 0x979;
        cVar1 = *pcVar3;
      }
      if (cVar1 == '\x02') {
        (*(volatile u32 *)0x06023B04) = 0x98b;
      }
      if (*pcVar3 == '\x03') {
        (*(volatile u32 *)0x06023B04) = 0x99c;
      }
      x022_say_keep(0x27,0x80);
      goto LAB_0605e234;
    }
    x022_say_keep(0x27,0x80);
    x022_say_keep(0x27,0x80);
    x022_say_keep(0x27,0x80);
    pcVar2 = (code *)0x60700e4;
  }
  else {
    if (*(char *)((*(volatile u32 *)0x0602A054) + 0x102) == '\x01') {
      (*(volatile u32 *)0x06023B04) = 0x979;
    }
    if (*(char *)((*(volatile u32 *)0x0602A054) + 0x102) == '\x03') {
      (*(volatile u32 *)0x06023B04) = 0x99c;
    }
    pcVar2 = (code *)0x60700d8;
  }
  (*pcVar2)(0x27,0x80);
LAB_0605e234:
  x002_cutscene_end();
  return;
}

ORIG(0x0605E28C) void f_0605E28C(void)
{
  int a1;
  
  a1 = 7;
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x102) == '\x01') {
    a1 = 0;
  }
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x102) == '\x02') {
    a1 = 0x14;
  }
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = s1st_rand_n(3);
  (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x06023B04) + 0x966;
  x022_actors_face_each_other(0x3f,a1);
  s1st_sound_cmd(0x243);
  x022_say(0x3f,0x80);
  x022_wait(5);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E314) void f_0605E314(void)
{
  int iVar1;
  
  iVar1 = 7;
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x102) == '\x01') {
    iVar1 = 0;
  }
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x102) == '\x02') {
    iVar1 = 0x14;
  }
  x002_cutscene_begin();
  x022_actors_face_each_other(0x26,iVar1);
  s1st_sound_cmd(0x24d);
  iVar1 = x002_flag_test(0xcaf);
  (*(volatile u32 *)0x06023B04) = 0x978;
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x977;
  }
  x022_say(0x26,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E39C) void f_0605E39C(int param_1)
{
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x102) == '\x02') {
    f_0605ECD0(param_1,2);
  }
  else {
    x002_cutscene_begin();
    (*(volatile u32 *)0x06023B04) = 0x99d;
    x022_actors_face_each_other(param_1,(*(volatile u32 *)0x06061CD0));
    x022_wait(5);
    x022_say(param_1,0x80);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E418) undefined4 f_0605E418(void)
{
  byte bVar1;
  int iVar2;
  uint uVar3;
  dword a0;
  
  x002_cutscene_begin();
  x002_flag_set(0x201);
  iVar2 = x002_flag_test(0x3ed);
  if (iVar2 == 0) {
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 10) {
      f_0605E8F8(0x6061f70,2);
    }
    else {
      f_0605E5EC(0x6061da8,2);
      x022_actor_set_pos(0x15,0x10000000,0x10000000);
    }
    uVar3 = x002_force_nibble_get(0x94);
    if ((uVar3 & 7) == 0) {
      x022_actor_set_pos(0x3e,0x10000000,0x10000000);
    }
  }
  else {
    x022_actor_set_pos(0x3e,0x10000000,0x10000000);
    iVar2 = x002_flag_test(0x831);
    if (iVar2 == 1) {
      x022_actor_set_pos(0x3f,0x10000000,0x10000000);
    }
  }
  x022_actor_set_pos(0x3d,0x10000000,0x10000000);
  bVar1 = *(byte *)((*(volatile u32 *)0x0602A054) + 0x102);
  if (bVar1 == 2) {
    a0 = 0x6062220;
    (*(volatile u32 *)0x06061CD0) = 0x14;
  }
  else if (bVar1 < 3) {
    if (bVar1 != 1) goto LAB_0605e4ee;
    a0 = 0x60620b8;
    (*(volatile u32 *)0x06061CD0) = 0;
  }
  else {
    if (bVar1 != 3) goto LAB_0605e4ee;
    (*(volatile u32 *)0x06061CD0) = 7;
    a0 = 0x6062394;
  }
  x022_set_talk(a0);
LAB_0605e4ee:
  (*(volatile u32 *)0x06062078) = 0x9a7;
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E794) int f_0605E794(int param_1,int param_2)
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
      x033_apply_pending_exp(param_2 + 1,0x99e);
      break;
    case 2:
      x033_level_to(param_2 + 7,0x99e);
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

ORIG(0x06060270) void f_06060270(int param_1,int param_2)
{
  bool bVar1;
  int iVar2;
  
  iVar2 = x002_flag_test(0x103);
  if ((iVar2 != 0) && (bVar1 = param_2 < 5, param_2 = 1, bVar1)) {
    param_2 = 0;
  }
  (*(volatile u32 *)0x06023B04) = param_2 + 0x9dd;
  x022_say(param_1,0x80);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x008_item_count ((s32 (*)())0x060545D8)
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define f_0605FFC8 ((s32 (*)())FN(0x0605FFC8))
#define f_0605FFF4 ((s32 (*)())FN(0x0605FFF4))
#define f_06060030 ((s32 (*)())FN(0x06060030))
#define f_060600B0 ((s32 (*)())FN(0x060600B0))
#define f_060601C8 ((s32 (*)())FN(0x060601C8))
#define f_060601F8 ((s32 (*)())FN(0x060601F8))
#define f_06060228 ((s32 (*)())FN(0x06060228))
int f_060602BC(int param_1);

ORIG(0x060602BC) int f_060602BC(int param_1)
{
  word wVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  short *psVar7;
  
  iVar6 = 0x80;
  do {
    iVar2 = x002_get_unit_record(iVar6);
    if (((*(short *)(iVar2 + 0x82) == 0) && (*(char *)(iVar2 + 0x99) != '\0')) &&
       (((int)*(char *)(iVar2 + 0xf) & 0x80U) != 0)) {
      f_060601F8(iVar6);
    }
    iVar6 = iVar6 + 1;
  } while (iVar6 < 0xbc);
  iVar6 = f_0605FFC8();
  psVar7 = *(short **)0x060545E4;
  if (((param_1 == iVar6) && (*psVar7 == 0)) && (0 < psVar7[3])) {
    iVar6 = (int)psVar7[4];
    if (iVar6 < 0x80) {
      return 0;
    }
    iVar2 = x002_get_unit_record(iVar6);
    if (*(short *)(iVar2 + 0x82) < 1) {
      iVar2 = f_0605FFF4(*(undefined1 *)(iVar2 + 0x78));
      if (iVar2 == 0) {
        return 0;
      }
      iVar3 = f_060600B0();
      iVar4 = f_06060228(0);
      if (iVar3 <= iVar4) {
        return 0;
      }
      iVar3 = f_060601C8(iVar6);
      if (iVar3 != -1) {
        x002_cutscene_begin();
        x022_actor_balloon(iVar6,0);
        x022_wait(0xf);
        x022_camera_follow(iVar6,1);
        x022_actor_turn_toward(iVar6,param_1);
        x022_wait(0xf);
        uVar5 = f_06060030(iVar2);
        f_06060270(iVar6,uVar5);
        x003_msg_arg_set(iVar6,1);
        (*(volatile u32 *)0x06023B04) = 0x9dc;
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
          (*(volatile u32 *)0x06023B04) = 0x9dc;
          iVar2 = 0x80;
          x022_say(-1,0x80);
          wVar1 = 0x107;
        }
        else {
          x022_camera_follow(param_1,1);
          x022_actor_set_pos(iVar6,0x10000000,0x10000000);
          x003_msg_arg_set(iVar6,1);
          (*(volatile u32 *)0x06023B04) = 0x9dd;
          iVar2 = 0x80;
          x022_say(-1,0x80);
          f_060601F8(iVar6);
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

