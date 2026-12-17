/* X1SUWAN.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"
#include "rogan_joins.h"    /* OPT_ROGAN_JOINS: ROGAN_ABSENT (the joined flag hides him as flag 0x518 clear does) */

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_0CE84 ((s32 (*)())FN1ST(0x0600CE84))
#define x022_actor_balloon ((s32 (*)())0x06070474)
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_0605EEFC ((s32 (*)())FN(0x0605EEFC))
#define f_0605EFF4 ((s32 (*)())FN(0x0605EFF4))
#define f_060606E4 ((s32 (*)())FN(0x060606E4))
#define f_0606077C ((s32 (*)())FN(0x0606077C))
#define f_060607F4 ((s32 (*)())FN(0x060607F4))
#define f_06060F10 ((s32 (*)())FN(0x06060F10))
#define f_0606133C ((s32 (*)())FN(0x0606133C))
#define f_06062354 ((s32 (*)())FN(0x06062354))
int f_0605E078(void);
undefined4 f_0605E0AC(void);
void f_0605E10C(void);
void f_0605E14C(void);
void f_0605E1D0(void);
void f_0605E2C8(void);
void f_0605ED80(undefined1 param_1,undefined4 param_2,undefined4 param_3,char param_4);
void f_0605F01C(int param_1);
void f_0605F140(void);
void f_0605F1E0(void);
void f_0605F330(void);
void f_0605F400(void);
void f_0605F4F0(void);
int f_0605F538(void);
int f_0605F560(void);
void f_0605F588(void);
void f_0605F5F0(void);
void f_0605F658(void);
int f_0605F6C0(void);
void f_0605F6E8(void);
void f_0605F758(void);
void f_0605F7C8(void);
void f_0605F808(void);
void f_0605F8C0(void);
undefined4 f_0605F948(void);
undefined4 f_0605F960(void);
void f_060611BC(int param_1,dword param_2);
void f_06061274(uint param_1,short param_2,short param_3);
int f_06061560(int param_1);

ORIG(0x0605E078) int f_0605E078(void)
{
  int iVar1;
  
  (*(volatile u32 *)0x06023B04) = 0x99f;
  x022_say(-1,0x80);
  iVar1 = x002_flag_clear(0x141);
  return iVar1;
}

ORIG(0x0605E0AC) undefined4 f_0605E0AC(void)
{
  f_0605F7C8();
  f_0605EFF4((s8)((int)(char)*(undefined2 *)((*(volatile u32 *)0x0602A054) + 0x12)));
  f_0605E14C();
  f_0605E10C();
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 3) {
    f_0605E2C8();
  }
  (*(volatile u8 *)0x060B86A3) = 0x31;
  return 0;
}

ORIG(0x0605E10C) void f_0605E10C(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x518);
  ROGAN_ABSENT(iVar1);
  if (iVar1 == 0) {
    x002_cutscene_begin();
    x022_actor_set_pos(0x3f,0x10000000,0x10000000);
    iVar1 = x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E14C) void f_0605E14C(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x908);
  if (iVar1 != 0) {
    x002_cutscene_begin();
    x022_actor_set_anim(0x4d,2);
    iVar1 = x022_actor_get(0x4d);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
    x022_actor_walk_to(0x4d,0x5500000,0x3500000);
    x022_actor_wait_move(0x4d);
    x022_actor_set_anim(0x4d,1);
    x022_actor_turn_to(0x4d,0x6000);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E1D0) void f_0605E1D0(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x4d,0x14);
  iVar1 = x002_flag_test(0x908);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x998;
    x002_flag_set(0x908);
    x022_say(0x4d,0x80);
    x022_actor_walk_to(0x14,0x5500000,0x3300000);
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x999;
    x022_say(0x4d,0x80);
  }
  x002_cutscene_end();
  f_0605E14C();
  return;
}

ORIG(0x0605E2C8) void f_0605E2C8(void)
{
  u32 pipe_frame[36];   /* the stack locals at Ghidra's offsets */
  int iVar1;
  
  (*(undefined2 *)((u8 *)pipe_frame + 0x0)) = 0x15;
  (*(undefined2 *)((u8 *)pipe_frame + 0x2)) = 1;
  (*(undefined2 *)((u8 *)pipe_frame + 0x4)) = 0xffff;
  f_06062354(((undefined1 *)((u8 *)pipe_frame + 0x8)),0x605e268,8);
  iVar1 = x002_flag_test(0x907);
  if (iVar1 == 0) {
    x002_flag_set(0x907);
    x002_cutscene_begin();
    x022_load_char_sprites((int)&(*(undefined2 *)((u8 *)pipe_frame + 0x0)),0x27ff00);
    x002_flag_set(0x113);
    x002_flag_set(0x10f);
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    /* (17 Dec 2026, sycl2) the Synchronology (SYC8 "A)": the games' own start cards after its chapter 4 left out, until its
     * order has chapters after 4): no S2 "Chapter 6" card here; flags 0x113 and 0x10F are cleared below as before */
    if (!bank_sync_on()) f_06060F10(6,0);
    (*(volatile u16 *)0x060FFDA0) = 0x2024;
    x002_flag_clear(0x113);
    x002_flag_clear(0x10f);
    s1st_load_wait();
    x022_actors_add((int)((undefined1 *)((u8 *)pipe_frame + 0x8)));
    iVar1 = x022_actor_get(0x4e);
    *(undefined1 *)(iVar1 + 0x5c) = 1;
    iVar1 = x022_actor_get(0x4f);
    *(undefined1 *)(iVar1 + 0x5c) = 1;
    iVar1 = x022_actor_get(0x50);
    *(undefined1 *)(iVar1 + 0x5c) = 1;
    x022_actor_set_pos(0x4e,0x5c00000,0x5300000);
    x022_actor_set_pos(0x4f,0x5e00000,0x5200000);
    x022_actor_set_pos(0x50,0x5a00000,0x5200000);
    x022_actor_turn_to(0x4e,0);
    x022_actor_turn_to(0x4f,0);
    x022_actor_turn_to(0x50,0);
    x022_camera_follow(0x4e,0);
    s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
    s1st_fade_wait();
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xa000;
    x022_wait(0x14);
    (*(volatile u32 *)0x06023B04) = 0x966;
    x022_actor_boing(0x4e,1);
    x022_actor_wait_script(0x4e);
    x022_say(0x4e,0x80);
    x022_actor_set_anim(0x3e,4);
    x022_actor_wait_anim(0x3e);
    x022_say(0x3e,0x80);
    x022_actor_turn_toward(0x4f,0x4e);
    x022_say(0x4f,0x80);
    x022_actor_boing(0x50,1);
    x022_actor_wait_script(0x50);
    x022_actor_turn_toward(0x50,0x4e);
    x022_wait(0x14);
    x022_actor_turn_toward(0x4e,0x50);
    x022_actor_set_anim(0x4e,3);
    x022_actor_wait_anim(0x4e);
    x022_say(0x4e,0x80);
    x022_actor_boing(0x50,1);
    x022_actor_wait_script(0x50);
    x022_actor_set_anim(0x50,4);
    x022_actor_wait_anim(0x50);
    x022_say(0x50,0x80);
    x022_actor_boing(0x4e,1);
    x022_actor_wait_script(0x4e);
    x022_actor_set_anim(0x4e,3);
    x022_actor_wait_anim(0x4e);
    x022_actor_boing(0x4f,3);
    x022_actor_boing(0x50,3);
    x022_actor_boing(0x4e,1);
    x022_actor_wait_script(0x4e);
    x022_actor_turn_toward(0x4e,0x3d);
    x022_actor_set_anim(0x4e,4);
    x022_actor_wait_anim(0x4e);
    x022_say(0x4e,0x80);
    x022_wait(10);
    x022_actor_boing(0x4e,1);
    x022_actor_wait_script(0x4e);
    x022_actor_set_anim(0x4e,4);
    x022_actor_wait_anim(0x4e);
    x022_say(0x4e,0x80);
    x022_actor_set_anim(0x3d,3);
    x022_actor_wait_anim(0x3d);
    x022_say(0x3d,0x80);
    x022_actor_boing(0x4f,1);
    x022_actor_boing(0x50,1);
    x022_actor_boing(0x4e,1);
    x022_actor_wait_script(0x4e);
    x022_actor_set_anim(0x4e,3);
    x022_actor_wait_anim(0x4e);
    x022_actor_set_anim(0x4f,3);
    x022_actor_set_anim(0x50,3);
    x022_actor_wait_anim(0x50);
    x022_actor_set_anim(0x3d,4);
    x022_actor_wait_anim(0x3d);
    x022_say(0x3d,0x80);
    x022_actor_set_anim(0x3e,3);
    x022_actor_wait_anim(0x3e);
    x022_say(0x3e,0x80);
    x022_actor_boing(0x4f,1);
    x022_actor_boing(0x50,1);
    x022_actor_boing(0x4e,1);
    x022_actor_wait_script(0x4e);
    x022_actor_boing(0x14,1);
    x022_actor_wait_script(0x14);
    x022_actor_turn_toward(0x14,0x51);
    x022_wait(0x10);
    x022_actor_turn_toward(0x51,0x14);
    x022_actor_set_anim(0x51,4);
    x022_actor_wait_anim(0x51);
    x022_say(0x51,0x80);
    x022_actor_boing(0x14,1);
    x022_actor_wait_script(0x14);
    x022_actor_turn_toward(0x14,0x3d);
    x022_actor_turn_toward(0x3d,0x14);
    x022_say(0x3d,0x80);
    x022_actor_boing(0x14,1);
    x022_actor_wait_script(0x14);
    x022_actor_set_anim(0x3d,3);
    x022_actor_wait_anim(0x3d);
    x022_camera_follow(0x14,1);
    x022_say_keep(0x3d,0x80);
    iVar1 = x022_ask_yes_no(0x14,0);
    if (iVar1 == 0) {
      x002_flag_set(0x909);
      (*(volatile u32 *)0x06023B04) = 0x973;
    }
    else {
      (*(volatile u32 *)0x06023B04) = 0x974;
    }
    x022_camera_follow(0x52,1);
    x022_say(0x3d,0x80);
    (*(volatile u32 *)0x06023B04) = 0x975;
    x022_actor_turn_toward(0x3d,0x4e);
    x022_actor_set_anim(0x3d,4);
    x022_actor_wait_anim(0x3d);
    x022_say(0x3d,0x80);
    x022_actor_boing(0x4e,1);
    x022_actor_wait_script(0x4e);
    x022_actor_set_anim(0x4e,2);
    x022_actor_walk_to(0x4e,0x5c00000,0x5100000);
    x022_actor_wait_move(0x4e);
    x022_actor_set_anim(0x4e,1);
    x022_actor_turn_toward(0x4f,0x4e);
    x022_actor_turn_toward(0x50,0x4e);
    x022_actor_boing(0x4e,1);
    x022_actor_wait_script(0x4e);
    x022_actor_turn_toward(0x4e,0x3d);
    x022_actor_set_anim(0x4e,4);
    x022_actor_wait_anim(0x4e);
    x022_say(0x4e,0x80);
    x022_wait(0x10);
    x022_actor_boing(0x3e,1);
    x022_actor_wait_script(0x3e);
    x022_actor_turn_toward(0x3e,0x3d);
    x022_wait(0x28);
    x022_actor_turn_toward(0x3e,0x4e);
    x022_actor_set_anim(0x3e,4);
    x022_actor_wait_anim(0x3e);
    x022_say(0x3e,0x80);
    x022_actor_boing(0x4e,1);
    x022_actor_wait_script(0x4e);
    x022_actor_set_anim(0x4e,4);
    x022_actor_wait_anim(0x4e);
    x022_say(0x4e,0x80);
    x022_actor_turn_to(0x4e,-0x8000);
    x022_wait(0x14);
    f_0606077C(0x127,0x60623a0);
    f_0606077C(0x128,0x60623d4);
    x022_actor_set_anim(0x4e,2);
    x022_actor_walk_to(0x4e,0x5c00000,0x4900000);
    x022_wait(5);
    x022_actor_set_anim(0x4f,2);
    x022_actor_walk_to(0x4f,0x5b00000,0x4900000);
    x022_actor_set_anim(0x50,2);
    x022_actor_walk_to(0x50,0x5d00000,0x4900000);
    x022_camera_follow(0x14,1);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xe000;
    x022_actor_wait_move(0x50);
    x022_actor_set_pos(0x4e,0x4900000,0x3100000);
    x022_actor_set_pos(0x4f,0x4b00000,0x3300000);
    x022_actor_set_pos(0x50,0x4b00000,0x2f00000);
    x022_actor_turn_to(0x4e,0x4000);
    x022_actor_turn_to(0x4f,-0x6000);
    x022_actor_turn_to(0x50,-0x4000);
    f_0606077C(0x127,0x60623d4);
    f_0606077C(0x128,0x60623a0);
    f_060607F4(0x128);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xd000;
    x022_say(0x14,0x80);
    x022_actor_set_speed(0x14,0x80000,0x40000);
    x022_actor_set_speed(0x15,0x80000,0x40000);
    x022_actor_set_anim(0x14,2);
    x022_actor_walk_to(0x14,0x5a00000,0x5400000);
    x022_wait(8);
    x022_actor_balloon(0x15,0);
    x022_actor_balloon(0x51,0);
    x022_actor_wait_move(0x14);
    x022_actor_turn_toward(0x14,0x3d);
    x022_actor_set_anim(0x15,2);
    x022_actor_walk_to(0x15,0x5c00000,0x5600000);
    x022_actor_wait_move(0x15);
    x022_actor_set_anim(0x15,1);
    x022_actor_turn_toward(0x15,0x14);
    x022_actor_set_anim(0x15,4);
    x022_actor_wait_anim(0x15);
    x022_say(0x15,0x80);
    x022_actor_set_speed(0x51,0x80000,0x40000);
    x022_actor_boing(0x51,1);
    x022_actor_wait_script(0x51);
    x022_actor_set_anim(0x51,2);
    x022_actor_walk_to(0x51,0x5c00000,0x5200000);
    x022_actor_wait_move(0x51);
    x022_actor_set_anim(0x51,1);
    x022_actor_turn_toward(0x51,0x15);
    x022_actor_set_anim(0x51,4);
    x022_actor_wait_anim(0x51);
    x022_actor_set_anim(0x51,4);
    x022_actor_wait_anim(0x51);
    x022_actor_set_anim(0x51,4);
    x022_actor_wait_anim(0x51);
    x022_say(0x51,0x80);
    x022_actor_set_speed(0x51,0x40000,0x20000);
    x022_actor_turn_toward(0x14,0x51);
    x022_actor_turn_toward(0x15,0x51);
    x022_actor_boing(0x14,2);
    x022_actor_boing(0x15,2);
    x022_actor_wait_script(0x15);
    x022_actor_set_anim(0x3d,4);
    x022_actor_wait_anim(0x3d);
    x022_say(0x3d,0x80);
    x022_camera_follow(0x3d,1);
    x022_actor_turn_toward(0x14,0x3d);
    x022_actor_turn_toward(0x15,0x3d);
    x022_actor_turn_toward(0x51,0x3d);
    x022_camera_wait();
    x022_actor_set_anim(0x3e,3);
    x022_actor_wait_anim(0x3e);
    x022_say(0x3e,0x80);
    x022_actor_boing(0x14,1);
    x022_actor_boing(0x15,1);
    x022_actor_wait_script(0x15);
    x022_actor_set_anim(0x3e,4);
    x022_actor_wait_anim(0x3e);
    x022_actor_turn_toward(0x3e,0x3d);
    x022_say(0x3e,0x80);
    x022_actor_boing(0x3d,2);
    x022_actor_wait_script(0x3d);
    x022_actor_turn_toward(0x3d,0x3e);
    x022_say(0x3d,0x80);
    x022_actor_set_anim(0x3e,4);
    x022_actor_wait_anim(0x3e);
    x022_say(0x3e,0x80);
    x022_wait(0x1e);
    x022_actor_turn_toward(0x3d,0x14);
    x022_actor_balloon(0x14,8);
    x022_actor_balloon(0x15,8);
    x022_actor_turn_toward(0x3e,0x14);
    x022_wait(0x14);
    x022_actors_face_each_other(0x3d,0x3e);
    x022_actor_set_anim(0x3e,3);
    x022_actor_wait_anim(0x3e);
    x022_wait(0x14);
    x022_actor_turn_toward(0x3d,0x14);
    x022_actor_boing(0x51,1);
    x022_actor_wait_script(0x51);
    x022_say_keep(0x51,0x80);
    iVar1 = x022_ask_yes_no(0x14,0);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x982;
      x002_flag_set(0x90a);
    }
    else {
      (*(volatile u32 *)0x06023B04) = 0x983;
    }
    x022_actor_set_anim(0x3d,4);
    x022_actor_wait_anim(0x3d);
    x022_say(0x3d,0x80);
    x022_wait(10);
    (*(volatile u32 *)0x06023B04) = 0x984;
    x022_actors_face_each_other(0x14,0x15);
    x022_actor_turn_toward(0x14,0x51);
    x022_actor_turn_toward(0x15,0x51);
    x022_actor_set_anim(0x51,3);
    x022_actor_wait_anim(0x51);
    x022_actor_turn_toward(0x51,0x3d);
    x022_say(0x51,0x80);
    x022_actor_set_anim(0x3d,4);
    x022_actor_wait_anim(0x3d);
    x022_actor_turn_toward(0x3d,0x3e);
    x022_say(0x3d,0x80);
    x022_actor_boing(0x14,1);
    x022_actor_boing(0x15,1);
    x022_actor_boing(0x51,1);
    x022_actor_wait_script(0x51);
    x022_actor_set_anim(0x3d,4);
    x022_actor_wait_anim(0x3d);
    x022_actor_turn_toward(0x3d,0x14);
    x022_say(0x3d,0x80);
    x022_actor_boing(0x3e,1);
    x022_actor_wait_script(0x3e);
    x022_actor_turn_toward(0x3e,0x14);
    x022_actor_set_anim(0x3e,3);
    x022_actor_wait_anim(0x3e);
    x022_say(0x3e,0x80);
    x022_camera_follow(0x14,1);
    x022_actor_boing(0x14,1);
    x022_actor_wait_script(0x14);
    x022_wait(10);
    x022_actor_turn_toward(0x14,0x15);
    x022_wait(0x10);
    x022_actor_turn_toward(0x15,0x14);
    x022_actor_set_anim(0x15,4);
    x022_actor_wait_anim(0x15);
    x022_actor_boing(0x14,1);
    x022_actor_wait_script(0x14);
    x022_actor_turn_toward(0x14,0x51);
    x022_wait(6);
    x022_actor_boing(0x51,1);
    x022_actor_wait_script(0x51);
    x022_actor_turn_toward(0x15,0x14);
    x022_actor_set_anim(0x51,3);
    x022_actor_wait_anim(0x51);
    x022_actor_boing(0x14,1);
    x022_actor_wait_script(0x14);
    x022_actor_set_anim(0x14,3);
    x022_actor_wait_anim(0x14);
    x022_actor_set_anim(0x15,2);
    iVar1 = x022_actor_get(0x14);
    if (iVar1 != 0) {
      x022_actor_walk_to(0x15,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
    }
    x022_actor_set_anim(0x51,2);
    iVar1 = x022_actor_get(0x14);
    if (iVar1 != 0) {
      x022_actor_walk_to(0x51,*(int *)(iVar1 + 0xc),*(int *)(iVar1 + 0x14));
    }
    x022_actor_wait_move(0x51);
    x022_actor_set_pos(0x15,0x10000000,0x10000000);
    x022_actor_set_pos(0x51,0x10000000,0x10000000);
    x022_actor_set_pos(0x52,0x10000000,0x10000000);
    iVar1 = x002_cutscene_end();
  }
  return;
}

ORIG(0x0605ED80) void f_0605ED80(undefined1 param_1,undefined4 param_2,undefined4 param_3,char param_4)
{
  short sVar1;
  int iVar2;
  int iVar3;
  undefined1 *puVar4;
  char cVar5;
  char *pcVar6;
  int iVar7;
  
  iVar2 = 0;
  puVar4 = (undefined1 *)0x6063ac8;
  do {
    *puVar4 = 0;
    iVar2 = iVar2 + 1;
    puVar4 = puVar4 + 1;
  } while (iVar2 < 0x10);
  switch(param_1) {
  case 1:
  case 2:
    param_4 = '\x01';
    (*(volatile u8 *)0x06063AD5) = 1;
    break;
  case 3:
  case 4:
    param_4 = '\x02';
    (*(volatile u8 *)0x06063ACC) = 1;
    (*(volatile u8 *)0x06063ACD) = 1;
    (*(volatile u8 *)0x06063ACE) = 1;
    (*(volatile u8 *)0x06063ACF) = 1;
    break;
  case 5:
  case 6:
    param_4 = '\x03';
    (*(volatile u8 *)0x06063AD2) = 1;
    puVar4 = &(*(volatile u8 *)0x06063AD3);
    goto LAB_0605ee08;
  case 7:
  case 8:
  case 9:
    param_4 = '\x04';
    (*(volatile u8 *)0x06063AD6) = 1;
    puVar4 = &(*(volatile u8 *)0x06063AD7);
LAB_0605ee08:
    *puVar4 = 1;
  }
  f_0605EEFC((s8)((int)param_4));
  (*(volatile s16 *)0x06063AC4) = 4;
  (*(volatile s16 *)0x06063AC0) = 4;
  (*(volatile s16 *)0x06063AC6) = -1;
  (*(volatile s16 *)0x06063AC2) = -1;
  iVar2 = 0;
  do {
    iVar7 = 0;
    do {
      iVar3 = iVar2 * 4 + iVar7;
      pcVar6 = (char *)(iVar3 + 0x6063ac8);
      if (*pcVar6 == '\0') {
        cVar5 = -0x24;
      }
      else {
        if (iVar7 < (*(volatile s16 *)0x06063AC0)) {
          (*(volatile s16 *)0x06063AC0) = (short)iVar7;
        }
        if ((short)(*(volatile s16 *)0x06063AC2) < iVar7) {
          (*(volatile s16 *)0x06063AC2) = (short)iVar7;
        }
        if (iVar2 < (*(volatile s16 *)0x06063AC4)) {
          (*(volatile s16 *)0x06063AC4) = (short)iVar2;
        }
        if ((short)(*(volatile s16 *)0x06063AC6) < iVar2) {
          (*(volatile s16 *)0x06063AC6) = (short)iVar2;
        }
        cVar5 = (char)iVar3 * '\x04' + -0x40;
      }
      iVar7 = iVar7 + 1;
      *pcVar6 = cVar5;
    } while (iVar7 < 4);
    iVar2 = iVar2 + 1;
  } while (iVar2 < 4);
  if ((*(volatile s16 *)0x06063AC0) == 4) {
    (*(volatile s16 *)0x06063AC4) = 0;
    (*(volatile s16 *)0x06063AC0) = 0;
    (*(volatile s16 *)0x06063AC6) = 0x800;
    (*(volatile s16 *)0x06063AC2) = 0x800;
  }
  else {
    (*(volatile s16 *)0x06063AC0) = (*(volatile s16 *)0x06063AC0) * 0x200;
    (*(volatile s16 *)0x06063AC2) = ((*(volatile s16 *)0x06063AC2) + 1) * 0x200;
    sVar1 = 3 - (*(volatile s16 *)0x06063AC6);
    (*(volatile s16 *)0x06063AC6) = (4 - (*(volatile s16 *)0x06063AC4)) * 0x200;
    (*(volatile s16 *)0x06063AC4) = sVar1 * 0x200;
    s1st_0CE84(0x6063ac8);
  }
  return;
}

ORIG(0x0605F01C) void f_0605F01C(int param_1)
{
  short sVar1;
  short sVar2;
  short sVar3;
  undefined2 uVar4;
  undefined2 *puVar5;
  int iVar6;
  
  iVar6 = param_1 * 0x10;
  sVar1 = *(short *)(((u8 *)0x0606249C) + iVar6);
  sVar2 = *(short *)(((u8 *)0x060624A0) + iVar6);
  sVar3 = *(short *)(((u8 *)0x060624A2) + iVar6);
  uVar4 = *(undefined2 *)(((u8 *)0x060624A4) + iVar6);
  (*(volatile u32 *)0x06023AF4) = 0xf;
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),0xf);
  s1st_fade_wait();
  s1st_task_remove(FN(0x0605EF9C));
  f_0605EFF4((s8)((int)(char)param_1));
  s1st_sound_cmd(0x20c);
  x022_actor_set_pos(0x14,(int)sVar1 << 0x10,(int)sVar2 << 0x10);
  x022_actor_turn_to(0x14,(int)sVar3);
  f_0605F808();
  iVar6 = x022_camera_obj();
  *(undefined1 *)(iVar6 + 0x5d) = 0;
  x022_camera_follow(0x14,0);
  puVar5 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = uVar4;
  *(*(u16 *volatile *)0x0603CA20) = *puVar5;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(10);
  return;
}

ORIG(0x0605F140) void f_0605F140(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x022_actor_get(0x14);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
  x022_actor_walk_to(0x14,0x5c00000,0x3a0000);
  x022_camera_yaw_to(0,0x2d);
  x022_wait(0x2d);
  f_0606077C(0,0x60623a0);
  f_0606077C(1,0x60623d4);
  f_060607F4(1);
  iVar1 = x022_actor_get(0x14);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 1;
  x002_cutscene_end();
  return;
}

ORIG(0x0605F1E0) void f_0605F1E0(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x9a0;
  x022_actors_face_each_other(0x4a,0x14);
  x022_say_keep(0x4a,0x80);
  iVar1 = x022_ask_yes_no(0x14,0);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x9a2;
    x022_say_face(0x14,0x80,0xb4);
    iVar1 = x022_actor_get(0x14);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
    x022_actor_walk_to(0x14,0x2e00000,0xf00000);
    x022_camera_yaw_to(0x1b0000,0x2d);
    x022_wait(0x2d);
    f_0606077C(0xae,0x6062408);
    f_0606077C(0xaf,0x606243c);
    f_060607F4(0xae);
    iVar1 = x022_actor_get(0x14);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
    x022_actor_set_anim(0x14,2);
    x022_actor_walk_to(0x14,0x2800000,0xf00000);
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 2;
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x9a1;
    x022_say_face(0x14,0x80,0xb4);
    x022_actor_set_anim(0x14,2);
    x022_actor_walk_to(0x14,0x3100000,0xf00000);
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605F330) void f_0605F330(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x022_actor_get(0x14);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
  x022_actor_walk_to(0x14,0x5c00000,0x4e00000);
  x022_camera_yaw_to(0,0x2d);
  x022_wait(0x2d);
  f_0606077C(0x127,0x60623a0);
  f_0606077C(0x128,0x60623d4);
  x022_wait(10);
  f_060607F4(0x128);
  iVar1 = x022_actor_get(0x14);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
  f_0605F01C(5);
  f_0606077C(0x127,0x60623d4);
  f_0606077C(0x128,0x60623a0);
  x002_cutscene_end();
  return;
}

ORIG(0x0605F400) void f_0605F400(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x022_actor_get(0x14);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
  x022_actor_walk_to(0x14,0x5c00000,0x3600000);
  x022_actor_wait_move(0x14);
  x022_wait(1);
  iVar1 = x022_actor_get(0x14);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
  x022_camera_yaw_to(0xb40000,0x2d);
  x022_wait(0x2d);
  f_0606077C(0xcb,0x60623a0);
  f_0606077C(0xca,0x60623d4);
  x022_wait(10);
  f_060607F4(0xca);
  iVar1 = x022_actor_get(0x14);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
  f_0606077C(0xcb,0x60623d4);
  f_0606077C(0xca,0x60623a0);
  f_0605F01C(4);
  x002_cutscene_end();
  return;
}

ORIG(0x0605F4F0) void f_0605F4F0(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  f_0605F01C(7);
  x002_flag_set(0x201);
  x002_cutscene_end();
  return;
}

ORIG(0x0605F538) int f_0605F538(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0605F01C(6);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605F560) int f_0605F560(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0605F01C(2);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605F588) void f_0605F588(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x203);
  if (iVar1 == 0) {
    x002_cutscene_begin();
    f_0606077C(0x39,0x606379c);
    f_060607F4(0x39);
    iVar1 = f_060606E4(0x39);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_flag_set(0x203);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605F5F0) void f_0605F5F0(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x204);
  if (iVar1 == 0) {
    x002_cutscene_begin();
    f_0606077C(0x3a,0x606379c);
    f_060607F4(0x3a);
    iVar1 = f_060606E4(0x3a);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_flag_set(0x204);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605F658) void f_0605F658(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x205);
  if (iVar1 == 0) {
    x002_cutscene_begin();
    f_0606077C(0x38,0x606379c);
    f_060607F4(0x38);
    iVar1 = f_060606E4(0x38);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_flag_set(0x205);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605F6C0) int f_0605F6C0(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_0605F01C(9);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605F6E8) void f_0605F6E8(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x201);
  if (iVar1 == 0) {
    x002_cutscene_begin();
    f_0606077C(0xc6,0x60637fc);
    f_060607F4(0xc6);
    iVar1 = f_060606E4(0xc6);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_flag_set(0x201);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605F758) void f_0605F758(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x202);
  if (iVar1 == 0) {
    x002_cutscene_begin();
    f_0606077C(0xc5,0x606379c);
    f_060607F4(0xc5);
    iVar1 = f_060606E4(0xc5);
    *(undefined1 *)(iVar1 + 0x5c) = 0;
    x002_flag_set(0x202);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605F7C8) void f_0605F7C8(void)
{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 0;
  do {
    iVar2 = f_060606E4(*(undefined4 *)(iVar3 * 4 + 0x6062470));
    iVar1 = iVar3 * 2;
    iVar3 = iVar3 + 1;
    *(undefined2 *)(iVar1 + 0x6063ba0) = *(undefined2 *)(iVar2 + 8);
  } while (iVar3 < 5);
  return;
}

ORIG(0x0605F808) void f_0605F808(void)
{
  int iVar1;
  undefined4 *puVar2;
  int iVar3;
  
  iVar3 = 0;
  do {
    puVar2 = (undefined4 *)(iVar3 * 4 + 0x6062470);
    iVar1 = f_060606E4(*puVar2);
    *(undefined2 *)(iVar1 + 8) = *(undefined2 *)(iVar3 * 2 + 0x6063ba0);
    iVar1 = f_060606E4(*puVar2);
    *(undefined1 *)(iVar1 + 0x5c) = 3;
    if (iVar3 < 5) {
      x002_flag_clear(*(int *)(iVar3 * 4 + 0x6062484));
    }
    iVar3 = iVar3 + 1;
  } while (iVar3 < 5);
  return;
}

ORIG(0x0605F8C0) void f_0605F8C0(void)
{
  x002_flag_set(0x138);
  x002_flag_set(0x137);
  x002_cutscene_begin();
  f_0606133C(1,500,0xb9a);
  x002_cutscene_end();
  return;
}

ORIG(0x0605F948) undefined4 f_0605F948(void)
{
  undefined4 uVar1;
  
  uVar1 = f_06061560(0x99d);
  return uVar1;
}

ORIG(0x0605F960) undefined4 f_0605F960(void)
{
  undefined4 uVar1;
  
  uVar1 = f_06061560(0x99e);
  return uVar1;
}

ORIG(0x060611BC) void f_060611BC(int param_1,dword param_2)
{
  uint uVar1;
  int iVar2;
  
  if (param_2 == 0xffffffff) {
    uVar1 = s1st_rand16();
    iVar2 = uVar1 + ((int)uVar1 / 0xc + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0)) *
                    -0xc;
    if (iVar2 < 10) {
      param_2 = iVar2 + 0x9a5;
    }
    else {
      param_2 = 0x908;
    }
  }
  x002_flag_set(param_1 + 0x2c0);
  s1st_sound_cmd(0x24e);
  x022_wait(0xc);
  (*(volatile u32 *)0x06023B04) = param_2;
  x022_say(-1,0x80);
  x002_flag_clear(param_1 + 0x2c0);
  s1st_sound_cmd(0x20e);
  x002_flag_clear(0x141);
  return;
}

ORIG(0x06061274) void f_06061274(uint param_1,short param_2,short param_3)
{
  undefined1 uVar1;
  int a0;
  int iVar2;
  int iVar3;
  
  a0 = (int)param_2;
  uVar1 = *(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x100);
  iVar2 = x002_flag_test((s16)(a0));
  if (iVar2 == 0) {
    s1st_sound_cmd(0x108);
    x003_msg_arg_set((u8)((int)uVar1),1);
    x003_msg_arg_set(param_1 & 0xfff,5);
    x003_msg_window(0x9a4,0xa0,0x90,1);
    iVar2 = (*(volatile u32 *)0x0602A054);
    iVar3 = *(int *)((*(volatile u32 *)0x0602A054) + 0xc) + (param_1 & 0xffff);
    *(int *)((*(volatile u32 *)0x0602A054) + 0xc) = iVar3;
    if (iVar3 < 0) {
      *(undefined4 *)(iVar2 + 0xc) = 0;
    }
    if ((int)999999 < *(int *)((*(volatile u32 *)0x0602A054) + 0xc)) {
      *(dword *)((*(volatile u32 *)0x0602A054) + 0xc) = 999999;
    }
    if (a0 != -1) {
      x002_flag_set(a0);
    }
  }
  else {
    x003_msg_window((int)param_3 + 0x9a3,0xa0,0x90,1);
  }
  return;
}

ORIG(0x06061560) int f_06061560(int param_1)
{
  uint uVar1;
  int iVar2;
  
  if (param_1 == -1) {
    uVar1 = s1st_rand16();
    param_1 = *(int *)(uVar1 * 4 +
                       ((int)uVar1 / 3 + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0)) *
                       -0xc + 0x6063884) + 0x9a3;
  }
  (*(volatile u32 *)0x06023B04) = param_1;
  x022_say(-1,0x80);
  iVar2 = x002_flag_clear(0x141);
  return iVar2;
}

/* ---- tools/decomp/scene_pipe.py, 2026-11-09: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define f_06060B08 ((s32 (*)())FN(0x06060B08))
void f_06061460(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, dword param_5);

ORIG(0x06061460) void f_06061460(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, dword param_5)
{
  uint uVar1;
  int iVar2;
  
  if (param_5 == 0xffffffff) {
    uVar1 = s1st_rand16();
    iVar2 = uVar1 + ((int)uVar1 / 0xb + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0)) *
                    -0xb;
    if (iVar2 < 10) {
      param_5 = iVar2 + 0x9a5;
    }
    else {
      param_5 = 0x908;
    }
  }
  (*(volatile u32 *)0x06062C74) = 0;
  s1st_task_add(FN(0x06060B84),0x100);
  (*(volatile u32 *)0x06063870) = param_2;
  (*(volatile u32 *)0x06063874) = param_3;
  (*(volatile u32 *)0x06063878) = param_4;
  f_06060B08(0x6063870);
  s1st_sound_cmd(0x207);
  x022_wait(0xc);
  (*(volatile u32 *)0x06023B04) = param_5;
  x022_say(-1,0x80);
  (*(volatile u32 *)0x06063874) = param_4;
  (*(volatile u32 *)0x06063878) = param_3;
  f_06060B08(0x6063870);
  x002_flag_clear(0x141);
  x022_wait(3);
  s1st_sound_cmd(0x216);
  s1st_task_remove(FN(0x06060B84));
  return;
}


/* tasks drawing one of the file's VDP1 command lists, each with its own list (the title card's stile and "End"
 * mark: lib_town3.c's sc_card_task adds them), so the scene's own code rather than a library block */

ORIG(0x06060E8C) void sc_card_stile_draw(void)
{
    s1st_05544(0x06063B4C, MEM32(0x06023A18) + 0xA0000);
}

ORIG(0x06060EB4) void sc_card_end_draw(void)
{
    s1st_05544(0x06063B6C, MEM32(0x06023A18) + 0xA0000);
}
