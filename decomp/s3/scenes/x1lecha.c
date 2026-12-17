/* X1LECHA.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#include "wide_classes.h"   /* the tier tests and CLS_REC (the PC's 16-bit classes; wfix, 2 Dec 2026) */

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_11560 ((s32 (*)())FN1ST(0x06011560))
#define s1st_fade_white ((s32 (*)())FN1ST(0x06014284))
#define x002_scenario ((s32 (*)())0x0602A3E4)
#define x008_texts_free ((s32 (*)())0x06054590)
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0605E078 ((s32 (*)())FN(0x0605E078))
#define f_0605E150 ((s32 (*)())FN(0x0605E150))
#define f_0605F238 ((s32 (*)())FN(0x0605F238))
#define f_06062954 ((s32 (*)())FN(0x06062954))
#define f_060638E0 ((s32 (*)())FN(0x060638E0))
#define f_06063978 ((s32 (*)())FN(0x06063978))
#define f_060639F0 ((s32 (*)())FN(0x060639F0))
#define f_0606461C ((s32 (*)())FN(0x0606461C))
void f_0605E0A4(int param_1,int param_2);
undefined4 f_0605E578(int param_1);
int f_0605F4C4(int param_1,int param_2);
void f_0605FBEC(void);
void f_0605FC98(void);
void f_0605FD44(void);
void f_0605FDEC(void);
void f_0605FE98(void);
void f_0605FF44(void);
void f_0605FFEC(void);
void f_06060098(void);
void f_06060144(void);
void f_060602E8(void);
void f_060603E4(void);
void f_06060468(void);
undefined4 f_06060568(void);
void f_060607F0(void);
void f_06060D90(void);
void f_06061904(void);
void f_06061A9C(void);
undefined4 f_060623C0(int param_1,uint *param_2);
undefined1 f_06062480(void);
void f_060625F4(void);
void f_0606284C(void);
undefined4 f_060628B0(char param_1);
void f_06062AD4(int param_1,int *param_2);
void f_06064180(int param_1,int param_2);

ORIG(0x0605E0A4) void f_0605E0A4(int param_1,int param_2)
{
  if ((*(volatile u32 *)0x060649BC) != 0) {
    x003_window_close_se((*(volatile u32 *)0x060649BC));
    (*(volatile u32 *)0x060649BC) = 0;
  }
  (*(volatile u32 *)0x060649BC) = x003_window_open_se(param_1,param_2,0x54,0x1c,0);
  x003_print_msg(0xa0c,(*(volatile u32 *)0x060649BC),0,-1);
  x003_print_msg(0xa0d,(*(volatile u32 *)0x060649BC),0x48,0xf);
  x003_print_number(*(int *)((*(volatile u32 *)0x0602A054) + 0xc),6,(*(volatile u32 *)0x060649BC),8,0xf);
  return;
}

ORIG(0x0605E578) undefined4 f_0605E578(int param_1)
{
  u32 pipe_frame[44];   /* the stack locals at Ghidra's offsets */
  ushort uVar1;
  ushort uVar2;
  short sVar3;
  bool bVar4;
  int iVar5;
  int iVar6;
  ushort *puVar7;
  short *psVar8;
  int iVar9;
  int a1;
  
  psVar8 = ((short *)((u8 *)pipe_frame + 0x0));
  bVar4 = false;
  (*(code *)0x28c00c)(1);
  (*(code *)0x28c048)(0xa09,0xa09);
  iVar5 = x002_force_list(0,(int)((short *)((u8 *)pipe_frame + 0x0)));
  iVar9 = 0;
  if (0 < iVar5) {
    do {
      iVar6 = x002_get_unit_record((int)*psVar8);
      iVar9 = iVar9 + 1;
      if (*(short *)(iVar6 + 0x36) == 0) {
        bVar4 = true;
        break;
      }
      psVar8 = psVar8 + 1;
    } while (iVar9 < iVar5);
  }
  f_0605E150(1);
  iVar5 = 0;
  do {
    iVar9 = x002_get_unit_record(param_1);
    uVar1 = *(ushort *)(iVar9 + iVar5 * 2 + 0x2c);
    a1 = (int)(short)uVar1;
    iVar6 = (int)(short)(uVar1 & 0x1ff);
    puVar7 = (ushort *)x002_item_data(iVar6);
    uVar2 = *puVar7;
    iVar9 = x002_item_data(iVar6);
    if ((*(byte *)(iVar9 + 3) & 1) != 0) {
      iVar9 = x002_give_item(param_1,a1);
      if (iVar9 == -1) {
        if (!bVar4) {
          x003_msg_window((*(volatile u32 *)0x06065EE4) + 4,0x57,0x14,0x81);
          x003_msg_arg_set(iVar6,2);
          x003_msg_window((*(volatile u32 *)0x06065EE4) + 7,0x57,0x14,0x81);
          iVar9 = x002_get_unit_record(param_1);
          *(undefined2 *)(iVar9 + iVar5 * 2 + 0x2c) = 0;
          x002_depot_add(a1);
          f_0605E078(-(uint)(uVar2 >> 2));
          break;
        }
        x003_msg_window((*(volatile u32 *)0x06065EE4) + 4,0x57,0x14,0x81);
        x003_msg_arg_set(iVar6,2);
        x003_msg_window((*(volatile u32 *)0x06065EE4) + 5,0x57,0x14,0x81);
        while( true ) {
          iVar9 = (*(code *)0x28c018)(1,0,uVar1 & 0x1ff);
          x003_windows_close_all();
          if (iVar9 == -1) {
            (*(code *)0x28c024)(1);
            x003_msg_window((*(volatile u32 *)0x06065EE4) + 6,0x57,0x14,0x81);
            x003_windows_close_all();
            return 0xffffffff;
          }
          sVar3 = ((short *)((u8 *)pipe_frame + 0x0))[iVar9];
          iVar9 = x002_get_unit_record((int)sVar3);
          if (*(short *)(iVar9 + 0x36) == 0) break;
          x008_texts_free();
          s1st_sound_cmd(0x202);
        }
        (*(code *)0x28c024)(1);
        x002_give_item((int)sVar3,a1);
      }
      iVar9 = x002_get_unit_record(param_1);
      *(undefined2 *)(iVar5 * 2 + iVar9 + 0x2c) = 0;
      f_0605E078(-(uint)(uVar2 >> 2));
    }
    iVar5 = iVar5 + 1;
  } while (iVar5 < 2);
  iVar5 = x002_get_unit_record(param_1);
  *(undefined1 *)(iVar5 + 0xa6) = 0;
  x002_unit_recalc(param_1);
  s1st_sound_cmd(0x101);
  f_0605E0A4(0xf0,0x98);
  x003_msg_arg_set(param_1,1);
  s1st_jingle_wait();
  x003_msg_window((*(volatile u32 *)0x06065EE4) + 3,0x57,0x14,0x81);
  return 0;
}

ORIG(0x0605F4C4) int f_0605F4C4(int param_1,int param_2)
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
      x033_apply_pending_exp(param_2 + 1,0x9d5);
      break;
    case 2:
      x033_level_to(param_2 + 7,0x9d5);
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

ORIG(0x0605FBEC) void f_0605FBEC(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x984;
  x022_actors_face_each_other(0,7);
  x022_wait(10);
  x022_say_keep(7,0x80);
  iVar1 = x022_ask_yes_no(0,0);
  if (iVar1 == 0) {
    x022_say(7,0x80);
    x002_scenario(3);
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xd;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x986;
    x022_say(7,0x80);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605FC98) void f_0605FC98(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x989;
  x022_actors_face_each_other(0,0x14);
  x022_wait(10);
  x022_say_keep(0x14,0x80);
  iVar1 = x022_ask_yes_no(0,0);
  if (iVar1 == 0) {
    x022_say(0x14,0x80);
    x002_scenario(2);
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xe;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x98b;
    x022_say(0x14,0x80);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605FD44) void f_0605FD44(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x44,(*(volatile u32 *)0x06065FE8));
  iVar1 = x002_flag_test(0x82f);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9f2;
    x022_say(0x44,0x80);
    x002_flag_set(0x82f);
  }
  x002_flag_set(0x22e);
  iVar1 = f_0605F4C4(0x44,0x9de);
  x002_flag_clear(0x22e);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x983;
    x022_say(0x44,0x80);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605FDEC) void f_0605FDEC(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x993;
  x022_actors_face_each_other(0x14,7);
  x022_wait(10);
  x022_say_keep(7,0x80);
  iVar1 = x022_ask_yes_no(0x14,0);
  if (iVar1 == 0) {
    x022_say(7,0x80);
    x002_scenario(3);
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xd;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x995;
    x022_say(7,0x80);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605FE98) void f_0605FE98(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x98e;
  x022_actors_face_each_other(0x14,0);
  x022_wait(10);
  x022_say_keep(0,0x80);
  iVar1 = x022_ask_yes_no(0x14,0);
  if (iVar1 == 0) {
    x022_say(0,0x80);
    x002_scenario(1);
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xf;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x990;
    x022_say(0,0x80);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605FF44) void f_0605FF44(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x45,(*(volatile u32 *)0x06065FE8));
  iVar1 = x002_flag_test(0x82f);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9f2;
    x022_say(0x45,0x80);
    x002_flag_set(0x82f);
  }
  x002_flag_set(0x22e);
  iVar1 = f_0605F4C4(0x45,0x9f3);
  x002_flag_clear(0x22e);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x999;
    x022_say(0x45,0x80);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605FFEC) void f_0605FFEC(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x99a;
  x022_actors_face_each_other(7,0);
  x022_wait(10);
  x022_say_keep(0,0x80);
  iVar1 = x022_ask_yes_no(7,0);
  if (iVar1 == 0) {
    x022_say(0,0x80);
    x002_scenario(1);
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xf;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x99c;
    x022_say(0,0x80);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x06060098) void f_06060098(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x9a2;
  x022_actors_face_each_other(7,0x14);
  x022_wait(10);
  x022_say_keep(0x14,0x80);
  iVar1 = x022_ask_yes_no(7,0);
  if (iVar1 == 0) {
    x022_say(0x14,0x80);
    x002_scenario(2);
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xe;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9a4;
    x022_say(0x14,0x80);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x06060144) void f_06060144(void)
{
  bool bVar1;
  int iVar2;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actors_face_each_other(0x43,(*(volatile u32 *)0x06065FE8));
  iVar2 = x002_flag_test(0x82f);
  if (iVar2 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9f2;
    x022_say(0x43,0x80);
    x002_flag_set(0x82f);
  }
  x002_flag_set(0x22e);
  iVar2 = f_0605F4C4(0x43,0x9de);
  x002_flag_clear(0x22e);
  bVar1 = false;
  if (iVar2 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9a0;
    x022_actors_face_each_other(0x43,7);
    x022_wait(5);
    x022_say_keep(0x43,0x80);
    iVar2 = x022_ask_yes_no(7,0);
    bVar1 = iVar2 != 0;
    if (bVar1) {
      (*(volatile u32 *)0x06023B04) = 0x9a1;
      x022_say(0x43,0x80);
    }
    bVar1 = !bVar1 && iVar2 == 0;
  }
  if (bVar1) {
    iVar2 = x002_flag_test(0xca4);
    if (iVar2 == 0) {
      x002_prefetch_exit(3);
      f_06060D90();
      x002_flag_set(0xca4);
    }
    else {
      x002_prefetch_exit(3);
      f_06061A9C();
    }
    x002_scenario(1);
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 3;
  }
  x002_cutscene_end();
  return;
}

ORIG(0x060602E8) void f_060602E8(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(1);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x8000;
  f_06063978(0x13d,0x60653b8);
  f_06063978(0x13e,0x6065388);
  f_060639F0(0x13e);
  iVar1 = f_060638E0(0x13e);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = f_060638E0(0x13d);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  x022_wait(10);
  x022_actor_set_speed((*(volatile u32 *)0x06065FE8),0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim((*(volatile u32 *)0x06065FE8),2);
  x022_actor_walk_to((*(volatile u32 *)0x06065FE8),0x4000000,0x2500000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  x002_cutscene_end();
  return;
}

ORIG(0x060603E4) void f_060603E4(void)
{
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x022_actor_turn_toward((*(volatile u32 *)0x06065FE8),0x43);
  if ((*(volatile u32 *)0x06065FE8) == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9d3;
  }
  if ((*(volatile u32 *)0x06065FE8) == 0x14) {
    (*(volatile u32 *)0x06023B04) = 0x9d4;
  }
  if ((*(volatile u32 *)0x06065FE8) == 7) {
    (*(volatile u32 *)0x06023B04) = 0x9d2;
  }
  x022_say(0x43,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x06060468) void f_06060468(void)
{
  int iVar1;
  
  x002_flag_set(0x138);
  x002_cutscene_begin();
  x002_prefetch_exit(5);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x4000;
  f_06063978(0x13f,0x60653b8);
  f_06063978(0x140,0x6065388);
  f_060639F0(0x140);
  iVar1 = f_060638E0(0x13f);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = f_060638E0(0x140);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  x022_wait(10);
  x022_actor_set_speed((*(volatile u32 *)0x06065FE8),0x20000,0x10000);
  s1st_sound_cmd(0x20c);
  x022_actor_set_anim((*(volatile u32 *)0x06065FE8),2);
  x022_actor_walk_to((*(volatile u32 *)0x06065FE8),0x4f00000,0x2e00000);
  x022_wait(10);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 5;
  x002_cutscene_end();
  return;
}

ORIG(0x06060568) undefined4 f_06060568(void)
{
  int iVar1;
  
  x002_flag_clear(0x12f);
  x002_cutscene_begin();
  x002_flag_clear(0x100);
  iVar1 = x002_flag_test(0xca3);
  if (iVar1 == 0) {
    iVar1 = x002_flag_test(0x300);
    if (iVar1 == 0) {
      /* (17 Dec 2026, sycl2) the Synchronology (the owner's SYC8 "A)": the games' own start cards after its chapter 4 are left
       * out too, until its order has chapters after 4): no S3 "Chapter 7" card here (S3 plays in the Synchronology after
       * switch 37) */
      if (!bank_sync_on()) f_0606461C(7,0);
      x002_scenario(1);
      x002_flag_set(0x300);
      *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 0xd;
    }
    else {
      x022_load_char_sprites(0x6065800,0x23e000);
      s1st_load_wait();
      x022_actors_add(0x6065578);
      x022_set_talk(0x60658ec);
      x022_actor_set_pos(0,0x3b00000,0x3f00000);
      x022_actor_turn_to(0,0x1000);
      f_060607F0();
      x002_flag_set(0xca3);
    }
  }
  else {
    if (*(char *)((*(volatile u32 *)0x0602A054) + 0x102) == '\x01') {
      x022_load_char_sprites(0x6065800,0x23e000);
      s1st_load_wait();
      x022_actors_add(0x6065578);
      x022_set_talk(0x60658ec);
    }
    if (*(char *)((*(volatile u32 *)0x0602A054) + 0x102) == '\x02') {
      x022_load_char_sprites(0x6065816,0x23e000);
      s1st_load_wait();
      x022_actors_add(0x6065650);
      x022_set_talk(0x60659f4);
    }
    if (*(char *)((*(volatile u32 *)0x0602A054) + 0x102) == '\x03') {
      x022_load_char_sprites(0x606582c,0x23e000);
      s1st_load_wait();
      x022_actors_add(0x6065728);
      x022_set_talk(0x6065afc);
    }
    iVar1 = x002_flag_test(0x301);
    if (iVar1 == 1) {
      s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
      s1st_fade_wait();
      x022_wait(10);
      (*(volatile u32 *)0x06023B04) = 0x9a8;
      x022_say(0x3d,0x80);
      x002_flag_clear(0x301);
    }
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 10) {
      f_06061904();
      *(undefined2 *)((*(volatile u32 *)0x0602A054) + 0x12) = 1;
    }
  }
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x102) == '\x01') {
    (*(volatile u32 *)0x06065FE8) = 0;
  }
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x102) == '\x02') {
    (*(volatile u32 *)0x06065FE8) = 0x14;
  }
  if (*(char *)((*(volatile u32 *)0x0602A054) + 0x102) == '\x03') {
    (*(volatile u32 *)0x06065FE8) = 7;
  }
  x002_cutscene_end();
  return 0;
}

ORIG(0x060607F0) void f_060607F0(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  (*(volatile u32 *)0x06023B04) = 0x966;
  iVar2 = f_060638E0(0x13e);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = f_060638E0(0x13d);
  *(undefined1 *)(iVar2 + 0x5c) = 0;
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_move(0x4000000,0,0x2f00000,0);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  x022_camera_rotate(0x60000,0,1,0);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  iVar2 = x022_actor_get(7);
  x022_camera_set_speed(0x30000,0x18000);
  x022_camera_rotate(0xfff50000,0,0x5a,0);
  x022_camera_move((int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,
                   (int)(short)((uint)*(undefined4 *)(iVar2 + 0x10) >> 0x10) << 0x10,
                   ((short)((uint)*(undefined4 *)(iVar2 + 0x14) >> 0x10) + 0x30) * 0x10000,1);
  x022_camera_wait();
  x022_wait(0x14);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_boing(0x14,2);
  x022_wait(10);
  x022_say(0x14,0x80);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_set_anim(0,3);
  x022_actor_wait_anim(0);
  x022_wait(10);
  x022_say(0,0x80);
  x022_wait(10);
  x022_actors_face_each_other(7,0x14);
  x022_wait(0x14);
  x022_actor_set_anim(0x14,4);
  x022_actor_set_anim(7,4);
  x022_actor_wait_anim(7);
  x022_wait(0x14);
  x022_actor_turn_to(7,0);
  x022_actor_turn_to(0x14,-0x1000);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(0x14);
  x022_actor_turn_to(0x43,0x4000);
  x022_wait(0x14);
  x022_actor_turn_to(0x43,-0x4000);
  x022_wait(0x14);
  x022_actor_turn_to(0x43,-0x8000);
  x022_wait(0x14);
  x022_say(0x43,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x1f,2);
  x022_wait(10);
  x022_actor_turn_toward(0x1f,0x43);
  x022_wait(10);
  x022_say(0x1f,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x43,0x1f);
  x022_wait(10);
  x022_say(0x43,0x80);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x43,0x3d);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_boing(0x43,2);
  x022_wait(10);
  x022_say(0x43,0x80);
  x022_wait(10);
  x022_actor_boing(0x43,2);
  x022_wait(10);
  x022_say(0x43,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x43,0);
  x022_wait(0x14);
  iVar2 = f_060628B0(1);
  if (iVar2 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x974;
    x022_actor_boing(0,2);
    x022_wait(10);
    x022_say(0,0x80);
    x022_wait(10);
    iVar2 = 3;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x972;
    x022_actor_boing(0,2);
    x022_wait(10);
    x022_say(0,0x80);
    x022_wait(10);
    iVar2 = 4;
  }
  x022_actor_set_anim(0,iVar2);
  x022_actor_wait_anim(0);
  x022_wait(10);
  x022_say(0,0x80);
  x022_wait(10);
  x022_actor_boing(0x43,2);
  x022_wait(0x14);
  x022_actor_turn_toward(0x43,0x14);
  x022_wait(0x14);
  iVar2 = f_060628B0(2);
  if (iVar2 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x978;
    x022_actor_boing(0x14,2);
    x022_wait(10);
    x022_say(0x14,0x80);
    x022_wait(10);
    iVar2 = 3;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x976;
    x022_actor_boing(0x14,2);
    x022_wait(10);
    x022_say(0x14,0x80);
    x022_wait(10);
    iVar2 = 4;
  }
  x022_actor_set_anim(0x14,iVar2);
  x022_actor_wait_anim(0x14);
  x022_wait(10);
  x022_say(0x14,0x80);
  x022_wait(10);
  (*(volatile u32 *)0x06023B04) = 0x97a;
  x022_actor_boing(0x43,2);
  x022_wait(10);
  x022_actor_turn_toward(0x43,7);
  x022_wait(0x14);
  x022_say_keep(0x43,0x80);
  x022_wait(10);
  x022_actor_turn_toward(7,0x43);
  x022_wait(10);
  iVar2 = x022_ask_yes_no(7,0);
  if (iVar2 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x97b;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x97c;
  }
  x022_actor_boing(0x43,2);
  x022_wait(10);
  x022_say(0x43,0x80);
  x022_wait(10);
  (*(volatile u32 *)0x06023B04) = 0x97d;
  x022_actor_turn_to(7,0);
  x022_wait(10);
  x022_actors_face_each_other(0x3d,0x43);
  x022_wait(0x14);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(0x14);
  x022_actors_face_each_other(0x1f,0x43);
  x022_wait(0x14);
  x022_actor_turn_toward(0x1f,0);
  x022_actor_turn_toward(0x43,0);
  x022_wait(10);
  x022_say(0x43,0x80);
  x022_wait(10);
  iVar2 = x022_actor_get(0);
  x022_camera_move((int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,
                   (int)(short)((uint)*(undefined4 *)(iVar2 + 0x10) >> 0x10) << 0x10,
                   (int)(short)((uint)*(undefined4 *)(iVar2 + 0x14) >> 0x10) << 0x10,1);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[10] = 0xb60;
  puVar1[1] = 0xf000;
  x022_camera_wait();
  x022_wait(0x1e);
  x022_actor_boing(0x43,2);
  x022_wait(10);
  x022_say(0x43,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0,0x43);
  x022_wait(10);
  x022_actor_set_anim(0,3);
  x022_actor_wait_anim(0);
  x022_wait(10);
  x022_actor_boing(0x43,2);
  x022_wait(10);
  x022_say(0x43,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_set_anim(0,3);
  x022_actor_wait_anim(0);
  *(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x102) = 1;
  iVar2 = f_060638E0(0x13e);
  *(undefined1 *)(iVar2 + 0x5c) = 3;
  iVar2 = f_060638E0(0x13d);
  *(undefined1 *)(iVar2 + 0x5c) = 3;
  return;
}

ORIG(0x06060D90) void f_06060D90(void)
{
  int iVar1;
  int iVar2;
  
  (*(volatile u32 *)0x06023B04) = 0x9b3;
  iVar1 = x022_camera_obj();
  *(undefined1 *)(iVar1 + 0x5d) = 0;
  x022_camera_set_speed(0x20000,0x10000);
  iVar1 = x022_actor_get(0x3d);
  x022_camera_move((int)(short)((uint)*(undefined4 *)(iVar1 + 0xc) >> 0x10) << 0x10,
                   (int)(short)((uint)*(undefined4 *)(iVar1 + 0x10) >> 0x10) << 0x10,
                   ((short)((uint)*(undefined4 *)(iVar1 + 0x14) >> 0x10) + -0x30) * 0x10000,1);
  x022_camera_yaw_to(0,0x28);
  x022_wait(0x3c);
  x022_camera_rotate(0xa0000,0,100,0);
  x022_wait(0x50);
  x022_actor_set_speed(7,0x40000,0x20000);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x4000000,0x3f00000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  x022_actor_turn_to(7,0);
  x022_actor_turn_to(0x1f,0);
  x022_actor_turn_toward(0,0x3d);
  x022_actor_turn_toward(1,0x3d);
  x022_actor_turn_toward(0x44,0x3d);
  x022_actor_turn_toward(0x14,0x3d);
  x022_actor_turn_toward(0x15,0x3d);
  x022_actor_turn_toward(0x45,0x3d);
  x022_actor_turn_to(0x43,0);
  x022_wait(10);
  x022_actor_boing(0x43,2);
  x022_wait(10);
  x022_say(0x43,0x80);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_actor_boing(0x43,2);
  x022_wait(10);
  x022_say(0x43,0x80);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_set_anim(0,3);
  x022_actor_set_anim(0x14,3);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_boing(0x43,2);
  x022_wait(10);
  x022_say(0x43,0x80);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actors_face_each_other(0,0x14);
  x022_wait(0x14);
  x022_actor_turn_toward(0,0x3d);
  x022_actor_turn_toward(0x14,0x3d);
  x022_wait(10);
  x022_actor_boing(0,2);
  x022_wait(10);
  x022_say(0,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_wait(10);
  x022_say(0x14,0x80);
  x022_wait(10);
  x022_actors_face_each_other(0x1f,7);
  x022_wait(0x14);
  x022_actor_turn_to(0x1f,0);
  x022_actor_turn_to(7,0);
  x022_wait(10);
  x022_actor_boing(7,2);
  x022_actor_boing(0x1f,2);
  x022_wait(10);
  x022_say(0x1f,0x80);
  x022_wait(10);
  x022_actor_boing(0x43,2);
  x022_wait(10);
  x022_say(0x43,0x80);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actors_face_each_other(0x1f,7);
  x022_wait(0x14);
  x022_actor_boing(0x1f,2);
  x022_actor_boing(7,2);
  x022_wait(10);
  x022_actor_turn_to(7,0);
  x022_actor_turn_to(0x1f,0);
  x022_wait(0x14);
  x022_actors_face_each_other(0,0x14);
  x022_wait(0x14);
  x022_actor_set_anim(0,3);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_wait(10);
  x022_say(0x14,0x80);
  x022_wait(10);
  x022_actor_boing(0,2);
  x022_wait(10);
  x022_say(0,0x80);
  x022_wait(10);
  x022_actor_set_anim(0,3);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_wait(10);
  x022_actor_boing(0x43,2);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3d,0);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3d,0x14);
  x022_wait(0x14);
  x022_actor_turn_to(0x3d,-0x8000);
  x022_wait(0x14);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0,0x3d);
  x022_actor_turn_toward(0x14,0x3d);
  x022_wait(10);
  x022_actor_boing(0,2);
  x022_actor_boing(1,2);
  x022_actor_boing(0x44,2);
  x022_actor_boing(0x14,2);
  x022_actor_boing(0x15,2);
  x022_actor_boing(0x45,2);
  x022_actor_boing(7,2);
  x022_actor_boing(0x1f,2);
  x022_actor_boing(0x43,2);
  x022_wait(10);
  x022_actor_boing(0x3d,3);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x3d,0x14);
  x022_wait(10);
  x022_actor_boing(0x14,2);
  x022_wait(10);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_wait(10);
  x022_actor_turn_toward(0x45,0x14);
  x022_actor_turn_toward(0x15,0x14);
  x022_wait(10);
  iVar1 = x022_actor_get(0x14);
  iVar2 = x022_actor_get(0x45);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_walk_to(0x45,(int)(short)((uint)*(undefined4 *)(iVar1 + 0xc) >> 0x10) << 0x10,
                     (int)(short)((uint)*(undefined4 *)(iVar1 + 0x14) >> 0x10) << 0x10);
  iVar2 = x022_actor_get(0x15);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x15,2);
  x022_actor_walk_to(0x15,(int)(short)((uint)*(undefined4 *)(iVar1 + 0xc) >> 0x10) << 0x10,
                     (int)(short)((uint)*(undefined4 *)(iVar1 + 0x14) >> 0x10) << 0x10);
  x022_actor_wait_move(0x15);
  x022_actor_set_anim(0x15,1);
  x022_wait(1);
  iVar1 = x022_actor_get(0x15);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
  x022_actor_set_pos(0x45,0x10000000,0x10000000);
  x022_actor_set_pos(0x15,0x10000000,0x10000000);
  x022_wait(10);
  x022_camera_yaw_to(0x2d0000,0x3c);
  x022_actor_set_speed(0x14,0x20000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x4b00000,0x3f00000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x022_actor_turn_toward(0x3d,0x14);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x4b00000,0x4900000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x022_actor_turn_toward(0x3d,0x14);
  x022_camera_yaw_to(0,0x50);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x4300000,0x4900000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3d,0x14);
  x022_actor_turn_to(0x14,-0x7000);
  x022_wait(0x14);
  x022_say(0x14,0x80);
  x022_wait(10);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_wait(10);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x4000000,0x4f00000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x022_actor_turn_toward(0x3d,0x14);
  x022_actor_boing(0x14,2);
  x022_wait(10);
  f_06063978(0x151,0x60653b8);
  f_06063978(0x150,0x6065388);
  f_060639F0(0x150);
  iVar1 = f_060638E0(0x151);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = f_060638E0(0x150);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x4000000,0x5700000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x022_actor_set_pos(0x14,0x10000000,0x10000000);
  x022_actor_turn_toward(0x3d,0);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_boing(0,2);
  x022_wait(10);
  x022_actor_set_anim(0,3);
  x022_actor_wait_anim(0);
  x022_wait(10);
  x022_actor_boing(1,2);
  x022_actor_boing(0x44,2);
  x022_wait(10);
  x022_actor_turn_toward(1,0);
  x022_actor_turn_toward(0x44,0);
  x022_wait(10);
  iVar1 = x022_actor_get(0);
  iVar2 = x022_actor_get(0x44);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_walk_to(0x44,(int)(short)((uint)*(undefined4 *)(iVar1 + 0xc) >> 0x10) << 0x10,
                     (int)(short)((uint)*(undefined4 *)(iVar1 + 0x14) >> 0x10) << 0x10);
  iVar2 = x022_actor_get(1);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(1,2);
  x022_actor_walk_to(1,(int)(short)((uint)*(undefined4 *)(iVar1 + 0xc) >> 0x10) << 0x10,
                     (int)(short)((uint)*(undefined4 *)(iVar1 + 0x14) >> 0x10) << 0x10);
  x022_actor_wait_move(1);
  x022_actor_set_anim(1,1);
  x022_wait(1);
  iVar1 = x022_actor_get(1);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
  x022_actor_set_pos(0x44,0x10000000,0x10000000);
  x022_actor_set_pos(1,0x10000000,0x10000000);
  x022_wait(10);
  x022_actor_turn_toward(0,7);
  x022_wait(10);
  x022_say(0,0x80);
  x022_wait(10);
  x022_actor_turn_toward(7,0);
  x022_actor_turn_toward(0x1f,0);
  x022_wait(10);
  x022_actor_boing(0x1f,2);
  x022_wait(10);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_wait(10);
  x022_camera_yaw_to(0xffd30000,0x50);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x3500000,0x3f00000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x022_actor_turn_toward(0x3d,0);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x3500000,0x4900000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x022_actor_turn_toward(0x3d,0);
  x022_camera_yaw_to(0,0x50);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x3d00000,0x4900000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x022_actor_turn_toward(0x3d,0);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x4000000,0x4d00000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x022_actor_turn_toward(0x3d,0);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x4000000,0x5700000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x022_actor_set_pos(0,0x10000000,0x10000000);
  x022_actor_turn_toward(0x3d,7);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actors_face_each_other(7,0x1f);
  x022_wait(10);
  x022_actor_boing(0x1f,2);
  x022_wait(10);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_wait(10);
  x022_actor_turn_to(7,0);
  x022_actor_turn_to(0x1f,0);
  x022_wait(10);
  x022_actor_boing(0x43,2);
  x022_wait(10);
  x022_say(0x43,0x80);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_actor_turn_to(7,-0x8000);
  x022_actor_turn_toward(0x1f,7);
  x022_actor_turn_toward(0x43,7);
  x022_wait(10);
  x022_actor_boing(7,2);
  x022_actor_boing(0x1f,2);
  x022_actor_boing(0x43,2);
  x022_wait(10);
  iVar1 = x022_actor_get(7);
  iVar2 = x022_actor_get(0x43);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_walk_to(0x43,(int)(short)((uint)*(undefined4 *)(iVar1 + 0xc) >> 0x10) << 0x10,
                     (int)(short)((uint)*(undefined4 *)(iVar1 + 0x14) >> 0x10) << 0x10);
  iVar2 = x022_actor_get(0x1f);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x1f,2);
  x022_actor_walk_to(0x1f,(int)(short)((uint)*(undefined4 *)(iVar1 + 0xc) >> 0x10) << 0x10,
                     (int)(short)((uint)*(undefined4 *)(iVar1 + 0x14) >> 0x10) << 0x10);
  x022_actor_wait_move(0x1f);
  x022_actor_set_anim(0x1f,1);
  x022_wait(1);
  iVar1 = x022_actor_get(0x1f);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
  x022_actor_set_pos(0x43,0x10000000,0x10000000);
  x022_actor_set_pos(0x1f,0x10000000,0x10000000);
  x022_wait(10);
  x022_actor_turn_to(7,0);
  x022_wait(10);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_wait(10);
  x022_actor_set_speed(7,0x20000,0x10000);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x4b00000,0x3f00000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  x022_actor_turn_toward(0x3d,7);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x4b00000,0x4900000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  x022_actor_turn_toward(0x3d,7);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x4300000,0x4900000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  x022_actor_turn_toward(0x3d,7);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x4000000,0x4d00000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  x022_actor_turn_toward(7,0x3d);
  x022_wait(10);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_wait(10);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x4000000,0x5700000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  iVar1 = x022_actor_get(7);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  x022_say(0x3d,0x80);
  x022_wait(10);
  x002_flag_clear(0x100);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  return;
}

ORIG(0x06061904) void f_06061904(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  (*(volatile u32 *)0x06023B04) = 0x9c9;
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  iVar2 = x022_actor_get(0x3d);
  x022_camera_move((int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,
                   (int)(short)((uint)*(undefined4 *)(iVar2 + 0x10) >> 0x10) << 0x10,
                   ((short)((uint)*(undefined4 *)(iVar2 + 0x14) >> 0x10) + -0x50) * 0x10000,0);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[1] = 0;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(0x1e);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(0x14);
  x022_actor_set_anim(0,3);
  x022_actor_set_anim(0x14,3);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_boing(0x43,3);
  x022_wait(10);
  x022_actor_turn_toward(0x43,0);
  x022_camera_set_speed(0x40000,0x20000);
  iVar2 = x022_actor_get(0);
  x022_camera_move((int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,
                   (int)(short)((uint)*(undefined4 *)(iVar2 + 0x10) >> 0x10) << 0x10,
                   (int)(short)((uint)*(undefined4 *)(iVar2 + 0x14) >> 0x10) << 0x10,1);
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(u16 *volatile *)0x0603CA80)[10] = 0x71c;
  puVar1[1] = 0xf000;
  x022_camera_wait();
  x022_wait(10);
  x022_say(0x43,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0,0x43);
  x022_wait(10);
  return;
}

ORIG(0x06061A9C) void f_06061A9C(void)
{
  int iVar1;
  int iVar2;
  
  (*(volatile u32 *)0x06023B04) = 0x9cc;
  iVar1 = x022_camera_obj();
  *(undefined1 *)(iVar1 + 0x5d) = 0;
  x022_camera_set_speed(0x20000,0x10000);
  iVar1 = x022_actor_get(0x3d);
  x022_camera_move((int)(short)((uint)*(undefined4 *)(iVar1 + 0xc) >> 0x10) << 0x10,
                   (int)(short)((uint)*(undefined4 *)(iVar1 + 0x10) >> 0x10) << 0x10,
                   ((short)((uint)*(undefined4 *)(iVar1 + 0x14) >> 0x10) + -0x30) * 0x10000,1);
  x022_camera_yaw_to(0,0x28);
  x022_wait(0x3c);
  x022_camera_rotate(0xa0000,0,100,0);
  x022_wait(0x50);
  x022_actor_set_speed(7,0x40000,0x20000);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x4000000,0x3f00000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  x022_actor_turn_to(7,0);
  x022_actor_turn_to(0x1f,0);
  x022_actor_turn_toward(0,0x3d);
  x022_actor_turn_toward(1,0x3d);
  x022_actor_turn_toward(0x44,0x3d);
  x022_actor_turn_toward(0x14,0x3d);
  x022_actor_turn_toward(0x15,0x3d);
  x022_actor_turn_toward(0x45,0x3d);
  x022_actor_turn_to(0x43,0);
  x022_wait(0x14);
  x022_actor_boing(0x43,2);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3d,0);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3d,0x14);
  x022_wait(0x14);
  x022_actor_turn_to(0x3d,-0x8000);
  x022_wait(0x14);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0,0x3d);
  x022_actor_turn_toward(0x14,0x3d);
  x022_wait(10);
  x022_actor_boing(0,2);
  x022_actor_boing(1,2);
  x022_actor_boing(0x44,2);
  x022_actor_boing(0x14,2);
  x022_actor_boing(0x15,2);
  x022_actor_boing(0x45,2);
  x022_actor_boing(7,2);
  x022_actor_boing(0x1f,2);
  x022_actor_boing(0x43,2);
  x022_wait(10);
  x022_actor_boing(0x3d,3);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x3d,0x14);
  x022_wait(10);
  x022_actor_boing(0x14,2);
  x022_wait(10);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_wait(10);
  x022_actor_turn_toward(0x45,0x14);
  x022_actor_turn_toward(0x15,0x14);
  x022_wait(10);
  iVar1 = x022_actor_get(0x14);
  iVar2 = x022_actor_get(0x45);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_walk_to(0x45,(int)(short)((uint)*(undefined4 *)(iVar1 + 0xc) >> 0x10) << 0x10,
                     (int)(short)((uint)*(undefined4 *)(iVar1 + 0x14) >> 0x10) << 0x10);
  iVar2 = x022_actor_get(0x15);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x15,2);
  x022_actor_walk_to(0x15,(int)(short)((uint)*(undefined4 *)(iVar1 + 0xc) >> 0x10) << 0x10,
                     (int)(short)((uint)*(undefined4 *)(iVar1 + 0x14) >> 0x10) << 0x10);
  x022_actor_wait_move(0x15);
  x022_actor_set_anim(0x15,1);
  x022_wait(1);
  iVar1 = x022_actor_get(0x15);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
  x022_actor_set_pos(0x45,0x10000000,0x10000000);
  x022_actor_set_pos(0x15,0x10000000,0x10000000);
  x022_wait(10);
  x022_camera_yaw_to(0x2d0000,0x3c);
  x022_actor_set_speed(0x14,0x30000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x4b00000,0x3f00000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x022_actor_turn_toward(0x3d,0x14);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x4b00000,0x4900000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x022_actor_turn_toward(0x3d,0x14);
  x022_camera_yaw_to(0,0x50);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x4300000,0x4900000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x022_actor_turn_toward(0x3d,0x14);
  x022_actor_turn_to(0x14,-0x7000);
  x022_wait(10);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_wait(10);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x4000000,0x4f00000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x022_actor_turn_toward(0x3d,0x14);
  x022_actor_boing(0x14,2);
  x022_wait(10);
  f_06063978(0x151,0x60653b8);
  f_06063978(0x150,0x6065388);
  f_060639F0(0x150);
  iVar1 = f_060638E0(0x151);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = f_060638E0(0x150);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x4000000,0x5700000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x022_actor_set_pos(0x14,0x10000000,0x10000000);
  x022_actor_turn_toward(0x3d,0);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_boing(0,2);
  x022_wait(10);
  x022_actor_set_anim(0,3);
  x022_actor_wait_anim(0);
  x022_wait(10);
  x022_actor_boing(1,2);
  x022_actor_boing(0x44,2);
  x022_wait(10);
  x022_actor_turn_toward(1,0);
  x022_actor_turn_toward(0x44,0);
  x022_wait(10);
  iVar1 = x022_actor_get(0);
  iVar2 = x022_actor_get(0x44);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_walk_to(0x44,(int)(short)((uint)*(undefined4 *)(iVar1 + 0xc) >> 0x10) << 0x10,
                     (int)(short)((uint)*(undefined4 *)(iVar1 + 0x14) >> 0x10) << 0x10);
  iVar2 = x022_actor_get(1);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(1,2);
  x022_actor_walk_to(1,(int)(short)((uint)*(undefined4 *)(iVar1 + 0xc) >> 0x10) << 0x10,
                     (int)(short)((uint)*(undefined4 *)(iVar1 + 0x14) >> 0x10) << 0x10);
  x022_actor_wait_move(1);
  x022_actor_set_anim(1,1);
  x022_wait(1);
  iVar1 = x022_actor_get(1);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
  x022_actor_set_pos(0x44,0x10000000,0x10000000);
  x022_actor_set_pos(1,0x10000000,0x10000000);
  x022_wait(10);
  x022_actor_turn_toward(0,7);
  x022_wait(10);
  x022_actor_turn_toward(7,0);
  x022_actor_turn_toward(0x1f,0);
  x022_wait(10);
  x022_actor_boing(0x1f,2);
  x022_wait(10);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_wait(10);
  x022_camera_yaw_to(0xffd30000,0x50);
  x022_actor_set_speed(0,0x30000,0x10000);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x3500000,0x3f00000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x022_actor_turn_toward(0x3d,0);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x3500000,0x4900000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x022_actor_turn_toward(0x3d,0);
  x022_camera_yaw_to(0,0x50);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x3d00000,0x4900000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x022_actor_turn_toward(0x3d,0);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x4000000,0x4d00000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x022_actor_turn_toward(0x3d,0);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x4000000,0x5700000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x022_actor_set_pos(0,0x10000000,0x10000000);
  x022_actor_turn_toward(0x3d,7);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actors_face_each_other(7,0x1f);
  x022_wait(10);
  x022_actor_boing(0x1f,2);
  x022_wait(10);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_wait(10);
  x022_actor_turn_to(7,0);
  x022_actor_turn_to(0x1f,0);
  x022_wait(10);
  x022_actor_boing(0x43,2);
  x022_wait(10);
  x022_say(0x43,0x80);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_actor_turn_to(7,-0x8000);
  x022_actor_turn_toward(0x1f,7);
  x022_actor_turn_toward(0x43,7);
  x022_wait(10);
  x022_actor_boing(7,2);
  x022_actor_boing(0x1f,2);
  x022_actor_boing(0x43,2);
  x022_wait(10);
  iVar1 = x022_actor_get(7);
  iVar2 = x022_actor_get(0x43);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_walk_to(0x43,(int)(short)((uint)*(undefined4 *)(iVar1 + 0xc) >> 0x10) << 0x10,
                     (int)(short)((uint)*(undefined4 *)(iVar1 + 0x14) >> 0x10) << 0x10);
  iVar2 = x022_actor_get(0x1f);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x1f,2);
  x022_actor_walk_to(0x1f,(int)(short)((uint)*(undefined4 *)(iVar1 + 0xc) >> 0x10) << 0x10,
                     (int)(short)((uint)*(undefined4 *)(iVar1 + 0x14) >> 0x10) << 0x10);
  x022_actor_wait_move(0x1f);
  x022_actor_set_anim(0x1f,1);
  x022_wait(1);
  iVar1 = x022_actor_get(0x1f);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
  x022_actor_set_pos(0x43,0x10000000,0x10000000);
  x022_actor_set_pos(0x1f,0x10000000,0x10000000);
  x022_wait(10);
  x022_actor_turn_to(7,0);
  x022_wait(10);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_wait(10);
  x022_actor_set_speed(7,0x40000,0x20000);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x4b00000,0x3f00000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  x022_actor_turn_toward(0x3d,7);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x4b00000,0x4900000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  x022_actor_turn_toward(0x3d,7);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x4300000,0x4900000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  x022_actor_turn_toward(0x3d,7);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x4000000,0x4d00000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  x022_actor_turn_toward(7,0x3d);
  x022_wait(10);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_wait(10);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x4000000,0x5700000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  iVar1 = x022_actor_get(7);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  x022_say(0x3d,0x80);
  x022_wait(10);
  x002_flag_clear(0x100);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  return;
}

ORIG(0x060623C0) undefined4 f_060623C0(int param_1,uint *param_2)
{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  char *pcVar4;
  char *pcVar5;
  char *pcVar6;
  byte *pbVar7;
  
  iVar1 = x002_get_unit_record(param_1);
  pbVar7 = (byte *)(iVar1 + 0x78);
  *param_2 = (uint)CLS_P78(pbVar7);
  if (CLS_LE71(CLS_P78(pbVar7))) {
    uVar2 = 0xfffffffb;
    if (WIDE_SEL(CLASSES, *pbVar7 < 0x80, 1)) {      /* (always true after the tier test on the Saturn; the PC's wide class can be 0x80 and up) */
      pcVar6 = (char *)0x60648c8;
      iVar3 = x002_flag_test(0x15f);
      if (iVar3 == 0) {
        uVar2 = 0xfffffffd;
      }
      else {
        pcVar5 = &(*(volatile u8 *)0x060648CA);
        pcVar4 = &(*(volatile u8 *)0x060648C9);
        for (; *pcVar6 != -1; pcVar6 = pcVar6 + 4) {
          if ((*pcVar6 == param_1) && ((int)*pcVar4 == (uint)CLS_P78(pbVar7))) {
            if (0x13 < *(byte *)(iVar1 + 0x13)) {
              *param_2 = (int)*pcVar5;
              return 0;
            }
            return 0xfffffffe;
          }
          pcVar5 = pcVar5 + 4;
          pcVar4 = pcVar4 + 4;
        }
        uVar2 = 0xfffffffc;
      }
    }
  }
  else {
    uVar2 = 0xffffffff;
  }
  return uVar2;
}

ORIG(0x06062480) undefined1 f_06062480(void)
{
  u32 pipe_frame[43];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  int iVar2;
  undefined1 uVar3;
  short *psVar4;
  int iVar5;
  int a0;
  int a0_00;
  int a0_01;
  
  psVar4 = ((short *)((u8 *)pipe_frame + 0x0));
  (*(int *)((u8 *)pipe_frame + 0x80)) = x002_force_list(0,(int)((short *)((u8 *)pipe_frame + 0x0)));
  a0_00 = 0;
  a0 = 0;
  a0_01 = 0;
  (*(volatile u32 *)0x060660F4) = 0;
  iVar5 = 0;
  if (0 < (*(int *)((u8 *)pipe_frame + 0x80))) {
    do {
      iVar1 = f_060623C0((int)*psVar4,&(*(undefined4 *)((u8 *)pipe_frame + 0x7C)));
      if (iVar1 == 0) {
        a0 = a0 + 1;
        iVar2 = (*(volatile u32 *)0x060660F4) * 4;
        *(int *)(iVar2 + 0x6066000) = (int)*psVar4;
        (*(volatile u32 *)0x060660F4) = (*(volatile u32 *)0x060660F4) + 1;
        *(undefined4 *)(iVar2 + 0x6065ef0) = (*(undefined4 *)((u8 *)pipe_frame + 0x7C));
      }
      if (iVar1 == -2) {
        a0_00 = a0_00 + 1;
      }
      if (iVar1 == -1) {
        a0_01 = a0_01 + 1;
      }
      iVar5 = iVar5 + 1;
      psVar4 = psVar4 + 1;
    } while (iVar5 < (*(int *)((u8 *)pipe_frame + 0x80)));
  }
  s1st_debug_print(0x6062468,10,10);
  s1st_debug_print_dec(a0_00,10,0xb);
  s1st_debug_print_dec(a0,10,0xc);
  s1st_debug_print_dec(a0_01,10,0xd);
  s1st_debug_print_dec((*(int *)((u8 *)pipe_frame + 0x80)),10,0xe);
  s1st_debug_print_dec((*(volatile u32 *)0x06066000),10,0xf);
  s1st_debug_print_dec((*(volatile u32 *)0x06066004),10,0x10);
  s1st_debug_print_dec((*(volatile u32 *)0x06066008),10,0x11);
  s1st_debug_print_dec((*(volatile u32 *)0x0606600C),10,0x12);
  s1st_debug_print_dec((int)*(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x102),10,0x13);
  s1st_debug_print(0x6062474,10,0x14);
  if ((((a0_00 != 0) || (uVar3 = a0_01 == 0, a0 != 0)) || (!(bool)uVar3)) &&
     (uVar3 = a0_00 == (*(int *)((u8 *)pipe_frame + 0x80)), !(bool)uVar3)) {
    if (a0_01 == (*(int *)((u8 *)pipe_frame + 0x80))) {
      uVar3 = 3;
    }
    else if (a0_00 == 0) {
      uVar3 = 0;
    }
    else {
      uVar3 = 0;
      if (a0 == 0) {
        uVar3 = 2;
      }
    }
  }
  return uVar3;
}

ORIG(0x060625F4) void f_060625F4(void)
{
  char cVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  
  x002_flag_set(0x15f);
  iVar3 = 7;
  iVar2 = f_06062480();
  cVar1 = *(char *)((*(volatile u32 *)0x0602A054) + 0x102);
  if (cVar1 == '\x01') {
    iVar3 = 0;
  }
  if (cVar1 == '\x02') {
    iVar3 = 0x14;
  }
  if (cVar1 == '\x03') {
    iVar3 = 7;
  }
  x002_flag_set(0x137);
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x9a7;
  x022_actors_face_each_other(0x3d,iVar3);
  x022_wait(5);
  x022_say_keep(0x3d,0x80);
  iVar3 = x022_ask_yes_no(iVar3,0);
  if (iVar3 == 0) {
    if (iVar2 == 1) {
      (*(volatile u32 *)0x06023B04) = 0x9af;
    }
    if (iVar2 == 3) {
      (*(volatile u32 *)0x06023B04) = 0x9b0;
    }
    if (iVar2 == 2) {
      (*(volatile u32 *)0x06023B04) = 0x9b1;
    }
    if (iVar2 == 0) {
      s1st_file_load_wait(0x1df,0x6078000);
      iVar3 = 0;
      if (0 < (*(volatile s32 *)0x060660F4)) {
        do {
          piVar4 = (int *)(iVar3 * 4 + 0x6066000);
          if (*piVar4 - 0x2eU < 2) {
            f_0605F238(*piVar4);
          }
          x033_set_class(*piVar4,*(int *)(iVar3 * 4 + 0x6065ef0));
          iVar3 = iVar3 + 1;
        } while (iVar3 < (*(volatile s32 *)0x060660F4));
      }
      s1st_file_load_wait(0x1d3,0x6088000);
      (*(volatile u32 *)0x06023B04) = 0x9b2;
    }
    x022_say(0x3d,0x80);
    x022_wait(0x14);
    if (iVar2 == 0) {
      x022_actor_boing(0x3d,2);
      x022_wait(10);
      s1st_sound_cmd(0x214);
      s1st_sound_cmd(0x106);
      f_06062AD4((*(volatile u32 *)0x060660F4),0x6066000);
      x002_flag_set(0x100);
      s1st_fade_white((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
      s1st_fade_wait();
      f_0606284C();
      iVar2 = x002_flag_test(0x301);
      if (iVar2 == 0) {
        s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
        s1st_fade_wait();
      }
      x022_wait(0x14);
    }
    (*(volatile u32 *)0x06023B04) = 0x9a8;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9a9;
  }
  iVar2 = x002_flag_test(0x301);
  if (iVar2 == 0) {
    x022_say(0x3d,0x80);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0606284C) void f_0606284C(void)
{
  bool bVar1;
  uint uVar2;
  int iVar3;
  
  bVar1 = false;
  iVar3 = 0;
  if (0 < (*(volatile s32 *)0x060660F4)) {
    do {
      uVar2 = *(uint *)(iVar3 * 4 + 0x6066000);
      if ((uVar2 < 2) || (iVar3 = iVar3 + 1, uVar2 - 0x14 < 2)) {
        x002_flag_set(0x301);
        bVar1 = true;
        break;
      }
    } while (iVar3 < (*(volatile s32 *)0x060660F4));
  }
  if (bVar1) {
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
  }
  return;
}

ORIG(0x060628B0) undefined4 f_060628B0(char param_1)
{
  u32 pipe_frame[38];   /* the stack locals at Ghidra's offsets */
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  short *psVar5;
  int iVar6;
  
  psVar5 = ((short *)((u8 *)pipe_frame + 0x0));
  iVar6 = 0;
  if (((byte)(param_1 - 1U) < 2) || (uVar1 = 0xfffffffe, param_1 == '\x03')) {
    *(char *)((*(volatile u32 *)0x0602A054) + 0x102) = param_1;
    iVar2 = x002_force_list(0,(int)((short *)((u8 *)pipe_frame + 0x0)));
    iVar4 = 0;
    if (0 < iVar2) {
      do {
        iVar3 = x002_get_unit_record((int)*psVar5);
        if (((*(byte *)(iVar3 + 0x13) < 0x14) && CLS_LE71(CLS_REC((u8 *)iVar3))) ||
           CLS_LE31(CLS_REC((u8 *)iVar3))) {
          iVar6 = iVar6 + 1;
        }
        iVar4 = iVar4 + 1;
        psVar5 = psVar5 + 1;
      } while (iVar4 < iVar2);
    }
    uVar1 = 0xffffffff;
    if (iVar6 == 0) {
      uVar1 = 0;
    }
  }
  return uVar1;
}

ORIG(0x06062AD4) void f_06062AD4(int param_1,int *param_2)
{
  int iVar1;
  int iVar2;
  
  (*(volatile u32 *)0x06065FE4) = 0;
  iVar2 = 0;
  (*(volatile u8 *)0x06065C04) = 0;
  if (0 < param_1) {
    do {
      iVar2 = iVar2 + 1;
      x003_msg_args_clear();
      x003_msg_arg_set(*param_2,1);
      iVar1 = *param_2;
      param_2 = param_2 + 1;
      iVar1 = x002_get_unit_record(iVar1);
      x003_msg_arg_set((uint)CLS_REC((u8 *)iVar1),3);
      f_06062954(0xa07,param_1);
    } while (iVar2 < param_1);
  }
  do {
    s1st_wait_frames(1);
    s1st_11560();
  } while ((*(volatile u16 *)0x060214AE) == 0);
  if ((*(volatile u32 *)0x06065FE4) != 0) {
    x003_window_close((*(volatile u32 *)0x06065FE4));
    (*(volatile u32 *)0x06065FE4) = 0;
  }
  return;
}

ORIG(0x06064180) void f_06064180(int param_1,int param_2)
{
  bool bVar1;
  int iVar2;
  
  iVar2 = x002_flag_test(0x103);
  if ((iVar2 != 0) && (bVar1 = param_2 < 5, param_2 = 1, bVar1)) {
    param_2 = 0;
  }
  (*(volatile u32 *)0x06023B04) = param_2 + 0xa07;
  x022_say(param_1,0x80);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_0605F034 ((s32 (*)())FN(0x0605F034))
int f_06060290(void);

ORIG(0x06060290) int f_06060290(void)
{
  int iVar1;
  
  x002_flag_clear(0x15f);
  x002_cutscene_begin();
  x022_actors_face_each_other((*(volatile u32 *)0x06065FE8),0x42);
  x022_wait(5);
  f_0605F034(0x42,0xa12);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x003_cursor_free ((s32 (*)())0x06036998)
#define x003_cursor_move ((s32 (*)())0x0603698C)
#define x003_move_rect ((s32 (*)())0x0603686C)
#undef f_06062954
void f_06062954(int param_1,int param_2);

ORIG(0x06062954) void f_06062954(int param_1,int param_2)
{
  int iVar1;
  int iVar2;
  
  if (4 < param_2) {
    param_2 = 4;
  }
  if ((*(volatile u32 *)0x06065FE4) == 0) {
    (*(volatile u32 *)0x06065FE4) = x003_window_open(0xa0,0xac,0xec,param_2 << 4,0);
    if ((*(volatile u32 *)0x06065FE4) == 0) {
      return;
    }
    (*(volatile u8 *)0x06065C04) = '\0';
  }
  x003_text_style_reset();
  iVar1 = (int)(*(volatile u8 *)0x06065C04);
  if (iVar1 == param_2) {
    iVar1 = x003_cursor_new((*(volatile u32 *)0x06065FE4),1,0x4000,0);
    x003_cursor_move(iVar1,0,0x21,6);
    do {
      s1st_wait_frames(1);
      s1st_11560();
    } while ((*(volatile u16 *)0x060214AE) == 0);
    x003_window_remove_rect((*(volatile u32 *)0x06065FE4),0,0,0xfa,0x10);
    s1st_wait_frames(5);
    x003_move_rect((*(volatile u32 *)0x06065FE4),0,0x10,0xfa,param_2 << 4,0,-0x10);
    s1st_wait_frames(2);
    x003_print_msg(param_1,(*(volatile u32 *)0x06065FE4),0,(param_2 + -1) * 0x10);
    x003_cursor_free(iVar1);
  }
  else {
    x003_print_msg(param_1,(*(volatile u32 *)0x06065FE4),0,iVar1 << 4);
    (*(volatile u8 *)0x06065C04) = (*(volatile u8 *)0x06065C04) + '\x01';
  }
  iVar2 = (int)*(char *)(0x6065c0b - ((int)*(char *)((*(volatile u32 *)0x0602A054) + 0xfc) & 3U));
  iVar1 = 0;
  if (0 < iVar2) {
    do {
      s1st_wait_frames(1);
      s1st_11560();
      iVar1 = iVar1 + 1;
      if ((*(volatile u16 *)0x060214AE) != 0) {
        return;
      }
    } while (iVar1 < iVar2);
  }
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x008_item_count ((s32 (*)())0x060545D8)
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define f_06063ED8 ((s32 (*)())FN(0x06063ED8))
#define f_06063F04 ((s32 (*)())FN(0x06063F04))
#define f_06063F40 ((s32 (*)())FN(0x06063F40))
#define f_06063FC0 ((s32 (*)())FN(0x06063FC0))
#define f_060640D8 ((s32 (*)())FN(0x060640D8))
#define f_06064108 ((s32 (*)())FN(0x06064108))
#define f_06064138 ((s32 (*)())FN(0x06064138))
int f_060641CC(int param_1);

ORIG(0x060641CC) int f_060641CC(int param_1)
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
      f_06064108(iVar6);
    }
    iVar6 = iVar6 + 1;
  } while (iVar6 < 0xbc);
  iVar6 = f_06063ED8();
  if (((param_1 == iVar6) && ((*(s16 *volatile *)0x060545E4)[0] == 0)) && (0 < (*(s16 *volatile *)0x060545E4)[3])) {
    iVar6 = (int)(*(s16 *volatile *)0x060545E4)[4];
    if (iVar6 < 0x80) {
      return 0;
    }
    iVar2 = x002_get_unit_record(iVar6);
    if (*(short *)(iVar2 + 0x82) < 1) {
      iVar2 = f_06063F04(*(undefined1 *)(iVar2 + 0x78));
      if (iVar2 == 0) {
        return 0;
      }
      iVar3 = f_06063FC0();
      iVar4 = f_06064138(0);
      if (iVar3 <= iVar4) {
        return 0;
      }
      iVar3 = f_060640D8(iVar6);
      if (iVar3 != -1) {
        x002_cutscene_begin();
        x022_actor_balloon(iVar6,0);
        x022_wait(0xf);
        x022_camera_follow(iVar6,1);
        x022_actor_turn_toward(iVar6,param_1);
        x022_wait(0xf);
        uVar5 = f_06063F40(iVar2);
        f_06064180(iVar6,uVar5);
        x003_msg_arg_set(iVar6,1);
        (*(volatile u32 *)0x06023B04) = 0xa07;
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
          (*(volatile u32 *)0x06023B04) = 0xa07;
          iVar2 = 0x80;
          x022_say(-1,0x80);
          wVar1 = 0x107;
        }
        else {
          x022_camera_follow(param_1,1);
          x022_actor_set_pos(iVar6,0x10000000,0x10000000);
          x003_msg_arg_set(iVar6,1);
          (*(volatile u32 *)0x06023B04) = 0xa08;
          iVar2 = 0x80;
          x022_say(-1,0x80);
          f_06064108(iVar6);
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

ORIG(0x06064598) void sc_card_stile_draw(void)
{
    s1st_05544(0x06065E88, MEM32(0x06023A18) + 0xA0000);
}

ORIG(0x060645C0) void sc_card_end_draw(void)
{
    s1st_05544(0x06065EA8, MEM32(0x06023A18) + 0xA0000);
}
