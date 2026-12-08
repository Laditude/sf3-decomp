/* X1HOWIN.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#include "blacksmith.h"   /* OPT_BLACKSMITH: BS_BACK_OF (the Gamble from behind the counter) */

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_CD5C ((s32 (*)())FN1ST(0x0600CD5C))
#define s1st_DEC0 ((s32 (*)())FN1ST(0x0600DEC0))
#define x008_texts_free ((s32 (*)())0x06054590)
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define x022_face_load ((s32 (*)())0x060704B0)
#define x022_portrait_open_face ((s32 (*)())0x060704BC)
#define f_06060D48 ((s32 (*)())FN(0x06060D48))
#define f_06060DE0 ((s32 (*)())FN(0x06060DE0))
#define f_06060E58 ((s32 (*)())FN(0x06060E58))
#define f_06061470 ((s32 (*)())FN(0x06061470))
#define f_06061548 ((s32 (*)())FN(0x06061548))
#define f_0606242C ((s32 (*)())FN(0x0606242C))
#define f_06062684 ((s32 (*)())FN(0x06062684))
int f_0605E06C(void);
void f_0605E184(void);
void f_0605E214(void);
void f_0605E364(void);
void f_0605E3E8(void);
void f_0605E46C(void);
void f_0605E4F0(void);
void f_0605E574(void);
undefined4 f_0605E5F8(void);
void f_0605E6F4(void);
void f_0605E750(void);
undefined4 f_0605E828(void);
void f_0605E874(void);
undefined4 f_0605F7E0(void);
void f_0605F7F4(void);
void f_0605F868(void);
void f_0605F8DC(void);
void f_0605F9F0(void);
void f_0605FB00(void);
void f_0606149C(int param_1,int param_2);
undefined4 f_06061970(int param_1);

ORIG(0x0605E06C) int f_0605E06C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x48,7);
  f_0606242C(0x48,0xa0e);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E184) void f_0605E184(void)
{
  s32 bs_arg = BS_BACK_OF(0x4000);   /* the Blacksmith mod: spoken to from behind the counter */
  x002_flag_set(0x137);
  x002_cutscene_begin();
  s1st_file_load_wait(0x1dc,0x6078000);
  x022_actor_turn_toward(0x47,7);
  x022_face_load(0x118);
  x022_portrait_open_face(0x118,0x2a,0x34,1,0x880);
  s1st_load_wait();
  x027_blacksmith(0xA35 | bs_arg);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E214) void f_0605E214(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x201);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    x002_prefetch_exit(1);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xc000;
    f_06060DE0(0x81,0x6063dfc);
    f_06060DE0(0x82,0x6063e5c);
    f_06060E58(0x81);
    iVar1 = f_06060D48(0x81);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    iVar1 = f_06060D48(0x82);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_flag_set(0x201);
    x022_actor_set_speed(7,0x20000,0x10000);
    x022_actor_set_anim(7,2);
    x022_actor_walk_to(7,0x700000,0x2800000);
    x022_actor_wait_move(7);
    x022_actor_set_anim(7,1);
    iVar1 = x002_flag_test(0xc6e);
    if (iVar1 == 0) {
      s1st_sound_cmd(0xf0);
      x002_flag_set(0x11a);
      s1st_wait_frames(2);
      s1st_sound_cmd(0x21b);
      x002_flag_set(0x101);
    }
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E364) void f_0605E364(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x203);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_06060DE0(0x83,0x6063e5c);
    f_06060E58(0x83);
    iVar1 = f_06060D48(0x83);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_flag_set(0x203);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E3E8) void f_0605E3E8(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x204);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_06060DE0(0x84,0x6063dfc);
    f_06060E58(0x84);
    iVar1 = f_06060D48(0x84);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_flag_set(0x204);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E46C) void f_0605E46C(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x206);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_06060DE0(0x80,0x6063dfc);
    f_06060E58(0x80);
    iVar1 = f_06060D48(0x80);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_flag_set(0x206);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E4F0) void f_0605E4F0(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x207);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_06060DE0(0x85,0x6063dfc);
    f_06060E58(0x85);
    iVar1 = f_06060D48(0x85);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_flag_set(0x207);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E574) void f_0605E574(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x207);
  if (iVar1 == 0) {
    x002_flag_set(0x138);
    x002_flag_set(0x137);
    x002_cutscene_begin();
    f_06060DE0(0x85,0x6063e5c);
    f_06060E58(0x85);
    iVar1 = f_06060D48(0x85);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_flag_set(0x207);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E5F8) undefined4 f_0605E5F8(void)
{
  int iVar1;
  code *pcVar2;
  dword a0;
  
  s1st_CD5C(0);
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 0) {
    s1st_DEC0(1);
    f_06062684();
    f_0605E750();
  }
  iVar1 = x002_flag_test(0xc67);
  if (iVar1 == 0) {
    a0 = 0x6062ebc;
  }
  else {
    a0 = 0x6062cdc;
  }
  x022_set_talk(a0);
  iVar1 = x002_flag_test(0xc68);
  if (iVar1 == 1) {
    pcVar2 = (code *)FN(0x0605E6F4);
  }
  else {
    pcVar2 = (code *)FN(0x0605E828);
  }
  (*pcVar2)();
  iVar1 = x022_actor_get(0x49);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x022_actor_get(0x4a);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x022_actor_get(0x4b);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x022_actor_get(0x4c);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x022_actor_get(0x4d);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  x002_flag_clear(0x201);
  x002_flag_clear(0x203);
  x002_flag_clear(0x204);
  x002_flag_clear(0x206);
  x002_flag_clear(0x207);
  return 0;
}

ORIG(0x0605E6F4) void f_0605E6F4(void)
{
  x002_cutscene_begin();
  x022_actor_run_script(0x3d,0x6062a1c);
  x022_actor_run_script(0x43,0x6062a1c);
  (*(volatile u8 *)0x06062BC6) = 2;
  x022_actor_turn_to(0x44,-0x4000);
  (*(volatile u8 *)0x06062BDE) = 0;
  x002_cutscene_end();
  return;
}

ORIG(0x0605E750) void f_0605E750(void)
{
  undefined2 *puVar1;
  
  x002_cutscene_begin();
  puVar1 = (*(u16 *volatile *)0x0603CA80);
  (*(volatile u8 *)0x06064E50) = 2;
  (*(u16 *volatile *)0x0603CA80)[1] = 0xba54;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(u16 *volatile *)0x0603CA80)[1];
  x022_camera_move(0xd10000,-1,0x2770000,0);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  s1st_sound_cmd(0x21e);
  x022_wait(0x1e);
  s1st_set_sys_byte(1,1);
  s1st_wait_frames(0x1e);
  s1st_sound_cmd(0x21e);
  s1st_set_sys_byte(1,0x1f);
  s1st_wait_frames(0x1e);
  x002_cutscene_end();
  return;
}

ORIG(0x0605E828) undefined4 f_0605E828(void)
{
  undefined4 uVar1;
  
  (*(code *)((u32)0x0602A330))();
  (*(code *)((u32)0x06070030))(((u32)0x060630F0),((s32)0x00278000));
  (*(code *)((u32)FN1ST(0x060120D8)))();
  (*(code *)((u32)0x0607006C))(((u32)0x06063078));
  uVar1 = (*(code *)((u32)0x0602A33C))();
  return uVar1;
}

ORIG(0x0605E874) void f_0605E874(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x972;
  iVar1 = x005_obj_create(0x1196,0x100000,0,0x10000);
  (*(volatile u32 *)0x0606403C) = iVar1;
  if (iVar1 != 0) {
    *(undefined4 *)(iVar1 + 0x1c) = 0;
    *(undefined4 *)(iVar1 + 0x20) = 0;
    *(undefined4 *)(iVar1 + 0x24) = 0;
    *(undefined1 *)(iVar1 + 0x5d) = 0;
    *(undefined1 *)((*(volatile u32 *)0x0606403C) + 0x61) = 0;
    *(byte *)((*(volatile u32 *)0x0606403C) + 0x62) = *(byte *)((*(volatile u32 *)0x0606403C) + 0x62) | 2;
    *(byte *)((*(volatile u32 *)0x0606403C) + 0x5c) = *(byte *)((*(volatile u32 *)0x0606403C) + 0x5c) | 0x40;
    x005_obj_set_script((*(volatile u32 *)0x0606403C),0x6062a7c);
  }
  (*(volatile u16 *)0x06064038) = 0;
  s1st_sound_cmd(0xf0);
  s1st_wait_frames(2);
  s1st_sound_cmd(0x21b);
  iVar1 = (*(volatile u32 *)0x0603CA80);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xba54;
  *(dword *)(iVar1 + 4) = 0xfe420000;
  x022_camera_move(0xd10000,-1,0x2770000,1);
  x022_actor_set_speed(7,0x40000,0x20000);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0xf00000,0x2900000);
  x022_actor_wait_move(7);
  x022_actor_set_anim(7,1);
  x022_actor_turn_to(7,-0x4000);
  x022_wait(0x28);
  f_0605F8DC();
  x022_actor_set_speed(0x1f,0x40000,0x20000);
  iVar1 = x022_actor_get(7);
  if (iVar1 != 0) {
    x022_actor_set_pos(0x1f,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
  }
  x022_actor_set_anim(0x1f,2);
  x022_actor_walk_to(0x1f,0xf00000,0x2700000);
  x022_actor_wait_move(0x1f);
  x022_actor_set_anim(0x1f,1);
  x022_actor_turn_to(0x1f,-0x4000);
  iVar1 = x022_actor_get(0x49);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  iVar1 = x022_actor_get(0x4a);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  iVar1 = x022_actor_get(0x4b);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  iVar1 = x022_actor_get(0x4c);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  iVar1 = x022_actor_get(0x4d);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  x022_wait(0x1e);
  x022_actors_face_each_other(7,0x1f);
  x022_wait(10);
  x022_say(0x1f,0x80);
  x022_actor_turn_to(7,-0x4000);
  x022_actor_turn_to(0x1f,-0x4000);
  x022_wait(0x14);
  x022_say(0x1f,0x80);
  x022_wait(10);
  x022_actors_face_each_other(7,0x1f);
  x022_wait(10);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_wait(10);
  x022_actor_turn_to(7,0x4000);
  x022_actor_turn_to(0x1f,0x4000);
  x022_wait(10);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x1300000,0x2900000);
  x022_actor_set_anim(0x1f,2);
  x022_actor_walk_to(0x1f,0x1300000,0x2700000);
  x022_actor_wait_move(0x1f);
  x022_actor_set_anim(0x1f,1);
  x022_actor_set_anim(7,1);
  f_06060DE0(0x81,0x6063e2c);
  f_06060DE0(0x82,0x6063e8c);
  f_06060E58(0x82);
  x022_wait(3);
  s1st_sound_cmd(0x21b);
  (*(volatile u8 *)0x06064E50) = 1;
  f_0605F7E0();
  s1st_DEC0(1);
  f_0605F7F4();
  x022_wait(10);
  x022_actor_balloon(7,0);
  x022_actor_balloon(0x1f,0);
  x022_actor_boing(7,2);
  x022_actor_boing(0x1f,2);
  x022_wait(0x1e);
  x022_actor_run_script_arg(7,-0x4000,0x6063568);
  x022_actor_run_script_arg(0x1f,-0x4000,0x6063568);
  x022_say(0x1f,0x80);
  x022_wait(5);
  x022_actor_run_script(7,0x6063248);
  x022_actor_run_script(0x1f,0x6063248);
  x022_actors_face_each_other(7,0x1f);
  x022_wait(0x14);
  x022_actor_turn_to(7,-0x4000);
  x022_actor_turn_to(0x1f,-0x4000);
  x022_actor_set_anim(7,2);
  x022_actor_walk_to(7,0x1100000,0x2900000);
  x022_actor_set_anim(0x1f,2);
  x022_actor_walk_to(0x1f,0x1100000,0x2700000);
  x022_actor_wait_move(0x1f);
  x022_actor_set_anim(0x1f,1);
  x022_actor_set_anim(7,1);
  x022_actor_set_pos(0x4a,0x500000,0x2800000);
  x022_actor_set_speed(0x4a,0xa0000,0x50000);
  x022_actor_set_anim(0x4a,2);
  x022_actor_walk_to(0x4a,0x900000,0x2800000);
  x022_actor_wait_move(0x4a);
  x022_actor_set_anim(0x4a,1);
  s1st_sound_cmd(0x33);
  x022_wait(10);
  x022_actor_balloon(7,0);
  x022_actor_balloon(0x1f,0);
  x022_actor_boing(7,2);
  x022_actor_boing(0x1f,2);
  x022_wait(0x1e);
  f_06060DE0(0x81,0x6063e8c);
  f_06060DE0(0x82,0x6063e2c);
  f_06060E58(0x82);
  s1st_wait_frames(2);
  s1st_sound_cmd(0xfb);
  f_0605F868();
  s1st_DEC0(0x10000);
  x022_wait(0x28);
  x022_say(7,0x80);
  x022_wait(10);
  x022_actor_set_anim(0x4a,3);
  x022_say(0x4a,0x80);
  x022_wait(3);
  s1st_sound_cmd(0x21b);
  (*(volatile u8 *)0x06064E50) = 2;
  f_0605F7E0();
  s1st_DEC0(1);
  f_0605F7F4();
  x022_actor_run_script(0x4b,0x606364c);
  x022_actor_run_script(0x4c,0x606364c);
  iVar1 = x022_actor_get(7);
  if (iVar1 != 0) {
    x022_actor_set_pos(0x4b,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
  }
  iVar1 = x022_actor_get(7);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x022_actor_get(0x1f);
  if (iVar1 != 0) {
    x022_actor_set_pos(0x4c,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
  }
  iVar1 = x022_actor_get(0x1f);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  x022_wait(0x3c);
  iVar1 = x022_actor_get(0x4b);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x022_actor_get(7);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  iVar1 = x022_actor_get(0x4c);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x022_actor_get(0x1f);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  x022_wait(0x14);
  x022_actor_set_anim(0x4a,3);
  x022_say(0x4a,0x200);
  s1st_sound_cmd(0x21b);
  iVar1 = x022_actor_get(0x4b);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  iVar1 = x022_actor_get(7);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x022_actor_get(0x4c);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  iVar1 = x022_actor_get(0x1f);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  x022_wait(0x3c);
  x022_actor_boing(0x4a,2);
  x022_actor_wait_script(0x4a);
  x022_say(0x4a,0x100);
  (*(volatile u8 *)0x06064E50) = 1;
  x022_actor_set_speed(0x4a,0x20000,0x10000);
  x022_actor_set_anim(0x4a,2);
  x022_actor_walk_to(0x4a,0xb00000,0x2800000);
  x022_actor_wait_move(0x4a);
  x022_actor_set_anim(0x4a,1);
  x022_wait(10);
  s1st_sound_cmd(0x21b);
  (*(volatile u8 *)0x06064E50) = 2;
  x022_wait(0x28);
  iVar1 = x022_actor_get(0x1f);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  iVar1 = x022_actor_get(0x4c);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  x022_wait(10);
  iVar1 = x022_actor_get(0x1f);
  if (iVar1 != 0) {
    x022_actor_set_pos(0x4d,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
  }
  iVar1 = x022_actor_get(0x4d);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  iVar1 = x022_actor_get(0x1f);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  x022_actor_set_anim(0x4d,1);
  x022_actor_wait_anim(0x4d);
  x022_wait(0x14);
  (*(volatile u16 *)0x06064038) = 1;
  s1st_task_add(FN(0x0605FB00),0x100);
  s1st_sound_cmd(0x21d);
  (*(volatile u32 *)0x06023AF4) = 0x28;
  x022_fade_color(0x10,0x10,0);
  s1st_fade_wait();
  x022_wait(0x50);
  x022_say(0x4a,0x80);
  x022_actor_set_anim(0x4a,2);
  x022_actor_walk_to(0x4a,0xd00000,0x2800000);
  x022_actor_wait_move(0x4a);
  x022_actor_set_anim(0x4a,1);
  x022_wait(10);
  s1st_sound_cmd(0x21b);
  (*(volatile u8 *)0x06064E50) = 3;
  x022_wait(0x1e);
  (*(volatile u16 *)0x06064038) = 3;
  s1st_sound_cmd(0x21d);
  x022_fade_color(0x20,0x20,0);
  s1st_fade_wait();
  x022_wait(0x3c);
  iVar1 = x022_actor_get(0x4b);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x022_actor_get(7);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  x022_actor_set_anim(0x4a,4);
  x022_say(0x4a,0x80);
  x022_actor_set_pos(0x20,0x2100000,0x2b00000);
  x022_actor_set_pos(0x49,0x2100000,0x2900000);
  x022_actor_set_pos(0x2b,0x2100000,0x2700000);
  x022_actor_set_pos(0x28,0x2100000,0x2500000);
  x022_wait(0x14);
  x022_say(0x2b,0x80);
  (*(volatile u16 *)0x06064038) = 4;
  s1st_sound_cmd(0xfb);
  f_0605F868();
  s1st_DEC0(0x10000);
  (*(volatile u32 *)0x06023AF4) = 10;
  x022_fade_color(0,0,0);
  x022_actor_balloon(0x4a,0);
  x022_actor_boing(0x4a,2);
  x022_wait(0x14);
  iVar1 = x022_actor_get(0x1f);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  iVar1 = x022_actor_get(0x4d);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = (*(volatile u32 *)0x0603CA80);
  *(word *)((*(volatile u32 *)0x0603CA80) + 0x14) = 0x4000;
  *(word *)(iVar1 + 2) = 0x3d34;
  x022_camera_move(0x2170000,-1,0x2800000,1);
  x022_camera_wait();
  x022_wait(0x1e);
  x022_actor_boing(0x28,2);
  x022_actor_wait_script(0x28);
  x022_say(0x28,0x80);
  x022_actor_boing(0x20,2);
  x022_actor_wait_script(0x20);
  x022_say(0x20,0x80);
  x022_say(7,0x80);
  x022_say(0x1f,0x80);
  x022_wait(10);
  x022_actor_boing(0x49,2);
  x022_actor_wait_script(0x49);
  x022_say(0x49,0x80);
  x022_wait(0x14);
  x022_say(0x4a,0x100);
  x022_wait(10);
  x022_actor_boing(0x2b,2);
  x022_actor_wait_script(0x2b);
  x022_say(0x2b,0x80);
  x022_wait(0xf);
  x022_say(0x4a,0x200);
  x022_actor_boing(0x20,2);
  x022_actor_wait_script(0x20);
  x022_say(0x20,0x80);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xba54;
  x022_camera_move(0xd10000,-1,0x2770000,1);
  x022_camera_wait();
  x022_wait(0x1e);
  x022_actor_set_anim(0x4a,4);
  x022_actor_wait_anim(0x4a);
  iVar1 = x022_actor_get(0x4a);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
  x022_actor_set_anim(0x4a,2);
  x022_actor_walk_to(0x4a,0xb00000,0x2800000);
  x022_actor_wait_move(0x4a);
  x022_actor_set_anim(0x4a,1);
  x022_wait(1);
  iVar1 = x022_actor_get(0x4a);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
  x022_actors_face_each_other(7,0x1f);
  x022_wait(0x14);
  x022_actor_turn_to(7,-0x4000);
  x022_actor_turn_to(0x1f,-0x4000);
  x022_actor_boing(0x4a,2);
  x022_actor_wait_script(0x4a);
  x022_wait(10);
  iVar1 = x022_actor_get(0x4a);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
  x022_actor_set_anim(0x4a,2);
  x022_actor_walk_to(0x4a,0x900000,0x2800000);
  x022_actor_wait_move(0x4a);
  x022_actor_set_anim(0x4a,1);
  x022_wait(1);
  iVar1 = x022_actor_get(0x4a);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
  x022_wait(0x14);
  x022_actor_boing(0x1f,2);
  x022_actor_wait_script(0x1f);
  x022_actor_set_anim(0x1f,4);
  x022_say(0x1f,0x80);
  x022_wait(10);
  x022_actor_boing(0x4a,2);
  x022_actor_wait_script(0x4a);
  x022_wait(10);
  f_06060DE0(0x81,0x6063dfc);
  f_06060DE0(0x82,0x6063e5c);
  f_06060E58(0x82);
  s1st_sound_cmd(0x21b);
  (*(volatile u8 *)0x06064E50) = 2;
  f_0605F7E0();
  s1st_DEC0(1);
  f_0605F7F4();
  x022_wait(0x1e);
  x022_say(0x4a,0x100);
  x022_wait(10);
  s1st_sound_cmd(0x21b);
  (*(volatile u8 *)0x06064E50) = 3;
  x022_wait(0x1e);
  iVar1 = x022_actor_get(7);
  if (iVar1 != 0) {
    x022_actor_set_pos(0x4b,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
  }
  iVar1 = x022_actor_get(0x4b);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  iVar1 = x022_actor_get(7);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x022_actor_get(0x1f);
  if (iVar1 != 0) {
    x022_actor_set_pos(0x4c,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
  }
  iVar1 = x022_actor_get(0x4c);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  iVar1 = x022_actor_get(0x1f);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  x022_wait(0x3c);
  x022_actor_set_anim(0x4a,4);
  x022_say(0x4a,0x100);
  (*(volatile u8 *)0x06064E50) = 2;
  x022_wait(0x1e);
  x022_say(7,0x80);
  x022_say(0x4a,0x200);
  iVar1 = x022_actor_get(0x4a);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
  x022_actor_set_anim(0x4a,2);
  x022_actor_walk_to(0x4a,0x700000,0x2800000);
  x022_actor_wait_move(0x4a);
  x022_actor_set_anim(0x4a,1);
  x022_wait(1);
  iVar1 = x022_actor_get(0x4a);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
  x022_wait(0x14);
  s1st_sound_cmd(0x21b);
  (*(volatile u8 *)0x06064E50) = 3;
  x022_say(0x4a,0x100);
  x022_wait(0x14);
  (*(volatile u8 *)0x06064E50) = 2;
  x022_actor_boing(0x1f,2);
  x022_actor_wait_script(0x1f);
  x022_say(0x1f,0x80);
  s1st_sound_cmd(0x21b);
  (*(volatile u8 *)0x06064E50) = 3;
  x022_wait(0x28);
  x022_actor_set_anim(0x4a,3);
  x022_actor_wait_anim(0x4a);
  x022_say(0x4a,0x100);
  x022_wait(10);
  s1st_sound_cmd(0x21b);
  x022_wait(0x3c);
  x022_actor_set_anim(0x4a,4);
  x022_actor_wait_anim(0x4a);
  x022_say(0x4a,0x80);
  x022_wait(0x14);
  iVar1 = x022_actor_get(0x4a);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
  x022_actor_set_anim(0x4a,2);
  x022_actor_walk_to(0x4a,0x500000,0x2800000);
  x022_actor_wait_move(0x4a);
  x022_actor_set_anim(0x4a,1);
  x022_wait(1);
  iVar1 = x022_actor_get(0x4a);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
  f_06060DE0(0x81,0x6063e8c);
  f_06060DE0(0x82,0x6063e2c);
  f_06060E58(0x82);
  s1st_sound_cmd(0);
  s1st_sound_cmd(0xfb);
  f_0605F868();
  s1st_DEC0(0x10000);
  x022_wait(0x19);
  iVar1 = x022_actor_get(7);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  x022_actor_set_pos(0x4b,0x10000000,0x10000000);
  iVar1 = x022_actor_get(0x1f);
  *(undefined1 *)(iVar1 + 0x5c) = 1;
  x022_actor_set_pos(0x4c,0x10000000,0x10000000);
  x022_wait(0xf);
  x022_actors_face_each_other(7,0x1f);
  x022_wait(0x14);
  x022_actor_set_speed(0x20,0x40000,0x20000);
  x022_actor_set_speed(0x49,0x40000,0x20000);
  x022_actor_set_speed(0x2b,0x40000,0x20000);
  x022_actor_set_speed(0x28,0x40000,0x20000);
  x022_actor_walk_to(0x20,0x1500000,0x2b00000);
  x022_actor_walk_to(0x49,0x1500000,0x2900000);
  x022_actor_walk_to(0x2b,0x1500000,0x2700000);
  x022_actor_walk_to(0x28,0x1500000,0x2500000);
  x022_actor_wait_move(0x28);
  x022_camera_set_speed(0x20000,0x10000);
  x022_camera_move(0x1190000,-1,0x2770000,1);
  x022_actor_turn_to(7,0x4000);
  x022_actor_turn_to(0x1f,0x4000);
  x022_actor_boing(0x20,1);
  x022_actor_wait_script(0x20);
  x022_wait(10);
  x022_say(0x20,0x80);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_wait(10);
  x022_actor_boing(0x28,1);
  x022_actor_wait_script(0x28);
  x022_actor_turn_toward(0x28,0x2b);
  x022_say(0x28,0x80);
  x022_actor_turn_toward(0x2b,0x28);
  x022_wait(0xf);
  x022_say(0x2b,0x80);
  x022_actor_boing(0x1f,2);
  x022_actor_wait_script(0x1f);
  x022_wait(10);
  x022_actor_turn_toward(0x1f,7);
  x022_say(0x1f,0x80);
  x022_wait(0xf);
  x022_actor_boing(0x49,2);
  x022_actor_wait_script(0x49);
  x022_say(0x49,0x80);
  x022_actor_turn_toward(7,0x49);
  x022_wait(10);
  x022_say(0x49,0x80);
  x022_actor_set_anim(7,3);
  x022_actor_wait_anim(7);
  x022_wait(0xf);
  x022_actor_run_script(0x1f,0x6063100);
  x022_actor_run_script(0x20,0x6063100);
  x022_actor_run_script(0x49,0x6063100);
  x022_actor_run_script(0x2b,0x6063100);
  x022_actor_run_script(0x28,0x6063100);
  x022_actor_wait_script(0x28);
  x002_play_scene_music();
  f_0605F9F0();
  x022_actor_set_pos(0x4a,0x10000000,0x10000000);
  iVar1 = x022_actor_get(0x4a);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  x022_actor_set_pos(0x4d,0x10000000,0x10000000);
  iVar1 = x022_actor_get(0x49);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x022_actor_get(0x4a);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x022_actor_get(0x4b);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x022_actor_get(0x4c);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x022_actor_get(0x4d);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  x002_cutscene_end();
  x002_flag_set(0xc68);
  f_0605E6F4();
  return;
}

ORIG(0x0605F7E0) undefined4 f_0605F7E0(void)
{
  undefined4 pipe_r0;
  
  pipe_r0 = ((s32 (*)())s1st_set_sys_byte)(1,9);
  return pipe_r0;
}

ORIG(0x0605F7F4) void f_0605F7F4(void)
{
  s1st_set_sys_byte(1,9);
  s1st_wait_frames(2);
  s1st_set_sys_byte(1,8);
  s1st_wait_frames(2);
  s1st_set_sys_byte(1,7);
  s1st_wait_frames(2);
  s1st_set_sys_byte(1,6);
  s1st_wait_frames(2);
  s1st_set_sys_byte(1,5);
  s1st_wait_frames(2);
  s1st_set_sys_byte(1,4);
  s1st_wait_frames(2);
  s1st_set_sys_byte(1,3);
  s1st_wait_frames(2);
  s1st_set_sys_byte(1,2);
  s1st_wait_frames(2);
  s1st_set_sys_byte(1,1);
  s1st_wait_frames(2);
  return;
}

ORIG(0x0605F868) void f_0605F868(void)
{
  s1st_set_sys_byte(1,1);
  s1st_wait_frames(2);
  s1st_set_sys_byte(1,2);
  s1st_wait_frames(2);
  s1st_set_sys_byte(1,3);
  s1st_wait_frames(2);
  s1st_set_sys_byte(1,4);
  s1st_wait_frames(2);
  s1st_set_sys_byte(1,5);
  s1st_wait_frames(2);
  s1st_set_sys_byte(1,6);
  s1st_wait_frames(2);
  s1st_set_sys_byte(1,7);
  s1st_wait_frames(2);
  s1st_set_sys_byte(1,8);
  s1st_wait_frames(2);
  s1st_set_sys_byte(1,9);
  s1st_wait_frames(2);
  return;
}

ORIG(0x0605F8DC) void f_0605F8DC(void)
{
  x022_actor_run_script(0x3d,0x6063248);
  x022_actor_run_script(0x3e,0x6063248);
  x022_actor_run_script(0x3f,0x6063248);
  x022_actor_run_script(0x40,0x6063248);
  x022_actor_run_script(0x41,0x6063248);
  x022_actor_run_script(0x42,0x6063248);
  x022_actor_run_script(0x43,0x6063248);
  x022_actor_run_script(0x44,0x6063248);
  x022_actor_run_script(0x45,0x6063248);
  x022_actor_run_script(0x46,0x6063248);
  x022_actor_run_script(0x47,0x6063248);
  x022_actor_run_script(0x48,0x6063248);
  x022_actor_set_anim(0x3d,0);
  x022_actor_set_anim(0x3e,0);
  x022_actor_set_anim(0x3f,0);
  x022_actor_set_anim(0x40,0);
  x022_actor_set_anim(0x41,0);
  x022_actor_set_anim(0x42,0);
  x022_actor_set_anim(0x43,0);
  x022_actor_set_anim(0x44,0);
  x022_actor_set_anim(0x45,0);
  x022_actor_set_anim(0x46,0);
  x022_actor_set_anim(0x47,0);
  x022_actor_set_anim(0x48,0);
  x022_actor_run_script(0x3d,0x606364c);
  x022_actor_run_script(0x3e,0x606364c);
  x022_actor_run_script(0x3f,0x606364c);
  x022_actor_run_script(0x40,0x606364c);
  x022_actor_run_script(0x41,0x606364c);
  x022_actor_run_script(0x42,0x606364c);
  x022_actor_run_script(0x43,0x606364c);
  x022_actor_run_script(0x44,0x606364c);
  x022_actor_run_script(0x45,0x606364c);
  x022_actor_run_script(0x46,0x606364c);
  x022_actor_run_script(0x47,0x606364c);
  x022_actor_run_script(0x48,0x606364c);
  x022_actor_turn_to(0x43,-0x4000);
  x022_actor_turn_to(0x44,-0x4000);
  return;
}

ORIG(0x0605F9F0) void f_0605F9F0(void)
{
  x022_actor_run_script(0x3d,0x6063248);
  x022_actor_run_script(0x3e,0x6063248);
  x022_actor_run_script(0x3f,0x6063248);
  x022_actor_run_script(0x40,0x6063248);
  x022_actor_run_script(0x41,0x6063248);
  x022_actor_run_script(0x42,0x6063248);
  x022_actor_run_script(0x43,0x6063248);
  x022_actor_run_script(0x44,0x6063248);
  x022_actor_run_script(0x45,0x6063248);
  x022_actor_run_script(0x46,0x6063248);
  x022_actor_run_script(0x47,0x6063248);
  x022_actor_run_script(0x48,0x6063248);
  x022_actor_set_anim(0x3d,1);
  x022_actor_set_anim(0x3e,1);
  x022_actor_set_anim(0x3f,1);
  x022_actor_set_anim(0x40,1);
  x022_actor_set_anim(0x41,1);
  x022_actor_set_anim(0x42,1);
  x022_actor_set_anim(0x43,1);
  x022_actor_set_anim(0x44,1);
  x022_actor_set_anim(0x45,1);
  x022_actor_set_anim(0x46,1);
  x022_actor_set_anim(0x47,1);
  x022_actor_set_anim(0x48,1);
  x022_actor_run_script(0x3d,0x606325c);
  x022_actor_run_script(0x3e,0x606324c);
  x022_actor_run_script(0x3f,0x606324c);
  x022_actor_run_script(0x40,0x606324c);
  x022_actor_run_script(0x41,0x606324c);
  x022_actor_run_script(0x42,0x606324c);
  x022_actor_run_script(0x43,0x606324c);
  x022_actor_run_script(0x44,0x606324c);
  x022_actor_run_script(0x45,0x606324c);
  x022_actor_run_script(0x46,0x606324c);
  x022_actor_run_script(0x47,0x606324c);
  x022_actor_run_script(0x48,0x606324c);
  x022_actor_turn_to(0x43,0);
  return;
}

ORIG(0x0605FB00) void f_0605FB00(void)
{
  word wVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = (*(volatile u32 *)0x0606403C);
  switch((*(volatile u16 *)0x06064038)) {
  case 1:
    iVar3 = x022_actor_get(0x1f);
    *(undefined4 *)((*(volatile u32 *)0x0606403C) + 0xc) = *(undefined4 *)(iVar3 + 0xc);
    iVar3 = x022_actor_get(0x1f);
    *(dword *)((*(volatile u32 *)0x0606403C) + 0x10) = *(int *)(iVar3 + 0x10) - 0x3a0000;
    iVar2 = x022_actor_get(0x1f);
    iVar3 = (*(volatile u32 *)0x0606403C);
    *(dword *)((*(volatile u32 *)0x0606403C) + 0x14) = *(int *)(iVar2 + 0x14) - 0x60000;
    *(dword *)(iVar3 + 0x3c) = 0x80000000;
    *(dword *)(iVar3 + 0x40) = 0x80000000;
    *(dword *)(iVar3 + 0x44) = 0x80000000;
    (*(volatile u16 *)0x06064038) = 2;
    break;
  case 2:
    *(int *)((*(volatile u32 *)0x0606403C) + 0x1c) = *(int *)((*(volatile u32 *)0x0606403C) + 0x1c) + 0x400;
    *(int *)(iVar3 + 0x20) = *(int *)(iVar3 + 0x20) + 0x400;
    *(int *)(iVar3 + 0x24) = *(int *)(iVar3 + 0x24) + 0x400;
    wVar1 = 0x3fff;
    iVar3 = *(int *)(iVar3 + 0x1c);
    goto LAB_0605fba2;
  case 3:
    *(int *)((*(volatile u32 *)0x0606403C) + 0x1c) = *(int *)((*(volatile u32 *)0x0606403C) + 0x1c) + 0x400;
    *(int *)(iVar3 + 0x20) = *(int *)(iVar3 + 0x20) + 0x400;
    *(int *)(iVar3 + 0x24) = *(int *)(iVar3 + 0x24) + 0x400;
    iVar3 = *(int *)(iVar3 + 0x1c);
    wVar1 = 0x7fff;
LAB_0605fba2:
    if ((short)wVar1 < iVar3) {
      (*(volatile u16 *)0x06064038) = 0;
    }
    break;
  case 4:
    *(int *)((*(volatile u32 *)0x0606403C) + 0x1c) = *(int *)((*(volatile u32 *)0x0606403C) + 0x1c) + -0x800;
    *(int *)(iVar3 + 0x20) = *(int *)(iVar3 + 0x20) + -0x800;
    *(int *)(iVar3 + 0x24) = *(int *)(iVar3 + 0x24) + -0x800;
    if (*(int *)(iVar3 + 0x1c) < 0x1000) {
      *(dword *)(iVar3 + 0xc) = 0x10000;
      *(dword *)(iVar3 + 0x14) = 0x10000;
      *(dword *)(iVar3 + 0x3c) = 0x80000000;
      *(dword *)(iVar3 + 0x44) = 0x80000000;
      *(undefined1 *)(iVar3 + 0x5c) = 0;
      s1st_task_remove(FN(0x0605FB00));
    }
  }
  return;
}

ORIG(0x0606149C) void f_0606149C(int param_1,int param_2)
{
  if ((*(volatile u32 *)0x06063FB0) != 0) {
    x003_window_close_se((*(volatile u32 *)0x06063FB0));
    (*(volatile u32 *)0x06063FB0) = 0;
  }
  (*(volatile u32 *)0x06063FB0) = x003_window_open_se(param_1,param_2,0x54,0x1c,0);
  x003_print_msg(0xa08,(*(volatile u32 *)0x06063FB0),0,-1);
  x003_print_msg(0xa09,(*(volatile u32 *)0x06063FB0),0x48,0xf);
  x003_print_number(*(int *)((*(volatile u32 *)0x0602A054) + 0xc),6,(*(volatile u32 *)0x06063FB0),8,0xf);
  return;
}

ORIG(0x06061970) undefined4 f_06061970(int param_1)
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
  (*(code *)0x28c048)(0xa05,0xa05);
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
  f_06061548(1);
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
          x003_msg_window((*(volatile u32 *)0x06066100) + 4,0x57,0x14,0x81);
          x003_msg_arg_set(iVar6,2);
          x003_msg_window((*(volatile u32 *)0x06066100) + 7,0x57,0x14,0x81);
          iVar9 = x002_get_unit_record(param_1);
          *(undefined2 *)(iVar9 + iVar5 * 2 + 0x2c) = 0;
          x002_depot_add(a1);
          f_06061470(-(uint)(uVar2 >> 2));
          break;
        }
        x003_msg_window((*(volatile u32 *)0x06066100) + 4,0x57,0x14,0x81);
        x003_msg_arg_set(iVar6,2);
        x003_msg_window((*(volatile u32 *)0x06066100) + 5,0x57,0x14,0x81);
        while( true ) {
          iVar9 = (*(code *)0x28c018)(1,0,uVar1 & 0x1ff);
          x003_windows_close_all();
          if (iVar9 == -1) {
            (*(code *)0x28c024)(1);
            x003_msg_window((*(volatile u32 *)0x06066100) + 6,0x57,0x14,0x81);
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
      f_06061470(-(uint)(uVar2 >> 2));
    }
    iVar5 = iVar5 + 1;
  } while (iVar5 < 2);
  iVar5 = x002_get_unit_record(param_1);
  *(undefined1 *)(iVar5 + 0xa6) = 0;
  x002_unit_recalc(param_1);
  s1st_sound_cmd(0x101);
  f_0606149C(0xf0,0x98);
  x003_msg_arg_set(param_1,1);
  s1st_jingle_wait();
  x003_msg_window((*(volatile u32 *)0x06066100) + 3,0x57,0x14,0x81);
  return 0;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-04: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_09D0C ((s32 (*)())FN1ST(0x06009D0C))
#define s1st_A234 ((s32 (*)())0x0600A234)
#define s1st_D108 ((s32 (*)())FN1ST(0x0600D108))
#define s1st_E590 ((s32 (*)())FN1ST(0x0600E590))
#define f_0605FE00 ((s32 (*)())FN(0x0605FE00))
#define f_0605FE70 ((s32 (*)())FN(0x0605FE70))
#define f_060609B4 ((s32 (*)())FN(0x060609B4))
#define f_06060A34 ((s32 (*)())FN(0x06060A34))
#define f_06061078 ((s32 (*)())FN(0x06061078))
int f_0605E0A4(void);
int f_0605E114(void);
void f_0605FC24(void);

ORIG(0x0605E0A4) int f_0605E0A4(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x45,7);
  s1st_file_load(0x1d8,0x6078000);
  s1st_load_wait();
  x033_set_class(0x45,10,0x9aa,0x9a1);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E114) int f_0605E114(void)
{
  int iVar1;
  
  x002_flag_set(0x137);
  x002_cutscene_begin();
  x022_actor_turn_toward(0x46,7);
  s1st_file_load(0x1d8,0x6078000);
  s1st_load_wait();
  x033_level_to(0x46,0x6e,0x9d7,0x9a1);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605FC24) void f_0605FC24(void)
{
  (*(u8 *volatile *)0x06064E54) = (byte *)*(*(u32 *volatile *)0x00290000);
  if ((((int)(char)*(*(u8 *volatile *)0x06064E54) & 2U) == 0) || (((int)(char)*(*(u8 *volatile *)0x06064E54) & 0x80U) != 0)) {
    (*(volatile u32 *)0x06064244) = 0x29210c;
    (*(volatile u16 *)0x06064240) = (*(volatile u16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)0x06064244) = 0x60a000c;
    (*(volatile u16 *)0x06064240) = (*(volatile u16 *)0x060A0008);
  }
  f_060609B4();
  f_06060A34(0x60631a8);
  f_06061078((int)(char)*(undefined2 *)(*(int *)((*(u8 *volatile *)0x06064E54) + 0xc) + 0xc));
  *(*(u8 *volatile *)0x06064E54) = *(*(u8 *volatile *)0x06064E54) & 0xf7;
  s1st_09D0C(1,3);
  s1st_DEC0(0x10000);
  (*(volatile u8 *)0x06064E50) = 0;
  s1st_E590(0x43);
  s1st_set_sys_byte(1,0x15);
  s1st_A234(0,0);
  s1st_D108(1,0xe);
  f_0605FE70(0x11,8,0xf);
  f_0605FE00(0,0,0);
  return;
}

