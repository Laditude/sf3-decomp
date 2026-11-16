/* X1ELBEJI.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#include "hq_bestiary.h"     /* OPT_HQ_BESTIARY (Definitive S2: OPT_SCENARIO_BANKS): the bookcase's back opens the Bestiary */

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_load_flush ((s32 (*)())FN1ST(0x06011F7C))
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0605EBFC ((s32 (*)())FN(0x0605EBFC))
void f_0605E06C(void);
int f_0605E148(void);
int f_0605E1A4(void);
undefined4 f_0605E20C(void);
void f_0605E2AC(void);
void f_0605E960(void);
void f_0605EA98(void);
int f_0605EE74(int param_1,int param_2);

ORIG(0x0605E06C) void f_0605E06C(void)
{
  int iVar1;
  
#if OPT_HQ_BESTIARY && OPT_SCENARIO_BANKS
  if (HQ_BOOK_BACK()) return;    /* the back: the Bestiary; the front and the sides: the question, as on the disc */
#endif
  x002_cutscene_begin();
  bank_s2_file_load(0x2ea,0);
  bank_s2_file_load(0x176,0);
  (*(volatile u32 *)0x06023B04) = 0x9bd;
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
  x022_actor_turn_toward(0x3d,0x14);
  iVar1 = f_0605EE74(0x3d,0x9ab);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x06061820);
    x022_say(0x3d,0x80);
  }
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E1A4) int f_0605E1A4(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = s1st_rand_n(3);
  (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x06023B04) + 0x99f;
  x022_actor_turn_toward(0x3f,0x14);
  s1st_sound_cmd(0x243);
  x022_say(0x3f,0x80);
  x022_wait(5);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E20C) undefined4 f_0605E20C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x8a0);
  if (iVar1 == 0) {
    f_0605E2AC();
  }
  else {
    x022_cutscene_start(0x60600f0);
    f_0605EBFC(0x6060150);
  }
  iVar1 = x002_flag_test(0x3b8);
  if (iVar1 == 0) {
    x022_set_talk(0x60603fc);
    (*(volatile u32 *)0x06061820) = 0x983;
  }
  else {
    x022_set_talk(0x60604e0);
    (*(volatile u32 *)0x06061820) = 0x990;
  }
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E2AC) void f_0605E2AC(void)
{
  undefined2 *puVar1;
  int iVar2;
  code *pcVar3;
  
  x022_load_char_sprites(0x606069c,0x2266c8);
  s1st_load_wait();
  x022_cutscene_start(0x60605c4);
  f_0605EBFC(0x6060624);
  (*(volatile u32 *)0x06023B04) = 0x966;
  x022_actor_set_pos(0x14,0x4f00000,0x2f00000);
  x022_actor_set_pos(0x3d,0x4b00000,0x3f00000);
  x022_actor_set_pos(0x15,0x4d00000,0x3f00000);
  x022_actor_turn_to(0x14,-0x4000);
  x022_actor_turn_to(0x3d,-0x8000);
  x022_actor_turn_to(0x15,-0x8000);
  x022_camera_follow(0x3d,0);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x1000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_actor_set_speed(0x15,0x40000,0x20000);
  x022_actor_set_speed(0x3d,0x40000,0x20000);
  x022_actor_set_anim(0x15,2);
  x022_actor_walk_to(0x15,0x4d00000,0x3300000);
  x022_actor_set_anim(0x3d,2);
  x022_actor_walk_to(0x3d,0x4b00000,0x3300000);
  x022_actor_wait_move(0x3d);
  x022_actor_set_anim(0x3d,1);
  x022_actor_set_anim(0x15,1);
  x022_actor_boing(0x1d,2);
  x022_say(0x1d,0x80);
  x022_wait(10);
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  x022_camera_set_speed(0x30000,0x18000);
  x022_camera_move(0x4c00000,0xffe00000,0x2d00000,1);
  x022_camera_wait();
  x022_actor_turn_toward(0x14,0x15);
  x022_actor_turn_toward(0x17,0x15);
  x022_actor_turn_toward(0x16,0x15);
  x022_actor_turn_toward(0x1d,0x15);
  x022_actor_turn_toward(7,0x15);
  x022_actor_turn_toward(0x20,0x15);
  x022_wait(0x14);
  x022_actor_boing(0x15,2);
  x022_actor_boing(0x15,2);
  x022_wait(10);
  x022_say(0x15,0x80);
  x022_wait(10);
  x022_actor_boing(0x17,2);
  x022_wait(10);
  x022_say(0x17,0x80);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  s1st_sound_cmd(0x22e);
  x022_actor_hop(0x16,1);
  x022_wait(10);
  x022_say(0x16,0x80);
  x022_wait(10);
  x022_actor_boing(0x15,2);
  x022_wait(10);
  x022_say(0x15,0x80);
  x022_wait(10);
  x022_actor_boing(0x14,2);
  x022_wait(10);
  x022_say(0x14,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x3d,0x14);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  iVar2 = x022_actor_get(0x20);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) & 0xfe;
  x022_actor_set_anim(0x20,2);
  x022_actor_walk_to(0x20,0x4b00000,0x2900000);
  x022_actor_wait_move(0x20);
  x022_actor_set_anim(0x20,1);
  x022_wait(1);
  iVar2 = x022_actor_get(0x20);
  *(byte *)(iVar2 + 0x62) = *(byte *)(iVar2 + 0x62) | 1;
  x022_wait(10);
  x022_actor_boing(0x20,2);
  x022_wait(10);
  x022_say(0x20,0x80);
  x022_wait(10);
  x022_actor_boing(0x1d,2);
  x022_wait(10);
  x022_actor_turn_toward(0x1d,0x20);
  x022_wait(10);
  x022_say(0x1d,0x80);
  x022_wait(10);
  x022_actor_turn_to(0x1d,0);
  x022_wait(10);
  x022_actor_turn_toward(0x3d,0x15);
  x022_actor_turn_toward(0x15,0x3d);
  x022_wait(10);
  x022_actor_boing(0x3d,1);
  x022_wait(10);
  x022_actor_boing(0x15,1);
  x022_wait(10);
  x022_actor_turn_toward(0x15,0x14);
  x022_actor_turn_toward(0x14,0x15);
  x022_actor_turn_to(0x3d,-0x8000);
  x022_wait(10);
  x022_actor_boing(0x15,2);
  x022_actor_boing(0x14,2);
  x022_wait(10);
  x022_actor_turn_to(0x15,-0x8000);
  x022_actor_turn_toward(0x14,0x1d);
  x022_wait(10);
  x022_actor_boing(0x15,2);
  x022_wait(10);
  x022_say(0x15,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x16,0x1d);
  x022_actor_turn_toward(0x17,0x1d);
  x022_wait(10);
  x022_actor_boing(0x1d,2);
  x022_actor_boing(0x20,2);
  x022_wait(10);
  x022_actor_turn_toward(0x1d,0x20);
  x022_actor_turn_toward(0x20,0x1d);
  x022_wait(0x14);
  x022_actor_boing(0x1d,1);
  x022_actor_boing(0x20,1);
  x022_wait(10);
  x022_actor_turn_to(0x1d,0);
  x022_actor_turn_to(0x20,0);
  x022_wait(10);
  x022_say(0x20,0x80);
  x022_wait(10);
  x022_actor_boing(0x17,2);
  x022_wait(10);
  x022_say(0x17,0x80);
  x022_wait(10);
  x022_actor_boing(7,2);
  x022_wait(10);
  x022_say(7,0x80);
  x022_wait(10);
  x022_actor_boing(0x14,2);
  x022_actor_boing(0x3d,2);
  x022_actor_boing(0x15,2);
  x022_actor_boing(0x17,2);
  x022_actor_boing(0x16,2);
  x022_actor_boing(0x1d,2);
  x022_actor_boing(0x20,2);
  x022_wait(10);
  x022_actor_turn_toward(0x14,7);
  x022_actor_turn_toward(0x17,7);
  x022_actor_turn_toward(0x16,7);
  x022_actor_turn_toward(0x1d,7);
  x022_actor_turn_toward(0x20,7);
  x022_wait(10);
  x022_actor_boing(7,2);
  x022_wait(10);
  x022_say(7,0x80);
  x022_wait(10);
  x022_actor_boing(0x14,2);
  x022_wait(10);
  x022_actor_turn_toward(0x3d,0x15);
  x022_actor_turn_toward(0x15,0x3d);
  x022_actor_turn_toward(0x17,0x16);
  x022_actor_turn_toward(0x16,0x17);
  x022_actor_turn_toward(0x1d,0x20);
  x022_actor_turn_toward(0x20,0x1d);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_actor_boing(0x15,2);
  x022_wait(0x14);
  x022_actor_balloon(0x3d,8);
  x022_actor_balloon(0x15,8);
  x022_actor_balloon(0x17,8);
  x022_actor_balloon(0x16,8);
  x022_actor_balloon(0x1d,8);
  x022_actor_balloon(0x20,8);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3d,7);
  x022_actor_turn_toward(0x15,7);
  x022_actor_turn_toward(0x14,7);
  x022_actor_turn_toward(0x17,7);
  x022_actor_turn_toward(0x16,7);
  x022_actor_turn_toward(0x1d,7);
  x022_actor_turn_toward(0x20,7);
  x022_actor_boing(7,2);
  x022_wait(10);
  x022_say(7,0x80);
  x022_wait(10);
  x022_actor_boing(0x17,2);
  x022_wait(10);
  x022_say(0x17,0x80);
  x022_wait(10);
  x022_actor_boing(7,2);
  x022_wait(10);
  x022_say(7,0x80);
  x022_wait(10);
  x022_actor_boing(0x15,2);
  x022_wait(10);
  x022_actor_boing(0x15,2);
  x022_wait(10);
  x022_say(0x15,0x80);
  x022_wait(10);
  x022_actor_boing(7,2);
  x022_wait(10);
  x022_actor_turn_toward(0x15,0x3d);
  x022_wait(10);
  x022_actor_boing(0x15,2);
  x022_wait(10);
  x022_say(0x15,0x80);
  x022_wait(10);
  x022_actor_turn_to(0x15,-0x8000);
  x022_wait(10);
  x022_actor_turn_toward(0x1d,0x20);
  x022_actor_turn_toward(0x20,0x1d);
  x022_wait(10);
  x022_actor_turn_to(0x1d,0);
  x022_actor_turn_to(0x20,0);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_actor_turn_toward(0x16,0x3d);
  x022_actor_turn_toward(0x17,0x3d);
  x022_actor_turn_toward(0x14,0x3d);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_boing(0x16,2);
  x022_wait(10);
  x022_actor_turn_toward(0x16,0x14);
  x022_wait(10);
  x022_say_keep(0x16,0x80);
  x022_wait(0x14);
  iVar2 = x022_ask_yes_no(0x14,0);
  if (iVar2 == 0) {
    f_0605E960();
    pcVar3 = (code *)0x602a0a8;
  }
  else {
    f_0605EA98();
    pcVar3 = (code *)0x602a09c;
  }
  (*pcVar3)(0x8a4);
  x002_flag_set(0x8a0);
  return;
}

ORIG(0x0605E960) void f_0605E960(void)
{
  x022_wait(10);
  x022_say(0x14,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x3d,0x14);
  x022_actor_turn_toward(0x15,0x14);
  x022_actor_turn_toward(0x17,0x14);
  x022_actor_turn_toward(0x16,0x14);
  x022_actor_turn_toward(7,0x14);
  x022_actor_turn_toward(0x1d,0x14);
  x022_actor_turn_toward(0x20,0x14);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3d,0x15);
  x022_actor_turn_toward(0x15,0x3d);
  x022_actor_turn_toward(0x17,0x16);
  x022_actor_turn_toward(0x16,0x17);
  x022_actor_turn_toward(0x1d,0x20);
  x022_actor_turn_toward(0x20,0x1d);
  x022_wait(10);
  x022_actor_boing(0x3d,1);
  x022_actor_boing(0x15,1);
  x022_actor_boing(0x17,1);
  x022_actor_boing(0x16,1);
  x022_actor_boing(0x1d,1);
  x022_actor_boing(0x20,1);
  x022_wait(10);
  x022_actor_turn_toward(0x3d,0x14);
  x022_actor_turn_toward(0x15,0x14);
  x022_actor_turn_toward(7,0x14);
  x022_actor_turn_toward(0x17,0x14);
  x022_actor_turn_toward(0x16,0x14);
  x022_actor_turn_toward(0x1d,0x14);
  x022_actor_turn_toward(0x20,0x14);
  x022_wait(0x14);
  x022_actor_boing(0x15,2);
  x022_wait(10);
  x022_actor_boing(0x15,2);
  x022_wait(10);
  x022_say(0x15,0x80);
  x022_wait(10);
  x022_actor_boing(0x20,2);
  x022_wait(10);
  x022_say(0x20,0x80);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  return;
}

ORIG(0x0605EA98) void f_0605EA98(void)
{
  (*(volatile u32 *)0x06023B04) = 0x980;
  x022_wait(10);
  x022_actor_turn_toward(0x3d,0x14);
  x022_actor_turn_toward(0x15,0x14);
  x022_actor_turn_toward(0x17,0x14);
  x022_actor_turn_toward(0x16,0x14);
  x022_actor_turn_toward(7,0x14);
  x022_actor_turn_toward(0x1d,0x14);
  x022_actor_turn_toward(0x20,0x14);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3d,0x15);
  x022_actor_turn_toward(0x15,0x3d);
  x022_actor_turn_toward(0x17,0x16);
  x022_actor_turn_toward(0x16,0x17);
  x022_actor_turn_toward(0x1d,0x20);
  x022_actor_turn_toward(0x20,0x1d);
  x022_wait(10);
  x022_actor_boing(0x3d,1);
  x022_actor_boing(0x15,1);
  x022_actor_boing(0x17,1);
  x022_actor_boing(0x16,1);
  x022_actor_boing(0x1d,1);
  x022_actor_boing(0x20,1);
  x022_wait(10);
  x022_actor_turn_toward(0x3d,0x14);
  x022_actor_turn_toward(0x15,0x14);
  x022_actor_turn_toward(0x17,0x14);
  x022_actor_turn_toward(0x16,0x14);
  x022_actor_turn_toward(7,0x14);
  x022_actor_turn_toward(0x1d,0x14);
  x022_actor_turn_toward(0x20,0x14);
  x022_wait(0x14);
  x022_actor_boing(0x15,2);
  x022_wait(10);
  x022_actor_turn_toward(0x15,0x14);
  x022_wait(10);
  x022_say(0x15,0x80);
  x022_wait(10);
  x022_actor_boing(0x20,2);
  x022_wait(10);
  x022_say(0x20,0x80);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  return;
}

ORIG(0x0605EE74) int f_0605EE74(int param_1,int param_2)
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
      x033_apply_pending_exp(param_2 + 1, 0x9a2);
      break;
    case 2:
      x033_level_to(param_2 + 6,0x9a2);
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

