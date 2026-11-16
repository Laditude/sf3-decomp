/* X1S_WJI5.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#include "hq_bestiary.h"     /* OPT_HQ_BESTIARY (Definitive S2: OPT_SCENARIO_BANKS): the bookcase's back opens the Bestiary */
#if OPT_HQ_BESTIARY && OPT_SCENARIO_BANKS
/* the bookcase's talk entries without their facing check: HQ_BOOK_SIDE() sorts it */
DATA_AT(0x06060692) const u8 hqb_who_06060690[2] = HQB_WHO_BYTES;
DATA_AT(0x06060776) const u8 hqb_who_06060774[2] = HQB_WHO_BYTES;
DATA_AT(0x060607BE) const u8 hqb_who_060607BC[2] = HQB_WHO_BYTES;
DATA_AT(0x0606088A) const u8 hqb_who_06060888[2] = HQB_WHO_BYTES;
DATA_AT(0x06060986) const u8 hqb_who_06060984[2] = HQB_WHO_BYTES;
#endif

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_load_flush ((s32 (*)())FN1ST(0x06011F7C))
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0605EF00 ((s32 (*)())FN(0x0605EF00))
void f_0605E06C(void);
int f_0605E148(void);
int f_0605E1A4(void);
undefined4 f_0605E228(void);
void f_0605E3D0(void);
void f_0605EBD0(void);
void f_0605EC2C(void);
int f_0605F178(int param_1,int param_2);

ORIG(0x0605E06C) void f_0605E06C(void)
{
  int iVar1;
  
#if OPT_HQ_BESTIARY && OPT_SCENARIO_BANKS
  if (HQ_BOOK_SIDE()) return;    /* the back: the Bestiary; a side: the field menu */
#endif
  x002_cutscene_begin();
  bank_s2_file_load(0x2ea,0);
  bank_s2_file_load(0x176,0);
  (*(volatile u32 *)0x06023B04) = 0x9d2;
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
  iVar1 = f_0605F178(0x3d,0x9c0);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x06061B34);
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
  (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x06023B04) + 0x9b4;
  x022_actor_turn_toward(0x3f,0x14);
  s1st_sound_cmd(0x243);
  x022_say(0x3f,0x80);
  x022_wait(5);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E228) undefined4 f_0605E228(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  s1st_debug_print(0x605e20c,0,0x14);
  iVar1 = x002_flag_test(0x8d0);
  if (iVar1 == 0) {
    f_0605E3D0();
    x022_set_talk(0x60606b4);
    (*(volatile u32 *)0x06061B34) = 0x986;
    iVar1 = x002_flag_test(0x412);
    if (iVar1 == 1) {
      x002_flag_set(0x876);
    }
  }
  else {
    iVar1 = x002_flag_test(0x3bd);
    if (iVar1 == 0) {
      iVar1 = x002_flag_test(0x8d4);
      if (iVar1 == 0) {
        f_0605EF00(0x6060444);
        x022_actor_set_pos(0x40,0x4f00000,0x3700000);
        x022_actor_turn_to(0x40,-0x4000);
        x022_set_talk(0x60606b4);
        (*(volatile u32 *)0x06061B34) = 0x986;
      }
      else {
        f_0605EF00(0x6060444);
        x022_actor_set_pos(0x3d,0x10000000,0x10000000);
        x022_actor_set_pos(0x40,0x10000000,0x10000000);
        x022_actor_set_pos(0x1d,0x10000000,0x10000000);
        x022_set_talk(0x6060798);
        (*(volatile u32 *)0x06061B34) = 0x993;
      }
    }
    else {
      f_0605EF00(0x6060444);
      iVar1 = x002_flag_test(0x3be);
      if (iVar1 == 0) {
        x022_actor_set_pos(0x40,0x4f00000,0x3700000);
        x022_actor_turn_to(0x40,-0x4000);
        x022_set_talk(0x60607e0);
        (*(volatile u32 *)0x06061B34) = 0x995;
      }
      else {
        x022_actor_set_pos(0x40,0x10000000,0x10000000);
        x022_set_talk(0x60608ac);
        (*(volatile u32 *)0x06061B34) = 0x9a2;
      }
      x022_actor_set_pos(0x40,0x10000000,0x10000000);
    }
  }
  iVar1 = x002_flag_test(0x8db);
  if (iVar1 == 0) {
    x022_actor_set_pos(0x3e,0x10000000,0x10000000);
  }
  x002_cutscene_end();
  return 0;
}

ORIG(0x0605E3D0) void f_0605E3D0(void)
{
  undefined2 *puVar1;
  int iVar2;
  
  x022_load_char_sprites(0x60609a8,0x22f3f4);
  s1st_load_wait();
  x022_actors_add(0x606060c);
  (*(volatile u32 *)0x06023B04) = 0x966;
  x022_actor_set_pos(0x14,0x4d00000,0x2b00000);
  x022_actor_turn_to(0x14,0);
  iVar2 = x022_camera_obj();
  *(undefined1 *)(iVar2 + 0x5d) = 0;
  iVar2 = x022_actor_get(0x14);
  x022_camera_move((int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,0x140000,
                   (int)(short)((uint)*(undefined4 *)(iVar2 + 0x14) >> 0x10) << 0x10,0);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x7000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  s1st_sound_cmd(0x20);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_actor_boing(0x15,2);
  x022_wait(10);
  x022_actor_turn_toward(0x15,0x14);
  x022_wait(10);
  x022_say(0x15,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x14,4);
  x022_actor_wait_anim(0x14);
  x022_wait(10);
  x022_actor_turn_toward(0x14,0x3d);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_actor_turn_toward(0x3d,0x14);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_boing(0x16,2);
  x022_wait(0x16);
  x022_wait(10);
  x022_actor_turn_toward(0x16,0x17);
  x022_wait(10);
  x022_say(0x16,0x80);
  x022_wait(10);
  x022_actor_boing(0x17,2);
  x022_wait(10);
  x022_actor_turn_toward(0x17,0x16);
  x022_wait(10);
  x022_say(0x17,0x80);
  x022_wait(10);
  x022_actor_boing(0x16,2);
  x022_actor_boing(0x16,2);
  x022_wait(10);
  iVar2 = x022_actor_get(0x1d);
  x022_camera_set_speed(0x40000,0x20000);
  x022_camera_move((int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,0xe0000,
                   (int)(short)((uint)*(undefined4 *)(iVar2 + 0x14) >> 0x10) << 0x10,1);
  (*(s16 *volatile *)0x0603CA80)[1] = 0xb000;
  x022_camera_wait();
  x022_wait(0x1e);
  x022_actor_boing(0x1d,2);
  x022_wait(10);
  x022_actor_turn_toward(0x1d,0x14);
  x022_wait(10);
  x022_say(0x1d,0x80);
  x022_wait(0x14);
  iVar2 = x022_actor_get(0x16);
  x022_camera_set_speed(0x30000,0x18000);
  x022_camera_move((int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,0xa0000,
                   (int)(short)((uint)*(undefined4 *)(iVar2 + 0x14) >> 0x10) << 0x10,1);
  (*(s16 *volatile *)0x0603CA80)[1] = 0x5000;
  x022_camera_wait();
  x022_wait(0x1e);
  x022_actor_turn_toward(0x16,0x1d);
  x022_wait(10);
  x022_actor_turn_toward(0x17,0x1d);
  x022_wait(10);
  x022_actor_boing(0x16,2);
  x022_wait(10);
  x022_say(0x16,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x15,0x1d);
  x022_actor_turn_toward(0x14,0x1d);
  x022_actor_turn_toward(0x3d,0x1d);
  x022_wait(10);
  x022_actor_boing(0x15,2);
  x022_wait(10);
  x022_say(0x15,0x80);
  x022_wait(10);
  x022_say(0x40,0x80);
  x022_wait(10);
  s1st_sound_cmd(0x200);
  x022_actor_balloon(0x15,0);
  x022_actor_balloon(0x14,0);
  x022_actor_balloon(0x3d,0);
  x022_actor_balloon(0x16,0);
  x022_actor_balloon(0x17,0);
  x022_actor_balloon(0x1d,0);
  x022_wait(0xf);
  x022_actor_turn_toward(0x15,0x40);
  x022_actor_turn_toward(0x14,0x40);
  x022_actor_turn_toward(0x3d,0x40);
  x022_actor_turn_toward(0x16,0x40);
  x022_actor_turn_toward(0x17,0x40);
  x022_actor_turn_toward(0x1d,0x40);
  x022_wait(10);
  iVar2 = x022_actor_get(0x40);
  x022_camera_set_speed(0x40000,0x20000);
  x022_camera_move((int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,0xfff60000,
                   (int)(short)((uint)*(undefined4 *)(iVar2 + 0x14) >> 0x10) << 0x10,1);
  (*(s16 *volatile *)0x0603CA80)[1] = 0xd000;
  x022_camera_wait();
  x022_wait(0x28);
  x022_actor_get(0x17);
  x022_camera_set_speed(0x20000,0x10000);
  x022_camera_move(0x4b00000,0xfff60000,0x2f00000,1);
  x022_actor_set_anim(0x40,2);
  x022_actor_walk_to(0x40,0x4d00000,0x3300000);
  x022_wait(10);
  x022_camera_yaw_to(0x2d0000,100);
  x022_actor_set_anim(0x40,2);
  x022_actor_walk_to(0x40,0x4d00000,0x3300000);
  x022_actor_wait_move(0x40);
  x022_actor_set_anim(0x40,1);
  x022_wait(0x14);
  x022_actor_turn_toward(0x15,0x40);
  x022_actor_turn_toward(0x14,0x40);
  x022_actor_turn_toward(0x3d,0x40);
  x022_actor_turn_toward(0x16,0x40);
  x022_actor_turn_toward(0x17,0x40);
  x022_actor_turn_toward(0x1d,0x40);
  x022_wait(0x1e);
  x022_actor_boing(0x40,2);
  x022_wait(10);
  x022_say(0x40,0x80);
  x022_wait(10);
  x022_actor_boing(0x15,2);
  x022_actor_boing(0x14,2);
  x022_actor_boing(0x3d,2);
  x022_actor_boing(0x16,2);
  x022_actor_boing(0x17,2);
  x022_actor_boing(0x1d,2);
  x022_wait(10);
  x022_say(0x40,0x80);
  x022_wait(10);
  x022_actor_boing(0x15,2);
  x022_actor_boing(0x14,2);
  x022_actor_boing(0x3d,2);
  x022_actor_boing(0x16,2);
  x022_actor_boing(0x17,2);
  x022_actor_boing(0x1d,2);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x40,0x3d);
  x022_wait(10);
  x022_actor_boing(0x40,1);
  x022_wait(10);
  x022_say(0x40,0x80);
  x022_wait(10);
  x022_actor_boing(0x15,2);
  x022_wait(10);
  x022_say(0x15,0x80);
  x022_wait(0x1e);
  x022_actor_turn_to(0x40,0);
  x022_wait(0x1e);
  x022_actor_turn_to(0x40,-0x8000);
  x022_wait(10);
  x022_say(0x40,0x80);
  x022_wait(0x14);
  x022_actor_turn_toward(0x3d,0x14);
  x022_actor_turn_toward(0x14,0x3d);
  x022_wait(10);
  x022_actor_turn_toward(0x3d,0x40);
  x022_actor_turn_toward(0x14,0x40);
  x022_wait(10);
  x022_actor_balloon(0x3d,8);
  x022_wait(0x14);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_boing(0x40,2);
  x022_wait(10);
  x022_say(0x40,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x14,0x15);
  x022_actor_turn_toward(0x15,0x14);
  x022_wait(10);
  x022_actor_boing(0x15,2);
  x022_wait(10);
  x022_say(0x15,0x80);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_actor_turn_toward(0x15,0x3d);
  x022_actor_turn_toward(0x14,0x3d);
  x022_wait(10);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_boing(0x17,2);
  x022_wait(10);
  x022_actor_turn_toward(0x17,0x3d);
  x022_wait(10);
  x022_say(0x17,0x80);
  x022_wait(10);
  s1st_sound_cmd(0x200);
  x022_actor_balloon(0x16,6);
  x022_wait(0xf);
  x022_say(0x16,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x14,0x40);
  x022_actor_turn_toward(0x15,0x40);
  x022_actor_turn_toward(0x3d,0x40);
  x022_actor_turn_toward(0x17,0x40);
  x022_actor_turn_toward(0x1d,0x40);
  iVar2 = x022_actor_get(0x1d);
  x022_camera_set_speed(0x80000,0x40000);
  x022_camera_move((int)(short)((uint)*(undefined4 *)(iVar2 + 0xc) >> 0x10) << 0x10,0x1e0000,
                   (int)(short)((uint)*(undefined4 *)(iVar2 + 0x14) >> 0x10) << 0x10,1);
  x022_wait(0x14);
  x022_actor_boing(0x1d,2);
  x022_wait(10);
  x022_say(0x1d,0x80);
  x022_wait(10);
  x022_camera_set_speed(0x40000,0x20000);
  x022_camera_move(0x4b00000,0xfff60000,0x2f00000,1);
  x022_wait(0x1e);
  x022_actor_turn_toward(0x15,0x3d);
  x022_actor_turn_toward(0x3d,0x15);
  x022_wait(10);
  x022_actor_boing(0x15,2);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_actor_turn_toward(0x15,0x14);
  x022_actor_turn_toward(0x3d,0x15);
  x022_wait(10);
  x022_actor_boing(0x15,2);
  x022_wait(10);
  x022_say(0x15,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x17,0x14);
  x022_actor_turn_toward(0x16,0x14);
  x022_actor_boing(0x3d,2);
  x022_wait(10);
  x022_say(0x3d,0x80);
  x022_wait(10);
  x022_actor_boing(0x17,1);
  x022_wait(10);
  x022_say(0x17,0x80);
  x022_wait(10);
  s1st_sound_cmd(0x200);
  x022_actor_balloon(0x16,4);
  x022_wait(10);
  x022_say(0x16,0x80);
  x022_wait(10);
  x022_actor_boing(0x15,2);
  x022_wait(10);
  x022_say_keep(0x15,0x80);
  iVar2 = x022_ask_yes_no(0x14,0);
  if (iVar2 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x980;
    x002_flag_clear(0x8dd);
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x981;
    x002_flag_set(0x2ff);
    x002_flag_set(0x8dd);
  }
  x022_actor_boing(0x15,2);
  x022_wait(10);
  x022_say(0x15,0x80);
  x022_wait(10);
  x002_flag_set(0x8d0);
  return;
}

ORIG(0x0605EBD0) void f_0605EBD0(void)
{
  int iVar1;
  int iVar2;
  
  iVar1 = x022_actor_get(0x14);
  iVar2 = x002_flag_test(0x8d1);
  if (((iVar2 == 0) && (*(int *)(iVar1 + 0xc) + 0xfb5fffffU < 0x3fffff)) &&
     (*(int *)(iVar1 + 0x14) + 0xfc1fffffU < 0x1fffff)) {
    *(*(u32 *volatile *)0x0602A06C) = 0xf;
  }
  return;
}

ORIG(0x0605EC2C) void f_0605EC2C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x2ff);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x982;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x983;
  }
  iVar1 = x022_camera_obj();
  *(undefined1 *)(iVar1 + 0x5d) = 0;
  iVar1 = x022_actor_get(0x15);
  x022_camera_set_speed(0x60000,0x30000);
  x022_camera_move((int)(short)((uint)*(undefined4 *)(iVar1 + 0xc) >> 0x10) << 0x10,0,
                   (int)(short)((uint)*(undefined4 *)(iVar1 + 0x14) >> 0x10) << 0x10,1);
  x022_camera_yaw_to(0xffd30000,0x38);
  x022_wait(10);
  x022_actor_turn_toward(0x15,0x14);
  x022_wait(10);
  x022_actor_boing(0x15,2);
  x022_wait(10);
  iVar1 = x022_camera_obj();
  *(undefined1 *)(iVar1 + 0x5d) = 0;
  iVar1 = x022_actor_get(0x17);
  x022_camera_set_speed(0x40000,0x20000);
  x022_camera_move((int)(short)((uint)*(undefined4 *)(iVar1 + 0xc) >> 0x10) << 0x10,0,
                   (int)(short)((uint)*(undefined4 *)(iVar1 + 0x14) >> 0x10) << 0x10,1);
  x022_camera_wait();
  x022_wait(10);
  x022_say(0x15,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x14,0x15);
  (*(volatile u32 *)0x06023B04) = 0x984;
  x022_actor_turn_toward(0x15,0x17);
  x022_wait(10);
  x022_actor_boing(0x15,2);
  x022_wait(10);
  x022_say(0x15,0x80);
  x022_wait(10);
  x022_actor_turn_toward(0x17,0x15);
  x022_wait(10);
  x022_actor_boing(0x17,2);
  x022_wait(0x14);
  x022_camera_follow(0x17,1);
  iVar1 = x022_actor_get(0x14);
  x022_camera_yaw_to(0,0x50);
  x022_actor_set_anim(0x17,2);
  x022_actor_walk_to(0x17,(int)(short)((uint)*(undefined4 *)(iVar1 + 0xc) >> 0x10) << 0x10,
                     ((short)((uint)*(undefined4 *)(iVar1 + 0x14) >> 0x10) + -0x30) * 0x10000);
  x022_actor_wait_move(0x17);
  x022_actor_set_anim(0x17,1);
  x022_actor_turn_toward(0x17,0x14);
  x022_wait(10);
  x022_actor_turn_toward(0x14,0x17);
  x022_wait(10);
  x022_actor_boing(0x14,2);
  x022_actor_boing(0x17,2);
  x022_wait(10);
  x022_actor_turn_to(0x17,-0x8000);
  x022_wait(10);
  x022_say(0x17,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x17,2);
  x022_actor_walk_to(0x17,(int)(short)((uint)*(undefined4 *)(iVar1 + 0xc) >> 0x10) << 0x10,
                     (int)(short)((uint)*(undefined4 *)(iVar1 + 0x14) >> 0x10) << 0x10);
  x022_actor_wait_move(0x17);
  x022_actor_set_anim(0x17,1);
  x022_camera_follow(0x14,1);
  x022_actor_set_pos(0x17,0x10000000,0x10000000);
  x022_actor_set_speed(0x14,0x40000,0x20000);
  x022_actor_set_anim(0x14,2);
  x022_actor_walk_to(0x14,0x4c00000,0x4100000);
  x022_wait(10);
  x002_flag_set(0x8d1);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  x002_cutscene_end();
  return;
}

ORIG(0x0605F178) int f_0605F178(int param_1,int param_2)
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
      x033_apply_pending_exp(param_2 + 1, 0x9b7);
      break;
    case 2:
      x033_level_to(param_2 + 6,0x9b7);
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

