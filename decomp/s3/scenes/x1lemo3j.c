/* X1LEMO3J.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#include "wide_classes.h"   /* the tier tests and CLS_REC (the PC's 16-bit classes; wfix, 2 Dec 2026) */
#include "hq_bestiary.h"     /* OPT_HQ_BESTIARY: the bookcase's back opens the Bestiary */
#if OPT_HQ_BESTIARY
/* the bookcase's talk entry (the first of each talk table) without its facing check: HQ_BOOK_SIDE() sorts it */
DATA_AT(0x06062296) const u8 hqb_who_06062294[2] = HQB_WHO_BYTES;
DATA_AT(0x060622D2) const u8 hqb_who_060622D0[2] = HQB_WHO_BYTES;
DATA_AT(0x0606246A) const u8 hqb_who_06062468[2] = HQB_WHO_BYTES;
DATA_AT(0x060625F6) const u8 hqb_who_060625F4[2] = HQB_WHO_BYTES;
#endif

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_load_flush ((s32 (*)())FN1ST(0x06011F7C))
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0605E06C ((s32 (*)())FN(0x0605E06C))
#define f_0605EA78 ((s32 (*)())FN(0x0605EA78))
void f_0605E080(void);
void f_0605E15C(void);
void f_0605E2BC(void);
void f_0605E320(void);
void f_0605E444(int param_1);
void f_0605E4C0(void);
void f_0605E550(void);
int f_0605E958(int param_1,int param_2);
void f_06060434(int param_1,int param_2);

ORIG(0x0605E080) void f_0605E080(void)
{
  int iVar1;
  
#if OPT_HQ_BESTIARY
  if (HQ_BOOK_SIDE()) return;    /* the back: the Bestiary; a side: the field menu */
#endif
  x002_cutscene_begin();
  s1st_file_load(0x300,0);
  s1st_file_load(0x1da,0);
  (*(volatile u32 *)0x06023B04) = 0x9c8;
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
  x022_actor_turn_toward(0x2d,iVar4);
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x102) == '\x03') {
    (*(volatile u32 *)0x06023B04) = 0x9de;
    a0 = f_0605EA78(3);
    x003_msg_arg_set(a0,5);
    x022_say_keep(0x2d,0x80);
    x022_say_keep(0x2d,0x80);
    iVar4 = x022_ask_yes_no(iVar4,0);
    if (iVar4 == 0) {
      pcVar3 = (char *)((*(volatile u32 *)0x0602A054) + 0x102);
      cVar1 = *pcVar3;
      if (cVar1 == '\x01') {
        (*(volatile u32 *)0x06023B04) = 0x973;
        cVar1 = *pcVar3;
      }
      if (cVar1 == '\x02') {
        (*(volatile u32 *)0x06023B04) = 0x988;
      }
      if (*pcVar3 == '\x03') {
        (*(volatile u32 *)0x06023B04) = 0x99c;
      }
      x022_say_keep(0x2d,0x80);
      goto LAB_0605e248;
    }
    x022_say_keep(0x2d,0x80);
    x022_say_keep(0x2d,0x80);
    x022_say_keep(0x2d,0x80);
    pcVar2 = (code *)0x60700e4;
  }
  else {
    if (*(char *)((*(volatile u32 *)0x0602A054) + 0x102) == '\x01') {
      (*(volatile u32 *)0x06023B04) = 0x973;
    }
    if (*(char *)((*(volatile u32 *)0x0602A054) + 0x102) == '\x02') {
      (*(volatile u32 *)0x06023B04) = 0x988;
    }
    pcVar2 = (code *)0x60700d8;
  }
  (*pcVar2)(0x2d,0x80);
LAB_0605e248:
  x002_cutscene_end();
  return;
}

ORIG(0x0605E2BC) void f_0605E2BC(void)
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
  x022_actors_face_each_other(0x26,a1);
  s1st_sound_cmd(0x24d);
  x022_say(0x26,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E320) void f_0605E320(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_get_unit_record(0x3a);
  x022_actor_turn_toward(7,0x3a);
  x022_actor_balloon(0x3a,7);
  (*(volatile u32 *)0x06023B04) = 0x966;
  x022_say(0x3a,0x80);
  x022_actor_turn_toward(0x3a,7);
  x022_say(0x3a,0x80);
  x003_msg_arg_set((int)CLS_REC((u8 *)iVar1),3);
  x003_msg_arg_set(0x3a,1);
  x002_force_join(0x3a);
  s1st_sound_cmd(0x38);
  x003_msg_window(0x968,0xa0,0x78,1);
  x022_wait(0x1e);
  iVar1 = 0;
  do {
    if ((*(volatile u16 *)0x060214AC) != 0) break;
    s1st_wait_frames(1);
    iVar1 = iVar1 + 1;
  } while (iVar1 < 0x78);
  x003_windows_close_all();
  x022_actor_turn_toward(0x3a,0x2c);
  (*(volatile u32 *)0x06023B04) = 0x969;
  x022_say(0x3a,0x80);
  x002_play_scene_music();
  x002_flag_set(0xcaa);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E444) void f_0605E444(int param_1)
{
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x102) == '\x03') {
    f_0605E06C();
  }
  else {
    x002_cutscene_begin();
    (*(volatile u32 *)0x06023B04) = 0x9ab;
    x022_actors_face_each_other(param_1,(*(volatile u32 *)0x06061EE8));
    x022_wait(5);
    x022_say(param_1,0x80);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E4C0) void f_0605E4C0(void)
{
  uint uVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  uVar1 = x002_force_nibble_get(0xb8);
  if (((uVar1 & 7) == 0) || (uVar1 = x002_force_nibble_get(0xbc), (uVar1 & 7) == 0)) {
    (*(volatile u32 *)0x06023B04) = 0x977;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x976;
  }
  x022_actors_face_each_other(0x30,(*(volatile u32 *)0x06061EE8));
  x022_wait(5);
  x022_say(0x30,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E550) void f_0605E550(void)
{
  uint uVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  uVar1 = x002_force_nibble_get(0xb8);
  if (((uVar1 & 7) == 0) || (uVar1 = x002_force_nibble_get(0xbc), (uVar1 & 7) == 0)) {
    (*(volatile u32 *)0x06023B04) = 0x98c;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x98b;
  }
  x022_actors_face_each_other(0x30,(*(volatile u32 *)0x06061EE8));
  x022_wait(5);
  x022_say(0x30,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E958) int f_0605E958(int param_1,int param_2)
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
      x033_apply_pending_exp(param_2 + 1,0x9ac);
      break;
    case 2:
      x033_level_to(param_2 + 7,0x9ac);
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

ORIG(0x06060434) void f_06060434(int param_1,int param_2)
{
  bool bVar1;
  int iVar2;
  
  iVar2 = x002_flag_test(0x103);
  if ((iVar2 != 0) && (bVar1 = param_2 < 5, param_2 = 1, bVar1)) {
    param_2 = 0;
  }
  (*(volatile u32 *)0x06023B04) = param_2 + 0x9eb;
  x022_say(param_1,0x80);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x008_item_count ((s32 (*)())0x060545D8)
#define f_0606018C ((s32 (*)())FN(0x0606018C))
#define f_060601B8 ((s32 (*)())FN(0x060601B8))
#define f_060601F4 ((s32 (*)())FN(0x060601F4))
#define f_06060274 ((s32 (*)())FN(0x06060274))
#define f_0606038C ((s32 (*)())FN(0x0606038C))
#define f_060603BC ((s32 (*)())FN(0x060603BC))
#define f_060603EC ((s32 (*)())FN(0x060603EC))
int f_06060480(int param_1);

ORIG(0x06060480) int f_06060480(int param_1)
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
      f_060603BC(iVar6);
    }
    iVar6 = iVar6 + 1;
  } while (iVar6 < 0xbc);
  iVar6 = f_0606018C();
  if (((param_1 == iVar6) && ((*(s16 *volatile *)0x060545E4)[0] == 0)) && (0 < (*(s16 *volatile *)0x060545E4)[3])) {
    iVar6 = (int)(*(s16 *volatile *)0x060545E4)[4];
    if (iVar6 < 0x80) {
      return 0;
    }
    iVar2 = x002_get_unit_record(iVar6);
    if (*(short *)(iVar2 + 0x82) < 1) {
      iVar2 = f_060601B8(*(undefined1 *)(iVar2 + 0x78));
      if (iVar2 == 0) {
        return 0;
      }
      iVar3 = f_06060274();
      iVar4 = f_060603EC(0);
      if (iVar3 <= iVar4) {
        return 0;
      }
      iVar3 = f_0606038C(iVar6);
      if (iVar3 != -1) {
        x002_cutscene_begin();
        x022_actor_balloon(iVar6,0);
        x022_wait(0xf);
        x022_camera_follow(iVar6,1);
        x022_actor_turn_toward(iVar6,param_1);
        x022_wait(0xf);
        uVar5 = f_060601F4(iVar2);
        f_06060434(iVar6,uVar5);
        x003_msg_arg_set(iVar6,1);
        (*(volatile u32 *)0x06023B04) = 0x9ea;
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
          (*(volatile u32 *)0x06023B04) = 0x9ea;
          iVar2 = 0x80;
          x022_say(-1,0x80);
          wVar1 = 0x107;
        }
        else {
          x022_camera_follow(param_1,1);
          x022_actor_set_pos(iVar6,0x10000000,0x10000000);
          x003_msg_arg_set(iVar6,1);
          (*(volatile u32 *)0x06023B04) = 0x9eb;
          iVar2 = 0x80;
          x022_say(-1,0x80);
          f_060603BC(iVar6);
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
#define f_0605E7B0 ((s32 (*)())FN(0x0605E7B0))
#define f_0605EABC ((s32 (*)())FN(0x0605EABC))
undefined4 f_0605E5E0(void);

ORIG(0x0605E5E0) undefined4 f_0605E5E0(void)
{
  /* funcdiff: --stub 0602A330=0,0602A33C=0,06070078=0,06070168=0,060701A4=0,0603D258=0 --nargs 0602A330=0,0602A33C=0,06070078=1,06070168=2,060701A4=3,0603D258=1 --stub-captured */
  /* the sprite load wait (1ST, in the HQ member loader) never completes in the test: stubbed, so both versions run on past it instead of stopping at the step limit in different phases of its loop */
  byte bVar1;
  int iVar2;
  uint uVar3;
  dword a0;
  
  x002_cutscene_begin();
  x002_flag_set(0x201);
  iVar2 = x002_flag_test(0x3ed);
  if (iVar2 == 0) {
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 10) {
      f_0605EABC(0x6062170,3);
    }
    else {
      f_0605E7B0(0x6061fa8,3);
      x022_actor_set_pos(0x1f,0x10000000,0x10000000);
      uVar3 = x002_force_nibble_get(0xe4);
      if ((uVar3 & 7) == 0) goto LAB_0605e64e;
    }
  }
  else {
    x022_actor_set_pos(0x3d,0x10000000,0x10000000);
LAB_0605e64e:
    x022_actor_set_pos(0x3e,0x10000000,0x10000000);
  }
  bVar1 = *(byte *)((*(volatile u32 *)0x0602A054) + 0x102);
  if (bVar1 == 2) {
    a0 = 0x6062468;
    (*(volatile u32 *)0x06061EE8) = 0x14;
LAB_0605e694:
    x022_set_talk(a0);
  }
  else {
    if (bVar1 < 3) {
      if (bVar1 == 1) {
        a0 = 0x60622d0;
        (*(volatile u32 *)0x06061EE8) = 0;
        goto LAB_0605e694;
      }
    }
    else if (bVar1 == 3) {
      (*(volatile u32 *)0x06061EE8) = 7;
      a0 = 0x60625f4;
      goto LAB_0605e694;
    }
    (*(volatile u32 *)0x06061EE8) = 7;
  }
  (*(volatile u32 *)0x06062290) = 0x9b5;
  x022_actor_run_script(0x37,0x6061e94);
  x002_cutscene_end();
  return 0;
}

