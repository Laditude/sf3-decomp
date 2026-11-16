/* X1LINE_H.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#include "hq_bestiary.h"     /* OPT_HQ_BESTIARY (Definitive S2: OPT_SCENARIO_BANKS): the bookcase's back opens the Bestiary */
#if OPT_HQ_BESTIARY && OPT_SCENARIO_BANKS
/* the bookcase's talk entries without their facing check: HQ_BOOK_SIDE() sorts it */
DATA_AT(0x06060202) const u8 hqb_who_06060200[2] = HQB_WHO_BYTES;
#endif

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_debug_mark ((s32 (*)())FN1ST(0x060146C4))
#define s1st_load_flush ((s32 (*)())FN1ST(0x06011F7C))
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define f_0605EA8C ((s32 (*)())FN(0x0605EA8C))
void f_0605E06C(void);
int f_0605E148(void);
void f_0605E1A0(void);
void f_0605E1F0(void);
void f_0605E9BC(void);
undefined4 f_0605EA04(void);
int f_0605ED04(int param_1,int param_2);

ORIG(0x0605E06C) void f_0605E06C(void)
{
  int iVar1;
  
#if OPT_HQ_BESTIARY && OPT_SCENARIO_BANKS
  if (HQ_BOOK_SIDE()) return;    /* the back: the Bestiary; a side: the field menu */
#endif
  x002_cutscene_begin();
  bank_s2_file_load(0x2ea,0);
  bank_s2_file_load(0x176,0);
  (*(volatile u32 *)0x06023B04) = 0x9a5;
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

ORIG(0x0605E148) int f_0605E148(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actors_face_each_other(0x3d,0x14);
  iVar1 = f_0605ED04(0x3d,0x993);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x981;
    x022_say(0x3d,0x80);
  }
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E1A0) void f_0605E1A0(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  s1st_sound_cmd(0x243);
  x022_actor_turn_toward(0x3f,0x14);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E1F0) void f_0605E1F0(void)
{
  undefined2 *puVar1;
  
  x002_cutscene_begin();
  x002_flag_set(0x113);
  x002_flag_set(0x10f);
  x022_wait(1);
  (*(volatile u32 *)0x06023AF4) = 1;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),1);
  s1st_fade_wait();
  x022_load_char_sprites(0x6060218,0x228000);
  x003_msg_window(0x966,0xa0,100,0x101);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_flag_clear(0x113);
  x002_flag_clear(0x10f);
  s1st_load_wait();
  f_0605EA8C(0x605ffc0);
  x022_actor_set_pos(0x17,0x10000000,0x10000000);
  x022_actor_set_pos(0x14,0x4b00000,0x3100000);
  x022_actor_turn_to(0x14,-0x8000);
  x022_actor_turn_to(0x1b,0x4000);
  x022_camera_move(0x4d00000,-1,0x2d00000,0);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x8e38;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  (*(volatile u32 *)0x06023AF4) = 0x3c;
  s1st_sound_cmd(0x12);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(0x1e);
  x022_actor_boing(0x15,2);
  x022_actor_wait_script(0x15);
  (*(volatile u32 *)0x06023B04) = 0x967;
  x022_say(0x15,0x80);
  x022_wait(0xf);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_wait(0xf);
  x022_actor_set_anim(0x16,4);
  x022_actor_wait_anim(0x16);
  x022_say(0x16,0x80);
  x022_wait(0xf);
  x022_actor_set_anim(0x15,4);
  x022_actor_wait_anim(0x15);
  x022_say(0x15,0x80);
  x022_wait(0xf);
  x022_actor_boing(0x14,2);
  x022_actor_wait_script(0x14);
  x022_wait(0x14);
  x022_actor_turn_to(0x14,0);
  x022_wait(0x14);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x4b00000,0x3300000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x022_wait(0x1e);
  x022_say(0x14,0x80);
  x022_wait(0xf);
  x022_actors_face_each_other(0x3d,0x15);
  x022_wait(0x28);
  x022_actor_turn_to(0x3d,0);
  x022_actor_turn_to(0x15,0);
  x022_wait(10);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_say(0x3d,0x80);
  x022_wait(0xf);
  x022_actor_turn_to(0x16,0);
  x022_wait(0x1e);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x4b00000,0x3100000);
  x022_actor_wait_move(0x14);
  x022_actor_set_anim(0x14,1);
  x022_wait(0x1e);
  x022_wait(0x28);
  x022_camera_move(0x4d00000,-1,0x3100000,1);
  (*(s16 *volatile *)0x0603CA80)[1] = 0xf1c7;
  x022_camera_wait();
  x022_wait(0x28);
  x022_actor_set_speed(0x17,0x80000,0x40000);
  x022_actor_set_anim(0x17,2);
  x022_actor_set_pos(0x17,0x4c00000,0x4000000);
  x022_actor_set_anim(0x17,2);
  x022_actor_walk_to(0x17,0x4c00000,0x3800000);
  x022_actor_wait_move(0x17);
  x022_actor_set_anim(0x17,1);
  x022_actor_set_speed(0x17,0x30000,0x10000);
  x022_actor_turn_to(0x14,0);
  x022_actor_boing(0x15,3);
  x022_actor_wait_script(0x15);
  x022_wait(10);
  x022_say(0x15,0x80);
  x022_wait(0xf);
  x022_actor_set_anim(0x17,4);
  x022_actor_wait_anim(0x17);
  x022_say(0x17,0x80);
  x022_wait(0xf);
  x022_actors_face_each_other(0x3d,0x14);
  x022_actors_face_each_other(0x15,0x16);
  x022_wait(0x14);
  x022_actor_balloon(0x14,7);
  x022_actor_balloon(0x3d,7);
  x022_actor_balloon(0x15,7);
  x022_actor_balloon(0x16,7);
  x022_wait(0x32);
  x022_actor_turn_to(0x14,0);
  x022_actor_turn_to(0x3d,0);
  x022_actor_turn_to(0x15,0);
  x022_actor_turn_to(0x16,0);
  x022_wait(0x14);
  x022_actor_set_anim(0x16,2);
  x022_actor_walk_to(0x16,0x4900000,0x3100000);
  x022_actor_wait_move(0x16);
  x022_actor_set_anim(0x16,1);
  x022_say(0x16,0x80);
  x022_wait(0xf);
  x022_actor_boing(0x17,2);
  x022_actor_wait_script(0x17);
  x022_wait(0x14);
  x022_actor_set_anim(0x17,2);
  x022_actor_walk_to(0x17,0x4900000,0x3700000);
  x022_actor_wait_move(0x17);
  x022_actor_set_anim(0x17,1);
  x022_actor_turn_to(0x17,-0x8000);
  x022_wait(10);
  x022_say(0x17,0x80);
  x022_wait(0xf);
  x022_actor_set_anim(0x16,3);
  x022_actor_wait_anim(0x16);
  x022_wait(0x1e);
  x022_actor_set_anim(0x17,3);
  x022_actor_wait_anim(0x17);
  x022_wait(10);
  x022_say(0x17,0x80);
  x022_wait(0xf);
  x022_actor_boing(0x3d,2);
  x022_actor_boing(0x14,2);
  x022_actor_boing(0x15,2);
  x022_actor_boing(0x16,2);
  x022_actor_wait_script(0x16);
  x022_wait(0x1e);
  x022_actor_set_anim(0x3d,4);
  x022_actor_wait_anim(0x3d);
  x022_wait(10);
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x4f00000,0x3100000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d,1);
  x022_say(0x3d,0x80);
  x022_wait(0xf);
  x022_actor_set_anim(0x17,2);
  x022_actor_set_anim(0x17,2);
  x022_actor_walk_to(0x17,0x4f00000,0x3700000);
  x022_actor_wait_move(0x17);
  x022_actor_set_anim(0x17,1);
  x022_actor_turn_to(0x17,-0x8000);
  x022_wait(0x14);
  x022_actor_set_anim(0x17,4);
  x022_actor_wait_anim(0x17);
  x022_say(0x17,0x80);
  x022_wait(0xf);
  x022_actor_boing(0x15,2);
  x022_actor_wait_script(0x15);
  x022_actor_turn_to(0x14,-0x8000);
  x022_say(0x15,0x80);
  x022_wait(0xf);
  x022_wait(0x14);
  x022_actor_set_anim(0x14,4);
  x022_actor_wait_anim(0x14);
  x022_wait(0x1e);
  x022_actor_turn_to(0x14,0);
  x022_say(0x14,0x80);
  x022_wait(0xf);
  x022_wait(0x1e);
  x022_actor_balloon(0x17,0);
  x022_actor_boing(0x17,3);
  x022_actor_wait_script(0x17);
  x022_say(0x17,0x80);
  x022_wait(0xf);
  x022_actors_face_each_other(0x3d,0x14);
  x022_wait(0x19);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_wait(0x14);
  x022_say(0x14,0x80);
  x022_wait(0xf);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(0xf);
  x022_actor_boing(0x17,2);
  x022_actor_wait_script(0x17);
  x022_wait(0xf);
  x022_actor_set_speed(0x17,0x80000,0x40000);
  x022_actor_set_anim(0x17,2);
  x022_actor_set_anim(0x17,2);
  x022_actor_walk_to(0x17,0x4f00000,0x3600000);
  x022_actor_wait_move(0x17);
  x022_actor_set_anim(0x17,1);
  x022_actor_set_speed(0x17,0x30000,0x10000);
  x022_wait(10);
  x022_say(0x17,0x80);
  x022_wait(0xf);
  x022_actor_turn_toward(0x3d,0x17);
  x022_wait(0x14);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_wait(0x14);
  x022_actor_balloon(0x16,0);
  x022_actor_boing(0x16,2);
  x022_actor_wait_script(0x16);
  x022_actor_turn_toward(0x16,0x3d);
  x022_say(0x16,0x80);
  x022_wait(0xf);
  x022_actor_boing(0x15,2);
  x022_actor_wait_script(0x15);
  x022_actor_set_anim(0x15,4);
  x022_actor_wait_anim(0x15);
  x022_say(0x15,0x80);
  x022_wait(0xf);
  x022_actors_face_each_other(0x3d,0x14);
  x022_wait(0x19);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_wait(10);
  x022_say(0x14,0x80);
  x022_wait(0xf);
  x022_say(0x1b,0x80);
  x022_actor_turn_toward(0x3d,0x1b);
  x022_actor_turn_toward(0x14,0x1b);
  x022_actor_turn_toward(0x15,0x1b);
  x022_actor_turn_toward(0x16,0x1b);
  x022_actor_turn_toward(0x17,0x1b);
  x022_actor_set_anim(0x1b,2);
  x022_actor_walk_to(0x1b,0x4300000,0x3100000);
  x022_actor_wait_move(0x1b);
  x022_actor_set_anim(0x1b,1);
  x022_wait(0x14);
  x022_actor_set_anim(0x1b,3);
  x022_actor_wait_anim(0x1b);
  x022_wait(0x14);
  x022_say(0x1b,0x80);
  x022_wait(0xf);
  x022_actor_set_anim(0x3d,3);
  x022_actor_wait_anim(0x3d);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(0xf);
  x022_actors_face_each_other(0x15,0x14);
  x022_wait(0x14);
  x022_actor_set_anim(0x15,3);
  x022_actor_wait_anim(0x15);
  x022_wait(0x14);
  x022_say(0x15,0x80);
  x022_wait(0xf);
  x022_actor_set_anim(0x14,3);
  x022_actor_wait_anim(0x14);
  x022_wait(0xf);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E9BC) void f_0605E9BC(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x831);
  if (iVar1 == 0) {
    x022_actor_set_pos(0x3f,0x10000000,0x10000000);
  }
  iVar1 = x002_flag_test(0x833);
  if (iVar1 != 0) {
    x002_flag_clear(0x833);
  }
  return;
}

ORIG(0x0605EA04) undefined4 f_0605EA04(void)
{
  int iVar1;
  
  ((s32 (*)())f_0605E9BC)(0x3f);
  s1st_debug_mark();
  iVar1 = x002_flag_test(0x830);
  if (iVar1 == 0) {
    x002_flag_set(0x830);
    f_0605E1F0();
  }
  else {
    f_0605EA8C(0x605ffc0);
  }
  return 0;
}

ORIG(0x0605ED04) int f_0605ED04(int param_1,int param_2)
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
      x033_apply_pending_exp(param_2 + 1, 0x98a);
      break;
    case 2:
      x033_level_to(param_2 + 6,0x98a);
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

