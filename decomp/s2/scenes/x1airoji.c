/* X1AIROJI.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#include "hq_bestiary.h"     /* OPT_HQ_BESTIARY (Definitive S2: OPT_SCENARIO_BANKS): the bookcase's back opens the Bestiary */
#if OPT_HQ_BESTIARY && OPT_SCENARIO_BANKS
/* the bookcase's talk entries without their facing check: HQ_BOOK_SIDE() sorts it */
DATA_AT(0x0605FE1E) const u8 hqb_who_0605FE1C[2] = HQB_WHO_BYTES;
#endif

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_fade_white ((s32 (*)())FN1ST(0x06014284))
#define s1st_load_flush ((s32 (*)())FN1ST(0x06011F7C))
#define s1st_memset ((s32 (*)())0x06020EB4)
#define f_0605E624 ((s32 (*)())FN(0x0605E624))
void f_0605E06C(void);
int f_0605E1A8(void);
int f_0605E204(void);
undefined4 f_0605E26C(void);
void f_0605E33C(void);
int f_0605E89C(int param_1,int param_2);

ORIG(0x0605E06C) void f_0605E06C(void)
{
  int iVar1;
  
#if OPT_HQ_BESTIARY && OPT_SCENARIO_BANKS
  if (HQ_BOOK_SIDE()) return;    /* the back: the Bestiary; a side: the field menu */
#endif
  x002_cutscene_begin();
  bank_s2_file_load(0x2ea,0);
  bank_s2_file_load(0x176,0);
  (*(volatile u32 *)0x06023B04) = 0x9a9;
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

ORIG(0x0605E1A8) int f_0605E1A8(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x3d,0x14);
  iVar1 = f_0605E89C(0x3d,0x997);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x0605FDF4);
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
  (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x06023B04) + 0x989;
  x022_actor_turn_toward(0x3f,0x14);
  s1st_sound_cmd(0x243);
  x022_say(0x3f,0x80);
  x022_wait(5);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E26C) undefined4 f_0605E26C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0605E624(0x605fc14);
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
  x022_set_talk(0x605fe1c);
  (*(volatile u32 *)0x0605FDF4) = 0x966;
  iVar1 = x002_flag_test(0x8db);
  if (iVar1 == 0) {
    x022_actor_set_pos(0x3e,0x10000000,0x10000000);
  }
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E33C) void f_0605E33C(void)
{
  u32 pipe_frame[22];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  
  x002_cutscene_begin();
  (*(undefined2 *)((u8 *)pipe_frame + 0x0)) = 0x26;
  (*(undefined2 *)((u8 *)pipe_frame + 0x2)) = 0xffff;
  (*(dword *)((u8 *)pipe_frame + 0x4)) = 0x6060578;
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
  x022_actor_run_script(0x3f,0x605faa8);
  x022_actor_wait_script(0x3f);
  x022_actor_set_anim(0x3f,1);
  x022_wait(0x1e);
  x022_actor_boing(0x3f,3);
  x022_wait(0x14);
  (*(volatile u32 *)0x06023B04) = 0x98c;
  x022_say(-1,0x80);
  s1st_sound_cmd(0x24d);
  x022_say(-1,0x80);
  (*(volatile u32 *)0x06023AF4) = 10;
  s1st_fade_white((*(volatile u32 *)0x06023AF0),10);
  s1st_fade_wait();
  x022_actor_set_pos(0xe,0x10000000,0x10000000);
  iVar1 = x022_actor_get(0x3f);
  *(undefined1 *)(iVar1 + 0x5d) = 3;
  x022_actor_set_pos(0x3f,0x3700000,0x4100000);
  x022_wait(5);
  s1st_sound_cmd(0x24d);
  x022_actors_add((int)&(*(undefined2 *)((u8 *)pipe_frame + 0x0)));
  s1st_sound_cmd(0x24d);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_actor_hop(0x26,2);
  s1st_sound_cmd(0x25a);
  x022_wait(0xf);
  x022_actor_hop(0x26,2);
  s1st_sound_cmd(0x22f);
  x022_join_force(0x26,1);
  x002_flag_set(0x8f3);
  x002_flag_set(0x140);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E89C) int f_0605E89C(int param_1,int param_2)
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
      x033_apply_pending_exp(param_2 + 1, 0x98e);
      break;
    case 2:
      x033_level_to(param_2 + 6,0x98e);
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

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
void f_0605E148(void);

ORIG(0x0605E148) void f_0605E148(void)
{
  x002_cutscene_begin();
  x022_actors_face_each_other(0x26,0x14);
  s1st_sound_cmd(0x24d);
  (*(volatile u32 *)0x06023B04) = 0x976;
  x022_say(0x26,0x80);
  x022_say(-1,0x80);
  x002_cutscene_end();
  return;
}

