/* X1BAL_3.BIN: the scene's own code: Ghidra's drafts (tools/decomp/ghidra2c.py) that passed tools/decomp/scene_pipe.py's tests
 * (funcdiff: the grid and captured calls); to be named and read. */
#include "scene.h"

/* ---- tools/decomp/scene_pipe.py, 2026-11-05: drafts from Ghidra (tools/decomp/ghidra2c.py) that passed the tests; to be named and read ---- */
#include "ghidra.h"
#define s1st_0CE84 ((s32 (*)())FN1ST(0x0600CE84))
#define s1st_fade_142A8 ((s32 (*)())FN1ST(0x060142A8))
#define x006_set_rect ((s32 (*)())0x06043E08)
#define x022_ask_yes_no ((s32 (*)())0x0607045C)
#define f_06061290 ((s32 (*)())FN(0x06061290))
#define f_06061310 ((s32 (*)())FN(0x06061310))
#define f_06061520 ((s32 (*)())FN(0x06061520))
#define f_06061598 ((s32 (*)())FN(0x06061598))
#define f_06061650 ((s32 (*)())FN(0x06061650))
#define f_06061DFC ((s32 (*)())FN(0x06061DFC))
void f_0605E14C(void);
void f_0605E18C(void);
void f_0605E1F8(void);
void f_0605E238(void);
void f_0605E2A0(void);
int f_0605E2E0(void);
void f_0605E308(void);
void f_0605E324(void);
void f_0605E33C(void);
void f_0605E358(void);
void f_0605E370(void);
void f_0605E3DC(void);
int f_0605E420(void);
undefined4 f_0605E454(void);
void f_0605E59C(undefined4 param_1,int param_2,undefined2 param_3);
void f_0605E5FC(undefined4 param_1,int param_2,undefined2 param_3);
void f_0605E65C(void);
void f_0605E6AC(void);
void f_0605E74C(void);
void f_0605E7EC(void);
int f_0605E8E0(void);
int f_0605E944(void);
int f_0605E9A8(void);
void f_0605EA0C(void);
int f_0605EAA4(void);
undefined4 f_0605EB08(void);
void f_0605EB68(void);
undefined4 f_0605EC78(void);
void f_0605ECD8(void);
void f_0605ED28(void);
void f_0605ED78(void);
void f_0605EDC8(void);
void f_0605EE18(void);
int f_0605EE68(void);
int f_0605EEB8(void);
int f_0605EF08(void);
void f_0605EF58(void);
void f_0605F060(void);
void f_0605FAAC(void);
void f_0605FBE4(void);
void f_0605FDBC(void);
void f_0605FF7C(void);
void f_060604DC(void);
void f_06060560(void);
void f_060608B8(void);
void f_06061C10(uint param_1,short param_2,short param_3);
void f_06061EFC(int param_1);

ORIG(0x0605E14C) void f_0605E14C(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x408);
  if (iVar1 != 0) {
    iVar1 = x002_flag_test(0x401);
    if (iVar1 == 0) {
      f_0605FDBC();
      x002_flag_set(0x401);
    }
  }
  return;
}

ORIG(0x0605E18C) void f_0605E18C(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x407);
  if (iVar1 == 0) {
    f_0605F060();
  }
  else {
    iVar1 = x002_flag_test(0x408);
    if ((iVar1 != 0) && (iVar1 = x002_flag_test(0x402), iVar1 == 0)) {
      f_0605FF7C();
      x002_flag_set(0x402);
      x002_flag_set(0x20a);
      x002_flag_set(0x20b);
    }
  }
  return;
}

ORIG(0x0605E1F8) void f_0605E1F8(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x405);
  if (iVar1 == 0) {
    iVar1 = x002_flag_test(0x284);
    if (iVar1 == 0) {
      f_060604DC();
      x002_flag_set(0x284);
    }
  }
  return;
}

ORIG(0x0605E238) void f_0605E238(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x405);
  if (iVar1 == 0) {
    iVar1 = x002_flag_test(0x285);
    if (iVar1 == 0) {
      x022_actor_set_pos(0x4e,0x4000000,0x6000000);
      x022_actor_run_script(0x4e,0x6062210);
      f_060604DC();
      x002_flag_set(0x285);
    }
  }
  return;
}

ORIG(0x0605E2A0) void f_0605E2A0(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x405);
  if (iVar1 == 0) {
    iVar1 = x002_flag_test(0x286);
    if (iVar1 == 0) {
      f_060604DC();
      x002_flag_set(0x286);
    }
  }
  return;
}

ORIG(0x0605E2E0) int f_0605E2E0(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x405);
  if (iVar1 == 0) {
    iVar1 = ((s32 (*)())f_06060560)();
  }
  return iVar1;
}

ORIG(0x0605E308) void f_0605E308(void)
{
  undefined4 uVar1;
  
  f_0605E59C(0x6d,0x201,0xffffc000);
  return;
}

ORIG(0x0605E324) void f_0605E324(void)
{
  undefined4 uVar1;
  
  f_0605E59C(0x6c,0x202,0);
  return;
}

ORIG(0x0605E33C) void f_0605E33C(void)
{
  undefined4 uVar1;
  
  f_0605E59C(0x6e,0x203,0x4000);
  return;
}

ORIG(0x0605E358) void f_0605E358(void)
{
  undefined4 uVar1;
  
  f_0605E59C(0x71,0x204,0);
  return;
}

ORIG(0x0605E370) void f_0605E370(void)
{
  int iVar1;
  
  iVar1 = x002_flag_test(0x407);
  if ((iVar1 == 0) || (iVar1 = x002_flag_test(0x408), iVar1 != 0)) {
    f_0605E59C(0x70,0x205,0);
  }
  else {
    x002_cutscene_begin();
    (*(volatile u32 *)0x06023B04) = 0x998;
    x022_say(-1,0x80);
    x002_cutscene_end();
  }
  return;
}

ORIG(0x0605E3DC) void f_0605E3DC(void)
{
  undefined4 uVar1;
  
  f_0605E59C(0x6f,0x206,0);
  return;
}

ORIG(0x0605E420) int f_0605E420(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  f_06061DFC(1,0x77,0x2d,0x2e,0xffffffff);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E454) undefined4 f_0605E454(void)
{
  int iVar1;
  
  if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 4) {
    x022_actor_set_pos(0x3d,0x10000000,0x10000000);
    x022_actor_set_pos(0x3e,0x10000000,0x10000000);
    x022_actor_set_pos(0x3f,0x10000000,0x10000000);
    f_0605FAAC();
  }
  else if (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 5) {
    f_0605FBE4();
    x002_flag_set(0x407);
  }
  else {
    iVar1 = x002_flag_test(0x407);
    if ((iVar1 != 0) && (iVar1 = x002_flag_test(0x408), iVar1 == 0)) {
      x022_actor_set_pos(0x3d,0x10000000,0x10000000);
      x022_actor_set_pos(0x3e,0x10000000,0x10000000);
      x022_actor_set_pos(0x3f,0x10000000,0x10000000);
    }
    iVar1 = x002_flag_test(0x408);
    if (iVar1 != 0) {
      x022_actor_set_pos(0x41,0x10000000,0x10000000);
      x022_actor_set_pos(0x42,0x10000000,0x10000000);
      x022_actor_set_pos(0x43,0x10000000,0x10000000);
      x022_actor_set_pos(0x44,0x10000000,0x10000000);
      x022_actor_set_pos(0x45,0x10000000,0x10000000);
      x022_actor_set_pos(0x46,0x10000000,0x10000000);
      x022_actor_set_pos(0x47,0x10000000,0x10000000);
      x022_actor_set_pos(0x48,0x10000000,0x10000000);
      x002_flag_set(0x20a);
    }
    iVar1 = x002_flag_test(0x407);
    if ((iVar1 == 0) && (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 2)) {
      f_0605EF58();
    }
    iVar1 = x002_flag_test(0x402);
    if (iVar1 != 0) {
      x002_flag_set(0x20a);
      x002_flag_set(0x20b);
    }
  }
  return 0;
}

ORIG(0x0605E59C) void f_0605E59C(undefined4 param_1,int param_2,undefined2 param_3)
{
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = param_3;
  s1st_sound_cmd(0x234);
  f_06061520(param_1,0x6061f94);
  f_06061598(param_1);
  f_06061650(param_1,0x10000000,0x10000000);
  x002_flag_set(param_2);
  return;
}

ORIG(0x0605E5FC) void f_0605E5FC(undefined4 param_1,int param_2,undefined2 param_3)
{
  *(undefined2 *)((*(volatile u32 *)0x0603CA80) + 2) = param_3;
  s1st_sound_cmd(0x234);
  f_06061520(param_1,0x6061fb8);
  f_06061598(param_1);
  f_06061650(param_1,0x10000000,0x10000000);
  x002_flag_set(param_2);
  return;
}

ORIG(0x0605E65C) void f_0605E65C(void)
{
  f_06061650(0x70,0x3500000,0x5400000);
  s1st_sound_cmd(0x235);
  f_06061520(0x70,0x6061fb8);
  f_06061598(0x70);
  s1st_sound_cmd(0x222);
  return;
}

ORIG(0x0605E6AC) void f_0605E6AC(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x408);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x966;
    x022_actor_turn_toward(0x3d,0);
  }
  else {
    iVar1 = x002_flag_test(0x280);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x99d;
      x022_actor_turn_toward(0x3d,0);
      x022_say(0x3d,0x80);
      x002_flag_set(0x280);
      goto LAB_0605e70e;
    }
    (*(volatile u32 *)0x06023B04) = 0x99e;
  }
  x022_say(0x3d,0x80);
LAB_0605e70e:
  x002_cutscene_end();
  return;
}

ORIG(0x0605E74C) void f_0605E74C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x408);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x967;
    x022_actor_turn_toward(0x3e,0);
  }
  else {
    iVar1 = x002_flag_test(0x281);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x99f;
      x022_actor_turn_toward(0x3e,0);
      x022_say(0x3e,0x80);
      x002_flag_set(0x281);
      goto LAB_0605e7ae;
    }
    (*(volatile u32 *)0x06023B04) = 0x9a0;
  }
  x022_say(0x3e,0x80);
LAB_0605e7ae:
  x002_cutscene_end();
  return;
}

ORIG(0x0605E7EC) void f_0605E7EC(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x408);
  if (iVar1 == 0) {
    iVar1 = x002_flag_test(0x282);
    if (iVar1 != 0) {
      (*(volatile u32 *)0x06023B04) = 0x96b;
LAB_0605e888:
      x022_say(0x3f,0x80);
      goto LAB_0605e890;
    }
    (*(volatile u32 *)0x06023B04) = 0x968;
    x022_say(0x3f,0x80);
    x022_actor_turn_to(0x3f,0x4000);
    x022_wait(0x1e);
    x022_actor_hop(0x3f,1);
    x022_say(0x3f,0x80);
    x022_actor_turn_toward(0x3f,0);
    x022_say(0x3f,0x80);
  }
  else {
    iVar1 = x002_flag_test(0x282);
    if (iVar1 != 0) {
      (*(volatile u32 *)0x06023B04) = 0x9a2;
      goto LAB_0605e888;
    }
    (*(volatile u32 *)0x06023B04) = 0x9a1;
    x022_actor_turn_toward(0x3f,0);
    x022_say(0x3f,0x80);
  }
  x002_flag_set(0x282);
LAB_0605e890:
  x002_cutscene_end();
  return;
}

ORIG(0x0605E8E0) int f_0605E8E0(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x407);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x96c;
    x022_actor_turn_toward(0x41,0);
    x022_say(0x41,0x80);
  }
  else {
    f_0605ECD8();
  }
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E944) int f_0605E944(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x407);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x96d;
    x022_actor_turn_toward(0x42,0);
    x022_say(0x42,0x80);
  }
  else {
    f_0605ED28();
  }
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605E9A8) int f_0605E9A8(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x407);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x96e;
    x022_actor_turn_toward(0x43,0);
    x022_say(0x43,0x80);
  }
  else {
    f_0605ED78();
  }
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605EA0C) void f_0605EA0C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actor_turn_toward(0x44,0);
  iVar1 = x002_flag_test(0x407);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x96f;
    x022_say_keep(0x44,0x80);
    iVar1 = x022_ask_yes_no(0,0);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x970;
    }
    else {
      (*(volatile u32 *)0x06023B04) = 0x971;
    }
    x022_say(0x44,0x80);
  }
  else {
    f_0605EDC8();
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605EAA4) int f_0605EAA4(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x002_flag_test(0x407);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x972;
    x022_actor_turn_toward(0x45,0);
    x022_say(0x45,0x80);
  }
  else {
    f_0605EE18();
  }
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605EB08) undefined4 f_0605EB08(void)
{
  int iVar1;
  undefined4 uVar2;
  code *pcVar3;
  
  iVar1 = x002_flag_test(0x407);
  if (iVar1 == 0) {
    x002_cutscene_begin();
    (*(volatile u32 *)0x06023B04) = 0x99c;
    x022_actors_face_each_other(0x46,0);
    x022_say(0x46,0x80);
    pcVar3 = (code *)0x602a33c;
  }
  else {
    pcVar3 = (code *)FN(0x0605EE68);
  }
  uVar2 = (*pcVar3)();
  return uVar2;
}

ORIG(0x0605EB68) void f_0605EB68(void)
{
  int iVar1;
  code *pcVar2;
  
  iVar1 = x002_flag_test(0x407);
  if (iVar1 == 0) {
    x002_cutscene_begin();
    iVar1 = x002_flag_test(0x283);
    if (iVar1 == 0) {
      (*(volatile u32 *)0x06023B04) = 0x976;
      s1st_sound_cmd(0x235);
      x022_wait(10);
      s1st_sound_cmd(0x235);
      x022_wait(10);
      s1st_sound_cmd(0x235);
      x022_actor_turn_toward(0x47,0);
      x022_actor_boing(0x47,2);
      x022_wait(0x1e);
      x022_actor_turn_to(0,0);
      x022_actor_set_anim(0,4);
      x022_actor_wait_anim(0);
      x022_actor_set_anim(0,4);
      x022_actor_wait_anim(0);
      x022_wait(0x1e);
      x022_actor_boing(0x47,2);
      x022_say(0x47,0x80);
      x002_flag_set(0x283);
    }
    else {
      (*(volatile u32 *)0x06023B04) = 0x977;
      x022_actor_turn_toward(0x47,0);
      x022_say(0x47,0x80);
    }
    pcVar2 = (code *)0x602a33c;
  }
  else {
    pcVar2 = (code *)FN(0x0605EEB8);
  }
  (*pcVar2)();
  return;
}

ORIG(0x0605EC78) undefined4 f_0605EC78(void)
{
  int iVar1;
  undefined4 uVar2;
  code *pcVar3;
  
  iVar1 = x002_flag_test(0x407);
  if (iVar1 == 0) {
    x002_cutscene_begin();
    (*(volatile u32 *)0x06023B04) = 0x978;
    x022_actor_turn_toward(0x48,0);
    x022_say(0x48,0x80);
    pcVar3 = (code *)0x602a33c;
  }
  else {
    pcVar3 = (code *)FN(0x0605EF08);
  }
  uVar2 = (*pcVar3)();
  return uVar2;
}

ORIG(0x0605ECD8) void f_0605ECD8(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actors_face_each_other(0x41,0);
  (*(volatile u32 *)0x06023B04) = s1st_rand_n(3);
  (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x06023B04) + 0x999;
  x022_say(0x41,0x80);
  iVar1 = x002_cutscene_end();
  return;
}

ORIG(0x0605ED28) void f_0605ED28(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actors_face_each_other(0x42,0);
  (*(volatile u32 *)0x06023B04) = s1st_rand_n(3);
  (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x06023B04) + 0x999;
  x022_say(0x42,0x80);
  iVar1 = x002_cutscene_end();
  return;
}

ORIG(0x0605ED78) void f_0605ED78(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actors_face_each_other(0x43,0);
  (*(volatile u32 *)0x06023B04) = s1st_rand_n(3);
  (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x06023B04) + 0x999;
  x022_say(0x43,0x80);
  iVar1 = x002_cutscene_end();
  return;
}

ORIG(0x0605EDC8) void f_0605EDC8(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actors_face_each_other(0x44,0);
  (*(volatile u32 *)0x06023B04) = s1st_rand_n(3);
  (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x06023B04) + 0x999;
  x022_say(0x44,0x80);
  iVar1 = x002_cutscene_end();
  return;
}

ORIG(0x0605EE18) void f_0605EE18(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actors_face_each_other(0x45,0);
  (*(volatile u32 *)0x06023B04) = s1st_rand_n(3);
  (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x06023B04) + 0x999;
  x022_say(0x45,0x80);
  iVar1 = x002_cutscene_end();
  return;
}

ORIG(0x0605EE68) int f_0605EE68(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actors_face_each_other(0x46,0);
  (*(volatile u32 *)0x06023B04) = s1st_rand_n(3);
  (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x06023B04) + 0x999;
  x022_say(0x46,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605EEB8) int f_0605EEB8(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actors_face_each_other(0x47,0);
  (*(volatile u32 *)0x06023B04) = s1st_rand_n(3);
  (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x06023B04) + 0x999;
  x022_say(0x47,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605EF08) int f_0605EF08(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  x022_actors_face_each_other(0x48,0);
  (*(volatile u32 *)0x06023B04) = s1st_rand_n(3);
  (*(volatile u32 *)0x06023B04) = (*(volatile u32 *)0x06023B04) + 0x999;
  x022_say(0x48,0x80);
  iVar1 = x002_cutscene_end();
  return iVar1;
}

ORIG(0x0605EF58) void f_0605EF58(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x973;
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(0x1e);
  x022_actor_set_speed(0x46,0x20000,0x10000);
  x022_actor_set_anim(0x46,2);
  x022_actor_walk_to(0x46,0x4000000,0x5000000);
  x022_actor_wait_move(0x46);
  x022_actor_set_anim(0x46,1);
  x022_say_keep(0x46,0x80);
  iVar1 = x022_ask_yes_no(0,0);
  if (iVar1 == 0) {
    (*(volatile u32 *)0x06023B04) = 0x974;
    x022_say(0x46,0x80);
  }
  else {
    (*(volatile u32 *)0x06023B04) = 0x975;
    x022_say(0x46,0x80);
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x3f00000,0x4800000);
    *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 3;
  }
  x002_cutscene_end();
  return;
}

ORIG(0x0605F060) void f_0605F060(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  s1st_sound_cmd(0xf0);
  x022_load_char_sprites(0x6062920,0x278000);
  (*(volatile u32 *)0x06023B04) = 0x979;
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x7000;
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x3580000,0x5800000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x022_actor_turn_toward(0,0x4b);
  x022_wait(0x14);
  x022_actor_set_anim(0x4b,3);
  x022_actor_wait_anim(0x4b);
  x022_say(0x4b,0x80);
  s1st_load_wait();
  x022_actors_add(0x6062770);
  s1st_sound_cmd(0x11);
  x022_actor_set_pos(1,0x3600000,0x5800000);
  x022_actor_set_anim(1,2);
  x022_actor_walk_to(1,0x3600000,0x5600000);
  x022_actor_wait_move(1);
  x022_actor_set_anim(1,1);
  x022_actor_turn_toward(1,0x4c);
  x022_actor_set_pos(0x40,0x3600000,0x5800000);
  x022_actor_set_anim(0x40,2);
  x022_actor_walk_to(0x40,0x3600000,0x5a00000);
  x022_actor_wait_move(0x40);
  x022_actor_set_anim(0x40,1);
  x022_actor_turn_toward(0x40,0x4a);
  x022_actor_boing(1,2);
  x022_say(1,0x80);
  x022_actor_set_anim(0x4a,3);
  x022_actor_wait_anim(0x4a);
  x022_say(0x4a,0x80);
  x022_actor_set_anim(0x49,4);
  x022_actor_wait_anim(0x49);
  x022_wait(0xf);
  x022_actor_turn_toward(0x49,0x4a);
  x022_say(0x49,0x80);
  x022_actor_turn_toward(0x49,0x40);
  x022_wait(0xf);
  x022_actor_set_anim(0x49,3);
  x022_actor_wait_anim(0x49);
  x022_say(0x49,0x80);
  x022_actor_set_anim(0x4c,3);
  x022_actor_wait_anim(0x4c);
  x022_say(0x4c,0x80);
  x022_actor_set_anim(0x4c,4);
  x022_actor_wait_anim(0x4c);
  x022_say(0x4c,0x80);
  x022_actor_set_anim(0x40,4);
  x022_actor_wait_anim(0x40);
  x022_say(0x40,0x80);
  x022_actors_face_each_other(0,1);
  x022_wait(0x1e);
  x022_actor_turn_toward(0,0x4b);
  x022_actor_turn_toward(1,0x4c);
  x022_wait(0x1e);
  x022_actor_set_anim(0x4b,4);
  x022_actor_wait_anim(0x4b);
  x022_say(0x4b,0x80);
  x022_actor_set_anim(0x40,4);
  x022_actor_wait_anim(0x40);
  x022_wait(0x1e);
  x022_actor_boing(1,2);
  x022_wait(0xf);
  x022_actor_turn_toward(1,0x40);
  x022_say(1,0x80);
  x022_wait(0x1e);
  s1st_sound_cmd(0x22e);
  x022_actor_boing(0x4d,2);
  x022_wait(0xf);
  x022_actor_turn_toward(0,0x4d);
  x022_actor_turn_toward(0x40,0x4d);
  x022_wait(0xf);
  x022_actor_boing(0x49,2);
  x022_actor_boing(0x4c,2);
  x022_wait(0xf);
  x022_actor_turn_toward(0x49,0x4d);
  x022_actor_turn_toward(0x4c,0x4d);
  x022_wait(0x1e);
  s1st_sound_cmd(0x22e);
  x022_actor_boing(0x4d,2);
  x022_actor_set_anim(0x4d,3);
  x022_wait(0xf);
  x022_actor_turn_toward(1,0x4d);
  x022_actor_turn_toward(0x4a,0x4d);
  x022_wait(0x1e);
  s1st_sound_cmd(0x22e);
  x022_actor_set_anim(0x4d,4);
  x022_wait(0x1e);
  s1st_sound_cmd(0x22e);
  x022_actor_set_anim(0x4d,4);
  x022_wait(0x1e);
  x022_actor_set_anim(0x4b,3);
  x022_actor_wait_anim(0x4b);
  x022_say(0x4b,0x80);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  x022_wait(0xf);
  x022_actor_turn_toward(0x40,0x4b);
  x022_say(0x40,0x80);
  x022_actor_boing(0x4a,2);
  x022_say(0x4a,0x80);
  x022_actor_turn_toward(0x4a,0x40);
  x022_actor_turn_toward(0x49,0x40);
  x022_actor_turn_toward(0x4c,0x40);
  x022_actor_turn_toward(0,0x4b);
  x022_actor_turn_toward(1,0x4c);
  x022_wait(0x1e);
  x022_actor_set_anim(0x49,4);
  x022_actor_wait_anim(0x49);
  x022_say(0x49,0x80);
  x022_actor_boing(1,2);
  x022_say(1,0x80);
  x022_actor_set_anim(0x4b,4);
  x022_actor_wait_anim(0x4b);
  x022_say(0x4b,0x80);
  x022_wait(0x1e);
  s1st_sound_cmd(0x22e);
  x022_actor_boing(0x4d,2);
  x022_wait(0xf);
  s1st_sound_cmd(0x22e);
  x022_actor_set_anim(0x4d,4);
  x022_wait(0xf);
  s1st_sound_cmd(0x22e);
  x022_actor_set_anim(0x4d,4);
  x022_actor_turn_toward(0,0x4d);
  x022_wait(0xf);
  s1st_sound_cmd(0x22e);
  x022_actor_set_anim(0x4d,4);
  x022_say(0,0x80);
  x022_actor_turn_toward(0x4c,0x4d);
  x022_wait(0xf);
  x022_actor_turn_toward(0x4c,0x40);
  x022_say(0x4c,0x80);
  x022_actor_set_anim(0x4a,3);
  x022_actor_wait_anim(0x4a);
  x022_wait(5);
  x022_actor_set_anim(0x49,3);
  x022_actor_wait_anim(0x49);
  x022_wait(5);
  x022_actor_set_anim(0x4b,3);
  x022_actor_wait_anim(0x4b);
  x022_wait(0x1e);
  x022_actors_face_each_other(0,0x40);
  x022_wait(0x1e);
  x022_actor_boing(1,2);
  x022_wait(0x1e);
  x022_actor_set_speed(1,0x60000,0x30000);
  x022_actor_set_speed(0x49,0x60000,0x30000);
  x022_actor_set_anim(1,2);
  x022_actor_walk_to(1,0x3300000,0x5600000);
  x022_actor_wait_move(1);
  x022_actor_set_anim(1,1);
  x022_actor_set_anim(1,2);
  x022_actor_walk_to(1,0x3200000,0x5800000);
  x022_actor_set_anim(0x49,2);
  x022_actor_walk_to(0x49,0x3200000,0x5a00000);
  x022_actor_wait_move(0x49);
  x022_actor_set_anim(0x49,1);
  x022_actor_turn_toward(0x49,1);
  s1st_sound_cmd(0x219);
  x022_actor_set_anim(0x49,5);
  x022_wait(0x1e);
  x022_actor_set_anim(0x4a,2);
  x022_actor_walk_to(0x4a,0x2f00000,0x5a80000);
  x022_actor_wait_move(0x4a);
  x022_actor_set_anim(0x4a,1);
  x022_actor_turn_toward(0x4a,1);
  x022_actor_set_anim(0x4a,5);
  x022_say(0x4a,0x80);
  x022_actor_set_anim(1,4);
  x022_actor_wait_anim(1);
  x022_say(1,0x80);
  x022_actor_set_speed(1,0x20000,0x10000);
  x022_actor_set_speed(0x49,0x20000,0x10000);
  s1st_sound_cmd(0x23b);
  x022_actor_set_anim(0x49,2);
  x022_actor_walk_to(0x49,0x3200000,0x5900000);
  x022_actor_set_anim(0x49,5);
  x022_wait(10);
  x022_actor_turn_toward(1,0x49);
  iVar1 = x022_actor_get(1);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
  x022_actor_set_anim(1,2);
  x022_actor_walk_to(1,0x3400000,0x5600000);
  x022_actor_wait_move(1);
  x022_actor_set_anim(1,1);
  x022_wait(1);
  iVar1 = x022_actor_get(1);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
  x022_say(0x49,0x80);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x3500000,0x5800000);
  x022_wait(5);
  x022_actor_set_anim(0x4b,2);
  x022_actor_walk_to(0x4b,0x2f00000,0x5800000);
  x022_actor_wait_move(0x4b);
  x022_actor_set_anim(0x4b,1);
  x022_actor_set_anim(0x4b,5);
  x022_wait(0x1e);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_turn_toward(0,0x4b);
  iVar1 = x022_actor_get(0);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x3600000,0x5800000);
  x022_actor_wait_move(0);
  x022_actor_set_anim(0,1);
  x022_wait(1);
  iVar1 = x022_actor_get(0);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
  x022_wait(0x1e);
  x022_actor_boing(0x40,2);
  x022_say(0x40,0x80);
  x022_actor_set_anim(0x4b,3);
  x022_actor_wait_anim(0x4b);
  x022_say(0x4b,0x80);
  x022_actor_boing(1,2);
  x022_say(1,0x80);
  x022_actor_boing(0x49,2);
  x022_wait(0x1e);
  s1st_sound_cmd(0x23b);
  x022_actor_set_anim(0x49,2);
  x022_actor_walk_to(0x49,0x3200000,0x5800000);
  x022_actor_set_anim(0x49,5);
  x022_wait(5);
  x022_actor_turn_toward(1,0x49);
  iVar1 = x022_actor_get(1);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
  x022_actor_set_anim(1,2);
  x022_actor_walk_to(1,0x3500000,0x5600000);
  x022_actor_wait_move(1);
  x022_actor_set_anim(1,1);
  x022_wait(1);
  iVar1 = x022_actor_get(1);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
  x022_wait(0x1e);
  x022_actor_boing(0x4c,2);
  x022_say(0x4c,0x80);
  s1st_sound_cmd(0x23b);
  x022_actor_set_anim(0x49,2);
  x022_actor_walk_to(0x49,0x3300000,0x5700000);
  x022_actor_set_anim(0x49,5);
  x022_wait(5);
  x022_actor_turn_toward(1,0x49);
  iVar1 = x022_actor_get(1);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
  x022_actor_set_anim(1,2);
  x022_actor_walk_to(1,0x3600000,0x5600000);
  x022_actor_wait_move(1);
  x022_actor_set_anim(1,1);
  x022_wait(1);
  iVar1 = x022_actor_get(1);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
  x022_wait(0x1e);
  x022_actor_turn_toward(1,0x40);
  x022_say(1,0x80);
  x022_actor_turn_toward(0,1);
  x022_wait(0x1e);
  x022_actor_set_anim(0,3);
  x022_actor_wait_anim(0);
  x022_say(0,0x80);
  s1st_sound_cmd(0xf0);
  x022_wait(0x1e);
  x022_actor_set_anim(0x4d,5);
  iVar1 = x022_actor_get(0x4e);
  *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 2;
  iVar1 = x022_actor_get(0x4e);
  *(byte *)(iVar1 + 0x5c) = *(byte *)(iVar1 + 0x5c) | 0x40;
  x022_actor_run_script(0x4e,0x60623e0);
  s1st_sound_cmd(0x236);
  x022_wait(5);
  s1st_sound_cmd(0x236);
  x022_actor_turn_toward(0,0x4d);
  x022_actor_turn_toward(1,0x4d);
  x022_actor_turn_toward(0x40,0x4d);
  x022_actor_turn_toward(0x49,0x4d);
  x022_actor_turn_toward(0x4a,0x4d);
  x022_actor_turn_toward(0x4b,0x4d);
  x022_actor_turn_toward(0x4c,0x4d);
  s1st_sound_cmd(0x104);
  x022_say(0x4d,0x80);
  x022_actor_set_anim(0x4c,2);
  x022_actor_walk_to(0x4c,0x3000000,0x5600000);
  x022_actor_set_anim(0x4c,5);
  x022_actor_turn_toward(0,0x4c);
  x022_actor_turn_toward(1,0x4c);
  x022_actor_turn_toward(0x40,0x4c);
  x022_actor_wait_move(0x4c);
  x022_wait(0x1e);
  s1st_sound_cmd(0x16);
  x022_wait(10);
  s1st_sound_cmd(0x227);
  s1st_fade_142A8((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  x022_wait(0x1e);
  s1st_sound_cmd(0x213);
  x022_actor_set_speed(0,0x20000,0x10000);
  x022_actor_set_speed(1,0x20000,0x10000);
  x022_actor_set_speed(0x40,0x20000,0x10000);
  x022_actor_run_script(1,0x6062154);
  x022_wait(0x1e);
  x022_actor_run_script(0,0x6061fdc);
  x022_wait(0x1e);
  x022_actor_run_script(0x40,0x6062098);
  x022_wait(0x1e);
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xf000;
  x022_wait(0x5a);
  f_0605E65C();
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_sound_cmd(0xf0);
  x022_actor_stop(0);
  x022_actor_stop(1);
  x022_actor_stop(0x40);
  x022_wait(0x1e);
  x022_actor_set_anim(0,2);
  x022_actor_walk_to(0,0x3500000,0x5100000);
  x022_actor_set_anim(1,2);
  x022_actor_walk_to(1,0x3300000,0x5100000);
  x022_actor_set_anim(0x40,4);
  x022_actor_wait_anim(0x40);
  x022_say(0x40,0x80);
  x022_actors_face_each_other(0,1);
  x022_wait(0x1e);
  x022_actor_boing(0x40,2);
  x022_say(0x40,0x80);
  x022_actor_turn_to(0,-0x8000);
  x022_actor_turn_to(1,-0x8000);
  x022_wait(0x1e);
  x022_camera_move(0x3600000,0x1e00000,0x5000000,1);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_flag_set(0x11a);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 4;
  x002_cutscene_end();
  return;
}

ORIG(0x0605FAAC) void f_0605FAAC(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  iVar1 = x022_actor_get(0);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  x022_actor_set_pos(0x41,0x5c00000,0x1c00000);
  x022_actor_set_pos(0x42,0x5e00000,0x1c00000);
  x022_actor_set_pos(0x43,0x6000000,0x1c00000);
  x022_actor_set_pos(0x44,0x6200000,0x1c00000);
  x022_actor_set_pos(0x45,0x6000000,0x1a00000);
  x022_actor_turn_to(0x41,0);
  x022_actor_turn_to(0x42,0);
  x022_actor_turn_to(0x43,0);
  x022_actor_turn_to(0x44,0);
  x022_actor_turn_to(0x45,0);
  x022_camera_move(0x6000000,0xfe000000,0x1c00000,0);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  x022_camera_follow(0x43,1);
  x022_camera_wait();
  x022_wait(0x5a);
  x022_camera_move(0x6000000,0xfe000000,0x1c00000,1);
  s1st_fade_to_black((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x002_flag_set(0x11a);
  *(undefined4 *)((*(volatile u32 *)0x0602A06C) + 4) = 5;
  x002_cutscene_end();
  return;
}

ORIG(0x0605FBE4) void f_0605FBE4(void)
{
  undefined2 *puVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x997;
  x022_load_char_sprites(0x6062920,0x278000);
  s1st_load_wait();
  x022_actors_add(0x6062770);
  x022_actor_set_pos(0,0x3600000,0x5000000);
  x022_actor_set_pos(1,0x3200000,0x5000000);
  x022_actor_set_pos(0x40,0x3400000,0x4f00000);
  x022_camera_move(0x3600000,0x1e00000,0x5000000,0);
  puVar1 = (*(s16 *volatile *)0x0603CA80);
  (*(s16 *volatile *)0x0603CA80)[1] = 0xf000;
  *(*(u16 *volatile *)0x0603CA20) = *puVar1;
  (*(u16 *volatile *)0x0603CA20)[1] = (*(s16 *volatile *)0x0603CA80)[1];
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  x022_camera_follow(0,1);
  x022_camera_wait();
  x022_wait(0x1e);
  x022_actor_turn_toward(0,0x40);
  x022_actor_turn_toward(1,0x40);
  x022_wait(0x1e);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  x022_say(0x40,0x80);
  x022_actor_set_anim(0,3);
  x022_actor_set_anim(1,3);
  x022_actor_wait_anim(1);
  x022_wait(0x1e);
  x022_actor_set_speed(1,0x40000,0x20000);
  x022_actor_set_speed(0x40,0x40000,0x20000);
  x022_actor_set_anim(0x40,2);
  x022_actor_walk_to(0x40,0x3600000,0x5000000);
  x022_actor_wait_move(0x40);
  x022_actor_set_anim(0x40,1);
  x022_actor_set_pos(0x40,0x10000000,0x10000000);
  x022_actor_set_anim(1,2);
  x022_actor_walk_to(1,0x3600000,0x5000000);
  x022_actor_wait_move(1);
  x022_actor_set_anim(1,1);
  x022_actor_set_pos(1,0x10000000,0x10000000);
  x002_cutscene_end();
  return;
}

ORIG(0x0605FDBC) void f_0605FDBC(void)
{
  x002_cutscene_begin();
  x022_load_char_sprites(0x6062920,0x278000);
  (*(volatile u32 *)0x06023B04) = 0x9a3;
  x022_camera_follow(0,1);
  x022_camera_wait();
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x6000;
  x022_actor_walk_to(0,0x6900000,0x1860000);
  x022_actor_wait_move(0);
  x022_actor_turn_to(0,-0x2000);
  s1st_load_wait();
  x022_actors_add(0x6062770);
  x022_actor_set_pos(1,0x6900000,0x1860000);
  x022_actor_walk_to(1,0x6700000,0x1960000);
  x022_actor_wait_move(1);
  x022_actor_turn_toward(1,0);
  x022_wait(0x1e);
  x022_actor_set_anim(1,4);
  x022_actor_wait_anim(1);
  x022_actor_set_anim(1,4);
  x022_actor_wait_anim(1);
  x022_wait(0x1e);
  x022_say(1,0x80);
  x022_actor_set_pos(0x40,0x6900000,0x1860000);
  x022_actor_walk_to(0x40,0x6940000,0x1a20000);
  x022_actor_wait_move(0x40);
  x022_actor_turn_toward(0x40,0);
  x022_say(0x40,0x80);
  x022_wait(0x1e);
  x022_actor_set_anim(1,3);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(1);
  x022_actor_wait_anim(0x40);
  x022_wait(0xf);
  x022_actor_walk_to(1,0x6900000,0x1860000);
  x022_actor_wait_move(1);
  x022_actor_set_pos(1,0x10000000,0x10000000);
  x022_actor_walk_to(0x40,0x6900000,0x1860000);
  x022_actor_wait_move(0x40);
  x022_actor_set_pos(0x40,0x10000000,0x10000000);
  x002_cutscene_end();
  return;
}

ORIG(0x0605FF7C) void f_0605FF7C(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  s1st_sound_cmd(0xfa);
  x022_load_char_sprites(0x6062920,0x278000);
  iVar1 = x022_actor_get(0x41);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  iVar1 = x022_actor_get(0x42);
  *(undefined1 *)(iVar1 + 0x5c) = 0;
  x022_actor_set_anim(0x41,0);
  x022_actor_set_anim(0x42,0);
  (*(volatile u32 *)0x06023B04) = 0x9a5;
  x022_camera_follow(0,1);
  x022_camera_wait();
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x6b60;
  x022_wait(0x14);
  s1st_load_wait();
  x022_actors_add(0x6062770);
  x022_actor_walk_to(0,0x3400000,0x5aa0000);
  x022_actor_wait_move(0);
  x022_actor_set_pos(1,0x3400000,0x5aa0000);
  x022_actor_walk_to(1,0x3200000,0x58a0000);
  x022_actor_wait_move(1);
  x022_actor_turn_toward(1,0);
  x022_actor_set_pos(0x40,0x3400000,0x5aa0000);
  x022_actor_walk_to(0x40,0x3600000,0x58a0000);
  x022_actor_wait_move(0x40);
  x022_actor_turn_toward(0x40,0);
  x022_actor_turn_toward(0x40,0);
  x022_actor_set_anim(0,4);
  x022_actor_set_anim(1,4);
  x022_actor_wait_anim(0);
  x022_actor_wait_anim(1);
  x022_wait(0xf);
  x022_actors_face_each_other(0,1);
  x022_say(1,0x80);
  x022_wait(0x1e);
  x022_say(0x40,0x80);
  x022_actor_turn_toward(0,0x40);
  x022_actor_turn_toward(1,0x40);
  x022_say(0,0x80);
  x022_actor_set_anim(0x40,4);
  x022_actor_wait_anim(0x40);
  x022_say(0x40,0x80);
  x022_actor_boing(1,2);
  x022_actor_boing(0,2);
  x022_wait(10);
  x022_say(1,0x80);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  x022_wait(10);
  x022_say(0x40,0x80);
  x022_actor_set_anim(1,3);
  x022_actor_wait_anim(1);
  x022_wait(10);
  x022_say(1,0x80);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  x022_wait(10);
  x022_say(0x40,0x80);
  x022_actors_face_each_other(0,1);
  x022_wait(10);
  x022_actor_boing(1,2);
  x022_wait(10);
  x022_actor_turn_toward(0,0x40);
  x022_actor_turn_toward(1,0x40);
  x022_say(1,0x80);
  x022_actor_set_anim(0x40,4);
  x022_actor_wait_anim(0x40);
  x022_wait(10);
  x022_say(0x40,0x80);
  s1st_sound_cmd(0x21d);
  s1st_sound_cmd(0x11);
  x022_flash(2);
  x022_flash_wait();
  s1st_fade_142A8((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_fade_wait();
  x022_wait(10);
  x022_say(0x4a,0x80);
  x022_actor_turn_to(0,-0x2000);
  x022_actor_turn_to(1,-0x2000);
  x022_wait(0x1e);
  x022_actor_set_anim(1,4);
  x022_actor_set_anim(0,4);
  x022_actor_wait_anim(1);
  x022_actor_wait_anim(0);
  x022_wait(0xf);
  x022_say(0x49,0x80);
  x022_wait(0x1e);
  x022_actor_walk_to(1,0x3200000,0x5630000);
  x022_actor_walk_to(0,0x3400000,0x5830000);
  x022_actor_wait_move(1);
  x022_actor_wait_move(0);
  x022_actor_turn_toward(0x40,0);
  x022_actor_boing(1,2);
  x022_actor_boing(0,2);
  x022_wait(0x1e);
  x022_say(0x4c,0x80);
  s1st_sound_cmd(0x21d);
  x022_flash(4);
  x022_actor_set_pos(0x41,0x31a0000,0x5c00000);
  x022_actor_set_pos(0x42,0x2df0000,0x5c00000);
  x022_wait(0x1e);
  x022_flash_wait();
  x022_wait(0x1e);
  x022_actors_face_each_other(0,1);
  x022_wait(0x1e);
  x022_actor_set_anim(0x40,4);
  x022_actor_wait_anim(0x40);
  x022_actor_set_anim(0x40,4);
  x022_actor_wait_anim(0x40);
  x022_actor_turn_to(0,-0x14a0);
  x022_actor_turn_to(1,-0x2000);
  x022_say(0x40,0x80);
  x022_wait(0xf);
  x022_actor_boing(0x41,2);
  x022_wait(0xf);
  x022_say(0x4b,0x80);
  x022_wait(0xf);
  x022_actor_boing(0x4b,2);
  x022_wait(0xf);
  x022_say(0x4a,0x80);
  x022_say(0x49,0x80);
  x022_wait(0xf);
  s1st_sound_cmd(0x21d);
  x022_flash(4);
  x022_actor_set_pos(0x41,0x10000000,0x10000000);
  x022_actor_set_pos(0x42,0x10000000,0x10000000);
  x022_flash_wait();
  x022_wait(10);
  s1st_fade_in((*(volatile u32 *)0x06023AF0),(*(volatile u32 *)0x06023AF4));
  s1st_sound_cmd(0xf0);
  x022_wait(0x1e);
  x022_actor_set_anim(0,4);
  x022_actor_wait_anim(0);
  x022_actor_set_anim(1,4);
  x022_actor_wait_anim(1);
  x022_wait(0x1e);
  x022_actor_turn_toward(0,0x40);
  x022_actor_turn_toward(1,0x40);
  x022_say(1,0x80);
  x022_actor_turn_toward(0x40,1);
  x022_actor_set_anim(0x40,4);
  x022_actor_wait_anim(0x40);
  x022_say_keep(0x40,0x80);
  x022_actor_boing(1,2);
  x022_actor_boing(0x40,2);
  x022_say_keep(0x40,0x80);
  x022_actor_boing(1,2);
  x022_actor_turn_toward(0x40,0);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  x022_say(0x40,0x80);
  x022_wait(0x1e);
  x022_actor_set_anim(0,3);
  x022_actor_set_anim(1,3);
  x022_actor_set_anim(0x40,3);
  x022_actor_wait_anim(0x40);
  s1st_sound_cmd(0xf9);
  x022_wait(0x1e);
  x022_actor_walk_to(1,0x3400000,0x5830000);
  x022_actor_wait_move(1);
  x022_actor_set_pos(1,0x10000000,0x10000000);
  x022_actor_walk_to(0x40,0x3400000,0x5830000);
  x022_actor_wait_move(0x40);
  x022_actor_set_pos(0x40,0x10000000,0x10000000);
  x002_cutscene_end();
  return;
}

ORIG(0x060604DC) void f_060604DC(void)
{
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x9ba;
  x022_say(-1,0x80);
  while ((*(volatile u16 *)0x060214AC) != 0) {
    x022_wait(1);
  }
  (*(volatile u16 *)0x060214AC) = 0;
  while ((*(volatile u16 *)0x060214AC) == 0) {
    x022_wait(1);
  }
  x003_windows_close_all();
  x002_cutscene_end();
  return;
}

ORIG(0x06060560) void f_06060560(void)
{
  int iVar1;
  
  x002_cutscene_begin();
  (*(volatile u32 *)0x06023B04) = 0x9bb;
  *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0x5000;
  x022_say_keep(-1,0x80);
  iVar1 = x022_ask_yes_no(0,0);
  if (iVar1 == 0) {
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x3e00000,0x6000000);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    x022_actor_turn_toward(0,0x4d);
    x022_wait(0x3c);
    x022_actor_boing(0,2);
    x022_actor_stop(0x4d);
    x022_wait(0x3c);
    x022_actor_boing(0,2);
    x022_actor_set_pos(0x4e,0x10000000,0x10000000);
    x022_actor_set_pos(0x4d,0x4000000,0x6000000);
    x022_wait(0x1e);
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x3c00000,0x6000000);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    x022_actor_turn_toward(0,0x4d);
    x022_wait(0x1e);
    x022_say(0x4d,0x80);
    x022_actor_boing(0,2);
    x022_wait(0x1e);
    x022_actor_boing(0x4d,2);
    x022_say(0x4d,0x80);
    x022_actor_set_anim(0,4);
    x022_actor_wait_anim(0);
    x022_wait(0x1e);
    x022_actor_turn_to(0x4d,0);
    x022_wait(0x1e);
    x022_actor_boing(0x4d,2);
    x022_wait(0x1e);
    x022_actor_turn_toward(0x4d,0);
    x022_say(0x4d,0x80);
    *(word *)((*(volatile u32 *)0x0603CA80) + 2) = 0xb000;
    x022_actor_set_anim(0x4d,2);
    x022_actor_walk_to(0x4d,0x3c00000,0x6000000);
    x022_wait(5);
    x022_actor_turn_to(0,-0x8000);
    iVar1 = x022_actor_get(0);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x3c00000,0x6200000);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    x022_wait(1);
    iVar1 = x022_actor_get(0);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
    x022_actor_turn_toward(0x4d,0);
    x022_wait(0x1e);
    x022_actor_boing(0x4d,2);
    x022_say(0x4d,0x80);
    x022_actor_boing(0,2);
    x022_wait(0x1e);
    x022_actor_turn_to(0x4d,-0x4000);
    x022_wait(0x1e);
    x022_actor_boing(0x4d,2);
    x022_say(0x4d,0x80);
    x022_actor_set_anim(0x4d,2);
    x022_actor_walk_to(0x4d,0x3800000,0x6000000);
    x022_actor_wait_move(0x4d);
    x022_actor_set_anim(0x4d,1);
    x022_wait(4);
    x022_actor_set_anim(0x4d,2);
    x022_actor_walk_to(0x4d,0x3800000,0x6400000);
    x022_actor_wait_move(0x4d);
    x022_actor_set_anim(0x4d,1);
    x022_wait(4);
    x022_actor_set_anim(0x4d,2);
    x022_actor_walk_to(0x4d,0x3200000,0x6400000);
    x022_actor_wait_move(0x4d);
    x022_actor_set_anim(0x4d,1);
    x022_wait(4);
    x022_actor_set_anim(0x4d,2);
    x022_actor_walk_to(0x4d,0x3200000,0x6000000);
    x022_actor_wait_move(0x4d);
    x022_actor_set_anim(0x4d,1);
    x022_actor_set_pos(0x4d,0x10000000,0x10000000);
    x002_flag_set(0x405);
  }
  else {
    x022_actor_turn_toward(0,0x4d);
    iVar1 = x022_actor_get(0);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) & 0xfe;
    x022_actor_set_anim(0,2);
    x022_actor_walk_to(0,0x3c00000,0x6000000);
    x022_actor_wait_move(0);
    x022_actor_set_anim(0,1);
    x022_wait(1);
    iVar1 = x022_actor_get(0);
    *(byte *)(iVar1 + 0x62) = *(byte *)(iVar1 + 0x62) | 1;
  }
  x002_cutscene_end();
  return;
}

ORIG(0x060608B8) void f_060608B8(void)
{
  undefined4 pipe_r0;
  dword a0;
  
  (*(byte *volatile *)0x06063310) = (byte *)*(*(u32 *volatile *)0x00290000);
  if ((*(*(byte *volatile *)0x06063310) & 2) == 0) {
    (*(volatile u32 *)0x0606330C) = 0x29210c;
    (*(volatile u16 *)0x06063308) = (*(volatile s16 *)0x00292108);
  }
  else {
    (*(volatile u32 *)0x0606330C) = 0x60a000c;
    (*(volatile u16 *)0x06063308) = (*(volatile s16 *)0x060A0008);
  }
  f_06061290();
  f_06061310(0x6062994);
  if ((*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 2) || (*(short *)((*(volatile u32 *)0x0602A054) + 0x12) == 5)) {
    x006_set_rect(1,0,900,0x800,0x800);
    a0 = 0x6062a20;
  }
  else {
    x006_set_rect(1,0,0,0x800,900);
    a0 = 0x6062a30;
  }
  pipe_r0 = ((s32 (*)())s1st_0CE84)(a0);
  return;
}

ORIG(0x06061C10) void f_06061C10(uint param_1,short param_2,short param_3)
{
  undefined1 uVar1;
  int a0;
  int iVar2;
  int iVar3;
  
  a0 = (int)param_2;
  uVar1 = *(undefined1 *)((*(volatile u32 *)0x0602A054) + 0x100);
  iVar2 = x002_flag_test(a0);
  if (iVar2 == 0) {
    s1st_sound_cmd(0x108);
    x003_msg_arg_set((int)uVar1,1);
    x003_msg_arg_set(param_1 & 0xfff,5);
    x003_msg_window(0x9c3,0xa0,0x90,1);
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
    x003_msg_window((int)param_3 + 0x9c2,0xa0,0x90,1);
  }
  return;
}

ORIG(0x06061EFC) void f_06061EFC(int param_1)
{
  uint uVar1;
  int iVar2;
  
  if (param_1 == -1) {
    uVar1 = s1st_rand16();
    param_1 = *(int *)(uVar1 * 4 +
                       ((int)uVar1 / 3 + ((int)uVar1 >> 0x1f) + (uint)((uVar1 & 0x80000000) != 0)) *
                       -0xc + 0x6063280) + 0x9c2;
  }
  (*(volatile u32 *)0x06023B04) = param_1;
  x022_say(-1,0x80);
  iVar2 = x002_flag_clear(0x141);
  return;
}

