/* X1STJI.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#include "hq_bestiary.h"     /* OPT_HQ_BESTIARY (Definitive S2: OPT_SCENARIO_BANKS): the bookcase's back opens the Bestiary */
#if OPT_HQ_BESTIARY && OPT_SCENARIO_BANKS
/* the bookcase's talk entries without their facing check: HQ_BOOK_SIDE() sorts it */
DATA_AT(0x060621F2) const u8 hqb_who_060621F0[2] = HQB_WHO_BYTES;
DATA_AT(0x0606237E) const u8 hqb_who_0606237C[2] = HQB_WHO_BYTES;
#endif

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_fade_white ((s32 (*)())FN1ST(0x06014284))
#define s1st_load_flush ((s32 (*)())FN1ST(0x06011F7C))
#define s1st_memset ((s32 (*)())0x06020EB4)
#define x008_field_levelup ((s32 (*)())0x060545E4)
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0605F0A4 ((s32 (*)())FN(0x0605F0A4))
#define f_0605FF0C ((s32 (*)())FN(0x0605FF0C))
#define f_06061390 ((s32 (*)())FN(0x06061390))
#define f_060613B0 ((s32 (*)())FN(0x060613B0))
#define f_060613D0 ((s32 (*)())FN(0x060613D0))
#define f_0606142C ((s32 (*)())FN(0x0606142C))
#define f_060615DC ((s32 (*)())FN(0x060615DC))
#define f_0606160C ((s32 (*)())FN(0x0606160C))
#define f_0606163C ((s32 (*)())FN(0x0606163C))
void f_0605E078(void);
int f_0605E154(void);
int f_0605E1A8(void);
int f_0605E204(void);
undefined4 f_0605E3A0(void);
void f_0605E520(void);
void f_0605E7DC(void);
void f_0605E890(void);
void f_0605EF6C(void);
void f_0605F86C(void);
void f_0605FE6C(void);
int f_06060184(int param_1,int param_2);
int f_06061694(int param_1);
void f_06061924(int param_1);

ORIG(0x0605E078) void f_0605E078(void)
{
  int iVar1;
  
#if OPT_HQ_BESTIARY && OPT_SCENARIO_BANKS
  if (HQ_BOOK_SIDE()) return;    /* the back: the Bestiary; a side: the field menu */
#endif
  x002_cutscene_begin();
  bank_s2_file_load(0x2ea,0);
  bank_s2_file_load(0x176,0);
  (*(volatile u32 *)0x06023B04) = 0xa00;
  x022_say(-1,0x80);
  while ((*(volatile u16 *)0x060214AC) != 0) {
    s1st_wait_frames(1);
  }
  iVar1 = (*(code *)0x606809c)(0);
  x003_windows_close_all();
  if (iVar1 == 0) {
    bank_s2_file_load(0x2ea,0x200000);
    bank_s2_file_load(0x176,0x6078000);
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

ORIG(0x0605E154) int f_0605E154(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actors_face_each_other(0x26,0x14);
  s1st_sound_cmd(0x24d);
  (*(volatile u32 *)0x06023B04) = 0x9de;
  x022_say(0x26,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E1A8) int f_0605E1A8(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actors_face_each_other(0x3d,0x14);
  iVar1 = f_06060184(0x3d,0x9ee);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x060621C8);
    x022_say(0x3d,0x80);
  }
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E204) int f_0605E204(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = s1st_rand_n(3);
  (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x06023B04) + 0x9e0;
  x022_actor_turn_toward(0x3f,0x14);
  s1st_sound_cmd(0x243);
  x022_say(0x3f,0x80);
  x022_wait(5);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E3A0) undefined4 f_0605E3A0(void)
{
  int iVar1;
  
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 3) {
    x002_cutscene_begin();
    f_0605E7DC();
    x022_set_talk(0x60621f0);
    (*(volatile u32 *)0x060621C8) = 0x9cd;
  }
  else {
    if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 4) {
      f_0605EF6C();
      f_0605FE6C();
      x022_set_talk(0x606237c);
      (*(volatile u32 *)0x060621C8) = 0x9b3;
      return 0;
    }
    x002_cutscene_begin();
    bank_s2_file_load_wait(0x47c,0x210000);
    x005_sprite_register_sheet(0x210000);
    x022_cutscene_start(0x6061ec8);
    f_0605FF0C(0x6061f40);
    x022_actor_set_pos(0xe,0x10000000,0x10000000);
    iVar1 = x002_flag_test(0x8f2);
    if ((iVar1 == 1) && (iVar1 = x002_flag_test(0x8f3), iVar1 == 0)) {
      (*(volatile u8 *)0x060B87DB) = 0x41;
      iVar1 = x022_actor_get(0x3f);
      *(dword *)(iVar1 + 0x18) = *(int *)(iVar1 + 0x18) + 0x1e0000;
      iVar1 = x022_actor_get(0x3f);
      *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
      iVar1 = x022_actor_get(0x3f);
      *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
    }
    iVar1 = x002_flag_test(0x3c3);
    if (iVar1 == 0) {
      x022_set_talk(0x60621f0);
      (*(volatile u32 *)0x060621C8) = 0x9cd;
    }
    else {
      x022_set_talk(0x606237c);
      (*(volatile u32 *)0x060621C8) = 0x9b3;
    }
    iVar1 = x002_flag_test(0x8db);
    if (iVar1 == 0) {
      x022_actor_set_pos(0x3e,0x10000000,0x10000000);
    }
  }
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E520) void f_0605E520(void)
{
  u32 pipe_frame[22];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  
  x002_cutscene_begin();
  (*(undefined2 *)((u8 *)pipe_frame + 0x0)) = 0x26;
  (*(undefined2 *)((u8 *)pipe_frame + 0x2)) = 0xffff;
  (*(dword *)((u8 *)pipe_frame + 0x4)) = 0x6062d44;
  (*(dword *)((u8 *)pipe_frame + 0x8)) = 0x3900000;
  (*(undefined4 *)((u8 *)pipe_frame + 0xC)) = 0;
  (*(dword *)((u8 *)pipe_frame + 0x10)) = 0x4100000;
  (*(word *)((u8 *)pipe_frame + 0x14)) = 0x4000;
  (*(undefined1 *)((u8 *)pipe_frame + 0x16)) = 0;
  (*(undefined1 *)((u8 *)pipe_frame + 0x17)) = 0;
  s1st_memset((int)((undefined2 *)((u8 *)pipe_frame + 0x18)),0,0x18);
  ((undefined2 *)((u8 *)pipe_frame + 0x18))[0] = 0xffff;
  x022_camera_follow(0x3f,1);
  x022_camera_yaw_to(0xc80000,0x32);
  x022_camera_wait();
  x022_wait(0x28);
  x022_actor_set_speed(0x14,0x30000,0x10000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x3b00000,0x4100000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x022_wait(10);
  x022_actor_turn_to(0x14,-0x4000);
  x022_wait(10);
  x022_actor_set_pos(0xe,0x3b00000,0x4100000);
  x022_actor_set_speed(0xe,0x20000,0x10000);
  iVar1 = x022_actor_get(0xe);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
  x022_actor_set_anim(0xe,2);
  x022_actor_walk_to(0xe,0x3900000,0x4100000);
  x022_actor_wait_move(0xe);
  x022_actor_set_anim(0xe,1);
  x022_wait(1);
  iVar1 = x022_actor_get(0xe);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
  x022_wait(0x14);
  x022_actor_hop(0x3f,2);
  s1st_sound_cmd(0x22e);
  x022_wait(0x14);
  x022_actor_run_script(0x3f,0x6061dac);
  x022_actor_wait_script(0x3f);
  x022_actor_set_anim(0x3f,1);
  x022_wait(0x1e);
  x022_actor_boing(0x3f,3);
  x022_wait(0x14);
  (*(volatile u32 *)0x06023B04) = 0x9e3;
  x022_say(-1,0x80);
  s1st_sound_cmd(0x24d);
  x022_say(-1,0x80);
  (*(volatile u32 *)0x06023AF4) = 10;
  s1st_fade_white((*(volatile u32 *)0x06023AF0),10);
  s1st_fade_wait();
  s1st_sound_cmd(0x24b);
  x022_actor_set_pos(0xe,0x10000000,0x10000000);
  iVar1 = x022_actor_get(0x3f);
  *(undefined1 *)(iVar1 + 0x5d) = 3;
  x022_actor_set_pos(0x3f,0x3700000,0x4100000);
  s1st_sound_cmd(0x24d);
  x022_actors_add((int)&(*(undefined2 *)((u8 *)pipe_frame + 0x0)));
  s1st_sound_cmd(0x24d);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_actor_hop(0x26,2);
  s1st_sound_cmd(0x25a);
  x022_wait(5);
  x022_actor_hop(0x26,2);
  s1st_sound_cmd(0x22f);
  x022_join_force(0x26,1);
  x002_flag_set(0x8f3);
  x002_flag_set(0x140);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E7DC) void f_0605E7DC(void)
{
  int iVar1;
  
  bank_s2_file_load_wait(0x4e6,0x210000);
  x005_sprite_register_sheet(0x210000);
  x022_load_char_sprites(0x60625e0,0x24c5f0);
  s1st_load_wait();
  x022_actors_add(0x6062508);
  f_0605FF0C(0x6062598);
  iVar1 = x002_flag_test(0x8db);
  if (iVar1 == 0) {
    x022_actor_set_pos(0x25,0x10000000,0x10000000);
    (*(volatile u32 *)0x06063AB8) = 0x24;
  }
  else {
    x022_actor_set_pos(0x24,0x10000000,0x10000000);
    (*(volatile u32 *)0x06063AB8) = 0x25;
  }
  f_0605E890();
  return;
}

ORIG(0x0605E890) void f_0605E890(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_move(0x4d00000,0,0x2b00000,0);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  x022_camera_rotate(0x40000,0xff880000,1,0);
  s1st_sound_cmd(0x17);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(0x1e);
  (*(volatile u32 *)0x06023B04) = 0x966;
  x022_actor_boing(0x17,2);
  x022_wait(0x14);
  x022_actor_turn_toward(0x17,0x14);
  x022_wait(0x14);
  x022_say(0x17,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x16,3);
  x022_wait(10);
  x022_actor_turn_toward(0x16,0x14);
  x022_wait(0x14);
  x022_say(0x16,0x80);
  x022_wait(0x14);
  x022_actor_turn_toward(0x15,0x16);
  x022_wait(0x14);
  x022_actor_set_anim(0x15,4);
  x022_actor_wait_anim(0x15);
  x022_wait(10);
  x022_say(0x15,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x1d,2);
  x022_wait(0x14);
  x022_actor_turn_toward(0x1d,0x14);
  x022_wait(0x14);
  x022_say(0x1d,0x80);
  x022_wait(0x14);
  x022_actor_turn_toward(0x14,0x1d);
  x022_actor_turn_toward(0x17,0x1d);
  x022_actor_turn_toward(0x16,0x1d);
  x022_actor_turn_toward(0x15,0x1d);
  x022_actor_turn_toward(0x3d,0x1d);
  x022_actor_turn_toward((*(volatile u32 *)0x06063AB8),0x1d);
  x022_wait(0x1e);
  x022_actor_turn_toward(0x1d,0x16);
  x022_wait(10);
  x022_actor_turn_toward(0x1d,0x17);
  x022_wait(10);
  x022_actor_turn_toward(0x1d,0x3d);
  x022_wait(10);
  x022_actor_turn_toward(0x1d,0x15);
  x022_wait(10);
  x022_actor_set_anim(0x1d,4);
  x022_actor_wait_anim(0x1d);
  x022_wait(10);
  x022_say(0x1d,0x80);
  x022_wait(10);
  x022_actor_boing(0x14,2);
  x022_wait(0x14);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(0x14);
  x022_actor_set_anim(0x17,4);
  x022_actor_wait_anim(0x17);
  x022_wait(10);
  x022_actor_turn_toward(0x17,0x3d);
  x022_say(0x17,0x80);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3d,0x17);
  x022_actor_turn_toward(0x15,0x17);
  x022_actor_turn_toward(0x14,0x17);
  x022_actor_turn_toward(0x1d,0x17);
  x022_actor_turn_toward((*(volatile u32 *)0x06063AB8),0x17);
  s1st_sound_cmd(0x22f);
  x022_actor_hop(0x16,2);
  x022_wait(10);
  x022_actor_turn_toward(0x16,0x17);
  x022_wait(10);
  x022_actor_boing(0x16,2);
  x022_wait(0x14);
  x022_actor_turn_toward(0x16,0x14);
  x022_wait(10);
  x022_say(0x16,0x80);
  x022_wait(0x14);
  x022_actor_turn_toward(0x15,0x16);
  x022_wait(0x14);
  x022_actor_set_anim(0x15,4);
  x022_actor_wait_anim(0x15);
  x022_wait(10);
  x022_say(0x15,0x80);
  x022_wait(0x14);
  x022_actor_turn_toward(0x16,0x15);
  x022_wait(0x14);
  x022_actor_set_anim(0x16,3);
  x022_actor_wait_anim(0x16);
  x022_wait(0x1e);
  x022_actor_turn_toward(0x1d,0x15);
  x022_wait(0x14);
  x022_actor_set_anim(0x1d,4);
  x022_actor_wait_anim(0x1d);
  x022_wait(10);
  x022_say(0x1d,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x3d,3);
  x022_actor_boing(0x14,3);
  x022_actor_boing(0x15,3);
  x022_actor_boing(0x16,3);
  x022_actor_boing(0x17,3);
  x022_actor_boing((*(volatile u32 *)0x06063AB8),3);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3d,0x1d);
  x022_actor_turn_toward(0x15,0x1d);
  x022_actor_turn_toward(0x14,0x1d);
  x022_actor_turn_toward(0x16,0x1d);
  x022_actor_turn_toward(0x17,0x1d);
  x022_actor_turn_toward((*(volatile u32 *)0x06063AB8),0x1d);
  x022_wait(0x14);
  x022_actor_balloon(0x3d,8);
  x022_wait(0x1e);
  x022_actor_turn_toward((*(volatile u32 *)0x06063AB8),0x15);
  x022_wait(0x14);
  x022_say((*(volatile u32 *)0x06063AB8),0x80);
  x022_wait(0x14);
  x022_actor_set_anim(0x1d,3);
  x022_actor_wait_anim(0x1d);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_actor_boing(0x14,2);
  x022_actor_boing(0x15,2);
  x022_actor_boing(0x16,2);
  x022_actor_boing(0x17,2);
  x022_actor_boing((*(volatile u32 *)0x06063AB8),2);
  x022_wait(0x14);
  x022_actor_turn_toward(0x17,0x1d);
  x022_wait(0x14);
  x022_say(0x17,0x80);
  x022_wait(0x14);
  x022_actor_set_anim(0x16,3);
  x022_actor_wait_anim(0x16);
  x022_wait(10);
  x022_say(0x16,0x80);
  x022_wait(0x14);
  x022_actor_set_anim(0x1d,3);
  x022_actor_wait_anim(0x1d);
  x022_wait(10);
  x022_say(0x1d,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x14,2);
  x022_wait(0x14);
  x022_actor_turn_toward(0x15,0x14);
  x022_wait(10);
  x022_actor_turn_toward(0x14,0x15);
  x022_wait(10);
  x022_say_keep(0x15,0x80);
  iVar2 = x022_ask_yes_no(0x14,0);
  if (iVar2 == 0) {
    iVar2 = 3;
    (*(volatile u32 *)0x06023B04) = 0x975;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x978;
    iVar2 = 4;
  }
  x022_actor_set_anim(0x15,iVar2);
  x022_actor_wait_anim(0x15);
  x022_wait(10);
  x022_say(0x15,0x80);
  x022_wait(0x14);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_wait(10);
  x022_actor_turn_toward(0x3d,0x15);
  x022_wait(0x14);
  x022_say(0x3d,0x80);
  x022_wait(0x14);
  x022_actor_turn_toward(0x14,0x3d);
  x022_actor_turn_toward(0x17,0x3d);
  x022_actor_turn_toward(0x16,0x3d);
  x022_actor_turn_toward(0x15,0x3d);
  x022_actor_turn_toward(0x1d,0x3d);
  x022_actor_turn_toward((*(volatile u32 *)0x06063AB8),0x3d);
  x022_actor_boing(0x14,2);
  x022_actor_boing(0x15,2);
  x022_actor_boing(0x16,2);
  x022_actor_boing(0x17,2);
  x022_actor_boing(0x1d,2);
  x022_actor_boing((*(volatile u32 *)0x06063AB8),2);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3d,0x14);
  x022_wait(0x14);
  x022_say(0x3d,0x80);
  x022_wait(0x14);
  (*(volatile u32 *)0x06023B04) = 0x97b;
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x15,3);
  x022_wait(0x14);
  x022_actor_turn_toward(0x15,0x3d);
  x022_wait(10);
  x022_say(0x15,0x80);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3d,0x15);
  x022_wait(0x14);
  x022_actor_set_anim(0x3d,3);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x15,3);
  x022_wait(0x14);
  x022_actor_turn_toward(0x15,0x14);
  x022_wait(10);
  x022_say_keep(0x15,0x80);
  iVar2 = x022_ask_yes_no(0x14,0);
  if (iVar2 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x97f;
    x022_actor_turn_toward(0x3d,0x14);
    x022_wait(0x14);
    iVar2 = 3;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x980;
    x022_actor_turn_toward(0x3d,0x14);
    x022_wait(0x14);
    iVar2 = 4;
  }
  x022_actor_set_anim(0x3d,iVar2);
  x022_actor_wait_anim(0x3d);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(0x14);
  (*(volatile u32 *)0x06023B04) = 0x981;
  x022_actor_boing(0x14,2);
  x022_wait(0x14);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_wait(10);
  x022_actor_turn_toward(0x16,0x14);
  x022_actor_turn_toward(0x17,0x14);
  x022_actor_turn_toward((*(volatile u32 *)0x06063AB8),0x14);
  x022_actor_turn_toward(0x1d,0x14);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3d,0x15);
  x022_actor_turn_toward(0x15,0x3d);
  x022_wait(0x14);
  x022_actor_set_anim(0x15,3);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_wait(10);
  x022_actor_turn_toward(0x15,0x14);
  x022_actor_turn_toward(0x3d,0x14);
  x022_wait(0x14);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_camera_set_speed(0x20000,0x10000);
  x022_camera_rotate(0xfffc0000,0,0x1e,0);
  x022_camera_follow(0x14,1);
  x022_camera_wait();
  x022_wait(0x1e);
  return;
}

ORIG(0x0605EF6C) void f_0605EF6C(void)
{
  undefined2 *puVar1;
  
  x002_cutscene_begin();
  bank_s2_file_load_wait(0x4e6,0x210000);
  x005_sprite_register_sheet(0x210000);
  x022_load_char_sprites(0x60626fc,0x24c5f0);
  x022_actor_set_pos(0x14,0x4d00000,0x2b00000);
  x022_actor_turn_to(0x14,0);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x7000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  x022_camera_move(0x4ba0000,-1,0x2dc0000,0);
  s1st_load_wait();
  x022_actors_add(0x60625f4);
  f_0605FF0C(0x60626b4);
  s1st_sound_cmd(0x26);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(0x3c);
  f_0605F0A4();
  f_0605F86C();
  x002_flag_set(0x950);
  x002_cutscene_end();
  return;
}

ORIG(0x0605F86C) void f_0605F86C(void)
{
  uint uVar1;
  int iVar2;
  
  x022_say(0x3e,0x80);
  x022_actor_balloon(0x3d,0);
  x022_actor_balloon(0x14,0);
  x022_actor_balloon(0x15,0);
  x022_actor_balloon(0x16,0);
  x022_actor_balloon(0x17,0);
  x022_actor_balloon(0x1d,0);
  uVar1 = x002_force_nibble_get(0x90);
  if ((uVar1 & 7) == 0) {
    iVar2 = 0x25;
  }
  else {
    iVar2 = 0x24;
  }
  x022_actor_balloon(iVar2,0);
  x022_actor_run_script_tgt(0x3d,0x1003e,0x606304c);
  x022_actor_run_script_tgt(0x14,0x1003e,0x606304c);
  x022_actor_run_script_tgt(0x15,0x1003e,0x606304c);
  x022_actor_run_script_tgt(0x16,0x1003e,0x606304c);
  x022_actor_run_script_tgt(0x17,0x1003e,0x606304c);
  x022_actor_run_script_tgt(0x1d,0x1003e,0x606304c);
  uVar1 = x002_force_nibble_get(0x90);
  if ((uVar1 & 7) == 0) {
    iVar2 = 0x25;
  }
  else {
    iVar2 = 0x24;
  }
  x022_actor_run_script_tgt(iVar2,0x1003e,0x606304c);
  x022_wait(0x14);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x1000;
  x022_camera_move(0x4d20000,-1,0x3070000,1);
  x022_camera_wait();
  x022_wait(0x1e);
  x022_actor_set_speed(0x3e,0x30000,0x10000);
  x022_actor_set_speed(0x3f,0x30000,0x10000);
  x022_actor_run_script(0x3f,0x6062710);
  x022_wait(10);
  x022_actor_run_script(0x3e,0x6062710);
  x022_actor_wait_script(0x3e);
  x022_wait(0x1e);
  x022_actor_run_script(0x3d,0x6062d40);
  x022_actor_run_script(0x14,0x6062d40);
  x022_actor_run_script(0x15,0x6062d40);
  x022_actor_run_script(0x16,0x6062d40);
  x022_actor_run_script(0x17,0x6062d40);
  x022_actor_run_script(0x1d,0x6062d40);
  uVar1 = x002_force_nibble_get(0x90);
  if ((uVar1 & 7) == 0) {
    iVar2 = 0x25;
  }
  else {
    iVar2 = 0x24;
  }
  x022_actor_run_script(iVar2,0x6062d40);
  x022_say(0x14,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x3f,3);
  x022_actor_wait_anim(0x3f);
  x022_wait(10);
  x022_say(0x3f,0x80);
  x022_actor_balloon(0x16,8);
  x022_actor_balloon(0x17,8);
  x022_wait(0x28);
  x022_actor_set_anim(0x3e,4);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_boing(0x3d,2);
  x022_actor_wait_script(0x3d);
  x022_wait(10);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_set_anim(0x3e,4);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_actor_set_anim(0x3f,4);
  x022_actor_wait_anim(0x3f);
  x022_say(0x3f,0x80);
  x022_wait(0xf);
  x022_actors_face_each_other(0x14,0x3d);
  x022_wait(0xf);
  x022_actor_turn_toward(0x14,0x3e);
  x022_actor_turn_toward(0x3d,0x3e);
  x022_wait(0xf);
  x022_actor_turn_toward(0x3e,0x3d);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_wait(5);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_wait(10);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_wait(10);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_actors_face_each_other(0x15,0x3d);
  x022_wait(0x14);
  x022_actor_turn_toward(0x15,0x3e);
  x022_actor_turn_toward(0x3d,0x3e);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actors_face_each_other(0x3e,0x3f);
  x022_wait(10);
  x022_actor_turn_toward(0x3e,0x3d);
  x022_actor_turn_toward(0x3f,0x3d);
  x022_actor_set_anim(0x3f,3);
  x022_actor_wait_anim(0x3f);
  x022_say(0x3f,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x3e,4);
  x022_actor_wait_anim(0x3e);
  x022_say_keep(0x3e,0x80);
  x022_wait(5);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_say(0x3e,0x80);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3e,0x3f);
  x022_actor_set_anim(0x3e,3);
  x022_actor_wait_anim(0x3e);
  x022_actor_turn_to(0x3e,0);
  x022_actor_turn_to(0x3f,0);
  x022_actor_run_script_tgt(0x3d,0x1003e,0x606304c);
  x022_actor_run_script_tgt(0x14,0x1003e,0x606304c);
  x022_actor_run_script_tgt(0x15,0x1003e,0x606304c);
  x022_actor_run_script_tgt(0x16,0x1003e,0x606304c);
  x022_actor_run_script_tgt(0x17,0x1003e,0x606304c);
  x022_actor_run_script_tgt(0x1d,0x1003e,0x606304c);
  uVar1 = x002_force_nibble_get(0x90);
  if ((uVar1 & 7) == 0) {
    iVar2 = 0x25;
  }
  else {
    iVar2 = 0x24;
  }
  x022_actor_run_script_tgt(iVar2,0x1003e,0x606304c);
  x022_actor_run_script(0x3e,0x6062738);
  x022_actor_run_script(0x3f,0x6062768);
  x022_actor_wait_script(0x3f);
  x022_actor_set_anim(0x3e,5);
  x022_wait(0x28);
  x022_say(0x3e,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x3e,6);
  x022_wait(0x1e);
  x022_actor_run_script(0x3f,0x60627d0);
  x022_actor_run_script(0x3e,0x6062790);
  x022_actor_wait_script(0x3e);
  x022_wait(0x28);
  x022_actor_run_script(0x3d,0x6062d40);
  x022_actor_run_script(0x14,0x6062d40);
  x022_actor_run_script(0x15,0x6062d40);
  x022_actor_run_script(0x16,0x6062d40);
  x022_actor_run_script(0x17,0x6062d40);
  x022_actor_run_script(0x1d,0x6062d40);
  uVar1 = x002_force_nibble_get(0x90);
  if ((uVar1 & 7) == 0) {
    iVar2 = 0x25;
  }
  else {
    iVar2 = 0x24;
  }
  x022_actor_run_script(iVar2,0x6062d40);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x7000;
  x022_camera_move(0x4ba0000,-1,0x2dc0000,1);
  x022_camera_wait();
  x022_wait(0x3c);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_actor_turn_toward(0x3d,0x14);
  x022_say(0x3d,0x80);
  x022_actor_balloon(0x1d,0);
  x022_wait(0x14);
  x022_actor_boing(0x1d,1);
  x022_actor_wait_script(0x1d);
  x022_actor_turn_toward(0x1d,0x14);
  x022_say(0x1d,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x16,3);
  x022_actor_wait_anim(0x16);
  x022_actor_turn_toward(0x16,0x1d);
  x022_say(0x16,0x80);
  x022_wait(10);
  x022_actors_face_each_other(0x14,0x15);
  x022_wait(0x14);
  x022_actor_set_anim(0x15,3);
  x022_actor_wait_anim(0x15);
  x022_actor_turn_toward(0x14,0x1d);
  x022_actor_turn_toward(0x15,0x1d);
  x022_say(0x15,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x1d,3);
  x022_actor_wait_anim(0x1d);
  x022_say(0x1d,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x3d,0x14);
  x022_wait(10);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_actor_turn_toward(0x15,0x14);
  x022_actor_turn_toward(0x16,0x14);
  x022_actor_turn_toward(0x17,0x14);
  x022_actor_turn_toward(0x1d,0x14);
  uVar1 = x002_force_nibble_get(0x90);
  if ((uVar1 & 7) == 0) {
    iVar2 = 0x25;
  }
  else {
    iVar2 = 0x24;
  }
  x022_actor_turn_toward(iVar2,0x14);
  x022_wait(10);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_wait(10);
  return;
}

ORIG(0x0605FE6C) void f_0605FE6C(void)
{
  u32 pipe_frame[37];   /* the stack locals at Ghidra's offsets */
  uint uVar1;
  int iVar2;
  int iVar3;
  short *psVar4;
  
  psVar4 = ((short *)((u8 *)pipe_frame + 0x0));
  uVar1 = x002_force_nibble_get(0x74);
  if ((uVar1 & 8) == 0) {
    x002_force_party_resize(0xc);
    x002_force_bench(0x1d);
    iVar2 = bank_s2_force_list(2,((short *)((u8 *)pipe_frame + 0x0)));
    iVar3 = 0;
    if (0 < iVar2) {
      do {
        if (*psVar4 != 0x1d) {
          x002_force_unbench((int)*psVar4);
        }
        iVar3 = iVar3 + 1;
        psVar4 = psVar4 + 1;
      } while (iVar3 < iVar2);
    }
    x002_force_party_resize(0xc);
  }
  return;
}

ORIG(0x06060184) int f_06060184(int param_1,int param_2)
{
  int iVar1;
  
  x022_portrait_open(param_1,0x2c,0x34,0x80);
  bank_s2_file_load_wait(0x177,0x6078000);
  iVar1 = 0x5a;
  x003_msg_window(param_2,0x5a,0x14,0x81);
  s1st_load_wait();
  do {
    iVar1 = x033_set_class(0,iVar1);
    x003_windows_close_all();
    switch(iVar1) {
    case 1:
      x033_apply_pending_exp(param_2 + 1, 0x9e5);
      break;
    case 2:
      x033_level_to(param_2 + 6,0x9e5);
      break;
    case 3:
      x002_force_party_resize(0xc);
      iVar1 = bank_s2_force_list(2,0);
      if (iVar1 == 0) {
        x003_msg_window(param_2 + 0x11,0x5a,0x14,0x81);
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

ORIG(0x06061694) int f_06061694(int param_1)
{
  word wVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int a0;
  
  if (((param_1 == 0x27) && (*(*(s16 *volatile *)0x060545F0) == 0)) && (0 < (*(s16 *volatile *)0x060545F0)[3])) {
    a0 = (int)(*(s16 *volatile *)0x060545F0)[4];
    if (a0 < 0x80) {
      return 0;
    }
    iVar2 = x002_get_unit_record(a0);
    if (*(short *)(iVar2 + 0x82) < 1) {
      iVar2 = f_06061390((u8)(*(undefined1 *)(iVar2 + 0x78)));
      if (iVar2 == 0) {
        return 0;
      }
      iVar3 = f_0606142C();
      iVar4 = f_0606163C(0);
      if (iVar3 <= iVar4) {
        return 0;
      }
      iVar3 = f_060615DC(a0);
      if (iVar3 != -1) {
        x002_cutscene_begin();
        x022_actor_balloon(a0,0);
        x022_wait(0xf);
        x022_camera_follow(a0,1);
        x022_actor_turn_toward(a0,0x27);
        x022_wait(0xf);
        iVar2 = f_060613B0(iVar2);
        iVar3 = s1st_rand_n(2);
        (*(volatile u32 *)0x06023B04) = iVar2 * 2 + iVar3 + 0xa03;
        x022_say(a0,0x80);
        x003_msg_arg_set(a0,1);
        (*(volatile u32 *)0x06023B04) = 0xa02;
        x022_say(-1,0x80);
        while ((*(volatile u16 *)0x060214AC) != 0) {
          s1st_wait_frames(1);
        }
        iVar2 = (*(code *)0x606809c)(0);
        x003_windows_close_all();
        if (iVar2 == 0) {
          iVar2 = x022_actor_get(0x27, 0x1);
          x022_actor_walk_to(a0,*(int *)(iVar2 + 0xc),*(int *)(iVar2 + 0x14));
          x022_actor_wait_move(a0);
          x022_camera_follow(0x27,1);
          x022_actor_set_pos(a0,0x10000000,0x10000000);
          x003_msg_arg_set(0x27,1);
          x003_msg_arg_set(a0,1);
          (*(volatile u32 *)0x06023B04) = 0xa02;
          x022_say(-1,0x80);
          wVar1 = 0x107;
        }
        else {
          x022_camera_follow(0x27,1);
          x022_actor_set_pos(a0,0x10000000,0x10000000);
          x003_msg_arg_set(a0,1);
          (*(volatile u32 *)0x06023B04) = 0xa03;
          x022_say(-1,0x80);
          f_0606160C(a0);
          wVar1 = 0x103;
        }
        s1st_sound_cmd((int)(short)wVar1);
        s1st_jingle_wait();
        s1st_wait_frames(2);
        x003_windows_close_all();
        x008_field_levelup(a0);
        iVar2 = x002_get_unit_record(a0);
        *(undefined1 *)(iVar2 + 0x99) = 0;
        iVar2 = x002_get_unit_record(a0);
        *(undefined1 *)(iVar2 + 0x98) = 0;
        x002_cutscene_end();
        return a0;
      }
    }
  }
  return 0;
}

ORIG(0x06061924) void f_06061924(int param_1)
{
  int iVar1;
  int iVar2;
  
  iVar1 = f_060613D0();
  iVar2 = s1st_rand_n(2);
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actors_face_each_other(param_1,(u8)((int)*(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x100)));
  (*(volatile u32 *)0x06023B04) = iVar1 * 2 + iVar2 + 0xa03;
  x022_say(param_1,0x80);
  x002_cutscene_end();
  return;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#undef f_0605F0A4
void f_0605E27C(void);
int f_0605E320(void);
void f_0605F0A4(void);

ORIG(0x0605E27C) void f_0605E27C(void)
{
  /* funcdiff: --stub 06070204=0,060700E4=0,0602A330=0,0602A33C=0 --nargs 06070204=2,060700E4=2,0602A330=0,0602A33C=0 */
  /* cutscene: waits never finish in the grid; stubbed, every call's arguments are compared in order */
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  s1st_debug_print(0x605e26c,0,0x11);
  iVar1 = f_0606163C(0);
  s1st_debug_print_dec(iVar1,0,0x12);
  x022_actors_face_each_other(0x14,0x16);
  iVar1 = x002_flag_test(0x942);
  if ((iVar1 == 1) && (iVar1 = f_0606163C(0), 0 < iVar1)) {
    (*(volatile u32 *)0x06023B04) = 0x9cc;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9b5;
  }
  x022_say(0x16,0x80);
  x002_cutscene_end();
  asm volatile("");
}

ORIG(0x0605E320) int f_0605E320(void)
{
  /* funcdiff: --stub 06070204=0,060700E4=0,0602A330=0,0602A33C=0 --nargs 06070204=2,060700E4=2,0602A330=0,0602A33C=0 */
  /* cutscene: waits never finish in the grid; stubbed, every call's arguments are compared in order */
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actors_face_each_other(0x14,0x17);
  iVar1 = x002_flag_test(0x942);
  if ((iVar1 == 1) && (iVar1 = f_0606163C(0), 0 < iVar1)) {
    (*(volatile u32 *)0x06023B04) = 0x9cb;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9b6;
  }
  x022_say(0x17,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605F0A4) void f_0605F0A4(void)
{
  /* funcdiff: --stub 0602A0FC=1/0/1/0/1/0/1/0/1/0/1/0,06070474=0,060701E0=0,06070168=0,060703E4=0,060701B0=0,06070210=0,060701F8=0,060701BC=0,06070180=0,06070204=0,0607045C=0,060700C0=0,060700E4=0,060700D8=0,06070000=0,06036914=0 --nargs 0602A0FC=1,06070474=2,060701E0=2,06070168=2,060703E4=3,060701B0=2,06070210=2,060701F8=2,060701BC=1,06070180=1,06070204=2,0607045C=2,060700C0=1,060700E4=2,060700D8=2,06070000=1,06036914=2 */
  /* cutscene: waits never finish in the grid; stubbed, every call's arguments are compared in order; the force nibble answers 0 and 1 in turn, so both ways of each branch run */
  uint uVar1;
  int iVar2;
  
  x022_portrait_preload(0x3d);
  x022_actor_turn_to(0x3d,-0x2000);
  x022_wait(10);
  x022_actor_turn_to(0x3d,-0x6000);
  x022_wait(0x14);
  x022_actor_turn_to(0x3d,-0x2000);
  x022_wait(0x14);
  x022_actor_turn_to(0x3d,-0x4000);
  x022_actor_turn_to(0x16,0);
  x022_wait(10);
  x022_actor_turn_to(0x17,0x4000);
  x022_wait(0x14);
  x022_actor_turn_to(0x16,-0x8000);
  x022_actor_turn_to(0x17,-0x4000);
  x022_actors_face_each_other(0x14,0x15);
  x022_wait(0xf);
  (*(volatile u32 *)0x06023B04) = 0x982;
  x022_say(0x3d,0x80);
  x022_actor_turn_toward(0x14,0x3d);
  x022_actor_turn_toward(0x15,0x3d);
  x022_actor_turn_toward(0x16,0x3d);
  x022_actor_turn_toward(0x17,0x3d);
  x022_actor_turn_toward(0x1d,0x3d);
  uVar1 = x002_force_nibble_get(0x90);
  if ((uVar1 & 7) == 0) {
    iVar2 = 0x25;
  }
  else {
    iVar2 = 0x24;
  }
  x022_actor_turn_toward(iVar2,0x3d);
  x022_wait(0xf);
  x022_actor_boing(0x17,2);
  x022_actor_wait_script(0x17);
  x022_say(0x17,0x80);
  x022_wait(10);
  x022_actors_face_each_other(0x17,0x16);
  x022_wait(0x14);
  x022_actor_turn_toward(0x17,0x3d);
  x022_actor_turn_toward(0x16,0x3d);
  x022_wait(10);
  x022_actor_balloon(0x3d,8);
  x022_wait(0x14);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3d,0x14);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_actor_turn_toward(0x3d,0x15);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x15,3);
  x022_actor_wait_anim(0x15);
  x022_say(0x15,0x80);
  x022_portrait_preload(0x3d);
  x022_wait(10);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_boing(0x1d,1);
  x022_actor_wait_script(0x1d);
  x022_actor_balloon(0x1d,0);
  x022_wait(0x14);
  x022_say(0x1d,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_actor_turn_toward(0x3d,0x1d);
  x022_say(0x3d,0x80);
  x022_wait(5);
  x022_actor_boing(0x16,2);
  x022_actor_wait_script(0x16);
  x022_wait(10);
  x022_actor_set_anim(0x16,4);
  x022_actor_wait_anim(0x16);
  x022_say(0x16,0x80);
  x022_wait(5);
  x022_actor_turn_toward(0x3d,0x16);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actors_face_each_other(0x14,0x15);
  x022_wait(0x14);
  x022_actor_turn_toward(0x14,0x3d);
  x022_actor_turn_toward(0x15,0x3d);
  x022_actor_set_anim(0x14,3);
  x022_actor_set_anim(0x15,3);
  x022_actor_wait_anim(0x15);
  x022_actor_turn_toward(0x3d,0x14);
  x022_wait(10);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_boing(0x17,1);
  x022_actor_wait_script(0x17);
  x022_actor_balloon(0x17,6);
  x022_wait(0x14);
  x022_say(0x17,0x80);
  x022_actor_turn_toward(0x3d,0x17);
  x022_wait(10);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_actor_boing(0x1d,1);
  x022_actor_wait_script(0x1d);
  x022_actor_set_anim(0x1d,4);
  x022_actor_wait_anim(0x1d);
  x022_say(0x1d,0x80);
  x022_actor_balloon(0x3d,8);
  x022_actor_balloon(0x17,8);
  x022_wait(0x14);
  x022_actor_run_script_tgt(0x3d,0x1001d,0x606304c);
  x022_actor_run_script_tgt(0x17,0x1001d,0x606304c);
  x022_actor_run_script_tgt(0x14,0x1001d,0x606304c);
  x022_actor_run_script_tgt(0x15,0x1001d,0x606304c);
  x022_actor_run_script_tgt(0x16,0x1001d,0x606304c);
  uVar1 = x002_force_nibble_get(0x90);
  if ((uVar1 & 7) == 0) {
    iVar2 = 0x25;
  }
  else {
    iVar2 = 0x24;
  }
  x022_actor_run_script_tgt(iVar2,0x1001d,0x606304c);
  x022_wait(0x1e);
  x022_actor_set_anim(0x1d,4);
  x022_actor_wait_anim(0x1d);
  x022_say(0x1d,0x80);
  x022_portrait_preload(0x3d);
  x022_actor_run_script(0x3d,0x6062d40);
  x022_actor_run_script(0x17,0x6062d40);
  x022_actor_run_script(0x14,0x6062d40);
  x022_actor_run_script(0x15,0x6062d40);
  x022_actor_run_script(0x16,0x6062d40);
  uVar1 = x002_force_nibble_get(0x90);
  if ((uVar1 & 7) == 0) {
    iVar2 = 0x25;
  }
  else {
    iVar2 = 0x24;
  }
  x022_actor_run_script(iVar2,0x6062d40);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_actor_boing(0x17,1);
  x022_actor_boing(0x14,1);
  x022_actor_boing(0x15,1);
  x022_actor_boing(0x16,1);
  uVar1 = x002_force_nibble_get(0x90);
  if ((uVar1 & 7) == 0) {
    x022_actor_boing(0x25,1);
    x022_actor_wait_script(0x25);
  }
  else {
    x022_actor_boing(0x24,1);
  }
  x022_actor_run_script_tgt(0x14,0x1003d,0x606304c);
  x022_actor_run_script_tgt(0x17,0x1003d,0x606304c);
  x022_actor_run_script_tgt(0x15,0x1003d,0x606304c);
  x022_actor_run_script_tgt(0x16,0x1003d,0x606304c);
  uVar1 = x002_force_nibble_get(0x90);
  if ((uVar1 & 7) == 0) {
    iVar2 = 0x25;
  }
  else {
    iVar2 = 0x24;
  }
  x022_actor_run_script_tgt(iVar2,0x1003d,0x606304c);
  x022_actor_run_script_tgt(0x1d,0x1003d,0x606304c);
  x022_wait(0x1e);
  uVar1 = x002_force_nibble_get(0x90);
  if ((uVar1 & 7) == 0) {
    x022_actor_boing(0x25,2);
    x022_actor_wait_script(0x25);
    x022_say(0x25,0x80);
    x022_wait(10);
    iVar2 = 0x25;
  }
  else {
    x022_actor_boing(0x24,2);
    x022_actor_wait_script(0x24);
    x022_say(0x24,0x80);
    x022_wait(10);
    iVar2 = 0x24;
  }
  x022_actor_turn_toward(0x3d,iVar2);
  x022_say(0x3d,0x80);
  x022_actor_run_script(0x14,0x6062d40);
  x022_actor_run_script(0x17,0x6062d40);
  x022_actor_run_script(0x15,0x6062d40);
  x022_actor_run_script(0x16,0x6062d40);
  uVar1 = x002_force_nibble_get(0x90);
  if ((uVar1 & 7) == 0) {
    iVar2 = 0x1d;
  }
  else {
    iVar2 = 0x24;
  }
  x022_actor_run_script(iVar2,0x6062d40);
  x022_wait(0x5a);
  x022_actor_balloon(0x3d,8);
  x022_wait(0x1e);
  x022_actors_face_each_other(0x14,0x15);
  x022_wait(0x14);
  x022_actor_turn_toward(0x14,0x3d);
  x022_actor_turn_toward(0x15,0x3d);
  x022_wait(0xf);
  x022_say(0x15,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x3d,0x15);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_actor_balloon(0x16,8);
  x022_actor_balloon(0x17,8);
  x022_wait(0x14);
  x022_actor_set_anim(0x16,4);
  x022_actor_wait_anim(0x16);
  x022_say(0x16,0x80);
  x022_portrait_preload(0x3d);
  iVar2 = bank_s2_force_list(1,0);
  x003_msg_arg_set(iVar2 + -1,5);
  x022_actor_boing(0x3d,1);
  x022_actor_wait_script(0x3d);
  x022_wait(10);
  x022_actor_turn_toward(0x3d,0x16);
  x022_wait(10);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x15,0x14);
  x022_wait(10);
  x022_actor_boing(0x15,1);
  x022_actor_wait_script(0x15);
  x022_say_keep(0x15,0x80);
  iVar2 = x022_ask_yes_no(0x14,0);
  if (iVar2 == 0) {
    x022_actor_set_anim(0x15,3);
    x022_actor_wait_anim(0x15);
    (*(volatile u32 *)0x06023B04) = 0x998;
  }
  else {
    x022_actor_set_anim(0x15,3);
    x022_actor_wait_anim(0x15);
    (*(volatile u32 *)0x06023B04) = 0x999;
  }
  x022_say(0x15,0x80);
  x022_wait(0x14);
  x022_actor_turn_to(0x15,-0x4000);
  x022_wait(10);
  x022_actor_turn_to(0x15,0);
  x022_wait(10);
  x022_actor_turn_to(0x15,0x4000);
  x022_wait(10);
  x022_actor_turn_to(0x15,0);
  x022_wait(0x1e);
  (*(volatile u32 *)0x06023B04) = 0x99a;
  x022_say(0x15,0x80);
  x022_wait(0x1e);
  x022_actor_boing(0x17,1);
  x022_actor_wait_script(0x17);
  x022_actor_turn_toward(0x17,0x14);
  x022_say(0x17,0x80);
  x022_wait(10);
  x022_actor_boing(0x16,1);
  x022_actor_wait_script(0x16);
  x022_actor_turn_toward(0x16,0x14);
  x022_say(0x16,0x80);
  x022_wait(0x14);
  x022_actor_boing(0x1d,1);
  x022_actor_wait_script(0x1d);
  x022_actor_turn_toward(0x1d,0x14);
  x022_say(0x1d,0x80);
  uVar1 = x002_force_nibble_get(0x90);
  if ((uVar1 & 7) == 0) {
    x022_actor_boing(0x25,1);
    x022_actor_wait_script(0x25);
    x022_wait(10);
    x022_actor_turn_toward(0x25,0x14);
    iVar2 = 0x25;
  }
  else {
    x022_actor_boing(0x24,1);
    x022_actor_wait_script(0x24);
    x022_wait(10);
    x022_actor_turn_toward(0x24,0x14);
    iVar2 = 0x24;
  }
  x022_say(iVar2,0x80);
  x022_wait(0x14);
  return;
}


/* tasks drawing one of the file's VDP1 command lists, each with its own list (the title card's stile and "End"
 * mark: lib_town3.c's sc_card_task adds them), so the scene's own code rather than a library block */

ORIG(0x06061A7C) void sc_card_stile_draw(void)
{
    s1st_05544(0x06063A78, MEM32(0x06023A18) + 0xA0000);
}

ORIG(0x06061AA4) void sc_card_end_draw(void)
{
    s1st_05544(0x06063A98, MEM32(0x06023A18) + 0xA0000);
}
