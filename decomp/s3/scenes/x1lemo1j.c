/* X1LEMO1J.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#include "hq_bestiary.h"     /* OPT_HQ_BESTIARY: the bookcase's back opens the Bestiary */
#if OPT_HQ_BESTIARY
/* the bookcase's talk entry (the first of each talk table) without its facing check: HQ_BOOK_SIDE() sorts it */
DATA_AT(0x060629C6) const u8 hqb_who_060629C4[2] = HQB_WHO_BYTES;
DATA_AT(0x06062A02) const u8 hqb_who_06062A00[2] = HQB_WHO_BYTES;
DATA_AT(0x06062B8E) const u8 hqb_who_06062B8C[2] = HQB_WHO_BYTES;
DATA_AT(0x06062D26) const u8 hqb_who_06062D24[2] = HQB_WHO_BYTES;
#endif

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_load_flush ((s32 (*)())FN1ST(0x06011F7C))
#define f_0605ED8C ((s32 (*)())FN(0x0605ED8C))
undefined4 f_0605E06C(int param_1);
undefined4 f_0605E10C(int param_1);
undefined4 f_0605E130(int param_1);
void f_0605E180(void);
void f_0605E260(void);
void f_0605E2E8(void);
undefined4 f_0605EB10(void);
int f_0605EF34(int param_1,int param_2);
void f_06060A10(int param_1,int param_2);

ORIG(0x0605E06C) undefined4 f_0605E06C(int param_1)
{
  uint uVar1;
  int iVar2;
  int iVar3;
  
  if (-1 < *(int *)(param_1 + 0x10)) {
    uVar1 = s1st_rand16();
    *(uint *)(param_1 + 0x2c) =
         (-10 - (((int)uVar1 >> 4) +
                (((int)uVar1 >> 4) / 10 + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0))
                * -10)) * 0x10000;
    iVar2 = s1st_rand_n(0x120);
    iVar3 = s1st_rand_n(0xa0);
    x005_obj_move_to(param_1,(iVar2 + 0x30) * 0x10000,*(int *)(param_1 + 0x10),
                     (0xd0 - iVar3) * 0x10000);
    s1st_sound_cmd(0x247);
  }
  *(short *)(param_1 + 4) = *(short *)(param_1 + 4) + 2;
  return 1;
}

ORIG(0x0605E10C) undefined4 f_0605E10C(int param_1)
{
  x005_obj_move_to(param_1,(int)*(short *)(param_1 + 0x68) << 0x10,*(int *)(param_1 + 0x10),
                   (int)*(short *)(param_1 + 0x6a) << 0x10);
  return 0;
}

ORIG(0x0605E130) undefined4 f_0605E130(int param_1)
{
  short sVar1;
  word wVar2;
  
  *(int *)(param_1 + 0xc) = (int)*(short *)(param_1 + 0x68) << 0x10;
  *(int *)(param_1 + 0x14) = (int)*(short *)(param_1 + 0x6a) << 0x10;
  *(byte *)(param_1 + 0x62) = *(byte *)(param_1 + 0x62) & 0xfe;
  sVar1 = *(short *)(param_1 + 8);
  wVar2 = 0x8000 - sVar1;
  if (wVar2 != 0) {
    if ((short)0x1000 < (short)wVar2) {
      wVar2 = 0x1000;
    }
    if ((short)wVar2 < (short)0xf000) {
      wVar2 = 0xf000;
    }
    *(short *)(param_1 + 8) = wVar2 + sVar1;
    return 1;
  }
  return 0;
}

ORIG(0x0605E180) void f_0605E180(void)
{
  int iVar1;
  
#if OPT_HQ_BESTIARY
  if (HQ_BOOK_SIDE()) return;    /* the back: the Bestiary; a side: the field menu */
#endif
  x002_cutscene_begin();
  s1st_file_load(0x300,0);
  s1st_file_load(0x1da,0);
  (*(volatile u32 *)0x06023B04) = 0x9db;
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

ORIG(0x0605E260) void f_0605E260(void)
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
  x022_actors_face_each_other(0x3e,a1);
  s1st_sound_cmd(0x243);
  x022_say(0x3e,0x80);
  x022_wait(5);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E2E8) void f_0605E2E8(void)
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
  x022_actors_face_each_other(0xe,a1);
  s1st_sound_cmd(0x24d);
  (*(volatile u32 *)0x06023B04) = 0x977;
  x022_say(0xe,0x80);
  x002_cutscene_end();
  return;
}

ORIG(0x0605EB10) undefined4 f_0605EB10(void)
{
  byte bVar1;
  int iVar2;
  uint uVar3;
  int a0;
  dword a0_00;
  
  (*(volatile u32 *)0x060629C0) = 0;
  x002_cutscene_begin();
  x002_flag_set(0x201);
  iVar2 = x002_flag_test(0x3ed);
  if (iVar2 == 0) {
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 10) {
      x002_flag_set(0x280);
      x002_flag_set(0x281);
      uVar3 = x002_force_nibble_get(0x38);
      if ((uVar3 & 7) != 0) {
        x002_flag_clear(0x280);
        uVar3 = x002_force_nibble_get(0x98);
        if ((uVar3 & 7) != 0) {
          x002_flag_clear(0x281);
        }
      }
      x022_load_char_sprites(0x6062ea4,0x268000);
      s1st_file_load_wait(0x48f,0x240000);
      x005_sprite_register_sheet(0x240000);
      x022_actors_add(0x60628b4);
      iVar2 = x002_flag_test(0xcaf);
      if (iVar2 == 0) {
        x022_actor_set_pos(0x3f,0x10000000,0x10000000);
        x022_actor_set_pos(0x40,0x10000000,0x10000000);
        x022_actor_set_pos(0x41,0x10000000,0x10000000);
        x022_actor_set_pos(0x42,0x10000000,0x10000000);
        x022_actor_set_pos(0x43,0x10000000,0x10000000);
        x022_actor_set_pos(0x44,0x10000000,0x10000000);
        x022_actor_set_pos(0x45,0x10000000,0x10000000);
        x022_actor_set_pos(0x46,0x10000000,0x10000000);
      }
    }
    else {
      f_0605ED8C(0x6062530,1);
      a0 = 1;
LAB_0605ec0e:
      x022_actor_set_pos(a0,0x10000000,0x10000000);
    }
  }
  else {
    iVar2 = x002_flag_test(0x45e);
    a0 = 0x3e;
    if (iVar2 == 1) goto LAB_0605ec0e;
  }
  x022_actor_set_pos(0x3d,0x10000000,0x10000000);
  bVar1 = *(byte *)((*(volatile u32 *)0x0602A054) + 0x102);
  if (bVar1 == 2) {
    a0_00 = 0x6062b8c;
    (*(volatile u32 *)0x06062470) = 0x14;
  }
  else if (bVar1 < 3) {
    if (bVar1 != 1) goto LAB_0605ecc2;
    a0_00 = 0x6062a00;
    (*(volatile u32 *)0x06062470) = 0;
  }
  else {
    if (bVar1 != 3) goto LAB_0605ecc2;
    (*(volatile u32 *)0x06062470) = 7;
    a0_00 = 0x6062d24;
  }
  x022_set_talk(a0_00);
LAB_0605ecc2:
  (*(volatile u32 *)0x060629BC) = 0x9c8;
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605EF34) int f_0605EF34(int param_1,int param_2)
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
      x033_apply_pending_exp(param_2 + 1,0x9bf);
      break;
    case 2:
      x033_level_to(param_2 + 7,0x9bf);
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

ORIG(0x06060A10) void f_06060A10(int param_1,int param_2)
{
  bool bVar1;
  int iVar2;
  
  iVar2 = x002_flag_test(0x103);
  if ((iVar2 != 0) && (bVar1 = param_2 < 5, param_2 = 1, bVar1)) {
    param_2 = 0;
  }
  (*(volatile u32 *)0x06023B04) = param_2 + 0x9fe;
  x022_say(param_1,0x80);
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x022_actor_balloon ((s32 (*)())0x06070474)
void f_0605E35C(void);

ORIG(0x0605E35C) void f_0605E35C(void)
{
  int iVar1;
  dword a1;
  
  a1 = 0;
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x281);
  if (iVar1 != 0) {
    x022_actor_turn_toward(0xe,(int)*(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x100));
    (*(volatile u32 *)0x06023B04) = 0x9be;
    s1st_sound_cmd(0x24d);
    x022_say(0xe,0x80);
    goto LAB_0605ea9e;
  }
  iVar1 = x002_flag_test(0xcaf);
  if (iVar1 == 0) {
    x022_actor_turn_toward(0xe,(int)*(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x100));
    (*(volatile u32 *)0x06023B04) = 0x9a3;
    s1st_sound_cmd(0x24d);
    x022_say(0xe,0x80);
    s1st_sound_cmd(0xf0);
    x022_wait(0x1e);
    x022_actor_set_pos(0x26,0x1900000,0x700000);
    s1st_sound_cmd(0x236);
    x022_wait(0x1e);
    x022_actor_turn_toward((int)*(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x100),0x26);
    x022_actor_turn_toward(0xe,0x26);
    s1st_sound_cmd(0x24d);
    x022_say(0xe,0x80);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x3100;
    s1st_sound_cmd(0x1b);
    x022_actor_turn_toward(0xe,0x26);
    x022_camera_move(0x1100000,-1,0x700000,1);
    *(dword *)((*(volatile u32 *)0x0603CA80) + 4) = 0xfeaaaaab;
    x022_camera_wait();
    x022_actor_set_anim((int)*(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x100),2);
    x022_actor_walk_to((int)*(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x100),0x300000,0x500000);
    x022_actor_wait_move((int)*(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x100));
    x022_actor_set_anim((int)*(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x100),1);
    x022_actor_turn_toward((int)*(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x100),0x26);
    x022_actor_set_anim(0x26,2);
    x022_actor_walk_to(0x26,0x1700000,0x900000);
    x022_actor_wait_move(0x26);
    x022_actor_set_anim(0x26,1);
    x022_actor_set_anim(0x26,2);
    x022_actor_walk_to(0x26,0x1100000,0x700000);
    x022_actor_wait_move(0x26);
    x022_actor_set_anim(0x26,1);
    x022_actor_turn_toward(0x26,0xe);
    s1st_sound_cmd(0x24d);
    x022_say(0x26,0x80);
    *(dword *)((*(volatile u32 *)0x0603CA80) + 4) = 0xfe000000;
    x022_camera_move(0x800000,-1,0x700000,1);
    x022_camera_wait();
    x022_actor_balloon(0xe,0);
    x022_actor_hop(0xe,2);
    x022_wait(0x1e);
    x022_camera_move(0xc00000,-1,0x700000,1);
    x022_camera_wait();
    x022_actor_hop(0xe,2);
    x022_actor_set_anim(0x26,2);
    x022_actor_walk_to(0x26,0xd00000,0x700000);
    x022_actor_set_speed(0xe,0x80000,0x40000);
    x022_actor_set_speed(0x26,0x60000,0x30000);
    x022_actor_set_anim(0xe,2);
    x022_actor_walk_to(0xe,0xb00000,0x700000);
    x022_actor_wait_move(0xe);
    x022_actor_set_anim(0xe,1);
    x022_wait(0x1e);
    x022_actor_balloon(0xe,4);
    x022_actor_hop(0xe,2);
    x022_wait(0x1e);
    x022_actor_balloon(0x26,0xb);
    x022_wait(0x1e);
    x022_actor_set_speed(0xe,0x20000,0x10000);
    x022_actor_set_speed(0x26,0x20000,0x10000);
    x022_actor_set_anim(0x26,2);
    x022_actor_walk_to(0x26,0xca0000,0x700000);
    x022_actor_set_anim(0xe,2);
    x022_actor_walk_to(0xe,0xb40000,0x700000);
    x022_actor_wait_move(0xe);
    x022_actor_set_anim(0xe,1);
    iVar1 = 0;
    do {
      x022_actor_balloon(0xe,4);
      x022_actor_hop(0xe,1);
      x022_wait(0xf);
      x022_actor_balloon(0x26,0xb);
      x022_wait(0x19);
      iVar1 = iVar1 + 1;
    } while (iVar1 < 3);
    x022_wait(0x1e, 0x4);
    iVar1 = x022_actor_get(0xe);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
    iVar1 = x022_actor_get(0x26);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
    x022_actor_set_anim(0x26,2);
    x022_actor_walk_to(0x26,0xd00000,0x700000);
    x022_actor_set_anim(0xe,2);
    x022_actor_walk_to(0xe,0xb00000,0x700000);
    x022_actor_wait_move(0xe);
    x022_actor_set_anim(0xe,1);
    iVar1 = x022_actor_get(0xe);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
    iVar1 = x022_actor_get(0x26);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
    x022_actor_set_speed(0xe,0x40000,0x20000);
    x022_actor_set_speed(0x26,0x40000,0x20000);
    s1st_sound_cmd(0x24d);
    x022_say(0x26,0x80);
    x022_actor_balloon(0xe,7);
    x022_wait(0x1e);
    s1st_sound_cmd(0x24d);
    x022_say(0xe,0x80);
    iVar1 = 0x3f;
    do {
      x022_actor_set_pos(iVar1,0x1900000,0x700000);
      iVar1 = iVar1 + 1;
    } while (0x46 >= iVar1);
    x022_actor_boing(0x26,1);
    x022_actor_wait_script(0x26);
    x022_actor_set_anim(0x26,2);
    x022_actor_walk_to(0x26,0xe80000,0x700000);
    x022_actor_wait_move(0x26);
    x022_actor_set_anim(0x26,1);
    x022_actor_turn_toward(0x26,0x3f);
    iVar1 = 0x3f;
    s1st_sound_cmd(0x24d);
    x022_say(0x26,0x80);
    s1st_sound_cmd(0x14);
    x022_wait(0x14);
    x022_camera_move(0x1700000,-1,0x900000,1);
    *(dword *)((*(volatile u32 *)0x0603CA80) + 4) = 0xfeaaaaab;
    do {
      s1st_sound_cmd(0x24d);
      x022_actor_hop(0xe,1);
      x022_actor_balloon(0xe,0);
      x022_actor_walk_to(iVar1,0x1700000,0x900000);
      x022_actor_wait_move(iVar1);
      x022_actor_walk_to(iVar1,0x1500000,0x900000);
      x022_actor_wait_move(iVar1);
      x022_actor_run_script(iVar1,0x6062758);
      x022_wait(0x14);
      iVar1 = iVar1 + 1;
    } while (iVar1 < 0x47);
    x022_actor_turn_toward(0x26,0xe);
    x022_wait(0x1e);
    *(dword *)((*(volatile u32 *)0x0603CA80) + 4) = 0xfe000000;
    x022_camera_move(0xb00000,-1,0x700000,1);
    x022_camera_wait();
    x022_actor_set_speed(0x26,0x20000,0x10000);
    x022_actor_set_anim(0x26,2);
    x022_actor_walk_to(0x26,0xc80000,0x700000);
    x022_actor_wait_move(0x26);
    x022_actor_set_anim(0x26,1);
    s1st_sound_cmd(0x24d);
    x022_say(0x26,0x80);
    x022_actor_balloon(0x26,4);
    x022_wait(0x1e);
    x022_actor_set_anim(0x26,2);
    x022_actor_walk_to(0x26,0x1700000,0x900000);
    x022_actor_wait_move(0x26);
    x022_actor_set_anim(0x26,1);
    x022_actor_set_anim(0x26,2);
    x022_actor_walk_to(0x26,0x1900000,0x700000);
    x022_actor_balloon(0xe,5);
    x022_wait(0x14);
    x022_say(0xe,0x80);
    x022_say(-1,0x80);
    x022_wait(0x1e);
    x022_say(0x3f,0x80);
    x022_say(0x3e,0x80);
    x022_say(0x45,0x80);
    iVar1 = 0x3f;
    s1st_sound_cmd(0x24d);
    x022_say(0xe,0x80);
    s1st_sound_cmd(0);
    do {
      x022_actor_run_script(iVar1,0x6062788);
      iVar1 = iVar1 + 1;
    } while (iVar1 < 0x47);
    x022_wait(0x28);
    s1st_sound_cmd(0x24d);
    x022_say(0xe,0x80);
    x022_actor_set_anim(0xe,2);
    x022_actor_walk_to(0xe,0x300000,0x700000);
    x022_actor_wait_move(0xe);
    x022_actor_set_anim(0xe,1);
    x002_play_scene_music();
    x022_actor_turn_toward(0xe,0x26);
    x022_actor_set_pos(0x26,0x10000000,0x10000000);
    (*(volatile u32 *)0x060629C0) = 1;
    x002_flag_set(0xcaf);
    goto LAB_0605ea9e;
  }
  (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x060629C0) + 0x9b9;
  if ((*(volatile u32 *)0x060629C0) == 1) {
    a1 = 0x6062758;
    (*(volatile u32 *)0x060629C0) = 2;
  }
  else if ((*(volatile s32 *)0x060629C0) < 2) {
    if ((*(volatile u32 *)0x060629C0) == 0) {
      a1 = 0x6062788;
      (*(volatile u32 *)0x060629C0) = 1;
    }
    else {
LAB_0605e3f4:
      (*(volatile u32 *)0x060629C0) = 0;
      iVar1 = s1st_rand_n(100);
      if (iVar1 < 0x32) {
        (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x06023B04) + 1;
      }
    }
  }
  else {
    if ((*(volatile u32 *)0x060629C0) != 2) goto LAB_0605e3f4;
    a1 = 0x6062848;
    (*(volatile u32 *)0x060629C0) = 3;
  }
  s1st_sound_cmd(0x24d);
  x022_say(0xe,0x80);
  iVar1 = 0x3f;
  if (a1 != 0) {
    do {
      x022_actor_run_script(iVar1,a1);
      iVar1 = iVar1 + 1;
    } while (iVar1 < 0x47);
  }
LAB_0605ea9e:
  x002_cutscene_end();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define x008_item_count ((s32 (*)())0x060545D8)
#define f_06060768 ((s32 (*)())FN(0x06060768))
#define f_06060794 ((s32 (*)())FN(0x06060794))
#define f_060607D0 ((s32 (*)())FN(0x060607D0))
#define f_06060850 ((s32 (*)())FN(0x06060850))
#define f_06060968 ((s32 (*)())FN(0x06060968))
#define f_06060998 ((s32 (*)())FN(0x06060998))
#define f_060609C8 ((s32 (*)())FN(0x060609C8))
int f_06060A5C(int param_1);

ORIG(0x06060A5C) int f_06060A5C(int param_1)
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
      f_06060998(iVar6);
    }
    iVar6 = iVar6 + 1;
  } while (iVar6 < 0xbc);
  iVar6 = f_06060768();
  if (((param_1 == iVar6) && ((*(s16 *volatile *)0x060545E4)[0] == 0)) && (0 < (*(s16 *volatile *)0x060545E4)[3])) {
    iVar6 = (int)(*(s16 *volatile *)0x060545E4)[4];
    if (iVar6 < 0x80) {
      return 0;
    }
    iVar2 = x002_get_unit_record(iVar6);
    if (*(short *)(iVar2 + 0x82) < 1) {
      iVar2 = f_06060794(*(undefined1 *)(iVar2 + 0x78));
      if (iVar2 == 0) {
        return 0;
      }
      iVar3 = f_06060850();
      iVar4 = f_060609C8(0);
      if (iVar3 <= iVar4) {
        return 0;
      }
      iVar3 = f_06060968(iVar6);
      if (iVar3 != -1) {
        x002_cutscene_begin();
        x022_actor_balloon(iVar6,0);
        x022_wait(0xf);
        x022_camera_follow(iVar6,1);
        x022_actor_turn_toward(iVar6,param_1);
        x022_wait(0xf);
        uVar5 = f_060607D0(iVar2);
        f_06060A10(iVar6,uVar5);
        x003_msg_arg_set(iVar6,1);
        (*(volatile u32 *)0x06023B04) = 0x9fd;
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
          (*(volatile u32 *)0x06023B04) = 0x9fd;
          iVar2 = 0x80;
          x022_say(-1,0x80);
          wVar1 = 0x107;
        }
        else {
          x022_camera_follow(param_1,1);
          x022_actor_set_pos(iVar6,0x10000000,0x10000000);
          x003_msg_arg_set(iVar6,1);
          (*(volatile u32 *)0x06023B04) = 0x9fe;
          iVar2 = 0x80;
          x022_say(-1,0x80);
          f_06060998(iVar6);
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

